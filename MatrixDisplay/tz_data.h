// Country -> clock rules, generated from the IANA time zone database, version 2026f.
//
// One line per country:   code|name|extra search words|region=rule|region=rule...
// Regions with identical clocks are merged. The rule is a POSIX TZ string: it holds
// the UTC offset and the daylight saving start/end dates, so the ESP works out the
// changeovers itself. If a government changes its rules, edit the line here.
//
// Served to the browser as /tz.js. Lives in flash, so it uses no RAM.
#pragma once
#include <pgmspace.h>

#define TZ_DATA_VERSION "2026f"

static const char TZ_JS[] PROGMEM = R"TZDATA(var TZ_DATA=`AF|Afghanistan||=<+0430>-4:30
AX|Åland Islands||=EET-2EEST,M3.5.0/3,M10.5.0/4
AL|Albania||=CET-1CEST,M3.5.0,M10.5.0/3
DZ|Algeria||=CET-1
AS|American Samoa||=SST11
AD|Andorra||=CET-1CEST,M3.5.0,M10.5.0/3
AO|Angola||=WAT-1
AI|Anguilla||=AST4
AQ|Antarctica||McMurdo, South Pole=NZST-12NZDT,M9.5.0,M4.1.0/3|Palmer, Rothera=<-03>3|Troll=<+00>0<+02>-2,M3.5.0/1,M10.5.0/3|Syowa=<+03>-3|Mawson, Vostok=<+05>-5|Davis=<+07>-7|Casey=<+08>-8|Dumont d’Urville=<+10>-10
AG|Antigua & Barbuda||=AST4
AR|Argentina||=<-03>3
AM|Armenia||=<+04>-4
AW|Aruba||=AST4
AU|Australia||NSW, Victoria, Tasmania, ACT=AEST-10AEDT,M10.1.0,M4.1.0/3|Queensland=AEST-10|South Australia, Broken Hill=ACST-9:30ACDT,M10.1.0,M4.1.0/3|Northern Territory=ACST-9:30|Western Australia=AWST-8|Eucla (WA/SA border)=<+0845>-8:45|Lord Howe Island=<+1030>-10:30<+11>-11,M10.1.0,M4.1.0
AT|Austria||=CET-1CEST,M3.5.0,M10.5.0/3
AZ|Azerbaijan||=<+04>-4
BS|Bahamas||=EST5EDT,M3.2.0,M11.1.0
BH|Bahrain||=<+03>-3
BD|Bangladesh||=<+06>-6
BB|Barbados||=AST4
BY|Belarus||=<+03>-3
BE|Belgium||=CET-1CEST,M3.5.0,M10.5.0/3
BZ|Belize||=CST6
BJ|Benin||=WAT-1
BM|Bermuda||=AST4ADT,M3.2.0,M11.1.0
BT|Bhutan||=<+06>-6
BO|Bolivia||=<-04>4
BA|Bosnia & Herzegovina||=CET-1CEST,M3.5.0,M10.5.0/3
BW|Botswana||=CAT-2
BR|Brazil||Brasília, São Paulo, Rio, East=<-03>3|Amazonas, Mato Grosso, Rondônia, Roraima=<-04>4|Acre, west Amazonas=<-05>5|Fernando de Noronha=<-02>2
IO|British Indian Ocean Territory||=<+06>-6
VG|British Virgin Islands||=AST4
BN|Brunei||=<+08>-8
BG|Bulgaria||=EET-2EEST,M3.5.0/3,M10.5.0/4
BF|Burkina Faso||=GMT0
BI|Burundi||=CAT-2
KH|Cambodia||=<+07>-7
CM|Cameroon||=WAT-1
CA|Canada||Eastern - Ontario, Quebec, east Nunavut=EST5EDT,M3.2.0,M11.1.0|Manitoba, NW Ontario (EST all year)=EST5|Alberta, Saskatchewan, NWT (CST all year)=CST6|British Columbia, Yukon (MST all year)=MST7|Atlantic - NS, NB, PEI, Labrador=AST4ADT,M3.2.0,M11.1.0|Newfoundland=NST3:30NDT,M3.2.0,M11.1.0|Quebec Lower North Shore (AST all year)=AST4|Central Nunavut=CST6CDT,M3.2.0,M11.1.0|West Nunavut=MST7MDT,M3.2.0,M11.1.0
CV|Cape Verde|Cabo Verde|=<-01>1
BQ|Caribbean Netherlands|Bonaire Saba|=AST4
KY|Cayman Islands||=EST5
CF|Central African Republic||=WAT-1
TD|Chad||=WAT-1
CL|Chile||Santiago, most of Chile=<-04>4<-03>,M9.1.6/24,M4.1.6/24|Aysén, Magallanes=<-03>3|Easter Island=<-06>6<-05>,M9.1.6/22,M4.1.6/22
CN|China||Beijing Time=CST-8|Xinjiang Time=<+06>-6
CX|Christmas Island||=<+07>-7
CC|Cocos (Keeling) Islands||=<+0630>-6:30
CO|Colombia||=<-05>5
KM|Comoros||=EAT-3
CD|Congo (Dem. Rep.)|DRC Democratic Republic|West - Kinshasa=WAT-1|East - Lubumbashi=CAT-2
CG|Congo (Republic)||=WAT-1
CK|Cook Islands||=<-10>10
CR|Costa Rica||=CST6
CI|Côte d’Ivoire|Ivory Coast|=GMT0
HR|Croatia||=CET-1CEST,M3.5.0,M10.5.0/3
CU|Cuba||=CST5CDT,M3.2.0/0,M11.1.0/1
CW|Curaçao||=AST4
CY|Cyprus||=EET-2EEST,M3.5.0/3,M10.5.0/4
CZ|Czech Republic|Czechia|=CET-1CEST,M3.5.0,M10.5.0/3
DK|Denmark||=CET-1CEST,M3.5.0,M10.5.0/3
DJ|Djibouti||=EAT-3
DM|Dominica||=AST4
DO|Dominican Republic||=AST4
TL|East Timor|Timor-Leste|=<+09>-9
EC|Ecuador||Mainland=<-05>5|Galápagos Islands=<-06>6
EG|Egypt||=EET-2EEST,M4.5.5/0,M10.5.4/24
SV|El Salvador||=CST6
GQ|Equatorial Guinea||=WAT-1
ER|Eritrea||=EAT-3
EE|Estonia||=EET-2EEST,M3.5.0/3,M10.5.0/4
SZ|Eswatini|Swaziland|=SAST-2
ET|Ethiopia||=EAT-3
FK|Falkland Islands||=<-03>3
FO|Faroe Islands||=WET0WEST,M3.5.0/1,M10.5.0
FJ|Fiji||=<+12>-12
FI|Finland||=EET-2EEST,M3.5.0/3,M10.5.0/4
FR|France||=CET-1CEST,M3.5.0,M10.5.0/3
GF|French Guiana||=<-03>3
PF|French Polynesia||Tahiti, Society Islands=<-10>10|Marquesas Islands=<-0930>9:30|Gambier Islands=<-09>9
TF|French Southern Territories||=<+05>-5
GA|Gabon||=WAT-1
GM|Gambia||=GMT0
GE|Georgia||=<+04>-4
DE|Germany||=CET-1CEST,M3.5.0,M10.5.0/3
GH|Ghana||=GMT0
GI|Gibraltar||=CET-1CEST,M3.5.0,M10.5.0/3
GR|Greece||=EET-2EEST,M3.5.0/3,M10.5.0/4
GL|Greenland||Nuuk, most of Greenland=<-02>2<-01>,M3.5.0/0,M10.5.0/0|Danmarkshavn=GMT0|Pituffik (Thule)=AST4ADT,M3.2.0,M11.1.0
GD|Grenada||=AST4
GP|Guadeloupe||=AST4
GU|Guam||=ChST-10
GT|Guatemala||=CST6
GG|Guernsey||=GMT0BST,M3.5.0/1,M10.5.0
GN|Guinea||=GMT0
GW|Guinea-Bissau||=GMT0
GY|Guyana||=<-04>4
HT|Haiti||=EST5EDT,M3.2.0,M11.1.0
HN|Honduras||=CST6
HK|Hong Kong||=HKT-8
HU|Hungary||=CET-1CEST,M3.5.0,M10.5.0/3
IS|Iceland||=GMT0
IN|India||=IST-5:30
ID|Indonesia||West - Java, Sumatra=WIB-7|Central - Bali, Sulawesi=WITA-8|East - Papua, Maluku=WIT-9
IR|Iran||=<+0330>-3:30
IQ|Iraq||=<+03>-3
IE|Ireland|Eire Republic of Ireland|=GMT0IST,M3.5.0/1,M10.5.0
IM|Isle of Man||=GMT0BST,M3.5.0/1,M10.5.0
IL|Israel||=IST-2IDT,M3.4.4/26,M10.5.0
IT|Italy||=CET-1CEST,M3.5.0,M10.5.0/3
JM|Jamaica||=EST5
JP|Japan||=JST-9
JE|Jersey||=GMT0BST,M3.5.0/1,M10.5.0
JO|Jordan||=<+03>-3
KZ|Kazakhstan||=<+05>-5
KE|Kenya||=EAT-3
KI|Kiribati||Gilbert Islands, Tarawa=<+12>-12|Phoenix Islands=<+13>-13|Line Islands, Kiritimati=<+14>-14
KW|Kuwait||=<+03>-3
KG|Kyrgyzstan||=<+06>-6
LA|Laos||=<+07>-7
LV|Latvia||=EET-2EEST,M3.5.0/3,M10.5.0/4
LB|Lebanon||=EET-2EEST,M3.5.0/0,M10.5.0/0
LS|Lesotho||=SAST-2
LR|Liberia||=GMT0
LY|Libya||=EET-2
LI|Liechtenstein||=CET-1CEST,M3.5.0,M10.5.0/3
LT|Lithuania||=EET-2EEST,M3.5.0/3,M10.5.0/4
LU|Luxembourg||=CET-1CEST,M3.5.0,M10.5.0/3
MO|Macau||=CST-8
MG|Madagascar||=EAT-3
MW|Malawi||=CAT-2
MY|Malaysia||=<+08>-8
MV|Maldives||=<+05>-5
ML|Mali||=GMT0
MT|Malta||=CET-1CEST,M3.5.0,M10.5.0/3
MH|Marshall Islands||=<+12>-12
MQ|Martinique||=AST4
MR|Mauritania||=GMT0
MU|Mauritius||=<+04>-4
YT|Mayotte||=EAT-3
MX|Mexico||Central - Mexico City, Monterrey, Mérida=CST6|Quintana Roo - Cancún=EST5|Sonora, Sinaloa, Baja California Sur=MST7|Baja California - Tijuana=PST8PDT,M3.2.0,M11.1.0|Ciudad Juárez=MST7MDT,M3.2.0,M11.1.0|US border - Matamoros, Ojinaga=CST6CDT,M3.2.0,M11.1.0
FM|Micronesia||Pohnpei, Kosrae=<+11>-11|Chuuk, Yap=<+10>-10
MD|Moldova||=EET-2EEST,M3.5.0/3,M10.5.0/4
MC|Monaco||=CET-1CEST,M3.5.0,M10.5.0/3
MN|Mongolia||Ulaanbaatar, most of Mongolia=<+08>-8|Hovd, Uvs, Bayan-Ölgii=<+07>-7
ME|Montenegro||=CET-1CEST,M3.5.0,M10.5.0/3
MS|Montserrat||=AST4
MA|Morocco||=<+00>0
MZ|Mozambique||=CAT-2
MM|Myanmar|Burma|=<+0630>-6:30
NA|Namibia||=CAT-2
NR|Nauru||=<+12>-12
NP|Nepal||=<+0545>-5:45
NL|Netherlands|Holland|=CET-1CEST,M3.5.0,M10.5.0/3
NC|New Caledonia||=<+11>-11
NZ|New Zealand||New Zealand mainland=NZST-12NZDT,M9.5.0,M4.1.0/3|Chatham Islands=<+1245>-12:45<+1345>,M9.5.0/2:45,M4.1.0/3:45
NI|Nicaragua||=CST6
NE|Niger||=WAT-1
NG|Nigeria||=WAT-1
NU|Niue||=<-11>11
NF|Norfolk Island||=<+11>-11<+12>,M10.1.0,M4.1.0/3
KP|North Korea|Korea DPRK|=KST-9
MK|North Macedonia||=CET-1CEST,M3.5.0,M10.5.0/3
MP|Northern Mariana Islands||=ChST-10
NO|Norway||=CET-1CEST,M3.5.0,M10.5.0/3
OM|Oman||=<+04>-4
PK|Pakistan||=PKT-5
PW|Palau||=<+09>-9
PS|Palestine||=EET-2EEST,M3.4.4/50,M10.4.4/50
PA|Panama||=EST5
PG|Papua New Guinea||Port Moresby, most of PNG=<+10>-10|Bougainville=<+11>-11
PY|Paraguay||=<-03>3
PE|Peru||=<-05>5
PH|Philippines||=PST-8
PN|Pitcairn||=<-08>8
PL|Poland||=CET-1CEST,M3.5.0,M10.5.0/3
PT|Portugal||Mainland, Madeira=WET0WEST,M3.5.0/1,M10.5.0|Azores=<-01>1<+00>,M3.5.0/0,M10.5.0/1
PR|Puerto Rico||=AST4
QA|Qatar||=<+03>-3
RE|Réunion||=<+04>-4
RO|Romania||=EET-2EEST,M3.5.0/3,M10.5.0/4
RU|Russia||Moscow, St Petersburg, Volgograd=MSK-3|Kaliningrad=EET-2|Samara, Saratov, Astrakhan=<+04>-4|Yekaterinburg, Urals=<+05>-5|Omsk=<+06>-6|Novosibirsk, Krasnoyarsk, Tomsk=<+07>-7|Irkutsk, Buryatia=<+08>-8|Yakutsk, Chita=<+09>-9|Vladivostok, Khabarovsk=<+10>-10|Magadan, Sakhalin=<+11>-11|Kamchatka, Chukotka=<+12>-12
RW|Rwanda||=CAT-2
WS|Samoa|Western Samoa|=<+13>-13
SM|San Marino||=CET-1CEST,M3.5.0,M10.5.0/3
ST|Sao Tome & Principe||=GMT0
SA|Saudi Arabia||=<+03>-3
SN|Senegal||=GMT0
RS|Serbia||=CET-1CEST,M3.5.0,M10.5.0/3
SC|Seychelles||=<+04>-4
SL|Sierra Leone||=GMT0
SG|Singapore||=<+08>-8
SK|Slovakia||=CET-1CEST,M3.5.0,M10.5.0/3
SI|Slovenia||=CET-1CEST,M3.5.0,M10.5.0/3
SB|Solomon Islands||=<+11>-11
SO|Somalia||=EAT-3
ZA|South Africa||=SAST-2
GS|South Georgia|Sandwich Islands|=<-02>2
KR|South Korea|Korea|=KST-9
SS|South Sudan||=CAT-2
ES|Spain||Mainland, Balearics, Ceuta, Melilla=CET-1CEST,M3.5.0,M10.5.0/3|Canary Islands=WET0WEST,M3.5.0/1,M10.5.0
LK|Sri Lanka||=<+0530>-5:30
BL|St Barthelemy||=AST4
SH|St Helena||=GMT0
KN|St Kitts & Nevis||=AST4
LC|St Lucia||=AST4
SX|St Maarten (Dutch)||=AST4
MF|St Martin (French)||=AST4
PM|St Pierre & Miquelon||=<-03>3<-02>,M3.2.0,M11.1.0
VC|St Vincent & the Grenadines||=AST4
SD|Sudan||=CAT-2
SR|Suriname||=<-03>3
SJ|Svalbard & Jan Mayen||=CET-1CEST,M3.5.0,M10.5.0/3
SE|Sweden||=CET-1CEST,M3.5.0,M10.5.0/3
CH|Switzerland||=CET-1CEST,M3.5.0,M10.5.0/3
SY|Syria||=<+03>-3
TW|Taiwan||=CST-8
TJ|Tajikistan||=<+05>-5
TZ|Tanzania||=EAT-3
TH|Thailand||=<+07>-7
TG|Togo||=GMT0
TK|Tokelau||=<+13>-13
TO|Tonga||=<+13>-13
TT|Trinidad & Tobago||=AST4
TN|Tunisia||=CET-1
TR|Turkey|Türkiye Turkiye|=<+03>-3
TM|Turkmenistan||=<+05>-5
TC|Turks & Caicos Islands||=EST5EDT,M3.2.0,M11.1.0
TV|Tuvalu||=<+12>-12
UG|Uganda||=EAT-3
UA|Ukraine||Kyiv, most of Ukraine=EET-2EEST,M3.5.0/3,M10.5.0/4|Simferopol=MSK-3
AE|United Arab Emirates|UAE Dubai|=<+04>-4
GB|United Kingdom|UK Great Britain England Scotland Wales Northern Ireland|=GMT0BST,M3.5.0/1,M10.5.0
US|United States|USA America|Eastern - New York, Miami, Detroit=EST5EDT,M3.2.0,M11.1.0|Central - Chicago, Dallas, Houston=CST6CDT,M3.2.0,M11.1.0|Mountain - Denver, Salt Lake City=MST7MDT,M3.2.0,M11.1.0|Arizona (no daylight saving)=MST7|Pacific - Los Angeles, Seattle=PST8PDT,M3.2.0,M11.1.0|Alaska=AKST9AKDT,M3.2.0,M11.1.0|Hawaii=HST10|Aleutian Islands (west)=HST10HDT,M3.2.0,M11.1.0
UY|Uruguay||=<-03>3
UM|US Minor Outlying Islands||Midway=SST11|Wake Island=<+12>-12
VI|US Virgin Islands||=AST4
UZ|Uzbekistan||=<+05>-5
VU|Vanuatu||=<+11>-11
VA|Vatican City|Holy See|=CET-1CEST,M3.5.0,M10.5.0/3
VE|Venezuela||=<-04>4
VN|Vietnam||=<+07>-7
WF|Wallis & Futuna||=<+12>-12
EH|Western Sahara||=<+00>0
YE|Yemen||=<+03>-3
ZM|Zambia||=CAT-2
ZW|Zimbabwe||=CAT-2
ZZ|UTC|GMT Universal|=UTC0`;
)TZDATA";
