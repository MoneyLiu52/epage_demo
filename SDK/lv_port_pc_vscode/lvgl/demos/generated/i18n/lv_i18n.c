#include "./lv_i18n.h"

#define UNUSED(x) (void)(x)

static inline uint32_t op_n(int32_t val) { return (uint32_t)(val < 0 ? -val : val); }
static inline uint32_t op_i(uint32_t val) { return val; }
// always zero, when decimal part not exists.
static inline uint32_t op_v(uint32_t val) { UNUSED(val); return 0;}
static inline uint32_t op_w(uint32_t val) { UNUSED(val); return 0; }
static inline uint32_t op_f(uint32_t val) { UNUSED(val); return 0; }
static inline uint32_t op_t(uint32_t val) { UNUSED(val); return 0; }


#define I18N_RESET_ID 1
#define I18N_RESTART_ID 2
#define I18N_SHUTDOWN_ID 3
#define I18N_CONNECT_APP_ID 4
#define I18N_ALARM_ID 5
#define I18N_NO_NOTIFICATIONS_ID 6
#define I18N_GETUP_ID 7
#define I18N_CLICK_TO_CLOSE_ID 8
#define I18N_REMINDER_ID 9
#define I18N_CLICK_TO_START_ID 10
#define I18N_LISTENING_ID 11
#define I18N_IN_TALK_ID 12
#define I18N_CLICK_TO_FINISH_ID 13
#define I18N_TAP_TO_START_ID 14
#define I18N_TAP_TO_START_HOME_ID 15
#define I18N_HI_SAYMI_ID 16
#define I18N_AI_TRANSLATE_ID 17
#define I18N_LANGUAGE_LOCAL_ID 18

#define I18N_LV_FONT_SIMHEI_16_ID 1
#define I18N_LV_FONT_SIMHEI_10_ID 2
#define I18N_LV_FONT_SIMHEI_12_ID 3
#define I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID 4
#define I18N_LV_FONT_ARIAL_UNICODE_MS_10_ID 5
#define I18N_LV_FONT_ARIAL_UNICODE_MS_12_ID 6
#define I18N_LV_FONT_CALIBRI_16_ID 7
#define I18N_LV_FONT_SIMSUN_11_ID 8
#define I18N_LV_FONT_SIMSUN_10_ID 9
#define I18N_LV_FONT_SIMSUN_12_ID 10
#define I18N_LV_FONT_SIMSUN_16_ID 11
#define I18N_LV_FONT_BATANGCHE_10_ID 12
#define I18N_LV_FONT_BATANGCHE_12_ID 13
#define I18N_LV_FONT_BATANGCHE_16_ID 14
#define I18N_LV_FONT_TAHOMA_10_ID 15
#define I18N_LV_FONT_TAHOMA_12_ID 16
#define I18N_LV_FONT_TAHOMA_16_ID 17

typedef struct {
  const char * msg_name;
  uint16_t msg_id;
} msg_mapping_t;

typedef struct {
  const lv_font_t * font_ptr;
  uint16_t font_id;
} font_mapping_t;

static const msg_mapping_t msg_mapping[] = {
  {"reset", I18N_RESET_ID},
  {"restart", I18N_RESTART_ID},
  {"shutdown", I18N_SHUTDOWN_ID},
  {"connect_app", I18N_CONNECT_APP_ID},
  {"alarm", I18N_ALARM_ID},
  {"no_notifications", I18N_NO_NOTIFICATIONS_ID},
  {"getup", I18N_GETUP_ID},
  {"click_to_close", I18N_CLICK_TO_CLOSE_ID},
  {"reminder", I18N_REMINDER_ID},
  {"click_to_start", I18N_CLICK_TO_START_ID},
  {"listening", I18N_LISTENING_ID},
  {"in_talk", I18N_IN_TALK_ID},
  {"click_to_finish", I18N_CLICK_TO_FINISH_ID},
  {"tap_to_start", I18N_TAP_TO_START_ID},
  {"tap_to_start_home", I18N_TAP_TO_START_HOME_ID},
  {"hi_saymi", I18N_HI_SAYMI_ID},
  {"ai_translate", I18N_AI_TRANSLATE_ID},
  {"language_local", I18N_LANGUAGE_LOCAL_ID},
  {NULL, 0} // End mark
};

static const font_mapping_t font_mapping[] = {
  {&lv_font_simhei_16, I18N_LV_FONT_SIMHEI_16_ID},
  {&lv_font_simhei_10, I18N_LV_FONT_SIMHEI_10_ID},
  {&lv_font_simhei_12, I18N_LV_FONT_SIMHEI_12_ID},
  {&lv_font_arial_unicode_ms_11, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID},
  {&lv_font_arial_unicode_ms_10, I18N_LV_FONT_ARIAL_UNICODE_MS_10_ID},
  {&lv_font_arial_unicode_ms_12, I18N_LV_FONT_ARIAL_UNICODE_MS_12_ID},
  {&lv_font_calibri_16, I18N_LV_FONT_CALIBRI_16_ID},
  {&lv_font_simsun_11, I18N_LV_FONT_SIMSUN_11_ID},
  {&lv_font_simsun_10, I18N_LV_FONT_SIMSUN_10_ID},
  {&lv_font_simsun_12, I18N_LV_FONT_SIMSUN_12_ID},
  {&lv_font_simsun_16, I18N_LV_FONT_SIMSUN_16_ID},
  {&lv_font_batangche_10, I18N_LV_FONT_BATANGCHE_10_ID},
  {&lv_font_batangche_12, I18N_LV_FONT_BATANGCHE_12_ID},
  {&lv_font_batangche_16, I18N_LV_FONT_BATANGCHE_16_ID},
  {&lv_font_tahoma_10, I18N_LV_FONT_TAHOMA_10_ID},
  {&lv_font_tahoma_12, I18N_LV_FONT_TAHOMA_12_ID},
  {&lv_font_tahoma_16, I18N_LV_FONT_TAHOMA_16_ID},
  {NULL, 0} // End mark
};

