#include "Common.h"
#include "Presets.h"
#include "Menu.h"
#include "Memories.h"
#include "Storage.h"
#include "Utils.h"
#include "Region.h"
#include <LittleFS.h>
#include <HTTPClient.h>
#include <NetworkClientSecure.h>

//
// Australian capital city station lists.
// FM frequencies in Hz, AM frequencies in Hz. Names are at most 9 characters.
//

#define FMHZ(x) ((uint32_t)((x) * 1000000.0 + 0.5))
#define AMHZ(x) ((uint32_t)((x) * 1000UL))

static const PresetStation sydney[] =
{
  { AMHZ(702),   AM, "ABC Syd"   },
  { AMHZ(576),   AM, "ABC RN"    },
  { AMHZ(630),   AM, "ABC News"  },
  { FMHZ(92.9),  FM, "Classic"   },
  { FMHZ(105.7), FM, "triple j"  },
  { FMHZ(97.7),  FM, "SBS"       },
  { AMHZ(873),   AM, "2GB"       },
  { AMHZ(954),   AM, "2UE"       },
  { AMHZ(1269),  AM, "2SM"       },
  { FMHZ(96.9),  FM, "Nova"      },
  { FMHZ(106.5), FM, "KIIS"      },
  { FMHZ(95.3),  FM, "smoothfm"  },
  { FMHZ(104.9), FM, "Triple M"  },
  { FMHZ(104.1), FM, "2Day FM"   },
  { FMHZ(101.7), FM, "WSFM"      },
  { FMHZ(89.7),  FM, "Eastside"  },
  { FMHZ(94.5),  FM, "FBi"       },
  { FMHZ(102.5), FM, "FineMusic"},
};

static const PresetStation melbourne[] =
{
  { AMHZ(774),   AM, "ABC Melb"  },
  { AMHZ(621),   AM, "ABC RN"    },
  { AMHZ(1026),  AM, "ABC News"  },
  { FMHZ(105.9), FM, "Classic"   },
  { FMHZ(107.5), FM, "triple j"  },
  { FMHZ(93.1),  FM, "SBS"       },
  { AMHZ(693),   AM, "3AW"       },
  { AMHZ(1278),  AM, "Magic1278" },
  { FMHZ(100.3), FM, "Nova"      },
  { FMHZ(101.9), FM, "Fox FM"    },
  { FMHZ(101.1), FM, "KIIS"      },
  { FMHZ(91.5),  FM, "smoothfm"  },
  { FMHZ(105.1), FM, "Triple M"  },
  { FMHZ(104.3), FM, "Gold"      },
  { FMHZ(102.7), FM, "3RRR"      },
  { FMHZ(106.7), FM, "PBS"       },
  { FMHZ(103.5), FM, "3MBS"      },
  { AMHZ(1116),  AM, "SEN"       },
};

static const PresetStation brisbane[] =
{
  { AMHZ(612),   AM, "ABC Bris"  },
  { AMHZ(792),   AM, "ABC RN"    },
  { AMHZ(936),   AM, "ABC News"  },
  { FMHZ(106.1), FM, "Classic"   },
  { FMHZ(107.7), FM, "triple j"  },
  { FMHZ(93.3),  FM, "SBS"       },
  { AMHZ(882),   AM, "4BC"       },
  { AMHZ(1116),  AM, "4BH"       },
  { AMHZ(693),   AM, "693 AM"    },
  { FMHZ(106.9), FM, "Nova"      },
  { FMHZ(105.3), FM, "B105"      },
  { FMHZ(104.5), FM, "Triple M"  },
  { FMHZ(97.3),  FM, "KIIS 97.3" },
  { FMHZ(102.1), FM, "4ZZZ"      },
  { FMHZ(96.5),  FM, "96five"    },
};

