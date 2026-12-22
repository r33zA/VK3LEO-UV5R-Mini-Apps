/* VK HAM REF 0.5: Australian radio quick reference.
 * Original code using the Open-UV5R-Mini public app API.
 * No radio tuning, transmitting, settings writes or persistent storage.
 * SPDX-License-Identifier: MIT
 */
#include "app/userapp.h"

#define APP_VERSION "0.5"
#define APP_AUTHOR "@r33zA"
#define APP_SYSTEM "1.0.26"
#define ROWS 9
#define CB_ROWS 7
#define CB_PAGE 2
#define MAR_PAGE 4
#define MAR_ROWS 6
#define INDEX_ROWS 8
#define ABOUT_PAGE 9
#define AIR_PAGE 6
#define COUNT(a) ((int)(sizeof(a) / sizeof((a)[0])))

/* All strings fit the documented 21-column display. Ranges are MHz.
 * This is a selected quick reference, not an exhaustive band plan.
 */
static const char *const two[] = {
    "144-148 MHZ PRIMARY",
    "146.500 FM CALL",
    "145.175 APRS",
    "144.100 SSB CALL",
    "144.174 FT8 VK",
    "145.200 WICEN APRS",
    "144.200 NZ SSB CALL",
    "144.230 METEOR",
    "144.489 WSPR USB",
    "144.750 DV HOTSPOT",
    "145.250 CW/NEWS FM",
    "145.300 ARDF",
    "145.325 VOIP",
    "145.350 VOIP",
    "145.375 VOIP",
    "145.650 LEGACY NEWS",
    "145.700 ARDF ALT",
    "147.400 ATV LIAISON",
    "147.525 VOIP",
    "147.550 VOIP",
    "147.575 AX.25",
    "147.600 AX.25",
    "BAND SEGMENTS (MHZ)",
    "144.000-144.025 SAT",
    "144.025-144.100 CW",
    "144.100-144.400",
    "SSB / DATA / CW",
    "144.400-144.600 BCN",
    "144.600-144.700 ALL",
    "144.700-144.8875",
    "DATA / DV SIMPLEX",
    "144.8875-145.0625",
    "C: DV/DATA RPT OUT",
    "145.0625-145.2125",
    "DV SIMPLEX / DATA",
    "145.2125-145.4125",
    "FM SIMPLEX",
    "145.4125-145.4875",
    "FM / E1 SHARED IN",
    "145.4875-145.6625",
    "C IN / D SHARED",
    "145.6625-145.8000",
    "FM / E2 SHARED IN",
    "145.800-146.000 SAT",
    "146.000-146.4125",
    "A: RPT IN",
    "146.4125-146.6125",
    "FM SIMPLEX",
    "146.6125-147.0125",
    "A: RPT OUT",
    "147.0125-147.0875",
    "B OUT / E1 SHARED",
    "147.0875-147.2625",
    "B OUT / D SHARED",
    "147.2625-147.3875",
    "B OUT / E2 SHARED",
    "147.3875-147.5625",
    "FM SIMPLEX",
    "147.5625-147.6125",
    "DATA / FM / DV",
    "147.6125-148.0000",
    "B: RPT IN",
    "REPEATER OFFSETS",
    "-0.600 A TYPICAL",
    "+0.600 B/C TYPICAL",
    "-1.600 SPECIAL D/E",
    "D/E ONLY IF NEEDED",
    "CHECK LOCAL RPT DATA",
    "EME 144.110-144.200",
    "WSPR 144.4904-.4906",
    "OPERATING NOTES",
    "ALL LICENCE CLASSES",
    "WIA FEB 2026 PP18-19"
};
static const char *const seventy[] = {
    "430-450 MHZ",
    "439.000 FM CALL",
    "439.100 APRS",
    "439.200 DIGITAL CALL",
    "438.950 WICEN FM",
    "432.100 SSB CALL",
    "432.313 FT8 VK",
    "439.125 VOIP",
    "439.150 VOIP",
    "439.400 ARDF",
    "445.500 DVB-T ATV",
    "BAND SEGMENTS (MHZ)",
    "430.000-431.000",
    "A: RPT LINKS",
    "431.000-431.9375",
    "A: RPT IN",
    "431.9375-432.100",
    "CW",
    "432.100-432.300",
    "SSB / CW",
    "432.300-432.400",
    "DATA / CW",
    "432.400-432.600 BCN",
    "432.600-433.050",
    "B: RPT IN",
    "433.050-434.000 ALL",
    "434.000-434.500",
    "D: RPT LINKS",
    "434.500-434.790",
    "DV HOTSPOT IN",
    "434.790-435.000",
    "B ALT: RPT IN",
    "435.000-438.000 SAT",
    "438.000-438.9375",
    "A: RPT OUT",
    "438.9375-439.0375",
    "FM SIMPLEX",
    "439.0375-439.2375",
    "DV SIMPLEX",
    "439.2375-439.6125",
    "FM SIMPLEX",
    "439.6125-439.790",
    "B: RPT OUT",
    "439.790-440.000",
    "B: RPT OUT/ALT",
    "440.000-441.000",
    "B: RPT LINKS",
    "441.000-441.500 ALL",
    "441.500-441.790",
    "DV HOTSPOT OUT",
    "441.800-442.000",
    "DV HOTSPOT SIMPLEX",
    "442.000-449.000 ATV",
    "449.000-450.000",
    "C: RPT LINKS",
    "REPEATER OFFSETS",
    "-7 MHZ / -5 MHZ ALT",
    "EME 432.000-432.100",
    "CHECK LOCAL RPT DATA",
    "OPERATING NOTES",
    "ALL LICENCE CLASSES",
    "SECONDARY SERVICE",
    "AVOID INTERFERENCE",
    "ACCEPT PRIMARY USERS",
    "433.050-434.790 LIPD",
    "NO LIPD PROTECTION",
    "WIA FEB 2026 PP20-21"
};
static const char *const cb[] = {
    "05/35 EMERGENCY ONLY", "CALL 000 IF POSSIBLE",
    "NO TONES ON 05/35", "22/23 TELEM ONLY", "61-63 GUARD, NO TX",
    "RPT OUT 01-08,41-48", "RPT IN 31-38,71-78", "RPT SHIFT +0.750 MHZ",
    "PROTECT REPEATERS", "10 4WD (COMMON USE)",
    "11 TRADITIONAL CALL", "18 CARAVANS (COMMON)", "29 M1/PACIFIC HWY",
    "40 ROAD / TRUCKS", "ROAD USE IS CUSTOM", "USE COMPLIANT CB SET",
    "NO PACKET ON CB", "5W MAX UHF VOICE", "ACMA CLASS LICENCE", "25 JUL 2026 UPDATE"
};
static const char *const packet[] = {
    "FREQUENCIES (MHZ)",
    "145.175 VK APRS",
    "439.100 VK UHF APRS",
    "145.200 WICEN APRS",
    "147.575 AX.25 DATA",
    "147.600 AX.25 DATA",
    "1200 BAUD VHF APRS",
    "BELL 202 AFSK",
    "1200 / 2200 HZ",
    "SSID CONVENTIONS",
    "-0 PRIMARY STATION",
    "-1 TO -4 EXTRA",
    "-5 OTHER NETWORKS",
    "-6 SPECIAL ACTIVITY",
    "-7 HANDHELD",
    "-8 BOAT/RV/2ND MOB",
    "-9 PRIMARY MOBILE",
    "-10 IGATE/INTERNET",
    "-11 AIR/SPACE",
    "-12 ONE-WAY TRACKER",
    "-13 WEATHER",
    "-14 TRUCK/DRIVER",
    "-15 EXTRA STATION",
    "SSID IS NOT A RULE",
    "PATH EXAMPLES",
    "DIRECT: NO DIGI PATH",
    "WIDE1-1,WIDE2-1",
    "MOBILE EXAMPLE",
    "WIDE2-1 FIXED EX.",
    "USE MINIMUM HOPS",
    "CHECK LOCAL NETWORK",
    "SYMBOL EXAMPLES",
    "/> CAR",
    "/[ PERSON",
    "/- HOUSE",
    "/_ WEATHER",
    "/< MOTORCYCLE",
    "/b BICYCLE",
    "/s BOAT",
    "R& RX-ONLY IGATE",
    "ICON NOT SET BY SSID"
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
    "TRADITIONAL VK AREAS",
    "VK0 ANTARCTICA",
    "VK1 ACT",
    "VK2 NSW",
    "VK3 VICTORIA",
    "VK4 QUEENSLAND",
    "VK5 SOUTH AUSTRALIA",
    "VK6 WEST AUSTRALIA",
    "VK7 TASMANIA",
    "VK8 NORTHERN TERR.",
    "VK9 EXT. TERRITORIES",
    "PREFIX MAY DIFFER",
    "FROM ACTUAL LOCATION",
    "VK0/VK9: 12 MONTHS",
    "SPECIAL/CONTEST: 1YR",
    "OTHER CALLS: ONGOING",
    "CHECK EVERY 5 YEARS",
    "VISITOR VK/HOME CALL",
    "SEE ACMA POLICY"
};
static const char *const about[] = {
    "VK HAM REF 0.5", "BY VK3LEO / R33ZA", "22 DEC 2026", "WIA FEB 2026 PLAN",
    "ACMA / AMSA GUIDANCE", "REFERENCE ONLY", "CHECK CURRENT RULES", "GITHUB: R33ZA"
};

