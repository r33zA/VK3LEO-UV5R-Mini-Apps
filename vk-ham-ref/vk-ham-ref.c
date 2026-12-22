/* VK HAM REF 0.2: Australian radio quick reference.
 * Original code using the Open-UV5R-Mini public app API.
 * No radio tuning, transmitting, settings writes or persistent storage.
 * SPDX-License-Identifier: MIT
 */
#include "app/userapp.h"

#define APP_VERSION "0.2"
#define APP_AUTHOR "@r33zA"
#define APP_SYSTEM "1.0.26"
#define ROWS 9
#define CB_ROWS 7
#define CB_PAGE 2
#define COUNT(a) ((int)(sizeof(a) / sizeof((a)[0])))

/* All strings fit the documented 21-column display. Ranges are MHz.
 * This is a selected quick reference, not an exhaustive band plan.
 */
static const char *const two[] = {
    "144-148 MHZ PRIMARY", "144.100 SSB CALL", "144.174 FT8", "145.175 APRS",
    "145.800-146.000 SAT", "146.500 FM CALL", "FM SIMPLEX SEGMENTS:",
    "145.2125-145.4875", "145.6625-145.8000", "146.4125-146.6125",
    "147.3875-147.5625", "FM RPT TYPICAL SHIFT", "-0.600 / +0.600 MHZ",
    "SOME USE OTHER SHIFT", "CHECK LOCAL RPT DATA", "WIA FEB 2026"
};
static const char *const seventy[] = {
    "430-450 MHZ", "SECONDARY", "432.100 SSB CALL", "432.313 FT8",
    "435-438 SATELLITES", "438.950 WICEN FM", "439.000 FM CALL",
    "439.100 APRS", "439.200 DIGITAL CALL", "FM SIMPLEX SEGMENTS:",
    "438.9375-439.0375", "439.2375-439.6125", "RPT SHIFTS -7 / -5",
    "CHECK LOCAL RPT DATA", "433.050-434.790 LIPD", "NO LIPD PROTECTION",
    "AVOID HARMFUL", "INTERF.", "WIA FEB 2026"
};
static const char *const cb[] = {
    "AU UHF CB GUIDE", "05/35 EMERGENCY ONLY", "USE 000 WHEN", "POSSIBLE",
    "NO TONES ON 05/35", "22/23 DATA, NO VOICE", "61-63 GUARD, NO TX",
    "RPT OUT 01-08,41-48", "RPT IN 31-38,71-78", "RPT SHIFT +0.750 MHZ",
    "DO NOT INTERFERE", "WITH REPEATERS", "10 4WD (COMMON USE)",
    "11 TRADITIONAL CALL", "18 CARAVANS (COMMON)", "29 M1/PACIFIC HWY",
    "40 ROAD / TRUCKS", "ROAD USE IS CUSTOM", "USE COMPLIANT CB SET",
    "ACMA CLASS LICENCE", "25 JUL 2026 UPDATE"
};
static const char *const packet[] = {
    "145.175 VK APRS", "439.100 VK UHF APRS", "145.200 WICEN APRS",
    "147.575 AX.25 DATA", "147.600 AX.25 DATA", "1200 BAUD VHF APRS",
    "BELL 202 AFSK", "1200 / 2200 HZ", "WIA FEB 2026"
};
static const char *const marine[] = {
    "MARINE VHF (MHZ)", "16 156.800 VOICE", "DISTRESS / CALLING",
    "70 156.525 DSC ONLY", "NO VOICE ON CH70", "67 156.375 SAFETY",
    "SUPPLEMENT TO CH16", "06 156.300 SAR", "13 156.650 SAFETY",
    "MARINE RULES APPLY", "USE COMPLIANT MARINE", "EQUIPMENT FOR TX"
};
static const char *const calls[] = {
    "USUAL VK CALL AREAS", "VK0 ANTARCTICA", "VK1 ACT", "VK2 NSW", "VK3 VICTORIA",
    "VK4 QUEENSLAND", "VK5 SOUTH AUSTRALIA", "VK6 WEST AUSTRALIA", "VK7 TASMANIA",
    "VK8 NORTHERN TERR.", "VK9 EXT. TERRITORIES", "PREFIX MAY DIFFER",
    "FROM ACTUAL LOCATION"
};
static const char *const about[] = {
    "VK HAM REF 0.2", "BY VK3LEO / R33ZA", "AUSTRALIAN QUICK REF", "WIA FEB 2026 PLAN",
    "ACMA / AMSA GUIDANCE", "SELECTED INFO ONLY", "CHECK CURRENT RULES", "NO RADIO CONTROL",
    "EXIT BACK TO INDEX", "EXIT AGAIN TO LEAVE"
};

