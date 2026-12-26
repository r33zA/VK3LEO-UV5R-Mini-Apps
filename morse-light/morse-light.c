/* MORSE LIGHT: optical Morse quick messages. Original MIT implementation. */
#include "app/userapp.h"

#define APP_VERSION "1.1"
#define APP_AUTHOR "@r33zA"
#define APP_SYSTEM "1.0.26"
#define MAX_MESSAGE 40u
#define SLOT_COUNT 5u
#define STORE_KEY 0x314c4d56u /* fixed record format tag */
#define COUNT(a) (sizeof(a)/sizeof((a)[0]))

typedef enum { HOME, QUICK, EDIT, CONFIRM, SEND, RESULT, ABOUT, MY, SLOT, PICK, SAVE_CHECK, DELETE_CHECK, SETTINGS } Screen;
typedef enum { WAIT_MARK, MARK, WAIT_REPEAT } Phase;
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
static const char *const home_rows[] = {"1 QUICK SEND", "2 NEW MESSAGE", "3 MY MESSAGES", "4 SETTINGS", "5 ABOUT"};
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
static const char *notice;
static uint32_t notice_until;
#define NOTICE_MS 2000u
/* Stable byte-only record: 4-byte marker, five NUL-terminated slots,
 * and reserved bytes for future settings. No target-dependent padding. */
typedef struct {
    uint8_t marker[4];
    char slots[SLOT_COUNT][MAX_MESSAGE+1];
    uint8_t reserved[15];
} SavedRecord;
_Static_assert(sizeof(SavedRecord)==224,"saved layout");
_Static_assert(sizeof(SavedRecord)<=256,"revision 1 storage limit");
static SavedRecord saved;
static union { SavedRecord record; uint8_t bytes[sizeof(SavedRecord)+1]; } pending;
static const StorageFeature_t *store;
static unsigned slot_pos, action_pos, pick_pos;
static bool saved_source, editing_slot, from_pick;
static char work[MAX_MESSAGE+1];
static const char *store_error;
static const uint8_t record_marker[4]={'M','L','0','1'};

/* Settings are stored in the existing reserved bytes, not a new record.
 * v0.6 records have all zero reserved bytes and load with defaults. */
typedef struct { uint8_t speed,repeat,gap; } Settings;
static const uint8_t speeds[]={5,8,10,12,15,20};
static const uint8_t repeats[]={1,2,3,5,0}; /* 0 = continuous */
static const uint8_t gaps[]={3,5,10};
static const Settings defaults={1,0,1};
static Settings settings,staged;
static unsigned settings_pos;
static bool settings_error;
static unsigned pass_no, total_passes, gap_seconds, remaining_gap;
static uint32_t dot_ms, repeat_ms;
static unsigned previous_bar;
static char send_cache[8][21];
static uint16_t send_colors[8];
static bool valid_settings(Settings v)
{
    return v.speed<COUNT(speeds) && v.repeat<COUNT(repeats) && v.gap<COUNT(gaps);
}
static bool equal_settings(Settings a,Settings b)
{
    return a.speed==b.speed && a.repeat==b.repeat && a.gap==b.gap;
}
static void load_settings(void)
{
    settings=defaults;
    if(saved.reserved[0]==1) {
        Settings v={saved.reserved[1],saved.reserved[2],saved.reserved[3]};
        if(valid_settings(v)) settings=v;
    }
}
static bool save_settings(void)
{
    if(!valid_settings(staged)) return false;
    if(equal_settings(settings,staged)) return true;
    if(store) {
        pending.record=saved;
        pending.record.reserved[0]=1;
        pending.record.reserved[1]=staged.speed;
        pending.record.reserved[2]=staged.repeat;
        pending.record.reserved[3]=staged.gap;
        if(store->save(STORE_KEY,&pending.record,sizeof pending.record)!=sizeof pending.record)
            return false;
        saved=pending.record;
    }
    settings=staged;
    return true;
}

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
    return saved_source?saved.slots[slot_pos]:custom?message:presets[preset_pos].text;
}
static bool distress(void)
{
    if(!custom && !saved_source) return presets[preset_pos].distress;
    const char *msg=selected_text();
    return msg[0]=='S' && msg[1]=='O' && msg[2]=='S' && !msg[3];
}
/* Validate before changing the draft; no unsupported characters are silently
 * skipped. Only surrounding spaces are removed on a successful review. */
