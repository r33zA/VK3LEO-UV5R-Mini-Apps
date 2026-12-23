/* MORSE LIGHT: optical Morse quick messages. Original MIT implementation. */
#include "app/userapp.h"

#define APP_VERSION "0.5"
#define APP_AUTHOR "@r33zA"
#define APP_SYSTEM "1.0.26"
#define UNIT_MS 150u
#define MAX_MESSAGE 40u
#define COUNT(a) (sizeof(a)/sizeof((a)[0]))

typedef enum { HOME, QUICK, EDIT, CONFIRM, SEND, RESULT, ABOUT } Screen;
typedef enum { WAIT_MARK, MARK } Phase;
typedef enum { FINISHED, STOPPED, INTERRUPTED } Outcome;
typedef struct { const char *text; bool distress; } Preset;

static const Preset presets[] = {
    {"SOS", true}, {"NEED HELP", false}, {"I AM OK", false},
    {"WAIT HERE", false}, {"YES", false}, {"NO", false},
    {"THANK YOU", false}, {"TEST", false}, {"G'DAY MATE", false}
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
static const char *const home_rows[] = {"1 QUICK SEND", "2 NEW MESSAGE", "3 ABOUT"};
static const char sos_group[] = "...---...";

static const LightFeature_t *lamp;
static Screen screen;
static Phase phase;
static Outcome outcome;
static unsigned home_pos, preset_pos, letter_pos, element_pos;
static const char *pattern;
static uint32_t due;
static bool dirty, lit, started, custom, send_frame, clear_pending;
static char message[MAX_MESSAGE+1];
static TextEntry_t editor;
static const char *edit_error;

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
static const char *selected_text(void)
{
    return custom?message:presets[preset_pos].text;
}
static bool distress(void)
{
    if(!custom) return presets[preset_pos].distress;
    return message[0]=='S' && message[1]=='O' && message[2]=='S' && !message[3];
}
/* Validate before changing the draft; no unsupported characters are silently
 * skipped. Only surrounding spaces are removed on a successful review. */
static const char *validate_message(void)
{
    unsigned n=0, first=0;
    while(n<MAX_MESSAGE && message[n]) {
        if(message[n]!=' ' && !morse(message[n])) return "UNSUPPORTED SYMBOL";
        ++n;
    }
    while(first<n && message[first]==' ') ++first;
    while(n>first && message[n-1]==' ') --n;
    if(n==first) return "ENTER SOME TEXT";
    unsigned len=n-first;
    for(unsigned i=0;i<len;++i) {
        char c=message[first+i];
        message[i]=(c>='a' && c<='z')?(char)(c-'a'+'A'):c;
    }
    message[len]=0;
    return 0;
}
static void set_lamp(bool on)
{
    if(lamp) lamp->flashlight(on);
    lit=on && lamp!=0;
}
static void show(Screen next)
{
    screen=next;
    send_frame=false;
    dirty=true;
}
static void open_editor(void)
{
    custom=true;
    clear_pending=false;
    edit_error=0;
    TEXT_Start(&editor,message,MAX_MESSAGE,TEXT_FREE);
    show(EDIT);
}
static bool begin_send(void)
{
    if(!lamp || screen!=CONFIRM) return false;
    letter_pos=element_pos=0;
    pattern=distress()?sos_group:morse(selected_text()[0]);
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
            const char *msg=selected_text();
            if(distress()) { end_send(FINISHED); return; }
            unsigned gap=3;
            ++letter_pos;
            while(msg[letter_pos]==' ') { gap=7; ++letter_pos; }
            if(!msg[letter_pos]) { end_send(FINISHED); return; }
            pattern=morse(msg[letter_pos]);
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
/* Up to 40 characters, split into two complete 20-column display rows. */
static void message_rows(unsigned first,const char *msg,uint16_t color)
{
    char line[21];
    for(unsigned r=0;r<2;++r) {
        unsigned n=0;
        while(n<20 && *msg) line[n++]=*msg++;
        line[n]=0;
        row(first+r,line,color,false);
    }
}
/* Use a fixed-width background overwrite for the changing send rows.
 * Keep the message, header and footer intact between optical transitions. */
static void send_row(unsigned r,const char *str,uint16_t fg)
{
    char line[21];
    unsigned n=0;
    while(n<20 && *str) line[n++]=*str++;
    while(n<20) line[n++]=' ';
    line[n]=0;
    row(r,line,fg,false);
}
static void draw(void)
{
    const char *msg=selected_text();
    bool sos=distress();
    if(screen==HOME) {
        Clear("MORSE LIGHT","");
        for(unsigned i=0;i<COUNT(home_rows);++i)
            row(i,home_rows[i],COLOR_TEXT,i==home_pos);
        row(6,lamp?"TORCH API READY":"NO LIGHT API",lamp?COLOR_DIM:COLOR_WARN,false);
        row(7,"NO RF TRANSMISSION",COLOR_DIM,false);
        footer("1-3 MENU OPEN EXIT");
    } else if(screen==QUICK) {
        Clear("QUICK SEND","");
        for(unsigned i=0;i<COUNT(presets);++i) {
            char label[20];
            unsigned n=0;
            label[n++]=(char)('1'+i); label[n++]=' ';
            for(const char *c=presets[i].text;*c;++c) label[n++]=*c;
            label[n]=0;
            row(i,label,presets[i].distress?COLOR_WARN:COLOR_TEXT,i==preset_pos);
        }
        footer("1-9 MENU OPEN EXIT");
    } else if(screen==EDIT && clear_pending) {
        Clear("CLEAR DRAFT","");
        row(0,"DELETE ALL TEXT?",COLOR_WARN,false);
        message_rows(2,message,COLOR_TEXT);
        row(5,"MENU CLEAR ALL",COLOR_WARN,false);
        row(6,"EXIT CANCEL",COLOR_DIM,false);
        footer("MENU CLEAR EXIT BACK");
    } else if(screen==EDIT) {
        char display[MAX_MESSAGE+1];
        unsigned n=0;
        while(n<editor.len && n<MAX_MESSAGE) { display[n]=message[n]; ++n; }
        if(n<MAX_MESSAGE) display[n++]='_';
        display[n]=0;
        Clear("NEW MESSAGE","");
        row(0,editor.numbers?"MODE 123":"MODE ABC",COLOR_INFO,false);
        message_rows(1,display,COLOR_TEXT);
        char count[8]={(char)('0'+editor.len/10),(char)('0'+editor.len%10),'/', '4','0',0};
        row(3,count,COLOR_DIM,false);
        row(4,"2-9 ABC  0 SPACE",COLOR_DIM,false);
        row(5,"1 PUNCT  # ABC/123",COLOR_DIM,false);
        row(6,"* DEL  UP/DN CHAR",COLOR_DIM,false);
        row(7,"A/B CLEAR ALL",COLOR_INFO,false);
        if(edit_error) row(8,edit_error,COLOR_WARN,false);
        footer("MENU NEXT EXIT BACK");
    } else if(screen==CONFIRM) {
        Clear("CONFIRM SEND","");
        message_rows(0,msg,sos?COLOR_WARN:COLOR_INFO);
        if(sos) {
            row(2,sos_group,COLOR_INFO,false);
            row(3,"DISTRESS ONLY",COLOR_WARN,false);
            row(4,"CALL EMERGENCY SVCS",COLOR_WARN,false);
        } else {
            row(3,custom?"CUSTOM MESSAGE":"QUICK MESSAGE",COLOR_DIM,false);
            row(4,"TORCH / NO RF",COLOR_DIM,false);
        }
        row(5,"8 WPM / ONCE",COLOR_TEXT,false);
        row(6,"150 MS DOT",COLOR_DIM,false);
        row(7,lamp?"MENU TO START":"LIGHT API REQUIRED",lamp?COLOR_INFO:COLOR_WARN,false);
        footer(lamp?"MENU SEND  EXIT":"EXIT BACK");
    } else if(screen==SEND) {
        char symbol[2]={pattern[element_pos],0};
        char letter[2]={msg[letter_pos],0};
        if(!send_frame) {
            Clear("SENDING","");
            message_rows(0,msg,sos?COLOR_WARN:COLOR_INFO);
            row(7,"8 WPM / ONCE",COLOR_TEXT,false);
            footer("MENU / EXIT STOP");
            send_frame=true;
        }
        send_row(2,sos?"SOS GROUP":letter,COLOR_TEXT);
        send_row(3,pattern,COLOR_INFO);
        send_row(4,symbol,COLOR_DIM);
        send_row(6,lit?"TORCH ON":"TORCH OFF",lit?COLOR_INFO:COLOR_DIM);
    } else if(screen==RESULT) {
        Clear("MORSE LIGHT","");
        row(0,outcome==FINISHED?"MESSAGE COMPLETE":outcome==STOPPED?"SEND STOPPED":"SEND INTERRUPTED",
            outcome==FINISHED?COLOR_INFO:COLOR_WARN,false);
        message_rows(2,msg,COLOR_TEXT);
        row(4,"TORCH OFF",COLOR_DIM,false);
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
    custom=false; clear_pending=false; message[0]=0; edit_error=0;
    phase=WAIT_MARK; outcome=STOPPED;
    set_lamp(false);
    show(HOME);
}
static void leave(void)
{
    if(screen==EDIT) TEXT_End();
    clear_pending=false;
    set_lamp(false);
    started=false;
    pattern=0;
    lamp=0;
    screen=HOME;
}
static AppsResult_t key(KEY_Code_t k)
{
    int digit=KEY_Digit(k);
    if(screen==EDIT) {
        /* Held * belongs to the firmware key lock. Use the spare A/B
         * key and confirm before discarding the draft. */
        if(clear_pending) {
            if(k==KEY_ACT_MENU) {
                bool numbers=editor.numbers;
                TEXT_End();
                memset(message,0,sizeof message);
                TEXT_Start(&editor,message,MAX_MESSAGE,TEXT_FREE);
                editor.numbers=numbers;
                edit_error=0;
                clear_pending=false;
                dirty=true;
            } else if(k==KEY_ACT_EXIT || k==KEY_ACT_AB) {
                clear_pending=false;
                dirty=true;
            }
            return APPS_STAY;
        }
        if(k==KEY_ACT_AB) {
            if(editor.len) { clear_pending=true; dirty=true; }
            return APPS_STAY;
        }
        TextResult_t result=TEXT_Key(&editor,k,gAppsUptimeMs);
        edit_error=0;
        if(result==TEXT_DONE) {
            edit_error=validate_message();
            if(edit_error) TEXT_Start(&editor,message,MAX_MESSAGE,TEXT_FREE);
            else show(CONFIRM);
        } else if(result==TEXT_CANCEL) show(HOME);
        dirty=true;
        return APPS_STAY;
    }
    if(screen==SEND) {
        if(k==KEY_ACT_EXIT || k==KEY_ACT_MENU) end_send(STOPPED);
        return APPS_STAY;
    }
    if(k==KEY_ACT_EXIT) {
        if(screen==HOME) { set_lamp(false); return APPS_EXIT; }
        if(screen==CONFIRM || screen==RESULT) {
            if(custom) open_editor();
            else show(QUICK);
        }
        else show(HOME);
        return APPS_STAY;
    }
    if(screen==HOME) {
        if(k==KEY_ACT_UP && home_pos>0) { --home_pos; dirty=true; }
        else if(k==KEY_ACT_DOWN && home_pos+1<COUNT(home_rows)) { ++home_pos; dirty=true; }
        else if(k==KEY_ACT_MENU || (digit>=1 && digit<=3)) {
            if(digit>=1 && digit<=3) home_pos=(unsigned)(digit-1);
            if(home_pos==0) { custom=false; show(QUICK); }
            else if(home_pos==1) open_editor();
            else show(ABOUT);
        }
    } else if(screen==QUICK) {
        if(k==KEY_ACT_UP && preset_pos>0) { --preset_pos; dirty=true; }
        else if(k==KEY_ACT_DOWN && preset_pos+1<COUNT(presets)) { ++preset_pos; dirty=true; }
        else if(k==KEY_ACT_MENU || (digit>=1 && digit<=9)) {
            if(digit>=1 && digit<=9) preset_pos=(unsigned)(digit-1);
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
         "1 QUICK SEND\n2 NEW MESSAGE\n3 ABOUT\nUP/DN SELECT\n1-9 PICK MESSAGE\nA/B CLEAR DRAFT\nMENU REVIEW/SEND\nMENU/EXIT STOP\nEXIT BACK/LEAVE");