typedef struct { const char *title; const char *label; const char *const *lines; int count; } Page;
static const Page pages[] = {
    {"2M BAND", "1  2M BAND", two, COUNT(two)},
    {"70CM BAND", "2  70CM BAND", seventy, COUNT(seventy)},
    {"UHF CB", "3  UHF CB", cb, COUNT(cb)},
    {"APRS / PACKET", "4  APRS / PACKET", packet, COUNT(packet)},
    {"MARINE VHF", "5  MARINE VHF", marine, COUNT(marine)},
    {"CALL PREFIXES", "6  CALL PREFIXES", calls, COUNT(calls)},
    {"ABOUT", "7  ABOUT", about, COUNT(about)}
};
static int selected, page, top, cb_ch, cb_top, cb_digit;
static bool dirty, cb_guide;

static void enter(void)
{
    selected = 0; page = -1; top = 0;
    cb_ch = 1; cb_top = 1; cb_digit = -1;
    cb_guide = false; dirty = true;
}
static void leave(void) { }

static int max_top(void)
{
    int n = pages[page].count - ROWS;
    return n > 0 ? n : 0;
}
static void open_page(int p)
{
    selected = page = p;
    top = 0; cb_digit = -1; cb_guide = false;
    dirty = true;
}
static void index_page(void)
{
    page = -1; top = 0; cb_digit = -1;
    cb_guide = false; dirty = true;
}
static void cb_select(int ch)
{
    if (ch < 1) ch = 1;
    if (ch > 80) ch = 80;
    cb_ch = ch;
    if (ch < cb_top) cb_top = ch;
    if (ch >= cb_top + CB_ROWS) cb_top = ch - CB_ROWS + 1;
    cb_digit = -1; dirty = true;
}
/* Units of 100 Hz; channels 41-80 are the interleaved raster.
 * 61-63 have nominal centres only and are not authorised channels. */
