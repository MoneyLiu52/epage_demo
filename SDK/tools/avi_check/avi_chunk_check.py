#!/usr/bin/env python3
"""AVI Chunk Checker - 扫描AVI文件chunk类型，对比多文件，标出异常帧"""

import struct
import sys
import io
import os
from collections import defaultdict

if sys.platform == 'win32':
    sys.stdout = io.TextIOWrapper(sys.stdout.buffer, encoding='utf-8', errors='replace')

CHUNK_DESC = {
    'avih': 'AVI主头',
    'strh': '流头',
    'strf': '流格式',
    'strd': '流附加数据',
    'strn': '流名称',
    '00dc': '视频帧(压缩)',
    '00db': '视频帧(未压缩)',
    '01wb': '音频数据',
    'idx1': 'AVI1.0索引',
    'indx': 'OpenDML索引',
    'JUNK': '填充对齐',
    'ISFT': '软件信息',
    'IEDIT': '编辑历史',
    'IDIT': '创建时间',
    'strl': '流列表',
    'hdrl': '头列表',
    'movi': '媒体数据',
    'INFO': '元信息',
    'rec ': '递归列表',
    'vprp': '视频属性',
}


def read_chunk_header(f):
    header = f.read(8)
    if len(header) < 8:
        return None, None
    fourcc = header[:4].decode('ascii', errors='replace')
    size = struct.unpack('<I', header[4:8])[0]
    return fourcc, size


def scan_chunks(f, end_offset, depth=0):
    chunks = []
    while f.tell() < end_offset:
        fourcc, size = read_chunk_header(f)
        if fourcc is None:
            break
        chunk_start = f.tell() - 8
        data_start = f.tell()
        is_list = fourcc in ('RIFF', 'LIST')

        if is_list:
            list_type = f.read(4)
            if len(list_type) < 4:
                break
            chunks.append({
                'fourcc': fourcc,
                'list_type': list_type.decode('ascii', errors='replace'),
                'offset': chunk_start,
                'size': size,
                'depth': depth,
            })
            child_end = data_start + size
            chunks.extend(scan_chunks(f, child_end, depth + 1))
            f.seek(child_end)
        else:
            chunks.append({
                'fourcc': fourcc,
                'list_type': None,
                'offset': chunk_start,
                'size': size,
                'depth': depth,
            })
            f.seek(data_start + ((size + 1) & ~1))
    return chunks


def parse_avi(filepath):
    with open(filepath, 'rb') as f:
        data = f.read(12)
        if len(data) < 12:
            return None
        riff_id = data[:4].decode('ascii', errors='replace')
        file_size = struct.unpack('<I', data[4:8])[0]
        form_type = data[8:12].decode('ascii', errors='replace')
        if riff_id != 'RIFF':
            return None

        f.seek(12)
        all_chunks = scan_chunks(f, 12 + file_size - 4)

    return {
        'name': os.path.basename(filepath),
        'file_size': file_size + 8,
        'form_type': form_type,
        'chunks': all_chunks,
    }