static const char *const air_freq[] = {
    "121.500 EMERGENCY",
    "122.500 GLIDING",
    "122.700 GLIDING",
    "122.900 GLIDING",
    "123.450 REMOTE A/A",
    "126.700 CTAF*",
    "* CHARTED AD WITHOUT",
    "A DISCRETE CTAF",
    "118-137 MHZ AM BAND",
    "50/25 KHZ SPACING",
    "123.450: REMOTE OR",
    "OCEANIC AIR-TO-AIR",
    "CTAF VARIES BY SITE",
    "NO TX ON THIS RADIO",
    "NOT FOR FLIGHT USE"
};

static const char *const air_airport[] = {
    "YMML - MELBOURNE",
    "120.500 TOWER",
    "118.000 ATIS",
    "121.700 GROUND",
    "127.200 DELIVERY",
    "132.000 APPROACH",
    "118.900 DEPARTURES",
    "129.400 DEPARTURES",
    "ERSA 26 NOV 2026",
    "EXAMPLE, RX ONLY",
    "CHECK CURRENT ERSA"
};

static const char *const air_terms[] = {
    "TWR  TOWER CONTROL",
    "GND  GROUND CONTROL",
    "SMC SURFACE MOVEMENT",
    "ACD  DELIVERY",
    "APP  APPROACH",
    "DEP  DEPARTURES",
    "CTR  AREA CONTROL",
    "CTAF TRAFFIC ADVIS.",
    "ATIS AIRPORT INFO",
    "AWIS WEATHER INFO",
    "AFRU RADIO RESPONSE",
    "AM   AMPLITUDE MOD.",
    "AIP  AVIATION INFO",
    "ERSA AERODROME INFO",
    "FREQ VARIES BY SITE"
};

