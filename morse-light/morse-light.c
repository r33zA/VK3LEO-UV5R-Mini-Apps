/* MORSE LIGHT: optical Morse quick messages. Original MIT implementation. */
#include "app/userapp.h"

#define APP_VERSION "0.1"
#define APP_AUTHOR "@r33zA"
#define APP_SYSTEM "1.0.26"
#define UNIT_MS 150u
#define COUNT(a) (sizeof(a)/sizeof((a)[0]))

typedef enum { HOME, QUICK, CONFIRM, SEND, RESULT, ABOUT } Screen;
typedef enum { WAIT_MARK, MARK } Phase;
typedef enum { FINISHED, STOPPED, INTERRUPTED } Outcome;
typedef struct { const char *text; bool distress; } Preset;

static const Preset presets[] = {
    {"SOS", true}, {"NEED HELP", false}, {"I AM OK", false},
    {"WAIT HERE", false}, {"YES", false}, {"NO", false},
    {"THANK YOU", false}, {"TEST", false}
};
static const char *const alphabet[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---",
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",
    "..-", "...-", ".--", "-..-", "-.--", "--.."
};
static const char *const numerals[] = {
    "-----", ".----", "..---", "...--", "....-", ".....",
    "-....", "--...", "---..", "----."
};
static const char *const home_rows[] = {"1 QUICK SEND", "2 ABOUT"};
static const char sos_group[] = "...---...";

static const LightFeature_t *lamp;
static Screen screen;
static Phase phase;
static Outcome outcome;
static unsigned home_pos, preset_pos, letter_pos, element_pos;
static const char *pattern;
static uint32_t due;
static bool dirty, lit, started;

static const char *morse(char c)
{
    if(c>='a' && c<='z') c=(char)(c-'a'+'A');
    if(c>='A' && c<='Z') return alphabet[c-'A'];
    if(c>='0' && c<='9') return numerals[c-'0'];
    switch(c) {
    case '.': return ".-.-.-";
    case ',': return "--..--";
    case '?': return "..--..";
    case '/': return "-..-.";
    case '-': return "-....-";
    case '+': return ".-.-.";
    case '=': return "-...-";
    case '(': return "-.--.";
    case ')': return "-.--.-";
    case ':': return "---...";
    case '\'': return ".----.";
    default: return 0;
    }
}
static void set_lamp(bool on)
{
    if(lamp) lamp->flashlight(on);
    lit=on && lamp!=0;
}
static void show(Screen next)
{
    screen=next;
    dirty=true;
}
static bool begin_send(void)
{
    if(!lamp || screen!=CONFIRM) return false;
    letter_pos=element_pos=0;
    pattern=presets[preset_pos].distress?sos_group:morse(presets[preset_pos].text[0]);
    if(!pattern) return false;
    phase=WAIT_MARK;
    started=false;
    due=gAppsUptimeMs;
    set_lamp(false);
    show(SEND);
    return true;
}
static void end_send(Outcome why)
{
    set_lamp(false);
    started=false;
    pattern=0;
    outcome=why;
    show(RESULT);
}
/* No busy waits or catch-up pulses: each deadline is measured from the
 * actual transition, preserving minimum element/gap lengths on late ticks. */
