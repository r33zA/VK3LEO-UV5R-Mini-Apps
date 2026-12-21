/* VK HAM REF 0.1: Australian radio quick reference.
 * Original code using the Open-UV5R-Mini public app API.
 * No radio tuning, transmitting, settings writes or persistent storage.
 * SPDX-License-Identifier: MIT
 */
#include "app/userapp.h"

#define APP_VERSION "0.1"
#define APP_AUTHOR "@r33zA"
#define APP_SYSTEM "1.0.26"
#define ROWS 9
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
    "430-450 MHZ SECONDARY", "432.100 SSB CALL", "432.313 FT8",
    "435-438 SATELLITES", "438.950 WICEN FM", "439.000 FM CALL",
    "439.100 APRS", "439.200 DIGITAL CALL", "FM SIMPLEX SEGMENTS:",
    "438.9375-439.0375", "439.2375-439.6125", "RPT SHIFTS -7 / -5",
    "CHECK LOCAL RPT DATA", "433.050-434.790 LIPD", "NO LIPD PROTECTION",
    "AVOID HARMFUL INTERF.", "WIA FEB 2026"
};
static const char *const cb[] = {
    "476.425-477.4125 MHZ", "05/35 EMERGENCY ONLY", "22/23 TELEMETRY ONLY",
    "61-63 RESERVED", "RPT OUT 01-08,41-48", "RPT IN 31-38,71-78",
    "RPT SHIFT +0.750 MHZ", "COMMON USAGE:", "10 4WD CONVOYS", "11 CALL THEN MOVE",
    "18 CARAVANS", "29 EAST COAST ROAD", "40 ROAD / TRUCKS", "USE COMPLIANT CB SET",
    "NO VOICE ON 22/23", "NO TX ON 61-63"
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
    "VK HAM REF 0.1", "BY VK3LEO / R33ZA", "AUSTRALIAN QUICK REF", "WIA FEB 2026 PLAN",
    "ACMA / AMSA GUIDANCE", "SELECTED INFO ONLY", "CHECK CURRENT RULES", "NO RADIO CONTROL",
    "MENU BACK TO INDEX", "EXIT CLOSES APP"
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
static int selected, page, top;
static bool dirty;

static void enter(void)
{
    selected = 0;
    page = -1;
    top = 0;
    dirty = true;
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
    top = 0;
    dirty = true;
}
static void index_page(void)
{
    page = -1;
    top = 0;
    dirty = true;
}
static void draw(void)
{
    if (page < 0) {
        Clear("VK HAM REF", "");
        Print(0, "AUSTRALIAN RADIO", COLOR_INFO);
        for (int i = 0; i < COUNT(pages); ++i) {
            Print(i + 1, pages[i].label, i == selected ? COLOR_ACCENT : COLOR_TEXT);
        }
        Print(8, "> SELECT A SECTION", COLOR_DIM);
        Print(9, "MENU OPEN / EXIT", COLOR_DIM);
    } else {
        const Page *p = &pages[page];
        Clear(p->title, "");
        for (int i = 0; i < ROWS && top + i < p->count; ++i) {
            Print(i, p->lines[top + i], top + i == 0 ? COLOR_INFO : COLOR_TEXT);
        }
        Print(9, "UP/DN SCROLL MENU IDX", COLOR_DIM);
        /* Draw a progress marker in the title bar only, leaving text intact. */
        if (p->count > ROWS) {
            int pos = 96 + (top * 24) / max_top();
            ST7735S_FillRect(96, 10, 28, 2, COLOR_FAINT);
            ST7735S_FillRect((uint8_t)pos, 10, 4, 2, COLOR_ACCENT);
        }
    }
}
static AppsResult_t key(KEY_Code_t k)
{
    int digit = KEY_Digit(k);
    if (k == KEY_ACT_EXIT) return APPS_EXIT;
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
         "UP/DN  MOVE/SCROLL\nMENU  OPEN/INDEX\n1-7  SECTION\nEXIT  LEAVE");