static const char *const sat[] = {
    "DOWNLINKS (MHZ)",
    "145.800 ISS VOICE",
    "437.800 ISS FM RPT",
    "145.825 ISS PACKET",
    "437.825 ISS PACKET",
    "437.550 ISS SSTV",
    "436.795 SO-50 FM",
    "435.400 AO-123 FM",
    "437.200 CAS-3H FM",
    "145.960 AO-91 FM",
    "ISS UPLINKS (VK)",
    "144.490 VOICE R2/R3",
    "145.990 FM RPT 67HZ",
    "PACKET SAME FREQ",
    "SO-50 UP 145.850",
    "AO-123 UP 145.850",
    "BOTH 67HZ CTCSS",
    "SO-50 ARM 74.4HZ",
    "AO-91: NO ECLIPSE TX",
    "CHECK LIVE STATUS",
    "DOPPLER SHIFT",
    "APPLIES",
    "NO TX ON DOWNLINKS",
    "PACKET SIMPLEX EXC.",
    "ARISS / AMSAT"
};

static const char *const phonetic[] = {
    "A  ALFA",
    "B  BRAVO",
    "C  CHARLIE",
    "D  DELTA",
    "E  ECHO",
    "F  FOXTROT",
    "G  GOLF",
    "H  HOTEL",
    "I  INDIA",
    "J  JULIETT",
    "K  KILO",
    "L  LIMA",
    "M  MIKE",
    "N  NOVEMBER",
    "O  OSCAR",
    "P  PAPA",
    "Q  QUEBEC",
    "R  ROMEO",
    "S  SIERRA",
    "T  TANGO",
    "U  UNIFORM",
    "V  VICTOR",
    "W  WHISKY",
    "X  X-RAY",
    "Y  YANKEE",
    "Z  ZULU"
};

