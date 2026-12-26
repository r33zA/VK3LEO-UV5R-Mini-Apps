#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../vk-ham-ref/vk-ham-ref.c"
static unsigned draws, row_highlights;
static const char *expected_text;
static uint16_t expected_color, expected_bg;
static unsigned color_checks_run;
static unsigned color_matches;

static void watch_color(const char *text, uint16_t color)
{
    expected_text=text;
    expected_color=color;
    expected_bg=COLOR_BG;
    color_matches=0;
}

static void confirm_color(void)
{
    assert(color_matches>0);
    expected_text=NULL;
    ++color_checks_run;
}

_Static_assert(COUNT(pages)==10,"main page count");
_Static_assert(COUNT(regions)==8,"VK region count");
_Static_assert(COUNT(airport_sections)==60,"airport count");
_Static_assert(COUNT(marine_channels)==74,"marine count");
void Clear(const char *a,const char *b) { assert(strlen(a)<=12 && strlen(b)<=20); ++draws; row_highlights=0; }
void UI_PrintString(const char *s,uint8_t x,uint8_t y,uint16_t fg,uint16_t bg,uint8_t size) {

    if(expected_text && !strcmp(s,expected_text)) {
        assert(fg==expected_color);
        assert(bg==expected_bg);
        ++color_matches;
    }

    if(bg==COLOR_ACCENT) ++row_highlights;
    if(strlen(s)>20 || x+strlen(s)*6>126) fprintf(stderr,"Overflow: %s at %u\n",s,x);
    assert(strlen(s)<=20 && size==1 && x+strlen(s)*6<=126 && y+8<=128);
}
void ST7735S_FillRect(uint8_t x,uint8_t y,uint8_t w,uint8_t h,uint16_t c) { if(c==COLOR_ACCENT && w>2) ++row_highlights; assert(x+w<=128 && y+h<=128); }
static void press(KEY_Code_t k) { assert(key(k)==APPS_STAY); tick(false); }
static void scroll_checks(void) {
    const Page *p=current_ref();
    assert(p->count>0 && top==0);
    assert(row_highlights==0);
    int limit=max_top();
    unsigned before=draws;
    press(KEY_ACT_UP);
    assert(top==0 && draws==before && row_highlights==0);
    press(KEY_ACT_DOWN);
    assert(top==(limit>0?1:0) && row_highlights==0);
    assert(draws==before+(limit>0?1u:0u));
    press(KEY_ACT_UP); assert(top==0 && row_highlights==0);
    press(KEY_STAR); assert(top==(limit<ROWS?limit:ROWS) && row_highlights==0);
    press(KEY_HASH); assert(top==0 && row_highlights==0);
    for(int i=0;i<p->count+2;++i) {
        int expected=top<limit?top+1:limit;
        before=draws; int old=top;
        press(KEY_ACT_DOWN);
        assert(top==expected && draws==before+(old!=top?1u:0u) && row_highlights==0);
    }
    assert(top==limit);
    for(int i=0;i<p->count+2;++i) {
        int expected=top>0?top-1:0;
        press(KEY_ACT_UP); assert(top==expected && row_highlights==0);
    }
    assert(top==0);
}
static void leaf(void) {
    const Page *p=current_ref();
    unsigned before=draws;
    press(KEY_ACT_MENU); assert(draws==before && current_ref()==p);
    press(KEY_1); assert(draws==before && current_ref()==p);
    scroll_checks();
}

static void expect_ref_color(const char *line,
                             const char *token,
                             uint16_t color)
{
    watch_color(token,color);
    ref_row(0,line);
    confirm_color();
}