static const PresetStation perth[] =
{
  { AMHZ(720),   AM, "ABC Perth" },
  { AMHZ(810),   AM, "ABC RN"    },
  { AMHZ(585),   AM, "ABC News"  },
  { FMHZ(97.7),  FM, "Classic"   },
  { FMHZ(99.3),  FM, "triple j"  },
  { FMHZ(96.9),  FM, "SBS"       },
  { AMHZ(882),   AM, "6PR"       },
  { AMHZ(1080),  AM, "6iX"       },
  { FMHZ(93.7),  FM, "Nova"      },
  { FMHZ(94.5),  FM, "Mix 94.5"  },
  { FMHZ(92.9),  FM, "Triple M"  },
  { FMHZ(96.1),  FM, "96FM"      },
  { FMHZ(92.1),  FM, "RTRFM"     },
};

static const PresetStation adelaide[] =
{
  { AMHZ(891),   AM, "ABC Adel"  },
  { AMHZ(729),   AM, "ABC RN"    },
  { AMHZ(972),   AM, "ABC News"  },
  { FMHZ(103.9), FM, "Classic"   },
  { FMHZ(105.5), FM, "triple j"  },
  { FMHZ(106.3), FM, "SBS"       },
  { AMHZ(1395),  AM, "FIVEaa"    },
  { AMHZ(1323),  AM, "Cruise"    },
  { FMHZ(91.9),  FM, "Nova"      },
  { FMHZ(102.3), FM, "Mix 102.3" },
  { FMHZ(104.7), FM, "Triple M"  },
  { FMHZ(107.1), FM, "SAFM"      },
  { FMHZ(93.7),  FM, "Three D"   },
};

static const PresetStation canberra[] =
{
  { AMHZ(666),   AM, "ABC Canb"  },
  { AMHZ(846),   AM, "ABC RN"    },
  { FMHZ(103.9), FM, "ABC News"  },
  { FMHZ(102.3), FM, "Classic"   },
  { FMHZ(101.5), FM, "triple j"  },
  { FMHZ(105.5), FM, "SBS"       },
  { AMHZ(1206),  AM, "2CC"       },
  { AMHZ(1053),  AM, "2CA"       },
  { FMHZ(104.7), FM, "Hit 104.7" },
  { FMHZ(106.3), FM, "Mix 106.3" },
  { FMHZ(98.3),  FM, "2XX"       },
};

static const PresetStation hobart[] =
{
  { AMHZ(936),   AM, "ABC Hobar"},
  { AMHZ(585),   AM, "ABC RN"    },
  { AMHZ(747),   AM, "ABC News"  },
  { FMHZ(93.9),  FM, "Classic"   },
  { FMHZ(92.9),  FM, "triple j"  },
  { FMHZ(105.7), FM, "SBS"       },
  { FMHZ(100.9), FM, "Hit 100.9" },
  { FMHZ(107.3), FM, "Triple M"  },
  { FMHZ(101.7), FM, "7HO FM"    },
  { FMHZ(99.3),  FM, "Edge"      },
};

static const PresetStation darwin[] =
{
  { FMHZ(105.7), FM, "ABC Darwn"},
  { AMHZ(657),   AM, "ABC RN"    },
  { FMHZ(102.5), FM, "ABC News"  },
  { FMHZ(107.3), FM, "Classic"   },
  { FMHZ(103.3), FM, "triple j"  },
  { FMHZ(100.9), FM, "SBS"       },
  { FMHZ(104.9), FM, "Mix 104.9" },
  { FMHZ(100.1), FM, "Hot 100"   },
  { FMHZ(104.1), FM, "TerritFM"  },
};


static const PresetStation auckland[] =
{
  { FMHZ(101.4), FM, "RNZ Natl"  },
  { FMHZ(92.6),  FM, "RNZ Conc"  },
  { AMHZ(756),   AM, "RNZ Natl"  },
  { FMHZ(89.4),  FM, "NewstalkZ"},
  { AMHZ(1080),  AM, "NewstalkZ"},
  { FMHZ(91.0),  FM, "ZM"        },
  { FMHZ(94.2),  FM, "The Edge"  },
  { FMHZ(91.8),  FM, "More FM"   },
  { FMHZ(88.6),  FM, "Mai FM"    },
  { FMHZ(95.0),  FM, "95bFM"     },
  { FMHZ(96.6),  FM, "George"    },
  { FMHZ(93.4),  FM, "The Rock"  },
};

