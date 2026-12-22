#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../vk-ham-ref/vk-ham-ref.c"
static unsigned draws;
void Clear(const char *a, const char *b) { assert(strlen(a)<=20 && strlen(b)<=20); ++draws; }
void UI_PrintString(const char *s,uint8_t x,uint8_t y,uint16_t fg,uint16_t bg,uint8_t size) {
    (void)fg; (void)bg;
    if(strlen(s)>20) fprintf(stderr,"Too long: %s\n",s);
    assert(strlen(s)<=20 && size==1 && x+strlen(s)*6<=126 && y+8<=128);
}
void ST7735S_FillRect(uint8_t x,uint8_t y,uint8_t w,uint8_t h,uint16_t c) { (void)c; assert(x+w<=128 && y+h<=128); }
int main(void) {
    enter(); assert(page==-1 && selected==0); tick(true);
    unsigned d=draws; tick(false); assert(draws==d);
    key(KEY_ACT_UP); assert(selected==COUNT(pages)-1); tick(false);
    key(KEY_ACT_DOWN); assert(selected==0);
    for(int p=0;p<COUNT(pages);++p) {
        key((KEY_Code_t)(p+1)); assert(page==p); tick(false);
        if(p==CB_PAGE) {
            for(int ch=1;ch<=80;ch++) {
                char b[21], expected[16]; cb_line(b,ch);
                unsigned f=4764250u + (unsigned)((ch-1)%40)*250u + (ch>40?125u:0u);
                snprintf(expected,sizeof expected,"%02d %u.%04u",ch,f/10000u,f%10000u);
                assert(cb_freq(ch)==f && !strncmp(b,expected,11) && strlen(b)<=20);
                key((KEY_Code_t)(ch/10)); tick(false);
                key((KEY_Code_t)(ch%10)); tick(false); assert(cb_ch==ch);
            }
            assert(cb_top==74); key(KEY_ACT_DOWN); assert(cb_ch==80);
            key(KEY_9); key(KEY_9); assert(cb_ch==80 && cb_digit==-1);
            key(KEY_STAR); assert(cb_ch==73); key(KEY_HASH); assert(cb_ch==80);
            key(KEY_ACT_MENU); assert(cb_guide); tick(false);
        }
        for(int i=0;i<100;i++) { key(KEY_ACT_DOWN); tick(false); }
        assert(top==max_top());
        for(int i=0;i<100;i++) { key(KEY_ACT_UP); tick(false); }
        assert(top==0);
        if(p==CB_PAGE) { key(KEY_ACT_MENU); assert(!cb_guide && cb_ch==80); tick(false); }
        assert(key(KEY_ACT_EXIT)==APPS_STAY && page==-1 && selected==p); tick(false);
    }
    assert(key(KEY_ACT_EXIT)==APPS_EXIT);
    assert(cb_restricted(5)&&cb_restricted(35)&&cb_restricted(22)&&cb_restricted(23)&&cb_restricted(61)&&cb_restricted(62)&&cb_restricted(63));
    assert(!cb_restricted(11)&&cb_out(3)&&cb_in(33));
    leave(); enter(); assert(cb_ch==1 && page==-1); puts("PASS: 80 CB frequencies, display bounds, navigation and idle redraw");
    return 0;
}
