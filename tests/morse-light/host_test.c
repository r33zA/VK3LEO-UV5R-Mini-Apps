#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../../morse-light/morse-light.c"

uint32_t gAppsUptimeMs;
static bool output, feature_enabled=true, editor_active;
static struct { bool on; uint32_t time; } edges[512];
static unsigned edge_count;
static void flashlight(bool on)
{
    if(on!=output) {
        assert(edge_count<COUNT(edges));
        edges[edge_count].on=on;
        edges[edge_count++].time=gAppsUptimeMs;
        output=on;
    }
}
static LightFeature_t feature={.size=sizeof(LightFeature_t),.rev=1,.flashlight=flashlight};
static bool storage_enabled, refuse_save;
static unsigned writes;
static uint32_t flash_len, cap=256;
static uint8_t flash[256];
static uint32_t fake_load(uint32_t k,void *buf,uint32_t n)
{
    assert(k==STORE_KEY);
    if(n>flash_len) n=flash_len;
    memcpy(buf,flash,n);
    return n;
}
static uint32_t fake_save(uint32_t k,const void *buf,uint32_t n)
{
    assert(k==STORE_KEY && n==224 && !output && !editor_active);
    if(refuse_save) return 0;
    memcpy(flash,buf,n); flash_len=n; ++writes;
    return n;
}
static uint32_t fake_capacity(void) { return cap; }
static StorageFeature_t storage={.size=sizeof(StorageFeature_t),.rev=1,.load=fake_load,.save=fake_save,.capacity=fake_capacity};
const void *SYS_Feature(uint16_t id,uint16_t rev)
{
    assert(rev==1);
    if(id==SYS_FEATURE_STORE) return storage_enabled?&storage:0;
    assert(id==SYS_FEATURE_LIGHT);
    return feature_enabled?&feature:0;
}
static char rows_seen[9][21];
static unsigned clear_count;
static char title_seen[13];
void Clear(const char *a,const char *b)
{
    assert(strlen(a)<=12 && strlen(b)<=20);
    ++clear_count;
    strcpy(title_seen,a);
    memset(rows_seen,0,sizeof rows_seen);
}
void UI_PrintString(const char *s,uint8_t x,uint8_t y,uint16_t fg,uint16_t bg,uint8_t size)
{
    (void)fg;(void)bg;
    assert(strlen(s)<=20 && x+strlen(s)*6<=126 && y+8<=128 && size==1);
    if(y>=16 && y<=104 && (y-16)%11==0) strcpy(rows_seen[(y-16)/11],s);
}
void ST7735S_FillRect(uint8_t x,uint8_t y,uint8_t w,uint8_t h,uint16_t c)
{ (void)c; assert(x+w<=128 && y+h<=128); }
/* Small independent test double for the native editor. It exercises the
 * app lifecycle and buffer limits, not the upstream multi-tap algorithm. */