static const PresetStation london[] =
{
  { FMHZ(98.8),  FM, "BBC R1"    },
  { FMHZ(89.1),  FM, "BBC R2"    },
  { FMHZ(91.3),  FM, "BBC R3"    },
  { FMHZ(93.5),  FM, "BBC R4"    },
  { AMHZ(909),   AM, "BBC 5Live" },
  { FMHZ(94.9),  FM, "BBC Londn" },
  { FMHZ(97.3),  FM, "LBC"       },
  { FMHZ(95.8),  FM, "Capital"   },
  { FMHZ(106.2), FM, "Heart"     },
  { FMHZ(100.0), FM, "Kiss"      },
  { FMHZ(105.4), FM, "Magic"     },
  { FMHZ(100.9), FM, "ClassicFM" },
  { FMHZ(105.8), FM, "Absolute"  },
  { AMHZ(1458),  AM, "Lyca"      },
};

static const PresetStation berlin[] =
{
  { FMHZ(97.7),  FM, "DLF"       },
  { FMHZ(89.6),  FM, "DLF Kultr" },
  { FMHZ(88.8),  FM, "rbb 88.8"  },
  { FMHZ(95.8),  FM, "radioeins" },
  { FMHZ(102.6), FM, "Fritz"     },
  { FMHZ(93.1),  FM, "rbb24 Inf" },
  { FMHZ(92.4),  FM, "rbbKultur" },
  { FMHZ(104.6), FM, "104.6 RTL" },
  { FMHZ(103.4), FM, "Energy"    },
  { FMHZ(87.9),  FM, "STAR FM"   },
  { FMHZ(106.8), FM, "JazzRadio" },
  { FMHZ(100.6), FM, "FluxFM"    },
};

static const PresetStation newyork[] =
{
  { FMHZ(93.9),  FM, "WNYC"      },
  { AMHZ(820),   AM, "WNYC AM"   },
  { FMHZ(105.9), FM, "WQXR"      },
  { FMHZ(100.3), FM, "Z100"      },
  { AMHZ(1010),  AM, "1010 WINS" },
  { AMHZ(880),   AM, "WCBS"      },
  { AMHZ(660),   AM, "WFAN"      },
  { AMHZ(770),   AM, "WABC"      },
  { FMHZ(97.1),  FM, "Hot 97"    },
  { FMHZ(104.3), FM, "Q104.3"    },
  { FMHZ(106.7), FM, "Lite FM"   },
  { FMHZ(88.3),  FM, "WBGO Jazz" },
  { FMHZ(90.7),  FM, "WFUV"      },
};

static const PresetStation losangeles[] =
{
  { FMHZ(102.7), FM, "KIIS"      },
  { FMHZ(106.7), FM, "KROQ"      },
  { FMHZ(89.9),  FM, "KCRW"      },
  { FMHZ(91.5),  FM, "KUSC"      },
  { FMHZ(89.3),  FM, "LAist"     },
  { AMHZ(640),   AM, "KFI"       },
  { AMHZ(1070),  AM, "KNX"       },
  { FMHZ(95.5),  FM, "KLOS"      },
  { FMHZ(103.5), FM, "KOST"      },
  { FMHZ(105.9), FM, "Power 106" },
  { FMHZ(97.1),  FM, "KNX FM"    },
};

static const PresetStation toronto[] =
{
  { FMHZ(99.1),  FM, "CBC R1"    },
  { FMHZ(94.1),  FM, "CBC Music" },
  { FMHZ(90.3),  FM, "ICI Prem"  },
  { FMHZ(104.5), FM, "CHUM"      },
  { FMHZ(102.1), FM, "The Edge"  },
  { FMHZ(107.1), FM, "Q107"      },
  { FMHZ(92.5),  FM, "KiSS"      },
  { FMHZ(98.1),  FM, "CHFI"      },
  { FMHZ(97.3),  FM, "Boom"      },
  { AMHZ(1010),  AM, "Newstalk"  },
  { AMHZ(680),   AM, "680 News"  },
  { FMHZ(91.1),  FM, "JAZZ.FM"   },
};

