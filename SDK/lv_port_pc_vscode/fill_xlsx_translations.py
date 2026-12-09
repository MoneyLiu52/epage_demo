#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
多语言 xlsx 文件补全脚本
用于补全 lvglcsc2Mlanguage.xlsx 文件中的缺失翻译
"""

import shutil
from xml.etree import ElementTree as ET

# ==================== 翻译数据 ====================
# 格式: {row_index: {col_index: translation_text}}
# row_index: 行号(1-based), col_index: 列号(1-based, 1=A, 2=B, etc.)

TRANSLATIONS = {
    # 第6行 - junhengqi (均衡器)
    6: {
        3: "Equalizer",      # C - en
        4: "等化器",         # D - zh_TW
        5: "イコライザー",    # E - jp
        6: "이퀄라이저",     # F - ko
        7: "Égaliseur",      # G - fr
        8: "Equalizer",      # H - de
        9: "Equalizzatore",  # I - it
        10: "Equalizador",   # J - pt
        11: "Ecualizador",   # K - es
        12: "Эквалайзер",    # L - ru
        13: "Ekolayzer",     # M - tr
        14: "อิควอไลเซอร์",  # N - th
        15: "موازن",        # O - ar_AE
        16: "Bộ cân bằng",  # P - vi
        17: "Penyetar",      # Q - ms
    },
    # 第7行 - biaozhun (标准)
    7: {
        3: "Standard",       # C - en
        4: "標準",          # D - zh_TW
        5: "標準",          # E - jp
        6: "표준",          # F - ko
        7: "Standard",       # G - fr
        8: "Standard",       # H - de
        9: "Standard",       # I - it
        10: "Padrão",        # J - pt
        11: "Estándar",      # K - es
        12: "Стандарт",      # L - ru
        13: "Standart",      # M - tr
        14: "มาตรฐาน",      # N - th
        15: "قياسي",        # O - ar_AE
        16: "Tiêu chuẩn",   # P - vi
        17: "Standard",      # Q - ms
    },
    # 第8行 - shezhi (设置)
    8: {
        3: "Settings",       # C - en
        4: "設定",          # D - zh_TW
        5: "設定",          # E - jp
        6: "설정",          # F - ko
        7: "Paramètres",     # G - fr
        8: "Einstellungen",  # H - de
        9: "Impostazioni",   # I - it
        10: "Configurações", # J - pt
        11: "Configuración", # K - es
        12: "Настройки",     # L - ru
        13: "Ayarlar",       # M - tr
        14: "การตั้งค่า",    # N - th
        15: "إعدادات",      # O - ar_AE
        16: "Cài đặt",      # P - vi
        17: "Tetapan",       # Q - ms
    },
    # 第9行 - xiugaishijian (按键修改时间)
    9: {
        3: "Button Time Set",               # C - en
        4: "按鍵修改時間",                   # D - zh_TW
        5: "ボタン時間設定",                 # E - jp
        6: "버튼 시간 설정",                 # F - ko
        7: "Réglage heure bouton",          # G - fr
        8: "Zeit-Tasteneinstellung",        # H - de
        9: "Impostazione ora pulsante",     # I - it
        10: "Configuração de hora do botão", # J - pt
        11: "Configuración de hora del botón", # K - es
        12: "Настройка времени кнопки",     # L - ru
        13: "Düğme zaman ayarı",            # M - tr
        14: "การตั้งเวลาปุ่ม",               # N - th
        15: "تعديل وقت الزر",               # O - ar_AE
        16: "Cài đặt thời gian nút",        # P - vi
        17: "Tetapan masa butang",          # Q - ms
    },
    # 第10行 - chongzhi (重置)
    10: {
        3: "Reset",          # C - en
        4: "重設",          # D - zh_TW
        5: "リセット",       # E - jp
        6: "초기화",         # F - ko
        7: "Réinitialiser",  # G - fr
        8: "Zurücksetzen",   # H - de
        9: "Ripristina",     # I - it
        10: "Redefinir",     # J - pt
        11: "Restablecer",   # K - es
        12: "Сброс",         # L - ru
        13: "Sıfırla",       # M - tr
        14: "รีเซ็ต",        # N - th
        15: "إعادة تعيين",  # O - ar_AE
        16: "Đặt lại",       # P - vi
        17: "Tetap semula",  # Q - ms
    },
    # 第11行 - chongfu (重复)
    11: {
        3: "Repeat",         # C - en
        4: "重複",          # D - zh_TW
        5: "繰り返し",        # E - jp
        6: "반복",          # F - ko
        7: "Répéter",        # G - fr
        8: "Wiederholen",    # H - de
        9: "Ripeti",         # I - it
        10: "Repetir",       # J - pt
        11: "Repetir",       # K - es
        12: "Повтор",        # L - ru
        13: "Tekrarla",      # M - tr
        14: "ทำซ้ำ",         # N - th
        15: "تكرار",        # O - ar_AE
        16: "Lặp lại",       # P - vi
        17: "Ulang",         # Q - ms
    },
    # 第12行 - quxiao (取消)
    12: {
        3: "Cancel",         # C - en
        4: "取消",          # D - zh_TW
        5: "キャンセル",      # E - jp
        6: "취소",          # F - ko
        7: "Annuler",        # G - fr
        8: "Abbrechen",      # H - de
        9: "Annulla",        # I - it
        10: "Cancelar",      # J - pt
        11: "Cancelar",      # K - es
        12: "Отмена",        # L - ru
        13: "İptal",         # M - tr
        14: "ยกเลิก",        # N - th
        15: "إلغاء",        # O - ar_AE
        16: "Hủy",           # P - vi
        17: "Batal",         # Q - ms
    },
    # 第13行 - shoudiantong (打开手电筒)
    13: {
        3: "Flashlight On",               # C - en
        4: "開啟手電筒",                  # D - zh_TW
        5: "懐中電灯オン",                # E - jp
        6: "손전등 켜기",                  # F - ko
        7: "Allumer la lampe",            # G - fr
        8: "Taschenlampe einschalten",    # H - de
        9: "Attiva torcia",               # I - it
        10: "Accender lanterna",          # J - pt
        11: "Encender linterna",          # K - es
        12: "Включить фонарик",           # L - ru
        13: "El fenerini aç",             # M - tr
        14: "เปิดไฟฉาย",                 # N - th
        15: "تشغيل المصباح",             # O - ar_AE
        16: "Bật đèn pin",                # P - vi
        17: "Buka lampu suluh",           # Q - ms
    },
    # 第14行 - xuanzebizhi (选择壁纸)
    14: {
        3: "Select Wallpaper",              # C - en
        4: "選擇桌布",                     # D - zh_TW
        5: "壁紙を選択",                    # E - jp
        6: "배경화면 선택",                  # F - ko
        7: "Choisir fond d'écran",          # G - fr
        8: "Hintergrund auswählen",         # H - de
        9: "Scegli sfondo",                 # I - it
        10: "Selecionar papel de parede",   # J - pt
        11: "Elegir fondo de pantalla",     # K - es
        12: "Выбор обоев",                  # L - ru
        13: "Duvar kağıdı seç",             # M - tr
        14: "เลือกวอลเปเปอร์",               # N - th
        15: "اختيار الخلفية",              # O - ar_AE
        16: "Chọn hình nền",               # P - vi
        17: "Pilih kertas dinding",         # Q - ms
    },
    # 第15行 - xunzhaoerji (寻找耳机)
    15: {
        3: "Find Earbuds",          # C - en
        4: "尋找耳機",             # D - zh_TW
        5: "イヤホンを探す",          # E - jp
        6: "이어폰 찾기",            # F - ko
        7: "Trouver écouteurs",     # G - fr
        8: "Earbuds suchen",        # H - de
        9: "Trova auricolari",      # I - it
        10: "Encontrar earbuds",    # J - pt
        11: "Buscar auriculares",   # K - es
        12: "Найти наушники",       # L - ru
        13: "Kulaklık bul",         # M - tr
        14: "ค้นหาหูฟัง",            # N - th
        15: "البحث عن سماعات الأذن", # O - ar_AE
        16: "Tìm tai nghe",         # P - vi
        17: "Cari earbud",          # Q - ms
    },
    # 第16行 - douyin (抖音) - 保持原样，所有列都是"抖音"
    16: {
        3: "Douyin",                # C - en
        4: "抖音",                  # D - zh_TW
        5: "Douyin",                # E - jp
        6: "Douyin",                # F - ko
        7: "Douyin",                # G - fr
        8: "Douyin",                # H - de
        9: "Douyin",                # I - it
        10: "Douyin",               # J - pt
        11: "Douyin",               # K - es
        12: "Douyin",               # L - ru
        13: "Douyin",               # M - tr
        14: "Douyin",               # N - th
        15: "Douyin",               # O - ar_AE
        16: "Douyin",               # P - vi
        17: "Douyin",               # Q - ms
    },
    # 第17行 - guanyu (关于)
    17: {
        3: "About",          # C - en
        4: "關於",          # D - zh_TW
        5: "について",        # E - jp
        6: "정보について",    # F - ko
        7: "À propos",       # G - fr
        8: "Über",           # H - de
        9: "Informazioni",   # I - it
        10: "Sobre",         # J - pt
        11: "Acerca de",     # K - es
        12: "О программе",   # L - ru
        13: "Hakkında",      # M - tr
        14: "เกี่ยวกับ",       # N - th
        15: "حول",          # O - ar_AE
        16: "Giới thiệu",   # P - vi
        17: "Perihal",       # Q - ms
    },
    # 第18行 - dakai (打开)
    18: {
        3: "Open",           # C - en
        4: "開啟",          # D - zh_TW
        5: "開く",           # E - jp
        6: "열기",           # F - ko
        7: "Ouvrir",         # G - fr
        8: "Öffnen",         # H - de
        9: "Apri",           # I - it
        10: "Abrir",         # J - pt
        11: "Abrir",         # K - es
        12: "Открыть",       # L - ru
        13: "Aç",            # M - tr
        14: "เปิด",           # N - th
        15: "فتح",          # O - ar_AE
        16: "Mở",            # P - vi
        17: "Buka",          # Q - ms
    },
}

# 列字母映射
COL_LETTERS = "ABCDEFGHIJKLMNOPQ"


def get_cell_ref(row_idx, col_idx):
    """获取单元格引用，如 A1, B2 等"""
    return f"{COL_LETTERS[col_idx-1]}{row_idx}"


def update_shared_strings(shared_strings_xml):
    """
    更新共享字符串表
    添加缺失的翻译字符串到 sharedStrings.xml
    """
    # 解析 sharedStrings.xml
    root = ET.fromstring(shared_strings_xml)
    sst = root

    # 获取现有字符串列表
    existing_strings = []
    for si in sst.findall("{http://schemas.openxmlformats.org/spreadsheetml/2006/main}si"):
        t = si.find("{http://schemas.openxmlformats.org/spreadsheetml/2006/main}t")
        if t is not None:
            existing_strings.append(t.text)

    # 创建字符串到索引的映射
    string_to_idx = {s: i for i, s in enumerate(existing_strings)}

    # 收集需要添加的新字符串
    new_strings = []
    for row_data in TRANSLATIONS.values():
        for translation in row_data.values():
            if translation not in string_to_idx:
                string_to_idx[translation] = len(existing_strings) + len(new_strings)
                new_strings.append(translation)

    # 添加新字符串到 XML
    for s in new_strings:
        si = ET.Element("{http://schemas.openxmlformats.org/spreadsheetml/2006/main}si")
        t = ET.Element("{http://schemas.openxmlformats.org/spreadsheetml/2006/main}t")
        t.text = s
        si.append(t)
        sst.append(si)

    # 更新 count 和 uniqueCount 属性
    sst.set("count", str(int(sst.get("count", 0)) + len(new_strings)))
    sst.set("uniqueCount", str(len(existing_strings) + len(new_strings)))

    return ET.tostring(root, encoding="utf-8", xml_declaration=True).decode("utf-8"), string_to_idx


def update_worksheet(sheet_xml, string_to_idx):
    """
    更新工作表数据
    在 sheet1.xml 中添加缺失的单元格
    """
    # 注册命名空间
    ns = {
        "main": "http://schemas.openxmlformats.org/spreadsheetml/2006/main",
        "r": "http://schemas.openxmlformats.org/officeDocument/2006/relationships"
    }

    root = ET.fromstring(sheet_xml)
    sheet_data = root.find("main:sheetData", ns)

    # 获取所有行
    rows = {}
    for row in sheet_data.findall("main:row", ns):
        r = int(row.get("r"))
        rows[r] = row

    # 获取当前最大的行号和列数
    max_row = max(rows.keys()) if rows else 0
    dimension = root.find("main:dimension", ns)
    if dimension is not None:
        ref = dimension.get("ref", "A1")
        # 解析引用范围，如 "A1:Q18"
        if ":" in ref:
            end_ref = ref.split(":")[1]
        else:
            end_ref = ref

    # 为每一行添加缺失的单元格
    for row_idx, col_translations in TRANSLATIONS.items():
        # 确保行存在
        if row_idx not in rows:
            row = ET.Element("{http://schemas.openxmlformats.org/spreadsheetml/2006/main}row")
            row.set("r", str(row_idx))
            # 复制前一行的行高（如果存在）
            if row_idx > 1 and (row_idx - 1) in rows:
                prev_row = rows[row_idx - 1]
                ht = prev_row.get("ht")
                if ht:
                    row.set("ht", ht)
            sheet_data.append(row)
            rows[row_idx] = row

        row = rows[row_idx]

        # 获取现有单元格
        cells = {}
        for c in row.findall("main:c", ns):
            r = c.get("r", "")
            # 提取列字母
            col_letter = "".join(filter(str.isalpha, r))
            col_idx = COL_LETTERS.index(col_letter) + 1
            cells[col_idx] = c

        # 添加缺失的单元格
        for col_idx, translation in col_translations.items():
            if col_idx not in cells:
                # 查找字符串索引
                str_idx = string_to_idx[translation]

                # 创建新单元格
                cell_ref = get_cell_ref(row_idx, col_idx)
                c = ET.Element("{http://schemas.openxmlformats.org/spreadsheetml/2006/main}c")
                c.set("r", cell_ref)

                # 确定样式索引
                # 根据列确定样式：B列和D列用中文样式(s=1,s=2等)，其他列用非中文样式
                if col_idx in [2, 4]:  # B列或D列（中文列）
                    # 中文列的样式索引
                    if row_idx <= 4:
                        s = "1"  # 24号宋体
                    elif row_idx == 5:
                        s = "1"  # 16号宋体
                    elif row_idx in [6, 7, 15, 16]:
                        s = "1"  # 14号宋体
                    else:
                        s = "1"  # 11号宋体
                else:
                    # 非中文列的样式索引（使用arial_unicode_ms）
                    if row_idx <= 4:
                        s = "3"  # 24号arial_unicode_ms
                    elif row_idx == 5:
                        s = "5"  # 16号arial_unicode_ms
                    elif row_idx in [6, 7, 15, 16]:
                        s = "3"  # 14号arial_unicode_ms
                    else:
                        s = "7"  # 11号arial_unicode_ms

                c.set("s", s)
                c.set("t", "s")  # 类型为共享字符串

                # 添加值
                v = ET.Element("{http://schemas.openxmlformats.org/spreadsheetml/2006/main}v")
                v.text = str(str_idx)
                c.append(v)

                row.append(c)

    return ET.tostring(root, encoding="utf-8", xml_declaration=True).decode("utf-8")


def main():
    """主函数"""
    import os
    import zipfile
    import tempfile

    # 文件路径
    base_dir = r"e:\JLstudio707sdk\707_v200_lvgl\InternalDeveloper\707-watch-standard-lv8\SDK\lv_port_pc_vscode"
    input_file = os.path.join(base_dir, "lvglcsc2Mlanguage.xlsx")
    output_file = os.path.join(base_dir, "lvglcsc2Mlanguage_filled.xlsx")

    print(f"读取文件: {input_file}")

    # 创建临时目录
    with tempfile.TemporaryDirectory() as tmpdir:
        # 解压 xlsx 文件
        print("解压 xlsx 文件...")
        with zipfile.ZipFile(input_file, "r") as zip_ref:
            zip_ref.extractall(tmpdir)

        # 读取 sharedStrings.xml
        print("更新共享字符串...")
        shared_strings_path = os.path.join(tmpdir, "xl", "sharedStrings.xml")
        with open(shared_strings_path, "r", encoding="utf-8") as f:
            shared_strings_xml = f.read()

        updated_shared_strings, string_to_idx = update_shared_strings(shared_strings_xml)

        # 写回 sharedStrings.xml
        with open(shared_strings_path, "w", encoding="utf-8") as f:
            f.write(updated_shared_strings)

        # 读取 sheet1.xml
        print("更新工作表数据...")
        sheet_path = os.path.join(tmpdir, "xl", "worksheets", "sheet1.xml")
        with open(sheet_path, "r", encoding="utf-8") as f:
            sheet_xml = f.read()

        updated_sheet = update_worksheet(sheet_xml, string_to_idx)

        # 写回 sheet1.xml
        with open(sheet_path, "w", encoding="utf-8") as f:
            f.write(updated_sheet)

        # 更新 dimension 引用
        print("更新工作表范围...")

        # 重新打包成 xlsx
        print("打包新的 xlsx 文件...")
        with zipfile.ZipFile(output_file, "w", zipfile.ZIP_DEFLATED) as zipf:
            for root, dirs, files in os.walk(tmpdir):
                for file in files:
                    file_path = os.path.join(root, file)
                    arcname = os.path.relpath(file_path, tmpdir)
                    zipf.write(file_path, arcname)

    print(f"\n完成！输出文件: {output_file}")
    print("\n新增翻译数量:")
    for row_idx, col_data in TRANSLATIONS.items():
        print(f"  第{row_idx}行: {len(col_data)}个翻译")


if __name__ == "__main__":
    main()
