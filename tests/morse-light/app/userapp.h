#ifndef MORSE_TEST_API_H
#define MORSE_TEST_API_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
typedef enum {KEY_0,KEY_1,KEY_2,KEY_3,KEY_4,KEY_5,KEY_6,KEY_7,KEY_8,KEY_9,
              KEY_ACT_MENU,KEY_ACT_UP,KEY_ACT_DOWN,KEY_ACT_EXIT,KEY_OTHER,KEY_HASH,KEY_STAR,KEY_ACT_AB} KEY_Code_t;
typedef enum {APPS_STAY,APPS_EXIT} AppsResult_t;
enum {COLOR_INFO,COLOR_ACCENT,COLOR_TEXT,COLOR_DIM,COLOR_FAINT,COLOR_BG,COLOR_WARN};
typedef struct {
    uint16_t size,rev;
    void (*flashlight)(bool);
    void (*backlight)(bool);
    void (*led)(bool,bool);
    void (*level)(uint8_t,uint8_t);
} LightFeature_t;
#define SYS_FEATURE_LIGHT 7u
#define SYS_FEATURE_STORE 6u
typedef struct {
    uint16_t size,rev;
    uint32_t (*load)(uint32_t,void *,uint32_t);
    uint32_t (*save)(uint32_t,const void *,uint32_t);
    uint32_t (*capacity)(void);
} StorageFeature_t;
extern uint32_t gAppsUptimeMs;
const void *SYS_Feature(uint16_t,uint16_t);
static inline int KEY_Digit(KEY_Code_t k) { return k<=KEY_9?(int)k:-1; }
void Clear(const char *,const char *);
void UI_PrintString(const char *,uint8_t,uint8_t,uint16_t,uint16_t,uint8_t);
void ST7735S_FillRect(uint8_t,uint8_t,uint8_t,uint8_t,uint16_t);
typedef enum {TEXT_CALL,TEXT_NAME,TEXT_FREE} TextKind_t;
typedef enum {TEXT_EDITING,TEXT_DONE,TEXT_CANCEL} TextResult_t;
typedef struct {char *buf; uint8_t max,len,kind; bool numbers; int8_t tap_key; uint8_t tap_i; uint32_t tap_ms;} TextEntry_t;
void TEXT_Start(TextEntry_t *,char *,uint8_t,TextKind_t);
TextResult_t TEXT_Key(TextEntry_t *,KEY_Code_t,uint32_t);
void TEXT_Line(const TextEntry_t *,char *,uint8_t);
void TEXT_End(void);
#define USER_APP(name,en,ke,ti,le,help) _Static_assert(sizeof(name)<=13,"name too long")
#endif
