#ifndef MORSE_TEST_API_H
#define MORSE_TEST_API_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef enum {KEY_0,KEY_1,KEY_2,KEY_3,KEY_4,KEY_5,KEY_6,KEY_7,KEY_8,KEY_9,
              KEY_ACT_MENU,KEY_ACT_UP,KEY_ACT_DOWN,KEY_ACT_EXIT,KEY_OTHER} KEY_Code_t;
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
extern uint32_t gAppsUptimeMs;
const void *SYS_Feature(uint16_t,uint16_t);
static inline int KEY_Digit(KEY_Code_t k) { return k<=KEY_9?(int)k:-1; }
void Clear(const char *,const char *);
void UI_PrintString(const char *,uint8_t,uint8_t,uint16_t,uint16_t,uint8_t);
void ST7735S_FillRect(uint8_t,uint8_t,uint8_t,uint8_t,uint16_t);
#define USER_APP(name,en,ke,ti,le,help) _Static_assert(sizeof(name)<=13,"name too long")
#endif