typedef struct { const char *title; const char *label; const char *const *lines; int count; } Page;
static const Page pages[] = {
    {"2M BAND", "1  2M BAND", two, COUNT(two)},
    {"70CM BAND", "2  70CM BAND", seventy, COUNT(seventy)},
    {"UHF CB", "3  UHF CB", cb, COUNT(cb)},
    {"APRS / PACKET", "4  APRS / PACKET", packet, COUNT(packet)},
    {"MARINE VHF", "5  MARINE VHF", 0, 0},
    {"CALL PREFIXES", "6  CALL PREFIXES", calls, COUNT(calls)},
    {"AIRBAND", "7  AIRBAND", 0, 0},
    {"SATELLITES", "8  SATELLITES", sat, COUNT(sat)},
    {"PHONETIC", "9  PHONETIC", phonetic, COUNT(phonetic)},
    {"ABOUT", "0  ABOUT", about, COUNT(about)}
};
static const Page air_sections[] = {
    {"AIR FREQUENCIES", "1  COMMON FREQS", air_freq, COUNT(air_freq)},
    {"AIRPORT EXAMPLE", "2  AIRPORT EXAMPLE", air_airport, COUNT(air_airport)},
    {"AIRBAND TERMS", "3  RADIO TERMS", air_terms, COUNT(air_terms)}
};
static int air_tab, air_selected;
static int selected, page, top, cb_ch, cb_top, cb_digit, ref_sel, index_top;
static bool dirty, cb_guide, mar_info, mar_invalid;
static int mar_pos, mar_top, mar_digits, mar_number;

static void enter(void)
{
    selected = 0; page = -1; top = 0; ref_sel = index_top = 0;
    air_tab=-1; air_selected=0;
    cb_ch = 1; cb_top = 1; cb_digit = -1;
    cb_guide = false; dirty = true;
    mar_pos = mar_top = mar_digits = mar_number = 0;
    mar_info = mar_invalid = false;
}
static void leave(void) { }