static void advance(uint32_t now)
{
    if(screen!=SEND || (uint32_t)(now-due)>=0x80000000u) return;
    started=true;
    if(phase==WAIT_MARK) {
        set_lamp(true);
        phase=MARK;
        due=now+UNIT_MS*(pattern[element_pos]=='-'?3u:1u);
    } else {
        set_lamp(false);
        if(pattern[element_pos+1]) {
            ++element_pos;
            due=now+UNIT_MS;
        } else {
            const Preset *p=&presets[preset_pos];
            if(p->distress) { end_send(FINISHED); return; }
            unsigned gap=3;
            ++letter_pos;
            while(p->text[letter_pos]==' ') { gap=7; ++letter_pos; }
            if(!p->text[letter_pos]) { end_send(FINISHED); return; }
            pattern=morse(p->text[letter_pos]);
            if(!pattern) { end_send(INTERRUPTED); return; }
            element_pos=0;
            due=now+UNIT_MS*gap;
        }
        phase=WAIT_MARK;
    }
    dirty=true;
}
static void row(unsigned r,const char *str,uint16_t fg,bool chosen)
{
    uint8_t y=(uint8_t)(16u+11u*r);
    uint16_t bg=chosen?COLOR_ACCENT:COLOR_BG;
    if(chosen) ST7735S_FillRect(0,(uint8_t)(y-1),124,11,bg);
    UI_PrintString(str,2,y,chosen?COLOR_TEXT:fg,bg,1);
}
static void footer(const char *str)
{
    ST7735S_FillRect(0,113,128,1,COLOR_FAINT);
    UI_PrintString(str,2,118,COLOR_TEXT,COLOR_BG,1);
}
static void draw(void)
{
    const Preset *p=&presets[preset_pos];
    if(screen==HOME) {
        Clear("MORSE LIGHT","");
        row(0,"OPTICAL SIGNALLING",COLOR_INFO,false);
        for(unsigned i=0;i<COUNT(home_rows);++i)
            row(i+2,home_rows[i],COLOR_TEXT,i==home_pos);
        row(6,lamp?"TORCH API READY":"NO LIGHT API",lamp?COLOR_DIM:COLOR_WARN,false);
        row(7,"NO RF TRANSMISSION",COLOR_DIM,false);
        footer("1-2 MENU OPEN EXIT");
    } else if(screen==QUICK) {
        Clear("QUICK SEND","");
        row(0,"SELECT A MESSAGE",COLOR_INFO,false);
        for(unsigned i=0;i<COUNT(presets);++i) {
            char label[20];
            unsigned n=0;
            label[n++]=(char)('1'+i); label[n++]=' ';
            for(const char *c=presets[i].text;*c;++c) label[n++]=*c;
            label[n]=0;
            row(i+1,label,presets[i].distress?COLOR_WARN:COLOR_TEXT,i==preset_pos);
        }
        footer("1-8 MENU OPEN EXIT");
    } else if(screen==CONFIRM) {
        Clear("CONFIRM SEND","");
        row(0,p->text,p->distress?COLOR_WARN:COLOR_INFO,false);
        if(p->distress) {
            row(1,sos_group,COLOR_INFO,false);
            row(2,"DISTRESS ONLY",COLOR_WARN,false);
            row(3,"CALL 000 IF POSSIBLE",COLOR_WARN,false);
        } else {
            row(1,"TORCH / NO RF",COLOR_DIM,false);
        }
        row(5,"8 WPM / ONCE",COLOR_TEXT,false);
        row(6,"150 MS DOT",COLOR_DIM,false);
        row(7,lamp?"MENU TO START":"LIGHT API REQUIRED",lamp?COLOR_INFO:COLOR_WARN,false);
        footer(lamp?"MENU SEND  EXIT":"EXIT BACK");
    } else if(screen==SEND) {
        char symbol[2]={pattern[element_pos],0};
        char letter[2]={p->text[letter_pos],0};
        Clear("SENDING","");
        row(0,p->text,p->distress?COLOR_WARN:COLOR_INFO,false);
        row(2,p->distress?"SOS GROUP":letter,COLOR_TEXT,false);
        row(3,pattern,COLOR_INFO,false);
        row(4,symbol,COLOR_DIM,false);
        row(6,lit?"TORCH ON":"TORCH OFF",lit?COLOR_INFO:COLOR_DIM,false);
        row(7,"8 WPM / ONCE",COLOR_TEXT,false);
        footer("MENU / EXIT STOP");
    } else if(screen==RESULT) {
        Clear("MORSE LIGHT","");
        row(0,outcome==FINISHED?"MESSAGE COMPLETE":outcome==STOPPED?"SEND STOPPED":"SEND INTERRUPTED",
            outcome==FINISHED?COLOR_INFO:COLOR_WARN,false);
        row(2,p->text,COLOR_TEXT,false);
        row(4,"TORCH OFF",COLOR_DIM,false);
        row(6,"MENU REVIEW AGAIN",COLOR_TEXT,false);
        footer("MENU REVIEW  EXIT");
    } else {
        Clear("ABOUT","");
        row(0,("MORSE LIGHT " APP_VERSION),COLOR_INFO,false);
        row(1,"BY VK3LEO / R33ZA",COLOR_TEXT,false);
        row(3,"OPTICAL MORSE",COLOR_TEXT,false);
        row(4,"ITU TIMING RATIOS",COLOR_TEXT,false);
        row(5,"8 WPM / 150 MS DOT",COLOR_DIM,false);
        row(7,"DEVELOPMENT PREVIEW",COLOR_WARN,false);
        footer("EXIT BACK");
    }
}
static void enter(void)
{
    const LightFeature_t *f=(const LightFeature_t *)SYS_Feature(SYS_FEATURE_LIGHT,1);
    lamp=(f && f->rev>=1 && f->size>=offsetof(LightFeature_t,flashlight)+sizeof(f->flashlight)
          && f->flashlight)?f:0;
    home_pos=preset_pos=letter_pos=element_pos=0;
    pattern=0; started=false; due=0;
    phase=WAIT_MARK; outcome=STOPPED;
    set_lamp(false);
    show(HOME);
}
static void leave(void)
{
    set_lamp(false);
    started=false;
    pattern=0;
    lamp=0;
    screen=HOME;
}
static AppsResult_t key(KEY_Code_t k)
{
    int digit=KEY_Digit(k);
    if(screen==SEND) {
        if(k==KEY_ACT_EXIT || k==KEY_ACT_MENU) end_send(STOPPED);
        return APPS_STAY;
    }
    if(k==KEY_ACT_EXIT) {
        if(screen==HOME) { set_lamp(false); return APPS_EXIT; }
        if(screen==CONFIRM || screen==RESULT) show(QUICK);
        else show(HOME);
        return APPS_STAY;
    }
    if(screen==HOME) {
        if(k==KEY_ACT_UP && home_pos>0) { --home_pos; dirty=true; }
        else if(k==KEY_ACT_DOWN && home_pos+1<COUNT(home_rows)) { ++home_pos; dirty=true; }
        else if(k==KEY_ACT_MENU || (digit>=1 && digit<=2)) {
            if(digit>=1 && digit<=2) home_pos=(unsigned)(digit-1);
            show(home_pos==0?QUICK:ABOUT);
        }
    } else if(screen==QUICK) {
        if(k==KEY_ACT_UP && preset_pos>0) { --preset_pos; dirty=true; }
        else if(k==KEY_ACT_DOWN && preset_pos+1<COUNT(presets)) { ++preset_pos; dirty=true; }
        else if(k==KEY_ACT_MENU || (digit>=1 && digit<=8)) {
            if(digit>=1 && digit<=8) preset_pos=(unsigned)(digit-1);
            show(CONFIRM);
        }
    } else if(screen==CONFIRM && k==KEY_ACT_MENU) {
        (void)begin_send();
    } else if(screen==RESULT && k==KEY_ACT_MENU) {
        show(CONFIRM);
    }
    return APPS_STAY;
}
static AppsResult_t tick(bool full)
{
    /* A full redraw after signalling started may mean the core took over
     * (call/help). Fail dark rather than resume a partly sent signal. */
    if(full && screen==SEND && started) end_send(INTERRUPTED);
    advance(gAppsUptimeMs);
    if(full || dirty) { draw(); dirty=false; }
    return APPS_STAY;
}
USER_APP("MORSE LIGHT", enter, key, tick, leave,
         "1 QUICK SEND\n2 ABOUT\nUP/DN SELECT\n1-8 PICK MESSAGE\nMENU REVIEW/SEND\nMENU/EXIT STOP\nEXIT BACK/LEAVE");
