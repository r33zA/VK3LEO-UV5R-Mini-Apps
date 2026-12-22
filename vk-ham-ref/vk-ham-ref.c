/* VK HAM REF 0.3: Australian radio quick reference.
 * Original code using the Open-UV5R-Mini public app API.
 * No radio tuning, transmitting, settings writes or persistent storage.
 * SPDX-License-Identifier: MIT
 */
#include "app/userapp.h"

#define APP_VERSION "0.3"
#define APP_AUTHOR "@r33zA"
#define APP_SYSTEM "1.0.26"
#define ROWS 9
#define CB_ROWS 7
#define CB_PAGE 2
#define MAR_PAGE 4
#define MAR_ROWS 6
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
    "AVOID INTERFERENCE", "WIA FEB 2026"
};
static const char *const cb[] = {
    "05/35 EMERGENCY ONLY", "CALL 000 IF POSSIBLE",
    "NO TONES ON 05/35", "22/23 DATA, NO VOICE", "61-63 GUARD, NO TX",
    "RPT OUT 01-08,41-48", "RPT IN 31-38,71-78", "RPT SHIFT +0.750 MHZ",
    "PROTECT REPEATERS", "10 4WD (COMMON USE)",
    "11 TRADITIONAL CALL", "18 CARAVANS (COMMON)", "29 M1/PACIFIC HWY",
    "40 ROAD / TRUCKS", "ROAD USE IS CUSTOM", "USE COMPLIANT CB SET",
    "ACMA CLASS LICENCE", "25 JUL 2026 UPDATE"
};
static const char *const packet[] = {
    "145.175 VK APRS", "439.100 VK UHF APRS", "145.200 WICEN APRS",
    "147.575 AX.25 DATA", "147.600 AX.25 DATA", "1200 BAUD VHF APRS",
    "BELL 202 AFSK", "1200 / 2200 HZ", "WIA FEB 2026"
};
/* ACMA maritime allocations, 17 Feb 2026. Frequencies in kHz.
 * Zero = direction not listed. Voice ship-only entries allow same-frequency
 * ship-to-ship reception. Future ASM allocations are reference only. */