static const PresetStation tokyo[] =
{
  { FMHZ(82.5),  FM, "NHK-FM"    },
  { FMHZ(81.3),  FM, "J-WAVE"    },
  { FMHZ(80.0),  FM, "TOKYO FM"  },
  { FMHZ(89.7),  FM, "InterFM"   },
  { FMHZ(78.0),  FM, "bayfm"     },
  { FMHZ(79.5),  FM, "NACK5"     },
  { AMHZ(594),   AM, "NHK R1"    },
  { AMHZ(693),   AM, "NHK R2"    },
  { AMHZ(954),   AM, "TBS"       },
  { FMHZ(90.5),  FM, "TBS FM"    },
  { AMHZ(1134),  AM, "Bunka"     },
  { FMHZ(91.6),  FM, "Bunka FM"  },
  { AMHZ(1242),  AM, "Nippon"    },
  { FMHZ(93.0),  FM, "Nippon FM" },
};

static const PresetStation mumbai[] =
{
  { FMHZ(100.7), FM, "AIR Gold"  },
  { FMHZ(107.1), FM, "AIR Rainb" },
  { AMHZ(1044),  AM, "AIR Mumb"},
  { FMHZ(98.3),  FM, "Mirchi"    },
  { FMHZ(93.5),  FM, "Red FM"    },
  { FMHZ(91.1),  FM, "RadioCity" },
  { FMHZ(92.7),  FM, "Big FM"    },
  { FMHZ(94.3),  FM, "Radio One" },
  { FMHZ(104.0), FM, "Fever"     },
  { FMHZ(95.0),  FM, "Radio One" },
};

static const PresetStation johannesburg[] =
{
  { FMHZ(94.7),  FM, "947"       },
  { FMHZ(92.7),  FM, "702"       },
  { FMHZ(95.9),  FM, "Kaya"      },
  { FMHZ(90.0),  FM, "Metro"     },
  { FMHZ(99.2),  FM, "YFM"       },
  { FMHZ(96.5),  FM, "SAfm"      },
  { FMHZ(97.6),  FM, "Jacaranda" },
  { FMHZ(102.7), FM, "Classic"   },
  { FMHZ(88.8),  FM, "Hot 102.7" },
  { AMHZ(702),   AM, "Radio 702" },
};

static const PresetStation saopaulo[] =
{
  { FMHZ(89.1),  FM, "89 FM"     },
  { FMHZ(92.9),  FM, "Jovem Pan" },
  { FMHZ(90.5),  FM, "Alpha"     },
  { FMHZ(102.1), FM, "CBN"       },
  { FMHZ(97.5),  FM, "Antena 1"  },
  { FMHZ(105.1), FM, "Band FM"   },
  { FMHZ(103.3), FM, "Cultura"   },
  { FMHZ(96.9),  FM, "Kiss FM"   },
  { FMHZ(99.1),  FM, "Mix"       },
  { AMHZ(1000),  AM, "Record"    },
};

static const PresetStation newcastle[] =
{
  { AMHZ(1233),  AM, "ABC Newc"  },
  { AMHZ(1512),  AM, "ABC RN"    },
  { AMHZ(1458),  AM, "ABC News"  },
  { FMHZ(106.1), FM, "Classic"   },
  { FMHZ(102.1), FM, "triple j"  },
  { AMHZ(1143),  AM, "2HD"       },
  { FMHZ(106.9), FM, "NXFM"      },
  { FMHZ(102.9), FM, "KOFM"      },
  { FMHZ(103.7), FM, "2NUR"      },
  { FMHZ(105.3), FM, "Hit 105.3" },
};

static const PresetStation wollongong[] =
{
  { FMHZ(97.3),  FM, "ABC Illaw" },
  { AMHZ(1431),  AM, "ABC RN"    },
  { FMHZ(98.1),  FM, "i98"       },
  { FMHZ(96.5),  FM, "Wave FM"   },
  { FMHZ(94.1),  FM, "VOX FM"    },
  { FMHZ(102.3), FM, "triple j"  },
  { FMHZ(95.7),  FM, "Classic"   },
};

