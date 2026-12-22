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
        key((KEY_Code_t)(p==ABOUT_PAGE?0:p+1)); assert(page==p); tick(false);
        if(p==CB_PAGE) {
            for(int ch=1;ch<=80;ch++) {
                char b[21], expected[16]; cb_line(b,ch);
                unsigned f=4764250u + (unsigned)((ch-1)%40)*250u + (ch>40?125u:0u);
                snprintf(expected,sizeof expected,"%02d %u.%04u",ch,f/10000u,f%10000u);
                assert(cb_freq(ch)==f && !strncmp(b,expected,11) && strlen(b)<=20);
                key((KEY_Code_t)(ch/10)); tick(false);
                key((KEY_Code_t)(ch%10)); tick(false); assert(cb_ch==ch);
            }
            cb_select(1); key(KEY_STAR); assert(cb_ch==8 && cb_top==8); key(KEY_HASH); assert(cb_ch==1 && cb_top==1);
            cb_select(80); assert(cb_top==74); key(KEY_ACT_DOWN); assert(cb_ch==80);
            key(KEY_9); key(KEY_9); assert(cb_ch==80 && cb_digit==-1);
            key(KEY_HASH); assert(cb_ch==73); key(KEY_STAR); assert(cb_ch==80);
            key(KEY_ACT_MENU); assert(cb_guide); tick(false);
        }
        if(p==MAR_PAGE) {
            assert(COUNT(marine_channels)==74);
            marine_select(0); key(KEY_STAR); assert(mar_pos==6 && mar_top==6); key(KEY_HASH); assert(mar_pos==0 && mar_top==0);
            for(int i=0;i<COUNT(marine_channels);++i) {
                marine_select(i); tick(false);
                key(KEY_ACT_MENU); assert(mar_info); tick(false);
                key(KEY_ACT_MENU); assert(!mar_info); tick(false);
            }
            assert(mar_top==COUNT(marine_channels)-MAR_ROWS);
            key(KEY_ACT_DOWN); assert(mar_pos==COUNT(marine_channels)-1);
            key(KEY_2);key(KEY_1);key(KEY_ACT_MENU);tick(false);
            assert(mar_pos==marine_find(21));
            assert(marine_channels[mar_pos].tx==157050u && marine_rx(&marine_channels[mar_pos])==161650u);
            key(KEY_1);key(KEY_0);key(KEY_2);key(KEY_6);key(KEY_ACT_MENU);tick(false);
            assert(mar_pos==marine_find(1026) && marine_rx(&marine_channels[mar_pos])==0);
            key(KEY_9);key(KEY_9);key(KEY_ACT_MENU);assert(mar_invalid);tick(false);
            key(KEY_STAR); assert(!mar_invalid);tick(false);
            assert(key(KEY_ACT_EXIT)==APPS_STAY && page==-1 && selected==p);tick(false);
            continue;
        }
        if(p==AIR_PAGE) {
            assert(air_tab==-1 && air_selected==0);
            for(int a=0;a<COUNT(air_sections);++a) {
                key((KEY_Code_t)(a+1)); assert(air_tab==a); tick(false);
                unsigned before=draws;
                key(KEY_ACT_MENU); tick(false); assert(air_tab==a && draws==before);
                for(int i=0;i<100;++i) { key(KEY_ACT_DOWN); tick(false); }
                assert(ref_sel==current_ref()->count-1 && top==max_top());
                key(KEY_ACT_EXIT); assert(page==AIR_PAGE && air_tab==-1 && air_selected==a); tick(false);
            }
            key(KEY_ACT_UP); assert(air_selected==1);
            key(KEY_ACT_MENU); assert(air_tab==1); tick(false);
            key(KEY_ACT_EXIT); assert(air_tab==-1);
            assert(key(KEY_ACT_EXIT)==APPS_STAY && page==-1 && selected==p); tick(false);
            continue;
        }
        if(p!=CB_PAGE) {
            unsigned before=draws;
            int old=ref_sel;
            key(KEY_ACT_MENU); tick(false);
            assert(page==p && ref_sel==old && draws==before);
        }
        if(p!=ABOUT_PAGE) {
            key(KEY_STAR); assert(ref_sel==(pages[p].count-1<ROWS?pages[p].count-1:ROWS));
            assert(top==(max_top()<ROWS?max_top():ROWS));tick(false);
            key(KEY_HASH); assert(top==0 && ref_sel==0);tick(false);
        }
        for(int i=0;i<100;i++) { key(KEY_ACT_DOWN); tick(false); }
        assert(top==max_top()); if(p!=ABOUT_PAGE) assert(ref_sel==pages[p].count-1);
        for(int i=0;i<100;i++) { key(KEY_ACT_UP); tick(false); }
        assert(top==0 && ref_sel==0);
        if(p==CB_PAGE) { key(KEY_ACT_MENU); assert(!cb_guide && cb_ch==80); tick(false); }
        assert(key(KEY_ACT_EXIT)==APPS_STAY && page==-1 && selected==p); tick(false);
    }
    assert(key(KEY_ACT_EXIT)==APPS_EXIT);
    assert(cb_restricted(5)&&cb_restricted(35)&&cb_restricted(22)&&cb_restricted(23)&&cb_restricted(61)&&cb_restricted(62)&&cb_restricted(63));
    assert(!cb_restricted(11)&&cb_out(3)&&cb_in(33));
    leave(); enter(); assert(cb_ch==1 && page==-1); puts("PASS: 10 sections, airband submenus, leaf MENU no-op, directory and display bounds");
    return 0;
}