def main():
    import glob
    files = sys.argv[1:] if len(sys.argv) > 1 else sorted(glob.glob('*.avi'))
    if not files:
        print("用法: python avi_chunk_check.py <file1.avi> [file2.avi ...]")
        return

    avilist = []
    for fp in files:
        info = parse_avi(fp)
        if info is None:
            print(f"[跳过] {fp} - 不是有效RIFF文件")
            continue
        avilist.append(info)

    if not avilist:
        return

    # ================================================================
    # 1. 每个文件的chunk类型汇总（按文件归类）
    # ================================================================
    print(f"\n{'='*72}")
    print(" 按文件归类的Chunk类型")
    print(f"{'='*72}")

    for avi in avilist:
        stats = defaultdict(lambda: {'count': 0, 'size': 0})
        for c in avi['chunks']:
            key = c['list_type'] or c['fourcc']
            key = key.strip()
            stats[key]['count'] += 1
            stats[key]['size'] += c['size'] + 8

        print(f"\n  [{avi['name']}]  {avi['file_size']:,} bytes")
        print(f"  {'Chunk':<10} {'数量':>6}  {'总大小':>10}  {'占比':>7}  {'说明'}")
        print(f"  {'-'*56}")
        for key in sorted(stats, key=lambda k: -stats[k]['size']):
            s = stats[key]
            pct = s['size'] / avi['file_size'] * 100
            desc = CHUNK_DESC.get(key, '')
            print(f"  {key:<10} {s['count']:>5}个  {s['size']:>10,}  {pct:>6.1f}%  {desc}")

    # ================================================================
    # 2. 逐帧对比 — 找异常
    # ================================================================
    print(f"\n{'='*72}")
    print(" 视频帧逐帧对比（帧大小）")
    print(f"{'='*72}")

    # 提取每个文件的视频帧列表
    frame_lists = []
    for avi in avilist:
        frames = [(c['offset'], c['size']) for c in avi['chunks'] if c['fourcc'] == '00dc']
        frame_lists.append(frames)

    max_frames = max(len(fl) for fl in frame_lists)

    # 表头
    col_w = max(len(avi['name']) for avi in avilist) + 2
    hdr = f"  {'帧号':>5}  "
    for avi in avilist:
        hdr += f"{avi['name']:>{col_w}}"
    print(hdr)
    print(f"  {'-----'}  " + "-" * col_w * len(avilist))

    # 计算正常帧的平均大小（用非零帧）
    normal_sizes = []
    for fl in frame_lists:
        normal_sizes.extend([s for _, s in fl if s > 0])
    avg_size = sum(normal_sizes) / len(normal_sizes) if normal_sizes else 0

    anomalies = []  # (文件名, 帧号, 偏移, 大小, 异常描述)

    for i in range(max_frames):
        row = f"  {i:>5}  "
        for j, fl in enumerate(frame_lists):
            if i < len(fl):
                offset, size = fl[i]
                # 检测异常
                is_abnormal = False
                reason = ''
                if size == 0:
                    is_abnormal = True
                    reason = '零大小帧!'
                    anomalies.append((avilist[j]['name'], i, offset, size, reason))
                elif avg_size > 0 and size > avg_size * 2:
                    is_abnormal = True
                    reason = f'异常大(均值{avg_size:.0f})'
                    anomalies.append((avilist[j]['name'], i, offset, size, reason))

                tag = ' <-- !!!' if is_abnormal else ''
                row += f"{size:>{col_w-6},}B{tag:<6}"
            else:
                row += f"{'---':>{col_w}}"
        print(row)

    # ================================================================
    # 3. 异常诊断
    # ================================================================
    if anomalies:
        print(f"\n{'='*72}")
        print(" 发现异常!")
        print(f"{'='*72}")
        for name, idx, offset, size, reason in anomalies:
            print(f"  [{name}] 帧#{idx} @0x{offset:08X} size={size} -> {reason}")
    else:
        print(f"\n  未检测到明显帧大小异常。")

    # ================================================================
    # 4. AVI头信息对比
    # ================================================================
    print(f"\n{'='*72}")
    print(" AVI头信息(avih)对比")
    print(f"{'='*72}")

    for avi in avilist:
        for c in avi['chunks']:
            if c['fourcc'] == 'avih':
                with open(avi['name'], 'rb') as f:
                    f.seek(c['offset'] + 8)
                    data = f.read(56)
                if len(data) >= 56:
                    us_per_frame = struct.unpack('<I', data[0:4])[0]
                    max_bytes_per_sec = struct.unpack('<I', data[4:8])[0]
                    total_frames = struct.unpack('<I', data[16:20])[0]
                    width = struct.unpack('<I', data[32:36])[0]
                    height = struct.unpack('<I', data[36:40])[0]
                    print(f"\n  [{avi['name']}]")
                    print(f"    分辨率: {width}x{height}")
                    print(f"    总帧数: {total_frames}")
                    print(f"    帧间隔: {us_per_frame} us ({1000000/us_per_frame:.1f} fps)")
                    print(f"    最大码率: {max_bytes_per_sec} B/s")

    # strh / strf 对比
    print(f"\n{'='*72}")
    print(" 流头(strh/strf)对比")
    print(f"{'='*72}")

    for avi in avilist:
        for c in avi['chunks']:
            if c['fourcc'] == 'strh':
                with open(avi['name'], 'rb') as f:
                    f.seek(c['offset'] + 8)
                    data = f.read(56)
                if len(data) >= 56:
                    fcc_type = data[0:4].decode('ascii', errors='replace')
                    fcc_handler = data[4:8].decode('ascii', errors='replace')
                    scale = struct.unpack('<I', data[20:24])[0]
                    rate = struct.unpack('<I', data[24:28])[0]
                    length = struct.unpack('<I', data[32:36])[0]
                    print(f"\n  [{avi['name']}] strh:")
                    print(f"    流类型: {fcc_type}  编码: {fcc_handler}")
                    print(f"    帧率: {rate}/{scale} = {rate/scale if scale else 0:.1f} fps")
                    print(f"    流长度: {length} 帧")

            if c['fourcc'] == 'strf':
                with open(avi['name'], 'rb') as f:
                    f.seek(c['offset'] + 8)
                    data = f.read(40)
                if len(data) >= 40:
                    bmi_size = struct.unpack('<I', data[0:4])[0]
                    w = struct.unpack('<I', data[4:8])[0]
                    h = struct.unpack('<I', data[8:12])[0]
                    bpp = struct.unpack('<H', data[14:16])[0]
                    fourcc_codec = data[16:20].decode('ascii', errors='replace')
                    print(f"  [{avi['name']}] strf:")
                    print(f"    编码FourCC: {fourcc_codec}  {w}x{h}  {bpp}bit")

    print()


if __name__ == '__main__':
    main()