static const lv_i18n_phrase_t zh_cn_singulars[] = {
  { I18N_RESET_ID, I18N_LV_FONT_SIMHEI_16_ID, "重置" },
  { I18N_RESTART_ID, I18N_LV_FONT_SIMHEI_16_ID, "重启" },
  { I18N_SHUTDOWN_ID, I18N_LV_FONT_SIMHEI_16_ID, "关机" },
  { I18N_CONNECT_APP_ID, I18N_LV_FONT_SIMHEI_16_ID, "连接应用" },
  { I18N_ALARM_ID, I18N_LV_FONT_SIMHEI_16_ID, "闹钟" },
  { I18N_NO_NOTIFICATIONS_ID, I18N_LV_FONT_SIMHEI_16_ID, "无通知" },
  { I18N_GETUP_ID, I18N_LV_FONT_SIMHEI_16_ID, "起床" },
  { I18N_CLICK_TO_CLOSE_ID, I18N_LV_FONT_SIMHEI_16_ID, "点击关闭" },
  { I18N_REMINDER_ID, I18N_LV_FONT_SIMHEI_16_ID, "提醒" },
  { I18N_CLICK_TO_START_ID, I18N_LV_FONT_SIMHEI_16_ID, "点击开始" },
  { I18N_LISTENING_ID, I18N_LV_FONT_SIMHEI_10_ID, "聆听中..." },
  { I18N_IN_TALK_ID, I18N_LV_FONT_SIMHEI_10_ID, "对话中..." },
  { I18N_CLICK_TO_FINISH_ID, I18N_LV_FONT_SIMHEI_16_ID, "点击完成" },
  { I18N_TAP_TO_START_ID, I18N_LV_FONT_SIMHEI_12_ID, "轻点开始" },
  { I18N_TAP_TO_START_HOME_ID, I18N_LV_FONT_SIMHEI_10_ID, "轻点开始" },
  { I18N_HI_SAYMI_ID, I18N_LV_FONT_SIMHEI_16_ID, "嗨，saymi" },
  { I18N_AI_TRANSLATE_ID, I18N_LV_FONT_SIMHEI_16_ID, "AI翻译" },
  { I18N_LANGUAGE_LOCAL_ID, I18N_LV_FONT_SIMHEI_16_ID, "中文" },
  { 0, 0, NULL }
};

static const lv_i18n_phrase_t zh_cn_plurals_other[] = {

  { 0, 0, NULL }
};

static uint8_t zh_cn_plural_fn(int32_t num)
{
  uint32_t n = op_n(num); UNUSED(n);
  uint32_t i = op_i(n); UNUSED(i);
  uint32_t v = op_v(n); UNUSED(v);

  if ((i == 1 && v == 0)) return LV_I18N_PLURAL_TYPE_ONE;
  return LV_I18N_PLURAL_TYPE_OTHER;
}