static const Page *current_ref(void)
{
    if(page==AIR_PAGE && air_tab>=0) return &air_sections[air_tab];
    return &pages[page];
}
static int max_top(void)
{
    int n = current_ref()->count - ROWS;
    return n > 0 ? n : 0;
}
static void open_page(int p)
{
    selected = page = p;
    ref_sel=0; air_tab=-1; air_selected=0;
    if (p<index_top) index_top=p;
    if (p>=index_top+INDEX_ROWS) index_top=p-INDEX_ROWS+1;
    top = 0; cb_digit = -1; cb_guide = false;
    mar_info = mar_invalid = false; mar_digits = mar_number = 0;
    dirty = true;
}
static void select_index(int p)
{
    if(p<0) p=COUNT(pages)-1;
    if(p>=COUNT(pages)) p=0;
    selected=p;
    if(p<index_top) index_top=p;
    if(p>=index_top+INDEX_ROWS) index_top=p-INDEX_ROWS+1;
    dirty=true;
}
static void select_ref(int p)
{
    if(p<0) p=0;
    if(p>=current_ref()->count) p=current_ref()->count-1;
    ref_sel=p;
    if(p<top) top=p;
    if(p>=top+ROWS) top=p-ROWS+1;
    dirty=true;
}
/* Preserve the highlighted row within the viewport where possible. */
static int clamp_position(int v,int lo,int hi)
{
    return v<lo?lo:v>hi?hi:v;
}
static int page_top(int old,int delta,int count,int visible,int first)
{
    int last=first+(count>visible?count-visible:0);
    return clamp_position(old+delta,first,last);
}
static void jump_ref(int delta)
{
    int old=top;
    select_ref(ref_sel+delta);
    top=page_top(old,delta,current_ref()->count,ROWS,0);
    if(ref_sel<top) ref_sel=top;
    if(ref_sel>=top+ROWS) ref_sel=top+ROWS-1;
}
static void index_page(void)
{
    page = -1; top = 0; cb_digit = -1; air_tab=-1;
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
static void jump_cb(int delta)
{
    int old=cb_top;
    cb_select(cb_ch+delta);
    cb_top=page_top(old,delta,80,CB_ROWS,1);
    cb_ch=clamp_position(cb_ch,cb_top,cb_top+CB_ROWS-1);
}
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
    UI_PrintString(s, 2, 118, COLOR_TEXT, COLOR_BG, 1);
}
static bool begins(const char *s, const char *prefix)
{
    while (*prefix) if (*s++ != *prefix++) return false;
    return true;
}
static bool equals(const char *a,const char *b)
{
    while(*a && *b && *a==*b) { ++a; ++b; }
    return *a==*b;
}
static bool is_heading(const char *s)
{
    return equals(s,"BAND SEGMENTS (MHZ)") || equals(s,"REPEATER OFFSETS") ||
           equals(s,"OPERATING NOTES") || equals(s,"SSID CONVENTIONS") ||
           equals(s,"PATH EXAMPLES") || equals(s,"SYMBOL EXAMPLES") ||
           equals(s,"FREQUENCIES (MHZ)") || equals(s,"DOWNLINKS (MHZ)") ||
           equals(s,"ISS UPLINKS (VK)");
}
static uint16_t ref_color(const char *s)
{
    if(is_heading(s)) return COLOR_DIM;
    if(page==AIR_PAGE && begins(s,"121.500")) return COLOR_WARN;
    if (begins(s, "NO ") || begins(s, "USE ") || begins(s, "CHECK ") ||
        begins(s, "05/35") || begins(s, "22/23") || begins(s, "61-63") ||
        begins(s, "DO NOT") || begins(s, "DISTRESS") || begins(s, "CALL 000") || begins(s, "PROTECT") || begins(s, "AVOID") || begins(s, "ACCEPT"))
        return COLOR_WARN;
    return COLOR_TEXT;
}
/* Leading frequency token cyan, description white. */
static void ref_row(int r, const char *s, bool active)
{
    uint16_t color=ref_color(s);
    if (color!=COLOR_TEXT || active) { row(r,s,active && color==COLOR_DIM?COLOR_TEXT:color,active); return; }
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
static void jump_marine(int delta)
{
    int old=mar_top;
    marine_select(mar_pos+delta);
    mar_top=page_top(old,delta,COUNT(marine_channels),MAR_ROWS,0);
    mar_pos=clamp_position(mar_pos,mar_top,mar_top+MAR_ROWS-1);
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
        else if(m->tx!=m->coast) row(5,m->kind==M_VDES?"PAIRED DIGITAL":"DUPLEX / COAST RX",COLOR_DIM,false);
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
        for (int i=0; i<INDEX_ROWS && index_top+i<COUNT(pages); ++i)
            row(i+1,pages[index_top+i].label,COLOR_TEXT,index_top+i==selected);
        scrollbar(index_top,COUNT(pages)-INDEX_ROWS,INDEX_ROWS,COUNT(pages));
        footer("0-9 SELECT MENU EXIT");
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
    } else if (page==AIR_PAGE && air_tab<0) {
        Clear("AIRBAND","");
        row(0,"AUSTRALIAN VHF / AM",COLOR_INFO,false);
        for(int i=0;i<COUNT(air_sections);++i)
            row(i+2,air_sections[i].label,COLOR_TEXT,air_selected==i);
        row(7,"LISTENING REFERENCE",COLOR_DIM,false);
        row(8,"NOT FOR FLIGHT USE",COLOR_DIM,false);
        footer("MENU OPEN  EXIT");
    } else {
        const Page *p = current_ref();
        Clear(page == CB_PAGE ? "CB GUIDE" : p->title, "");
        for (int i = 0; i < ROWS && top + i < p->count; ++i)
            ref_row(i, p->lines[top + i], page!=ABOUT_PAGE && top+i==ref_sel);
        scrollbar(top, max_top(), ROWS, p->count);
        footer(page==CB_PAGE?"MENU LIST  EXIT":max_top()>0?"F+UP/DN PAGE  EXIT":"EXIT BACK");
    }
}
static AppsResult_t key(KEY_Code_t k)
{
    int digit = KEY_Digit(k);
    if (k == KEY_ACT_EXIT) {
        if (page < 0) return APPS_EXIT;
        if(page==AIR_PAGE && air_tab>=0) {
            air_tab=-1; top=ref_sel=0; dirty=true; return APPS_STAY;
        }
        index_page(); return APPS_STAY;
    }
    if(page==AIR_PAGE && air_tab<0) {
        if(k==KEY_ACT_UP || k==KEY_HASH) {
            air_selected=clamp_position(air_selected-1,0,COUNT(air_sections)-1); dirty=true;
        } else if(k==KEY_ACT_DOWN || k==KEY_STAR) {
            air_selected=clamp_position(air_selected+1,0,COUNT(air_sections)-1); dirty=true;
        } else if(k==KEY_ACT_MENU || (digit>=1 && digit<=COUNT(air_sections))) {
            if(digit>=1 && digit<=COUNT(air_sections)) air_selected=digit-1;
            air_tab=air_selected; top=ref_sel=0; dirty=true;
        }
        return APPS_STAY;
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
        else if(k==KEY_HASH) jump_marine(-MAR_ROWS);
        else if(k==KEY_STAR) jump_marine(MAR_ROWS);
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
        else if (k == KEY_HASH) jump_cb(-CB_ROWS);
        else if (k == KEY_STAR) jump_cb(CB_ROWS);
        else if (k == KEY_ACT_MENU) { cb_guide = true; cb_digit = -1; top = ref_sel = 0; dirty = true; }
        return APPS_STAY;
    }
    if (page == CB_PAGE && cb_guide && k == KEY_ACT_MENU) {
        cb_guide = false; top = 0; dirty = true; return APPS_STAY;
    }
    if (digit>=0 && digit<=9 && page!=AIR_PAGE) { open_page(digit==0?ABOUT_PAGE:digit-1); return APPS_STAY; }
    if (k == KEY_ACT_MENU) {
        if (page < 0) open_page(selected); /* Leaf references have no MENU action. */
    } else if (page < 0) {
        if (k == KEY_ACT_UP) select_index(selected-1);
        else if (k == KEY_ACT_DOWN) select_index(selected+1);
        else if (k == KEY_HASH) select_index(selected>=INDEX_ROWS?selected-INDEX_ROWS:0);
        else if (k == KEY_STAR) select_index(selected+INDEX_ROWS<COUNT(pages)?selected+INDEX_ROWS:COUNT(pages)-1);
    } else {
        if(page!=ABOUT_PAGE) {
            if(k==KEY_ACT_UP) select_ref(ref_sel-1);
            else if(k==KEY_ACT_DOWN) select_ref(ref_sel+1);
            else if(k==KEY_HASH) jump_ref(-ROWS);
            else if(k==KEY_STAR) jump_ref(ROWS);
        }
    }
    return APPS_STAY;
}
static AppsResult_t tick(bool full)
{
    if (full || dirty) { draw(); dirty = false; }
    return APPS_STAY;
}
USER_APP("VK HAM REF", enter, key, tick, leave,
         "UP/DN  MOVE/SCROLL\nMENU  OPEN/INFO\n0-9  SECTION\n01-80  CB CHANNEL\nCH+MENU  MARINE CH\nF UP/DN  PAGE\n*  NEXT PAGE\nEXIT  BACK/LEAVE");