// Utility and hobby frequencies for New South Wales listeners. SSB entries use the ALL band.
static const PresetStation nswUtility[] =
{
  { AMHZ(4426),  USB, "VMC Wx 4"  },   // BoM Charleville HF weather voice
  { AMHZ(8176),  USB, "VMC Wx 8"  },
  { AMHZ(12365), USB, "VMC Wx 12" },
  { AMHZ(5100),  USB, "VMC Fax 5" },   // BoM Charleville weather fax
  { AMHZ(11030), USB, "VMC Fax11" },
  { AMHZ(13920), USB, "VMC Fax13" },
  { AMHZ(2182),  USB, "MarineSOS"},   // Marine distress and calling
  { AMHZ(6676),  USB, "VOLMET AU" },   // Australian aviation weather
  { AMHZ(11387), USB, "VOLMET AU" },
  { AMHZ(10000), AM,  "WWVH 10"   },   // Time signals from Hawaii
  { AMHZ(15000), AM,  "WWVH 15"   },
  { AMHZ(27355), LSB, "CB 35 LSB" },   // Australian 27 MHz SSB calling channel
  { AMHZ(27055), AM,  "CB 8 Hwy"  },   // Highway channel
  { AMHZ(27125), AM,  "CB16 Call"},   // AM calling channel
  { AMHZ(14100), USB, "IBP 20m"   },   // International beacons
  { AMHZ(7074),  USB, "FT8 40m"   },
  { AMHZ(14074), USB, "FT8 20m"   },
  { AMHZ(3600),  LSB, "80m SSB"   },
  { AMHZ(7130),  LSB, "40m SSB"   },
};

// Region indices must match the regions table in Region.cpp
#define RG_WORLD 0
#define RG_AU 1
#define RG_NZ 2
#define RG_UK 3
#define RG_EU 4
#define RG_US 5
#define RG_CA 6
#define RG_JP 7
#define RG_IN 8
#define RG_ZA 9
#define RG_BR 10

const PresetCity presetCities[] =
{
  { "Sydney", RG_AU, sydney, ITEM_COUNT(sydney) },
  { "Melbourne", RG_AU, melbourne, ITEM_COUNT(melbourne) },
  { "Brisbane", RG_AU, brisbane, ITEM_COUNT(brisbane) },
  { "Perth", RG_AU, perth, ITEM_COUNT(perth) },
  { "Adelaide", RG_AU, adelaide, ITEM_COUNT(adelaide) },
  { "Canberra", RG_AU, canberra, ITEM_COUNT(canberra) },
  { "Hobart", RG_AU, hobart, ITEM_COUNT(hobart) },
  { "Darwin", RG_AU, darwin, ITEM_COUNT(darwin) },
  { "Newcastle",    RG_AU, newcastle,    ITEM_COUNT(newcastle)    },
  { "Wollongong",   RG_AU, wollongong,   ITEM_COUNT(wollongong)   },
  { "NSW Utility",  RG_AU, nswUtility,   ITEM_COUNT(nswUtility)   },
  { "Auckland",     RG_NZ, auckland,     ITEM_COUNT(auckland)     },
  { "London",       RG_UK, london,       ITEM_COUNT(london)       },
  { "Berlin",       RG_EU, berlin,       ITEM_COUNT(berlin)       },
  { "New York",     RG_US, newyork,      ITEM_COUNT(newyork)      },
  { "Los Angeles",  RG_US, losangeles,   ITEM_COUNT(losangeles)   },
  { "Toronto",      RG_CA, toronto,      ITEM_COUNT(toronto)      },
  { "Tokyo",        RG_JP, tokyo,        ITEM_COUNT(tokyo)        },
  { "Mumbai",       RG_IN, mumbai,       ITEM_COUNT(mumbai)       },
  { "Johannesburg", RG_ZA, johannesburg, ITEM_COUNT(johannesburg) },
  { "Sao Paulo",    RG_BR, saopaulo,     ITEM_COUNT(saopaulo)     },
};

uint8_t presetCityIdx = 0;