static void color_checks(void)
{
    enter();

    page=0;
    sub_tab=2;

    expect_ref_color("-0.600 BLOCK A",
                     "-0.600",COLOR_INFO);
    expect_ref_color("+0.600 BLOCK B/C",
                     "+0.600",COLOR_INFO);
    expect_ref_color("+0.600 BLOCK B/C",
                     "BLOCK B/C",COLOR_TEXT);
    expect_ref_color("TX MINUS RX (MHZ)",
                     "TX MINUS RX (MHZ)",COLOR_DIM);

    expect_ref_color("WIA FEB 2026 PP18-19",
                     "WIA FEB 2026 PP18-19",COLOR_DIM);

    page=8;
    expect_ref_color("A  ALFA","A",COLOR_RX);
    expect_ref_color("A  ALFA"," ALFA",COLOR_TEXT);

    page=AIR_PAGE;
    sub_tab=2;
    expect_ref_color("CTAF TRAFFIC ADVIS.",
                     "CTAF",COLOR_RX);
    expect_ref_color("NOT FOR FLIGHT USE",
                     "NOT FOR FLIGHT USE",COLOR_WARN);

    expect_ref_color("ERSA 26 NOV 2026",
                     "ERSA 26 NOV 2026",COLOR_DIM);

    page=ABOUT_PAGE;
    expect_ref_color("VK HAM REF " APP_VERSION,
                     "VK HAM REF " APP_VERSION,
                     COLOR_INFO);

    watch_color("--",COLOR_DIM);
    marine_value(3,"SHIP TX",0);
    confirm_color();

    mar_pos=0;
    mar_info=true;
    watch_color("DUPLEX CHANNEL",COLOR_DIM);
    draw_marine();
    confirm_color();

    enter();
    tick(true);
    press(KEY_3);
    press(KEY_0);
    watch_color("INVALID CHANNEL",COLOR_TX);
    press(KEY_0);
    confirm_color();

    enter();
    tick(true);
    press(KEY_5);
    press(KEY_9);
    press(KEY_9);
    watch_color("NO SUCH CHANNEL",COLOR_TX);
    press(KEY_ACT_MENU);
    confirm_color();

    enter();
    tick(true);
    press(KEY_7);
    press(KEY_2);
    press(KEY_1);
    press(KEY_0);
    watch_color("INVALID AIRPORT",COLOR_TX);
    press(KEY_0);
    confirm_color();

    /* Callsign reference. */
    enter();
    page=5;
    expect_ref_color("VK3 VICTORIA",
                     "VK3",COLOR_RX);
    expect_ref_color("VK3 VICTORIA",
                     " VICTORIA",COLOR_TEXT);
    expect_ref_color("TRADITIONAL VK AREAS",
                     "TRADITIONAL VK AREAS",COLOR_DIM);
    expect_ref_color("VK0/VK9: 12 MONTHS",
                     "VK0/VK9: 12 MONTHS",COLOR_TEXT);

    /* Frequencies following mode labels. */
    page=0;
    sub_tab=3;
    expect_ref_color("EME 144.110-144.200",
                     "144.110-144.200",COLOR_INFO);
    expect_ref_color("WSPR 144.4904-.4906",
                     "144.4904-.4906",COLOR_INFO);
    expect_ref_color("EME 144.110-144.200",
                     "EME ",COLOR_TEXT);

    page=1;
    expect_ref_color("EME 432.000-432.100",
                     "432.000-432.100",COLOR_INFO);

    /* Region selection and contrast. */
    enter();
    tick(true);
    press(KEY_7);
    press(KEY_2);

    watch_color("VK2",COLOR_RX);
    draw();
    confirm_color();

    watch_color("VK1 ACT",COLOR_TEXT);
    expected_bg=COLOR_ACCENT;
    draw();
    confirm_color();

    /* Airport directory. */
    press(KEY_2);

    watch_color("YMAY",COLOR_RX);
    draw();
    confirm_color();

    watch_color(" ALBURY",COLOR_TEXT);
    draw();
    confirm_color();

    watch_color("01 YSSY SYDNEY",COLOR_TEXT);
    expected_bg=COLOR_ACCENT;
    draw();
    confirm_color();

    /* Individual airport reference. */
    press(KEY_0);
    press(KEY_1);

    watch_color("YSSY",COLOR_RX);
    draw();
    confirm_color();

    watch_color(" SYDNEY",COLOR_TEXT);
    draw();
    confirm_color();

    assert(color_checks_run==31);
    printf("PASS: %u targeted UI colour checks\n",
           color_checks_run);
}