typedef enum { M_PUB, M_PORT, M_SAR, M_AMRD, M_SAFE, M_PORTCOM, M_DSC, M_FISH, M_MIXED, M_PORTSAFE, M_RECRE, M_COMM, M_AISSAT, M_EMER, M_FISHREC, M_RPT, M_RPTPUB, M_VDES, M_FUT27, M_FUT28, M_AIS } MarineKind;
typedef struct { char id[5]; uint32_t tx, coast; MarineKind kind; } Marine;
typedef struct { const char *short_use, *detail, *note; } MarineUse;
static const MarineUse marine_use[] = {
    [M_PUB] = {"PUBLIC", "PUBLIC RADIO TRAFFIC", ""},
    [M_PORT] = {"PORT", "PORT OPERATIONS", ""},
    [M_SAR] = {"SAR", "SEARCH / RESCUE", ""},
    [M_AMRD] = {"AMRD", "AMRD GROUP B", "EXPERIMENTAL ALSO"},
    [M_SAFE] = {"SAFETY", "DISTRESS / SAFETY", "BACKUP TO CH16"},
    [M_PORTCOM] = {"PT/COM", "PORT / COMMERCIAL", ""},
    [M_DSC] = {"DSC", "DIGITAL CALLING", "NO VOICE"},
    [M_FISH] = {"FISH", "PROFESSIONAL FISHING", ""},
    [M_MIXED] = {"MIXED", "PORT / COMMERCIAL", "RECREATION / FISHING"},
    [M_PORTSAFE] = {"PT/SAFE", "PORT / SAFETY", "DISTRESS / URGENCY"},
    [M_RECRE] = {"RECRE", "NON-COMMERCIAL", ""},
    [M_COMM] = {"COMM", "COMMERCIAL", ""},
    [M_AISSAT] = {"AIS/SAT", "SATELLITE AIS", "NAV VOICE MAX 1W"},
    [M_EMER] = {"EMER", "DISTRESS / SAFETY", "VOICE CALLING"},
    [M_FISHREC] = {"FSH/REC", "FISHING / RECREATION", ""},
    [M_RPT] = {"RPT", "SAFETY / MOVEMENT", "IF DIRECT NOT VIABLE"},
    [M_RPTPUB] = {"RPT/PUB", "RPT / PUBLIC TRAFFIC", "IF DIRECT NOT VIABLE"},
    [M_VDES] = {"VDES", "VHF DATA EXCHANGE", "DIGITAL ALLOCATION"},
    [M_FUT27] = {"FUTURE", "ASM FROM 2027", "NOT CURRENT IN 2026"},
    [M_FUT28] = {"FUTURE", "ASM FROM 2028", "NOT CURRENT IN 2026"},
    [M_AIS] = {"AIS", "VESSEL IDENT SYSTEM", "DIGITAL ALLOCATION"},
};
static const Marine marine_channels[] = {
    {"01", 156050u, 160650u, M_PUB},
    {"02", 156100u, 160700u, M_PUB},
    {"03", 156150u, 160750u, M_PUB},
    {"04", 156200u, 160800u, M_PUB},
    {"05", 156250u, 160850u, M_PUB},
    {"06", 156300u, 0u, M_SAR},
    {"07", 156350u, 160950u, M_PUB},
    {"08", 156400u, 0u, M_PORTCOM},
    {"09", 156450u, 156450u, M_PORT},
    {"10", 156500u, 156500u, M_PORT},
    {"11", 156550u, 156550u, M_PORT},
    {"12", 156600u, 156600u, M_PORT},
    {"13", 156650u, 156650u, M_PORTSAFE},
    {"14", 156700u, 156700u, M_PORT},
    {"15", 156750u, 156750u, M_COMM},
    {"16", 156800u, 156800u, M_EMER},
    {"17", 156850u, 156850u, M_COMM},
    {"18", 156900u, 161500u, M_PORT},
    {"20", 157000u, 161600u, M_PORT},
    {"21", 157050u, 161650u, M_RPT},
    {"22", 157100u, 161700u, M_RPT},
    {"23", 157150u, 161750u, M_PUB},
    {"24", 157200u, 161800u, M_VDES},
    {"25", 157250u, 161850u, M_VDES},
    {"26", 157300u, 161900u, M_VDES},
    {"60", 156025u, 160625u, M_PUB},
    {"61", 156075u, 160675u, M_PUB},
    {"62", 156125u, 160725u, M_PUB},
    {"63", 156175u, 160775u, M_PUB},
    {"64", 156225u, 160825u, M_PORT},
    {"65", 156275u, 160875u, M_PORT},
    {"66", 156325u, 160925u, M_PUB},
    {"67", 156375u, 156375u, M_SAFE},
    {"68", 156425u, 156425u, M_PORT},
    {"70", 156525u, 156525u, M_DSC},
    {"71", 156575u, 156575u, M_FISH},
    {"72", 156625u, 0u, M_MIXED},
    {"73", 156675u, 156675u, M_RECRE},
    {"74", 156725u, 156725u, M_COMM},
    {"75", 156775u, 156775u, M_AISSAT},
    {"76", 156825u, 156825u, M_AISSAT},
    {"77", 156875u, 0u, M_FISHREC},
    {"78", 156925u, 161525u, M_COMM},
    {"79", 156975u, 161575u, M_PORT},
    {"80", 157025u, 161625u, M_RPT},
    {"81", 157075u, 161675u, M_RPTPUB},
    {"82", 157125u, 161725u, M_RPT},
    {"83", 157175u, 161775u, M_PUB},
    {"84", 157225u, 161825u, M_VDES},
    {"85", 157275u, 161875u, M_VDES},
    {"86", 157325u, 161925u, M_VDES},
    {"87", 157375u, 157375u, M_PORT},
    {"88", 157425u, 157425u, M_PORT},
    {"1019", 156950u, 156950u, M_PORT},
    {"1024", 157200u, 157200u, M_VDES},
    {"1025", 157250u, 157250u, M_VDES},
    {"1026", 157300u, 0u, M_VDES},
    {"1027", 157350u, 157350u, M_PORT},
    {"1028", 157400u, 157400u, M_PORT},
    {"1084", 157225u, 157225u, M_VDES},
    {"1085", 157275u, 157275u, M_VDES},
    {"1086", 157325u, 0u, M_VDES},
    {"2006", 160900u, 160900u, M_AMRD},
    {"2019", 0u, 161550u, M_PORT},
    {"2024", 161800u, 161800u, M_VDES},
    {"2025", 161850u, 161850u, M_VDES},
    {"2026", 0u, 161900u, M_VDES},
    {"2084", 161825u, 161825u, M_VDES},
    {"2085", 161875u, 161875u, M_VDES},
    {"2086", 0u, 161925u, M_VDES},
    {"AIS1", 161975u, 161975u, M_AIS},
    {"AIS2", 162025u, 162025u, M_AIS},
    {"ASM1", 161950u, 161950u, M_FUT27},
    {"ASM2", 162000u, 162000u, M_FUT28},
};