void TEXT_Start(TextEntry_t *e,char *buf,uint8_t max,TextKind_t kind)
{
    assert(!editor_active && strlen(buf)<=max && kind==TEXT_FREE);
    e->buf=buf; e->max=max; e->len=(uint8_t)strlen(buf); e->numbers=false;
    editor_active=true;
}
void TEXT_End(void) { editor_active=false; }
TextResult_t TEXT_Key(TextEntry_t *e,KEY_Code_t k,uint32_t now)
{
    (void)now; assert(editor_active);
    if(k==KEY_ACT_MENU || k==KEY_ACT_EXIT) { TEXT_End(); return k==KEY_ACT_MENU?TEXT_DONE:TEXT_CANCEL; }
    if(k==KEY_HASH) e->numbers=!e->numbers;
    else if(k==KEY_STAR && e->len) e->buf[--e->len]=0;
    else if(KEY_Digit(k)>=0 && e->len<e->max) {
        e->buf[e->len++]=(char)('0'+KEY_Digit(k)); e->buf[e->len]=0;
    }
    return TEXT_EDITING;
}
void TEXT_Line(const TextEntry_t *e,char *out,uint8_t cols)
{
    unsigned n=e->len<cols?e->len:cols;
    memcpy(out,e->buf+e->len-n,n);
    if(n<cols && e->len<e->max) out[n++]='_';
    out[n]=0;
}
static void draft(const char *value)
{
    assert(editor_active && strlen(value)<=MAX_MESSAGE);
    strcpy(message,value); editor.len=(uint8_t)strlen(message);
}
static void press(KEY_Code_t k) { assert(key(k)==APPS_STAY); tick(false); }
static void reset(uint32_t now)
{
    leave(); gAppsUptimeMs=now; edge_count=0;
    enter(); tick(true); assert(!output && screen==HOME);
}
static void confirm(unsigned i)
{
    press(KEY_1); assert(screen==QUICK);
    press((KEY_Code_t)(i+1)); assert(screen==CONFIRM && !output && edge_count==0);
}
static void send_and_check(unsigned i,const char *expected,uint32_t now)
{
    reset(now); confirm(i); press(KEY_ACT_MENU); assert(output && screen==SEND);
    unsigned clears=clear_count;
    for(unsigned t=0;screen==SEND && t<15000;++t) {
        gAppsUptimeMs+=10; tick(false);
        if(screen==SEND) assert(clear_count==clears);
    }
    assert(screen==RESULT && outcome==FINISHED && !output);
    unsigned e=0, gap=0;
    for(const char *p=expected;*p;++p) {
        if(*p==' ') { gap=3; continue; }
        if(*p=='/') { gap=7; continue; }
        assert(*p=='.'||*p=='-');
        assert(e+1<edge_count && edges[e].on && !edges[e+1].on);
        assert(edges[e+1].time-edges[e].time==(*p=='-'?450u:150u));
        if(e) assert(edges[e].time-edges[e-1].time==gap*150u);
        e+=2; gap=1;
    }
    assert(e==edge_count);
    press(KEY_ACT_MENU); assert(screen==CONFIRM && !output);
    press(KEY_ACT_EXIT); assert(screen==QUICK);
    press(KEY_ACT_EXIT); assert(screen==HOME);
    assert(key(KEY_ACT_EXIT)==APPS_EXIT);
}
int main(void)
{
    static const char *const a[]={
        ".-","-...","-.-.","-..",".","..-.","--.","....","..",".---","-.-",".-..","--",
        "-.","---",".--.","--.-",".-.","...","-","..-","...-",".--","-..-","-.--","--.."};
    static const char *const d[]={"-----",".----","..---","...--","....-",".....","-....","--...","---..","----."};
    for(unsigned i=0;i<26;++i) {
        assert(!strcmp(morse((char)('A'+i)),a[i]));
        assert(!strcmp(morse((char)('a'+i)),a[i]));
    }
    for(unsigned i=0;i<10;++i) assert(!strcmp(morse((char)('0'+i)),d[i]));
    assert(!morse(' ') && !morse('@'));
    assert(!strcmp(morse('.'),".-.-.-") && !strcmp(morse('?'),"..--.."));
    send_and_check(0,"...---...",0);
    send_and_check(1,"-. . . -../.... . .-.. .--.",0);
    send_and_check(2,"../.- --/--- -.-",0);
    send_and_check(3,".-- .- .. -/.... . .-. .",0);
    send_and_check(4,"-.-- . ...",0);
    send_and_check(5,"-. ---",0);
    send_and_check(6,"- .... .- -. -.-/-.-- --- ..-",0);
    send_and_check(7,"- . ... -",UINT32_MAX-100u);
    send_and_check(8,"--. .----. -.. .- -.--/-- .- - .",0);
    reset(0); confirm(7); press(KEY_ACT_MENU);
    press(KEY_ACT_EXIT); assert(screen==RESULT && !output && outcome==STOPPED);
    press(KEY_ACT_MENU); press(KEY_ACT_MENU); assert(output);
    press(KEY_ACT_MENU); assert(screen==RESULT && !output && outcome==STOPPED);
    press(KEY_ACT_MENU); press(KEY_ACT_MENU); assert(output);
    tick(true); assert(screen==RESULT && !output && outcome==INTERRUPTED);
    press(KEY_ACT_MENU); press(KEY_ACT_MENU); assert(output);
    leave(); assert(!output);
    reset(0); confirm(7); press(KEY_ACT_MENU);
    gAppsUptimeMs=700; tick(false); assert(!output);
    gAppsUptimeMs=710; tick(false); assert(!output);
    gAppsUptimeMs=1150; tick(false); assert(output);
    leave(); assert(!output);
    feature_enabled=false;
    reset(0); confirm(7); press(KEY_ACT_MENU); assert(screen==CONFIRM && !output);
    feature_enabled=true; feature.size=4;
    reset(0); confirm(7); press(KEY_ACT_MENU); assert(screen==CONFIRM && !output);
    feature.size=sizeof feature; feature.flashlight=0;
    reset(0); confirm(7); press(KEY_ACT_MENU); assert(screen==CONFIRM && !output);
    feature.flashlight=flashlight;
    reset(0); press(KEY_1);
    for(unsigned i=0;i<12;++i) press(KEY_ACT_DOWN);
    assert(preset_pos==8); press(KEY_ACT_MENU); assert(screen==CONFIRM && !output);
    press(KEY_ACT_EXIT); assert(screen==QUICK && preset_pos==8);
    reset(0); press(KEY_5); assert(screen==ABOUT);
    assert(!strcmp(rows_seen[0],"MORSE LIGHT 1.1"));
    assert(!strcmp(rows_seen[7],"MIT OPEN SOURCE"));
    press(KEY_ACT_EXIT);
    assert(screen==HOME && !output);
    reset(0); press(KEY_2); assert(screen==EDIT && editor_active);
    press(KEY_ACT_MENU); assert(screen==EDIT && editor_active && edit_error && !output);
    draft("   "); press(KEY_ACT_MENU); assert(screen==EDIT && edit_error);
    draft("A#B"); press(KEY_ACT_MENU); assert(screen==EDIT && edit_error && !strcmp(message,"A#B"));
    draft("  e  t  "); press(KEY_ACT_MENU);
    assert(screen==CONFIRM && !editor_active && !output && !strcmp(message,"E  T"));
    press(KEY_ACT_EXIT); assert(screen==EDIT && !strcmp(message,"E  T"));
    press(KEY_ACT_MENU); press(KEY_ACT_MENU); assert(screen==SEND && output);
    for(unsigned i=0;screen==SEND && i<500;++i) { gAppsUptimeMs+=10; tick(false); }
    assert(screen==RESULT && outcome==FINISHED && edge_count==4 && !output);
    assert(edges[1].time-edges[0].time==150 && edges[2].time-edges[1].time==1050 && edges[3].time-edges[2].time==450);
    press(KEY_ACT_MENU); assert(screen==CONFIRM && !output);
    press(KEY_ACT_EXIT); draft("sos"); press(KEY_ACT_MENU);
    assert(screen==CONFIRM && distress() && !strcmp(message,"SOS"));
    press(KEY_ACT_EXIT);
    const char *long_text="12345678901234567890ABCDEFGHIJKLMNOPQRST";
    char prefix[41], expected[21];
    for(unsigned n=0;n<=40;++n) {
        memcpy(prefix,long_text,n); prefix[n]=0;
        draft(prefix); dirty=true; tick(false);
        unsigned first=n<20?n:20;
        memcpy(expected,long_text,first);
        if(n<20) expected[first++]='_';
        expected[first]=0;
        assert(!strcmp(rows_seen[1],expected));
        unsigned second=n>20?n-20:0;
        memcpy(expected,long_text+20,second);
        if(n>=20 && n<40) expected[second++]='_';
        expected[second]=0;
        assert(!strcmp(rows_seen[2],expected));
    }
    press(KEY_1); assert(editor.len==40);
    assert(!strcmp(rows_seen[1],"12345678901234567890"));
    assert(!strcmp(rows_seen[2],"ABCDEFGHIJKLMNOPQRST"));
    press(KEY_ACT_MENU); assert(screen==CONFIRM && !output);
    assert(!strcmp(rows_seen[0],"12345678901234567890"));
    assert(!strcmp(rows_seen[1],"ABCDEFGHIJKLMNOPQRST"));
    press(KEY_ACT_MENU); assert(screen==SEND && output);
    assert(!strcmp(rows_seen[0],"12345678901234567890"));
    assert(!strcmp(rows_seen[1],"ABCDEFGHIJKLMNOPQRST"));
    press(KEY_ACT_EXIT); assert(screen==RESULT && !output);
    assert(!strcmp(rows_seen[2],"12345678901234567890"));
    assert(!strcmp(rows_seen[3],"ABCDEFGHIJKLMNOPQRST"));
    press(KEY_ACT_EXIT); press(KEY_ACT_EXIT); assert(screen==HOME && !editor_active);
    press(KEY_1); press(KEY_8); assert(screen==CONFIRM && !custom);
    press(KEY_ACT_EXIT); press(KEY_ACT_EXIT); press(KEY_2);
    assert(screen==EDIT && strlen(message)==40);
    /* Clear is editor-only, explicitly confirmed, and does not send. */
    press(KEY_HASH); assert(editor.numbers);
    press(KEY_ACT_AB); assert(clear_pending && editor_active && editor.len==40);
    assert(!strcmp(rows_seen[0],"DELETE ALL TEXT?"));
    assert(!strcmp(rows_seen[2],"12345678901234567890"));
    assert(!strcmp(rows_seen[3],"ABCDEFGHIJKLMNOPQRST"));
    press(KEY_1); press(KEY_STAR); assert(clear_pending && editor.len==40);
    press(KEY_ACT_EXIT); assert(!clear_pending && editor_active && editor.numbers);
    assert(!strcmp(message,long_text));
    press(KEY_ACT_AB); press(KEY_ACT_AB);
    assert(!clear_pending && !strcmp(message,long_text));
    press(KEY_ACT_AB); press(KEY_ACT_MENU);
    assert(screen==EDIT && !clear_pending && editor_active && editor.numbers);
    assert(editor.len==0 && !edit_error && !output);
    for(unsigned i=0;i<sizeof message;++i) assert(message[i]==0);
    assert(!strcmp(rows_seen[1],"_") && !strcmp(rows_seen[2],""));
    assert(!strcmp(rows_seen[3],"00/40"));
    press(KEY_ACT_AB); assert(!clear_pending);
    press(KEY_7); press(KEY_8); press(KEY_STAR);
    assert(!strcmp(message,"7") && editor.len==1);
    press(KEY_ACT_AB); press(KEY_ACT_MENU);
    assert(editor.len==0 && editor.numbers && !clear_pending);
    press(KEY_ACT_MENU); assert(screen==EDIT && edit_error && !output);
    draft("TEST"); press(KEY_ACT_MENU); assert(screen==CONFIRM);
    press(KEY_ACT_AB); assert(screen==CONFIRM && !output && !clear_pending);
    press(KEY_ACT_MENU); assert(screen==SEND && output);
    press(KEY_ACT_AB); assert(screen==SEND && output && !clear_pending);
    press(KEY_ACT_EXIT); assert(screen==RESULT && !output);
    press(KEY_ACT_EXIT); press(KEY_ACT_AB); assert(clear_pending);
    leave(); assert(!editor_active && !output && !clear_pending);
    /* Missing storage does not affect presets or custom sends. */
    reset(0); press(KEY_3); assert(screen==MY && !store);
    press(KEY_1); assert(screen==MY); press(KEY_ACT_EXIT);
    storage_enabled=true;
    reset(0); assert(store && !saved.slots[0][0]);
    press(KEY_2); draft("ON MY WAY"); press(KEY_ACT_MENU);
    press(KEY_ACT_AB); assert(screen==PICK && pick_pos==0);
    press(KEY_1); assert(screen==SAVE_CHECK && !writes);
    press(KEY_ACT_EXIT); assert(screen==PICK && !writes);
    press(KEY_1); press(KEY_ACT_MENU);
    assert(screen==CONFIRM && writes==1 && !strcmp(saved.slots[0],"ON MY WAY"));
    assert(!strcmp(rows_seen[8],"MESSAGE SAVED") && !output);
    press(KEY_ACT_AB); press(KEY_1); press(KEY_ACT_MENU);
    assert(writes==1 && screen==CONFIRM); /* unchanged save */
    assert(!strcmp(rows_seen[8],"MESSAGE UNCHANGED"));
    gAppsUptimeMs+=NOTICE_MS; tick(false);
    assert(!notice && !strcmp(rows_seen[8],"A/B SAVE MESSAGE"));
    press(KEY_ACT_EXIT); draft(long_text); press(KEY_ACT_MENU);
    press(KEY_ACT_AB); assert(pick_pos==1);
    press(KEY_1); refuse_save=true; press(KEY_ACT_MENU);
    assert(screen==SAVE_CHECK && store_error && writes==1 && !strcmp(saved.slots[0],"ON MY WAY") && !notice);
    press(KEY_ACT_EXIT); press(KEY_2); press(KEY_ACT_MENU);
    assert(screen==SAVE_CHECK && !saved.slots[1][0]);
    refuse_save=false; press(KEY_ACT_MENU);
    assert(screen==CONFIRM && writes==2 && !strcmp(saved.slots[1],long_text));
    reset(0); assert(store && !strcmp(saved.slots[0],"ON MY WAY") && !strcmp(saved.slots[1],long_text));
    press(KEY_2); draft("DRAFT"); press(KEY_ACT_EXIT);
    press(KEY_3); press(KEY_1); assert(screen==SLOT);
    press(KEY_1); assert(screen==CONFIRM && saved_source && !strcmp(selected_text(),"ON MY WAY"));
    press(KEY_ACT_MENU); assert(screen==SEND && output);
    press(KEY_ACT_EXIT); press(KEY_ACT_EXIT); assert(screen==SLOT && !output);
    press(KEY_2); assert(screen==EDIT && editor.buf==work && !strcmp(work,"ON MY WAY"));
    assert(!strcmp(title_seen,"EDIT SAVED"));
    strcpy(work,"CHANGED"); editor.len=7; press(KEY_ACT_MENU);
    assert(screen==SAVE_CHECK && !strcmp(saved.slots[0],"ON MY WAY"));
    press(KEY_ACT_EXIT); assert(screen==EDIT && !strcmp(work,"CHANGED"));
    press(KEY_ACT_EXIT); assert(screen==SLOT && writes==2);
    press(KEY_2); strcpy(work,"SOS"); editor.len=3; press(KEY_ACT_MENU); press(KEY_ACT_MENU);
    assert(screen==SLOT && writes==3 && !strcmp(saved.slots[0],"SOS"));
    press(KEY_1); assert(screen==CONFIRM && distress() && !output); press(KEY_ACT_EXIT);
    press(KEY_3); assert(screen==DELETE_CHECK);
    press(KEY_ACT_EXIT); assert(writes==3 && !strcmp(saved.slots[0],"SOS"));
    press(KEY_3); refuse_save=true; press(KEY_ACT_MENU);
    assert(screen==DELETE_CHECK && !strcmp(saved.slots[0],"SOS") && writes==3);
    refuse_save=false; press(KEY_ACT_MENU); assert(screen==SLOT && !saved.slots[0][0] && writes==4);
    assert(!strcmp(rows_seen[8],"MESSAGE DELETED"));
    press(KEY_ACT_EXIT); press(KEY_5); assert(screen==SLOT);
    press(KEY_1); assert(screen==EDIT && !work[0] && !strcmp(title_seen,"ADD MESSAGE")); strcpy(work,"FIVE"); editor.len=4;
    press(KEY_ACT_MENU); press(KEY_ACT_MENU);
    assert(screen==SLOT && writes==5 && !strcmp(saved.slots[4],"FIVE"));
    press(KEY_ACT_EXIT); press(KEY_ACT_EXIT); press(KEY_2);
    assert(screen==EDIT && !strcmp(message,"DRAFT"));
    reset(0); assert(!saved.slots[0][0] && !strcmp(saved.slots[1],long_text) && !strcmp(saved.slots[4],"FIVE"));
    /* Invalid records are not silently overwritten; short API tables and
     * insufficient revision 2 capacity disable persistence. */
    uint8_t old=flash[0]; flash[0]=0; reset(0); assert(!store && store_error); flash[0]=old;
    flash_len=223; reset(0); assert(!store && store_error); flash_len=224;
    storage.size=4; reset(0); assert(!store); storage.size=sizeof storage;
    storage.rev=2; cap=200; reset(0); assert(!store);
    cap=4076; reset(0); assert(store && !strcmp(saved.slots[4],"FIVE"));
    /* v0.6 migration: legacy zero settings bytes retain all slots/defaults. */
    assert(equal_settings(settings,defaults));
    assert(!flash[offsetof(SavedRecord,reserved)]);
    unsigned before=writes;
    press(KEY_4); assert(screen==SETTINGS);
    press(KEY_1); press(KEY_2); press(KEY_3);
    assert(staged.speed==2 && staged.repeat==1 && staged.gap==2);
    press(KEY_ACT_EXIT); assert(screen==HOME && equal_settings(settings,defaults) && writes==before);
    press(KEY_4); press(KEY_1); press(KEY_2); press(KEY_3);
    refuse_save=true; press(KEY_4);
    assert(screen==SETTINGS && settings_error && equal_settings(settings,defaults) && writes==before);
    refuse_save=false; press(KEY_4);
    assert(screen==SETTINGS && writes==before+1 && settings.speed==2 && settings.repeat==1 && settings.gap==2);
    assert(!strcmp(rows_seen[6],"SETTINGS SAVED"));
    gAppsUptimeMs+=NOTICE_MS; tick(false);
    assert(screen==SETTINGS && !notice && !rows_seen[6][0]);
    reset(0); assert(settings.speed==2 && settings.repeat==1 && settings.gap==2);
    assert(!strcmp(saved.slots[1],long_text) && !strcmp(saved.slots[4],"FIVE"));
    press(KEY_4); press(KEY_4); assert(writes==before+1); /* no-op */
    assert(screen==SETTINGS && !strcmp(rows_seen[6],"SETTINGS UNCHANGED"));
    press(KEY_5); assert(equal_settings(staged,defaults) && !notice);
    press(KEY_4); reset(0); assert(equal_settings(settings,defaults) && writes==before+2);
    assert(!strcmp(saved.slots[1],long_text));
    flash[offsetof(SavedRecord,reserved)+1]=99;
    reset(0); assert(store && equal_settings(settings,defaults) && !strcmp(saved.slots[4],"FIVE"));
    flash[offsetof(SavedRecord,reserved)+1]=1;
    storage_enabled=false;
    reset(0); press(KEY_4); press(KEY_1); press(KEY_4);
    assert(screen==SETTINGS && settings.speed==2 && writes==before+2);
    assert(!strcmp(rows_seen[6],"SESSION APPLIED"));
    assert(!strcmp(rows_seen[7],"RAM ONLY - NO STORE"));
    press(KEY_ACT_EXIT); assert(screen==HOME);
    reset(0); assert(equal_settings(settings,defaults));
    /* Independent duration checks for every offered speed. */
    static const unsigned units[]={240,150,120,100,80,60};
    for(unsigned i=0;i<COUNT(units);++i) {
        reset(0); settings.speed=(uint8_t)i;
        press(KEY_2); draft("AE T"); press(KEY_ACT_MENU); press(KEY_ACT_MENU);
        assert(screen==SEND && output && previous_bar==0);
        assert(!strncmp(rows_seen[5],"CHAR 1/4",8));
        for(unsigned j=0;screen==SEND && j<5000;++j) { gAppsUptimeMs+=10; tick(false); }
        unsigned u=units[i];
        assert(screen==RESULT && outcome==FINISHED && edge_count==8 && !output);
        assert(edges[1].time-edges[0].time==u);
        assert(edges[2].time-edges[1].time==u);
        assert(edges[3].time-edges[2].time==3*u);
        assert(edges[4].time-edges[3].time==3*u);
        assert(edges[5].time-edges[4].time==u);
        assert(edges[6].time-edges[5].time==7*u);
        assert(edges[7].time-edges[6].time==3*u);
    }
    /* Finite repeat counts, all gaps, rollover during repeat gap. */
    static const unsigned expected_repeats[]={1,2,3,5};
    static const unsigned expected_gaps[]={3000,5000,10000};
    for(unsigned n=0;n<COUNT(expected_repeats);++n) for(unsigned g=0;g<COUNT(expected_gaps);++g) {
        reset(UINT32_MAX-100u); settings.repeat=(uint8_t)n; settings.gap=(uint8_t)g;
        press(KEY_2); draft("E"); press(KEY_ACT_MENU); press(KEY_ACT_MENU);
        unsigned clears=clear_count;
        for(unsigned j=0;screen==SEND && j<6000;++j) {
            gAppsUptimeMs+=10; tick(false);
            if(screen==SEND) assert(clear_count==clears);
            if(screen==SEND && phase==WAIT_REPEAT) assert(!output);
        }
        assert(screen==RESULT && outcome==FINISHED && !output && pass_no==expected_repeats[n]);
        assert(!strncmp(rows_seen[5],"PASSES COMPLETE: ",17) && rows_seen[5][17]==(char)('0'+expected_repeats[n]));
        assert(edge_count==2*expected_repeats[n]);
        for(unsigned j=0;j<edge_count;j+=2) {
            assert(edges[j+1].time-edges[j].time==150);
            if(j) assert(edges[j].time-edges[j-1].time==expected_gaps[g]);
        }
    }
    reset(0); settings.repeat=4; settings.gap=0;
    press(KEY_2); draft("E"); press(KEY_ACT_MENU); press(KEY_ACT_MENU);
    gAppsUptimeMs=150; tick(false);
    assert(screen==SEND && phase==WAIT_REPEAT && remaining_gap==3 && !output && previous_bar==120);
    assert(!strncmp(rows_seen[2],"REPEAT GAP",10));
    assert(!strncmp(rows_seen[3],"NEXT PASS IN 3S",15));
    gAppsUptimeMs=1150; tick(false); assert(remaining_gap==2);
    gAppsUptimeMs=3150; tick(false); assert(output && pass_no==2 && previous_bar==0);
    gAppsUptimeMs=3300; tick(false); assert(phase==WAIT_REPEAT && !output);
    press(KEY_ACT_EXIT); assert(screen==RESULT && outcome==STOPPED && !output);
    gAppsUptimeMs+=20000; tick(false); assert(!output && edge_count==4);
    press(KEY_ACT_MENU); press(KEY_ACT_MENU); assert(output && pass_no==1);
    press(KEY_ACT_MENU); assert(screen==RESULT && !output);
    press(KEY_ACT_MENU); press(KEY_ACT_MENU); gAppsUptimeMs+=150; tick(false);
    assert(phase==WAIT_REPEAT && !output);
    tick(true); assert(screen==RESULT && outcome==INTERRUPTED && !output);
    /* SOS repeats as a single group, not separate letters. */
    reset(0); settings.repeat=1; settings.gap=0; confirm(0); press(KEY_ACT_MENU);
    for(unsigned j=0;screen==SEND && j<3000;++j) { gAppsUptimeMs+=10; tick(false); }
    assert(screen==RESULT && outcome==FINISHED && edge_count==36 && !output);
    assert(edges[18].time-edges[17].time==3000);
    for(unsigned j=0;j<18;++j) assert(edges[j+18].time-edges[18].time==edges[j].time-edges[0].time);
    /* Notice expires across uptime rollover and never swallows a key. */
    reset(UINT32_MAX-100u); feedback("SETTINGS SAVED"); tick(false);
    assert(!strcmp(rows_seen[5],"SETTINGS SAVED"));
    gAppsUptimeMs+=NOTICE_MS-1; tick(false); assert(notice);
    ++gAppsUptimeMs; tick(false); assert(!notice && !rows_seen[5][0]);
    feedback("SETTINGS SAVED"); press(KEY_1); assert(screen==QUICK && !notice);
    /* Validate boundary and storage data without any unbounded reads. */
    char bad[MAX_MESSAGE+1]; memset(bad,'A',sizeof bad);
    assert(!valid_slot(bad) && !strcmp(validate_message(bad),"MESSAGE TOO LONG"));
    bad[MAX_MESSAGE]=0; assert(valid_slot(bad) && !validate_message(bad));
    storage_enabled=true; reset(0);
    unsigned prior=writes;
    for(unsigned i=0;i<SLOT_COUNT;++i) {
        bad[0]=(char)('A'+i);
        assert(commit_slot(i,bad));
    }
    assert(writes==prior+SLOT_COUNT);
    reset(0);
    for(unsigned i=0;i<SLOT_COUNT;++i) {
        assert(strlen(saved.slots[i])==MAX_MESSAGE && saved.slots[i][0]=='A'+(int)i);
    }
    assert(!commit_slot(SLOT_COUNT,bad));
    /* All settings options fit screen, including longest labels. */
    press(KEY_4);
    for(unsigned i=0;i<6;++i) press(KEY_1);
    for(unsigned i=0;i<5;++i) press(KEY_2);
    for(unsigned i=0;i<3;++i) press(KEY_3);
    assert(equal_settings(staged,settings));
    press(KEY_ACT_EXIT); press(KEY_2); press(KEY_HASH);
    assert(!strcmp(rows_seen[4],"0-9 ENTER DIGITS"));
    press(KEY_HASH); assert(!strcmp(rows_seen[4],"2-9 ABC  0 SPACE"));
    leave(); assert(!output && !editor_active);
    puts("PASS: Morse alphabet, 9 preset waveforms, SOS prosign, timing, wraparound, stop, interruption, absent API, custom messages, editor lifecycle, two-line rendering, stable send frame, confirmed clear-all, saved slots, persistence, failed writes, invalid records, legacy settings migration, settings persistence, six speeds, finite and continuous repeats, repeat gaps, progress, feedback expiry, max slot capacity, input hints and display bounds");
    return 0;
}