static const char *validate_message(char *text)
{
    unsigned n=0, first=0;
    while(n<MAX_MESSAGE && text[n]) {
        if(text[n]!=' ' && !morse(text[n])) return "UNSUPPORTED SYMBOL";
        ++n;
    }
    if(n==MAX_MESSAGE && text[n]) return "MESSAGE TOO LONG";
    while(first<n && text[first]==' ') ++first;
    while(n>first && text[n-1]==' ') --n;
    if(n==first) return "ENTER SOME TEXT";
    unsigned len=n-first;
    for(unsigned i=0;i<len;++i) {
        char c=text[first+i];
        text[i]=(c>='a' && c<='z')?(char)(c-'a'+'A'):c;
    }
    text[len]=0;
    return 0;
}
static bool same_text(const char *a,const char *b)
{
    for(unsigned i=0;i<=MAX_MESSAGE;++i) {
        if(a[i]!=b[i]) return false;
        if(!a[i]) return true;
    }
    return false;
}
static bool valid_slot(const char *str)
{
    unsigned n=0;
    while(n<=MAX_MESSAGE && str[n]) {
        if(str[n]!=' ' && (!morse(str[n]) || (str[n]>='a' && str[n]<='z'))) return false;
        ++n;
    }
    return n<=MAX_MESSAGE && (!n || (str[0]!=' ' && str[n-1]!=' '));
}
static void load_saved(void)
{
    memset(&saved,0,sizeof saved);
    memcpy(saved.marker,record_marker,sizeof record_marker);
    store_error=0;
    const StorageFeature_t *f=(const StorageFeature_t *)SYS_Feature(SYS_FEATURE_STORE,1);
    store=(f && f->size>=offsetof(StorageFeature_t,save)+sizeof(f->save) && f->rev>=1
           && f->load && f->save)?f:0;
    if(store && store->rev>=2 && store->size>=offsetof(StorageFeature_t,capacity)+sizeof(store->capacity)
       && (!store->capacity || store->capacity()<sizeof saved)) store=0;
    if(!store) return;
    /* An extra byte catches a record longer than this format. */
    memset(&pending,0,sizeof pending);
    uint32_t n=store->load(STORE_KEY,pending.bytes,sizeof pending.bytes);
    if(!n) return; /* API cannot distinguish no record from a refused read */
    bool valid=n==sizeof saved;
    for(unsigned i=0;i<sizeof record_marker;++i)
        if(pending.record.marker[i]!=record_marker[i]) valid=false;
    for(unsigned i=0;i<SLOT_COUNT;++i)
        if(!valid_slot(pending.record.slots[i])) valid=false;
    if(!valid) { store=0; store_error="INVALID SAVED DATA"; return; }
    saved=pending.record;
}
static bool commit_slot(unsigned i,const char *str)
{
    if(!store || i>=SLOT_COUNT || !valid_slot(str)) return false;
    if(same_text(saved.slots[i],str)) { store_error=0; return true; }
    pending.record=saved;
    memset(pending.record.slots[i],0,sizeof pending.record.slots[i]);
    for(unsigned j=0;str[j];++j) pending.record.slots[i][j]=str[j];
    if(store->save(STORE_KEY,&pending.record,sizeof pending.record)!=sizeof pending.record) {
        store_error="SAVE FAILED - RETRY";
        return false;
    }
    saved=pending.record;
    store_error=0;
    return true;
}
static void set_lamp(bool on)
{
    if(lamp) lamp->flashlight(on);
    lit=on && lamp!=0;
}
static void show(Screen next)
{
    screen=next;
    notice=0;
    send_frame=false;
    dirty=true;
}
static void feedback(const char *text)
{
    notice=text;
    notice_until=gAppsUptimeMs+NOTICE_MS;
    dirty=true;
}
static void open_editor(void)
{
    custom=true;
    saved_source=false;
    editing_slot=false;
    clear_pending=false;
    edit_error=0;
    TEXT_Start(&editor,message,MAX_MESSAGE,TEXT_FREE);
    show(EDIT);
}
static void open_slot_editor(void)
{
    memcpy(work,saved.slots[slot_pos],sizeof work);
    editing_slot=true;
    clear_pending=false;
    edit_error=0;
    TEXT_Start(&editor,work,MAX_MESSAGE,TEXT_FREE);
    show(EDIT);
}
static void open_save_check(bool pick)
{
    from_pick=pick;
    store_error=0;
    show(SAVE_CHECK);
}
static bool begin_send(void)
{
    if(!lamp || screen!=CONFIRM || !valid_settings(settings)) return false;
    letter_pos=element_pos=0;
    pattern=distress()?sos_group:morse(selected_text()[0]);
    if(!pattern) return false;
    dot_ms=1200u/speeds[settings.speed];
    total_passes=repeats[settings.repeat];
    gap_seconds=gaps[settings.gap];
    repeat_ms=1000u*gap_seconds;
    pass_no=1; remaining_gap=0;
    previous_bar=121;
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
static void finish_pass(uint32_t now)
{
    if(total_passes && pass_no>=total_passes) { end_send(FINISHED); return; }
    phase=WAIT_REPEAT;
    remaining_gap=gap_seconds;
    due=now+repeat_ms;
    dirty=true;
}
/* No busy waits or catch-up pulses: each deadline is measured from the
 * actual transition, preserving minimum element/gap lengths on late ticks. */
static void advance(uint32_t now)
{
    if(screen!=SEND) return;
    if((uint32_t)(now-due)>=0x80000000u) {
        if(phase==WAIT_REPEAT) {
            unsigned seconds=(unsigned)((due-now+999u)/1000u);
            if(seconds!=remaining_gap) { remaining_gap=seconds; dirty=true; }
        }
        return;
    }
    started=true;
    if(phase==WAIT_REPEAT) {
        if(pass_no<999u) ++pass_no;
        letter_pos=element_pos=0;
        pattern=distress()?sos_group:morse(selected_text()[0]);
        if(!pattern) { end_send(INTERRUPTED); return; }
        phase=WAIT_MARK;
        remaining_gap=0;
    }
    if(phase==WAIT_MARK) {
        set_lamp(true);
        phase=MARK;
        due=now+dot_ms*(pattern[element_pos]=='-'?3u:1u);
    } else {
        set_lamp(false);
        if(pattern[element_pos+1]) {
            ++element_pos;
            due=now+dot_ms;
        } else {
            const char *msg=selected_text();
            if(distress()) { finish_pass(now); return; }
            unsigned gap=3;
            ++letter_pos;
            while(msg[letter_pos]==' ') { gap=7; ++letter_pos; }
            if(!msg[letter_pos]) { finish_pass(now); return; }
            pattern=morse(msg[letter_pos]);
            if(!pattern) { end_send(INTERRUPTED); return; }
            element_pos=0;
            due=now+dot_ms*gap;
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
    bool changed=send_colors[r]!=fg;
    for(unsigned i=0;i<sizeof line;++i)
        if(send_cache[r][i]!=line[i]) changed=true;
    if(!changed) return;
    memcpy(send_cache[r],line,sizeof line);
    send_colors[r]=fg;
    row(r,line,fg,false);
}
static void slot_rows(unsigned first,unsigned pos)
{
    for(unsigned i=0;i<SLOT_COUNT;++i) {
        char label[21]={(char)('1'+i),' ',0};
        const char *p=saved.slots[i][0]?saved.slots[i]:"<EMPTY>";
        unsigned n=2;
        while(n<20 && *p) label[n++]=*p++;
        if(*p) label[19]='~';
        label[n]=0;
        row(first+i,label,saved.slots[i][0]?COLOR_TEXT:COLOR_DIM,i==pos);
    }
}
/* Small integer/text helpers: no printf dependency on the target. */
static char *append(char *p,const char *s)
{
    while(*s) *p++=*s++;
    *p=0;
    return p;
}
static char *number(char *p,unsigned n)
{
    char digits[10];
    unsigned i=0;
    do { digits[i++]=(char)('0'+n%10u); n/=10u; } while(n);
    while(i) *p++=digits[--i];
    *p=0;
    return p;
}
static const char *repeat_label(unsigned n)
{
    return n==0?"CONTINUOUS":n==1?"ONCE":n==2?"2 TIMES":n==3?"3 TIMES":"5 TIMES";
}
static void speed_repeat(char *line,bool running)
{
    char *p=number(line,speeds[settings.speed]);
    p=append(p," WPM / ");
    unsigned count=repeats[settings.repeat];
    if(running && count>1) { p=number(p,pass_no); p=append(p,"/"); number(p,count); }
    else append(p,repeat_label(count));
}
static void draw_settings(void)
{
    char line[21],*p;
    Clear("SETTINGS","");
    p=append(line,"1 SPEED: "); p=number(p,speeds[staged.speed]); append(p," WPM");
    row(0,line,COLOR_TEXT,settings_pos==0);
    p=append(line,"2 REPEAT: "); append(p,repeat_label(repeats[staged.repeat]));
    row(1,line,COLOR_TEXT,settings_pos==1);
    p=append(line,"3 GAP: "); p=number(p,gaps[staged.gap]); append(p,"S");
    row(2,line,COLOR_TEXT,settings_pos==2);
    row(4,store?"4 SAVE SETTINGS":"4 APPLY FOR SESSION",COLOR_INFO,settings_pos==3);
    row(5,"5 RESET DEFAULTS",COLOR_TEXT,settings_pos==4);
    if(settings_error) {
        row(6,"SAVE FAILED - RETRY",COLOR_WARN,false);
        row(7,"WAIT 6S THEN RETRY",COLOR_DIM,false);
    } else if(!store) row(7,"RAM ONLY - NO STORE",COLOR_WARN,false);
    else if(!equal_settings(settings,staged)) row(7,"UNSAVED CHANGES",COLOR_WARN,false);
    if(notice && !settings_error) row(6,notice,COLOR_INFO,false);
    row(8,"MENU CYCLES OPTIONS",COLOR_DIM,false);
    footer("1-5 MENU EXIT BACK");
}
static void draw_progress(const char *msg,bool sos)
{
    unsigned length=0;
    while(msg[length]) ++length;
    unsigned total=sos?9u:length;
    unsigned pos=phase==WAIT_REPEAT?total:sos?element_pos+1u:letter_pos+1u;
    if(pos>total) pos=total;
    char line[21],*p=append(line,sos?"ELEMENT ":"CHAR ");
    p=number(p,pos); p=append(p,"/"); number(p,total);
    send_row(5,line,COLOR_DIM);
    unsigned done=phase==WAIT_REPEAT?total:sos?element_pos:letter_pos;
    if(done>total) done=total;
    unsigned bar=total?120u*done/total:0;
    if(bar!=previous_bar) {
        ST7735S_FillRect(2,105,120,5,COLOR_FAINT);
        if(bar) ST7735S_FillRect(2,105,(uint8_t)bar,5,COLOR_INFO);
        previous_bar=bar;
    }
}
static void draw(void)
{
    const char *msg=selected_text();
    bool sos=distress();
    if(screen==HOME) {
        Clear("MORSE LIGHT","");
        for(unsigned i=0;i<COUNT(home_rows);++i)
            row(i,home_rows[i],COLOR_TEXT,i==home_pos);
        if(notice) row(5,notice,COLOR_INFO,false);
        row(6,lamp?"TORCH API READY":"NO LIGHT API",lamp?COLOR_DIM:COLOR_WARN,false);
        row(7,"NO RF TRANSMISSION",COLOR_DIM,false);
        footer("1-5 MENU OPEN EXIT");
    } else if(screen==SETTINGS) {
        draw_settings();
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
    } else if(screen==MY || screen==PICK) {
        Clear(screen==MY?"MY MESSAGES":"SAVE MESSAGE","");
        if(screen==PICK) message_rows(0,message,COLOR_INFO);
        slot_rows(screen==MY?0:3,screen==MY?slot_pos:pick_pos);
        if(!store) row(6,store_error?store_error:"NO STORAGE API",COLOR_WARN,false);
        else if(screen==MY) row(6,"5 SLOTS / 40 CHARS",COLOR_DIM,false);
        footer(store?"1-5 MENU OPEN EXIT":"EXIT BACK");
    } else if(screen==SLOT) {
        Clear("MY MESSAGE","");
        char slot[7]={'S','L','O','T',' ',(char)('1'+slot_pos),0};
        row(0,slot,COLOR_INFO,false);
        message_rows(1,saved.slots[slot_pos][0]?saved.slots[slot_pos]:"<EMPTY>",COLOR_TEXT);
        if(saved.slots[slot_pos][0]) {
            row(4,"1 SEND",COLOR_TEXT,action_pos==0);
            row(5,"2 EDIT",COLOR_TEXT,action_pos==1);
            row(6,"3 DELETE",COLOR_WARN,action_pos==2);
            footer("1-3 MENU OPEN EXIT");
        } else {
            row(4,"1 ADD MESSAGE",COLOR_TEXT,true);
            footer("MENU ADD EXIT BACK");
        }
        if(notice) row(8,notice,COLOR_INFO,false);
    } else if(screen==SAVE_CHECK || screen==DELETE_CHECK) {
        unsigned i=screen==SAVE_CHECK && from_pick?pick_pos:slot_pos;
        bool deleting=screen==DELETE_CHECK;
        Clear(deleting?"DELETE SAVED":"SAVE MESSAGE","");
        char slot[7]={'S','L','O','T',' ',(char)('1'+i),0};
        row(0,slot,COLOR_INFO,false);
        row(1,deleting?"DELETE THIS MESSAGE?":saved.slots[i][0]?"OVERWRITE SLOT?":"SAVE TO SLOT?",COLOR_WARN,false);
        message_rows(2,deleting?saved.slots[i]:from_pick?message:work,COLOR_TEXT);
        if(store_error) {
            row(5,store_error,COLOR_WARN,false);
            row(6,"WAIT 6S THEN RETRY",COLOR_DIM,false);
        }
        footer(deleting?"MENU DELETE EXIT":"MENU SAVE EXIT BACK");
    } else if(screen==EDIT && clear_pending) {
        Clear("CLEAR DRAFT","");
        row(0,"DELETE ALL TEXT?",COLOR_WARN,false);
        message_rows(2,editor.buf,COLOR_TEXT);
        row(5,"MENU CLEAR ALL",COLOR_WARN,false);
        row(6,"EXIT CANCEL",COLOR_DIM,false);
        footer("MENU CLEAR EXIT BACK");
    } else if(screen==EDIT) {
        char display[MAX_MESSAGE+1];
        unsigned n=0;
        while(n<editor.len && n<MAX_MESSAGE) { display[n]=editor.buf[n]; ++n; }
        if(n<MAX_MESSAGE) display[n++]='_';
        display[n]=0;
        Clear(editing_slot?(saved.slots[slot_pos][0]?"EDIT SAVED":"ADD MESSAGE"):"NEW MESSAGE","");
        row(0,editor.numbers?"MODE 123":"MODE ABC",COLOR_INFO,false);
        message_rows(1,display,COLOR_TEXT);
        char count[8]={(char)('0'+editor.len/10),(char)('0'+editor.len%10),'/', '4','0',0};
        row(3,count,COLOR_DIM,false);
        row(4,editor.numbers?"0-9 ENTER DIGITS":"2-9 ABC  0 SPACE",COLOR_DIM,false);
        row(5,editor.numbers?"# ABC/123":"1 PUNCT  # ABC/123",COLOR_DIM,false);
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
            row(3,saved_source?"SAVED MESSAGE":custom?"CUSTOM MESSAGE":"QUICK MESSAGE",COLOR_DIM,false);
            row(4,"TORCH / NO RF",COLOR_DIM,false);
        }
        char line[21],*p;
        speed_repeat(line,false);
        row(5,line,COLOR_TEXT,false);
        if(repeats[settings.repeat]!=1) {
            p=number(line,gaps[settings.gap]); append(p,"S REPEAT GAP");
        } else {
            p=number(line,1200u/speeds[settings.speed]); append(p," MS DOT");
        }
        row(6,line,COLOR_DIM,false);
        row(7,lamp?"MENU TO START":"LIGHT API REQUIRED",lamp?COLOR_INFO:COLOR_WARN,false);
        if(notice) row(8,notice,COLOR_INFO,false);
        else if(custom && !saved_source && store) row(8,"A/B SAVE MESSAGE",COLOR_INFO,false);
        footer(lamp?"MENU SEND  EXIT":"EXIT BACK");
    } else if(screen==SEND) {
        char line[21];
        char symbol[2]={pattern[element_pos],0};
        char letter[2]={phase==WAIT_REPEAT?0:msg[letter_pos],0};
        if(!send_frame) {
            Clear("SENDING","");
            memset(send_cache,0,sizeof send_cache);
            message_rows(0,msg,sos?COLOR_WARN:COLOR_INFO);
            footer("MENU / EXIT STOP");
            send_frame=true;
        }
        if(phase==WAIT_REPEAT) {
            send_row(2,"REPEAT GAP",COLOR_INFO);
            char *p=append(line,"NEXT PASS IN "); p=number(p,remaining_gap); append(p,"S");
            send_row(3,line,COLOR_DIM);
            send_row(4,"",COLOR_DIM);
        } else {
            send_row(2,sos?"SOS GROUP":letter,COLOR_TEXT);
            send_row(3,pattern,COLOR_INFO);
            send_row(4,symbol,COLOR_DIM);
        }
        send_row(6,lit?"TORCH ON":"TORCH OFF",lit?COLOR_INFO:COLOR_DIM);
        speed_repeat(line,true); send_row(7,line,COLOR_TEXT);
        draw_progress(msg,sos);
    } else if(screen==RESULT) {
        Clear("MORSE LIGHT","");
        row(0,outcome==FINISHED?"MESSAGE COMPLETE":outcome==STOPPED?"SEND STOPPED":"SEND INTERRUPTED",
            outcome==FINISHED?COLOR_INFO:COLOR_WARN,false);
        message_rows(2,msg,COLOR_TEXT);
        row(4,"TORCH OFF",COLOR_DIM,false);
        if(outcome==FINISHED) {
            char line[21],*p=append(line,"PASSES COMPLETE: ");
            number(p,pass_no); row(5,line,COLOR_INFO,false);
        }
        footer("MENU REVIEW  EXIT");
    } else {
        Clear("ABOUT","");
        row(0,("MORSE LIGHT " APP_VERSION),COLOR_INFO,false);
        row(1,"BY VK3LEO / R33ZA",COLOR_TEXT,false);
        row(3,"OPTICAL MORSE",COLOR_TEXT,false);
        row(4,"ITU TIMING RATIOS",COLOR_TEXT,false);
        row(5,"5-20 WPM / REPEAT",COLOR_DIM,false);
        row(7,"MIT OPEN SOURCE",COLOR_DIM,false);
        footer("EXIT BACK");
    }
}
static void enter(void)
{
    const LightFeature_t *f=(const LightFeature_t *)SYS_Feature(SYS_FEATURE_LIGHT,1);
    lamp=(f && f->size>=offsetof(LightFeature_t,flashlight)+sizeof(f->flashlight) && f->rev>=1
          && f->flashlight)?f:0;
    home_pos=preset_pos=letter_pos=element_pos=slot_pos=action_pos=pick_pos=0;
    saved_source=editing_slot=from_pick=false;
    load_saved();
    load_settings(); settings_error=false;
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
    notice=0;
    set_lamp(false);
    started=false;
    pattern=0;
    lamp=0;
    store=0;
    screen=HOME;
}
static AppsResult_t key(KEY_Code_t k)
{
    int digit=KEY_Digit(k);
    if(notice) { notice=0; dirty=true; }
    if(screen==EDIT) {
        /* Held * belongs to the firmware key lock. Use the spare A/B
         * key and confirm before discarding the draft. */
        if(clear_pending) {
            if(k==KEY_ACT_MENU) {
                bool numbers=editor.numbers;
                TEXT_End();
                char *buf=editing_slot?work:message;
                memset(buf,0,MAX_MESSAGE+1);
                TEXT_Start(&editor,buf,MAX_MESSAGE,TEXT_FREE);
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
            char *buf=editing_slot?work:message;
            edit_error=validate_message(buf);
            if(edit_error) TEXT_Start(&editor,buf,MAX_MESSAGE,TEXT_FREE);
            else if(editing_slot) open_save_check(false);
            else show(CONFIRM);
        } else if(result==TEXT_CANCEL) show(editing_slot?SLOT:HOME);
        dirty=true;
        return APPS_STAY;
    }
    if(screen==SEND) {
        if(k==KEY_ACT_EXIT || k==KEY_ACT_MENU) end_send(STOPPED);
        return APPS_STAY;
    }
    if(screen==SETTINGS) {
        if(k==KEY_ACT_EXIT) { show(HOME); return APPS_STAY; }
        if(k==KEY_ACT_UP && settings_pos>0) { --settings_pos; dirty=true; }
        else if(k==KEY_ACT_DOWN && settings_pos<4) { ++settings_pos; dirty=true; }
        else if(k==KEY_ACT_MENU || (digit>=1 && digit<=5)) {
            if(digit>=1 && digit<=5) settings_pos=(unsigned)(digit-1);
            settings_error=false;
            switch(settings_pos) {
            case 0: staged.speed=(uint8_t)((staged.speed+1u)%COUNT(speeds)); break;
            case 1: staged.repeat=(uint8_t)((staged.repeat+1u)%COUNT(repeats)); break;
            case 2: staged.gap=(uint8_t)((staged.gap+1u)%COUNT(gaps)); break;
            case 3: {
                bool changed=!equal_settings(settings,staged);
                if(save_settings()) {
                    feedback(!changed?"SETTINGS UNCHANGED":store?"SETTINGS SAVED":"SESSION APPLIED");
                } else settings_error=true;
                break;
            }
            case 4: staged=defaults; break;
            }
            dirty=true;
        }
        return APPS_STAY;
    }
    if(screen==SAVE_CHECK || screen==DELETE_CHECK) {
        bool deleting=screen==DELETE_CHECK;
        if(k==KEY_ACT_EXIT) {
            store_error=0;
            if(!deleting && !from_pick) {
                clear_pending=false; edit_error=0;
                TEXT_Start(&editor,work,MAX_MESSAGE,TEXT_FREE);
                show(EDIT);
            } else show(deleting?SLOT:PICK);
        } else if(k==KEY_ACT_MENU) {
            unsigned i=!deleting && from_pick?pick_pos:slot_pos;
            const char *value=deleting?"":from_pick?message:work;
            bool changed=!same_text(saved.slots[i],value);
            if(commit_slot(i,value)) {
                if(!deleting && from_pick) show(CONFIRM);
                else { action_pos=0; show(SLOT); }
                feedback(deleting?"MESSAGE DELETED":changed?"MESSAGE SAVED":"MESSAGE UNCHANGED");
            } else dirty=true;
        }
        return APPS_STAY;
    }
    if(k==KEY_ACT_EXIT) {
        if(screen==HOME) { set_lamp(false); return APPS_EXIT; }
        if(screen==CONFIRM || screen==RESULT) {
            if(saved_source) { saved_source=false; show(SLOT); }
            else if(custom) open_editor();
            else show(QUICK);
        } else if(screen==PICK) show(CONFIRM);
        else if(screen==SLOT) show(MY);
        else show(HOME);
        return APPS_STAY;
    }
    if(screen==HOME) {
        if(k==KEY_ACT_UP && home_pos>0) { --home_pos; dirty=true; }
        else if(k==KEY_ACT_DOWN && home_pos+1<COUNT(home_rows)) { ++home_pos; dirty=true; }
        else if(k==KEY_ACT_MENU || (digit>=1 && digit<=5)) {
            if(digit>=1 && digit<=5) home_pos=(unsigned)(digit-1);
            saved_source=false;
            if(home_pos==0) { custom=false; show(QUICK); }
            else if(home_pos==1) open_editor();
            else if(home_pos==2) show(MY);
            else if(home_pos==3) { staged=settings; settings_pos=0; settings_error=false; show(SETTINGS); }
            else show(ABOUT);
        }
    } else if(screen==QUICK) {
        if(k==KEY_ACT_UP && preset_pos>0) { --preset_pos; dirty=true; }
        else if(k==KEY_ACT_DOWN && preset_pos+1<COUNT(presets)) { ++preset_pos; dirty=true; }
        else if(k==KEY_ACT_MENU || (digit>=1 && digit<=9)) {
            if(digit>=1 && digit<=9) preset_pos=(unsigned)(digit-1);
            show(CONFIRM);
        }
    } else if(screen==MY || screen==PICK) {
        if(!store) return APPS_STAY;
        unsigned *pos=screen==MY?&slot_pos:&pick_pos;
        if(k==KEY_ACT_UP && *pos>0) { --*pos; dirty=true; }
        else if(k==KEY_ACT_DOWN && *pos+1<SLOT_COUNT) { ++*pos; dirty=true; }
        else if(k==KEY_ACT_MENU || (digit>=1 && digit<=5)) {
            if(digit>=1 && digit<=5) *pos=(unsigned)(digit-1);
            if(screen==MY) { action_pos=0; show(SLOT); }
            else open_save_check(true);
        }
    } else if(screen==SLOT) {
        unsigned count=saved.slots[slot_pos][0]?3u:1u;
        if(k==KEY_ACT_UP && action_pos>0) { --action_pos; dirty=true; }
        else if(k==KEY_ACT_DOWN && action_pos+1<count) { ++action_pos; dirty=true; }
        else if(k==KEY_ACT_MENU || (digit>=1 && (unsigned)digit<=count)) {
            if(digit>=1 && (unsigned)digit<=count) action_pos=(unsigned)(digit-1);
            if(count==1 || action_pos==1) open_slot_editor();
            else if(action_pos==0) { saved_source=true; custom=false; show(CONFIRM); }
            else { store_error=0; show(DELETE_CHECK); }
        }
    } else if(screen==CONFIRM && k==KEY_ACT_AB && custom && !saved_source && store) {
        pick_pos=0;
        for(unsigned i=0;i<SLOT_COUNT;++i) if(!saved.slots[i][0]) { pick_pos=i; break; }
        show(PICK);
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
    if(notice && (uint32_t)(gAppsUptimeMs-notice_until)<0x80000000u) {
        notice=0; dirty=true;
    }
    advance(gAppsUptimeMs);
    if(full || dirty) { draw(); dirty=false; }
    return APPS_STAY;
}
USER_APP("MORSE LIGHT", enter, key, tick, leave,
         "1 QUICK SEND\n2 NEW MESSAGE\n3 MY MESSAGES\n4 SETTINGS\n5 ABOUT\nUP/DN SELECT\n1-9 PICK MESSAGE\nA/B CLEAR DRAFT\nA/B SAVE AT REVIEW\nMENU REVIEW/SEND\nMENU/EXIT STOP\nEXIT BACK/LEAVE");