static const char *const calls[] = {
    "USUAL VK CALL AREAS", "VK0 ANTARCTICA", "VK1 ACT", "VK2 NSW", "VK3 VICTORIA",
    "VK4 QUEENSLAND", "VK5 SOUTH AUSTRALIA", "VK6 WEST AUSTRALIA", "VK7 TASMANIA",
    "VK8 NORTHERN TERR.", "VK9 EXT. TERRITORIES", "PREFIX MAY DIFFER",
    "FROM ACTUAL LOCATION"
};
static const char *const about[] = {
    "VK HAM REF 0.3", "BY VK3LEO / R33ZA", "22 DEC 2026", "WIA FEB 2026 PLAN",
    "ACMA / AMSA GUIDANCE", "REFERENCE ONLY", "CHECK CURRENT RULES", "GITHUB: R33ZA"
};

typedef struct { const char *title; const char *label; const char *const *lines; int count; } Page;
static const Page pages[] = {
    {"2M BAND", "1  2M BAND", two, COUNT(two)},
    {"70CM BAND", "2  70CM BAND", seventy, COUNT(seventy)},
    {"UHF CB", "3  UHF CB", cb, COUNT(cb)},
    {"APRS / PACKET", "4  APRS / PACKET", packet, COUNT(packet)},
    {"MARINE VHF", "5  MARINE VHF", 0, 0},
    {"CALL PREFIXES", "6  CALL PREFIXES", calls, COUNT(calls)},
    {"ABOUT", "7  ABOUT", about, COUNT(about)}
};
static int selected, page, top, cb_ch, cb_top, cb_digit;
static bool dirty, cb_guide, mar_info, mar_invalid;
static int mar_pos, mar_top, mar_digits, mar_number;