//
// Downloaded station lists. The file has one line per entry:
//   C,<city>,<region name>          starts a city list
//   S,<Hz>,<FM|AM|LSB|USB>,<name>   adds a station to the current city
// and begins with the line "# NOVAATS station lists 1".
//
#define STATIONS_PATH     "/stations.csv"
#define STATIONS_TEMP     "/stations.tmp"
#define STATIONS_URL      "https://raw.githubusercontent.com/arunktym/NOVAATS/main/stations/stations.csv"
#define STATIONS_HEADER   "# NOVAATS station lists 1"
#define STATIONS_MAX_SIZE (128 * 1024)
#define DL_MAX_CITIES     80
#define DL_MAX_STATIONS   2000

struct DlStation { uint32_t freq; uint8_t mode; char name[10]; };
struct DlCity { char name[16]; uint8_t region; uint16_t first; uint8_t count; };

static DlCity *dlCities = nullptr;
static DlStation *dlStations = nullptr;
static int dlCityCount = 0;

extern const uint8_t caBundleStart[] asm("_binary_x509_crt_bundle_start");
extern const uint8_t caBundleEnd[] asm("_binary_x509_crt_bundle_end");

// Split a line at commas, in place. Returns the number of fields.
static int splitFields(char *line, char **fields, int maxFields)
{
  int n = 0;
  fields[n++] = line;
  for(char *c = line ; *c && n < maxFields ; c++)
    if(*c == ',') { *c = '\0'; fields[n++] = c + 1; }
  return(n);
}

// Read a station list file into memory. Leaves the built-in lists in use on any error.
static bool presetsParse(const char *path)
{
  fs::File file = LittleFS.open(path, "r");
  if(!file) return(false);

  if(!dlCities) dlCities = static_cast<DlCity *>(ps_malloc(DL_MAX_CITIES * sizeof(DlCity)));
  if(!dlStations) dlStations = static_cast<DlStation *>(ps_malloc(DL_MAX_STATIONS * sizeof(DlStation)));
  if(!dlCities || !dlStations) { file.close(); return(false); }

  int cities = 0, stations = 0;
  bool header = false, valid = true;
  char line[96];
  while(valid && file.available())
  {
    size_t len = file.readBytesUntil('\n', line, sizeof(line) - 1);
    while(len && (line[len - 1] == '\r' || line[len - 1] == ' ')) len--;
    line[len] = '\0';
    if(!header) { header = true; valid = !strcmp(line, STATIONS_HEADER); continue; }
    if(!len || line[0] == '#') continue;

    char *f[4];
    int n = splitFields(line, f, 4);
    if(!strcmp(f[0], "C") && n >= 3 && cities < DL_MAX_CITIES)
    {
      DlCity &city = dlCities[cities++];
      strlcpy(city.name, f[1], sizeof(city.name));
      int region = regionFind(f[2]);
      city.region = region < 0? 255 : region;   // Unknown regions show under World only
      city.first = stations;
      city.count = 0;
    }
    else if(!strcmp(f[0], "S") && n >= 4 && cities && stations < DL_MAX_STATIONS && dlCities[cities - 1].count < 99)
    {
      DlStation &st = dlStations[stations];
      st.freq = strtoul(f[1], nullptr, 10);
      st.mode = !strcmp(f[2], "FM")? FM : !strcmp(f[2], "AM")? AM : !strcmp(f[2], "LSB")? LSB : !strcmp(f[2], "USB")? USB : 255;
      strlcpy(st.name, f[3], sizeof(st.name));
      if(st.mode == 255 || !st.freq) continue;   // Skip a line that is not understood
      stations++;
      dlCities[cities - 1].count++;
    }
  }
  file.close();

  if(!valid || !cities || !stations) return(false);
  dlCityCount = cities;
  return(true);
}

void presetsInit()
{
  dlCityCount = 0;
  if(LittleFS.exists(STATIONS_PATH)) presetsParse(STATIONS_PATH);
}