int main(void) {
    color_checks();

    enter(); tick(true); assert(row_highlights>0); unsigned d=draws; tick(false); assert(draws==d);
    press(KEY_ACT_UP); assert(selected==9); press(KEY_ACT_DOWN); assert(selected==0);
    for(int p=0;p<COUNT(pages);++p) {
        press((KEY_Code_t)(p==ABOUT_PAGE?0:p+1)); assert(page==p);
        int count; const Page *g=section_group(p,&count);
        if(g) {
            for(int i=0;i<count;++i) {
                press((KEY_Code_t)(i+1)); assert(sub_tab==i);
                if(region_menu()) {
                    assert(COUNT(airport_sections)==60 && COUNT(regions)==8);
                    int total=0;
                    for(int r=0;r<COUNT(regions);++r) {
                        const Region *reg=&regions[r];
                        assert(reg->first==total); total+=reg->count;
                        press((KEY_Code_t)(r+1));
                        assert(airport_menu() && region_tab==r && airport_selected==0 && row_highlights>0);
                        for(int j=0;j<reg->count;++j) {
                            if(j) press(KEY_ACT_DOWN);
                            assert(airport_selected==j);
                            int saved=airport_top;
                            press(KEY_ACT_MENU); assert(airport_tab==j);
                            assert(current_ref()==&airport_sections[reg->first+j]);
                            leaf(); press(KEY_ACT_EXIT);
                            assert(airport_menu() && airport_selected==j && airport_top==saved);
                        }
                        /* Check every airport's number and two-digit shortcut. */
                        for(int j=0;j<reg->count;++j) {
                            int number=j+1;
                            const char *label=airport_sections[reg->first+j].label;
                            assert(label[0]=='0'+number/10 && label[1]=='0'+number%10 && label[2]==' ');
                            assert(strlen(label)<=20);
                            press((KEY_Code_t)(number/10));
                            assert(airport_menu() && airport_digit==number/10);
                            press((KEY_Code_t)(number%10));
                            assert(airport_tab==j && airport_selected==j && airport_digit==-1 && !airport_invalid);
                            assert(current_ref()==&airport_sections[reg->first+j]);
                            int saved=airport_top;
                            press(KEY_ACT_EXIT);
                            assert(airport_menu() && airport_selected==j && airport_top==saved);
                        }
                        /* Invalid numbers leave the selected airport unchanged. */
                        int saved=airport_selected;
                        press(KEY_0); press(KEY_0);
                        assert(airport_menu() && airport_invalid && airport_selected==saved);
                        press(KEY_9); press(KEY_9);
                        assert(airport_menu() && airport_invalid && airport_selected==saved);
                        int beyond=reg->count+1;
                        press((KEY_Code_t)(beyond/10)); press((KEY_Code_t)(beyond%10));
                        assert(airport_menu() && airport_invalid && airport_selected==saved);
                        /* Cancel a partial entry without leaving the directory. */
                        press(KEY_0); press(KEY_ACT_EXIT);
                        assert(airport_menu() && airport_digit==-1 && !airport_invalid);
                        press(KEY_1); press(KEY_ACT_UP);
                        assert(airport_digit==-1 && !airport_invalid);
                        press(KEY_HASH); assert(airport_selected<INDEX_ROWS);
                        press(KEY_0); press(KEY_1); assert(airport_tab==0); press(KEY_ACT_EXIT);
                        press(KEY_STAR);
                        assert(airport_selected==(reg->count>INDEX_ROWS?INDEX_ROWS:reg->count-1));
                        press(KEY_1); press(KEY_ACT_MENU);
                        assert(airport_tab==airport_selected && airport_digit==-1);
                        press(KEY_ACT_EXIT);
                        press(KEY_ACT_EXIT);
                        assert(region_menu() && region_selected==r);
                    }
                    assert(total==60);
                } else leaf();
                press(KEY_ACT_EXIT); assert(page==p && sub_tab==-1 && sub_selected==i);
            }
            press(KEY_ACT_MENU); assert(sub_tab==count-1); press(KEY_ACT_EXIT);
        } else if(p==CB_PAGE) {
            for(int ch=1;ch<=80;++ch) {
                char b[21], expected[16]; cb_line(b,ch);
                unsigned f=4764250u+(unsigned)((ch-1)%40)*250u+(ch>40?125u:0u);
                snprintf(expected,sizeof expected,"%02d %u.%04u",ch,f/10000u,f%10000u);
                assert(cb_freq(ch)==f && !strncmp(b,expected,11) && strlen(b)<=20);
                press((KEY_Code_t)(ch/10)); press((KEY_Code_t)(ch%10)); assert(cb_ch==ch);
            }
            cb_select(40); tick(false);
            press(KEY_0); press(KEY_0); assert(cb_invalid && cb_ch==40);
            press(KEY_9); press(KEY_9); assert(cb_invalid && cb_ch==40);
            press(KEY_0); press(KEY_ACT_EXIT); assert(page==CB_PAGE && cb_digit==-1 && !cb_invalid);
            press(KEY_8); press(KEY_ACT_UP); assert(cb_digit==-1 && cb_ch==39);
            cb_select(1); press(KEY_STAR); assert(cb_ch==8 && cb_top==8);
            press(KEY_HASH); assert(cb_ch==1 && cb_top==1);
            assert(row_highlights>0);
            press(KEY_ACT_MENU); assert(cb_guide);
            scroll_checks();
            for(int i=0;i<100;++i) press(KEY_ACT_DOWN);
            assert(top==max_top());
            press(KEY_ACT_MENU); assert(!cb_guide && top==0 && row_highlights>0);
            press(KEY_ACT_MENU); assert(cb_guide);
            press(KEY_ACT_EXIT); assert(page==CB_PAGE && !cb_guide);
        } else if(p==MAR_PAGE) {
            assert(COUNT(marine_channels)==74);
            for(int i=0;i<COUNT(marine_channels);++i) {
                marine_select(i); tick(false); assert(row_highlights>0); press(KEY_ACT_MENU); assert(mar_info && row_highlights==0);
                press(KEY_ACT_EXIT); assert(page==MAR_PAGE && !mar_info);
            }
            press(KEY_2); press(KEY_1); press(KEY_ACT_MENU);
            assert(mar_pos==marine_find(21) && marine_rx(&marine_channels[mar_pos])==161650u);
            press(KEY_1); press(KEY_0); press(KEY_2); press(KEY_6); press(KEY_ACT_MENU);
            assert(mar_pos==marine_find(1026));
            press(KEY_9); press(KEY_9); press(KEY_ACT_MENU); assert(mar_invalid);
            press(KEY_STAR); assert(!mar_invalid);
            int saved=mar_pos;
            press(KEY_2); press(KEY_ACT_EXIT); assert(page==MAR_PAGE && mar_digits==0 && mar_pos==saved);
            assert(marine_rx(&marine_channels[marine_find(6)])==156300u);
            assert(marine_rx(&marine_channels[marine_find(1026)])==0);
            assert(marine_rx(&marine_channels[marine_find(2026)])==161900u);
            assert(marine_digital(M_DSC) && marine_digital(M_VDES) && !marine_digital(M_AISSAT));
        } else leaf();
        press(KEY_ACT_EXIT); assert(page==-1 && selected==p);
    }
    assert(key(KEY_ACT_EXIT)==APPS_EXIT);
    assert(cb_restricted(5)&&cb_restricted(35)&&cb_restricted(22)&&cb_restricted(23)&&cb_restricted(61)&&cb_restricted(62)&&cb_restricted(63));
    leave(); enter(); assert(page==-1 && cb_ch==1);
    /* Deterministic mixed navigation, including repeated exits/re-entry. */
    uint32_t seed=0x12345678u;
    for(int i=0;i<20000;++i) {
        seed=seed*1664525u+1013904223u;
        KEY_Code_t k=(KEY_Code_t)((seed>>16)%((unsigned)KEY_HASH+1));
        AppsResult_t result=key(k);
        if(result==APPS_EXIT) { assert(page==-1); leave(); enter(); }
        else assert(result==APPS_STAY);
        tick(false);
        assert(page>=-1 && page<COUNT(pages));
        assert(selected>=0 && selected<COUNT(pages));
        assert(cb_ch>=1 && cb_ch<=80);
        assert(cb_top>=1 && cb_top<=80-CB_ROWS+1);
        assert(mar_pos>=0 && mar_pos<COUNT(marine_channels));
        if(airport_menu()) assert(airport_selected>=0 && airport_selected<regions[region_tab].count);
    }
    puts("PASS: nested menus, 60 airports and two-digit shortcuts, all leaf screens, 80 CB positions, 74 marine rows, navigation, direct reference scrolling, highlight rules, display bounds and 20000 mixed keys");
    return 0;
}