static const lv_i18n_lang_t zh_cn_lang = {
  .locale_name = "zh_cn",
  .singulars = zh_cn_singulars,
  .plurals[LV_I18N_PLURAL_TYPE_OTHER] = zh_cn_plurals_other,
  .locale_plural_fn = zh_cn_plural_fn
};
static const lv_i18n_phrase_t en_singulars[] = {
  { I18N_RESET_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Reset" },
  { I18N_RESTART_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Restart" },
  { I18N_SHUTDOWN_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Shutdown" },
  { I18N_CONNECT_APP_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Connect App" },
  { I18N_ALARM_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Alarm" },
  { I18N_NO_NOTIFICATIONS_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "No Notifications" },
  { I18N_GETUP_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Get Up" },
  { I18N_CLICK_TO_CLOSE_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Click to Close" },
  { I18N_REMINDER_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Reminder" },
  { I18N_CLICK_TO_START_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Click to Start" },
  { I18N_LISTENING_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_10_ID, "Listening" },
  { I18N_IN_TALK_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_10_ID, "In Conversation" },
  { I18N_CLICK_TO_FINISH_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Click to Finish" },
  { I18N_TAP_TO_START_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_12_ID, "Tap to Start" },
  { I18N_TAP_TO_START_HOME_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_10_ID, "Tap to Start" },
  { I18N_HI_SAYMI_ID, I18N_LV_FONT_CALIBRI_16_ID, "Hi, Saymi" },
  { I18N_AI_TRANSLATE_ID, I18N_LV_FONT_CALIBRI_16_ID, "AI Translate" },
  { I18N_LANGUAGE_LOCAL_ID, I18N_LV_FONT_CALIBRI_16_ID, "English" },
  { 0, 0, NULL }
};

static const lv_i18n_phrase_t en_plurals_other[] = {

  { 0, 0, NULL }
};

static uint8_t en_plural_fn(int32_t num)
{
  uint32_t n = op_n(num); UNUSED(n);
  uint32_t i = op_i(n); UNUSED(i);
  uint32_t v = op_v(n); UNUSED(v);

  if ((i == 1 && v == 0)) return LV_I18N_PLURAL_TYPE_ONE;
  return LV_I18N_PLURAL_TYPE_OTHER;
}

static const lv_i18n_lang_t en_lang = {
  .locale_name = "en",
  .singulars = en_singulars,
  .plurals[LV_I18N_PLURAL_TYPE_OTHER] = en_plurals_other,
  .locale_plural_fn = en_plural_fn
};
static const lv_i18n_phrase_t zh_tw_singulars[] = {
  { I18N_RESET_ID, I18N_LV_FONT_SIMSUN_11_ID, "重設" },
  { I18N_RESTART_ID, I18N_LV_FONT_SIMSUN_11_ID, "重新啟動" },
  { I18N_SHUTDOWN_ID, I18N_LV_FONT_SIMSUN_11_ID, "關機" },
  { I18N_CONNECT_APP_ID, I18N_LV_FONT_SIMSUN_11_ID, "連線應用" },
  { I18N_ALARM_ID, I18N_LV_FONT_SIMSUN_11_ID, "鬧鐘" },
  { I18N_NO_NOTIFICATIONS_ID, I18N_LV_FONT_SIMSUN_11_ID, "無通知" },
  { I18N_GETUP_ID, I18N_LV_FONT_SIMSUN_11_ID, "起床" },
  { I18N_CLICK_TO_CLOSE_ID, I18N_LV_FONT_SIMSUN_11_ID, "點擊關閉" },
  { I18N_REMINDER_ID, I18N_LV_FONT_SIMSUN_11_ID, "提醒" },
  { I18N_CLICK_TO_START_ID, I18N_LV_FONT_SIMSUN_11_ID, "點擊開始" },
  { I18N_LISTENING_ID, I18N_LV_FONT_SIMSUN_10_ID, "聆聽" },
  { I18N_IN_TALK_ID, I18N_LV_FONT_SIMSUN_10_ID, "對話中" },
  { I18N_CLICK_TO_FINISH_ID, I18N_LV_FONT_SIMSUN_11_ID, "點擊完成" },
  { I18N_TAP_TO_START_ID, I18N_LV_FONT_SIMSUN_12_ID, "點按開始" },
  { I18N_TAP_TO_START_HOME_ID, I18N_LV_FONT_SIMSUN_10_ID, "點按開始" },
  { I18N_HI_SAYMI_ID, I18N_LV_FONT_SIMSUN_16_ID, "嗨，saymi" },
  { I18N_AI_TRANSLATE_ID, I18N_LV_FONT_SIMHEI_16_ID, "AI翻譯" },
  { I18N_LANGUAGE_LOCAL_ID, I18N_LV_FONT_SIMSUN_16_ID, "繁體中文" },
  { 0, 0, NULL }
};

static const lv_i18n_phrase_t zh_tw_plurals_other[] = {

  { 0, 0, NULL }
};

static uint8_t zh_tw_plural_fn(int32_t num)
{
  uint32_t n = op_n(num); UNUSED(n);
  uint32_t i = op_i(n); UNUSED(i);
  uint32_t v = op_v(n); UNUSED(v);

  if ((i == 1 && v == 0)) return LV_I18N_PLURAL_TYPE_ONE;
  return LV_I18N_PLURAL_TYPE_OTHER;
}

static const lv_i18n_lang_t zh_tw_lang = {
  .locale_name = "zh_tw",
  .singulars = zh_tw_singulars,
  .plurals[LV_I18N_PLURAL_TYPE_OTHER] = zh_tw_plurals_other,
  .locale_plural_fn = zh_tw_plural_fn
};
static const lv_i18n_phrase_t ko_singulars[] = {
  { I18N_RESET_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "재설정" },
  { I18N_RESTART_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "다시 시작" },
  { I18N_SHUTDOWN_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "종료" },
  { I18N_CONNECT_APP_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "앱 연결" },
  { I18N_ALARM_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "알람" },
  { I18N_NO_NOTIFICATIONS_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "알림 없음" },
  { I18N_GETUP_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "일어나기" },
  { I18N_CLICK_TO_CLOSE_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "클릭하여 닫기" },
  { I18N_REMINDER_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "알림" },
  { I18N_CLICK_TO_START_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "클릭하여 시작" },
  { I18N_LISTENING_ID, I18N_LV_FONT_BATANGCHE_10_ID, "듣는 중" },
  { I18N_IN_TALK_ID, I18N_LV_FONT_BATANGCHE_10_ID, "대화 중" },
  { I18N_CLICK_TO_FINISH_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "클릭하여 완료" },
  { I18N_TAP_TO_START_ID, I18N_LV_FONT_BATANGCHE_12_ID, "탭하여 시작" },
  { I18N_TAP_TO_START_HOME_ID, I18N_LV_FONT_BATANGCHE_10_ID, "탭하여 시작" },
  { I18N_HI_SAYMI_ID, I18N_LV_FONT_BATANGCHE_16_ID, "안녕, 세이미" },
  { I18N_AI_TRANSLATE_ID, I18N_LV_FONT_CALIBRI_16_ID, "AI" },
  { I18N_LANGUAGE_LOCAL_ID, I18N_LV_FONT_BATANGCHE_16_ID, "한국어" },
  { 0, 0, NULL }
};

static const lv_i18n_phrase_t ko_plurals_other[] = {

  { 0, 0, NULL }
};

static uint8_t ko_plural_fn(int32_t num)
{
  uint32_t n = op_n(num); UNUSED(n);
  uint32_t i = op_i(n); UNUSED(i);
  uint32_t v = op_v(n); UNUSED(v);

  if ((i == 1 && v == 0)) return LV_I18N_PLURAL_TYPE_ONE;
  return LV_I18N_PLURAL_TYPE_OTHER;
}

static const lv_i18n_lang_t ko_lang = {
  .locale_name = "ko",
  .singulars = ko_singulars,
  .plurals[LV_I18N_PLURAL_TYPE_OTHER] = ko_plurals_other,
  .locale_plural_fn = ko_plural_fn
};
static const lv_i18n_phrase_t fr_singulars[] = {
  { I18N_RESET_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Réinitialiser" },
  { I18N_RESTART_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Redémarrer" },
  { I18N_SHUTDOWN_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Arrêter" },
  { I18N_CONNECT_APP_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Connecter l'application" },
  { I18N_ALARM_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Alarme" },
  { I18N_NO_NOTIFICATIONS_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Aucune notification" },
  { I18N_GETUP_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Se lever" },
  { I18N_CLICK_TO_CLOSE_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Cliquez pour fermer" },
  { I18N_REMINDER_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Rappel" },
  { I18N_CLICK_TO_START_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Cliquez pour démarrer" },
  { I18N_LISTENING_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_10_ID, "Écoute" },
  { I18N_IN_TALK_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_10_ID, "En conversation" },
  { I18N_CLICK_TO_FINISH_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Cliquez pour terminer" },
  { I18N_TAP_TO_START_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_12_ID, "Tapez pour démarrer" },
  { I18N_TAP_TO_START_HOME_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_10_ID, "Tapez pour démarrer" },
  { I18N_HI_SAYMI_ID, I18N_LV_FONT_CALIBRI_16_ID, "Salut, Saymi" },
  { I18N_AI_TRANSLATE_ID, I18N_LV_FONT_CALIBRI_16_ID, "Traduction IA" },
  { I18N_LANGUAGE_LOCAL_ID, I18N_LV_FONT_CALIBRI_16_ID, "Français" },
  { 0, 0, NULL }
};

static const lv_i18n_phrase_t fr_plurals_other[] = {

  { 0, 0, NULL }
};

static uint8_t fr_plural_fn(int32_t num)
{
  uint32_t n = op_n(num); UNUSED(n);
  uint32_t i = op_i(n); UNUSED(i);
  uint32_t v = op_v(n); UNUSED(v);

  if ((i == 1 && v == 0)) return LV_I18N_PLURAL_TYPE_ONE;
  return LV_I18N_PLURAL_TYPE_OTHER;
}

static const lv_i18n_lang_t fr_lang = {
  .locale_name = "fr",
  .singulars = fr_singulars,
  .plurals[LV_I18N_PLURAL_TYPE_OTHER] = fr_plurals_other,
  .locale_plural_fn = fr_plural_fn
};
static const lv_i18n_phrase_t de_singulars[] = {
  { I18N_RESET_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Zurücksetzen" },
  { I18N_RESTART_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Neu starten" },
  { I18N_SHUTDOWN_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Herunterfahren" },
  { I18N_CONNECT_APP_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "App verbinden" },
  { I18N_ALARM_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Alarm" },
  { I18N_NO_NOTIFICATIONS_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Keine Benachrichtigungen" },
  { I18N_GETUP_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Aufstehen" },
  { I18N_CLICK_TO_CLOSE_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Klicken zum Schließen" },
  { I18N_REMINDER_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Erinnerung" },
  { I18N_CLICK_TO_START_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Klicken zum Starten" },
  { I18N_LISTENING_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_10_ID, "Zuhören" },
  { I18N_IN_TALK_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_10_ID, "Im Gespräch" },
  { I18N_CLICK_TO_FINISH_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Klicken zum Beenden" },
  { I18N_TAP_TO_START_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_12_ID, "Tippen zum Starten" },
  { I18N_TAP_TO_START_HOME_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_10_ID, "Tippen zum Starten" },
  { I18N_HI_SAYMI_ID, I18N_LV_FONT_CALIBRI_16_ID, "Hallo, Saymi" },
  { I18N_AI_TRANSLATE_ID, I18N_LV_FONT_CALIBRI_16_ID, "KI-Übersetzung" },
  { I18N_LANGUAGE_LOCAL_ID, I18N_LV_FONT_CALIBRI_16_ID, "Deutsch" },
  { 0, 0, NULL }
};

static const lv_i18n_phrase_t de_plurals_other[] = {

  { 0, 0, NULL }
};

static uint8_t de_plural_fn(int32_t num)
{
  uint32_t n = op_n(num); UNUSED(n);
  uint32_t i = op_i(n); UNUSED(i);
  uint32_t v = op_v(n); UNUSED(v);

  if ((i == 1 && v == 0)) return LV_I18N_PLURAL_TYPE_ONE;
  return LV_I18N_PLURAL_TYPE_OTHER;
}

static const lv_i18n_lang_t de_lang = {
  .locale_name = "de",
  .singulars = de_singulars,
  .plurals[LV_I18N_PLURAL_TYPE_OTHER] = de_plurals_other,
  .locale_plural_fn = de_plural_fn
};
static const lv_i18n_phrase_t it_singulars[] = {
  { I18N_RESET_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Reimposta" },
  { I18N_RESTART_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Riavvia" },
  { I18N_SHUTDOWN_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Spegni" },
  { I18N_CONNECT_APP_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Connetti app" },
  { I18N_ALARM_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Allarme" },
  { I18N_NO_NOTIFICATIONS_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Nessuna notifica" },
  { I18N_GETUP_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Alzati" },
  { I18N_CLICK_TO_CLOSE_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Clicca per chiudere" },
  { I18N_REMINDER_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Promemoria" },
  { I18N_CLICK_TO_START_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Clicca per avviare" },
  { I18N_LISTENING_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_10_ID, "In ascolto" },
  { I18N_IN_TALK_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_10_ID, "In conversazione" },
  { I18N_CLICK_TO_FINISH_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Clicca per terminare" },
  { I18N_TAP_TO_START_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_12_ID, "Tocca per avviare" },
  { I18N_TAP_TO_START_HOME_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_10_ID, "Tocca per avviare" },
  { I18N_HI_SAYMI_ID, I18N_LV_FONT_CALIBRI_16_ID, "Ciao, Saymi" },
  { I18N_AI_TRANSLATE_ID, I18N_LV_FONT_CALIBRI_16_ID, "Traduzione IA" },
  { I18N_LANGUAGE_LOCAL_ID, I18N_LV_FONT_CALIBRI_16_ID, "Italiano" },
  { 0, 0, NULL }
};

static const lv_i18n_phrase_t it_plurals_other[] = {

  { 0, 0, NULL }
};

static uint8_t it_plural_fn(int32_t num)
{
  uint32_t n = op_n(num); UNUSED(n);
  uint32_t i = op_i(n); UNUSED(i);
  uint32_t v = op_v(n); UNUSED(v);

  if ((i == 1 && v == 0)) return LV_I18N_PLURAL_TYPE_ONE;
  return LV_I18N_PLURAL_TYPE_OTHER;
}

static const lv_i18n_lang_t it_lang = {
  .locale_name = "it",
  .singulars = it_singulars,
  .plurals[LV_I18N_PLURAL_TYPE_OTHER] = it_plurals_other,
  .locale_plural_fn = it_plural_fn
};
static const lv_i18n_phrase_t pt_singulars[] = {
  { I18N_RESET_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Redefinir" },
  { I18N_RESTART_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Reiniciar" },
  { I18N_SHUTDOWN_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Desligar" },
  { I18N_CONNECT_APP_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Conectar app" },
  { I18N_ALARM_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Alarme" },
  { I18N_NO_NOTIFICATIONS_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Sem notificações" },
  { I18N_GETUP_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Levantar-se" },
  { I18N_CLICK_TO_CLOSE_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Clique para fechar" },
  { I18N_REMINDER_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Lembrete" },
  { I18N_CLICK_TO_START_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Clique para iniciar" },
  { I18N_LISTENING_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_10_ID, "Ouvindo" },
  { I18N_IN_TALK_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_10_ID, "Em conversa" },
  { I18N_CLICK_TO_FINISH_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Clique para concluir" },
  { I18N_TAP_TO_START_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_12_ID, "Toque para iniciar" },
  { I18N_TAP_TO_START_HOME_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_10_ID, "Toque para iniciar" },
  { I18N_HI_SAYMI_ID, I18N_LV_FONT_CALIBRI_16_ID, "Olá, Saymi" },
  { I18N_AI_TRANSLATE_ID, I18N_LV_FONT_CALIBRI_16_ID, "Tradução IA" },
  { I18N_LANGUAGE_LOCAL_ID, I18N_LV_FONT_CALIBRI_16_ID, "Português" },
  { 0, 0, NULL }
};

static const lv_i18n_phrase_t pt_plurals_other[] = {

  { 0, 0, NULL }
};

static uint8_t pt_plural_fn(int32_t num)
{
  uint32_t n = op_n(num); UNUSED(n);
  uint32_t i = op_i(n); UNUSED(i);
  uint32_t v = op_v(n); UNUSED(v);

  if ((i == 1 && v == 0)) return LV_I18N_PLURAL_TYPE_ONE;
  return LV_I18N_PLURAL_TYPE_OTHER;
}

static const lv_i18n_lang_t pt_lang = {
  .locale_name = "pt",
  .singulars = pt_singulars,
  .plurals[LV_I18N_PLURAL_TYPE_OTHER] = pt_plurals_other,
  .locale_plural_fn = pt_plural_fn
};
static const lv_i18n_phrase_t es_singulars[] = {
  { I18N_RESET_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Restablecer" },
  { I18N_RESTART_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Reiniciar" },
  { I18N_SHUTDOWN_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Apagar" },
  { I18N_CONNECT_APP_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Conectar app" },
  { I18N_ALARM_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Alarma" },
  { I18N_NO_NOTIFICATIONS_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Sin notificaciones" },
  { I18N_GETUP_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Levantarse" },
  { I18N_CLICK_TO_CLOSE_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Clic para cerrar" },
  { I18N_REMINDER_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Recordatorio" },
  { I18N_CLICK_TO_START_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Clic para iniciar" },
  { I18N_LISTENING_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_10_ID, "Escuchando" },
  { I18N_IN_TALK_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_10_ID, "En conversación" },
  { I18N_CLICK_TO_FINISH_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Clic para finalizar" },
  { I18N_TAP_TO_START_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_12_ID, "Toca para iniciar" },
  { I18N_TAP_TO_START_HOME_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_10_ID, "Toca para iniciar" },
  { I18N_HI_SAYMI_ID, I18N_LV_FONT_CALIBRI_16_ID, "Hola, Saymi" },
  { I18N_AI_TRANSLATE_ID, I18N_LV_FONT_CALIBRI_16_ID, "Traducción IA" },
  { I18N_LANGUAGE_LOCAL_ID, I18N_LV_FONT_CALIBRI_16_ID, "Español" },
  { 0, 0, NULL }
};

static const lv_i18n_phrase_t es_plurals_other[] = {

  { 0, 0, NULL }
};

static uint8_t es_plural_fn(int32_t num)
{
  uint32_t n = op_n(num); UNUSED(n);
  uint32_t i = op_i(n); UNUSED(i);
  uint32_t v = op_v(n); UNUSED(v);

  if ((i == 1 && v == 0)) return LV_I18N_PLURAL_TYPE_ONE;
  return LV_I18N_PLURAL_TYPE_OTHER;
}

static const lv_i18n_lang_t es_lang = {
  .locale_name = "es",
  .singulars = es_singulars,
  .plurals[LV_I18N_PLURAL_TYPE_OTHER] = es_plurals_other,
  .locale_plural_fn = es_plural_fn
};
static const lv_i18n_phrase_t ru_singulars[] = {
  { I18N_RESET_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Сброс" },
  { I18N_RESTART_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Перезапустить" },
  { I18N_SHUTDOWN_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Выключить" },
  { I18N_CONNECT_APP_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Подключить приложение" },
  { I18N_ALARM_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Будильник" },
  { I18N_NO_NOTIFICATIONS_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Нет уведомлений" },
  { I18N_GETUP_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Встать" },
  { I18N_CLICK_TO_CLOSE_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Нажмите для закрытия" },
  { I18N_REMINDER_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Напоминание" },
  { I18N_CLICK_TO_START_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Нажмите для запуска" },
  { I18N_LISTENING_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_10_ID, "Прослушивание" },
  { I18N_IN_TALK_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_10_ID, "В разговоре" },
  { I18N_CLICK_TO_FINISH_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Нажмите для завершения" },
  { I18N_TAP_TO_START_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_12_ID, "Коснитесь для запуска" },
  { I18N_TAP_TO_START_HOME_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_10_ID, "Коснитесь для запуска" },
  { I18N_HI_SAYMI_ID, I18N_LV_FONT_CALIBRI_16_ID, "Привет, Сайми" },
  { I18N_AI_TRANSLATE_ID, I18N_LV_FONT_CALIBRI_16_ID, "Перевод ИИ" },
  { I18N_LANGUAGE_LOCAL_ID, I18N_LV_FONT_CALIBRI_16_ID, "Русский" },
  { 0, 0, NULL }
};

static const lv_i18n_phrase_t ru_plurals_other[] = {

  { 0, 0, NULL }
};

static uint8_t ru_plural_fn(int32_t num)
{
  uint32_t n = op_n(num); UNUSED(n);
  uint32_t i = op_i(n); UNUSED(i);
  uint32_t v = op_v(n); UNUSED(v);

  if ((i == 1 && v == 0)) return LV_I18N_PLURAL_TYPE_ONE;
  return LV_I18N_PLURAL_TYPE_OTHER;
}

static const lv_i18n_lang_t ru_lang = {
  .locale_name = "ru",
  .singulars = ru_singulars,
  .plurals[LV_I18N_PLURAL_TYPE_OTHER] = ru_plurals_other,
  .locale_plural_fn = ru_plural_fn
};
static const lv_i18n_phrase_t tr_singulars[] = {
  { I18N_RESET_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Sıfırla" },
  { I18N_RESTART_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Yeniden başlat" },
  { I18N_SHUTDOWN_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Kapat" },
  { I18N_CONNECT_APP_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Uygulama bağla" },
  { I18N_ALARM_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Alarm" },
  { I18N_NO_NOTIFICATIONS_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Bildirim yok" },
  { I18N_GETUP_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Kalk" },
  { I18N_CLICK_TO_CLOSE_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Kapatmak için tıkla" },
  { I18N_REMINDER_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Hatırlatma" },
  { I18N_CLICK_TO_START_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Başlatmak için tıkla" },
  { I18N_LISTENING_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_10_ID, "Dinliyor" },
  { I18N_IN_TALK_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_10_ID, "Konuşma halinde" },
  { I18N_CLICK_TO_FINISH_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Bitirmek için tıkla" },
  { I18N_TAP_TO_START_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_12_ID, "Başlatmak için dokun" },
  { I18N_TAP_TO_START_HOME_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_10_ID, "Başlatmak için dokun" },
  { I18N_HI_SAYMI_ID, I18N_LV_FONT_CALIBRI_16_ID, "Merhaba, Saymi" },
  { I18N_AI_TRANSLATE_ID, I18N_LV_FONT_CALIBRI_16_ID, "Yapay Zeka Çeviri" },
  { I18N_LANGUAGE_LOCAL_ID, I18N_LV_FONT_CALIBRI_16_ID, "Türkçe" },
  { 0, 0, NULL }
};

static const lv_i18n_phrase_t tr_plurals_other[] = {

  { 0, 0, NULL }
};

static uint8_t tr_plural_fn(int32_t num)
{
  uint32_t n = op_n(num); UNUSED(n);
  uint32_t i = op_i(n); UNUSED(i);
  uint32_t v = op_v(n); UNUSED(v);

  if ((i == 1 && v == 0)) return LV_I18N_PLURAL_TYPE_ONE;
  return LV_I18N_PLURAL_TYPE_OTHER;
}

static const lv_i18n_lang_t tr_lang = {
  .locale_name = "tr",
  .singulars = tr_singulars,
  .plurals[LV_I18N_PLURAL_TYPE_OTHER] = tr_plurals_other,
  .locale_plural_fn = tr_plural_fn
};
static const lv_i18n_phrase_t th_singulars[] = {
  { I18N_RESET_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "รีเซ็ต" },
  { I18N_RESTART_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "รีสตาร์ท" },
  { I18N_SHUTDOWN_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "ปิดระบบ" },
  { I18N_CONNECT_APP_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "เชื่อมต่อแอป" },
  { I18N_ALARM_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "ปลุก" },
  { I18N_NO_NOTIFICATIONS_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "ไม่มีการแจ้งเตือน" },
  { I18N_GETUP_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "ตื่น" },
  { I18N_CLICK_TO_CLOSE_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "คลิกเพื่อปิด" },
  { I18N_REMINDER_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "การเตือน" },
  { I18N_CLICK_TO_START_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "คลิกเพื่อเริ่ม" },
  { I18N_LISTENING_ID, I18N_LV_FONT_TAHOMA_10_ID, "กำลังฟัง" },
  { I18N_IN_TALK_ID, I18N_LV_FONT_TAHOMA_10_ID, "กำลังสนทนา" },
  { I18N_CLICK_TO_FINISH_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "คลิกเพื่อเสร็จสิ้น" },
  { I18N_TAP_TO_START_ID, I18N_LV_FONT_TAHOMA_12_ID, "แตะเพื่อเริ่ม" },
  { I18N_TAP_TO_START_HOME_ID, I18N_LV_FONT_TAHOMA_10_ID, "แตะเพื่อเริ่ม" },
  { I18N_HI_SAYMI_ID, I18N_LV_FONT_TAHOMA_16_ID, "สวัสดี เซย์มิ" },
  { I18N_AI_TRANSLATE_ID, I18N_LV_FONT_TAHOMA_16_ID, "แปลด้วย AI" },
  { I18N_LANGUAGE_LOCAL_ID, I18N_LV_FONT_TAHOMA_16_ID, "ภาษาไทย" },
  { 0, 0, NULL }
};

static const lv_i18n_phrase_t th_plurals_other[] = {

  { 0, 0, NULL }
};

static uint8_t th_plural_fn(int32_t num)
{
  uint32_t n = op_n(num); UNUSED(n);
  uint32_t i = op_i(n); UNUSED(i);
  uint32_t v = op_v(n); UNUSED(v);

  if ((i == 1 && v == 0)) return LV_I18N_PLURAL_TYPE_ONE;
  return LV_I18N_PLURAL_TYPE_OTHER;
}

static const lv_i18n_lang_t th_lang = {
  .locale_name = "th",
  .singulars = th_singulars,
  .plurals[LV_I18N_PLURAL_TYPE_OTHER] = th_plurals_other,
  .locale_plural_fn = th_plural_fn
};
static const lv_i18n_phrase_t ar_ae_singulars[] = {
  { I18N_RESET_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "إعادة ضبط" },
  { I18N_RESTART_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "إعادة تشغيل" },
  { I18N_SHUTDOWN_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "إيقاف التشغيل" },
  { I18N_CONNECT_APP_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "توصيل التطبيق" },
  { I18N_ALARM_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "المنبه" },
  { I18N_NO_NOTIFICATIONS_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "لا إشعارات" },
  { I18N_GETUP_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "انهض" },
  { I18N_CLICK_TO_CLOSE_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "انقر للإغلاق" },
  { I18N_REMINDER_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "تذكير" },
  { I18N_CLICK_TO_START_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "انقر للبدء" },
  { I18N_LISTENING_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_10_ID, "الاستماع" },
  { I18N_IN_TALK_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_10_ID, "في محادثة" },
  { I18N_CLICK_TO_FINISH_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "انقر للإنهاء" },
  { I18N_TAP_TO_START_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_12_ID, "اضغط للبدء" },
  { I18N_TAP_TO_START_HOME_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_10_ID, "اضغط للبدء" },
  { I18N_HI_SAYMI_ID, I18N_LV_FONT_CALIBRI_16_ID, "مرحباً، سايمي" },
  { I18N_AI_TRANSLATE_ID, I18N_LV_FONT_CALIBRI_16_ID, "الترجمة بالذكاء الاصطناعي" },
  { I18N_LANGUAGE_LOCAL_ID, I18N_LV_FONT_CALIBRI_16_ID, "العربية" },
  { 0, 0, NULL }
};

static const lv_i18n_phrase_t ar_ae_plurals_other[] = {

  { 0, 0, NULL }
};

static uint8_t ar_ae_plural_fn(int32_t num)
{
  uint32_t n = op_n(num); UNUSED(n);
  uint32_t i = op_i(n); UNUSED(i);
  uint32_t v = op_v(n); UNUSED(v);

  if ((i == 1 && v == 0)) return LV_I18N_PLURAL_TYPE_ONE;
  return LV_I18N_PLURAL_TYPE_OTHER;
}

static const lv_i18n_lang_t ar_ae_lang = {
  .locale_name = "ar_ae",
  .singulars = ar_ae_singulars,
  .plurals[LV_I18N_PLURAL_TYPE_OTHER] = ar_ae_plurals_other,
  .locale_plural_fn = ar_ae_plural_fn
};
static const lv_i18n_phrase_t vi_singulars[] = {
  { I18N_RESET_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Đặt lại" },
  { I18N_RESTART_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Khởi động lại" },
  { I18N_SHUTDOWN_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Tắt máy" },
  { I18N_CONNECT_APP_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Kết nối ứng dụng" },
  { I18N_ALARM_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Báo thức" },
  { I18N_NO_NOTIFICATIONS_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Không có thông báo" },
  { I18N_GETUP_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Thức dậy" },
  { I18N_CLICK_TO_CLOSE_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Nhấp để đóng" },
  { I18N_REMINDER_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Lời nhắc" },
  { I18N_CLICK_TO_START_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Nhấp để bắt đầu" },
  { I18N_LISTENING_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_10_ID, "Đang nghe" },
  { I18N_IN_TALK_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_10_ID, "Đang hội thoại" },
  { I18N_CLICK_TO_FINISH_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Nhấp để hoàn thành" },
  { I18N_TAP_TO_START_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_12_ID, "Chạm để bắt đầu" },
  { I18N_TAP_TO_START_HOME_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_10_ID, "Chạm để bắt đầu" },
  { I18N_HI_SAYMI_ID, I18N_LV_FONT_CALIBRI_16_ID, "Chào, Saymi" },
  { I18N_AI_TRANSLATE_ID, I18N_LV_FONT_CALIBRI_16_ID, "Dịch AI" },
  { I18N_LANGUAGE_LOCAL_ID, I18N_LV_FONT_CALIBRI_16_ID, "Tiếng Việt" },
  { 0, 0, NULL }
};

static const lv_i18n_phrase_t vi_plurals_other[] = {

  { 0, 0, NULL }
};

static uint8_t vi_plural_fn(int32_t num)
{
  uint32_t n = op_n(num); UNUSED(n);
  uint32_t i = op_i(n); UNUSED(i);
  uint32_t v = op_v(n); UNUSED(v);

  if ((i == 1 && v == 0)) return LV_I18N_PLURAL_TYPE_ONE;
  return LV_I18N_PLURAL_TYPE_OTHER;
}

static const lv_i18n_lang_t vi_lang = {
  .locale_name = "vi",
  .singulars = vi_singulars,
  .plurals[LV_I18N_PLURAL_TYPE_OTHER] = vi_plurals_other,
  .locale_plural_fn = vi_plural_fn
};
static const lv_i18n_phrase_t ms_singulars[] = {
  { I18N_RESET_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Set semula" },
  { I18N_RESTART_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Mulakan semula" },
  { I18N_SHUTDOWN_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Matikan" },
  { I18N_CONNECT_APP_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Sambungkan aplikasi" },
  { I18N_ALARM_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Penggera" },
  { I18N_NO_NOTIFICATIONS_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Tiada pemberitahuan" },
  { I18N_GETUP_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Bangun" },
  { I18N_CLICK_TO_CLOSE_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Klik untuk tutup" },
  { I18N_REMINDER_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Peringatan" },
  { I18N_CLICK_TO_START_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Klik untuk mula" },
  { I18N_LISTENING_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_10_ID, "Mendengar" },
  { I18N_IN_TALK_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_10_ID, "Sedang berbual" },
  { I18N_CLICK_TO_FINISH_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_11_ID, "Klik untuk selesai" },
  { I18N_TAP_TO_START_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_12_ID, "Sentuh untuk mula" },
  { I18N_TAP_TO_START_HOME_ID, I18N_LV_FONT_ARIAL_UNICODE_MS_10_ID, "Sentuh untuk mula" },
  { I18N_HI_SAYMI_ID, I18N_LV_FONT_CALIBRI_16_ID, "Hai, Saymi" },
  { I18N_AI_TRANSLATE_ID, I18N_LV_FONT_CALIBRI_16_ID, "Terjemahan AI" },
  { I18N_LANGUAGE_LOCAL_ID, I18N_LV_FONT_CALIBRI_16_ID, "Bahasa Melayu" },
  { 0, 0, NULL }
};

static const lv_i18n_phrase_t ms_plurals_other[] = {

  { 0, 0, NULL }
};

static uint8_t ms_plural_fn(int32_t num)
{
  uint32_t n = op_n(num); UNUSED(n);
  uint32_t i = op_i(n); UNUSED(i);
  uint32_t v = op_v(n); UNUSED(v);

  if ((i == 1 && v == 0)) return LV_I18N_PLURAL_TYPE_ONE;
  return LV_I18N_PLURAL_TYPE_OTHER;
}

static const lv_i18n_lang_t ms_lang = {
  .locale_name = "ms",
  .singulars = ms_singulars,
  .plurals[LV_I18N_PLURAL_TYPE_OTHER] = ms_plurals_other,
  .locale_plural_fn = ms_plural_fn
};
const lv_i18n_language_pack_t lv_i18n_language_pack[] = {
  &zh_cn_lang,
  &en_lang,
  &zh_tw_lang,
  &ko_lang,
  &fr_lang,
  &de_lang,
  &it_lang,
  &pt_lang,
  &es_lang,
  &ru_lang,
  &tr_lang,
  &th_lang,
  &ar_ae_lang,
  &vi_lang,
  &ms_lang,
NULL // End mark
};
////////////////////////////////////////////////////////////////////////////////

// Internal state
static const lv_i18n_language_pack_t * current_lang_pack;
static const lv_i18n_lang_t * current_lang;


/**
* Reset internal state. For testing.
*/
void __lv_i18n_reset(void)
{
  current_lang_pack = NULL;
  current_lang = NULL;
}

/**
* Set the languages for internationalization
* @param langs pointer to the array of languages. (Last element has to be `NULL`)
*/
int lv_i18n_init(const lv_i18n_language_pack_t * langs)
{
  if(langs == NULL) return -1;
  if(langs[0] == NULL) return -1;

  current_lang_pack = langs;
  current_lang = langs[0];     /*Automatically select the first language*/
  return 0;
  }

  /**
  * Change the localization (language)
  * @param l_name name of the translation locale to use. E.g. "en-GB"
  */
  int lv_i18n_set_locale(const char * l_name)
  {
  if(current_lang_pack == NULL) return -1;

  uint16_t i;

  for(i = 0; current_lang_pack[i] != NULL; i++) {
    // Found -> finish
    if(strcmp(current_lang_pack[i]->locale_name, l_name) == 0) {
      current_lang = current_lang_pack[i];
      return 0;
    }
  }

  return -1;
}

static uint16_t __lv_i18n_get_msg_id_by_name(const char * msg_name)
{
  if(msg_name == NULL) return 0xFFFF;

  for(uint16_t i = 0; msg_mapping[i].msg_name != NULL; i++) {
    if(strcmp(msg_mapping[i].msg_name, msg_name) == 0) {
      return msg_mapping[i].msg_id;
    }
  }

  return 0xFFFF; // Not found
}

static const char * __lv_i18n_get_text_core(const lv_i18n_phrase_t * trans, uint16_t msg_id)
{
  uint16_t i;
  for(i = 0; trans[i].translation != NULL; i++) {
    if(trans[i].msg_id == msg_id) {
      /*The msg_id has found. Check the translation*/
      if(trans[i].translation) return trans[i].translation;
    }
  }

  return NULL;
}


/**
* Get the translation from a message name
* @param msg_name message name
* @return the translation of `msg_name` on the set local
*/
const char * lv_i18n_get_text(const char * msg_name)
{
  if(current_lang == NULL) return msg_name;

  uint16_t msg_id = __lv_i18n_get_msg_id_by_name(msg_name);
  if(msg_id == 0xFFFF) return msg_name; // Message not found

  const lv_i18n_lang_t * lang = current_lang;
  const char * txt;

  // Search in current locale
  if(lang->singulars != NULL) {
    txt = __lv_i18n_get_text_core(lang->singulars, msg_id);
    if (txt != NULL) return txt;
  }

  // Try to fallback
  if(lang == current_lang_pack[0]) return msg_name;
  lang = current_lang_pack[0];

  // Repeat search for default locale
  if(lang->singulars != NULL) {
    txt = __lv_i18n_get_text_core(lang->singulars, msg_id);
    if (txt != NULL) return txt;
  }

  return msg_name;
}

/**
* Get the translation from a message name and apply the language's plural rule to get correct form
* @param msg_name message name
* @param num an integer to select the correct plural form
* @return the translation of `msg_name` on the set local
*/
const char * lv_i18n_get_text_plural(const char * msg_name, int32_t num)
{
  if(current_lang == NULL) return msg_name;

  uint16_t msg_id = __lv_i18n_get_msg_id_by_name(msg_name);
  if(msg_id == 0xFFFF) return msg_name; // Message not found

  const lv_i18n_lang_t * lang = current_lang;
  const char * txt;
  lv_i18n_plural_type_t ptype;

  // Search in current locale
  if(lang->locale_plural_fn != NULL) {
    ptype = lang->locale_plural_fn(num);

    if(lang->plurals[ptype] != NULL) {
      txt = __lv_i18n_get_text_core(lang->plurals[ptype], msg_id);
      if (txt != NULL) return txt;
    }
  }

  // Try to fallback
  if(lang == current_lang_pack[0]) return msg_name;
  lang = current_lang_pack[0];

  // Repeat search for default locale
  if(lang->locale_plural_fn != NULL) {
    ptype = lang->locale_plural_fn(num);

    if(lang->plurals[ptype] != NULL) {
      txt = __lv_i18n_get_text_core(lang->plurals[ptype], msg_id);
      if (txt != NULL) return txt;
    }
  }

  return msg_name;
}

static const lv_font_t * __lv_i18n_get_font_by_id(uint16_t font_id)
{
  for(uint16_t i = 0; font_mapping[i].font_ptr != NULL; i++) {
    if(font_mapping[i].font_id == font_id) {
      return font_mapping[i].font_ptr;
    }
  }

  return NULL;
}

/*
* Get the font for a message name
* @param msg_name message name
*/
const lv_font_t * lv_i18n_get_font(const char * msg_name)
{
  if(current_lang == NULL) return NULL;

  uint16_t msg_id = __lv_i18n_get_msg_id_by_name(msg_name);
  if(msg_id == 0xFFFF) return NULL; // Message not found

  const lv_i18n_lang_t * lang = current_lang;
  const lv_font_t * font = NULL;

  // Search in current locale singulars
  if(lang->singulars != NULL) {
    for(uint16_t i = 0; lang->singulars[i].translation != NULL; i++) {
      if(lang->singulars[i].msg_id == msg_id) {
        font = __lv_i18n_get_font_by_id(lang->singulars[i].font_id);
        return font;
      }
    }
  }

  // Search in current locale plurals for type ONE
  if(lang->plurals[LV_I18N_PLURAL_TYPE_ONE] != NULL) {
    for(uint16_t i = 0; lang->plurals[LV_I18N_PLURAL_TYPE_ONE][i].translation != NULL; i++) {
      if(lang->plurals[LV_I18N_PLURAL_TYPE_ONE][i].msg_id == msg_id) {
        font = __lv_i18n_get_font_by_id(lang->plurals[LV_I18N_PLURAL_TYPE_ONE][i].font_id);
        return font;
      }
    }
  }

  // Search in current locale plurals for type OTHER
  if(lang->plurals[LV_I18N_PLURAL_TYPE_OTHER] != NULL) {
    for(uint16_t i = 0; lang->plurals[LV_I18N_PLURAL_TYPE_OTHER][i].translation != NULL; i++) {
      if(lang->plurals[LV_I18N_PLURAL_TYPE_OTHER][i].msg_id == msg_id) {
        font = __lv_i18n_get_font_by_id(lang->plurals[LV_I18N_PLURAL_TYPE_OTHER][i].font_id);
        return font;
      }
    }
  }

  return NULL;
}

/**
* Get the name of the currently used locale.
* @return name of the currently used locale. E.g. "en-GB"
*/
const char * lv_i18n_get_current_locale(void)
{
  if(!current_lang) return NULL;
  return current_lang->locale_name;
}

/** 
 * Get the default locale
 * @return the default locale. E.g. "en_GB"
 */
GUI_WEAK const char * lv_i18n_get_default_locale(void)
{
  return "zh_cn";
}
