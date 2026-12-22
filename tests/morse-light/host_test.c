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
const void *SYS_Feature(uint16_t id,uint16_t rev)
{
    assert(id==SYS_FEATURE_LIGHT && rev==1);
    return feature_enabled?&feature:0;
}
void Clear(const char *a,const char *b) { assert(strlen(a)<=12 && strlen(b)<=20); }
void UI_PrintString(const char *s,uint8_t x,uint8_t y,uint16_t fg,uint16_t bg,uint8_t size)
{
    (void)fg;(void)bg;
    assert(strlen(s)<=20 && x+strlen(s)*6<=126 && y+8<=128 && size==1);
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
    for(unsigned t=0;screen==SEND && t<15000;++t) {
        gAppsUptimeMs+=10; tick(false);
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
    reset(0); press(KEY_3); assert(screen==ABOUT); press(KEY_ACT_EXIT);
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
    press(KEY_ACT_EXIT); draft("1234567890123456789012345678901234567890");
    press(KEY_1); assert(editor.len==40);
    press(KEY_ACT_MENU); assert(screen==CONFIRM && !output);
    press(KEY_ACT_EXIT); press(KEY_ACT_EXIT); assert(screen==HOME && !editor_active);
    press(KEY_1); press(KEY_8); assert(screen==CONFIRM && !custom);
    press(KEY_ACT_EXIT); press(KEY_ACT_EXIT); press(KEY_2);
    assert(screen==EDIT && strlen(message)==40);
    leave(); assert(!editor_active && !output);
    puts("PASS: Morse alphabet, 9 preset waveforms, SOS prosign, timing, wraparound, stop, interruption, absent API, custom messages, editor lifecycle and display bounds");
    return 0;
}