static void enter(void)
{
    selected = 0; page = -1; top = 0;
    cb_ch = 1; cb_top = 1; cb_digit = -1;
    cb_guide = false; dirty = true;
    mar_pos = mar_top = mar_digits = mar_number = 0;
    mar_info = mar_invalid = false;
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
    mar_info = mar_invalid = false; mar_digits = mar_number = 0;
    dirty = true;
}
static void index_page(void)
{
    page = -1; top = 0; cb_digit = -1;
    cb_guide = false; dirty = true;
    mar_info = mar_invalid = false; mar_digits = mar_number = 0;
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
    UI_PrintString(s, 2, 118, COLOR_DIM, COLOR_BG, 1);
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
        begins(s, "DO NOT") || begins(s, "DISTRESS") || begins(s, "CALL 000") || begins(s, "PROTECT"))
        return COLOR_WARN;
    return COLOR_TEXT;
}
/* Leading frequency token cyan, description white. */
static void ref_row(int r, const char *s)
{
    uint16_t color=ref_color(s);
    if (color==COLOR_WARN) { row(r,s,color,false); return; }
    char part[21];
    int n=0;
    bool number=(*s>='0'&&*s<='9')||*s=='-', freq=false;
    while(n<20 && s[n] && s[n]!=' ') {
        char c=s[n];
        if(c=='.'||c=='-') freq=true;
        else if(c<'0'||c>'9') number=false;
        part[n++]=c;
    }
    if(!number||!freq) { row(r,s,color,false); return; }
    part[n]=0;
    row(r,part,COLOR_INFO,false);
    if(s[n]) UI_PrintString(s+n+1,(uint8_t)(2+(n+1)*6),
                            (uint8_t)(16+11*r),COLOR_TEXT,COLOR_BG,1);
}
static void dir_row(int r,const char *id,const char *freq,const char *use,
                    int iw,int fw,bool warn,bool active)
{
    uint8_t y=(uint8_t)(16+11*r);
    uint16_t bg=active?COLOR_ACCENT:COLOR_BG, fg=warn?COLOR_WARN:COLOR_TEXT;
    if(active) ST7735S_FillRect(0,(uint8_t)(y-1),124,11,bg);
    UI_PrintString(id,2,y,fg,bg,1);
    UI_PrintString(freq,(uint8_t)(2+(iw+1)*6),y,active?fg:COLOR_INFO,bg,1);
    UI_PrintString(use,(uint8_t)(2+(iw+fw+2)*6),y,fg,bg,1);
}
static void marine_freq(char b[8],uint32_t f)
{
    if(!f) { b[0]='-'; b[1]='-'; b[2]=0; return; }
    int i=0;
    for(uint32_t div=100000u;div;div/=10u) {
        b[i++]=(char)('0'+(f/div)%10u);
        if(div==1000u) b[i++]='.';
    }
    b[i]=0;
}
static uint32_t marine_rx(const Marine *m)
{
    if(m->coast) return m->coast;
    switch(m->kind) {
    case M_SAR: case M_PORTCOM: case M_MIXED: case M_FISHREC: return m->tx;
    default: return 0;
    }
}
static bool marine_warn(MarineKind k)
{
    return k==M_EMER||k==M_SAFE||k==M_DSC||k==M_SAR||k==M_PORTSAFE||
           k==M_AISSAT||k==M_AMRD||k==M_VDES||k==M_AIS||k==M_FUT27||k==M_FUT28;
}
static void marine_select(int pos)
{
    if(pos<0) pos=0;
    if(pos>=COUNT(marine_channels)) pos=COUNT(marine_channels)-1;
    mar_pos=pos;
    if(pos<mar_top) mar_top=pos;
    if(pos>=mar_top+MAR_ROWS) mar_top=pos-MAR_ROWS+1;
    mar_digits=mar_number=0; mar_invalid=false; dirty=true;
}
static int marine_find(int channel)
{
    for(int i=0;i<COUNT(marine_channels);++i) {
        const char *p=marine_channels[i].id;
        int n=0;
        while(*p>='0'&&*p<='9') n=n*10+*p++-'0';
        if(!*p&&n==channel) return i;
    }
    return -1;
}
static void marine_value(int r,const char *label,uint32_t f)
{
    char b[8];
    marine_freq(b,f);
    row(r,label,COLOR_TEXT,false);
    UI_PrintString(b,56,(uint8_t)(16+11*r),COLOR_INFO,COLOR_BG,1);
}
static void draw_marine(void)
{
    const Marine *m=&marine_channels[mar_pos];
    const MarineUse *u=&marine_use[m->kind];
    bool warn=marine_warn(m->kind);
    if(mar_info) {
        Clear("MARINE INFO","");
        char id[12]="CH ";
        int i=3;
        for(const char *p=m->id;*p;++p) id[i++]=*p;
        id[i]=0;
        row(0,id,COLOR_INFO,false);
        row(1,u->detail,warn?COLOR_WARN:COLOR_TEXT,false);
        row(2,u->note,warn?COLOR_WARN:COLOR_TEXT,false);
        marine_value(3,"SHIP TX",m->tx);
        marine_value(4,"SHIP RX",marine_rx(m));
        if(!m->tx||!marine_rx(m)) row(5,"-- NOT LISTED",COLOR_DIM,false);
        else if(!m->coast) row(5,"SHIP TO SHIP RX",COLOR_DIM,false);
        else if(m->tx!=m->coast) row(5,"DUPLEX / COAST RX",COLOR_DIM,false);
        else row(5,"SAME TX/RX FREQ",COLOR_DIM,false);
        row(6,"CHECK LOCAL RULES",COLOR_WARN,false);
        row(7,"USE MARINE EQUIPMENT",COLOR_WARN,false);
        row(8,"ACMA FEB 2026",COLOR_DIM,false);
        footer("MENU LIST  EXIT");
        return;
    }
    Clear("MARINE VHF","");
    row(0,"CH   FREQ MHZ USE",COLOR_INFO,false);
    for(int r=0;r<MAR_ROWS && mar_top+r<COUNT(marine_channels);++r) {
        const Marine *q=&marine_channels[mar_top+r];
        char b[8];
        marine_freq(b,q->tx?q->tx:q->coast);
        dir_row(r+1,q->id,b,marine_use[q->kind].short_use,4,7,
                marine_warn(q->kind),mar_top+r==mar_pos);
    }
    marine_value(7,"SHIP TX",m->tx);
    marine_value(8,"SHIP RX",marine_rx(m));
    scrollbar(mar_top,COUNT(marine_channels)-MAR_ROWS,MAR_ROWS,COUNT(marine_channels));
    if(mar_invalid) footer("NO SUCH CHANNEL");
    else if(mar_digits) {
        char b[]="CH ____  MENU GO";
        int n=mar_number;
        for(int i=mar_digits-1;i>=0;--i) { b[3+i]=(char)('0'+n%10); n/=10; }
        footer(b);
    } else footer("MENU INFO  CH+MENU");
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
            char id[3]={b[0],b[1],0}, f[9];
            for(int j=0;j<8;++j) f[j]=b[3+j];
            f[8]=0;
            dir_row(i+1,id,f,cb_use(ch),2,8,cb_restricted(ch),ch==cb_ch);
        }
        row(8, cb_detail(cb_ch), cb_restricted(cb_ch) ? COLOR_WARN : COLOR_INFO, false);
        scrollbar(cb_top - 1, 80 - CB_ROWS, CB_ROWS, 80);
        if (cb_digit >= 0) {
            char jump[] = "GO TO CH 0_";
            jump[9] = (char)('0' + cb_digit);
            footer(jump);
        } else footer("MENU INFO  01-80");
    } else if (page == MAR_PAGE) {
        draw_marine();
    } else {
        const Page *p = &pages[page];
        Clear(page == CB_PAGE ? "CB GUIDE" : p->title, "");
        for (int i = 0; i < ROWS && top + i < p->count; ++i)
            ref_row(i, p->lines[top + i]);
        scrollbar(top, max_top(), ROWS, p->count);
        footer(page == CB_PAGE ? "MENU LIST  EXIT" : "*# PAGE  EXIT BACK");
    }
}
static AppsResult_t key(KEY_Code_t k)
{
    int digit = KEY_Digit(k);
    if (k == KEY_ACT_EXIT) {
        if (page < 0) return APPS_EXIT;
        index_page(); return APPS_STAY;
    }
    if(page==MAR_PAGE) {
        if(mar_info) {
            if(k==KEY_ACT_MENU) { mar_info=false; dirty=true; }
            return APPS_STAY;
        }
        if(digit>=0) {
            if(mar_digits>=4) mar_digits=mar_number=0;
            mar_number=mar_number*10+digit;
            ++mar_digits; mar_invalid=false; dirty=true;
        } else if(k==KEY_ACT_MENU) {
            if(mar_digits) {
                int found=marine_find(mar_number);
                if(found>=0) marine_select(found);
                else { mar_digits=mar_number=0; mar_invalid=true; dirty=true; }
            } else { mar_info=true; mar_invalid=false; dirty=true; }
        } else if(k==KEY_ACT_UP) marine_select(mar_pos-1);
        else if(k==KEY_ACT_DOWN) marine_select(mar_pos+1);
        else if(k==KEY_STAR) marine_select(mar_pos-MAR_ROWS);
        else if(k==KEY_HASH) marine_select(mar_pos+MAR_ROWS);
        return APPS_STAY;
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
        else if (k == KEY_STAR) { top=top>ROWS?top-ROWS:0; dirty=true; }
        else if (k == KEY_HASH) { top+=ROWS; if(top>max_top())top=max_top(); dirty=true; }
    }
    return APPS_STAY;
}
static AppsResult_t tick(bool full)
{
    if (full || dirty) { draw(); dirty = false; }
    return APPS_STAY;
}
USER_APP("VK HAM REF", enter, key, tick, leave,
         "UP/DN  MOVE/SCROLL\nMENU  OPEN/INFO\n1-7  SECTION\n01-80  CB CHANNEL\nCH+MENU  MARINE CH\n* #  PAGE\nEXIT  BACK/LEAVE");