int presetsDownload()
{
  if(getWiFiStatus() < 2) return(-1);

  NetworkClientSecure client;
  client.setCACertBundle(caBundleStart, caBundleEnd - caBundleStart);
  client.setHandshakeTimeout(10);
  HTTPClient http;
  http.setConnectTimeout(8000);
  http.setTimeout(8000);
  http.setUserAgent(getUserAgent());
  if(!http.begin(client, STATIONS_URL)) return(-1);
  int code = http.GET();
  int size = http.getSize();
  bool ok = code == HTTP_CODE_OK && size <= STATIONS_MAX_SIZE;
  if(ok)
  {
    fs::File file = LittleFS.open(STATIONS_TEMP, "w");
    ok = file && http.writeToStream(&file) > 0;
    // A reply without a declared length is checked after it has arrived
    if(ok && file.size() > STATIONS_MAX_SIZE) ok = false;
    if(file) file.close();
  }
  http.end();

  // Check the new file before it replaces the old one
  const int previous = dlCityCount;
  if(ok && presetsParse(STATIONS_TEMP))
  {
    LittleFS.remove(STATIONS_PATH);
    LittleFS.rename(STATIONS_TEMP, STATIONS_PATH);
    return(dlCityCount);
  }
  LittleFS.remove(STATIONS_TEMP);
  dlCityCount = previous;
  if(previous) presetsParse(STATIONS_PATH);
  return(-1);
}

int getTotalPresetCities() { return(dlCityCount? dlCityCount : (int)ITEM_COUNT(presetCities)); }

const char *presetCityName(int cityIdx)
{
  if(cityIdx < 0 || cityIdx >= getTotalPresetCities()) return("");
  return(dlCityCount? dlCities[cityIdx].name : presetCities[cityIdx].name);
}

static uint8_t presetCityRegion(int cityIdx)
{
  return(dlCityCount? dlCities[cityIdx].region : presetCities[cityIdx].region);
}

int presetFind(const char *name)
{
  for(int i=0 ; i<getTotalPresetCities() ; i++)
    if(!strcmp(presetCityName(i), name)) return(i);
  return(-1);
}

static bool presetVisible(int i)
{
  return(regionIdx==0 || presetCityRegion(i)==regionIdx);
}

int presetVisibleCount()
{
  int n = 0;
  for(int i=0 ; i<getTotalPresetCities() ; i++) if(presetVisible(i)) n++;
  return(n);
}

int presetVisibleIndex(int n)
{
  for(int i=0 ; i<getTotalPresetCities() ; i++)
    if(presetVisible(i) && !n--) return(i);
  return(0);
}

// Find the first band whose default mode matches and which contains the frequency
static int presetFindBand(uint32_t freq, uint8_t mode)
{
  // SSB entries live on the wide ALL band so the mode can be set freely
  if(mode == LSB || mode == USB)
  {
    for(int i=0 ; i<getTotalBands() ; i++)
      if(!strcmp(bands[i].bandName, "ALL") && isFreqInBand(&bands[i], freq)) return(i);
    return(-1);
  }

  for(int i=0 ; i<getTotalBands() ; i++)
    if(bands[i].defaultMode==mode && isFreqInBand(&bands[i], freq)) return(i);

  return(-1);
}

int presetLoad(uint8_t cityIdx, bool append)
{
  if(cityIdx>=getTotalPresetCities()) return(0);

  int count = dlCityCount? dlCities[cityIdx].count : presetCities[cityIdx].count;
  int slot = 0;
  if(append)
    for(slot=getTotalMemories()-1 ; slot>=0 && !getMemory(slot).freq ; slot--);
  if(append) slot++;

  for(int i=0 ; i<count && slot<getTotalMemories() ; i++)
  {
    uint32_t freq;
    uint8_t mode;
    const char *name;
    if(dlCityCount)
    {
      const DlStation &st = dlStations[dlCities[cityIdx].first + i];
      freq = st.freq; mode = st.mode; name = st.name;
    }
    else
    {
      const PresetStation &st = presetCities[cityIdx].stations[i];
      freq = st.freq; mode = st.mode; name = st.name;
    }

    int band = presetFindBand(freq, mode);
    if(band<0) continue;

    Memory memory = {};
    memory.freq = freq;
    memory.band = band;
    memory.mode = mode;
    strncpy(memory.name, name, sizeof(memory.name) - 1);
    setMemory(slot++, memory);
  }

  prefsRequestSave(SAVE_MEMORIES, true);
  return(slot);
}
