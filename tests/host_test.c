#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../vk-ham-ref/vk-ham-ref.c"
static unsigned draws;
void Clear(const char *a, const char *b) { assert(strlen(a) <= 21); assert(strlen(b) <= 21); ++draws; }
void Print(int r, const char *t, uint16_t c) { (void)c; assert(r >= 0 && r <= 9); if(strlen(t)>21) fprintf(stderr,"Too long: %s\n",t); assert(strlen(t)<=21); }
void ST7735S_FillRect(uint8_t x,uint8_t y,uint8_t w,uint8_t h,uint16_t c) { (void)c; assert(x+w<=128 && y+h<=128); }
int main(void) {
    enter(); assert(page==-1 && selected==0); tick(true);
    unsigned d=draws; tick(false); assert(draws==d);
    key(KEY_ACT_UP); assert(selected==COUNT(pages)-1); tick(false);
    key(KEY_ACT_DOWN); assert(selected==0); key(KEY_ACT_MENU); assert(page==0); tick(false);
    for(int p=0;p<COUNT(pages);++p) {
        key((KEY_Code_t)(p+1)); assert(page==p && top==0); tick(false);
        for(int i=0;i<100;i++) { key(KEY_ACT_DOWN); tick(false); }
        assert(top==max_top());
        for(int i=0;i<100;i++) { key(KEY_ACT_UP); tick(false); }
        assert(top==0); key(KEY_OTHER); assert(page==p);
        key(KEY_ACT_MENU); assert(page==-1 && selected==p); tick(false);
    }
    assert(key(KEY_ACT_EXIT)==APPS_EXIT); key(KEY_1); assert(key(KEY_ACT_EXIT)==APPS_EXIT);
    leave(); enter(); assert(selected==0 && page==-1); puts("PASS: seven sections, all rendered lines, key navigation, scroll limits, exit and idle redraw");
    return 0;
}
