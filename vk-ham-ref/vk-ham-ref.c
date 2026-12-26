/* VK HAM REF 0.13: Australian radio quick reference.
 * Original code using the Open-UV5R-Mini public app API.
 * No radio tuning, transmitting, settings writes or persistent storage.
 * SPDX-License-Identifier: MIT
 */
#include "app/userapp.h"

#define APP_VERSION "0.13"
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

/* All strings fit the 20-character usable display width. Ranges are MHz.
 * This is a selected quick reference, not an exhaustive band plan.
 */
static const char *const cb[] = {
    "05/35 EMERGENCY ONLY", "CALL 000 IF POSSIBLE",
    "NO GUARANTEED WATCH",
    "NO TONES ON 05/35", "22/23 TELEM/CONTROL", "61-63 UNALLOCATED", "NOMINAL FREQ / NO TX",
    "RPT OUT 01-08,41-48", "RPT IN 31-38,71-78", "USER TX-RX +0.750",
    "PROTECT REPEATERS", "10 4WD (COMMON USE)",
    "11 TRADITIONAL CALL", "18 CARAVANS (COMMON)", "29 M1/PACIFIC HWY",
    "40 ROAD / TRUCKS", "ROAD USE IS CUSTOM", "USE COMPLIANT CB SET",
    "NO PACKET ON CB", "5W MAX UHF VOICE", "ACMA CLASS LICENCE", "25 JUL 2026 UPDATE"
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
    [M_SAFE] = {"SAFETY", "DISTRESS / SAFETY", "SUPPLEMENTS CH16"},
    [M_PORTCOM] = {"PT/COM", "PORT / COMMERCIAL", ""},
    [M_DSC] = {"DSC", "DSC DISTRESS/SAFETY", "NO VOICE"},
    [M_FISH] = {"FISH", "PROFESSIONAL FISHING", ""},
    [M_MIXED] = {"MIXED", "PORT / COMMERCIAL", "RECREATION / FISHING"},
    [M_PORTSAFE] = {"PT/SAFE", "PORT / SAFETY", "DISTRESS / URGENCY"},
    [M_RECRE] = {"RECRE", "NON-COMMERCIAL", ""},
    [M_COMM] = {"COMM", "COMMERCIAL", ""},
    [M_AISSAT] = {"AIS/SAT", "SATELLITE AIS", "NAV COMMS MAX 1W"},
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
    "AND ELIGIBLE ISLANDS",
    "PREFIX MAY DIFFER",
    "FROM ACTUAL LOCATION",
    "VK0/VK9: 12 MONTHS",
    "SPECIAL/CONTEST: 1YR",
    "MOST CALLS ONGOING",
    "CHECK EVERY 5 YEARS",
    "VISITOR: SEE ACMA",
    "SEE ACMA POLICY"
};
static const char *const about[] = {
    ("VK HAM REF " APP_VERSION),
    "BY VK3LEO / R33ZA",
    "MIT CODE LICENCE",
    "WIA FEB 2026 PLAN",
    "ACMA / AMSA GUIDANCE",
    "AIRSERVICES / ERSA",
    "REFERENCE ONLY",
    "CHECK CURRENT RULES",
    "GITHUB: R33ZA"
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
    "SERVICE HOURS VARY",
    "SIMPLIFIED LABELS",
    "NO TX ON THIS RADIO",
    "NOT FOR FLIGHT USE"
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
    "FREQ VARIES BY SITE",
    "AFIS FLIGHT INFO",
    "FIA FLIGHT INFO AREA",
    "GRS  GROUND RADIO",
    "AAIS AUTO AERODROME",
    "     INFO SERVICE"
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

static const char *const two_freq[] = {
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
    "147.600 AX.25"
};

static const char *const two_plan[] = {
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
    "B: RPT IN"
};

static const char *const two_rpt[] = {
    "TX MINUS RX (MHZ)",
    "-0.600 BLOCK A",
    "+0.600 BLOCK B/C",
    "-1.600 SPECIAL D/E",
    "D/E ONLY IF NEEDED",
    "CHECK LOCAL RPT DATA"
};

static const char *const two_notes[] = {
    "144-148 MHZ PRIMARY",
    "ALL LICENCE CLASSES",
    "BAND PLAN = GUIDANCE",
    "CHECK CLASS LICENCE",
    "WIA FEB 2026 PP18-19",
    "CHECK MODE/BW LIMITS",
    "EME 144.110-144.200",
    "WSPR 144.4904-.4906"
};

static const char *const seventy_freq[] = {
    "439.000 FM CALL",
    "439.100 APRS",
    "439.200 DIGITAL CALL",
    "438.950 WICEN FM",
    "432.100 SSB CALL",
    "432.313 FT8 VK",
    "439.125 VOIP",
    "439.150 VOIP",
    "439.400 ARDF",
    "445.500 DVB-T ATV"
};

static const char *const seventy_plan[] = {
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
    "C: RPT LINKS"
};

static const char *const seventy_rpt[] = {
    "TX MINUS RX (MHZ)",
    "-7.000 BLOCK A/B",
    "-5.000 B ALT",
    "CHECK LOCAL RPT DATA"
};

static const char *const seventy_notes[] = {
    "430-450 MHZ",
    "ALL LICENCE CLASSES",
    "SECONDARY SERVICE",
    "AVOID INTERFERENCE",
    "ACCEPT PRIMARY USERS",
    "433.050-434.790 LIPD",
    "NO LIPD PROTECTION",
    "WIA FEB 2026 PP20-21",
    "CHECK MODE/BW LIMITS",
    "EME 432.000-432.100",
    "CHECK CLASS LICENCE"
};

static const char *const aprs_freq[] = {
    "145.175 VK APRS",
    "439.100 VK UHF APRS",
    "145.200 WICEN APRS",
    "147.575 AX.25 DATA",
    "147.600 AX.25 DATA",
    "1200 BAUD VHF APRS",
    "BELL 202 AFSK",
    "1200 / 2200 HZ"
};

static const char *const aprs_ssid[] = {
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
    "RF SSID RANGE 0-15",
    "SSID IS NOT A RULE"
};

static const char *const aprs_path[] = {
    "DIRECT: NO DIGI PATH",
    "WIDE1-1,WIDE2-1",
    "MOBILE EXAMPLE",
    "WIDE2-1 FIXED EX.",
    "USE MINIMUM HOPS",
    "REGIONAL PATHS VARY",
    "CHECK LOCAL NETWORK"
};

static const char *const aprs_symbols[] = {
    "/> CAR",
    "/[ PERSON",
    "/- HOUSE",
    "/_ WEATHER",
    "/< MOTORCYCLE",
    "/b BICYCLE",
    "/s POWERBOAT",
    "R& RX-ONLY IGATE",
    "ICON NOT SET BY SSID"
};

static const char *const ymml[] = {
    "YMML MELBOURNE",
    "120.500 TOWER",
    "118.000 ATIS",
    "121.700 GROUND",
    "127.200 DELIVERY",
    "132.000 APPROACH",
    "118.900 DEP",
    "129.400 DEP",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const yssy[] = {
    "YSSY SYDNEY",
    "120.500 TOWER",
    "124.700 TOWER",
    "118.550 ATIS",
    "121.700 GROUND",
    "126.500 GROUND",
    "133.800 DELIVERY",
    "124.400 APP NORTH",
    "128.300 APP SOUTH",
    "123.000 DEP NORTH",
    "129.700 DEP SOUTH",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ybbn[] = {
    "YBBN BRISBANE",
    "118.000 TOWER",
    "120.500 TOWER",
    "125.500 ATIS",
    "121.700 GROUND",
    "122.250 GROUND",
    "124.050 GROUND",
    "118.850 DELIVERY",
    "124.700 APPROACH",
    "125.600 APPROACH",
    "118.450 DEP",
    "133.450 DEP",
    "119.250 FINALS",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ypph[] = {
    "YPPH PERTH",
    "127.400 TOWER",
    "123.800 ATIS",
    "121.700 GROUND",
    "122.200 GROUND",
    "118.550 DELIVERY",
    "123.600 APPROACH",
    "132.950 APPROACH",
    "118.700 DEP",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ypad[] = {
    "YPAD ADELAIDE",
    "120.500 TOWER",
    "134.500 ATIS",
    "121.700 GROUND",
    "126.100 DELIVERY",
    "118.200 APP/DEP",
    "124.200 APP/DEP",
    "128.600 APP/DEP",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const yscb[] = {
    "YSCB CANBERRA",
    "118.700 TOWER",
    "127.450 ATIS",
    "121.700 GND/DEL",
    "124.500 APPROACH",
    "125.900 APPROACH",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ymhb[] = {
    "YMHB HOBART",
    "118.100 TOWER",
    "128.450 ATIS",
    "121.700 GND/DEL",
    "125.550 APPROACH",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ypdn[] = {
    "YPDN DARWIN",
    "133.100 TOWER",
    "128.250 ATIS",
    "121.800 GROUND",
    "126.800 DELIVERY",
    "125.200 APP EAST",
    "134.100 APP WEST",
    "123.000 DEP",
    "ADF NOV 2026 CYCLE",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const iss[] = {
    "ISS CREW FM",
    "145.800 DOWNLINK",
    "144.490 UPLINK VK",
    "ISS FM REPEATER",
    "437.800 DOWNLINK",
    "145.990 UPLINK",
    "67.0 HZ CTCSS TX",
    "ISS PACKET (SIMPLEX)",
    "145.825 VHF",
    "437.825 UHF",
    "ISS SSTV RX",
    "437.550 ROBOT36",
    "CHECK ARISS STATUS"
};

static const char *const so50[] = {
    "SAUDISAT-1C FM",
    "436.795 DOWNLINK",
    "145.850 UPLINK",
    "67.0 HZ CTCSS TX",
    "ARM: 74.4 HZ",
    "2 SEC CARRIER",
    "10 MINUTE TIMER",
    "CHECK LIVE STATUS"
};

static const char *const ao123[] = {
    "ASRTU-1 FM",
    "435.400 DOWNLINK",
    "145.850 UPLINK",
    "67.0 HZ CTCSS TX",
    "CHECK LIVE STATUS"
};

static const char *const cas3h[] = {
    "LILACSAT-2 FM",
    "437.200 DOWNLINK",
    "144.350 UPLINK",
    "NO FIXED SCHEDULE",
    "BEACON IF FM OFF",
    "CHECK LIVE STATUS"
};

static const char *const ao91[] = {
    "RADFXSAT FM",
    "145.960 DOWNLINK",
    "435.250 UPLINK",
    "NO ECLIPSE TX",
    "CHECK LIVE STATUS"
};

static const char *const sat_notes[] = {
    "UPLINK = EARTH TX",
    "DOWNLINK = EARTH RX",
    "DOPPLER SHIFT",
    "CHECK PASS AND MODE",
    "NO TX ON DOWNLINKS",
    "PACKET SIMPLEX EXC.",
    "CHECK LIVE STATUS",
    "ARISS / AMSAT",
    "17 DEC 2026 LIST"
};

typedef struct { const char *title; const char *label; const char *const *lines; int count; } Page;
static const Page pages[] = {
    {"2M BAND", "1  2M BAND", 0, 0},
    {"70CM BAND", "2  70CM BAND", 0, 0},
    {"UHF CB", "3  UHF CB", cb, COUNT(cb)},
    {"APRS PACKET", "4  APRS / PACKET", 0, 0},
    {"MARINE VHF", "5  MARINE VHF", 0, 0},
    {"CALL AREAS", "6  CALL PREFIXES", calls, COUNT(calls)},
    {"AIRBAND", "7  AIRBAND", 0, 0},
    {"SATELLITES", "8  SATELLITES", 0, 0},
    {"PHONETIC", "9  PHONETIC", phonetic, COUNT(phonetic)},
    {"ABOUT", "0  ABOUT", about, COUNT(about)}
};
static const Page two_sections[] = {
    {"COMMON FREQS", "1  COMMON FREQS", two_freq, COUNT(two_freq)},
    {"BAND PLAN", "2  BAND PLAN", two_plan, COUNT(two_plan)},
    {"RPT OFFSETS", "3  REPEATER OFFSETS", two_rpt, COUNT(two_rpt)},
    {"OP NOTES", "4  OPERATING NOTES", two_notes, COUNT(two_notes)},
};
static const Page seventy_sections[] = {
    {"COMMON FREQS", "1  COMMON FREQS", seventy_freq, COUNT(seventy_freq)},
    {"BAND PLAN", "2  BAND PLAN", seventy_plan, COUNT(seventy_plan)},
    {"RPT OFFSETS", "3  REPEATER OFFSETS", seventy_rpt, COUNT(seventy_rpt)},
    {"OP NOTES", "4  OPERATING NOTES", seventy_notes, COUNT(seventy_notes)},
};
static const Page aprs_sections[] = {
    {"APRS FREQS", "1  FREQUENCIES", aprs_freq, COUNT(aprs_freq)},
    {"APRS SSIDS", "2  SSIDS", aprs_ssid, COUNT(aprs_ssid)},
    {"APRS PATHS", "3  PATHS", aprs_path, COUNT(aprs_path)},
    {"APRS SYMBOLS", "4  SYMBOLS", aprs_symbols, COUNT(aprs_symbols)},
};
static const Page air_sections[] = {
    {"AIR FREQS", "1  COMMON FREQS", air_freq, COUNT(air_freq)},
    {"AIRPORTS", "2  AIRPORT DIRECTORY", 0, 0},
    {"AIR TERMS", "3  RADIO TERMS", air_terms, COUNT(air_terms)},
};
static const char *const ymay[] = {
    "YMAY ALBURY",
    "123.250 TOWER",
    "133.850 ATIS",
    "121.800 GROUND",
    "125.200 ML CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ybna[] = {
    "YBNA BALLINA",
    "124.200 TOWER",
    "118.350 APPROACH",
    "128.650 ATIS",
    "120.300 BN CENTRE",
    "126.050 CENTRE GND",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ysbk[] = {
    "YSBK BANKSTOWN",
    "132.800 TOWER",
    "123.600 TOWER",
    "120.900 ATIS",
    "119.900 GROUND",
    "125.800 APPROACH",
    "124.550 SYD CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ycfs[] = {
    "YCFS COFFS HARBOUR",
    "118.200 TOWER",
    "130.300 ATIS",
    "122.600 BN CENTRE",
    "134.200 BN CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ysdu[] = {
    "YSDU DUBBO",
    "134.000 CTAF",
    "122.975 AWIS",
    "123.900 ML CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ypmq[] = {
    "YPMQ PORT MACQUARIE",
    "118.100 CTAF",
    "128.450 AWIS",
    "120.550 BN CENTRE",
    "126.600 CENTRE GND",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ystw[] = {
    "YSTW TAMWORTH",
    "119.400 TOWER",
    "118.250 TOWER",
    "123.800 ATIS",
    "121.900 GND/DEL",
    "127.100 BN CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const yswg[] = {
    "YSWG WAGGA WAGGA",
    "126.950 CTAF",
    "119.500 ML CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ysws[] = {
    "YSWS WEST SYDNEY",
    "128.100 TOWER",
    "127.000 ATIS",
    "124.050 GROUND",
    "118.650 DELIVERY",
    "119.350 APPROACH",
    "118.400 DEP",
    "126.575 CARGO APRON",
    "124.550 SYD CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ywlm[] = {
    "YWLM WILLIAMTOWN",
    "118.300 TOWER",
    "134.450 ATIS",
    "121.800 GROUND",
    "130.350 DELIVERY",
    "133.300 APP HIGH",
    "135.700 APP LOW",
    "125.700 BN CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ymav[] = {
    "YMAV AVALON",
    "120.100 TOWER",
    "118.200 ATIS",
    "133.550 APPROACH",
    "135.700 ML CENTRE",
    "129.300 UNICOM",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ybdg[] = {
    "YBDG BENDIGO",
    "119.300 CTAF",
    "128.150 AWIS",
    "126.800 ML CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ymen[] = {
    "YMEN ESSENDON",
    "125.100 TOWER",
    "119.800 ATIS",
    "121.900 GROUND",
    "132.000 APPROACH",
    "118.900 DEP",
    "129.400 DEP",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ymia[] = {
    "YMIA MILDURA",
    "118.800 CTAF",
    "128.675 AWIS",
    "122.100 ML CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ymmb[] = {
    "YMMB MOORABBIN",
    "118.100 TOWER",
    "123.000 TOWER",
    "120.900 ATIS",
    "134.250 GROUND",
    "135.700 ML CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ybud[] = {
    "YBUD BUNDABERG",
    "126.900 CTAF",
    "135.450 AWIS",
    "124.100 BN CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ybcs[] = {
    "YBCS CAIRNS",
    "124.900 TOWER",
    "131.100 ATIS",
    "121.700 GROUND",
    "128.750 DELIVERY",
    "118.400 APP/DEP",
    "126.100 APP/FIA",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ybcg[] = {
    "YBCG GOLD COAST",
    "118.700 TOWER",
    "134.500 ATIS",
    "121.800 GROUND",
    "128.750 DELIVERY",
    "123.500 APPROACH",
    "119.500 BN CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ybhm[] = {
    "YBHM HAMILTON IS.",
    "118.700 TOWER",
    "128.350 ATIS",
    "135.500 BN CENTRE",
    "133.200 BN CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const yhba[] = {
    "YHBA HERVEY BAY",
    "126.550 CTAF",
    "134.900 AWIS",
    "124.600 BN CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ybmk[] = {
    "YBMK MACKAY",
    "124.500 TOWER",
    "128.000 ATIS",
    "121.700 GROUND",
    "125.650 APPROACH",
    "135.500 BN CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ybma[] = {
    "YBMA MOUNT ISA",
    "126.500 CTAF",
    "135.800 AWIS",
    "122.400 BN CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ybpn[] = {
    "YBPN PROSERPINE",
    "126.700 CTAF",
    "126.250 AWIS",
    "135.500 BN CENTRE",
    "134.700 CENTRE GND",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ybrk[] = {
    "YBRK ROCKHAMPTON",
    "118.100 TOWER",
    "128.500 ATIS",
    "121.800 GROUND",
    "123.750 APPROACH",
    "119.550 BN CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ybsu[] = {
    "YBSU SUNSHINE COAST",
    "124.400 TOWER",
    "119.800 ATIS",
    "121.100 GROUND",
    "129.000 BN CENTRE",
    "135.200 CENTRE GND",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ybww[] = {
    "YBWW TOOWOOMBA W.",
    "127.650 CTAF",
    "133.600 AWIS",
    "121.200 BN CENTRE",
    "TOOWOOMBA WELLCAMP",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ybtl[] = {
    "YBTL TOWNSVILLE",
    "118.300 TOWER",
    "133.500 ATIS",
    "121.800 GROUND",
    "128.100 DELIVERY",
    "126.800 APP/DEP",
    "134.100 APP/DEP",
    "120.550 BN CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ycbp[] = {
    "YCBP COOBER PEDY",
    "126.700 CTAF",
    "120.700 ML CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const yksc[] = {
    "YKSC KINGSCOTE",
    "126.000 CTAF",
    "123.050 ML CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ymtg[] = {
    "YMTG MOUNT GAMBIER",
    "126.650 CTAF",
    "133.425 AWIS",
    "125.800 ML CENTRE",
    "120.300 CENTRE GND",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const yppf[] = {
    "YPPF PARAFIELD",
    "118.700 TOWER",
    "124.600 TOWER",
    "120.900 ATIS",
    "119.900 GROUND",
    "130.450 ADL CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const yplc[] = {
    "YPLC PORT LINCOLN",
    "128.000 CTAF",
    "125.900 ML CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const yaba[] = {
    "YABA ALBANY",
    "127.850 CTAF",
    "123.900 ML CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ybrm[] = {
    "YBRM BROOME",
    "126.000 TOWER",
    "128.200 ATIS",
    "126.550 AWIS",
    "121.700 GROUND",
    "123.950 BN CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ybln[] = {
    "YBLN BUSSELTON",
    "127.000 CTAF",
    "124.900 ML CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const yesp[] = {
    "YESP ESPERANCE",
    "126.700 CTAF",
    "133.200 ML CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ygel[] = {
    "YGEL GERALDTON",
    "126.800 CTAF",
    "121.200 ML CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ypjt[] = {
    "YPJT JANDAKOT",
    "118.100 TOWER",
    "119.400 TOWER",
    "128.650 ATIS",
    "124.300 GROUND",
    "135.250 PERTH CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ypkg[] = {
    "YPKG KALGOORLIE",
    "126.600 CTAF/UNICOM",
    "125.750 ML CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ypka[] = {
    "YPKA KARRATHA",
    "127.350 TOWER",
    "134.550 ATIS",
    "123.550 GROUND",
    "122.400 ML CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const yplm[] = {
    "YPLM LEARMONTH",
    "118.300 TWR/CTAF",
    "120.500 APPROACH",
    "125.900 ML CENTRE",
    "TWR WHEN ACTIVATED",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ynwn[] = {
    "YNWN NEWMAN",
    "122.000 CTAF",
    "123.400 ML CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const yppd[] = {
    "YPPD PORT HEDLAND",
    "119.900 AFIS/CTAF",
    "133.650 ATIS",
    "118.600 ML CENTRE",
    "ERSA 26 NOV 2026",
    "CTAF AFTER HOURS",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ywyy[] = {
    "YWYY BURNIE/WYNYARD",
    "126.900 CTAF",
    "133.350 AWIS",
    "122.600 ML CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ydpo[] = {
    "YDPO DEVONPORT",
    "126.900 CTAF",
    "133.225 AWIS",
    "120.700 ML CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const yfli[] = {
    "YFLI FLINDERS IS.",
    "127.800 CTAF",
    "134.400 AWIS",
    "126.500 ML CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ykii[] = {
    "YKII KING ISLAND",
    "126.850 CTAF",
    "128.750 AWIS",
    "123.900 ML CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ymlt[] = {
    "YMLT LAUNCESTON",
    "118.700 TOWER",
    "134.750 ATIS",
    "123.800 APP/FIA",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ybas[] = {
    "YBAS ALICE SPRINGS",
    "118.300 TOWER",
    "123.000 ATIS",
    "119.800 ML CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const yaye[] = {
    "YAYE AYERS ROCK",
    "126.900 CTAF/GRS",
    "126.550 AAIS",
    "121.850 ML CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const ypgv[] = {
    "YPGV GOVE",
    "127.800 CTAF",
    "123.050 AWIS",
    "125.000 BN CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const char *const yptn[] = {
    "YPTN TINDAL",
    "119.700 TWR/AFIS",
    "124.000 ATIS",
    "135.850 GROUND",
    "128.100 DELIVERY",
    "120.950 APPROACH",
    "125.800 TRAFFIC",
    "122.600 BN CENTRE",
    "ERSA 26 NOV 2026",
    "RX ONLY / SELECTED",
    "NOT FOR FLIGHT USE"
};

static const Page airport_sections[] = {
    {"YSCB", "01 YSCB CANBERRA", yscb, COUNT(yscb)},
    {"YSSY", "01 YSSY SYDNEY", yssy, COUNT(yssy)},
    {"YMAY", "02 YMAY ALBURY", ymay, COUNT(ymay)},
    {"YBNA", "03 YBNA BALLINA", ybna, COUNT(ybna)},
    {"YSBK", "04 YSBK BANKSTOWN", ysbk, COUNT(ysbk)},
    {"YCFS", "05 YCFS COFFS HBR", ycfs, COUNT(ycfs)},
    {"YSDU", "06 YSDU DUBBO", ysdu, COUNT(ysdu)},
    {"YPMQ", "07 YPMQ PORT MACQ.", ypmq, COUNT(ypmq)},
    {"YSTW", "08 YSTW TAMWORTH", ystw, COUNT(ystw)},
    {"YSWG", "09 YSWG WAGGA WAGGA", yswg, COUNT(yswg)},
    {"YSWS", "10 YSWS WEST SYDNEY", ysws, COUNT(ysws)},
    {"YWLM", "11 YWLM WILLIAMTOWN", ywlm, COUNT(ywlm)},
    {"YMML", "01 YMML MELBOURNE", ymml, COUNT(ymml)},
    {"YMAV", "02 YMAV AVALON", ymav, COUNT(ymav)},
    {"YBDG", "03 YBDG BENDIGO", ybdg, COUNT(ybdg)},
    {"YMEN", "04 YMEN ESSENDON", ymen, COUNT(ymen)},
    {"YMIA", "05 YMIA MILDURA", ymia, COUNT(ymia)},
    {"YMMB", "06 YMMB MOORABBIN", ymmb, COUNT(ymmb)},
    {"YBBN", "01 YBBN BRISBANE", ybbn, COUNT(ybbn)},
    {"YBUD", "02 YBUD BUNDABERG", ybud, COUNT(ybud)},
    {"YBCS", "03 YBCS CAIRNS", ybcs, COUNT(ybcs)},
    {"YBCG", "04 YBCG GOLD COAST", ybcg, COUNT(ybcg)},
    {"YBHM", "05 YBHM HAMILTON IS.", ybhm, COUNT(ybhm)},
    {"YHBA", "06 YHBA HERVEY BAY", yhba, COUNT(yhba)},
    {"YBMK", "07 YBMK MACKAY", ybmk, COUNT(ybmk)},
    {"YBMA", "08 YBMA MOUNT ISA", ybma, COUNT(ybma)},
    {"YBPN", "09 YBPN PROSERPINE", ybpn, COUNT(ybpn)},
    {"YBRK", "10 YBRK ROCKHAMPTON", ybrk, COUNT(ybrk)},
    {"YBSU", "11 YBSU SUNSHINE CST", ybsu, COUNT(ybsu)},
    {"YBWW", "12 YBWW WELLCAMP", ybww, COUNT(ybww)},
    {"YBTL", "13 YBTL TOWNSVILLE", ybtl, COUNT(ybtl)},
    {"YPAD", "01 YPAD ADELAIDE", ypad, COUNT(ypad)},
    {"YCBP", "02 YCBP COOBER PEDY", ycbp, COUNT(ycbp)},
    {"YKSC", "03 YKSC KINGSCOTE", yksc, COUNT(yksc)},
    {"YMTG", "04 YMTG MT GAMBIER", ymtg, COUNT(ymtg)},
    {"YPPF", "05 YPPF PARAFIELD", yppf, COUNT(yppf)},
    {"YPLC", "06 YPLC PORT LINCOLN", yplc, COUNT(yplc)},
    {"YPPH", "01 YPPH PERTH", ypph, COUNT(ypph)},
    {"YABA", "02 YABA ALBANY", yaba, COUNT(yaba)},
    {"YBRM", "03 YBRM BROOME", ybrm, COUNT(ybrm)},
    {"YBLN", "04 YBLN BUSSELTON", ybln, COUNT(ybln)},
    {"YESP", "05 YESP ESPERANCE", yesp, COUNT(yesp)},
    {"YGEL", "06 YGEL GERALDTON", ygel, COUNT(ygel)},
    {"YPJT", "07 YPJT JANDAKOT", ypjt, COUNT(ypjt)},
    {"YPKG", "08 YPKG KALGOORLIE", ypkg, COUNT(ypkg)},
    {"YPKA", "09 YPKA KARRATHA", ypka, COUNT(ypka)},
    {"YPLM", "10 YPLM LEARMONTH", yplm, COUNT(yplm)},
    {"YNWN", "11 YNWN NEWMAN", ynwn, COUNT(ynwn)},
    {"YPPD", "12 YPPD PORT HEDLAND", yppd, COUNT(yppd)},
    {"YMHB", "01 YMHB HOBART", ymhb, COUNT(ymhb)},
    {"YWYY", "02 YWYY BURNIE", ywyy, COUNT(ywyy)},
    {"YDPO", "03 YDPO DEVONPORT", ydpo, COUNT(ydpo)},
    {"YFLI", "04 YFLI FLINDERS IS.", yfli, COUNT(yfli)},
    {"YKII", "05 YKII KING ISLAND", ykii, COUNT(ykii)},
    {"YMLT", "06 YMLT LAUNCESTON", ymlt, COUNT(ymlt)},
    {"YPDN", "01 YPDN DARWIN", ypdn, COUNT(ypdn)},
    {"YBAS", "02 YBAS ALICE SPRGS", ybas, COUNT(ybas)},
    {"YAYE", "03 YAYE AYERS ROCK", yaye, COUNT(yaye)},
    {"YPGV", "04 YPGV GOVE", ypgv, COUNT(ypgv)},
    {"YPTN", "05 YPTN TINDAL", yptn, COUNT(yptn)},
};
typedef struct { const char *title, *label, *heading; int first, count; } Region;
static const Region regions[] = {
    {"VK1 ACT", "VK1 ACT", "1 AIRPORT", 0, 1},
    {"VK2 NSW", "VK2 NEW SOUTH WALES", "11 AIRPORTS", 1, 11},
    {"VK3 VIC", "VK3 VICTORIA", "6 AIRPORTS", 12, 6},
    {"VK4 QLD", "VK4 QUEENSLAND", "13 AIRPORTS", 18, 13},
    {"VK5 SA", "VK5 SOUTH AUSTRALIA", "6 AIRPORTS", 31, 6},
    {"VK6 WA", "VK6 WEST AUSTRALIA", "12 AIRPORTS", 37, 12},
    {"VK7 TAS", "VK7 TASMANIA", "6 AIRPORTS", 49, 6},
    {"VK8 NT", "VK8 NORTHERN TERR.", "5 AIRPORTS", 55, 5},
};
static const Page sat_sections[] = {
    {"ISS", "1  ISS", iss, COUNT(iss)},
    {"SO-50", "2  SO-50", so50, COUNT(so50)},
    {"AO-123", "3  AO-123", ao123, COUNT(ao123)},
    {"CAS-3H", "4  CAS-3H", cas3h, COUNT(cas3h)},
    {"AO-91", "5  AO-91", ao91, COUNT(ao91)},
    {"SAT NOTES", "6  OPERATING NOTES", sat_notes, COUNT(sat_notes)},
};
static int sub_tab, sub_selected, airport_tab, airport_selected;
static int region_tab, region_selected, airport_top, airport_digit;
static bool airport_invalid;
static int selected, page, top, cb_ch, cb_top, cb_digit, index_top;
static bool dirty, cb_guide, cb_invalid, mar_info, mar_invalid;
static int mar_pos, mar_top, mar_digits, mar_number;

static void enter(void)
{
    selected = 0; page = -1; top = 0; index_top = 0;
    sub_tab=region_tab=airport_tab=-1; sub_selected=region_selected=airport_selected=airport_top=0;
    airport_digit=-1; airport_invalid=false;
    cb_ch = 1; cb_top = 1; cb_digit = -1;
    cb_guide = cb_invalid = false; dirty = true;
    mar_pos = mar_top = mar_digits = mar_number = 0;
    mar_info = mar_invalid = false;
}
static void leave(void) { }

static const Page *section_group(int p,int *count)
{
    switch(p) {
    case 0: *count=COUNT(two_sections); return two_sections;
    case 1: *count=COUNT(seventy_sections); return seventy_sections;
    case 3: *count=COUNT(aprs_sections); return aprs_sections;
    case AIR_PAGE: *count=COUNT(air_sections); return air_sections;
    case 7: *count=COUNT(sat_sections); return sat_sections;
    default: *count=0; return 0;
    }
}
static bool region_menu(void)
{
    return page==AIR_PAGE && sub_tab==1 && region_tab<0;
}
static bool airport_menu(void)
{
    return page==AIR_PAGE && sub_tab==1 && region_tab>=0 && airport_tab<0;
}
static const Page *current_ref(void)
{
    int n;
    const Page *g=section_group(page,&n);
    if(page==AIR_PAGE && sub_tab==1 && airport_tab>=0)
        return &airport_sections[regions[region_tab].first+airport_tab];
    if(g && sub_tab>=0) return &g[sub_tab];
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
    sub_tab=region_tab=airport_tab=-1; sub_selected=region_selected=airport_selected=airport_top=0;
    airport_digit=-1; airport_invalid=false;
    if (p<index_top) index_top=p;
    if (p>=index_top+INDEX_ROWS) index_top=p-INDEX_ROWS+1;
    top = 0; cb_digit = -1; cb_guide = cb_invalid = false;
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
static void select_airport(int p)
{
    int count=regions[region_tab].count;
    airport_digit=-1; airport_invalid=false;
    airport_selected=clamp_position(p,0,count-1);
    if(airport_selected<airport_top) airport_top=airport_selected;
    if(airport_selected>=airport_top+INDEX_ROWS) airport_top=airport_selected-INDEX_ROWS+1;
    dirty=true;
}
static void jump_airport(int delta)
{
    int old=airport_top;
    select_airport(airport_selected+delta);
    airport_top=page_top(old,delta,regions[region_tab].count,INDEX_ROWS,0);
    airport_selected=clamp_position(airport_selected,airport_top,airport_top+INDEX_ROWS-1);
}
/* Read-only pages move the viewport directly; there is no selected row. */
static void scroll_ref(int delta)
{
    int next=clamp_position(top+delta,0,max_top());
    if(next!=top) { top=next; dirty=true; }
}
static void index_page(void)
{
    page = -1; top = 0; cb_digit = -1; sub_tab=region_tab=airport_tab=-1;
    cb_guide = cb_invalid = false; dirty = true;
    mar_info = mar_invalid = false; mar_digits = mar_number = 0;
}
static void cb_select(int ch)
{
    if (ch < 1) ch = 1;
    if (ch > 80) ch = 80;
    cb_ch = ch;
    if (ch < cb_top) cb_top = ch;
    if (ch >= cb_top + CB_ROWS) cb_top = ch - CB_ROWS + 1;
    cb_digit = -1; cb_invalid=false; dirty = true;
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
    if (ch == 22 || ch == 23) return "TELEM / CTRL ONLY";
    if (ch >= 61 && ch <= 63) return "UNALLOCATED / NO TX";
    if (cb_out(ch)) return "USER TX +0.750 MHZ";
    if (cb_in(ch)) return "USER RX -0.750 MHZ";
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
static void footer_color(const char *s, uint16_t color)
{
    ST7735S_FillRect(0, 113, 128, 1, COLOR_FAINT);
    UI_PrintString(s, 2, 118, color, COLOR_BG, 1);
}

static void footer(const char *s)
{
    footer_color(s,COLOR_TEXT);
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
/* Colour one token while preserving the original layout.
 * Selected rows retain white text on the blue background. */
static void token_row(int r, const char *s, int start,
                      uint16_t color, bool active)
{
    if(active) {
        row(r,s,COLOR_TEXT,true);
        return;
    }

    char part[21];
    int n=0;
    uint8_t y=(uint8_t)(16+11*r);

    if(start) {
        for(int i=0;i<start;++i) part[i]=s[i];
        part[start]=0;
        row(r,part,COLOR_TEXT,false);
    }

    while(start+n<20 && s[start+n] && s[start+n]!=' ') {
        part[n]=s[start+n];
        ++n;
    }
    part[n]=0;

    UI_PrintString(part,(uint8_t)(2+start*6),
                   y,color,COLOR_BG,1);

    if(s[start+n])
        UI_PrintString(s+start+n,
                       (uint8_t)(2+(start+n)*6),
                       y,COLOR_TEXT,COLOR_BG,1);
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
    if(is_heading(s) ||
       equals(s,"TRADITIONAL VK AREAS") ||
       equals(s,"TX MINUS RX (MHZ)") ||
       begins(s,"WIA FEB 2026") ||
       begins(s,"ERSA 26 NOV 2026") ||
       equals(s,"ADF NOV 2026 CYCLE") ||
       equals(s,"ACMA / AMSA GUIDANCE") ||
       equals(s,"AIRSERVICES / ERSA") ||
       equals(s,"25 JUL 2026 UPDATE") ||
       equals(s,"17 DEC 2026 LIST") ||
       equals(s,"GITHUB: R33ZA"))
        return COLOR_DIM;

    if(page==ABOUT_PAGE && begins(s,"VK HAM REF "))
        return COLOR_INFO;

    if(equals(s,"NOT FOR FLIGHT USE") ||
       equals(s,"RX ONLY / SELECTED") ||
       equals(s,"REFERENCE ONLY"))
        return COLOR_WARN;
    if(page==AIR_PAGE && begins(s,"121.500")) return COLOR_WARN;
    if (begins(s, "NO ") || begins(s, "USE ") || begins(s, "CHECK ") ||
        begins(s, "05/35") || begins(s, "22/23") || begins(s, "61-63") ||
        begins(s, "DO NOT") || begins(s, "DISTRESS") || begins(s, "CALL 000") || begins(s, "PROTECT") || begins(s, "AVOID") || begins(s, "ACCEPT"))
        return COLOR_WARN;
    return COLOR_TEXT;
}
/* Leading frequency token cyan, description white. */
static void ref_row(int r, const char *s)
{
    uint16_t color=ref_color(s);
    if (color!=COLOR_TEXT) { row(r,s,color,false); return; }
    char part[21];
    int n=0;

    if(page==5 && begins(s,"VK") &&
       s[2]>='0' && s[2]<='9' && s[3]==' ') {
        token_row(r,s,0,COLOR_RX,false);
        return;
    }

    if(page==AIR_PAGE && sub_tab==1 && airport_tab>=0 &&
       begins(s,current_ref()->title) && s[4]==' ') {
        token_row(r,s,0,COLOR_RX,false);
        return;
    }

    if((page==0 || page==1) && sub_tab==3) {
        if(begins(s,"EME ")) {
            token_row(r,s,4,COLOR_INFO,false);
            return;
        }
        if(begins(s,"WSPR ")) {
            token_row(r,s,5,COLOR_INFO,false);
            return;
        }
    }

    bool identifier =
        page==8 ||
        (page==AIR_PAGE && sub_tab==2 &&
         *s!=' ' && !equals(s,"FREQ VARIES BY SITE"));

    if(identifier) {
        while(n<20 && s[n] && s[n]!=' ') {
            part[n]=s[n];
            ++n;
        }
        part[n]=0;
        row(r,part,COLOR_RX,false);
        if(s[n])
            UI_PrintString(s+n+1,
                (uint8_t)(2+(n+1)*6),
                (uint8_t)(16+11*r),
                COLOR_TEXT,COLOR_BG,1);
        return;
    }
    bool number=(*s>='0'&&*s<='9')||*s=='-'||*s=='+', freq=false;
    while(n<20 && s[n] && s[n]!=' ') {
        char c=s[n];
        if(c=='.'||c=='-'||(c=='+'&&n==0)) freq=true;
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
static bool marine_digital(MarineKind k)
{
    return k==M_DSC||k==M_VDES||k==M_AIS||k==M_FUT27||k==M_FUT28;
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
    UI_PrintString(b,56,(uint8_t)(16+11*r),f?COLOR_INFO:COLOR_DIM,COLOR_BG,1);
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
        if(m->kind==M_FUT27||m->kind==M_FUT28) row(5,"FUTURE / REF ONLY",COLOR_WARN,false);
        else if(marine_digital(m->kind)) {
            if(!m->tx||!marine_rx(m)) row(5,"DIGITAL / ONE DIR",COLOR_DIM,false);
            else if(m->tx!=m->coast) row(5,"PAIRED DIGITAL",COLOR_DIM,false);
            else row(5,"DIGITAL / NO VOICE",COLOR_WARN,false);
        }
        else if(!m->tx||!marine_rx(m)) row(5,"-- NOT LISTED",COLOR_DIM,false);
        else if(!m->coast) row(5,"SHIP TO SHIP RX",COLOR_DIM,false);
        else if(m->tx!=m->coast) row(5,"DUPLEX CHANNEL",COLOR_DIM,false);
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
    if(mar_invalid) footer_color("NO SUCH CHANNEL",COLOR_TX);
    else if(mar_digits) {
        char b[]="CH ____  MENU GO";
        int n=mar_number;
        for(int i=mar_digits-1;i>=0;--i) { b[3+i]=(char)('0'+n%10); n/=10; }
        footer(b);
    } else footer("MENU INFO  CH+MENU");
}
static void draw(void)
{
    int n;
    const Page *g=section_group(page,&n);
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
        } else if(cb_invalid) footer_color("INVALID CHANNEL",COLOR_TX);
        else footer("MENU INFO  01-80");
    } else if (page == MAR_PAGE) {
        draw_marine();
    } else if (region_menu()) {
        Clear("AIRPORTS","");
        row(0,"60 AIRPORTS / VK",COLOR_INFO,false);
        for(int i=0;i<COUNT(regions);++i)
            token_row(i+1,regions[i].label,0,COLOR_RX,region_selected==i);
        footer("1-8 MENU OPEN EXIT");
    } else if (airport_menu()) {
        const Region *r=&regions[region_tab];
        Clear(r->title,"");
        row(0,r->heading,COLOR_INFO,false);
        for(int i=0;i<INDEX_ROWS && airport_top+i<r->count;++i)
            token_row(i+1,
                      airport_sections[r->first+airport_top+i].label,
                      3,COLOR_RX,airport_selected==airport_top+i);
        scrollbar(airport_top,r->count-INDEX_ROWS,INDEX_ROWS,r->count);
        if(airport_digit>=0) {
            char b[]="AIRPORT 0_  EXIT";
            b[8]=(char)('0'+airport_digit);
            footer(b);
        } else if(airport_invalid) footer_color("INVALID AIRPORT",COLOR_TX);
        else {
            char b[]="MENU OPEN  01-00";
            b[14]=(char)('0'+r->count/10);
            b[15]=(char)('0'+r->count%10);
            footer(b);
        }
    } else if (g && sub_tab<0) {
        Clear(pages[page].title,"");
        const char *heading=page==0?"144-148 MHZ":page==1?"430-450 MHZ":page==3?"APRS QUICK REF":page==AIR_PAGE?"AUSTRALIAN VHF / AM":"SELECT SATELLITE";
        row(0,heading,COLOR_INFO,false);
        for(int i=0;i<n;++i) row(i+1,g[i].label,COLOR_TEXT,sub_selected==i);
        if(page==AIR_PAGE) row(8,"RX ONLY / NOT FLIGHT",COLOR_DIM,false);
        if(page==0 || page==1) row(8,"WIA FEB 2026",COLOR_DIM,false);
        if(page==7) row(8,"CHECK LIVE STATUS",COLOR_DIM,false);
        footer("MENU OPEN  EXIT");
    } else {
        const Page *p = current_ref();
        Clear(page == CB_PAGE ? "CB GUIDE" : p->title, "");
        for (int i = 0; i < ROWS && top + i < p->count; ++i)
            ref_row(i, p->lines[top + i]);
        scrollbar(top, max_top(), ROWS, p->count);
        footer(page==CB_PAGE?(max_top()>0?"F+UP/DN  MENU/EXIT":"MENU LIST  EXIT"):
               max_top()>0?"F+UP/DN PAGE  EXIT":"EXIT BACK");
    }
}
static AppsResult_t key(KEY_Code_t k)
{
    int digit = KEY_Digit(k);
    if (k == KEY_ACT_EXIT) {
        if (page < 0) return APPS_EXIT;
        if(page==AIR_PAGE && sub_tab==1 && airport_tab>=0) {
            airport_tab=-1; top=0; dirty=true; return APPS_STAY;
        }
        if(airport_menu()) {
            if(airport_digit>=0) {
                airport_digit=-1; airport_invalid=false; dirty=true; return APPS_STAY;
            }
            airport_invalid=false;
            region_tab=-1; top=0; dirty=true; return APPS_STAY;
        }
        if(sub_tab>=0) {
            sub_tab=region_tab=airport_tab=-1; top=0; dirty=true; return APPS_STAY;
        }
        if(page==CB_PAGE && cb_guide) { cb_guide=false; top=0; dirty=true; return APPS_STAY; }
        if(page==CB_PAGE && cb_digit>=0) { cb_digit=-1; cb_invalid=false; dirty=true; return APPS_STAY; }
        if(page==MAR_PAGE && !mar_info && mar_digits) { mar_digits=mar_number=0; mar_invalid=false; dirty=true; return APPS_STAY; }
        if(page==MAR_PAGE && mar_info) { mar_info=false; dirty=true; return APPS_STAY; }
        index_page(); return APPS_STAY;
    }
    int n;
    const Page *g=section_group(page,&n);
    if(region_menu()) {
        if(k==KEY_ACT_UP) region_selected=clamp_position(region_selected-1,0,COUNT(regions)-1);
        else if(k==KEY_ACT_DOWN) region_selected=clamp_position(region_selected+1,0,COUNT(regions)-1);
        else if(k==KEY_HASH) region_selected=0;
        else if(k==KEY_STAR) region_selected=COUNT(regions)-1;
        else if(k==KEY_ACT_MENU || (digit>=1 && digit<=COUNT(regions))) {
            if(digit>=1 && digit<=COUNT(regions)) region_selected=digit-1;
            region_tab=region_selected; airport_tab=-1;
            airport_selected=airport_top=0; top=0;
            airport_digit=-1; airport_invalid=false;
        } else return APPS_STAY;
        dirty=true; return APPS_STAY;
    }
    if(airport_menu()) {
        int count=regions[region_tab].count;
        if(digit>=0 && digit<=9) {
            if(airport_digit<0) {
                airport_digit=digit; airport_invalid=false; dirty=true;
            } else {
                int number=airport_digit*10+digit;
                airport_digit=-1; dirty=true;
                if(number>=1 && number<=count) {
                    select_airport(number-1);
                    airport_tab=airport_selected; top=0;
                } else airport_invalid=true;
            }
        } else if(k==KEY_ACT_UP) select_airport(airport_selected-1);
        else if(k==KEY_ACT_DOWN) select_airport(airport_selected+1);
        else if(k==KEY_HASH) jump_airport(-INDEX_ROWS);
        else if(k==KEY_STAR) jump_airport(INDEX_ROWS);
        else if(k==KEY_ACT_MENU) {
            airport_digit=-1; airport_invalid=false;
            airport_tab=airport_selected; top=0; dirty=true;
        }
        return APPS_STAY;
    }
    if(g && sub_tab<0) {
        if(k==KEY_ACT_UP) sub_selected=clamp_position(sub_selected-1,0,n-1);
        else if(k==KEY_ACT_DOWN) sub_selected=clamp_position(sub_selected+1,0,n-1);
        else if(k==KEY_HASH) sub_selected=0;
        else if(k==KEY_STAR) sub_selected=n-1;
        else if(k==KEY_ACT_MENU || (digit>=1 && digit<=n)) {
            if(digit>=1 && digit<=n) sub_selected=digit-1;
            sub_tab=sub_selected; region_tab=airport_tab=-1;
            region_selected=airport_selected=airport_top=0;
            top=0;
        } else return APPS_STAY;
        dirty=true; return APPS_STAY;
    }
    if(page==MAR_PAGE) {
        if(mar_info) {
            if(k==KEY_ACT_MENU) { mar_info=false; dirty=true; }
            return APPS_STAY;
        }
        if(digit>=0 && digit<=9) {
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
        if (digit >= 0 && digit <= 9) {
            if (cb_digit < 0) { cb_digit = digit; cb_invalid=false; dirty = true; }
            else {
                int ch = cb_digit * 10 + digit;
                cb_digit = -1; dirty = true;
                if (ch >= 1 && ch <= 80) cb_select(ch);
                else cb_invalid=true;
            }
        } else if (k == KEY_ACT_UP) cb_select(cb_ch - 1);
        else if (k == KEY_ACT_DOWN) cb_select(cb_ch + 1);
        else if (k == KEY_HASH) jump_cb(-CB_ROWS);
        else if (k == KEY_STAR) jump_cb(CB_ROWS);
        else if (k == KEY_ACT_MENU) { cb_guide = true; cb_digit = -1; cb_invalid=false; top = 0; dirty = true; }
        return APPS_STAY;
    }
    if (page == CB_PAGE && cb_guide && k == KEY_ACT_MENU) {
        cb_guide = false; top = 0; dirty = true; return APPS_STAY;
    }
    if (digit>=0 && digit<=9 && page<0) { open_page(digit==0?ABOUT_PAGE:digit-1); return APPS_STAY; }
    if (k == KEY_ACT_MENU) {
        if (page < 0) open_page(selected); /* Leaf references have no MENU action. */
    } else if (page < 0) {
        if (k == KEY_ACT_UP) select_index(selected-1);
        else if (k == KEY_ACT_DOWN) select_index(selected+1);
        else if (k == KEY_HASH) select_index(selected>=INDEX_ROWS?selected-INDEX_ROWS:0);
        else if (k == KEY_STAR) select_index(selected+INDEX_ROWS<COUNT(pages)?selected+INDEX_ROWS:COUNT(pages)-1);
    } else {
        if(page!=ABOUT_PAGE) {
            if(k==KEY_ACT_UP) scroll_ref(-1);
            else if(k==KEY_ACT_DOWN) scroll_ref(1);
            else if(k==KEY_HASH) scroll_ref(-ROWS);
            else if(k==KEY_STAR) scroll_ref(ROWS);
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
         "UP/DN  MOVE/SCROLL\nMENU  OPEN/INFO\n0-9  INDEX SECTION\n1-8  SUBMENU/VK\n2 DIGITS  AIRPORT\n01-80  CB CHANNEL\nCH+MENU  MARINE CH\nF UP/DN  PAGE\n*  NEXT PAGE\nEXIT  BACK/LEAVE");