static uint32_t cb_freq(int ch)
{
    return ch <= 40 ? 4764250u + (uint32_t)(ch - 1) * 250u
                    : 4764375u + (uint32_t)(ch - 41) * 250u;
}
static bool cb_out(int ch) { return ch <= 8 || (ch >= 41 && ch <= 48); }
static bool cb_in(int ch) { return (ch >= 31 && ch <= 38) || (ch >= 71 && ch <= 78); }
static bool cb_restricted(int ch)
{
    return ch == 5 || ch == 35 || ch == 22 || ch == 23 || (ch >= 61 && ch <= 63);
}
static const char *cb_use(int ch)
{
    if (ch == 5 || ch == 35) return "EMER";
    if (ch == 22 || ch == 23) return "DATA";
    if (ch >= 61 && ch <= 63) return "NO TX";
    if (cb_out(ch)) return "RPT OUT";
    if (cb_in(ch)) return "RPT IN";
    switch (ch) {
    case 10: return "4WD";
    case 11: return "CALL";
    case 18: return "CARAVAN";
    case 29: return "M1 ROAD";
    case 40: return "ROAD";
    default: return "GENERAL";
    }
}
static const char *cb_detail(int ch)
{
    if (ch == 5) return "EMERGENCY / RPT OUT";
    if (ch == 35) return "EMERGENCY / RPT IN";
    if (ch == 22 || ch == 23) return "DATA ONLY - NO VOICE";
    if (ch >= 61 && ch <= 63) return "GUARD - NO TX";
    if (cb_out(ch)) return "RPT TX +0.750 MHZ";
    if (cb_in(ch)) return "RPT RX -0.750 MHZ";
    switch (ch) {
    case 10: return "4WD CONVOY (CUSTOM)";
    case 11: return "CALL (TRADITIONAL)";
    case 18: return "CARAVAN (CUSTOM)";
    case 29: return "M1/PACIFIC (CUSTOM)";
    case 40: return "TRUCKS (CUSTOM)";
    default: return "GENERAL VOICE";
    }
}
static void cb_line(char *b, int ch)
{
    uint32_t f = cb_freq(ch);
    const char *use = cb_use(ch);
    int i = 0;
    b[i++] = (char)('0' + ch / 10);
    b[i++] = (char)('0' + ch % 10);
    b[i++] = ' ';
    for (uint32_t div = 1000000u; div; div /= 10u) {
        b[i++] = (char)('0' + (f / div) % 10u);
        if (div == 10000u) b[i++] = '.';
    }
    b[i++] = ' ';
    while (*use) b[i++] = *use++;
    b[i] = 0;
}
static void row(int r, const char *s, uint16_t fg, bool highlight)
{
    uint8_t y = (uint8_t)(16 + 11 * r);
    uint16_t bg = highlight ? COLOR_ACCENT : COLOR_BG;
    if (highlight) ST7735S_FillRect(0, (uint8_t)(y - 1), 124, 11, bg);
    UI_PrintString(s, 2, y, fg, bg, 1);
}
static void scrollbar(int pos, int max, int visible, int count)
{
    if (max <= 0) return;
    int h = 96 * visible / count;
    if (h < 5) h = 5;
    ST7735S_FillRect(126, 16, 2, 96, COLOR_FAINT);
    ST7735S_FillRect(126, (uint8_t)(16 + (96 - h) * pos / max),
                     2, (uint8_t)h, COLOR_ACCENT);
}
static void footer(const char *s)
{
    ST7735S_FillRect(0, 113, 128, 1, COLOR_FAINT);
    row(9, s, COLOR_DIM, false);
}
static bool begins(const char *s, const char *prefix)
{
    while (*prefix) if (*s++ != *prefix++) return false;
    return true;
}
static uint16_t ref_color(const char *s)
{
    if (begins(s, "NO ") || begins(s, "USE ") || begins(s, "CHECK ") ||
        begins(s, "05/35") || begins(s, "22/23") || begins(s, "61-63") ||
        begins(s, "DO NOT") || begins(s, "DISTRESS"))
        return COLOR_WARN;
    if (*s >= '0' && *s <= '9') return COLOR_INFO;
    return COLOR_TEXT;
}
static void draw(void)
{
    if (page < 0) {
        Clear("VK HAM REF", "");
        row(0, "AUSTRALIAN RADIO", COLOR_INFO, false);
        for (int i = 0; i < COUNT(pages); ++i)
            row(i + 1, pages[i].label, COLOR_TEXT, i == selected);
        row(8, "1-7 QUICK SELECT", COLOR_DIM, false);
        footer("MENU OPEN  EXIT");
    } else if (page == CB_PAGE && !cb_guide) {
        char b[21];
        Clear("UHF CB", "");
        row(0, "CH FREQUENCY USE", COLOR_INFO, false);
        for (int i = 0; i < CB_ROWS; ++i) {
            int ch = cb_top + i;
            cb_line(b, ch);
            row(i + 1, b, cb_restricted(ch) ? COLOR_WARN : COLOR_TEXT, ch == cb_ch);
        }
        row(8, cb_detail(cb_ch), cb_restricted(cb_ch) ? COLOR_WARN : COLOR_INFO, false);
        scrollbar(cb_top - 1, 80 - CB_ROWS, CB_ROWS, 80);
        if (cb_digit >= 0) {
            char jump[] = "GO TO CH 0_";
            jump[9] = (char)('0' + cb_digit);
            footer(jump);
        } else footer("MENU INFO  01-80");
    } else {
        const Page *p = &pages[page];
        Clear(page == CB_PAGE ? "CB GUIDE" : p->title, "");
        for (int i = 0; i < ROWS && top + i < p->count; ++i)
            row(i, p->lines[top + i], ref_color(p->lines[top + i]), false);
        scrollbar(top, max_top(), ROWS, p->count);
        footer(page == CB_PAGE ? "MENU LIST  EXIT" : "UP/DN  EXIT BACK");
    }
}
static AppsResult_t key(KEY_Code_t k)
{
    int digit = KEY_Digit(k);
    if (k == KEY_ACT_EXIT) {
        if (page < 0) return APPS_EXIT;
        index_page(); return APPS_STAY;
    }
    if (page == CB_PAGE && !cb_guide) {
        if (digit >= 0) {
            if (cb_digit < 0) { cb_digit = digit; dirty = true; }
            else {
                int ch = cb_digit * 10 + digit;
                cb_digit = -1; dirty = true;
                if (ch >= 1 && ch <= 80) cb_select(ch);
            }
        } else if (k == KEY_ACT_UP) cb_select(cb_ch - 1);
        else if (k == KEY_ACT_DOWN) cb_select(cb_ch + 1);
        else if (k == KEY_STAR) cb_select(cb_ch - CB_ROWS);
        else if (k == KEY_HASH) cb_select(cb_ch + CB_ROWS);
        else if (k == KEY_ACT_MENU) { cb_guide = true; cb_digit = -1; top = 0; dirty = true; }
        return APPS_STAY;
    }
    if (page == CB_PAGE && cb_guide && k == KEY_ACT_MENU) {
        cb_guide = false; top = 0; dirty = true; return APPS_STAY;
    }
    if (digit >= 1 && digit <= COUNT(pages)) { open_page(digit - 1); return APPS_STAY; }
    if (k == KEY_ACT_MENU) {
        if (page < 0) open_page(selected); else index_page();
    } else if (page < 0) {
        if (k == KEY_ACT_UP) { selected = (selected + COUNT(pages) - 1) % COUNT(pages); dirty = true; }
        else if (k == KEY_ACT_DOWN) { selected = (selected + 1) % COUNT(pages); dirty = true; }
    } else {
        if (k == KEY_ACT_UP && top > 0) { --top; dirty = true; }
        else if (k == KEY_ACT_DOWN && top < max_top()) { ++top; dirty = true; }
    }
    return APPS_STAY;
}
static AppsResult_t tick(bool full)
{
    if (full || dirty) { draw(); dirty = false; }
    return APPS_STAY;
}
USER_APP("VK HAM REF", enter, key, tick, leave,
         "UP/DN  MOVE/SCROLL\nMENU  OPEN/INFO\n1-7  SECTION\n01-80  CB CHANNEL\n* #  CB PAGE\nEXIT  BACK/LEAVE");
