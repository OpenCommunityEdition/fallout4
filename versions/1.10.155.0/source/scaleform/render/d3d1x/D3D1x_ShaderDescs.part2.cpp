#include "f4_common.h"
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1423410a0
// Scaleform::Render::D3D1x::ShaderDesc::GetShaderIndex   d3d1x_shaderdescs.cpp:125
namespace f4m_1423410b0 {
// Index into the glyph atlas records. Record zero is the fallback glyph.
int32_t D3D1x_ShaderDesc_GetShaderIndex(int32_t glyphCode)
{
    switch (glyphCode) {
    case 0x0001: return 1;
    case 0x0002: return 2;
    case 0x0003: return 3;
    case 0x0004: return 4;
    case 0x0005: return 5;
    case 0x0006: return 6;
    case 0x0009: return 7;
    case 0x000A: return 8;
    case 0x000B: return 9;
    case 0x000C: return 10;
    case 0x000D: return 11;
    case 0x000E: return 12;
    case 0x0011: return 13;
    case 0x0012: return 14;
    case 0x0013: return 15;
    case 0x0014: return 16;
    case 0x0015: return 17;
    case 0x0016: return 18;
    case 0x0019: return 19;
    case 0x001A: return 20;
    case 0x001B: return 21;
    case 0x001C: return 22;
    case 0x001D: return 23;
    case 0x001E: return 24;
    case 0x0021: return 25;
    case 0x0022: return 26;
    case 0x0023: return 27;
    case 0x0024: return 28;
    case 0x0025: return 29;
    case 0x0026: return 30;
    case 0x0029: return 31;
    case 0x002A: return 32;
    case 0x002B: return 33;
    case 0x002C: return 34;
    case 0x002D: return 35;
    case 0x002E: return 36;
    case 0x0031: return 37;
    case 0x0032: return 38;
    case 0x0033: return 39;
    case 0x0034: return 40;
    case 0x0035: return 41;
    case 0x0036: return 42;
    case 0x0039: return 43;
    case 0x003A: return 44;
    case 0x003B: return 45;
    case 0x003C: return 46;
    case 0x003D: return 47;
    case 0x003E: return 48;
    case 0x0041: return 49;
    case 0x0043: return 50;
    case 0x0045: return 51;
    case 0x0049: return 52;
    case 0x004B: return 53;
    case 0x004D: return 54;
    case 0x0051: return 55;
    case 0x0053: return 56;
    case 0x0055: return 57;
    case 0x0059: return 58;
    case 0x005B: return 59;
    case 0x005D: return 60;
    case 0x0061: return 61;
    case 0x0063: return 62;
    case 0x0065: return 63;
    case 0x0069: return 64;
    case 0x006B: return 65;
    case 0x006D: return 66;
    case 0x0071: return 67;
    case 0x0073: return 68;
    case 0x0075: return 69;
    case 0x0079: return 70;
    case 0x007B: return 71;
    case 0x007D: return 72;
    case 0x0081: return 73;
    case 0x0083: return 74;
    case 0x0085: return 75;
    case 0x0089: return 76;
    case 0x008B: return 77;
    case 0x008D: return 78;
    case 0x00A1: return 79;
    case 0x00A3: return 80;
    case 0x00A5: return 81;
    case 0x00A9: return 82;
    case 0x00AB: return 83;
    case 0x00AD: return 84;

    case 0x0101: return 85;
    case 0x0102: return 86;
    case 0x0103: return 87;
    case 0x0104: return 88;
    case 0x0105: return 89;
    case 0x0106: return 90;
    case 0x0109: return 91;
    case 0x010A: return 92;
    case 0x010B: return 93;
    case 0x010C: return 94;
    case 0x010D: return 95;
    case 0x010E: return 96;
    case 0x0121: return 97;
    case 0x0122: return 98;
    case 0x0123: return 99;
    case 0x0124: return 100;
    case 0x0125: return 101;
    case 0x0126: return 102;
    case 0x0129: return 103;
    case 0x012A: return 104;
    case 0x012B: return 105;
    case 0x012C: return 106;
    case 0x012D: return 107;
    case 0x012E: return 108;
    case 0x0141: return 109;
    case 0x0143: return 110;
    case 0x0145: return 111;
    case 0x0149: return 112;
    case 0x014B: return 113;
    case 0x014D: return 114;
    case 0x0161: return 115;
    case 0x0163: return 116;
    case 0x0165: return 117;
    case 0x0169: return 118;
    case 0x016B: return 119;
    case 0x016D: return 120;

    case 0x0201: return 121;
    case 0x0202: return 122;
    case 0x0203: return 123;
    case 0x0204: return 124;
    case 0x0205: return 125;
    case 0x0206: return 126;
    case 0x0209: return 127;
    case 0x020A: return 128;
    case 0x020B: return 129;
    case 0x020C: return 130;
    case 0x020D: return 131;
    case 0x020E: return 132;
    case 0x0211: return 133;
    case 0x0212: return 134;
    case 0x0213: return 135;
    case 0x0214: return 136;
    case 0x0215: return 137;
    case 0x0216: return 138;
    case 0x0219: return 139;
    case 0x021A: return 140;
    case 0x021B: return 141;
    case 0x021C: return 142;
    case 0x021D: return 143;
    case 0x021E: return 144;
    case 0x0221: return 145;
    case 0x0222: return 146;
    case 0x0223: return 147;
    case 0x0224: return 148;
    case 0x0225: return 149;
    case 0x0226: return 150;
    case 0x0229: return 151;
    case 0x022A: return 152;
    case 0x022B: return 153;
    case 0x022C: return 154;
    case 0x022D: return 155;
    case 0x022E: return 156;
    case 0x0231: return 157;
    case 0x0232: return 158;
    case 0x0233: return 159;
    case 0x0234: return 160;
    case 0x0235: return 161;
    case 0x0236: return 162;
    case 0x0239: return 163;
    case 0x023A: return 164;
    case 0x023B: return 165;
    case 0x023C: return 166;
    case 0x023D: return 167;
    case 0x023E: return 168;
    case 0x0241: return 169;
    case 0x0243: return 170;
    case 0x0245: return 171;
    case 0x0249: return 172;
    case 0x024B: return 173;
    case 0x024D: return 174;
    case 0x0251: return 175;
    case 0x0253: return 176;
    case 0x0255: return 177;
    case 0x0259: return 178;
    case 0x025B: return 179;
    case 0x025D: return 180;
    case 0x0261: return 181;
    case 0x0263: return 182;
    case 0x0265: return 183;
    case 0x0269: return 184;
    case 0x026B: return 185;
    case 0x026D: return 186;
    case 0x0271: return 187;
    case 0x0273: return 188;
    case 0x0275: return 189;
    case 0x0279: return 190;
    case 0x027B: return 191;
    case 0x027D: return 192;
    case 0x0281: return 193;
    case 0x0283: return 194;
    case 0x0285: return 195;
    case 0x0289: return 196;
    case 0x028B: return 197;
    case 0x028D: return 198;
    case 0x02A1: return 199;
    case 0x02A3: return 200;
    case 0x02A5: return 201;
    case 0x02A9: return 202;
    case 0x02AB: return 203;
    case 0x02AD: return 204;

    case 0x0301: return 205;
    case 0x0302: return 206;
    case 0x0303: return 207;
    case 0x0304: return 208;
    case 0x0305: return 209;
    case 0x0306: return 210;
    case 0x0309: return 211;
    case 0x030A: return 212;
    case 0x030B: return 213;
    case 0x030C: return 214;
    case 0x030D: return 215;
    case 0x030E: return 216;
    case 0x0321: return 217;
    case 0x0322: return 218;
    case 0x0323: return 219;
    case 0x0324: return 220;
    case 0x0325: return 221;
    case 0x0326: return 222;
    case 0x0329: return 223;
    case 0x032A: return 224;
    case 0x032B: return 225;
    case 0x032C: return 226;
    case 0x032D: return 227;
    case 0x032E: return 228;
    case 0x0341: return 229;
    case 0x0343: return 230;
    case 0x0345: return 231;
    case 0x0349: return 232;
    case 0x034B: return 233;
    case 0x034D: return 234;
    case 0x0361: return 235;
    case 0x0363: return 236;
    case 0x0365: return 237;
    case 0x0369: return 238;
    case 0x036B: return 239;
    case 0x036D: return 240;

    case 0x0401: return 241;
    case 0x0402: return 242;
    case 0x0403: return 243;
    case 0x0404: return 244;
    case 0x0405: return 245;
    case 0x0406: return 246;
    case 0x0409: return 247;
    case 0x040A: return 248;
    case 0x040B: return 249;
    case 0x040C: return 250;
    case 0x040D: return 251;
    case 0x040E: return 252;
    case 0x0411: return 253;
    case 0x0412: return 254;
    case 0x0413: return 255;
    case 0x0414: return 256;
    case 0x0415: return 257;
    case 0x0416: return 258;
    case 0x0419: return 259;
    case 0x041A: return 260;
    case 0x041B: return 261;
    case 0x041C: return 262;
    case 0x041D: return 263;
    case 0x041E: return 264;
    case 0x0421: return 265;
    case 0x0422: return 266;
    case 0x0423: return 267;
    case 0x0424: return 268;
    case 0x0425: return 269;
    case 0x0426: return 270;
    case 0x0429: return 271;
    case 0x042A: return 272;
    case 0x042B: return 273;
    case 0x042C: return 274;
    case 0x042D: return 275;
    case 0x042E: return 276;
    case 0x0431: return 277;
    case 0x0432: return 278;
    case 0x0433: return 279;
    case 0x0434: return 280;
    case 0x0435: return 281;
    case 0x0436: return 282;
    case 0x0439: return 283;
    case 0x043A: return 284;
    case 0x043B: return 285;
    case 0x043C: return 286;
    case 0x043D: return 287;
    case 0x043E: return 288;
    case 0x0441: return 289;
    case 0x0443: return 290;
    case 0x0445: return 291;
    case 0x0449: return 292;
    case 0x044B: return 293;
    case 0x044D: return 294;
    case 0x0451: return 295;
    case 0x0453: return 296;
    case 0x0455: return 297;
    case 0x0459: return 298;
    case 0x045B: return 299;
    case 0x045D: return 300;
    case 0x0461: return 301;
    case 0x0463: return 302;
    case 0x0465: return 303;
    case 0x0469: return 304;
    case 0x046B: return 305;
    case 0x046D: return 306;
    case 0x0471: return 307;
    case 0x0473: return 308;
    case 0x0475: return 309;
    case 0x0479: return 310;
    case 0x047B: return 311;
    case 0x047D: return 312;
    case 0x0481: return 313;
    case 0x0483: return 314;
    case 0x0485: return 315;
    case 0x0489: return 316;
    case 0x048B: return 317;
    case 0x048D: return 318;
    case 0x04A1: return 319;
    case 0x04A3: return 320;
    case 0x04A5: return 321;
    case 0x04A9: return 322;
    case 0x04AB: return 323;
    case 0x04AD: return 324;

    case 0x0501: return 325;
    case 0x0502: return 326;
    case 0x0503: return 327;
    case 0x0504: return 328;
    case 0x0505: return 329;
    case 0x0506: return 330;
    case 0x0509: return 331;
    case 0x050A: return 332;
    case 0x050B: return 333;
    case 0x050C: return 334;
    case 0x050D: return 335;
    case 0x050E: return 336;
    case 0x0521: return 337;
    case 0x0522: return 338;
    case 0x0523: return 339;
    case 0x0524: return 340;
    case 0x0525: return 341;
    case 0x0526: return 342;
    case 0x0529: return 343;
    case 0x052A: return 344;
    case 0x052B: return 345;
    case 0x052C: return 346;
    case 0x052D: return 347;
    case 0x052E: return 348;
    case 0x0541: return 349;
    case 0x0543: return 350;
    case 0x0545: return 351;
    case 0x0549: return 352;
    case 0x054B: return 353;
    case 0x054D: return 354;
    case 0x0561: return 355;
    case 0x0563: return 356;
    case 0x0565: return 357;
    case 0x0569: return 358;
    case 0x056B: return 359;
    case 0x056D: return 360;

    case 0x8001: return 361;
    case 0x8002: return 362;
    case 0x8003: return 363;
    case 0x8004: return 364;
    case 0x8005: return 365;
    case 0x8006: return 366;
    case 0x8009: return 367;
    case 0x800A: return 368;
    case 0x800B: return 369;
    case 0x800C: return 370;
    case 0x800D: return 371;
    case 0x800E: return 372;
    case 0x8011: return 373;
    case 0x8012: return 374;
    case 0x8013: return 375;
    case 0x8014: return 376;
    case 0x8015: return 377;
    case 0x8016: return 378;
    case 0x8019: return 379;
    case 0x801A: return 380;
    case 0x801B: return 381;
    case 0x801C: return 382;
    case 0x801D: return 383;
    case 0x801E: return 384;
    case 0x8021: return 385;
    case 0x8022: return 386;
    case 0x8023: return 387;
    case 0x8024: return 388;
    case 0x8025: return 389;
    case 0x8026: return 390;
    case 0x8029: return 391;
    case 0x802A: return 392;
    case 0x802B: return 393;
    case 0x802C: return 394;
    case 0x802D: return 395;
    case 0x802E: return 396;
    case 0x8031: return 397;
    case 0x8032: return 398;
    case 0x8033: return 399;
    case 0x8034: return 400;
    case 0x8035: return 401;
    case 0x8036: return 402;
    case 0x8039: return 403;
    case 0x803A: return 404;
    case 0x803B: return 405;
    case 0x803C: return 406;
    case 0x803D: return 407;
    case 0x803E: return 408;
    case 0x8041: return 409;
    case 0x8043: return 410;
    case 0x8045: return 411;
    case 0x8049: return 412;
    case 0x804B: return 413;
    case 0x804D: return 414;
    case 0x8051: return 415;
    case 0x8053: return 416;
    case 0x8055: return 417;
    case 0x8059: return 418;
    case 0x805B: return 419;
    case 0x805D: return 420;
    case 0x8061: return 421;
    case 0x8063: return 422;
    case 0x8065: return 423;
    case 0x8069: return 424;
    case 0x806B: return 425;
    case 0x806D: return 426;
    case 0x8071: return 427;
    case 0x8073: return 428;
    case 0x8075: return 429;
    case 0x8079: return 430;
    case 0x807B: return 431;
    case 0x807D: return 432;

    case 0x8101: return 433;
    case 0x8102: return 434;
    case 0x8103: return 435;
    case 0x8104: return 436;
    case 0x8105: return 437;
    case 0x8106: return 438;
    case 0x8109: return 439;
    case 0x810A: return 440;
    case 0x810B: return 441;
    case 0x810C: return 442;
    case 0x810D: return 443;
    case 0x810E: return 444;
    case 0x8121: return 445;
    case 0x8122: return 446;
    case 0x8123: return 447;
    case 0x8124: return 448;
    case 0x8125: return 449;
    case 0x8126: return 450;
    case 0x8129: return 451;
    case 0x812A: return 452;
    case 0x812B: return 453;
    case 0x812C: return 454;
    case 0x812D: return 455;
    case 0x812E: return 456;
    case 0x8141: return 457;
    case 0x8143: return 458;
    case 0x8145: return 459;
    case 0x8149: return 460;
    case 0x814B: return 461;
    case 0x814D: return 462;
    case 0x8161: return 463;
    case 0x8163: return 464;
    case 0x8165: return 465;
    case 0x8169: return 466;
    case 0x816B: return 467;
    case 0x816D: return 468;

    case 0x20000: return 469;
    case 0x20001: return 470;
    case 0x20002: return 471;
    case 0x20003: return 472;
    case 0x20004: return 473;
    case 0x20005: return 474;
    case 0x20008: return 475;
    case 0x20009: return 476;
    case 0x2000A: return 477;
    case 0x2000B: return 478;
    case 0x2000C: return 479;
    case 0x2000D: return 480;
    case 0x20040: return 481;
    case 0x20042: return 482;
    case 0x20044: return 483;
    case 0x20048: return 484;
    case 0x2004A: return 485;
    case 0x2004C: return 486;

    case 0x20800: return 487;
    case 0x20801: return 488;
    case 0x20802: return 489;
    case 0x20803: return 490;
    case 0x20804: return 491;
    case 0x20805: return 492;
    case 0x20808: return 493;
    case 0x20809: return 494;
    case 0x2080A: return 495;
    case 0x2080B: return 496;
    case 0x2080C: return 497;
    case 0x2080D: return 498;
    case 0x20840: return 499;
    case 0x20842: return 500;
    case 0x20844: return 501;
    case 0x20848: return 502;
    case 0x2084A: return 503;
    case 0x2084C: return 504;
    case 0x20880: return 505;
    case 0x20882: return 506;
    case 0x20884: return 507;
    case 0x20888: return 508;
    case 0x2088A: return 509;
    case 0x2088C: return 510;

    case 0x21000: return 511;
    case 0x21001: return 512;
    case 0x21002: return 513;
    case 0x21003: return 514;
    case 0x21004: return 515;
    case 0x21005: return 516;
    case 0x21008: return 517;
    case 0x21009: return 518;
    case 0x2100A: return 519;
    case 0x2100B: return 520;
    case 0x2100C: return 521;
    case 0x2100D: return 522;
    case 0x21010: return 523;
    case 0x21011: return 524;
    case 0x21012: return 525;
    case 0x21013: return 526;
    case 0x21014: return 527;
    case 0x21015: return 528;
    case 0x21018: return 529;
    case 0x21019: return 530;
    case 0x2101A: return 531;
    case 0x2101B: return 532;
    case 0x2101C: return 533;
    case 0x2101D: return 534;
    case 0x21040: return 535;
    case 0x21042: return 536;
    case 0x21044: return 537;
    case 0x21048: return 538;
    case 0x2104A: return 539;
    case 0x2104C: return 540;
    case 0x21050: return 541;
    case 0x21052: return 542;
    case 0x21054: return 543;
    case 0x21058: return 544;
    case 0x2105A: return 545;
    case 0x2105C: return 546;
    case 0x21080: return 547;
    case 0x21082: return 548;
    case 0x21084: return 549;
    case 0x21088: return 550;
    case 0x2108A: return 551;
    case 0x2108C: return 552;

    case 0x40000: return 553;
    case 0x40001: return 554;
    case 0x40002: return 555;
    case 0x40003: return 556;
    case 0x40004: return 557;
    case 0x40005: return 558;
    case 0x40008: return 559;
    case 0x40009: return 560;
    case 0x4000A: return 561;
    case 0x4000B: return 562;
    case 0x4000C: return 563;
    case 0x4000D: return 564;
    case 0x40010: return 565;
    case 0x40011: return 566;
    case 0x40012: return 567;
    case 0x40013: return 568;
    case 0x40014: return 569;
    case 0x40015: return 570;
    case 0x40018: return 571;
    case 0x40019: return 572;
    case 0x4001A: return 573;
    case 0x4001B: return 574;
    case 0x4001C: return 575;
    case 0x4001D: return 576;
    case 0x40020: return 577;
    case 0x40021: return 578;
    case 0x40022: return 579;
    case 0x40023: return 580;
    case 0x40024: return 581;
    case 0x40025: return 582;
    case 0x40028: return 583;
    case 0x40029: return 584;
    case 0x4002A: return 585;
    case 0x4002B: return 586;
    case 0x4002C: return 587;
    case 0x4002D: return 588;
    case 0x40030: return 589;
    case 0x40031: return 590;
    case 0x40032: return 591;
    case 0x40033: return 592;
    case 0x40034: return 593;
    case 0x40035: return 594;
    case 0x40038: return 595;
    case 0x40039: return 596;
    case 0x4003A: return 597;
    case 0x4003B: return 598;
    case 0x4003C: return 599;
    case 0x4003D: return 600;
    case 0x40080: return 601;
    case 0x40082: return 602;
    case 0x40084: return 603;
    case 0x40088: return 604;
    case 0x4008A: return 605;
    case 0x4008C: return 606;
    case 0x400A0: return 607;
    case 0x400A2: return 608;
    case 0x400A4: return 609;
    case 0x400A8: return 610;
    case 0x400AA: return 611;
    case 0x400AC: return 612;

    case 0x40100: return 613;
    case 0x40101: return 614;
    case 0x40102: return 615;
    case 0x40103: return 616;
    case 0x40104: return 617;
    case 0x40105: return 618;
    case 0x40108: return 619;
    case 0x40109: return 620;
    case 0x4010A: return 621;
    case 0x4010B: return 622;
    case 0x4010C: return 623;
    case 0x4010D: return 624;
    case 0x40120: return 625;
    case 0x40121: return 626;
    case 0x40122: return 627;
    case 0x40123: return 628;
    case 0x40124: return 629;
    case 0x40125: return 630;
    case 0x40128: return 631;
    case 0x40129: return 632;
    case 0x4012A: return 633;
    case 0x4012B: return 634;
    case 0x4012C: return 635;
    case 0x4012D: return 636;

    case 0x42000: return 637;
    case 0x42001: return 638;
    case 0x42002: return 639;
    case 0x42003: return 640;
    case 0x42004: return 641;
    case 0x42005: return 642;
    case 0x42008: return 643;
    case 0x42009: return 644;
    case 0x4200A: return 645;
    case 0x4200B: return 646;
    case 0x4200C: return 647;
    case 0x4200D: return 648;
    case 0x42010: return 649;
    case 0x42011: return 650;
    case 0x42012: return 651;
    case 0x42013: return 652;
    case 0x42014: return 653;
    case 0x42015: return 654;
    case 0x42018: return 655;
    case 0x42019: return 656;
    case 0x4201A: return 657;
    case 0x4201B: return 658;
    case 0x4201C: return 659;
    case 0x4201D: return 660;
    case 0x42020: return 661;
    case 0x42021: return 662;
    case 0x42022: return 663;
    case 0x42023: return 664;
    case 0x42024: return 665;
    case 0x42025: return 666;
    case 0x42028: return 667;
    case 0x42029: return 668;
    case 0x4202A: return 669;
    case 0x4202B: return 670;
    case 0x4202C: return 671;
    case 0x4202D: return 672;
    case 0x42030: return 673;
    case 0x42031: return 674;
    case 0x42032: return 675;
    case 0x42033: return 676;
    case 0x42034: return 677;
    case 0x42035: return 678;
    case 0x42038: return 679;
    case 0x42039: return 680;
    case 0x4203A: return 681;
    case 0x4203B: return 682;
    case 0x4203C: return 683;
    case 0x4203D: return 684;
    case 0x42040: return 685;
    case 0x42042: return 686;
    case 0x42044: return 687;
    case 0x42048: return 688;
    case 0x4204A: return 689;
    case 0x4204C: return 690;
    case 0x42050: return 691;
    case 0x42052: return 692;
    case 0x42054: return 693;
    case 0x42058: return 694;
    case 0x4205A: return 695;
    case 0x4205C: return 696;
    case 0x42060: return 697;
    case 0x42062: return 698;
    case 0x42064: return 699;
    case 0x42068: return 700;
    case 0x4206A: return 701;
    case 0x4206C: return 702;
    case 0x42070: return 703;
    case 0x42072: return 704;
    case 0x42074: return 705;
    case 0x42078: return 706;
    case 0x4207A: return 707;
    case 0x4207C: return 708;
    case 0x42080: return 709;
    case 0x42082: return 710;
    case 0x42084: return 711;
    case 0x42088: return 712;
    case 0x4208A: return 713;
    case 0x4208C: return 714;
    case 0x420A0: return 715;
    case 0x420A2: return 716;
    case 0x420A4: return 717;
    case 0x420A8: return 718;
    case 0x420AA: return 719;
    case 0x420AC: return 720;

    case 0x42100: return 721;
    case 0x42101: return 722;
    case 0x42102: return 723;
    case 0x42103: return 724;
    case 0x42104: return 725;
    case 0x42105: return 726;
    case 0x42108: return 727;
    case 0x42109: return 728;
    case 0x4210A: return 729;
    case 0x4210B: return 730;
    case 0x4210C: return 731;
    case 0x4210D: return 732;
    case 0x42120: return 733;
    case 0x42121: return 734;
    case 0x42122: return 735;
    case 0x42123: return 736;
    case 0x42124: return 737;
    case 0x42125: return 738;
    case 0x42128: return 739;
    case 0x42129: return 740;
    case 0x4212A: return 741;
    case 0x4212B: return 742;
    case 0x4212C: return 743;
    case 0x4212D: return 744;
    case 0x42140: return 745;
    case 0x42142: return 746;
    case 0x42144: return 747;
    case 0x42148: return 748;
    case 0x4214A: return 749;
    case 0x4214C: return 750;
    case 0x42160: return 751;
    case 0x42162: return 752;
    case 0x42164: return 753;
    case 0x42168: return 754;
    case 0x4216A: return 755;
    case 0x4216C: return 756;

    case 0x60000: return 757;
    case 0x60001: return 758;
    case 0x60020: return 759;
    case 0x60021: return 760;

    case 0x80000: return 761;
    case 0x80001: return 762;

    case 0x84000: return 763;
    case 0x84001: return 764;

    case 0xA0000: return 765;
    case 0xA0001: return 766;

    case 0xA0200: return 767;
    case 0xA0201: return 768;

    case 0xA4000: return 769;
    case 0xA4001: return 770;

    case 0xA8400: return 771;
    case 0xA8401: return 772;

    case 0xA8800: return 773;
    case 0xA8801: return 774;

    case 0xA9000: return 775;
    case 0xA9001: return 776;

    case 0xA9200: return 777;
    case 0xA9201: return 778;

    case 0xAA000: return 779;
    case 0xAA001: return 780;

    case 0xAA200: return 781;
    case 0xAA201: return 782;

    case 0xB0000: return 783;
    case 0xB0001: return 784;

    case 0xB0200: return 785;
    case 0xB0201: return 786;

    case 0xC0000: return 787;

    case 0xC0100: return 788;

    case 0xC8000: return 789;

    case 0xE0000: return 790;
    case 0xE0020: return 791;
    case 0xE0040: return 792;
    case 0xE0080: return 793;
    case 0xE00A0: return 794;
    case 0xE00C0: return 795;

    case 0x100000: return 796;

    case 0x120000: return 797;

    case 0x140000: return 798;

    case 0x160000: return 799;
    case 0x160001: return 800;
    case 0x160002: return 801;
    case 0x160004: return 802;
    case 0x160008: return 803;
    case 0x160010: return 804;
    default: return 0;
    }
}
}   // namespace f4m_1423410b0

// @f4 0x142343cc0
// Scaleform::Render::D3D1x::ShaderDesc::IsShaderVersionSupported   d3d1x_shaderdescs.cpp:81
namespace f4m_142343cd0 {
// Reasoned: whether a kind is one of 0-3.
bool D3D1x_ShaderDesc_IsShaderVersionSupported(int32_t kind)
{
    bool result = false;
    switch (kind)
    {
    case 0: result = true; break;
    case 1: result = true; break;
    case 2: result = true; break;
    case 3: result = true; break;
    }
    return result;
}
}   // namespace f4m_142343cd0

// @f4 0x142b24c00
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:1244
namespace f4m_142b24c10 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Render_Matrix3x4_Identity;

// Sets the global matrix to identity.
void init_Identity()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.entry[0][0] = 1.0f;
    Render_Matrix3x4_Identity.entry[1][1] = 1.0f;
    Render_Matrix3x4_Identity.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b24c10

// @f4 0x142b29ca0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dSolid''   d3d1x_shaderdescs.cpp:34782
namespace f4m_142b29cb0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dSolid_size;
extern uint32_t DAT_143886858;
extern uint64_t DAT_1438868b8;
extern uint64_t DAT_1438868c0;
extern uint64_t DAT_1438868c8;
extern uint64_t DAT_1438868d0;
extern uint64_t DAT_1438868d8;
extern uint64_t DAT_1438868e0;
extern uint64_t DAT_1438868e8;
extern uint64_t DAT_1438868f0;

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dSolid()
{
    DAT_143886858 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dSolid_size;
    DAT_1438868b8 = 0;
    DAT_1438868c0 = 0;
    DAT_1438868c8 = 0;
    DAT_1438868d0 = 0;
    DAT_1438868d8 = 0;
    DAT_1438868e0 = 0;
    DAT_1438868e8 = 0;
    DAT_1438868f0 = 0;
}
}   // namespace f4m_142b29cb0

// @f4 0x142b29cf0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dTexTG''   d3d1x_shaderdescs.cpp:33640
namespace f4m_142b29d00 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern int Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTG_size;
extern int DAT_1438836d8;
extern void* DAT_143883738;
extern void* DAT_143883740;
extern void* DAT_143883748;
extern void* DAT_143883750;
extern void* DAT_143883758;
extern void* DAT_143883760;
extern void* DAT_143883768;
extern void* DAT_143883770;

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dTexTG()
{
    DAT_1438836d8 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTG_size;
    DAT_143883738 = 0;
    DAT_143883740 = 0;
    DAT_143883748 = 0;
    DAT_143883750 = 0;
    DAT_143883758 = 0;
    DAT_143883760 = 0;
    DAT_143883768 = 0;
    DAT_143883770 = 0;
}
}   // namespace f4m_142b29d00

// @f4 0x142b29d40
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dTexTGCxform''   d3d1x_shaderdescs.cpp:33708
namespace f4m_142b29d50 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTGCxform_size;
extern int DAT_1438839d8;
extern void* DAT_143883a38;
extern void* DAT_143883a40;
extern void* DAT_143883a48;
extern void* DAT_143883a50;
extern void* DAT_143883a58;
extern void* DAT_143883a60;
extern void* DAT_143883a68;
extern void* DAT_143883a70;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dTexTGCxform()
{
    DAT_1438839d8 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTGCxform_size;
    DAT_143883a38 = 0;
    DAT_143883a40 = 0;
    DAT_143883a48 = 0;
    DAT_143883a50 = 0;
    DAT_143883a58 = 0;
    DAT_143883a60 = 0;
    DAT_143883a68 = 0;
    DAT_143883a70 = 0;
    return 0;
}
}   // namespace f4m_142b29d50

// @f4 0x142b29d90
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dTexTGCxformEAlpha''   d3d1x_shaderdescs.cpp:33725
namespace f4m_142b29da0 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTGCxformEAlpha_size;
extern int DAT_143883a98;
extern void* DAT_143883af8;
extern void* DAT_143883b00;
extern void* DAT_143883b08;
extern void* DAT_143883b10;
extern void* DAT_143883b18;
extern void* DAT_143883b20;
extern void* DAT_143883b28;
extern void* DAT_143883b30;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dTexTGCxformEAlpha()
{
    DAT_143883a98 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTGCxformEAlpha_size;
    DAT_143883af8 = 0;
    DAT_143883b00 = 0;
    DAT_143883b08 = 0;
    DAT_143883b10 = 0;
    DAT_143883b18 = 0;
    DAT_143883b20 = 0;
    DAT_143883b28 = 0;
    DAT_143883b30 = 0;
    return 0;
}
}   // namespace f4m_142b29da0

// @f4 0x142b29de0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dTexTGEAlpha''   d3d1x_shaderdescs.cpp:33674
namespace f4m_142b29df0 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTGEAlpha_size;
extern int DAT_143883858;
extern void* DAT_1438838b8;
extern void* DAT_1438838c0;
extern void* DAT_1438838c8;
extern void* DAT_1438838d0;
extern void* DAT_1438838d8;
extern void* DAT_1438838e0;
extern void* DAT_1438838e8;
extern void* DAT_1438838f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dTexTGEAlpha()
{
    DAT_143883858 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTGEAlpha_size;
    DAT_1438838b8 = 0;
    DAT_1438838c0 = 0;
    DAT_1438838c8 = 0;
    DAT_1438838d0 = 0;
    DAT_1438838d8 = 0;
    DAT_1438838e0 = 0;
    DAT_1438838e8 = 0;
    DAT_1438838f0 = 0;
    return 0;
}
}   // namespace f4m_142b29df0

// @f4 0x142b29e30
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dTexTGEAlphaTexDensity''   d3d1x_shaderdescs.cpp:33691
namespace f4m_142b29e40 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTGEAlpha_size;
extern int DAT_143883918;
extern void* DAT_143883978;
extern void* DAT_143883980;
extern void* DAT_143883988;
extern void* DAT_143883990;
extern void* DAT_143883998;
extern void* DAT_1438839a0;
extern void* DAT_1438839a8;
extern void* DAT_1438839b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dTexTGEAlphaTexDensity()
{
    DAT_143883918 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTGEAlpha_size;
    DAT_143883978 = 0;
    DAT_143883980 = 0;
    DAT_143883988 = 0;
    DAT_143883990 = 0;
    DAT_143883998 = 0;
    DAT_1438839a0 = 0;
    DAT_1438839a8 = 0;
    DAT_1438839b0 = 0;
    return 0;
}
}   // namespace f4m_142b29e40

// @f4 0x142b29e80
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dTexTGTexDensity''   d3d1x_shaderdescs.cpp:33657
namespace f4m_142b29e90 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTG_size;
extern int DAT_143883798;
extern void* DAT_1438837f8;
extern void* DAT_143883800;
extern void* DAT_143883808;
extern void* DAT_143883810;
extern void* DAT_143883818;
extern void* DAT_143883820;
extern void* DAT_143883828;
extern void* DAT_143883830;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dTexTGTexDensity()
{
    DAT_143883798 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTG_size;
    DAT_1438837f8 = 0;
    DAT_143883800 = 0;
    DAT_143883808 = 0;
    DAT_143883810 = 0;
    DAT_143883818 = 0;
    DAT_143883820 = 0;
    DAT_143883828 = 0;
    DAT_143883830 = 0;
    return 0;
}
}   // namespace f4m_142b29e90

// @f4 0x142b29ed0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dTexTGTexTG''   d3d1x_shaderdescs.cpp:33814
namespace f4m_142b29ee0 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTGTexTG_size;
extern int DAT_143883e58;
extern void* DAT_143883eb8;
extern void* DAT_143883ec0;
extern void* DAT_143883ec8;
extern void* DAT_143883ed0;
extern void* DAT_143883ed8;
extern void* DAT_143883ee0;
extern void* DAT_143883ee8;
extern void* DAT_143883ef0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dTexTGTexTG()
{
    DAT_143883e58 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTGTexTG_size;
    DAT_143883eb8 = 0;
    DAT_143883ec0 = 0;
    DAT_143883ec8 = 0;
    DAT_143883ed0 = 0;
    DAT_143883ed8 = 0;
    DAT_143883ee0 = 0;
    DAT_143883ee8 = 0;
    DAT_143883ef0 = 0;
    return 0;
}
}   // namespace f4m_142b29ee0

// @f4 0x142b29f20
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dTexTGTexTGCxform''   d3d1x_shaderdescs.cpp:33848
namespace f4m_142b29f30 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTGTexTGCxform_size;
extern int DAT_143883fd8;
extern void* DAT_143884038;
extern void* DAT_143884040;
extern void* DAT_143884048;
extern void* DAT_143884050;
extern void* DAT_143884058;
extern void* DAT_143884060;
extern void* DAT_143884068;
extern void* DAT_143884070;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dTexTGTexTGCxform()
{
    DAT_143883fd8 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTGTexTGCxform_size;
    DAT_143884038 = 0;
    DAT_143884040 = 0;
    DAT_143884048 = 0;
    DAT_143884050 = 0;
    DAT_143884058 = 0;
    DAT_143884060 = 0;
    DAT_143884068 = 0;
    DAT_143884070 = 0;
    return 0;
}
}   // namespace f4m_142b29f30

// @f4 0x142b29f70
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dTexTGTexTGTexDensity''   d3d1x_shaderdescs.cpp:33831
namespace f4m_142b29f80 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTGTexTG_size;
extern int DAT_143883f18;
extern void* DAT_143883f78;
extern void* DAT_143883f80;
extern void* DAT_143883f88;
extern void* DAT_143883f90;
extern void* DAT_143883f98;
extern void* DAT_143883fa0;
extern void* DAT_143883fa8;
extern void* DAT_143883fb0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dTexTGTexTGTexDensity()
{
    DAT_143883f18 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTGTexTG_size;
    DAT_143883f78 = 0;
    DAT_143883f80 = 0;
    DAT_143883f88 = 0;
    DAT_143883f90 = 0;
    DAT_143883f98 = 0;
    DAT_143883fa0 = 0;
    DAT_143883fa8 = 0;
    DAT_143883fb0 = 0;
    return 0;
}
}   // namespace f4m_142b29f80

// @f4 0x142b29fc0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dTexTGVertex''   d3d1x_shaderdescs.cpp:33865
namespace f4m_142b29fd0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTGVertex_size;
extern uint32_t DAT_143884098;
extern uint64_t DAT_143884118;
extern uint64_t DAT_143884120;
extern uint64_t DAT_143884128;
extern uint64_t DAT_143884130;

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dTexTGVertex()
{
    DAT_143884098 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTGVertex_size;
    DAT_143884118 = 0;
    DAT_143884120 = 0;
    DAT_143884128 = 0;
    DAT_143884130 = 0;
}
}   // namespace f4m_142b29fd0

// @f4 0x142b29ff0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dTexTGVertexCxform''   d3d1x_shaderdescs.cpp:33901
namespace f4m_142b2a000 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern int Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTGVertexCxform_size;
extern int DAT_143884218;
extern void* DAT_143884298;
extern void* DAT_1438842a0;
extern void* DAT_1438842a8;
extern void* DAT_1438842b0;

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dTexTGVertexCxform()
{
    DAT_143884218 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTGVertexCxform_size;
    DAT_143884298 = 0;
    DAT_1438842a0 = 0;
    DAT_1438842a8 = 0;
    DAT_1438842b0 = 0;
}
}   // namespace f4m_142b2a000

// @f4 0x142b2a020
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dTexTGVertexTexDensity''   d3d1x_shaderdescs.cpp:33883
namespace f4m_142b2a030 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTGVertex_size;
    extern uint32_t DAT_143884158;
    extern uint64_t DAT_1438841d8;
    extern uint64_t DAT_1438841e0;
    extern uint64_t DAT_1438841e8;
    extern uint64_t DAT_1438841f0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dTexTGVertexTexDensity()
{
    DAT_143884158 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTGVertex_size;
    DAT_1438841d8 = 0;
    DAT_1438841e0 = 0;
    DAT_1438841e8 = 0;
    DAT_1438841f0 = 0;
}
}   // namespace f4m_142b2a030

// @f4 0x142b2a050
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dTexUV''   d3d1x_shaderdescs.cpp:34837
namespace f4m_142b2a060 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexUV_size;
    extern uint32_t DAT_143886a98;
    extern uint64_t DAT_143886b18;
    extern uint64_t DAT_143886b20;
    extern uint64_t DAT_143886b28;
    extern uint64_t DAT_143886b30;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dTexUV()
{
    DAT_143886a98 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexUV_size;
    DAT_143886b18 = 0;
    DAT_143886b20 = 0;
    DAT_143886b28 = 0;
    DAT_143886b30 = 0;
}
}   // namespace f4m_142b2a060

// @f4 0x142b2a080
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dTexUVCxform''   d3d1x_shaderdescs.cpp:34873
namespace f4m_142b2a090 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexUVCxform_size;
    extern uint32_t DAT_143886c18;
    extern uint64_t DAT_143886c98;
    extern uint64_t DAT_143886ca0;
    extern uint64_t DAT_143886ca8;
    extern uint64_t DAT_143886cb0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dTexUVCxform()
{
    DAT_143886c18 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexUVCxform_size;
    DAT_143886c98 = 0;
    DAT_143886ca0 = 0;
    DAT_143886ca8 = 0;
    DAT_143886cb0 = 0;
}
}   // namespace f4m_142b2a090

// @f4 0x142b2a0b0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dTexUVTexDensity''   d3d1x_shaderdescs.cpp:34855
namespace f4m_142b2a0c0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexUV_size;
    extern uint32_t DAT_143886b58;
    extern uint64_t DAT_143886bd8;
    extern uint64_t DAT_143886be0;
    extern uint64_t DAT_143886be8;
    extern uint64_t DAT_143886bf0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dTexUVTexDensity()
{
    DAT_143886b58 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexUV_size;
    DAT_143886bd8 = 0;
    DAT_143886be0 = 0;
    DAT_143886be8 = 0;
    DAT_143886bf0 = 0;
}
}   // namespace f4m_142b2a0c0

// @f4 0x142b2a100
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dVertex''   d3d1x_shaderdescs.cpp:33742
namespace f4m_142b2a110 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dVertex_size;
    extern uint32_t DAT_143883b58;
    extern uint64_t DAT_143883bd8;
    extern uint64_t DAT_143883be0;
    extern uint64_t DAT_143883be8;
    extern uint64_t DAT_143883bf0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dVertex()
{
    DAT_143883b58 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dVertex_size;
    DAT_143883bd8 = 0;
    DAT_143883be0 = 0;
    DAT_143883be8 = 0;
    DAT_143883bf0 = 0;
}
}   // namespace f4m_142b2a110

// @f4 0x142b2a130
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dVertexCxform''   d3d1x_shaderdescs.cpp:33778
namespace f4m_142b2a140 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dVertexCxform_size;
    extern uint32_t DAT_143883cd8;
    extern uint64_t DAT_143883d58;
    extern uint64_t DAT_143883d60;
    extern uint64_t DAT_143883d68;
    extern uint64_t DAT_143883d70;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dVertexCxform()
{
    DAT_143883cd8 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dVertexCxform_size;
    DAT_143883d58 = 0;
    DAT_143883d60 = 0;
    DAT_143883d68 = 0;
    DAT_143883d70 = 0;
}
}   // namespace f4m_142b2a140

// @f4 0x142b2a160
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dVertexCxformEAlpha''   d3d1x_shaderdescs.cpp:33796
namespace f4m_142b2a170 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dVertexCxformEAlpha_size;
    extern uint32_t DAT_143883d98;
    extern uint64_t DAT_143883e18;
    extern uint64_t DAT_143883e20;
    extern uint64_t DAT_143883e28;
    extern uint64_t DAT_143883e30;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dVertexCxformEAlpha()
{
    DAT_143883d98 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dVertexCxformEAlpha_size;
    DAT_143883e18 = 0;
    DAT_143883e20 = 0;
    DAT_143883e28 = 0;
    DAT_143883e30 = 0;
}
}   // namespace f4m_142b2a170

// @f4 0x142b2a190
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dVertexEAlpha''   d3d1x_shaderdescs.cpp:33760
namespace f4m_142b2a1a0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dVertexEAlpha_size;
    extern uint32_t DAT_143883c18;
    extern uint64_t DAT_143883c98;
    extern uint64_t DAT_143883ca0;
    extern uint64_t DAT_143883ca8;
    extern uint64_t DAT_143883cb0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dVertexEAlpha()
{
    DAT_143883c18 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dVertexEAlpha_size;
    DAT_143883c98 = 0;
    DAT_143883ca0 = 0;
    DAT_143883ca8 = 0;
    DAT_143883cb0 = 0;
}
}   // namespace f4m_142b2a1a0

// @f4 0x142b2a1c0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dYUV''   d3d1x_shaderdescs.cpp:35397
namespace f4m_142b2a1d0 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTG_size;
extern int DAT_143888358;
extern void* DAT_1438883b8;
extern void* DAT_1438883c0;
extern void* DAT_1438883c8;
extern void* DAT_1438883d0;
extern void* DAT_1438883d8;
extern void* DAT_1438883e0;
extern void* DAT_1438883e8;
extern void* DAT_1438883f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dYUV()
{
    DAT_143888358 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTG_size;
    DAT_1438883b8 = 0;
    DAT_1438883c0 = 0;
    DAT_1438883c8 = 0;
    DAT_1438883d0 = 0;
    DAT_1438883d8 = 0;
    DAT_1438883e0 = 0;
    DAT_1438883e8 = 0;
    DAT_1438883f0 = 0;
    return 0;
}
}   // namespace f4m_142b2a1d0

// @f4 0x142b2a210
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dYUVCxform''   d3d1x_shaderdescs.cpp:35465
namespace f4m_142b2a220 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTGCxform_size;
extern int DAT_143888658;
extern void* DAT_1438886b8;
extern void* DAT_1438886c0;
extern void* DAT_1438886c8;
extern void* DAT_1438886d0;
extern void* DAT_1438886d8;
extern void* DAT_1438886e0;
extern void* DAT_1438886e8;
extern void* DAT_1438886f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dYUVCxform()
{
    DAT_143888658 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTGCxform_size;
    DAT_1438886b8 = 0;
    DAT_1438886c0 = 0;
    DAT_1438886c8 = 0;
    DAT_1438886d0 = 0;
    DAT_1438886d8 = 0;
    DAT_1438886e0 = 0;
    DAT_1438886e8 = 0;
    DAT_1438886f0 = 0;
    return 0;
}
}   // namespace f4m_142b2a220

// @f4 0x142b2a260
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dYUVCxformEAlpha''   d3d1x_shaderdescs.cpp:35482
namespace f4m_142b2a270 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTGCxformEAlpha_size;
extern int DAT_143888718;
extern void* DAT_143888778;
extern void* DAT_143888780;
extern void* DAT_143888788;
extern void* DAT_143888790;
extern void* DAT_143888798;
extern void* DAT_1438887a0;
extern void* DAT_1438887a8;
extern void* DAT_1438887b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dYUVCxformEAlpha()
{
    DAT_143888718 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTGCxformEAlpha_size;
    DAT_143888778 = 0;
    DAT_143888780 = 0;
    DAT_143888788 = 0;
    DAT_143888790 = 0;
    DAT_143888798 = 0;
    DAT_1438887a0 = 0;
    DAT_1438887a8 = 0;
    DAT_1438887b0 = 0;
    return 0;
}
}   // namespace f4m_142b2a270

// @f4 0x142b2a2b0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dYUVEAlpha''   d3d1x_shaderdescs.cpp:35431
namespace f4m_142b2a2c0 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTGEAlpha_size;
extern int DAT_1438884d8;
extern void* DAT_143888538;
extern void* DAT_143888540;
extern void* DAT_143888548;
extern void* DAT_143888550;
extern void* DAT_143888558;
extern void* DAT_143888560;
extern void* DAT_143888568;
extern void* DAT_143888570;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dYUVEAlpha()
{
    DAT_1438884d8 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTGEAlpha_size;
    DAT_143888538 = 0;
    DAT_143888540 = 0;
    DAT_143888548 = 0;
    DAT_143888550 = 0;
    DAT_143888558 = 0;
    DAT_143888560 = 0;
    DAT_143888568 = 0;
    DAT_143888570 = 0;
    return 0;
}
}   // namespace f4m_142b2a2c0

// @f4 0x142b2a300
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dYUVEAlphaTexDensity''   d3d1x_shaderdescs.cpp:35448
namespace f4m_142b2a310 {
extern "C" int Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTGEAlpha_size;
extern "C" int DAT_143888598;
extern "C" void *DAT_1438885f8;
extern "C" void *DAT_143888600;
extern "C" void *DAT_143888608;
extern "C" void *DAT_143888610;
extern "C" void *DAT_143888618;
extern "C" void *DAT_143888620;
extern "C" void *DAT_143888628;
extern "C" void *DAT_143888630;

// src: reasoned name - seeds one setting from its default and clears the eight following handles.
void ResetSettingsBlock()
{
    DAT_143888598 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTGEAlpha_size;

    DAT_1438885f8 = 0;
    DAT_143888600 = 0;
    DAT_143888608 = 0;
    DAT_143888610 = 0;
    DAT_143888618 = 0;
    DAT_143888620 = 0;
    DAT_143888628 = 0;
    DAT_143888630 = 0;
}
}   // namespace f4m_142b2a310

// @f4 0x142b2a350
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dYUVTexDensity''   d3d1x_shaderdescs.cpp:35414
namespace f4m_142b2a360 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTG_size;
extern int DAT_143888418;
extern void* DAT_143888478;
extern void* DAT_143888480;
extern void* DAT_143888488;
extern void* DAT_143888490;
extern void* DAT_143888498;
extern void* DAT_1438884a0;
extern void* DAT_1438884a8;
extern void* DAT_1438884b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchPosition3dYUVTexDensity()
{
    DAT_143888418 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchPosition3dTexTG_size;
    DAT_143888478 = 0;
    DAT_143888480 = 0;
    DAT_143888488 = 0;
    DAT_143888490 = 0;
    DAT_143888498 = 0;
    DAT_1438884a0 = 0;
    DAT_1438884a8 = 0;
    DAT_1438884b0 = 0;
    return 0;
}
}   // namespace f4m_142b2a360

// @f4 0x142b2a3a0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchSolid''   d3d1x_shaderdescs.cpp:34673
namespace f4m_142b2a3b0 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VBatchSolid_size;
extern int DAT_1438863d8;
extern void* DAT_143886438;
extern void* DAT_143886440;
extern void* DAT_143886448;
extern void* DAT_143886450;
extern void* DAT_143886458;
extern void* DAT_143886460;
extern void* DAT_143886468;
extern void* DAT_143886470;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchSolid()
{
    DAT_1438863d8 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchSolid_size;
    DAT_143886438 = 0;
    DAT_143886440 = 0;
    DAT_143886448 = 0;
    DAT_143886450 = 0;
    DAT_143886458 = 0;
    DAT_143886460 = 0;
    DAT_143886468 = 0;
    DAT_143886470 = 0;
    return 0;
}
}   // namespace f4m_142b2a3b0

// @f4 0x142b2a3f0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchTexTG''   d3d1x_shaderdescs.cpp:33361
namespace f4m_142b2a400 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTG_size;
extern int DAT_143882ad8;
extern void* DAT_143882b38;
extern void* DAT_143882b40;
extern void* DAT_143882b48;
extern void* DAT_143882b50;
extern void* DAT_143882b58;
extern void* DAT_143882b60;
extern void* DAT_143882b68;
extern void* DAT_143882b70;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchTexTG()
{
    DAT_143882ad8 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTG_size;
    DAT_143882b38 = 0;
    DAT_143882b40 = 0;
    DAT_143882b48 = 0;
    DAT_143882b50 = 0;
    DAT_143882b58 = 0;
    DAT_143882b60 = 0;
    DAT_143882b68 = 0;
    DAT_143882b70 = 0;
    return 0;
}
}   // namespace f4m_142b2a400

// @f4 0x142b2a440
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchTexTGCxform''   d3d1x_shaderdescs.cpp:33429
namespace f4m_142b2a450 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTGCxform_size;
extern int DAT_143882dd8;
extern void* DAT_143882e38;
extern void* DAT_143882e40;
extern void* DAT_143882e48;
extern void* DAT_143882e50;
extern void* DAT_143882e58;
extern void* DAT_143882e60;
extern void* DAT_143882e68;
extern void* DAT_143882e70;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchTexTGCxform()
{
    DAT_143882dd8 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTGCxform_size;
    DAT_143882e38 = 0;
    DAT_143882e40 = 0;
    DAT_143882e48 = 0;
    DAT_143882e50 = 0;
    DAT_143882e58 = 0;
    DAT_143882e60 = 0;
    DAT_143882e68 = 0;
    DAT_143882e70 = 0;
    return 0;
}
}   // namespace f4m_142b2a450

// @f4 0x142b2a490
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchTexTGCxformEAlpha''   d3d1x_shaderdescs.cpp:33446
namespace f4m_142b2a4a0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTGCxformEAlpha_size;
extern uint32_t       DAT_143882e98;
extern uint64_t       DAT_143882ef8[8];

// Static initialiser: copies the default value and clears eight slots.
void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchTexTGCxformEAlpha()
{
    DAT_143882e98 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTGCxformEAlpha_size;
    DAT_143882ef8[0] = 0;
    DAT_143882ef8[1] = 0;
    DAT_143882ef8[2] = 0;
    DAT_143882ef8[3] = 0;
    DAT_143882ef8[4] = 0;
    DAT_143882ef8[5] = 0;
    DAT_143882ef8[6] = 0;
    DAT_143882ef8[7] = 0;
}
}   // namespace f4m_142b2a4a0

// @f4 0x142b2a4e0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchTexTGEAlpha''   d3d1x_shaderdescs.cpp:33395
namespace f4m_142b2a4f0 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTGEAlpha_size;
extern int DAT_143882c58;
extern void* DAT_143882cb8;
extern void* DAT_143882cc0;
extern void* DAT_143882cc8;
extern void* DAT_143882cd0;
extern void* DAT_143882cd8;
extern void* DAT_143882ce0;
extern void* DAT_143882ce8;
extern void* DAT_143882cf0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchTexTGEAlpha()
{
    DAT_143882c58 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTGEAlpha_size;
    DAT_143882cb8 = 0;
    DAT_143882cc0 = 0;
    DAT_143882cc8 = 0;
    DAT_143882cd0 = 0;
    DAT_143882cd8 = 0;
    DAT_143882ce0 = 0;
    DAT_143882ce8 = 0;
    DAT_143882cf0 = 0;
    return 0;
}
}   // namespace f4m_142b2a4f0

// @f4 0x142b2a530
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchTexTGEAlphaTexDensity''   d3d1x_shaderdescs.cpp:33412
namespace f4m_142b2a540 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTGEAlpha_size;
extern int DAT_143882d18;
extern void* DAT_143882d78;
extern void* DAT_143882d80;
extern void* DAT_143882d88;
extern void* DAT_143882d90;
extern void* DAT_143882d98;
extern void* DAT_143882da0;
extern void* DAT_143882da8;
extern void* DAT_143882db0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchTexTGEAlphaTexDensity()
{
    DAT_143882d18 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTGEAlpha_size;
    DAT_143882d78 = 0;
    DAT_143882d80 = 0;
    DAT_143882d88 = 0;
    DAT_143882d90 = 0;
    DAT_143882d98 = 0;
    DAT_143882da0 = 0;
    DAT_143882da8 = 0;
    DAT_143882db0 = 0;
    return 0;
}
}   // namespace f4m_142b2a540

// @f4 0x142b2a580
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchTexTGTexDensity''   d3d1x_shaderdescs.cpp:33378
namespace f4m_142b2a590 {
// Dynamic initializer for a Scaleform shader descriptor: sets the binary
// size and clears the trailing attribute records. // src: PDB 1.10.155

extern const unsigned Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTG_size;
extern unsigned DAT_143882b98;
extern unsigned __int64 DAT_143882bf8;
extern unsigned __int64 DAT_143882c00;
extern unsigned __int64 DAT_143882c08;
extern unsigned __int64 DAT_143882c10;
extern unsigned __int64 DAT_143882c18;
extern unsigned __int64 DAT_143882c20;
extern unsigned __int64 DAT_143882c28;
extern unsigned __int64 DAT_143882c30;

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchTexTGTexDensity()
{
    DAT_143882b98 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTG_size;
    DAT_143882bf8 = 0;
    DAT_143882c00 = 0;
    DAT_143882c08 = 0;
    DAT_143882c10 = 0;
    DAT_143882c18 = 0;
    DAT_143882c20 = 0;
    DAT_143882c28 = 0;
    DAT_143882c30 = 0;
}
}   // namespace f4m_142b2a590

// @f4 0x142b2a5d0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchTexTGTexTG''   d3d1x_shaderdescs.cpp:33535
namespace f4m_142b2a5e0 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTGTexTG_size;
extern int DAT_143883258;
extern void* DAT_1438832b8;
extern void* DAT_1438832c0;
extern void* DAT_1438832c8;
extern void* DAT_1438832d0;
extern void* DAT_1438832d8;
extern void* DAT_1438832e0;
extern void* DAT_1438832e8;
extern void* DAT_1438832f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchTexTGTexTG()
{
    DAT_143883258 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTGTexTG_size;
    DAT_1438832b8 = 0;
    DAT_1438832c0 = 0;
    DAT_1438832c8 = 0;
    DAT_1438832d0 = 0;
    DAT_1438832d8 = 0;
    DAT_1438832e0 = 0;
    DAT_1438832e8 = 0;
    DAT_1438832f0 = 0;
    return 0;
}
}   // namespace f4m_142b2a5e0

// @f4 0x142b2a620
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchTexTGTexTGCxform''   d3d1x_shaderdescs.cpp:33569
namespace f4m_142b2a630 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTGTexTGCxform_size;
extern int DAT_1438833d8;
extern void* DAT_143883438;
extern void* DAT_143883440;
extern void* DAT_143883448;
extern void* DAT_143883450;
extern void* DAT_143883458;
extern void* DAT_143883460;
extern void* DAT_143883468;
extern void* DAT_143883470;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchTexTGTexTGCxform()
{
    DAT_1438833d8 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTGTexTGCxform_size;
    DAT_143883438 = 0;
    DAT_143883440 = 0;
    DAT_143883448 = 0;
    DAT_143883450 = 0;
    DAT_143883458 = 0;
    DAT_143883460 = 0;
    DAT_143883468 = 0;
    DAT_143883470 = 0;
    return 0;
}
}   // namespace f4m_142b2a630

// @f4 0x142b2a670
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchTexTGTexTGTexDensity''   d3d1x_shaderdescs.cpp:33552
namespace f4m_142b2a680 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTGTexTG_size;
extern int DAT_143883318;
extern void* DAT_143883378;
extern void* DAT_143883380;
extern void* DAT_143883388;
extern void* DAT_143883390;
extern void* DAT_143883398;
extern void* DAT_1438833a0;
extern void* DAT_1438833a8;
extern void* DAT_1438833b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchTexTGTexTGTexDensity()
{
    DAT_143883318 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTGTexTG_size;
    DAT_143883378 = 0;
    DAT_143883380 = 0;
    DAT_143883388 = 0;
    DAT_143883390 = 0;
    DAT_143883398 = 0;
    DAT_1438833a0 = 0;
    DAT_1438833a8 = 0;
    DAT_1438833b0 = 0;
    return 0;
}
}   // namespace f4m_142b2a680

// @f4 0x142b2a6c0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchTexTGVertex''   d3d1x_shaderdescs.cpp:33586
namespace f4m_142b2a6d0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTGVertex_size;
    extern uint32_t DAT_143883498;
    extern uint64_t DAT_143883518;
    extern uint64_t DAT_143883520;
    extern uint64_t DAT_143883528;
    extern uint64_t DAT_143883530;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchTexTGVertex()
{
    DAT_143883498 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTGVertex_size;
    DAT_143883518 = 0;
    DAT_143883520 = 0;
    DAT_143883528 = 0;
    DAT_143883530 = 0;
}
}   // namespace f4m_142b2a6d0

// @f4 0x142b2a6f0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchTexTGVertexCxform''   d3d1x_shaderdescs.cpp:33622
namespace f4m_142b2a700 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTGVertexCxform_size;
    extern uint32_t DAT_143883618;
    extern uint64_t DAT_143883698;
    extern uint64_t DAT_1438836a0;
    extern uint64_t DAT_1438836a8;
    extern uint64_t DAT_1438836b0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchTexTGVertexCxform()
{
    DAT_143883618 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTGVertexCxform_size;
    DAT_143883698 = 0;
    DAT_1438836a0 = 0;
    DAT_1438836a8 = 0;
    DAT_1438836b0 = 0;
}
}   // namespace f4m_142b2a700

// @f4 0x142b2a720
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchTexTGVertexTexDensity''   d3d1x_shaderdescs.cpp:33604
namespace f4m_142b2a730 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTGVertex_size;
    extern uint32_t DAT_143883558;
    extern uint64_t DAT_1438835d8;
    extern uint64_t DAT_1438835e0;
    extern uint64_t DAT_1438835e8;
    extern uint64_t DAT_1438835f0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchTexTGVertexTexDensity()
{
    DAT_143883558 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTGVertex_size;
    DAT_1438835d8 = 0;
    DAT_1438835e0 = 0;
    DAT_1438835e8 = 0;
    DAT_1438835f0 = 0;
}
}   // namespace f4m_142b2a730

// @f4 0x142b2a750
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchTexUV''   d3d1x_shaderdescs.cpp:34728
namespace f4m_142b2a760 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexUV_size;
    extern uint32_t DAT_143886618;
    extern uint64_t DAT_143886698;
    extern uint64_t DAT_1438866a0;
    extern uint64_t DAT_1438866a8;
    extern uint64_t DAT_1438866b0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchTexUV()
{
    DAT_143886618 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexUV_size;
    DAT_143886698 = 0;
    DAT_1438866a0 = 0;
    DAT_1438866a8 = 0;
    DAT_1438866b0 = 0;
}
}   // namespace f4m_142b2a760

// @f4 0x142b2a780
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchTexUVCxform''   d3d1x_shaderdescs.cpp:34764
namespace f4m_142b2a790 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexUVCxform_size;
    extern uint32_t DAT_143886798;
    extern uint64_t DAT_143886818;
    extern uint64_t DAT_143886820;
    extern uint64_t DAT_143886828;
    extern uint64_t DAT_143886830;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchTexUVCxform()
{
    DAT_143886798 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexUVCxform_size;
    DAT_143886818 = 0;
    DAT_143886820 = 0;
    DAT_143886828 = 0;
    DAT_143886830 = 0;
}
}   // namespace f4m_142b2a790

// @f4 0x142b2a7b0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchTexUVTexDensity''   d3d1x_shaderdescs.cpp:34746
namespace f4m_142b2a7c0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexUV_size;
    extern uint32_t DAT_1438866d8;
    extern uint64_t DAT_143886758;
    extern uint64_t DAT_143886760;
    extern uint64_t DAT_143886768;
    extern uint64_t DAT_143886770;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchTexUVTexDensity()
{
    DAT_1438866d8 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexUV_size;
    DAT_143886758 = 0;
    DAT_143886760 = 0;
    DAT_143886768 = 0;
    DAT_143886770 = 0;
}
}   // namespace f4m_142b2a7c0

// @f4 0x142b2a800
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchVertex''   d3d1x_shaderdescs.cpp:33463
namespace f4m_142b2a810 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VBatchVertex_size;
    extern uint32_t DAT_143882f58;
    extern uint64_t DAT_143882fd8;
    extern uint64_t DAT_143882fe0;
    extern uint64_t DAT_143882fe8;
    extern uint64_t DAT_143882ff0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchVertex()
{
    DAT_143882f58 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchVertex_size;
    DAT_143882fd8 = 0;
    DAT_143882fe0 = 0;
    DAT_143882fe8 = 0;
    DAT_143882ff0 = 0;
}
}   // namespace f4m_142b2a810

// @f4 0x142b2a830
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchVertexCxform''   d3d1x_shaderdescs.cpp:33499
namespace f4m_142b2a840 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VBatchVertexCxform_size;
    extern uint32_t DAT_1438830d8;
    extern uint64_t DAT_143883158;
    extern uint64_t DAT_143883160;
    extern uint64_t DAT_143883168;
    extern uint64_t DAT_143883170;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchVertexCxform()
{
    DAT_1438830d8 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchVertexCxform_size;
    DAT_143883158 = 0;
    DAT_143883160 = 0;
    DAT_143883168 = 0;
    DAT_143883170 = 0;
}
}   // namespace f4m_142b2a840

// @f4 0x142b2a860
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchVertexCxformEAlpha''   d3d1x_shaderdescs.cpp:33517
namespace f4m_142b2a870 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VBatchVertexCxformEAlpha_size;
    extern uint32_t DAT_143883198;
    extern uint64_t DAT_143883218;
    extern uint64_t DAT_143883220;
    extern uint64_t DAT_143883228;
    extern uint64_t DAT_143883230;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchVertexCxformEAlpha()
{
    DAT_143883198 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchVertexCxformEAlpha_size;
    DAT_143883218 = 0;
    DAT_143883220 = 0;
    DAT_143883228 = 0;
    DAT_143883230 = 0;
}
}   // namespace f4m_142b2a870

// @f4 0x142b2a890
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchVertexEAlpha''   d3d1x_shaderdescs.cpp:33481
namespace f4m_142b2a8a0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VBatchVertexEAlpha_size;
    extern uint32_t DAT_143883018;
    extern uint64_t DAT_143883098;
    extern uint64_t DAT_1438830a0;
    extern uint64_t DAT_1438830a8;
    extern uint64_t DAT_1438830b0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchVertexEAlpha()
{
    DAT_143883018 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchVertexEAlpha_size;
    DAT_143883098 = 0;
    DAT_1438830a0 = 0;
    DAT_1438830a8 = 0;
    DAT_1438830b0 = 0;
}
}   // namespace f4m_142b2a8a0

// @f4 0x142b2a8c0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchYUV''   d3d1x_shaderdescs.cpp:35295
namespace f4m_142b2a8d0 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTG_size;
extern int DAT_143887ed8;
extern void* DAT_143887f38;
extern void* DAT_143887f40;
extern void* DAT_143887f48;
extern void* DAT_143887f50;
extern void* DAT_143887f58;
extern void* DAT_143887f60;
extern void* DAT_143887f68;
extern void* DAT_143887f70;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchYUV()
{
    DAT_143887ed8 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTG_size;
    DAT_143887f38 = 0;
    DAT_143887f40 = 0;
    DAT_143887f48 = 0;
    DAT_143887f50 = 0;
    DAT_143887f58 = 0;
    DAT_143887f60 = 0;
    DAT_143887f68 = 0;
    DAT_143887f70 = 0;
    return 0;
}
}   // namespace f4m_142b2a8d0

// @f4 0x142b2a910
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchYUVCxform''   d3d1x_shaderdescs.cpp:35363
namespace f4m_142b2a920 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTGCxform_size;
extern int DAT_1438881d8;
extern void* DAT_143888238;
extern void* DAT_143888240;
extern void* DAT_143888248;
extern void* DAT_143888250;
extern void* DAT_143888258;
extern void* DAT_143888260;
extern void* DAT_143888268;
extern void* DAT_143888270;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchYUVCxform()
{
    DAT_1438881d8 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTGCxform_size;
    DAT_143888238 = 0;
    DAT_143888240 = 0;
    DAT_143888248 = 0;
    DAT_143888250 = 0;
    DAT_143888258 = 0;
    DAT_143888260 = 0;
    DAT_143888268 = 0;
    DAT_143888270 = 0;
    return 0;
}
}   // namespace f4m_142b2a920

// @f4 0x142b2a960
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchYUVCxformEAlpha''   d3d1x_shaderdescs.cpp:35380
namespace f4m_142b2a970 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTGCxformEAlpha_size;
extern int DAT_143888298;
extern void* DAT_1438882f8;
extern void* DAT_143888300;
extern void* DAT_143888308;
extern void* DAT_143888310;
extern void* DAT_143888318;
extern void* DAT_143888320;
extern void* DAT_143888328;
extern void* DAT_143888330;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchYUVCxformEAlpha()
{
    DAT_143888298 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTGCxformEAlpha_size;
    DAT_1438882f8 = 0;
    DAT_143888300 = 0;
    DAT_143888308 = 0;
    DAT_143888310 = 0;
    DAT_143888318 = 0;
    DAT_143888320 = 0;
    DAT_143888328 = 0;
    DAT_143888330 = 0;
    return 0;
}
}   // namespace f4m_142b2a970

// @f4 0x142b2a9b0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchYUVEAlpha''   d3d1x_shaderdescs.cpp:35329
namespace f4m_142b2a9c0 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTGEAlpha_size;
extern int DAT_143888058;
extern void* DAT_1438880b8;
extern void* DAT_1438880c0;
extern void* DAT_1438880c8;
extern void* DAT_1438880d0;
extern void* DAT_1438880d8;
extern void* DAT_1438880e0;
extern void* DAT_1438880e8;
extern void* DAT_1438880f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchYUVEAlpha()
{
    DAT_143888058 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTGEAlpha_size;
    DAT_1438880b8 = 0;
    DAT_1438880c0 = 0;
    DAT_1438880c8 = 0;
    DAT_1438880d0 = 0;
    DAT_1438880d8 = 0;
    DAT_1438880e0 = 0;
    DAT_1438880e8 = 0;
    DAT_1438880f0 = 0;
    return 0;
}
}   // namespace f4m_142b2a9c0

// @f4 0x142b2aa00
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchYUVEAlphaTexDensity''   d3d1x_shaderdescs.cpp:35346
namespace f4m_142b2aa10 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTGEAlpha_size;
extern int DAT_143888118;
extern void* DAT_143888178;
extern void* DAT_143888180;
extern void* DAT_143888188;
extern void* DAT_143888190;
extern void* DAT_143888198;
extern void* DAT_1438881a0;
extern void* DAT_1438881a8;
extern void* DAT_1438881b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchYUVEAlphaTexDensity()
{
    DAT_143888118 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTGEAlpha_size;
    DAT_143888178 = 0;
    DAT_143888180 = 0;
    DAT_143888188 = 0;
    DAT_143888190 = 0;
    DAT_143888198 = 0;
    DAT_1438881a0 = 0;
    DAT_1438881a8 = 0;
    DAT_1438881b0 = 0;
    return 0;
}
}   // namespace f4m_142b2aa10

// @f4 0x142b2aa50
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBatchYUVTexDensity''   d3d1x_shaderdescs.cpp:35312
namespace f4m_142b2aa60 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTG_size;
extern int DAT_143887f98;
extern void* DAT_143887ff8;
extern void* DAT_143888000;
extern void* DAT_143888008;
extern void* DAT_143888010;
extern void* DAT_143888018;
extern void* DAT_143888020;
extern void* DAT_143888028;
extern void* DAT_143888030;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBatchYUVTexDensity()
{
    DAT_143887f98 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTG_size;
    DAT_143887ff8 = 0;
    DAT_143888000 = 0;
    DAT_143888008 = 0;
    DAT_143888010 = 0;
    DAT_143888018 = 0;
    DAT_143888020 = 0;
    DAT_143888028 = 0;
    DAT_143888030 = 0;
    return 0;
}
}   // namespace f4m_142b2aa60

// @f4 0x142b2aaa0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VBox1Blur''   d3d1x_shaderdescs.cpp:35697
namespace f4m_142b2aab0 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTGCxform_size;
extern int DAT_1438890d8;
extern void* DAT_143889138;
extern void* DAT_143889140;
extern void* DAT_143889148;
extern void* DAT_143889150;
extern void* DAT_143889158;
extern void* DAT_143889160;
extern void* DAT_143889168;
extern void* DAT_143889170;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VBox1Blur()
{
    DAT_1438890d8 = Render_D3D1x_pBinary_D3D1xFL10X_VBatchTexTGCxform_size;
    DAT_143889138 = 0;
    DAT_143889140 = 0;
    DAT_143889148 = 0;
    DAT_143889150 = 0;
    DAT_143889158 = 0;
    DAT_143889160 = 0;
    DAT_143889168 = 0;
    DAT_143889170 = 0;
    return 0;
}
}   // namespace f4m_142b2aab0

// @f4 0x142b2aaf0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VDrawableCopyPixels''   d3d1x_shaderdescs.cpp:35714
namespace f4m_142b2ab00 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VDrawableCopyPixels_size;
extern int DAT_143889198;
extern void* DAT_1438891f8;
extern void* DAT_143889200;
extern void* DAT_143889208;
extern void* DAT_143889210;
extern void* DAT_143889218;
extern void* DAT_143889220;
extern void* DAT_143889228;
extern void* DAT_143889230;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VDrawableCopyPixels()
{
    DAT_143889198 = Render_D3D1x_pBinary_D3D1xFL10X_VDrawableCopyPixels_size;
    DAT_1438891f8 = 0;
    DAT_143889200 = 0;
    DAT_143889208 = 0;
    DAT_143889210 = 0;
    DAT_143889218 = 0;
    DAT_143889220 = 0;
    DAT_143889228 = 0;
    DAT_143889230 = 0;
    return 0;
}
}   // namespace f4m_142b2ab00

// @f4 0x142b2ab40
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VDrawableCopyPixelsAlpha''   d3d1x_shaderdescs.cpp:35731
namespace f4m_142b2ab50 {
extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VDrawableCopyPixelsAlpha_size;
extern uint32_t DAT_143889258;
extern uint64_t DAT_1438892b8;
extern uint64_t DAT_1438892c0;
extern uint64_t DAT_1438892c8;
extern uint64_t DAT_1438892d0;
extern uint64_t DAT_1438892d8;
extern uint64_t DAT_1438892e0;
extern uint64_t DAT_1438892e8;
extern uint64_t DAT_1438892f0;

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VDrawableCopyPixelsAlpha()
{
    DAT_143889258 = Render_D3D1x_pBinary_D3D1xFL10X_VDrawableCopyPixelsAlpha_size;
    DAT_1438892b8 = 0;
    DAT_1438892c0 = 0;
    DAT_1438892c8 = 0;
    DAT_1438892d0 = 0;
    DAT_1438892d8 = 0;
    DAT_1438892e0 = 0;
    DAT_1438892e8 = 0;
    DAT_1438892f0 = 0;
}
}   // namespace f4m_142b2ab50

// @f4 0x142b2ab90
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dSolid''   d3d1x_shaderdescs.cpp:34994
namespace f4m_142b2aba0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern int Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dSolid_size;
extern int DAT_143887158;
extern unsigned char DAT_143887198[];

void* memset(void* destination, int value, uint64_t count);

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dSolid()
{
    DAT_143887158 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dSolid_size;
    memset(DAT_143887198, 0, 0x60);
}
}   // namespace f4m_142b2aba0

// @f4 0x142b2abb0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dTexTG''   d3d1x_shaderdescs.cpp:34193
namespace f4m_142b2abc0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTG_size;
extern uint32_t DAT_143884ed8;
extern char DAT_143884f18[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dTexTG()
{
    DAT_143884ed8 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTG_size;
    memset(DAT_143884f18, 0, 0x60);
}
}   // namespace f4m_142b2abc0

// @f4 0x142b2abd0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dTexTGCxform''   d3d1x_shaderdescs.cpp:34259
namespace f4m_142b2abe0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTGCxform_size;
extern uint32_t DAT_1438851d8;
extern char DAT_143885218[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dTexTGCxform()
{
    DAT_1438851d8 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTGCxform_size;
    memset(DAT_143885218, 0, 0x60);
}
}   // namespace f4m_142b2abe0

// @f4 0x142b2abf0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dTexTGCxformEAlpha''   d3d1x_shaderdescs.cpp:34275
namespace f4m_142b2ac00 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTGCxformEAlpha_size;
extern int DAT_143885298;
extern void* DAT_1438852f8;
extern void* DAT_143885300;
extern void* DAT_143885308;
extern void* DAT_143885310;
extern void* DAT_143885318;
extern void* DAT_143885320;
extern void* DAT_143885328;
extern void* DAT_143885330;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dTexTGCxformEAlpha()
{
    DAT_143885298 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTGCxformEAlpha_size;
    DAT_1438852f8 = 0;
    DAT_143885300 = 0;
    DAT_143885308 = 0;
    DAT_143885310 = 0;
    DAT_143885318 = 0;
    DAT_143885320 = 0;
    DAT_143885328 = 0;
    DAT_143885330 = 0;
    return 0;
}
}   // namespace f4m_142b2ac00

// @f4 0x142b2ac40
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dTexTGEAlpha''   d3d1x_shaderdescs.cpp:34225
namespace f4m_142b2ac50 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTGEAlpha_size;
extern int DAT_143885058;
extern void* DAT_1438850b8;
extern void* DAT_1438850c0;
extern void* DAT_1438850c8;
extern void* DAT_1438850d0;
extern void* DAT_1438850d8;
extern void* DAT_1438850e0;
extern void* DAT_1438850e8;
extern void* DAT_1438850f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dTexTGEAlpha()
{
    DAT_143885058 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTGEAlpha_size;
    DAT_1438850b8 = 0;
    DAT_1438850c0 = 0;
    DAT_1438850c8 = 0;
    DAT_1438850d0 = 0;
    DAT_1438850d8 = 0;
    DAT_1438850e0 = 0;
    DAT_1438850e8 = 0;
    DAT_1438850f0 = 0;
    return 0;
}
}   // namespace f4m_142b2ac50

// @f4 0x142b2ac90
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dTexTGEAlphaTexDensity''   d3d1x_shaderdescs.cpp:34242
namespace f4m_142b2aca0 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTGEAlpha_size;
extern int DAT_143885118;
extern void* DAT_143885178;
extern void* DAT_143885180;
extern void* DAT_143885188;
extern void* DAT_143885190;
extern void* DAT_143885198;
extern void* DAT_1438851a0;
extern void* DAT_1438851a8;
extern void* DAT_1438851b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dTexTGEAlphaTexDensity()
{
    DAT_143885118 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTGEAlpha_size;
    DAT_143885178 = 0;
    DAT_143885180 = 0;
    DAT_143885188 = 0;
    DAT_143885190 = 0;
    DAT_143885198 = 0;
    DAT_1438851a0 = 0;
    DAT_1438851a8 = 0;
    DAT_1438851b0 = 0;
    return 0;
}
}   // namespace f4m_142b2aca0

// @f4 0x142b2ace0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dTexTGTexDensity''   d3d1x_shaderdescs.cpp:34209
namespace f4m_142b2acf0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTG_size;
extern uint32_t DAT_143884f98;
extern char DAT_143884fd8[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dTexTGTexDensity()
{
    DAT_143884f98 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTG_size;
    memset(DAT_143884fd8, 0, 0x60);
}
}   // namespace f4m_142b2acf0

// @f4 0x142b2ad00
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dTexTGTexTG''   d3d1x_shaderdescs.cpp:34362
namespace f4m_142b2ad10 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTGTexTG_size;
extern int DAT_143885658;
extern void* DAT_1438856b8;
extern void* DAT_1438856c0;
extern void* DAT_1438856c8;
extern void* DAT_1438856d0;
extern void* DAT_1438856d8;
extern void* DAT_1438856e0;
extern void* DAT_1438856e8;
extern void* DAT_1438856f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dTexTGTexTG()
{
    DAT_143885658 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTGTexTG_size;
    DAT_1438856b8 = 0;
    DAT_1438856c0 = 0;
    DAT_1438856c8 = 0;
    DAT_1438856d0 = 0;
    DAT_1438856d8 = 0;
    DAT_1438856e0 = 0;
    DAT_1438856e8 = 0;
    DAT_1438856f0 = 0;
    return 0;
}
}   // namespace f4m_142b2ad10

// @f4 0x142b2ad50
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dTexTGTexTGCxform''   d3d1x_shaderdescs.cpp:34396
namespace f4m_142b2ad60 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTGTexTGCxform_size;
extern int DAT_1438857d8;
extern void* DAT_143885838;
extern void* DAT_143885840;
extern void* DAT_143885848;
extern void* DAT_143885850;
extern void* DAT_143885858;
extern void* DAT_143885860;
extern void* DAT_143885868;
extern void* DAT_143885870;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dTexTGTexTGCxform()
{
    DAT_1438857d8 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTGTexTGCxform_size;
    DAT_143885838 = 0;
    DAT_143885840 = 0;
    DAT_143885848 = 0;
    DAT_143885850 = 0;
    DAT_143885858 = 0;
    DAT_143885860 = 0;
    DAT_143885868 = 0;
    DAT_143885870 = 0;
    return 0;
}
}   // namespace f4m_142b2ad60

// @f4 0x142b2ada0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dTexTGTexTGTexDensity''   d3d1x_shaderdescs.cpp:34379
namespace f4m_142b2adb0 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTGTexTG_size;
extern int DAT_143885718;
extern void* DAT_143885778;
extern void* DAT_143885780;
extern void* DAT_143885788;
extern void* DAT_143885790;
extern void* DAT_143885798;
extern void* DAT_1438857a0;
extern void* DAT_1438857a8;
extern void* DAT_1438857b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dTexTGTexTGTexDensity()
{
    DAT_143885718 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTGTexTG_size;
    DAT_143885778 = 0;
    DAT_143885780 = 0;
    DAT_143885788 = 0;
    DAT_143885790 = 0;
    DAT_143885798 = 0;
    DAT_1438857a0 = 0;
    DAT_1438857a8 = 0;
    DAT_1438857b0 = 0;
    return 0;
}
}   // namespace f4m_142b2adb0

// @f4 0x142b2adf0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dTexTGVertex''   d3d1x_shaderdescs.cpp:34413
namespace f4m_142b2ae00 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTGVertex_size;
    extern uint32_t DAT_143885898;
    extern uint64_t DAT_143885918;
    extern uint64_t DAT_143885920;
    extern uint64_t DAT_143885928;
    extern uint64_t DAT_143885930;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dTexTGVertex()
{
    DAT_143885898 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTGVertex_size;
    DAT_143885918 = 0;
    DAT_143885920 = 0;
    DAT_143885928 = 0;
    DAT_143885930 = 0;
}
}   // namespace f4m_142b2ae00

// @f4 0x142b2ae20
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dTexTGVertexCxform''   d3d1x_shaderdescs.cpp:34449
namespace f4m_142b2ae30 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTGVertexCxform_size;
    extern uint32_t DAT_143885a18;
    extern uint64_t DAT_143885a98;
    extern uint64_t DAT_143885aa0;
    extern uint64_t DAT_143885aa8;
    extern uint64_t DAT_143885ab0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dTexTGVertexCxform()
{
    DAT_143885a18 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTGVertexCxform_size;
    DAT_143885a98 = 0;
    DAT_143885aa0 = 0;
    DAT_143885aa8 = 0;
    DAT_143885ab0 = 0;
}
}   // namespace f4m_142b2ae30

// @f4 0x142b2ae50
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dTexTGVertexTexDensity''   d3d1x_shaderdescs.cpp:34431
namespace f4m_142b2ae60 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTGVertex_size;
    extern uint32_t DAT_143885958;
    extern uint64_t DAT_1438859d8;
    extern uint64_t DAT_1438859e0;
    extern uint64_t DAT_1438859e8;
    extern uint64_t DAT_1438859f0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dTexTGVertexTexDensity()
{
    DAT_143885958 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTGVertex_size;
    DAT_1438859d8 = 0;
    DAT_1438859e0 = 0;
    DAT_1438859e8 = 0;
    DAT_1438859f0 = 0;
}
}   // namespace f4m_142b2ae60

// @f4 0x142b2ae80
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dTexUV''   d3d1x_shaderdescs.cpp:35046
namespace f4m_142b2ae90 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexUV_size;
extern int DAT_143887398;
extern void* DAT_1438873f8;
extern void* DAT_143887400;
extern void* DAT_143887408;
extern void* DAT_143887410;
extern void* DAT_143887418;
extern void* DAT_143887420;
extern void* DAT_143887428;
extern void* DAT_143887430;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dTexUV()
{
    DAT_143887398 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexUV_size;
    DAT_1438873f8 = 0;
    DAT_143887400 = 0;
    DAT_143887408 = 0;
    DAT_143887410 = 0;
    DAT_143887418 = 0;
    DAT_143887420 = 0;
    DAT_143887428 = 0;
    DAT_143887430 = 0;
    return 0;
}
}   // namespace f4m_142b2ae90

// @f4 0x142b2aed0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dTexUVCxform''   d3d1x_shaderdescs.cpp:35080
namespace f4m_142b2aee0 {
extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexUVCxform_size;
extern uint32_t DAT_143887518;
extern uint64_t DAT_143887578;
extern uint64_t DAT_143887580;
extern uint64_t DAT_143887588;
extern uint64_t DAT_143887590;
extern uint64_t DAT_143887598;
extern uint64_t DAT_1438875a0;
extern uint64_t DAT_1438875a8;
extern uint64_t DAT_1438875b0;

// Copies the 32-bit value into the first global, then clears the eight 64-bit globals that follow it.
void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dTexUVCxform()
{
    DAT_143887518 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexUVCxform_size;
    DAT_143887578 = 0;
    DAT_143887580 = 0;
    DAT_143887588 = 0;
    DAT_143887590 = 0;
    DAT_143887598 = 0;
    DAT_1438875a0 = 0;
    DAT_1438875a8 = 0;
    DAT_1438875b0 = 0;
}
}   // namespace f4m_142b2aee0

// @f4 0x142b2af20
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dTexUVTexDensity''   d3d1x_shaderdescs.cpp:35063
namespace f4m_142b2af30 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexUV_size;
extern int DAT_143887458;
extern void* DAT_1438874b8;
extern void* DAT_1438874c0;
extern void* DAT_1438874c8;
extern void* DAT_1438874d0;
extern void* DAT_1438874d8;
extern void* DAT_1438874e0;
extern void* DAT_1438874e8;
extern void* DAT_1438874f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dTexUVTexDensity()
{
    DAT_143887458 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexUV_size;
    DAT_1438874b8 = 0;
    DAT_1438874c0 = 0;
    DAT_1438874c8 = 0;
    DAT_1438874d0 = 0;
    DAT_1438874d8 = 0;
    DAT_1438874e0 = 0;
    DAT_1438874e8 = 0;
    DAT_1438874f0 = 0;
    return 0;
}
}   // namespace f4m_142b2af30

// @f4 0x142b2af70
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dText''   d3d1x_shaderdescs.cpp:35010
namespace f4m_142b2af80 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dText_size;
    extern uint32_t DAT_143887218;
    extern uint64_t DAT_143887298;
    extern uint64_t DAT_1438872a0;
    extern uint64_t DAT_1438872a8;
    extern uint64_t DAT_1438872b0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dText()
{
    DAT_143887218 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dText_size;
    DAT_143887298 = 0;
    DAT_1438872a0 = 0;
    DAT_1438872a8 = 0;
    DAT_1438872b0 = 0;
}
}   // namespace f4m_142b2af80

// @f4 0x142b2afa0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dTextTexDensity''   d3d1x_shaderdescs.cpp:35028
namespace f4m_142b2afb0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dText_size;
    extern uint32_t DAT_1438872d8;
    extern uint64_t DAT_143887358;
    extern uint64_t DAT_143887360;
    extern uint64_t DAT_143887368;
    extern uint64_t DAT_143887370;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dTextTexDensity()
{
    DAT_1438872d8 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dText_size;
    DAT_143887358 = 0;
    DAT_143887360 = 0;
    DAT_143887368 = 0;
    DAT_143887370 = 0;
}
}   // namespace f4m_142b2afb0

// @f4 0x142b2afd0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dVertex''   d3d1x_shaderdescs.cpp:34292
namespace f4m_142b2afe0 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dVertex_size;
extern int DAT_143885358;
extern void* DAT_1438853b8;
extern void* DAT_1438853c0;
extern void* DAT_1438853c8;
extern void* DAT_1438853d0;
extern void* DAT_1438853d8;
extern void* DAT_1438853e0;
extern void* DAT_1438853e8;
extern void* DAT_1438853f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dVertex()
{
    DAT_143885358 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dVertex_size;
    DAT_1438853b8 = 0;
    DAT_1438853c0 = 0;
    DAT_1438853c8 = 0;
    DAT_1438853d0 = 0;
    DAT_1438853d8 = 0;
    DAT_1438853e0 = 0;
    DAT_1438853e8 = 0;
    DAT_1438853f0 = 0;
    return 0;
}
}   // namespace f4m_142b2afe0

// @f4 0x142b2b020
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dVertexCxform''   d3d1x_shaderdescs.cpp:34327
namespace f4m_142b2b030 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dVertexCxform_size;
extern int DAT_1438854d8;
extern void* DAT_143885538;
extern void* DAT_143885540;
extern void* DAT_143885548;
extern void* DAT_143885550;
extern void* DAT_143885558;
extern void* DAT_143885560;
extern void* DAT_143885568;
extern void* DAT_143885570;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dVertexCxform()
{
    DAT_1438854d8 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dVertexCxform_size;
    DAT_143885538 = 0;
    DAT_143885540 = 0;
    DAT_143885548 = 0;
    DAT_143885550 = 0;
    DAT_143885558 = 0;
    DAT_143885560 = 0;
    DAT_143885568 = 0;
    DAT_143885570 = 0;
    return 0;
}
}   // namespace f4m_142b2b030

// @f4 0x142b2b070
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dVertexCxformEAlpha''   d3d1x_shaderdescs.cpp:34344
namespace f4m_142b2b080 {
extern const unsigned int Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dVertexCxformEAlpha_size;
extern unsigned int DAT_143885598;
extern unsigned __int64 DAT_143885618;
extern unsigned __int64 DAT_143885620;
extern unsigned __int64 DAT_143885628;
extern unsigned __int64 DAT_143885630;

__int64 Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dVertexCxformEAlpha(void)
{
	DAT_143885598 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dVertexCxformEAlpha_size;
	DAT_143885618 = 0LL;
	DAT_143885620 = 0LL;
	DAT_143885628 = 0LL;
	DAT_143885630 = 0LL;
	return 0LL;
}
}   // namespace f4m_142b2b080

// @f4 0x142b2b0a0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dVertexEAlpha''   d3d1x_shaderdescs.cpp:34309
namespace f4m_142b2b0b0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dVertexEAlpha_size;
    extern uint32_t DAT_143885418;
    extern uint64_t DAT_143885498;
    extern uint64_t DAT_1438854a0;
    extern uint64_t DAT_1438854a8;
    extern uint64_t DAT_1438854b0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dVertexEAlpha()
{
    DAT_143885418 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dVertexEAlpha_size;
    DAT_143885498 = 0;
    DAT_1438854a0 = 0;
    DAT_1438854a8 = 0;
    DAT_1438854b0 = 0;
}
}   // namespace f4m_142b2b0b0

// @f4 0x142b2b0d0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dYUV''   d3d1x_shaderdescs.cpp:35598
namespace f4m_142b2b0e0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTG_size;
extern uint32_t DAT_143888c58;
extern char DAT_143888c98[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dYUV()
{
    DAT_143888c58 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTG_size;
    memset(DAT_143888c98, 0, 0x60);
}
}   // namespace f4m_142b2b0e0

// @f4 0x142b2b0f0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dYUVCxform''   d3d1x_shaderdescs.cpp:35664
namespace f4m_142b2b100 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTGCxform_size;
extern uint32_t DAT_143888f58;
extern char DAT_143888f98[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dYUVCxform()
{
    DAT_143888f58 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTGCxform_size;
    memset(DAT_143888f98, 0, 0x60);
}
}   // namespace f4m_142b2b100

// @f4 0x142b2b110
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dYUVCxformEAlpha''   d3d1x_shaderdescs.cpp:35680
namespace f4m_142b2b120 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTGCxformEAlpha_size;
extern int DAT_143889018;
extern void* DAT_143889078;
extern void* DAT_143889080;
extern void* DAT_143889088;
extern void* DAT_143889090;
extern void* DAT_143889098;
extern void* DAT_1438890a0;
extern void* DAT_1438890a8;
extern void* DAT_1438890b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dYUVCxformEAlpha()
{
    DAT_143889018 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTGCxformEAlpha_size;
    DAT_143889078 = 0;
    DAT_143889080 = 0;
    DAT_143889088 = 0;
    DAT_143889090 = 0;
    DAT_143889098 = 0;
    DAT_1438890a0 = 0;
    DAT_1438890a8 = 0;
    DAT_1438890b0 = 0;
    return 0;
}
}   // namespace f4m_142b2b120

// @f4 0x142b2b160
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dYUVEAlpha''   d3d1x_shaderdescs.cpp:35630
namespace f4m_142b2b170 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTGEAlpha_size;
extern int DAT_143888dd8;
extern void* DAT_143888e38;
extern void* DAT_143888e40;
extern void* DAT_143888e48;
extern void* DAT_143888e50;
extern void* DAT_143888e58;
extern void* DAT_143888e60;
extern void* DAT_143888e68;
extern void* DAT_143888e70;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dYUVEAlpha()
{
    DAT_143888dd8 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTGEAlpha_size;
    DAT_143888e38 = 0;
    DAT_143888e40 = 0;
    DAT_143888e48 = 0;
    DAT_143888e50 = 0;
    DAT_143888e58 = 0;
    DAT_143888e60 = 0;
    DAT_143888e68 = 0;
    DAT_143888e70 = 0;
    return 0;
}
}   // namespace f4m_142b2b170

// @f4 0x142b2b1b0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dYUVEAlphaTexDensity''   d3d1x_shaderdescs.cpp:35647
namespace f4m_142b2b1c0 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTGEAlpha_size;
extern int DAT_143888e98;
extern void* DAT_143888ef8;
extern void* DAT_143888f00;
extern void* DAT_143888f08;
extern void* DAT_143888f10;
extern void* DAT_143888f18;
extern void* DAT_143888f20;
extern void* DAT_143888f28;
extern void* DAT_143888f30;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dYUVEAlphaTexDensity()
{
    DAT_143888e98 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTGEAlpha_size;
    DAT_143888ef8 = 0;
    DAT_143888f00 = 0;
    DAT_143888f08 = 0;
    DAT_143888f10 = 0;
    DAT_143888f18 = 0;
    DAT_143888f20 = 0;
    DAT_143888f28 = 0;
    DAT_143888f30 = 0;
    return 0;
}
}   // namespace f4m_142b2b1c0

// @f4 0x142b2b200
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dYUVTexDensity''   d3d1x_shaderdescs.cpp:35614
namespace f4m_142b2b210 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTG_size; // the default value
extern uint32_t       DAT_143888d18;
extern uint8_t        DAT_143888d58[0x60];

// Static initialiser: copies the default value and clears the table.
void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedPosition3dYUVTexDensity()
{
    DAT_143888d18 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedPosition3dTexTG_size;
    memset(DAT_143888d58, 0, sizeof(DAT_143888d58));
}
}   // namespace f4m_142b2b210

// @f4 0x142b2b220
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedSolid''   d3d1x_shaderdescs.cpp:34891
namespace f4m_142b2b230 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VInstancedSolid_size;
extern uint32_t DAT_143886cd8;
extern char DAT_143886d18[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedSolid()
{
    DAT_143886cd8 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedSolid_size;
    memset(DAT_143886d18, 0, 0x60);
}
}   // namespace f4m_142b2b230

// @f4 0x142b2b240
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedTexTG''   d3d1x_shaderdescs.cpp:33919
namespace f4m_142b2b250 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTG_size;
extern uint32_t DAT_1438842d8;
extern char DAT_143884318[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedTexTG()
{
    DAT_1438842d8 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTG_size;
    memset(DAT_143884318, 0, 0x60);
}
}   // namespace f4m_142b2b250

// @f4 0x142b2b260
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedTexTGCxform''   d3d1x_shaderdescs.cpp:33985
namespace f4m_142b2b270 {
extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTGCxform_size;
extern uint32_t DAT_1438845d8;
extern char DAT_143884618[0x60];

// src: reasoned name (static initializer: copies the default value and clears the 0x60-byte table)
void InitStaticTable_143884618()
{
    DAT_1438845d8 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTGCxform_size;
    memset(DAT_143884618, 0, sizeof(DAT_143884618));
}
}   // namespace f4m_142b2b270

// @f4 0x142b2b280
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedTexTGCxformEAlpha''   d3d1x_shaderdescs.cpp:34001
namespace f4m_142b2b290 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTGCxformEAlpha_size;
extern int DAT_143884698;
extern __int64 DAT_1438846f8, DAT_143884700, DAT_143884708, DAT_143884710;
extern __int64 DAT_143884718, DAT_143884720, DAT_143884728, DAT_143884730;
void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedTexTGCxformEAlpha()
{
    DAT_143884698 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTGCxformEAlpha_size;
    DAT_1438846f8 = 0;
    DAT_143884700 = 0;
    DAT_143884708 = 0;
    DAT_143884710 = 0;
    DAT_143884718 = 0;
    DAT_143884720 = 0;
    DAT_143884728 = 0;
    DAT_143884730 = 0;
}
}   // namespace f4m_142b2b290

// @f4 0x142b2b2d0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedTexTGEAlpha''   d3d1x_shaderdescs.cpp:33951
namespace f4m_142b2b2e0 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTGEAlpha_size;
extern int DAT_143884458;
extern void* DAT_1438844b8;
extern void* DAT_1438844c0;
extern void* DAT_1438844c8;
extern void* DAT_1438844d0;
extern void* DAT_1438844d8;
extern void* DAT_1438844e0;
extern void* DAT_1438844e8;
extern void* DAT_1438844f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedTexTGEAlpha()
{
    DAT_143884458 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTGEAlpha_size;
    DAT_1438844b8 = 0;
    DAT_1438844c0 = 0;
    DAT_1438844c8 = 0;
    DAT_1438844d0 = 0;
    DAT_1438844d8 = 0;
    DAT_1438844e0 = 0;
    DAT_1438844e8 = 0;
    DAT_1438844f0 = 0;
    return 0;
}
}   // namespace f4m_142b2b2e0

// @f4 0x142b2b320
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedTexTGEAlphaTexDensity''   d3d1x_shaderdescs.cpp:33968
namespace f4m_142b2b330 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTGEAlpha_size;
extern int DAT_143884518;
extern void* DAT_143884578;
extern void* DAT_143884580;
extern void* DAT_143884588;
extern void* DAT_143884590;
extern void* DAT_143884598;
extern void* DAT_1438845a0;
extern void* DAT_1438845a8;
extern void* DAT_1438845b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedTexTGEAlphaTexDensity()
{
    DAT_143884518 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTGEAlpha_size;
    DAT_143884578 = 0;
    DAT_143884580 = 0;
    DAT_143884588 = 0;
    DAT_143884590 = 0;
    DAT_143884598 = 0;
    DAT_1438845a0 = 0;
    DAT_1438845a8 = 0;
    DAT_1438845b0 = 0;
    return 0;
}
}   // namespace f4m_142b2b330

// @f4 0x142b2b370
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedTexTGTexDensity''   d3d1x_shaderdescs.cpp:33935
namespace f4m_142b2b380 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTG_size;
extern uint32_t DAT_143884398;
extern char DAT_1438843d8[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedTexTGTexDensity()
{
    DAT_143884398 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTG_size;
    memset(DAT_1438843d8, 0, 0x60);
}
}   // namespace f4m_142b2b380

// @f4 0x142b2b390
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedTexTGTexTG''   d3d1x_shaderdescs.cpp:34088
namespace f4m_142b2b3a0 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTGTexTG_size;
extern int DAT_143884a58;
extern void* DAT_143884ab8;
extern void* DAT_143884ac0;
extern void* DAT_143884ac8;
extern void* DAT_143884ad0;
extern void* DAT_143884ad8;
extern void* DAT_143884ae0;
extern void* DAT_143884ae8;
extern void* DAT_143884af0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedTexTGTexTG()
{
    DAT_143884a58 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTGTexTG_size;
    DAT_143884ab8 = 0;
    DAT_143884ac0 = 0;
    DAT_143884ac8 = 0;
    DAT_143884ad0 = 0;
    DAT_143884ad8 = 0;
    DAT_143884ae0 = 0;
    DAT_143884ae8 = 0;
    DAT_143884af0 = 0;
    return 0;
}
}   // namespace f4m_142b2b3a0

// @f4 0x142b2b3e0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedTexTGTexTGCxform''   d3d1x_shaderdescs.cpp:34122
namespace f4m_142b2b3f0 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTGTexTGCxform_size;
extern int DAT_143884bd8;
extern void* DAT_143884c38;
extern void* DAT_143884c40;
extern void* DAT_143884c48;
extern void* DAT_143884c50;
extern void* DAT_143884c58;
extern void* DAT_143884c60;
extern void* DAT_143884c68;
extern void* DAT_143884c70;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedTexTGTexTGCxform()
{
    DAT_143884bd8 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTGTexTGCxform_size;
    DAT_143884c38 = 0;
    DAT_143884c40 = 0;
    DAT_143884c48 = 0;
    DAT_143884c50 = 0;
    DAT_143884c58 = 0;
    DAT_143884c60 = 0;
    DAT_143884c68 = 0;
    DAT_143884c70 = 0;
    return 0;
}
}   // namespace f4m_142b2b3f0

// @f4 0x142b2b430
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedTexTGTexTGTexDensity''   d3d1x_shaderdescs.cpp:34105
namespace f4m_142b2b440 {
extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTGTexTG_size;
extern uint32_t DAT_143884b18;
extern uint64_t DAT_143884b78;
extern uint64_t DAT_143884b80;
extern uint64_t DAT_143884b88;
extern uint64_t DAT_143884b90;
extern uint64_t DAT_143884b98;
extern uint64_t DAT_143884ba0;
extern uint64_t DAT_143884ba8;
extern uint64_t DAT_143884bb0;

// Static initializer: copies the default value and clears the following block.
void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedTexTGTexTGTexDensity()
{
    DAT_143884b18 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTGTexTG_size;
    DAT_143884b78 = 0;
    DAT_143884b80 = 0;
    DAT_143884b88 = 0;
    DAT_143884b90 = 0;
    DAT_143884b98 = 0;
    DAT_143884ba0 = 0;
    DAT_143884ba8 = 0;
    DAT_143884bb0 = 0;
}
}   // namespace f4m_142b2b440

// @f4 0x142b2b480
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedTexTGVertex''   d3d1x_shaderdescs.cpp:34139
namespace f4m_142b2b490 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTGVertex_size;
    extern uint32_t DAT_143884c98;
    extern uint64_t DAT_143884d18;
    extern uint64_t DAT_143884d20;
    extern uint64_t DAT_143884d28;
    extern uint64_t DAT_143884d30;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedTexTGVertex()
{
    DAT_143884c98 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTGVertex_size;
    DAT_143884d18 = 0;
    DAT_143884d20 = 0;
    DAT_143884d28 = 0;
    DAT_143884d30 = 0;
}
}   // namespace f4m_142b2b490

// @f4 0x142b2b4b0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedTexTGVertexCxform''   d3d1x_shaderdescs.cpp:34175
namespace f4m_142b2b4c0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTGVertexCxform_size;
    extern uint32_t DAT_143884e18;
    extern uint64_t DAT_143884e98;
    extern uint64_t DAT_143884ea0;
    extern uint64_t DAT_143884ea8;
    extern uint64_t DAT_143884eb0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedTexTGVertexCxform()
{
    DAT_143884e18 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTGVertexCxform_size;
    DAT_143884e98 = 0;
    DAT_143884ea0 = 0;
    DAT_143884ea8 = 0;
    DAT_143884eb0 = 0;
}
}   // namespace f4m_142b2b4c0

// @f4 0x142b2b4e0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedTexTGVertexTexDensity''   d3d1x_shaderdescs.cpp:34157
namespace f4m_142b2b4f0 {
extern unsigned int Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTGVertex_size;
extern unsigned int DAT_143884d58;
extern unsigned __int64 DAT_143884dd8;
extern unsigned __int64 DAT_143884de0;
extern unsigned __int64 DAT_143884de8;
extern unsigned __int64 DAT_143884df0;

__int64 Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedTexTGVertexTexDensity(void)
{
	DAT_143884d58 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTGVertex_size;
	DAT_143884dd8 = 0;
	DAT_143884de0 = 0;
	DAT_143884de8 = 0;
	DAT_143884df0 = 0;
	return 0;
}
}   // namespace f4m_142b2b4f0

// @f4 0x142b2b510
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedTexUV''   d3d1x_shaderdescs.cpp:34943
namespace f4m_142b2b520 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexUV_size;
extern int DAT_143886f18;
extern void* DAT_143886f78;
extern void* DAT_143886f80;
extern void* DAT_143886f88;
extern void* DAT_143886f90;
extern void* DAT_143886f98;
extern void* DAT_143886fa0;
extern void* DAT_143886fa8;
extern void* DAT_143886fb0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedTexUV()
{
    DAT_143886f18 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexUV_size;
    DAT_143886f78 = 0;
    DAT_143886f80 = 0;
    DAT_143886f88 = 0;
    DAT_143886f90 = 0;
    DAT_143886f98 = 0;
    DAT_143886fa0 = 0;
    DAT_143886fa8 = 0;
    DAT_143886fb0 = 0;
    return 0;
}
}   // namespace f4m_142b2b520

// @f4 0x142b2b560
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedTexUVCxform''   d3d1x_shaderdescs.cpp:34977
namespace f4m_142b2b570 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexUVCxform_size;
extern int DAT_143887098;
extern void* DAT_1438870f8;
extern void* DAT_143887100;
extern void* DAT_143887108;
extern void* DAT_143887110;
extern void* DAT_143887118;
extern void* DAT_143887120;
extern void* DAT_143887128;
extern void* DAT_143887130;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedTexUVCxform()
{
    DAT_143887098 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexUVCxform_size;
    DAT_1438870f8 = 0;
    DAT_143887100 = 0;
    DAT_143887108 = 0;
    DAT_143887110 = 0;
    DAT_143887118 = 0;
    DAT_143887120 = 0;
    DAT_143887128 = 0;
    DAT_143887130 = 0;
    return 0;
}
}   // namespace f4m_142b2b570

// @f4 0x142b2b5b0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedTexUVTexDensity''   d3d1x_shaderdescs.cpp:34960
namespace f4m_142b2b5c0 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexUV_size;
extern int DAT_143886fd8;
extern void* DAT_143887038;
extern void* DAT_143887040;
extern void* DAT_143887048;
extern void* DAT_143887050;
extern void* DAT_143887058;
extern void* DAT_143887060;
extern void* DAT_143887068;
extern void* DAT_143887070;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedTexUVTexDensity()
{
    DAT_143886fd8 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexUV_size;
    DAT_143887038 = 0;
    DAT_143887040 = 0;
    DAT_143887048 = 0;
    DAT_143887050 = 0;
    DAT_143887058 = 0;
    DAT_143887060 = 0;
    DAT_143887068 = 0;
    DAT_143887070 = 0;
    return 0;
}
}   // namespace f4m_142b2b5c0

// @f4 0x142b2b600
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedText''   d3d1x_shaderdescs.cpp:34907
namespace f4m_142b2b610 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VInstancedText_size;
    extern uint32_t DAT_143886d98;
    extern uint64_t DAT_143886e18;
    extern uint64_t DAT_143886e20;
    extern uint64_t DAT_143886e28;
    extern uint64_t DAT_143886e30;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedText()
{
    DAT_143886d98 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedText_size;
    DAT_143886e18 = 0;
    DAT_143886e20 = 0;
    DAT_143886e28 = 0;
    DAT_143886e30 = 0;
}
}   // namespace f4m_142b2b610

// @f4 0x142b2b630
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedTextTexDensity''   d3d1x_shaderdescs.cpp:34925
namespace f4m_142b2b640 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VInstancedText_size;
    extern uint32_t DAT_143886e58;
    extern uint64_t DAT_143886ed8;
    extern uint64_t DAT_143886ee0;
    extern uint64_t DAT_143886ee8;
    extern uint64_t DAT_143886ef0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedTextTexDensity()
{
    DAT_143886e58 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedText_size;
    DAT_143886ed8 = 0;
    DAT_143886ee0 = 0;
    DAT_143886ee8 = 0;
    DAT_143886ef0 = 0;
}
}   // namespace f4m_142b2b640

// @f4 0x142b2b660
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedVertex''   d3d1x_shaderdescs.cpp:34018
namespace f4m_142b2b670 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VInstancedVertex_size;
extern int DAT_143884758;
extern void* DAT_1438847b8;
extern void* DAT_1438847c0;
extern void* DAT_1438847c8;
extern void* DAT_1438847d0;
extern void* DAT_1438847d8;
extern void* DAT_1438847e0;
extern void* DAT_1438847e8;
extern void* DAT_1438847f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedVertex()
{
    DAT_143884758 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedVertex_size;
    DAT_1438847b8 = 0;
    DAT_1438847c0 = 0;
    DAT_1438847c8 = 0;
    DAT_1438847d0 = 0;
    DAT_1438847d8 = 0;
    DAT_1438847e0 = 0;
    DAT_1438847e8 = 0;
    DAT_1438847f0 = 0;
    return 0;
}
}   // namespace f4m_142b2b670

// @f4 0x142b2b6b0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedVertexCxform''   d3d1x_shaderdescs.cpp:34053
namespace f4m_142b2b6c0 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VInstancedVertexCxform_size;
extern int DAT_1438848d8;
extern void* DAT_143884938;
extern void* DAT_143884940;
extern void* DAT_143884948;
extern void* DAT_143884950;
extern void* DAT_143884958;
extern void* DAT_143884960;
extern void* DAT_143884968;
extern void* DAT_143884970;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedVertexCxform()
{
    DAT_1438848d8 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedVertexCxform_size;
    DAT_143884938 = 0;
    DAT_143884940 = 0;
    DAT_143884948 = 0;
    DAT_143884950 = 0;
    DAT_143884958 = 0;
    DAT_143884960 = 0;
    DAT_143884968 = 0;
    DAT_143884970 = 0;
    return 0;
}
}   // namespace f4m_142b2b6c0

// @f4 0x142b2b700
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedVertexCxformEAlpha''   d3d1x_shaderdescs.cpp:34070
namespace f4m_142b2b710 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VInstancedVertexCxformEAlpha_size;
    extern uint32_t DAT_143884998;
    extern uint64_t DAT_143884a18;
    extern uint64_t DAT_143884a20;
    extern uint64_t DAT_143884a28;
    extern uint64_t DAT_143884a30;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedVertexCxformEAlpha()
{
    DAT_143884998 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedVertexCxformEAlpha_size;
    DAT_143884a18 = 0;
    DAT_143884a20 = 0;
    DAT_143884a28 = 0;
    DAT_143884a30 = 0;
}
}   // namespace f4m_142b2b710

// @f4 0x142b2b730
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedVertexEAlpha''   d3d1x_shaderdescs.cpp:34035
namespace f4m_142b2b740 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VInstancedVertexEAlpha_size;
    extern uint32_t DAT_143884818;
    extern uint64_t DAT_143884898;
    extern uint64_t DAT_1438848a0;
    extern uint64_t DAT_1438848a8;
    extern uint64_t DAT_1438848b0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedVertexEAlpha()
{
    DAT_143884818 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedVertexEAlpha_size;
    DAT_143884898 = 0;
    DAT_1438848a0 = 0;
    DAT_1438848a8 = 0;
    DAT_1438848b0 = 0;
}
}   // namespace f4m_142b2b740

// @f4 0x142b2b760
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedYUV''   d3d1x_shaderdescs.cpp:35499
namespace f4m_142b2b770 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTG_size;
extern uint32_t DAT_1438887d8;
extern char DAT_143888818[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedYUV()
{
    DAT_1438887d8 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTG_size;
    memset(DAT_143888818, 0, 0x60);
}
}   // namespace f4m_142b2b770

// @f4 0x142b2b780
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedYUVCxform''   d3d1x_shaderdescs.cpp:35565
namespace f4m_142b2b790 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTGCxform_size;
extern uint32_t DAT_143888ad8;
extern char DAT_143888b18[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedYUVCxform()
{
    DAT_143888ad8 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTGCxform_size;
    memset(DAT_143888b18, 0, 0x60);
}
}   // namespace f4m_142b2b790

// @f4 0x142b2b7a0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedYUVCxformEAlpha''   d3d1x_shaderdescs.cpp:35581
namespace f4m_142b2b7b0 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTGCxformEAlpha_size;
extern int DAT_143888b98;
extern void* DAT_143888bf8;
extern void* DAT_143888c00;
extern void* DAT_143888c08;
extern void* DAT_143888c10;
extern void* DAT_143888c18;
extern void* DAT_143888c20;
extern void* DAT_143888c28;
extern void* DAT_143888c30;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedYUVCxformEAlpha()
{
    DAT_143888b98 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTGCxformEAlpha_size;
    DAT_143888bf8 = 0;
    DAT_143888c00 = 0;
    DAT_143888c08 = 0;
    DAT_143888c10 = 0;
    DAT_143888c18 = 0;
    DAT_143888c20 = 0;
    DAT_143888c28 = 0;
    DAT_143888c30 = 0;
    return 0;
}
}   // namespace f4m_142b2b7b0

// @f4 0x142b2b7f0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedYUVEAlpha''   d3d1x_shaderdescs.cpp:35531
namespace f4m_142b2b800 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTGEAlpha_size;
extern int DAT_143888958;
extern void* DAT_1438889b8;
extern void* DAT_1438889c0;
extern void* DAT_1438889c8;
extern void* DAT_1438889d0;
extern void* DAT_1438889d8;
extern void* DAT_1438889e0;
extern void* DAT_1438889e8;
extern void* DAT_1438889f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedYUVEAlpha()
{
    DAT_143888958 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTGEAlpha_size;
    DAT_1438889b8 = 0;
    DAT_1438889c0 = 0;
    DAT_1438889c8 = 0;
    DAT_1438889d0 = 0;
    DAT_1438889d8 = 0;
    DAT_1438889e0 = 0;
    DAT_1438889e8 = 0;
    DAT_1438889f0 = 0;
    return 0;
}
}   // namespace f4m_142b2b800

// @f4 0x142b2b840
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedYUVEAlphaTexDensity''   d3d1x_shaderdescs.cpp:35548
namespace f4m_142b2b850 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTGEAlpha_size;
extern int DAT_143888a18;
extern void* DAT_143888a78;
extern void* DAT_143888a80;
extern void* DAT_143888a88;
extern void* DAT_143888a90;
extern void* DAT_143888a98;
extern void* DAT_143888aa0;
extern void* DAT_143888aa8;
extern void* DAT_143888ab0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedYUVEAlphaTexDensity()
{
    DAT_143888a18 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTGEAlpha_size;
    DAT_143888a78 = 0;
    DAT_143888a80 = 0;
    DAT_143888a88 = 0;
    DAT_143888a90 = 0;
    DAT_143888a98 = 0;
    DAT_143888aa0 = 0;
    DAT_143888aa8 = 0;
    DAT_143888ab0 = 0;
    return 0;
}
}   // namespace f4m_142b2b850

// @f4 0x142b2b890
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VInstancedYUVTexDensity''   d3d1x_shaderdescs.cpp:35515
namespace f4m_142b2b8a0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTG_size;
extern uint32_t DAT_143888898;
extern char DAT_1438888d8[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VInstancedYUVTexDensity()
{
    DAT_143888898 = Render_D3D1x_pBinary_D3D1xFL10X_VInstancedTexTG_size;
    memset(DAT_1438888d8, 0, 0x60);
}
}   // namespace f4m_142b2b8a0

// @f4 0x142b2b8b0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VPosition3dSolid''   d3d1x_shaderdescs.cpp:34570
namespace f4m_142b2b8c0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dSolid_size;
extern uint32_t DAT_143885f58;
extern char DAT_143885f98[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VPosition3dSolid()
{
    DAT_143885f58 = Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dSolid_size;
    memset(DAT_143885f98, 0, 0x60);
}
}   // namespace f4m_142b2b8c0

// @f4 0x142b2b8d0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VPosition3dTexTG''   d3d1x_shaderdescs.cpp:33087
namespace f4m_142b2b8e0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTG_size;
extern uint32_t DAT_143881ed8;
extern char DAT_143881f18[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VPosition3dTexTG()
{
    DAT_143881ed8 = Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTG_size;
    memset(DAT_143881f18, 0, 0x60);
}
}   // namespace f4m_142b2b8e0

// @f4 0x142b2b8f0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VPosition3dTexTGCxform''   d3d1x_shaderdescs.cpp:33153
namespace f4m_142b2b900 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTGCxform_size;
extern uint32_t DAT_1438821d8;
extern char DAT_143882218[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VPosition3dTexTGCxform()
{
    DAT_1438821d8 = Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTGCxform_size;
    memset(DAT_143882218, 0, 0x60);
}
}   // namespace f4m_142b2b900

// @f4 0x142b2b910
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VPosition3dTexTGCxformEAlpha''   d3d1x_shaderdescs.cpp:33169
namespace f4m_142b2b920 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTGCxformEAlpha_size;
extern int DAT_143882298;
extern void* DAT_1438822f8;
extern void* DAT_143882300;
extern void* DAT_143882308;
extern void* DAT_143882310;
extern void* DAT_143882318;
extern void* DAT_143882320;
extern void* DAT_143882328;
extern void* DAT_143882330;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VPosition3dTexTGCxformEAlpha()
{
    DAT_143882298 = Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTGCxformEAlpha_size;
    DAT_1438822f8 = 0;
    DAT_143882300 = 0;
    DAT_143882308 = 0;
    DAT_143882310 = 0;
    DAT_143882318 = 0;
    DAT_143882320 = 0;
    DAT_143882328 = 0;
    DAT_143882330 = 0;
    return 0;
}
}   // namespace f4m_142b2b920

// @f4 0x142b2b960
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VPosition3dTexTGEAlpha''   d3d1x_shaderdescs.cpp:33119
namespace f4m_142b2b970 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTGEAlpha_size;
extern int DAT_143882058;
extern void* DAT_1438820b8;
extern void* DAT_1438820c0;
extern void* DAT_1438820c8;
extern void* DAT_1438820d0;
extern void* DAT_1438820d8;
extern void* DAT_1438820e0;
extern void* DAT_1438820e8;
extern void* DAT_1438820f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VPosition3dTexTGEAlpha()
{
    DAT_143882058 = Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTGEAlpha_size;
    DAT_1438820b8 = 0;
    DAT_1438820c0 = 0;
    DAT_1438820c8 = 0;
    DAT_1438820d0 = 0;
    DAT_1438820d8 = 0;
    DAT_1438820e0 = 0;
    DAT_1438820e8 = 0;
    DAT_1438820f0 = 0;
    return 0;
}
}   // namespace f4m_142b2b970

// @f4 0x142b2b9b0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VPosition3dTexTGEAlphaTexDensity''   d3d1x_shaderdescs.cpp:33136
namespace f4m_142b2b9c0 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTGEAlpha_size;
extern int DAT_143882118;
extern void* DAT_143882178;
extern void* DAT_143882180;
extern void* DAT_143882188;
extern void* DAT_143882190;
extern void* DAT_143882198;
extern void* DAT_1438821a0;
extern void* DAT_1438821a8;
extern void* DAT_1438821b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VPosition3dTexTGEAlphaTexDensity()
{
    DAT_143882118 = Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTGEAlpha_size;
    DAT_143882178 = 0;
    DAT_143882180 = 0;
    DAT_143882188 = 0;
    DAT_143882190 = 0;
    DAT_143882198 = 0;
    DAT_1438821a0 = 0;
    DAT_1438821a8 = 0;
    DAT_1438821b0 = 0;
    return 0;
}
}   // namespace f4m_142b2b9c0

// @f4 0x142b2ba00
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VPosition3dTexTGTexDensity''   d3d1x_shaderdescs.cpp:33103
namespace f4m_142b2ba10 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTG_size;
extern uint32_t DAT_143881f98;
extern char DAT_143881fd8[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VPosition3dTexTGTexDensity()
{
    DAT_143881f98 = Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTG_size;
    memset(DAT_143881fd8, 0, 0x60);
}
}   // namespace f4m_142b2ba10

// @f4 0x142b2ba20
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VPosition3dTexTGTexTG''   d3d1x_shaderdescs.cpp:33256
namespace f4m_142b2ba30 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTGTexTG_size;
extern int DAT_143882658;
extern void* DAT_1438826b8;
extern void* DAT_1438826c0;
extern void* DAT_1438826c8;
extern void* DAT_1438826d0;
extern void* DAT_1438826d8;
extern void* DAT_1438826e0;
extern void* DAT_1438826e8;
extern void* DAT_1438826f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VPosition3dTexTGTexTG()
{
    DAT_143882658 = Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTGTexTG_size;
    DAT_1438826b8 = 0;
    DAT_1438826c0 = 0;
    DAT_1438826c8 = 0;
    DAT_1438826d0 = 0;
    DAT_1438826d8 = 0;
    DAT_1438826e0 = 0;
    DAT_1438826e8 = 0;
    DAT_1438826f0 = 0;
    return 0;
}
}   // namespace f4m_142b2ba30

// @f4 0x142b2ba70
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VPosition3dTexTGTexTGCxform''   d3d1x_shaderdescs.cpp:33290
namespace f4m_142b2ba80 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTGTexTGCxform_size;
extern int DAT_1438827d8;
extern void* DAT_143882838;
extern void* DAT_143882840;
extern void* DAT_143882848;
extern void* DAT_143882850;
extern void* DAT_143882858;
extern void* DAT_143882860;
extern void* DAT_143882868;
extern void* DAT_143882870;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VPosition3dTexTGTexTGCxform()
{
    DAT_1438827d8 = Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTGTexTGCxform_size;
    DAT_143882838 = 0;
    DAT_143882840 = 0;
    DAT_143882848 = 0;
    DAT_143882850 = 0;
    DAT_143882858 = 0;
    DAT_143882860 = 0;
    DAT_143882868 = 0;
    DAT_143882870 = 0;
    return 0;
}
}   // namespace f4m_142b2ba80

// @f4 0x142b2bac0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VPosition3dTexTGTexTGTexDensity''   d3d1x_shaderdescs.cpp:33273
namespace f4m_142b2bad0 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTGTexTG_size;
extern int DAT_143882718;
extern void* DAT_143882778;
extern void* DAT_143882780;
extern void* DAT_143882788;
extern void* DAT_143882790;
extern void* DAT_143882798;
extern void* DAT_1438827a0;
extern void* DAT_1438827a8;
extern void* DAT_1438827b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VPosition3dTexTGTexTGTexDensity()
{
    DAT_143882718 = Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTGTexTG_size;
    DAT_143882778 = 0;
    DAT_143882780 = 0;
    DAT_143882788 = 0;
    DAT_143882790 = 0;
    DAT_143882798 = 0;
    DAT_1438827a0 = 0;
    DAT_1438827a8 = 0;
    DAT_1438827b0 = 0;
    return 0;
}
}   // namespace f4m_142b2bad0

// @f4 0x142b2bb10
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VPosition3dTexTGVertex''   d3d1x_shaderdescs.cpp:33307
namespace f4m_142b2bb20 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTGVertex_size;
    extern uint32_t DAT_143882898;
    extern uint64_t DAT_143882918;
    extern uint64_t DAT_143882920;
    extern uint64_t DAT_143882928;
    extern uint64_t DAT_143882930;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VPosition3dTexTGVertex()
{
    DAT_143882898 = Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTGVertex_size;
    DAT_143882918 = 0;
    DAT_143882920 = 0;
    DAT_143882928 = 0;
    DAT_143882930 = 0;
}
}   // namespace f4m_142b2bb20

// @f4 0x142b2bb40
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VPosition3dTexTGVertexCxform''   d3d1x_shaderdescs.cpp:33343
namespace f4m_142b2bb50 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTGVertexCxform_size;
    extern uint32_t DAT_143882a18;
    extern uint64_t DAT_143882a98;
    extern uint64_t DAT_143882aa0;
    extern uint64_t DAT_143882aa8;
    extern uint64_t DAT_143882ab0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VPosition3dTexTGVertexCxform()
{
    DAT_143882a18 = Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTGVertexCxform_size;
    DAT_143882a98 = 0;
    DAT_143882aa0 = 0;
    DAT_143882aa8 = 0;
    DAT_143882ab0 = 0;
}
}   // namespace f4m_142b2bb50

// @f4 0x142b2bb70
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VPosition3dTexTGVertexTexDensity''   d3d1x_shaderdescs.cpp:33325
namespace f4m_142b2bb80 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTGVertex_size;
    extern uint32_t DAT_143882958;
    extern uint64_t DAT_1438829d8;
    extern uint64_t DAT_1438829e0;
    extern uint64_t DAT_1438829e8;
    extern uint64_t DAT_1438829f0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VPosition3dTexTGVertexTexDensity()
{
    DAT_143882958 = Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTGVertex_size;
    DAT_1438829d8 = 0;
    DAT_1438829e0 = 0;
    DAT_1438829e8 = 0;
    DAT_1438829f0 = 0;
}
}   // namespace f4m_142b2bb80

// @f4 0x142b2bba0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VPosition3dTexUV''   d3d1x_shaderdescs.cpp:34622
namespace f4m_142b2bbb0 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexUV_size;
extern int DAT_143886198;
extern void* DAT_1438861f8;
extern void* DAT_143886200;
extern void* DAT_143886208;
extern void* DAT_143886210;
extern void* DAT_143886218;
extern void* DAT_143886220;
extern void* DAT_143886228;
extern void* DAT_143886230;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VPosition3dTexUV()
{
    DAT_143886198 = Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexUV_size;
    DAT_1438861f8 = 0;
    DAT_143886200 = 0;
    DAT_143886208 = 0;
    DAT_143886210 = 0;
    DAT_143886218 = 0;
    DAT_143886220 = 0;
    DAT_143886228 = 0;
    DAT_143886230 = 0;
    return 0;
}
}   // namespace f4m_142b2bbb0

// @f4 0x142b2bbf0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VPosition3dTexUVCxform''   d3d1x_shaderdescs.cpp:34656
namespace f4m_142b2bc00 {
extern const unsigned Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexUVCxform_size;
extern unsigned DAT_143886318;
extern unsigned __int64 DAT_143886378;
extern unsigned __int64 DAT_143886380;
extern unsigned __int64 DAT_143886388;
extern unsigned __int64 DAT_143886390;
extern unsigned __int64 DAT_143886398;
extern unsigned __int64 DAT_1438863a0;
extern unsigned __int64 DAT_1438863a8;
extern unsigned __int64 DAT_1438863b0;

// dynamic initializer for ShaderDesc_VS_D3D1xFL10X_VPosition3dTexUVCxform // src: PDB 1.10.155
__int64 Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VPosition3dTexUVCxform()
{
    DAT_143886318 = Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexUVCxform_size;
    DAT_143886378 = 0;
    DAT_143886380 = 0;
    DAT_143886388 = 0;
    DAT_143886390 = 0;
    DAT_143886398 = 0;
    DAT_1438863a0 = 0;
    DAT_1438863a8 = 0;
    DAT_1438863b0 = 0;
    return 0;
}
}   // namespace f4m_142b2bc00

// @f4 0x142b2bc40
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VPosition3dTexUVTexDensity''   d3d1x_shaderdescs.cpp:34639
namespace f4m_142b2bc50 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexUV_size;
extern int DAT_143886258;
extern void* DAT_1438862b8;
extern void* DAT_1438862c0;
extern void* DAT_1438862c8;
extern void* DAT_1438862d0;
extern void* DAT_1438862d8;
extern void* DAT_1438862e0;
extern void* DAT_1438862e8;
extern void* DAT_1438862f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VPosition3dTexUVTexDensity()
{
    DAT_143886258 = Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexUV_size;
    DAT_1438862b8 = 0;
    DAT_1438862c0 = 0;
    DAT_1438862c8 = 0;
    DAT_1438862d0 = 0;
    DAT_1438862d8 = 0;
    DAT_1438862e0 = 0;
    DAT_1438862e8 = 0;
    DAT_1438862f0 = 0;
    return 0;
}
}   // namespace f4m_142b2bc50

// @f4 0x142b2bc90
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VPosition3dText''   d3d1x_shaderdescs.cpp:34586
namespace f4m_142b2bca0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dText_size;
    extern uint32_t DAT_143886018;
    extern uint64_t DAT_143886098;
    extern uint64_t DAT_1438860a0;
    extern uint64_t DAT_1438860a8;
    extern uint64_t DAT_1438860b0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VPosition3dText()
{
    DAT_143886018 = Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dText_size;
    DAT_143886098 = 0;
    DAT_1438860a0 = 0;
    DAT_1438860a8 = 0;
    DAT_1438860b0 = 0;
}
}   // namespace f4m_142b2bca0

// @f4 0x142b2bcc0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VPosition3dTextTexDensity''   d3d1x_shaderdescs.cpp:34604
namespace f4m_142b2bcd0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dText_size;
    extern uint32_t DAT_1438860d8;
    extern uint64_t DAT_143886158;
    extern uint64_t DAT_143886160;
    extern uint64_t DAT_143886168;
    extern uint64_t DAT_143886170;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VPosition3dTextTexDensity()
{
    DAT_1438860d8 = Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dText_size;
    DAT_143886158 = 0;
    DAT_143886160 = 0;
    DAT_143886168 = 0;
    DAT_143886170 = 0;
}
}   // namespace f4m_142b2bcd0

// @f4 0x142b2bcf0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VPosition3dVertex''   d3d1x_shaderdescs.cpp:33186
namespace f4m_142b2bd00 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dVertex_size;
extern int DAT_143882358;
extern void* DAT_1438823b8;
extern void* DAT_1438823c0;
extern void* DAT_1438823c8;
extern void* DAT_1438823d0;
extern void* DAT_1438823d8;
extern void* DAT_1438823e0;
extern void* DAT_1438823e8;
extern void* DAT_1438823f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VPosition3dVertex()
{
    DAT_143882358 = Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dVertex_size;
    DAT_1438823b8 = 0;
    DAT_1438823c0 = 0;
    DAT_1438823c8 = 0;
    DAT_1438823d0 = 0;
    DAT_1438823d8 = 0;
    DAT_1438823e0 = 0;
    DAT_1438823e8 = 0;
    DAT_1438823f0 = 0;
    return 0;
}
}   // namespace f4m_142b2bd00

// @f4 0x142b2bd40
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VPosition3dVertexCxform''   d3d1x_shaderdescs.cpp:33221
namespace f4m_142b2bd50 {
extern const unsigned Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dVertexCxform_size;
extern unsigned DAT_1438824d8;
extern unsigned __int64 DAT_143882538;
extern unsigned __int64 DAT_143882540;
extern unsigned __int64 DAT_143882548;
extern unsigned __int64 DAT_143882550;
extern unsigned __int64 DAT_143882558;
extern unsigned __int64 DAT_143882560;
extern unsigned __int64 DAT_143882568;
extern unsigned __int64 DAT_143882570;

// dynamic initializer for ShaderDesc_VS_D3D1xFL10X_VPosition3dVertexCxform // src: PDB 1.10.155
__int64 Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VPosition3dVertexCxform()
{
    DAT_1438824d8 = Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dVertexCxform_size;
    DAT_143882538 = 0;
    DAT_143882540 = 0;
    DAT_143882548 = 0;
    DAT_143882550 = 0;
    DAT_143882558 = 0;
    DAT_143882560 = 0;
    DAT_143882568 = 0;
    DAT_143882570 = 0;
    return 0;
}
}   // namespace f4m_142b2bd50

// @f4 0x142b2bd90
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VPosition3dVertexCxformEAlpha''   d3d1x_shaderdescs.cpp:33238
namespace f4m_142b2bda0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dVertexCxformEAlpha_size;
    extern uint32_t DAT_143882598;
    extern uint64_t DAT_143882618;
    extern uint64_t DAT_143882620;
    extern uint64_t DAT_143882628;
    extern uint64_t DAT_143882630;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VPosition3dVertexCxformEAlpha()
{
    DAT_143882598 = Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dVertexCxformEAlpha_size;
    DAT_143882618 = 0;
    DAT_143882620 = 0;
    DAT_143882628 = 0;
    DAT_143882630 = 0;
}
}   // namespace f4m_142b2bda0

// @f4 0x142b2bdc0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VPosition3dVertexEAlpha''   d3d1x_shaderdescs.cpp:33203
namespace f4m_142b2bdd0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dVertexEAlpha_size;
    extern uint32_t DAT_143882418;
    extern uint64_t DAT_143882498;
    extern uint64_t DAT_1438824a0;
    extern uint64_t DAT_1438824a8;
    extern uint64_t DAT_1438824b0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VPosition3dVertexEAlpha()
{
    DAT_143882418 = Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dVertexEAlpha_size;
    DAT_143882498 = 0;
    DAT_1438824a0 = 0;
    DAT_1438824a8 = 0;
    DAT_1438824b0 = 0;
}
}   // namespace f4m_142b2bdd0

// @f4 0x142b2bdf0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VPosition3dYUV''   d3d1x_shaderdescs.cpp:35196
namespace f4m_142b2be00 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTG_size;
extern uint32_t DAT_143887a58;
extern char DAT_143887a98[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VPosition3dYUV()
{
    DAT_143887a58 = Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTG_size;
    memset(DAT_143887a98, 0, 0x60);
}
}   // namespace f4m_142b2be00

// @f4 0x142b2be10
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VPosition3dYUVCxform''   d3d1x_shaderdescs.cpp:35262
namespace f4m_142b2be20 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTGCxform_size;
extern uint32_t DAT_143887d58;
extern char DAT_143887d98[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VPosition3dYUVCxform()
{
    DAT_143887d58 = Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTGCxform_size;
    memset(DAT_143887d98, 0, 0x60);
}
}   // namespace f4m_142b2be20

// @f4 0x142b2be30
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VPosition3dYUVCxformEAlpha''   d3d1x_shaderdescs.cpp:35278
namespace f4m_142b2be40 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTGCxformEAlpha_size;
extern int DAT_143887e18;
extern void* DAT_143887e78;
extern void* DAT_143887e80;
extern void* DAT_143887e88;
extern void* DAT_143887e90;
extern void* DAT_143887e98;
extern void* DAT_143887ea0;
extern void* DAT_143887ea8;
extern void* DAT_143887eb0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VPosition3dYUVCxformEAlpha()
{
    DAT_143887e18 = Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTGCxformEAlpha_size;
    DAT_143887e78 = 0;
    DAT_143887e80 = 0;
    DAT_143887e88 = 0;
    DAT_143887e90 = 0;
    DAT_143887e98 = 0;
    DAT_143887ea0 = 0;
    DAT_143887ea8 = 0;
    DAT_143887eb0 = 0;
    return 0;
}
}   // namespace f4m_142b2be40

// @f4 0x142b2be80
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VPosition3dYUVEAlpha''   d3d1x_shaderdescs.cpp:35228
namespace f4m_142b2be90 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTGEAlpha_size;
extern int DAT_143887bd8;
extern void* DAT_143887c38;
extern void* DAT_143887c40;
extern void* DAT_143887c48;
extern void* DAT_143887c50;
extern void* DAT_143887c58;
extern void* DAT_143887c60;
extern void* DAT_143887c68;
extern void* DAT_143887c70;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VPosition3dYUVEAlpha()
{
    DAT_143887bd8 = Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTGEAlpha_size;
    DAT_143887c38 = 0;
    DAT_143887c40 = 0;
    DAT_143887c48 = 0;
    DAT_143887c50 = 0;
    DAT_143887c58 = 0;
    DAT_143887c60 = 0;
    DAT_143887c68 = 0;
    DAT_143887c70 = 0;
    return 0;
}
}   // namespace f4m_142b2be90

// @f4 0x142b2bed0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VPosition3dYUVEAlphaTexDensity''   d3d1x_shaderdescs.cpp:35245
namespace f4m_142b2bee0 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTGEAlpha_size;
extern int DAT_143887c98;
extern void* DAT_143887cf8;
extern void* DAT_143887d00;
extern void* DAT_143887d08;
extern void* DAT_143887d10;
extern void* DAT_143887d18;
extern void* DAT_143887d20;
extern void* DAT_143887d28;
extern void* DAT_143887d30;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VPosition3dYUVEAlphaTexDensity()
{
    DAT_143887c98 = Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTGEAlpha_size;
    DAT_143887cf8 = 0;
    DAT_143887d00 = 0;
    DAT_143887d08 = 0;
    DAT_143887d10 = 0;
    DAT_143887d18 = 0;
    DAT_143887d20 = 0;
    DAT_143887d28 = 0;
    DAT_143887d30 = 0;
    return 0;
}
}   // namespace f4m_142b2bee0

// @f4 0x142b2bf20
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VPosition3dYUVTexDensity''   d3d1x_shaderdescs.cpp:35212
namespace f4m_142b2bf30 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTG_size;
extern uint32_t DAT_143887b18;
extern char DAT_143887b58[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VPosition3dYUVTexDensity()
{
    DAT_143887b18 = Render_D3D1x_pBinary_D3D1xFL10X_VPosition3dTexTG_size;
    memset(DAT_143887b58, 0, 0x60);
}
}   // namespace f4m_142b2bf30

// @f4 0x142b2bf40
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VSolid''   d3d1x_shaderdescs.cpp:34467
namespace f4m_142b2bf50 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VSolid_size;
extern uint32_t DAT_143885ad8;
extern char DAT_143885b18[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VSolid()
{
    DAT_143885ad8 = Render_D3D1x_pBinary_D3D1xFL10X_VSolid_size;
    memset(DAT_143885b18, 0, 0x60);
}
}   // namespace f4m_142b2bf50

// @f4 0x142b2bf60
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VTexTG''   d3d1x_shaderdescs.cpp:32813
namespace f4m_142b2bf70 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VTexTG_size;
extern uint32_t DAT_1438812d8;
extern char DAT_143881318[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VTexTG()
{
    DAT_1438812d8 = Render_D3D1x_pBinary_D3D1xFL10X_VTexTG_size;
    memset(DAT_143881318, 0, 0x60);
}
}   // namespace f4m_142b2bf70

// @f4 0x142b2bf80
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VTexTGCxform''   d3d1x_shaderdescs.cpp:32879
namespace f4m_142b2bf90 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VTexTGCxform_size;
extern uint32_t DAT_1438815d8;
extern char DAT_143881618[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VTexTGCxform()
{
    DAT_1438815d8 = Render_D3D1x_pBinary_D3D1xFL10X_VTexTGCxform_size;
    memset(DAT_143881618, 0, 0x60);
}
}   // namespace f4m_142b2bf90

// @f4 0x142b2bfa0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VTexTGCxformEAlpha''   d3d1x_shaderdescs.cpp:32895
namespace f4m_142b2bfb0 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VTexTGCxformEAlpha_size;
extern int DAT_143881698;
extern void* DAT_1438816f8;
extern void* DAT_143881700;
extern void* DAT_143881708;
extern void* DAT_143881710;
extern void* DAT_143881718;
extern void* DAT_143881720;
extern void* DAT_143881728;
extern void* DAT_143881730;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VTexTGCxformEAlpha()
{
    DAT_143881698 = Render_D3D1x_pBinary_D3D1xFL10X_VTexTGCxformEAlpha_size;
    DAT_1438816f8 = 0;
    DAT_143881700 = 0;
    DAT_143881708 = 0;
    DAT_143881710 = 0;
    DAT_143881718 = 0;
    DAT_143881720 = 0;
    DAT_143881728 = 0;
    DAT_143881730 = 0;
    return 0;
}
}   // namespace f4m_142b2bfb0

// @f4 0x142b2bff0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VTexTGEAlpha''   d3d1x_shaderdescs.cpp:32845
namespace f4m_142b2c000 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VTexTGEAlpha_size;
extern int DAT_143881458;
extern void* DAT_1438814b8;
extern void* DAT_1438814c0;
extern void* DAT_1438814c8;
extern void* DAT_1438814d0;
extern void* DAT_1438814d8;
extern void* DAT_1438814e0;
extern void* DAT_1438814e8;
extern void* DAT_1438814f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VTexTGEAlpha()
{
    DAT_143881458 = Render_D3D1x_pBinary_D3D1xFL10X_VTexTGEAlpha_size;
    DAT_1438814b8 = 0;
    DAT_1438814c0 = 0;
    DAT_1438814c8 = 0;
    DAT_1438814d0 = 0;
    DAT_1438814d8 = 0;
    DAT_1438814e0 = 0;
    DAT_1438814e8 = 0;
    DAT_1438814f0 = 0;
    return 0;
}
}   // namespace f4m_142b2c000

// @f4 0x142b2c040
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VTexTGEAlphaTexDensity''   d3d1x_shaderdescs.cpp:32862
namespace f4m_142b2c050 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VTexTGEAlpha_size;
extern uint32_t DAT_143881518;
extern void* DAT_143881578;
extern void* DAT_143881580;
extern void* DAT_143881588;
extern void* DAT_143881590;
extern void* DAT_143881598;
extern void* DAT_1438815a0;
extern void* DAT_1438815a8;
extern void* DAT_1438815b0;

// Dynamic initializer: sets the default value and clears the eight slots.
void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VTexTGEAlphaTexDensity()
{
    DAT_143881518 = Render_D3D1x_pBinary_D3D1xFL10X_VTexTGEAlpha_size;
    DAT_143881578 = 0;
    DAT_143881580 = 0;
    DAT_143881588 = 0;
    DAT_143881590 = 0;
    DAT_143881598 = 0;
    DAT_1438815a0 = 0;
    DAT_1438815a8 = 0;
    DAT_1438815b0 = 0;
}
}   // namespace f4m_142b2c050

// @f4 0x142b2c090
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VTexTGTexDensity''   d3d1x_shaderdescs.cpp:32829
namespace f4m_142b2c0a0 {
extern uint32_t DAT_143881398;
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VTexTG_size;
extern uint8_t DAT_1438813d8[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VTexTGTexDensity()
{
    DAT_143881398 = Render_D3D1x_pBinary_D3D1xFL10X_VTexTG_size;
    memset(DAT_1438813d8, 0, sizeof(DAT_1438813d8));
}
}   // namespace f4m_142b2c0a0

// @f4 0x142b2c0b0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VTexTGTexTG''   d3d1x_shaderdescs.cpp:32982
namespace f4m_142b2c0c0 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VTexTGTexTG_size;
extern int DAT_143881a58;
extern void* DAT_143881ab8;
extern void* DAT_143881ac0;
extern void* DAT_143881ac8;
extern void* DAT_143881ad0;
extern void* DAT_143881ad8;
extern void* DAT_143881ae0;
extern void* DAT_143881ae8;
extern void* DAT_143881af0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VTexTGTexTG()
{
    DAT_143881a58 = Render_D3D1x_pBinary_D3D1xFL10X_VTexTGTexTG_size;
    DAT_143881ab8 = 0;
    DAT_143881ac0 = 0;
    DAT_143881ac8 = 0;
    DAT_143881ad0 = 0;
    DAT_143881ad8 = 0;
    DAT_143881ae0 = 0;
    DAT_143881ae8 = 0;
    DAT_143881af0 = 0;
    return 0;
}
}   // namespace f4m_142b2c0c0

// @f4 0x142b2c100
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VTexTGTexTGCxform''   d3d1x_shaderdescs.cpp:33016
namespace f4m_142b2c110 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VTexTGTexTGCxform_size;
extern int DAT_143881bd8;
extern void* DAT_143881c38;
extern void* DAT_143881c40;
extern void* DAT_143881c48;
extern void* DAT_143881c50;
extern void* DAT_143881c58;
extern void* DAT_143881c60;
extern void* DAT_143881c68;
extern void* DAT_143881c70;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VTexTGTexTGCxform()
{
    DAT_143881bd8 = Render_D3D1x_pBinary_D3D1xFL10X_VTexTGTexTGCxform_size;
    DAT_143881c38 = 0;
    DAT_143881c40 = 0;
    DAT_143881c48 = 0;
    DAT_143881c50 = 0;
    DAT_143881c58 = 0;
    DAT_143881c60 = 0;
    DAT_143881c68 = 0;
    DAT_143881c70 = 0;
    return 0;
}
}   // namespace f4m_142b2c110

// @f4 0x142b2c150
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VTexTGTexTGTexDensity''   d3d1x_shaderdescs.cpp:32999
namespace f4m_142b2c160 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VTexTGTexTG_size;
extern int DAT_143881b18;
extern void* DAT_143881b78;
extern void* DAT_143881b80;
extern void* DAT_143881b88;
extern void* DAT_143881b90;
extern void* DAT_143881b98;
extern void* DAT_143881ba0;
extern void* DAT_143881ba8;
extern void* DAT_143881bb0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VTexTGTexTGTexDensity()
{
    DAT_143881b18 = Render_D3D1x_pBinary_D3D1xFL10X_VTexTGTexTG_size;
    DAT_143881b78 = 0;
    DAT_143881b80 = 0;
    DAT_143881b88 = 0;
    DAT_143881b90 = 0;
    DAT_143881b98 = 0;
    DAT_143881ba0 = 0;
    DAT_143881ba8 = 0;
    DAT_143881bb0 = 0;
    return 0;
}
}   // namespace f4m_142b2c160

// @f4 0x142b2c1a0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VTexTGVertex''   d3d1x_shaderdescs.cpp:33033
namespace f4m_142b2c1b0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VTexTGVertex_size;
    extern uint32_t DAT_143881c98;
    extern uint64_t DAT_143881d18;
    extern uint64_t DAT_143881d20;
    extern uint64_t DAT_143881d28;
    extern uint64_t DAT_143881d30;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VTexTGVertex()
{
    DAT_143881c98 = Render_D3D1x_pBinary_D3D1xFL10X_VTexTGVertex_size;
    DAT_143881d18 = 0;
    DAT_143881d20 = 0;
    DAT_143881d28 = 0;
    DAT_143881d30 = 0;
}
}   // namespace f4m_142b2c1b0

// @f4 0x142b2c1d0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VTexTGVertexCxform''   d3d1x_shaderdescs.cpp:33069
namespace f4m_142b2c1e0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VTexTGVertexCxform_size;
    extern uint32_t DAT_143881e18;
    extern uint64_t DAT_143881e98;
    extern uint64_t DAT_143881ea0;
    extern uint64_t DAT_143881ea8;
    extern uint64_t DAT_143881eb0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VTexTGVertexCxform()
{
    DAT_143881e18 = Render_D3D1x_pBinary_D3D1xFL10X_VTexTGVertexCxform_size;
    DAT_143881e98 = 0;
    DAT_143881ea0 = 0;
    DAT_143881ea8 = 0;
    DAT_143881eb0 = 0;
}
}   // namespace f4m_142b2c1e0

// @f4 0x142b2c200
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VTexTGVertexTexDensity''   d3d1x_shaderdescs.cpp:33051
namespace f4m_142b2c210 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VTexTGVertex_size;
    extern uint32_t DAT_143881d58;
    extern uint64_t DAT_143881dd8;
    extern uint64_t DAT_143881de0;
    extern uint64_t DAT_143881de8;
    extern uint64_t DAT_143881df0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VTexTGVertexTexDensity()
{
    DAT_143881d58 = Render_D3D1x_pBinary_D3D1xFL10X_VTexTGVertex_size;
    DAT_143881dd8 = 0;
    DAT_143881de0 = 0;
    DAT_143881de8 = 0;
    DAT_143881df0 = 0;
}
}   // namespace f4m_142b2c210

// @f4 0x142b2c230
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VTexUV''   d3d1x_shaderdescs.cpp:34519
namespace f4m_142b2c240 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VTexUV_size;
extern int DAT_143885d18;
extern void* DAT_143885d78;
extern void* DAT_143885d80;
extern void* DAT_143885d88;
extern void* DAT_143885d90;
extern void* DAT_143885d98;
extern void* DAT_143885da0;
extern void* DAT_143885da8;
extern void* DAT_143885db0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VTexUV()
{
    DAT_143885d18 = Render_D3D1x_pBinary_D3D1xFL10X_VTexUV_size;
    DAT_143885d78 = 0;
    DAT_143885d80 = 0;
    DAT_143885d88 = 0;
    DAT_143885d90 = 0;
    DAT_143885d98 = 0;
    DAT_143885da0 = 0;
    DAT_143885da8 = 0;
    DAT_143885db0 = 0;
    return 0;
}
}   // namespace f4m_142b2c240

// @f4 0x142b2c280
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VTexUVCxform''   d3d1x_shaderdescs.cpp:34553
namespace f4m_142b2c290 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VTexUVCxform_size;
extern int DAT_143885e98;
extern void* DAT_143885ef8;
extern void* DAT_143885f00;
extern void* DAT_143885f08;
extern void* DAT_143885f10;
extern void* DAT_143885f18;
extern void* DAT_143885f20;
extern void* DAT_143885f28;
extern void* DAT_143885f30;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VTexUVCxform()
{
    DAT_143885e98 = Render_D3D1x_pBinary_D3D1xFL10X_VTexUVCxform_size;
    DAT_143885ef8 = 0;
    DAT_143885f00 = 0;
    DAT_143885f08 = 0;
    DAT_143885f10 = 0;
    DAT_143885f18 = 0;
    DAT_143885f20 = 0;
    DAT_143885f28 = 0;
    DAT_143885f30 = 0;
    return 0;
}
}   // namespace f4m_142b2c290

// @f4 0x142b2c2d0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VTexUVTexDensity''   d3d1x_shaderdescs.cpp:34536
namespace f4m_142b2c2e0 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VTexUV_size;
extern int DAT_143885dd8;
extern void* DAT_143885e38;
extern void* DAT_143885e40;
extern void* DAT_143885e48;
extern void* DAT_143885e50;
extern void* DAT_143885e58;
extern void* DAT_143885e60;
extern void* DAT_143885e68;
extern void* DAT_143885e70;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VTexUVTexDensity()
{
    DAT_143885dd8 = Render_D3D1x_pBinary_D3D1xFL10X_VTexUV_size;
    DAT_143885e38 = 0;
    DAT_143885e40 = 0;
    DAT_143885e48 = 0;
    DAT_143885e50 = 0;
    DAT_143885e58 = 0;
    DAT_143885e60 = 0;
    DAT_143885e68 = 0;
    DAT_143885e70 = 0;
    return 0;
}
}   // namespace f4m_142b2c2e0

// @f4 0x142b2c320
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VText''   d3d1x_shaderdescs.cpp:34483
namespace f4m_142b2c330 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VText_size;
    extern uint32_t DAT_143885b98;
    extern uint64_t DAT_143885c18;
    extern uint64_t DAT_143885c20;
    extern uint64_t DAT_143885c28;
    extern uint64_t DAT_143885c30;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VText()
{
    DAT_143885b98 = Render_D3D1x_pBinary_D3D1xFL10X_VText_size;
    DAT_143885c18 = 0;
    DAT_143885c20 = 0;
    DAT_143885c28 = 0;
    DAT_143885c30 = 0;
}
}   // namespace f4m_142b2c330

// @f4 0x142b2c350
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VTextTexDensity''   d3d1x_shaderdescs.cpp:34501
namespace f4m_142b2c360 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VText_size;
    extern uint32_t DAT_143885c58;
    extern uint64_t DAT_143885cd8;
    extern uint64_t DAT_143885ce0;
    extern uint64_t DAT_143885ce8;
    extern uint64_t DAT_143885cf0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VTextTexDensity()
{
    DAT_143885c58 = Render_D3D1x_pBinary_D3D1xFL10X_VText_size;
    DAT_143885cd8 = 0;
    DAT_143885ce0 = 0;
    DAT_143885ce8 = 0;
    DAT_143885cf0 = 0;
}
}   // namespace f4m_142b2c360

// @f4 0x142b2c380
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VVertex''   d3d1x_shaderdescs.cpp:32912
namespace f4m_142b2c390 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VVertex_size;
extern int DAT_143881758;
extern void* DAT_1438817b8;
extern void* DAT_1438817c0;
extern void* DAT_1438817c8;
extern void* DAT_1438817d0;
extern void* DAT_1438817d8;
extern void* DAT_1438817e0;
extern void* DAT_1438817e8;
extern void* DAT_1438817f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VVertex()
{
    DAT_143881758 = Render_D3D1x_pBinary_D3D1xFL10X_VVertex_size;
    DAT_1438817b8 = 0;
    DAT_1438817c0 = 0;
    DAT_1438817c8 = 0;
    DAT_1438817d0 = 0;
    DAT_1438817d8 = 0;
    DAT_1438817e0 = 0;
    DAT_1438817e8 = 0;
    DAT_1438817f0 = 0;
    return 0;
}
}   // namespace f4m_142b2c390

// @f4 0x142b2c3d0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VVertexCxform''   d3d1x_shaderdescs.cpp:32947
namespace f4m_142b2c3e0 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VVertexCxform_size;
extern int DAT_1438818d8;
extern void* DAT_143881938;
extern void* DAT_143881940;
extern void* DAT_143881948;
extern void* DAT_143881950;
extern void* DAT_143881958;
extern void* DAT_143881960;
extern void* DAT_143881968;
extern void* DAT_143881970;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VVertexCxform()
{
    DAT_1438818d8 = Render_D3D1x_pBinary_D3D1xFL10X_VVertexCxform_size;
    DAT_143881938 = 0;
    DAT_143881940 = 0;
    DAT_143881948 = 0;
    DAT_143881950 = 0;
    DAT_143881958 = 0;
    DAT_143881960 = 0;
    DAT_143881968 = 0;
    DAT_143881970 = 0;
    return 0;
}
}   // namespace f4m_142b2c3e0

// @f4 0x142b2c420
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VVertexCxformEAlpha''   d3d1x_shaderdescs.cpp:32964
namespace f4m_142b2c430 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VVertexCxformEAlpha_size;
    extern uint32_t DAT_143881998;
    extern uint64_t DAT_143881a18;
    extern uint64_t DAT_143881a20;
    extern uint64_t DAT_143881a28;
    extern uint64_t DAT_143881a30;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VVertexCxformEAlpha()
{
    DAT_143881998 = Render_D3D1x_pBinary_D3D1xFL10X_VVertexCxformEAlpha_size;
    DAT_143881a18 = 0;
    DAT_143881a20 = 0;
    DAT_143881a28 = 0;
    DAT_143881a30 = 0;
}
}   // namespace f4m_142b2c430

// @f4 0x142b2c450
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VVertexEAlpha''   d3d1x_shaderdescs.cpp:32929
namespace f4m_142b2c460 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VVertexEAlpha_size;
    extern uint32_t DAT_143881818;
    extern uint64_t DAT_143881898;
    extern uint64_t DAT_1438818a0;
    extern uint64_t DAT_1438818a8;
    extern uint64_t DAT_1438818b0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VVertexEAlpha()
{
    DAT_143881818 = Render_D3D1x_pBinary_D3D1xFL10X_VVertexEAlpha_size;
    DAT_143881898 = 0;
    DAT_1438818a0 = 0;
    DAT_1438818a8 = 0;
    DAT_1438818b0 = 0;
}
}   // namespace f4m_142b2c460

// @f4 0x142b2c480
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VYUV''   d3d1x_shaderdescs.cpp:35097
namespace f4m_142b2c490 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VTexTG_size;
extern uint32_t DAT_1438875d8;
extern char DAT_143887618[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VYUV()
{
    DAT_1438875d8 = Render_D3D1x_pBinary_D3D1xFL10X_VTexTG_size;
    memset(DAT_143887618, 0, 0x60);
}
}   // namespace f4m_142b2c490

// @f4 0x142b2c4a0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VYUVCxform''   d3d1x_shaderdescs.cpp:35163
namespace f4m_142b2c4b0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VTexTGCxform_size;
extern uint32_t DAT_1438878d8;
extern char DAT_143887918[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VYUVCxform()
{
    DAT_1438878d8 = Render_D3D1x_pBinary_D3D1xFL10X_VTexTGCxform_size;
    memset(DAT_143887918, 0, 0x60);
}
}   // namespace f4m_142b2c4b0

// @f4 0x142b2c4c0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VYUVCxformEAlpha''   d3d1x_shaderdescs.cpp:35179
namespace f4m_142b2c4d0 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VTexTGCxformEAlpha_size;
extern int DAT_143887998;
extern void* DAT_1438879f8;
extern void* DAT_143887a00;
extern void* DAT_143887a08;
extern void* DAT_143887a10;
extern void* DAT_143887a18;
extern void* DAT_143887a20;
extern void* DAT_143887a28;
extern void* DAT_143887a30;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VYUVCxformEAlpha()
{
    DAT_143887998 = Render_D3D1x_pBinary_D3D1xFL10X_VTexTGCxformEAlpha_size;
    DAT_1438879f8 = 0;
    DAT_143887a00 = 0;
    DAT_143887a08 = 0;
    DAT_143887a10 = 0;
    DAT_143887a18 = 0;
    DAT_143887a20 = 0;
    DAT_143887a28 = 0;
    DAT_143887a30 = 0;
    return 0;
}
}   // namespace f4m_142b2c4d0

// @f4 0x142b2c510
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VYUVEAlpha''   d3d1x_shaderdescs.cpp:35129
namespace f4m_142b2c520 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VTexTGEAlpha_size;
extern int DAT_143887758;
extern void* DAT_1438877b8;
extern void* DAT_1438877c0;
extern void* DAT_1438877c8;
extern void* DAT_1438877d0;
extern void* DAT_1438877d8;
extern void* DAT_1438877e0;
extern void* DAT_1438877e8;
extern void* DAT_1438877f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VYUVEAlpha()
{
    DAT_143887758 = Render_D3D1x_pBinary_D3D1xFL10X_VTexTGEAlpha_size;
    DAT_1438877b8 = 0;
    DAT_1438877c0 = 0;
    DAT_1438877c8 = 0;
    DAT_1438877d0 = 0;
    DAT_1438877d8 = 0;
    DAT_1438877e0 = 0;
    DAT_1438877e8 = 0;
    DAT_1438877f0 = 0;
    return 0;
}
}   // namespace f4m_142b2c520

// @f4 0x142b2c560
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VYUVEAlphaTexDensity''   d3d1x_shaderdescs.cpp:35146
namespace f4m_142b2c570 {
extern int Render_D3D1x_pBinary_D3D1xFL10X_VTexTGEAlpha_size;
extern int DAT_143887818;
extern void* DAT_143887878;
extern void* DAT_143887880;
extern void* DAT_143887888;
extern void* DAT_143887890;
extern void* DAT_143887898;
extern void* DAT_1438878a0;
extern void* DAT_1438878a8;
extern void* DAT_1438878b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VYUVEAlphaTexDensity()
{
    DAT_143887818 = Render_D3D1x_pBinary_D3D1xFL10X_VTexTGEAlpha_size;
    DAT_143887878 = 0;
    DAT_143887880 = 0;
    DAT_143887888 = 0;
    DAT_143887890 = 0;
    DAT_143887898 = 0;
    DAT_1438878a0 = 0;
    DAT_1438878a8 = 0;
    DAT_1438878b0 = 0;
    return 0;
}
}   // namespace f4m_142b2c570

// @f4 0x142b2c5b0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL10X_VYUVTexDensity''   d3d1x_shaderdescs.cpp:35113
namespace f4m_142b2c5c0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL10X_VTexTG_size;
extern uint32_t DAT_143887698;
extern char DAT_1438876d8[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL10X_VYUVTexDensity()
{
    DAT_143887698 = Render_D3D1x_pBinary_D3D1xFL10X_VTexTG_size;
    memset(DAT_1438876d8, 0, 0x60);
}
}   // namespace f4m_142b2c5c0

// @f4 0x142b2c5d0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dSolid''   d3d1x_shaderdescs.cpp:38060
namespace f4m_142b2c5e0 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dSolid_size;
extern int DAT_14388e898;
extern void* DAT_14388e8f8;
extern void* DAT_14388e900;
extern void* DAT_14388e908;
extern void* DAT_14388e910;
extern void* DAT_14388e918;
extern void* DAT_14388e920;
extern void* DAT_14388e928;
extern void* DAT_14388e930;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dSolid()
{
    DAT_14388e898 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dSolid_size;
    DAT_14388e8f8 = 0;
    DAT_14388e900 = 0;
    DAT_14388e908 = 0;
    DAT_14388e910 = 0;
    DAT_14388e918 = 0;
    DAT_14388e920 = 0;
    DAT_14388e928 = 0;
    DAT_14388e930 = 0;
    return 0;
}
}   // namespace f4m_142b2c5e0

// @f4 0x142b2c620
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dTexTG''   d3d1x_shaderdescs.cpp:36918
namespace f4m_142b2c630 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTG_size;
extern int DAT_14388b718;
extern void* DAT_14388b778;
extern void* DAT_14388b780;
extern void* DAT_14388b788;
extern void* DAT_14388b790;
extern void* DAT_14388b798;
extern void* DAT_14388b7a0;
extern void* DAT_14388b7a8;
extern void* DAT_14388b7b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dTexTG()
{
    DAT_14388b718 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTG_size;
    DAT_14388b778 = 0;
    DAT_14388b780 = 0;
    DAT_14388b788 = 0;
    DAT_14388b790 = 0;
    DAT_14388b798 = 0;
    DAT_14388b7a0 = 0;
    DAT_14388b7a8 = 0;
    DAT_14388b7b0 = 0;
    return 0;
}
}   // namespace f4m_142b2c630

// @f4 0x142b2c670
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dTexTGCxform''   d3d1x_shaderdescs.cpp:36986
namespace f4m_142b2c680 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTGCxform_size;
extern int DAT_14388ba18;
extern void* DAT_14388ba78;
extern void* DAT_14388ba80;
extern void* DAT_14388ba88;
extern void* DAT_14388ba90;
extern void* DAT_14388ba98;
extern void* DAT_14388baa0;
extern void* DAT_14388baa8;
extern void* DAT_14388bab0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dTexTGCxform()
{
    DAT_14388ba18 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTGCxform_size;
    DAT_14388ba78 = 0;
    DAT_14388ba80 = 0;
    DAT_14388ba88 = 0;
    DAT_14388ba90 = 0;
    DAT_14388ba98 = 0;
    DAT_14388baa0 = 0;
    DAT_14388baa8 = 0;
    DAT_14388bab0 = 0;
    return 0;
}
}   // namespace f4m_142b2c680

// @f4 0x142b2c6c0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dTexTGCxformEAlpha''   d3d1x_shaderdescs.cpp:37003
namespace f4m_142b2c6d0 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTGCxformEAlpha_size;
extern int DAT_14388bad8;
extern void* DAT_14388bb38;
extern void* DAT_14388bb40;
extern void* DAT_14388bb48;
extern void* DAT_14388bb50;
extern void* DAT_14388bb58;
extern void* DAT_14388bb60;
extern void* DAT_14388bb68;
extern void* DAT_14388bb70;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dTexTGCxformEAlpha()
{
    DAT_14388bad8 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTGCxformEAlpha_size;
    DAT_14388bb38 = 0;
    DAT_14388bb40 = 0;
    DAT_14388bb48 = 0;
    DAT_14388bb50 = 0;
    DAT_14388bb58 = 0;
    DAT_14388bb60 = 0;
    DAT_14388bb68 = 0;
    DAT_14388bb70 = 0;
    return 0;
}
}   // namespace f4m_142b2c6d0

// @f4 0x142b2c710
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dTexTGEAlpha''   d3d1x_shaderdescs.cpp:36952
namespace f4m_142b2c720 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTGEAlpha_size;
extern int DAT_14388b898;
extern void* DAT_14388b8f8;
extern void* DAT_14388b900;
extern void* DAT_14388b908;
extern void* DAT_14388b910;
extern void* DAT_14388b918;
extern void* DAT_14388b920;
extern void* DAT_14388b928;
extern void* DAT_14388b930;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dTexTGEAlpha()
{
    DAT_14388b898 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTGEAlpha_size;
    DAT_14388b8f8 = 0;
    DAT_14388b900 = 0;
    DAT_14388b908 = 0;
    DAT_14388b910 = 0;
    DAT_14388b918 = 0;
    DAT_14388b920 = 0;
    DAT_14388b928 = 0;
    DAT_14388b930 = 0;
    return 0;
}
}   // namespace f4m_142b2c720

// @f4 0x142b2c760
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dTexTGEAlphaTexDensity''   d3d1x_shaderdescs.cpp:36969
namespace f4m_142b2c770 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTGEAlpha_size;
extern int DAT_14388b958;
extern void* DAT_14388b9b8;
extern void* DAT_14388b9c0;
extern void* DAT_14388b9c8;
extern void* DAT_14388b9d0;
extern void* DAT_14388b9d8;
extern void* DAT_14388b9e0;
extern void* DAT_14388b9e8;
extern void* DAT_14388b9f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dTexTGEAlphaTexDensity()
{
    DAT_14388b958 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTGEAlpha_size;
    DAT_14388b9b8 = 0;
    DAT_14388b9c0 = 0;
    DAT_14388b9c8 = 0;
    DAT_14388b9d0 = 0;
    DAT_14388b9d8 = 0;
    DAT_14388b9e0 = 0;
    DAT_14388b9e8 = 0;
    DAT_14388b9f0 = 0;
    return 0;
}
}   // namespace f4m_142b2c770

// @f4 0x142b2c7b0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dTexTGTexDensity''   d3d1x_shaderdescs.cpp:36935
namespace f4m_142b2c7c0 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTG_size;
extern int DAT_14388b7d8;
extern void* DAT_14388b838;
extern void* DAT_14388b840;
extern void* DAT_14388b848;
extern void* DAT_14388b850;
extern void* DAT_14388b858;
extern void* DAT_14388b860;
extern void* DAT_14388b868;
extern void* DAT_14388b870;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dTexTGTexDensity()
{
    DAT_14388b7d8 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTG_size;
    DAT_14388b838 = 0;
    DAT_14388b840 = 0;
    DAT_14388b848 = 0;
    DAT_14388b850 = 0;
    DAT_14388b858 = 0;
    DAT_14388b860 = 0;
    DAT_14388b868 = 0;
    DAT_14388b870 = 0;
    return 0;
}
}   // namespace f4m_142b2c7c0

// @f4 0x142b2c800
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dTexTGTexTG''   d3d1x_shaderdescs.cpp:37092
namespace f4m_142b2c810 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTGTexTG_size;
extern int DAT_14388be98;
extern void* DAT_14388bef8;
extern void* DAT_14388bf00;
extern void* DAT_14388bf08;
extern void* DAT_14388bf10;
extern void* DAT_14388bf18;
extern void* DAT_14388bf20;
extern void* DAT_14388bf28;
extern void* DAT_14388bf30;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dTexTGTexTG()
{
    DAT_14388be98 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTGTexTG_size;
    DAT_14388bef8 = 0;
    DAT_14388bf00 = 0;
    DAT_14388bf08 = 0;
    DAT_14388bf10 = 0;
    DAT_14388bf18 = 0;
    DAT_14388bf20 = 0;
    DAT_14388bf28 = 0;
    DAT_14388bf30 = 0;
    return 0;
}
}   // namespace f4m_142b2c810

// @f4 0x142b2c850
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dTexTGTexTGCxform''   d3d1x_shaderdescs.cpp:37126
namespace f4m_142b2c860 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTGTexTGCxform_size;
extern int DAT_14388c018;
extern void* DAT_14388c078;
extern void* DAT_14388c080;
extern void* DAT_14388c088;
extern void* DAT_14388c090;
extern void* DAT_14388c098;
extern void* DAT_14388c0a0;
extern void* DAT_14388c0a8;
extern void* DAT_14388c0b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dTexTGTexTGCxform()
{
    DAT_14388c018 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTGTexTGCxform_size;
    DAT_14388c078 = 0;
    DAT_14388c080 = 0;
    DAT_14388c088 = 0;
    DAT_14388c090 = 0;
    DAT_14388c098 = 0;
    DAT_14388c0a0 = 0;
    DAT_14388c0a8 = 0;
    DAT_14388c0b0 = 0;
    return 0;
}
}   // namespace f4m_142b2c860

// @f4 0x142b2c8a0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dTexTGTexTGTexDensity''   d3d1x_shaderdescs.cpp:37109
namespace f4m_142b2c8b0 {
// The slots this reset touches: one status dword copied from a source dword, and a run of
// eight pointer slots cleared to nothing.
extern unsigned int Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTGTexTG_size;
extern unsigned int DAT_14388bf58;
extern void* DAT_14388bfb8;
extern void* DAT_14388bfc0;
extern void* DAT_14388bfc8;
extern void* DAT_14388bfd0;
extern void* DAT_14388bfd8;
extern void* DAT_14388bfe0;
extern void* DAT_14388bfe8;
extern void* DAT_14388bff0;

// Snapshots the current status dword and clears the eight slot pointers.
void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dTexTGTexTGTexDensity(void) {
    DAT_14388bf58 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTGTexTG_size;
    DAT_14388bfb8 = 0;
    DAT_14388bfc0 = 0;
    DAT_14388bfc8 = 0;
    DAT_14388bfd0 = 0;
    DAT_14388bfd8 = 0;
    DAT_14388bfe0 = 0;
    DAT_14388bfe8 = 0;
    DAT_14388bff0 = 0;
}
}   // namespace f4m_142b2c8b0

// @f4 0x142b2c8f0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dTexTGVertex''   d3d1x_shaderdescs.cpp:37143
namespace f4m_142b2c900 {
struct RegistryEntry;

extern const uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTGVertex_size;
extern uint32_t DAT_14388c0d8;
extern RegistryEntry* DAT_14388c158;
extern RegistryEntry* DAT_14388c160;
extern RegistryEntry* DAT_14388c168;
extern RegistryEntry* DAT_14388c170;

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dTexTGVertex()
{
    DAT_14388c0d8 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTGVertex_size;
    DAT_14388c158 = 0;
    DAT_14388c160 = 0;
    DAT_14388c168 = 0;
    DAT_14388c170 = 0;
}
}   // namespace f4m_142b2c900

// @f4 0x142b2c920
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dTexTGVertexCxform''   d3d1x_shaderdescs.cpp:37179
namespace f4m_142b2c930 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTGVertexCxform_size;
    extern uint32_t DAT_14388c258;
    extern uint64_t DAT_14388c2d8;
    extern uint64_t DAT_14388c2e0;
    extern uint64_t DAT_14388c2e8;
    extern uint64_t DAT_14388c2f0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dTexTGVertexCxform()
{
    DAT_14388c258 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTGVertexCxform_size;
    DAT_14388c2d8 = 0;
    DAT_14388c2e0 = 0;
    DAT_14388c2e8 = 0;
    DAT_14388c2f0 = 0;
}
}   // namespace f4m_142b2c930

// @f4 0x142b2c950
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dTexTGVertexTexDensity''   d3d1x_shaderdescs.cpp:37161
namespace f4m_142b2c960 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTGVertex_size;
    extern uint32_t DAT_14388c198;
    extern uint64_t DAT_14388c218;
    extern uint64_t DAT_14388c220;
    extern uint64_t DAT_14388c228;
    extern uint64_t DAT_14388c230;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dTexTGVertexTexDensity()
{
    DAT_14388c198 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTGVertex_size;
    DAT_14388c218 = 0;
    DAT_14388c220 = 0;
    DAT_14388c228 = 0;
    DAT_14388c230 = 0;
}
}   // namespace f4m_142b2c960

// @f4 0x142b2c980
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dTexUV''   d3d1x_shaderdescs.cpp:38115
namespace f4m_142b2c990 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexUV_size;
    extern uint32_t DAT_14388ead8;
    extern uint64_t DAT_14388eb58;
    extern uint64_t DAT_14388eb60;
    extern uint64_t DAT_14388eb68;
    extern uint64_t DAT_14388eb70;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dTexUV()
{
    DAT_14388ead8 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexUV_size;
    DAT_14388eb58 = 0;
    DAT_14388eb60 = 0;
    DAT_14388eb68 = 0;
    DAT_14388eb70 = 0;
}
}   // namespace f4m_142b2c990

// @f4 0x142b2c9b0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dTexUVCxform''   d3d1x_shaderdescs.cpp:38151
namespace f4m_142b2c9c0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexUVCxform_size;
    extern uint32_t DAT_14388ec58;
    extern uint64_t DAT_14388ecd8;
    extern uint64_t DAT_14388ece0;
    extern uint64_t DAT_14388ece8;
    extern uint64_t DAT_14388ecf0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dTexUVCxform()
{
    DAT_14388ec58 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexUVCxform_size;
    DAT_14388ecd8 = 0;
    DAT_14388ece0 = 0;
    DAT_14388ece8 = 0;
    DAT_14388ecf0 = 0;
}
}   // namespace f4m_142b2c9c0

// @f4 0x142b2c9e0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dTexUVTexDensity''   d3d1x_shaderdescs.cpp:38133
namespace f4m_142b2c9f0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexUV_size;
    extern uint32_t DAT_14388eb98;
    extern uint64_t DAT_14388ec18;
    extern uint64_t DAT_14388ec20;
    extern uint64_t DAT_14388ec28;
    extern uint64_t DAT_14388ec30;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dTexUVTexDensity()
{
    DAT_14388eb98 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexUV_size;
    DAT_14388ec18 = 0;
    DAT_14388ec20 = 0;
    DAT_14388ec28 = 0;
    DAT_14388ec30 = 0;
}
}   // namespace f4m_142b2c9f0

// @f4 0x142b2ca30
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dVertex''   d3d1x_shaderdescs.cpp:37020
namespace f4m_142b2ca40 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dVertex_size;
    extern uint32_t DAT_14388bb98;
    extern uint64_t DAT_14388bc18;
    extern uint64_t DAT_14388bc20;
    extern uint64_t DAT_14388bc28;
    extern uint64_t DAT_14388bc30;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dVertex()
{
    DAT_14388bb98 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dVertex_size;
    DAT_14388bc18 = 0;
    DAT_14388bc20 = 0;
    DAT_14388bc28 = 0;
    DAT_14388bc30 = 0;
}
}   // namespace f4m_142b2ca40

// @f4 0x142b2ca60
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dVertexCxform''   d3d1x_shaderdescs.cpp:37056
namespace f4m_142b2ca70 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dVertexCxform_size;
    extern uint32_t DAT_14388bd18;
    extern uint64_t DAT_14388bd98;
    extern uint64_t DAT_14388bda0;
    extern uint64_t DAT_14388bda8;
    extern uint64_t DAT_14388bdb0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dVertexCxform()
{
    DAT_14388bd18 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dVertexCxform_size;
    DAT_14388bd98 = 0;
    DAT_14388bda0 = 0;
    DAT_14388bda8 = 0;
    DAT_14388bdb0 = 0;
}
}   // namespace f4m_142b2ca70

// @f4 0x142b2ca90
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dVertexCxformEAlpha''   d3d1x_shaderdescs.cpp:37074
namespace f4m_142b2caa0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dVertexCxformEAlpha_size;
    extern uint32_t DAT_14388bdd8;
    extern uint64_t DAT_14388be58;
    extern uint64_t DAT_14388be60;
    extern uint64_t DAT_14388be68;
    extern uint64_t DAT_14388be70;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dVertexCxformEAlpha()
{
    DAT_14388bdd8 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dVertexCxformEAlpha_size;
    DAT_14388be58 = 0;
    DAT_14388be60 = 0;
    DAT_14388be68 = 0;
    DAT_14388be70 = 0;
}
}   // namespace f4m_142b2caa0

// @f4 0x142b2cac0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dVertexEAlpha''   d3d1x_shaderdescs.cpp:37038
namespace f4m_142b2cad0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dVertexEAlpha_size;
    extern uint32_t DAT_14388bc58;
    extern uint64_t DAT_14388bcd8;
    extern uint64_t DAT_14388bce0;
    extern uint64_t DAT_14388bce8;
    extern uint64_t DAT_14388bcf0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dVertexEAlpha()
{
    DAT_14388bc58 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dVertexEAlpha_size;
    DAT_14388bcd8 = 0;
    DAT_14388bce0 = 0;
    DAT_14388bce8 = 0;
    DAT_14388bcf0 = 0;
}
}   // namespace f4m_142b2cad0

// @f4 0x142b2caf0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dYUV''   d3d1x_shaderdescs.cpp:38675
namespace f4m_142b2cb00 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTG_size;
extern int DAT_143890398;
extern void* DAT_1438903f8;
extern void* DAT_143890400;
extern void* DAT_143890408;
extern void* DAT_143890410;
extern void* DAT_143890418;
extern void* DAT_143890420;
extern void* DAT_143890428;
extern void* DAT_143890430;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dYUV()
{
    DAT_143890398 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTG_size;
    DAT_1438903f8 = 0;
    DAT_143890400 = 0;
    DAT_143890408 = 0;
    DAT_143890410 = 0;
    DAT_143890418 = 0;
    DAT_143890420 = 0;
    DAT_143890428 = 0;
    DAT_143890430 = 0;
    return 0;
}
}   // namespace f4m_142b2cb00

// @f4 0x142b2cb40
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dYUVCxform''   d3d1x_shaderdescs.cpp:38743
namespace f4m_142b2cb50 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTGCxform_size;
extern int DAT_143890698;
extern void* DAT_1438906f8;
extern void* DAT_143890700;
extern void* DAT_143890708;
extern void* DAT_143890710;
extern void* DAT_143890718;
extern void* DAT_143890720;
extern void* DAT_143890728;
extern void* DAT_143890730;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dYUVCxform()
{
    DAT_143890698 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTGCxform_size;
    DAT_1438906f8 = 0;
    DAT_143890700 = 0;
    DAT_143890708 = 0;
    DAT_143890710 = 0;
    DAT_143890718 = 0;
    DAT_143890720 = 0;
    DAT_143890728 = 0;
    DAT_143890730 = 0;
    return 0;
}
}   // namespace f4m_142b2cb50

// @f4 0x142b2cb90
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dYUVCxformEAlpha''   d3d1x_shaderdescs.cpp:38760
namespace f4m_142b2cba0 {
extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTGCxformEAlpha_size;
extern uint32_t DAT_143890758;
extern void* DAT_1438907b8[8];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dYUVCxformEAlpha()
{
    DAT_143890758 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTGCxformEAlpha_size;
    for (size_t slot = 0; slot < 8; ++slot)
        DAT_1438907b8[slot] = 0;
}
}   // namespace f4m_142b2cba0

// @f4 0x142b2cbe0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dYUVEAlpha''   d3d1x_shaderdescs.cpp:38709
namespace f4m_142b2cbf0 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTGEAlpha_size;
extern int DAT_143890518;
extern void* DAT_143890578;
extern void* DAT_143890580;
extern void* DAT_143890588;
extern void* DAT_143890590;
extern void* DAT_143890598;
extern void* DAT_1438905a0;
extern void* DAT_1438905a8;
extern void* DAT_1438905b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dYUVEAlpha()
{
    DAT_143890518 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTGEAlpha_size;
    DAT_143890578 = 0;
    DAT_143890580 = 0;
    DAT_143890588 = 0;
    DAT_143890590 = 0;
    DAT_143890598 = 0;
    DAT_1438905a0 = 0;
    DAT_1438905a8 = 0;
    DAT_1438905b0 = 0;
    return 0;
}
}   // namespace f4m_142b2cbf0

// @f4 0x142b2cc30
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dYUVEAlphaTexDensity''   d3d1x_shaderdescs.cpp:38726
namespace f4m_142b2cc40 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTGEAlpha_size;
extern int DAT_1438905d8;
extern void* DAT_143890638;
extern void* DAT_143890640;
extern void* DAT_143890648;
extern void* DAT_143890650;
extern void* DAT_143890658;
extern void* DAT_143890660;
extern void* DAT_143890668;
extern void* DAT_143890670;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dYUVEAlphaTexDensity()
{
    DAT_1438905d8 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTGEAlpha_size;
    DAT_143890638 = 0;
    DAT_143890640 = 0;
    DAT_143890648 = 0;
    DAT_143890650 = 0;
    DAT_143890658 = 0;
    DAT_143890660 = 0;
    DAT_143890668 = 0;
    DAT_143890670 = 0;
    return 0;
}
}   // namespace f4m_142b2cc40

// @f4 0x142b2cc80
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dYUVTexDensity''   d3d1x_shaderdescs.cpp:38692
namespace f4m_142b2cc90 {
extern const unsigned Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTG_size;
extern unsigned DAT_143890458;
extern unsigned __int64 DAT_1438904b8;
extern unsigned __int64 DAT_1438904c0;
extern unsigned __int64 DAT_1438904c8;
extern unsigned __int64 DAT_1438904d0;
extern unsigned __int64 DAT_1438904d8;
extern unsigned __int64 DAT_1438904e0;
extern unsigned __int64 DAT_1438904e8;
extern unsigned __int64 DAT_1438904f0;

// Dynamic initializer for the VS_D3D1xFL11X_VBatchPosition3dYUVTexDensity shader descriptor.
// src: PDB 1.10.155
__int64 Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchPosition3dYUVTexDensity()
{
    DAT_143890458 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchPosition3dTexTG_size;
    unsigned __int64 emptyAttribute = 0;
    DAT_1438904b8 = emptyAttribute;
    DAT_1438904c0 = emptyAttribute;
    DAT_1438904c8 = emptyAttribute;
    DAT_1438904d0 = emptyAttribute;
    DAT_1438904d8 = emptyAttribute;
    DAT_1438904e0 = emptyAttribute;
    DAT_1438904e8 = emptyAttribute;
    DAT_1438904f0 = emptyAttribute;
    return 0;
}
}   // namespace f4m_142b2cc90

// @f4 0x142b2ccd0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchSolid''   d3d1x_shaderdescs.cpp:37951
namespace f4m_142b2cce0 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VBatchSolid_size;
extern int DAT_14388e418;
extern void* DAT_14388e478;
extern void* DAT_14388e480;
extern void* DAT_14388e488;
extern void* DAT_14388e490;
extern void* DAT_14388e498;
extern void* DAT_14388e4a0;
extern void* DAT_14388e4a8;
extern void* DAT_14388e4b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchSolid()
{
    DAT_14388e418 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchSolid_size;
    DAT_14388e478 = 0;
    DAT_14388e480 = 0;
    DAT_14388e488 = 0;
    DAT_14388e490 = 0;
    DAT_14388e498 = 0;
    DAT_14388e4a0 = 0;
    DAT_14388e4a8 = 0;
    DAT_14388e4b0 = 0;
    return 0;
}
}   // namespace f4m_142b2cce0

// @f4 0x142b2cd20
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchTexTG''   d3d1x_shaderdescs.cpp:36639
namespace f4m_142b2cd30 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTG_size;
extern int DAT_14388ab18;
extern void* DAT_14388ab78;
extern void* DAT_14388ab80;
extern void* DAT_14388ab88;
extern void* DAT_14388ab90;
extern void* DAT_14388ab98;
extern void* DAT_14388aba0;
extern void* DAT_14388aba8;
extern void* DAT_14388abb0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchTexTG()
{
    DAT_14388ab18 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTG_size;
    DAT_14388ab78 = 0;
    DAT_14388ab80 = 0;
    DAT_14388ab88 = 0;
    DAT_14388ab90 = 0;
    DAT_14388ab98 = 0;
    DAT_14388aba0 = 0;
    DAT_14388aba8 = 0;
    DAT_14388abb0 = 0;
    return 0;
}
}   // namespace f4m_142b2cd30

// @f4 0x142b2cd70
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchTexTGCxform''   d3d1x_shaderdescs.cpp:36707
namespace f4m_142b2cd80 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTGCxform_size;
extern int DAT_14388ae18;
extern void* DAT_14388ae78;
extern void* DAT_14388ae80;
extern void* DAT_14388ae88;
extern void* DAT_14388ae90;
extern void* DAT_14388ae98;
extern void* DAT_14388aea0;
extern void* DAT_14388aea8;
extern void* DAT_14388aeb0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchTexTGCxform()
{
    DAT_14388ae18 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTGCxform_size;
    DAT_14388ae78 = 0;
    DAT_14388ae80 = 0;
    DAT_14388ae88 = 0;
    DAT_14388ae90 = 0;
    DAT_14388ae98 = 0;
    DAT_14388aea0 = 0;
    DAT_14388aea8 = 0;
    DAT_14388aeb0 = 0;
    return 0;
}
}   // namespace f4m_142b2cd80

// @f4 0x142b2cdc0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchTexTGCxformEAlpha''   d3d1x_shaderdescs.cpp:36724
namespace f4m_142b2cdd0 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTGCxformEAlpha_size;
extern int DAT_14388aed8;
extern void* DAT_14388af38;
extern void* DAT_14388af40;
extern void* DAT_14388af48;
extern void* DAT_14388af50;
extern void* DAT_14388af58;
extern void* DAT_14388af60;
extern void* DAT_14388af68;
extern void* DAT_14388af70;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchTexTGCxformEAlpha()
{
    DAT_14388aed8 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTGCxformEAlpha_size;
    DAT_14388af38 = 0;
    DAT_14388af40 = 0;
    DAT_14388af48 = 0;
    DAT_14388af50 = 0;
    DAT_14388af58 = 0;
    DAT_14388af60 = 0;
    DAT_14388af68 = 0;
    DAT_14388af70 = 0;
    return 0;
}
}   // namespace f4m_142b2cdd0

// @f4 0x142b2ce10
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchTexTGEAlpha''   d3d1x_shaderdescs.cpp:36673
namespace f4m_142b2ce20 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTGEAlpha_size;
extern uint32_t DAT_14388ac98;

extern void* DAT_14388acf8;
extern void* DAT_14388ad00;
extern void* DAT_14388ad08;
extern void* DAT_14388ad10;
extern void* DAT_14388ad18;
extern void* DAT_14388ad20;
extern void* DAT_14388ad28;
extern void* DAT_14388ad30;

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchTexTGEAlpha()
{
    DAT_14388ac98 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTGEAlpha_size;
    DAT_14388acf8 = nullptr;
    DAT_14388ad00 = nullptr;
    DAT_14388ad08 = nullptr;
    DAT_14388ad10 = nullptr;
    DAT_14388ad18 = nullptr;
    DAT_14388ad20 = nullptr;
    DAT_14388ad28 = nullptr;
    DAT_14388ad30 = nullptr;
}
}   // namespace f4m_142b2ce20

// @f4 0x142b2ce60
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchTexTGEAlphaTexDensity''   d3d1x_shaderdescs.cpp:36690
namespace f4m_142b2ce70 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTGEAlpha_size;
extern int DAT_14388ad58;
extern void* DAT_14388adb8;
extern void* DAT_14388adc0;
extern void* DAT_14388adc8;
extern void* DAT_14388add0;
extern void* DAT_14388add8;
extern void* DAT_14388ade0;
extern void* DAT_14388ade8;
extern void* DAT_14388adf0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchTexTGEAlphaTexDensity()
{
    DAT_14388ad58 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTGEAlpha_size;
    DAT_14388adb8 = 0;
    DAT_14388adc0 = 0;
    DAT_14388adc8 = 0;
    DAT_14388add0 = 0;
    DAT_14388add8 = 0;
    DAT_14388ade0 = 0;
    DAT_14388ade8 = 0;
    DAT_14388adf0 = 0;
    return 0;
}
}   // namespace f4m_142b2ce70

// @f4 0x142b2ceb0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchTexTGTexDensity''   d3d1x_shaderdescs.cpp:36656
namespace f4m_142b2cec0 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTG_size;
extern int DAT_14388abd8;
extern void* DAT_14388ac38;
extern void* DAT_14388ac40;
extern void* DAT_14388ac48;
extern void* DAT_14388ac50;
extern void* DAT_14388ac58;
extern void* DAT_14388ac60;
extern void* DAT_14388ac68;
extern void* DAT_14388ac70;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchTexTGTexDensity()
{
    DAT_14388abd8 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTG_size;
    DAT_14388ac38 = 0;
    DAT_14388ac40 = 0;
    DAT_14388ac48 = 0;
    DAT_14388ac50 = 0;
    DAT_14388ac58 = 0;
    DAT_14388ac60 = 0;
    DAT_14388ac68 = 0;
    DAT_14388ac70 = 0;
    return 0;
}
}   // namespace f4m_142b2cec0

// @f4 0x142b2cf00
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchTexTGTexTG''   d3d1x_shaderdescs.cpp:36813
namespace f4m_142b2cf10 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTGTexTG_size;
extern int DAT_14388b298;
extern void* DAT_14388b2f8;
extern void* DAT_14388b300;
extern void* DAT_14388b308;
extern void* DAT_14388b310;
extern void* DAT_14388b318;
extern void* DAT_14388b320;
extern void* DAT_14388b328;
extern void* DAT_14388b330;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchTexTGTexTG()
{
    DAT_14388b298 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTGTexTG_size;
    DAT_14388b2f8 = 0;
    DAT_14388b300 = 0;
    DAT_14388b308 = 0;
    DAT_14388b310 = 0;
    DAT_14388b318 = 0;
    DAT_14388b320 = 0;
    DAT_14388b328 = 0;
    DAT_14388b330 = 0;
    return 0;
}
}   // namespace f4m_142b2cf10

// @f4 0x142b2cf50
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchTexTGTexTGCxform''   d3d1x_shaderdescs.cpp:36847
namespace f4m_142b2cf60 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTGTexTGCxform_size;
extern int DAT_14388b418;
extern void* DAT_14388b478;
extern void* DAT_14388b480;
extern void* DAT_14388b488;
extern void* DAT_14388b490;
extern void* DAT_14388b498;
extern void* DAT_14388b4a0;
extern void* DAT_14388b4a8;
extern void* DAT_14388b4b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchTexTGTexTGCxform()
{
    DAT_14388b418 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTGTexTGCxform_size;
    DAT_14388b478 = 0;
    DAT_14388b480 = 0;
    DAT_14388b488 = 0;
    DAT_14388b490 = 0;
    DAT_14388b498 = 0;
    DAT_14388b4a0 = 0;
    DAT_14388b4a8 = 0;
    DAT_14388b4b0 = 0;
    return 0;
}
}   // namespace f4m_142b2cf60

// @f4 0x142b2cfa0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchTexTGTexTGTexDensity''   d3d1x_shaderdescs.cpp:36830
namespace f4m_142b2cfb0 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTGTexTG_size;
extern int DAT_14388b358;
extern void* DAT_14388b3b8;
extern void* DAT_14388b3c0;
extern void* DAT_14388b3c8;
extern void* DAT_14388b3d0;
extern void* DAT_14388b3d8;
extern void* DAT_14388b3e0;
extern void* DAT_14388b3e8;
extern void* DAT_14388b3f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchTexTGTexTGTexDensity()
{
    DAT_14388b358 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTGTexTG_size;
    DAT_14388b3b8 = 0;
    DAT_14388b3c0 = 0;
    DAT_14388b3c8 = 0;
    DAT_14388b3d0 = 0;
    DAT_14388b3d8 = 0;
    DAT_14388b3e0 = 0;
    DAT_14388b3e8 = 0;
    DAT_14388b3f0 = 0;
    return 0;
}
}   // namespace f4m_142b2cfb0

// @f4 0x142b2cff0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchTexTGVertex''   d3d1x_shaderdescs.cpp:36864
namespace f4m_142b2d000 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTGVertex_size;
    extern uint32_t DAT_14388b4d8;
    extern uint64_t DAT_14388b558;
    extern uint64_t DAT_14388b560;
    extern uint64_t DAT_14388b568;
    extern uint64_t DAT_14388b570;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchTexTGVertex()
{
    DAT_14388b4d8 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTGVertex_size;
    DAT_14388b558 = 0;
    DAT_14388b560 = 0;
    DAT_14388b568 = 0;
    DAT_14388b570 = 0;
}
}   // namespace f4m_142b2d000

// @f4 0x142b2d020
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchTexTGVertexCxform''   d3d1x_shaderdescs.cpp:36900
namespace f4m_142b2d030 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTGVertexCxform_size;
    extern uint32_t DAT_14388b658;
    extern uint64_t DAT_14388b6d8;
    extern uint64_t DAT_14388b6e0;
    extern uint64_t DAT_14388b6e8;
    extern uint64_t DAT_14388b6f0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchTexTGVertexCxform()
{
    DAT_14388b658 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTGVertexCxform_size;
    DAT_14388b6d8 = 0;
    DAT_14388b6e0 = 0;
    DAT_14388b6e8 = 0;
    DAT_14388b6f0 = 0;
}
}   // namespace f4m_142b2d030

// @f4 0x142b2d050
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchTexTGVertexTexDensity''   d3d1x_shaderdescs.cpp:36882
namespace f4m_142b2d060 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTGVertex_size;
    extern uint32_t DAT_14388b598;
    extern uint64_t DAT_14388b618;
    extern uint64_t DAT_14388b620;
    extern uint64_t DAT_14388b628;
    extern uint64_t DAT_14388b630;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchTexTGVertexTexDensity()
{
    DAT_14388b598 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTGVertex_size;
    DAT_14388b618 = 0;
    DAT_14388b620 = 0;
    DAT_14388b628 = 0;
    DAT_14388b630 = 0;
}
}   // namespace f4m_142b2d060

// @f4 0x142b2d080
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchTexUV''   d3d1x_shaderdescs.cpp:38006
namespace f4m_142b2d090 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexUV_size;
    extern uint32_t DAT_14388e658;
    extern uint64_t DAT_14388e6d8;
    extern uint64_t DAT_14388e6e0;
    extern uint64_t DAT_14388e6e8;
    extern uint64_t DAT_14388e6f0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchTexUV()
{
    DAT_14388e658 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexUV_size;
    DAT_14388e6d8 = 0;
    DAT_14388e6e0 = 0;
    DAT_14388e6e8 = 0;
    DAT_14388e6f0 = 0;
}
}   // namespace f4m_142b2d090

// @f4 0x142b2d0b0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchTexUVCxform''   d3d1x_shaderdescs.cpp:38042
namespace f4m_142b2d0c0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexUVCxform_size;
    extern uint32_t DAT_14388e7d8;
    extern uint64_t DAT_14388e858;
    extern uint64_t DAT_14388e860;
    extern uint64_t DAT_14388e868;
    extern uint64_t DAT_14388e870;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchTexUVCxform()
{
    DAT_14388e7d8 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexUVCxform_size;
    DAT_14388e858 = 0;
    DAT_14388e860 = 0;
    DAT_14388e868 = 0;
    DAT_14388e870 = 0;
}
}   // namespace f4m_142b2d0c0

// @f4 0x142b2d0e0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchTexUVTexDensity''   d3d1x_shaderdescs.cpp:38024
namespace f4m_142b2d0f0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexUV_size;
    extern uint32_t DAT_14388e718;
    extern uint64_t DAT_14388e798;
    extern uint64_t DAT_14388e7a0;
    extern uint64_t DAT_14388e7a8;
    extern uint64_t DAT_14388e7b0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchTexUVTexDensity()
{
    DAT_14388e718 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexUV_size;
    DAT_14388e798 = 0;
    DAT_14388e7a0 = 0;
    DAT_14388e7a8 = 0;
    DAT_14388e7b0 = 0;
}
}   // namespace f4m_142b2d0f0

// @f4 0x142b2d130
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchVertex''   d3d1x_shaderdescs.cpp:36741
namespace f4m_142b2d140 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VBatchVertex_size;
    extern uint32_t DAT_14388af98;
    extern uint64_t DAT_14388b018;
    extern uint64_t DAT_14388b020;
    extern uint64_t DAT_14388b028;
    extern uint64_t DAT_14388b030;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchVertex()
{
    DAT_14388af98 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchVertex_size;
    DAT_14388b018 = 0;
    DAT_14388b020 = 0;
    DAT_14388b028 = 0;
    DAT_14388b030 = 0;
}
}   // namespace f4m_142b2d140

// @f4 0x142b2d160
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchVertexCxform''   d3d1x_shaderdescs.cpp:36777
namespace f4m_142b2d170 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VBatchVertexCxform_size;
    extern uint32_t DAT_14388b118;
    extern uint64_t DAT_14388b198;
    extern uint64_t DAT_14388b1a0;
    extern uint64_t DAT_14388b1a8;
    extern uint64_t DAT_14388b1b0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchVertexCxform()
{
    DAT_14388b118 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchVertexCxform_size;
    DAT_14388b198 = 0;
    DAT_14388b1a0 = 0;
    DAT_14388b1a8 = 0;
    DAT_14388b1b0 = 0;
}
}   // namespace f4m_142b2d170

// @f4 0x142b2d190
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchVertexCxformEAlpha''   d3d1x_shaderdescs.cpp:36795
namespace f4m_142b2d1a0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VBatchVertexCxformEAlpha_size;
    extern uint32_t DAT_14388b1d8;
    extern uint64_t DAT_14388b258;
    extern uint64_t DAT_14388b260;
    extern uint64_t DAT_14388b268;
    extern uint64_t DAT_14388b270;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchVertexCxformEAlpha()
{
    DAT_14388b1d8 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchVertexCxformEAlpha_size;
    DAT_14388b258 = 0;
    DAT_14388b260 = 0;
    DAT_14388b268 = 0;
    DAT_14388b270 = 0;
}
}   // namespace f4m_142b2d1a0

// @f4 0x142b2d1c0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchVertexEAlpha''   d3d1x_shaderdescs.cpp:36759
namespace f4m_142b2d1d0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VBatchVertexEAlpha_size;
    extern uint32_t DAT_14388b058;
    extern uint64_t DAT_14388b0d8;
    extern uint64_t DAT_14388b0e0;
    extern uint64_t DAT_14388b0e8;
    extern uint64_t DAT_14388b0f0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchVertexEAlpha()
{
    DAT_14388b058 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchVertexEAlpha_size;
    DAT_14388b0d8 = 0;
    DAT_14388b0e0 = 0;
    DAT_14388b0e8 = 0;
    DAT_14388b0f0 = 0;
}
}   // namespace f4m_142b2d1d0

// @f4 0x142b2d1f0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchYUV''   d3d1x_shaderdescs.cpp:38573
namespace f4m_142b2d200 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTG_size;
extern int DAT_14388ff18;
extern void* DAT_14388ff78;
extern void* DAT_14388ff80;
extern void* DAT_14388ff88;
extern void* DAT_14388ff90;
extern void* DAT_14388ff98;
extern void* DAT_14388ffa0;
extern void* DAT_14388ffa8;
extern void* DAT_14388ffb0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchYUV()
{
    DAT_14388ff18 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTG_size;
    DAT_14388ff78 = 0;
    DAT_14388ff80 = 0;
    DAT_14388ff88 = 0;
    DAT_14388ff90 = 0;
    DAT_14388ff98 = 0;
    DAT_14388ffa0 = 0;
    DAT_14388ffa8 = 0;
    DAT_14388ffb0 = 0;
    return 0;
}
}   // namespace f4m_142b2d200

// @f4 0x142b2d240
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchYUVCxform''   d3d1x_shaderdescs.cpp:38641
namespace f4m_142b2d250 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTGCxform_size;
extern int DAT_143890218;
extern void* DAT_143890278;
extern void* DAT_143890280;
extern void* DAT_143890288;
extern void* DAT_143890290;
extern void* DAT_143890298;
extern void* DAT_1438902a0;
extern void* DAT_1438902a8;
extern void* DAT_1438902b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchYUVCxform()
{
    DAT_143890218 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTGCxform_size;
    DAT_143890278 = 0;
    DAT_143890280 = 0;
    DAT_143890288 = 0;
    DAT_143890290 = 0;
    DAT_143890298 = 0;
    DAT_1438902a0 = 0;
    DAT_1438902a8 = 0;
    DAT_1438902b0 = 0;
    return 0;
}
}   // namespace f4m_142b2d250

// @f4 0x142b2d290
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchYUVCxformEAlpha''   d3d1x_shaderdescs.cpp:38658
namespace f4m_142b2d2a0 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTGCxformEAlpha_size;
extern int DAT_1438902d8;
extern void* DAT_143890338;
extern void* DAT_143890340;
extern void* DAT_143890348;
extern void* DAT_143890350;
extern void* DAT_143890358;
extern void* DAT_143890360;
extern void* DAT_143890368;
extern void* DAT_143890370;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchYUVCxformEAlpha()
{
    DAT_1438902d8 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTGCxformEAlpha_size;
    DAT_143890338 = 0;
    DAT_143890340 = 0;
    DAT_143890348 = 0;
    DAT_143890350 = 0;
    DAT_143890358 = 0;
    DAT_143890360 = 0;
    DAT_143890368 = 0;
    DAT_143890370 = 0;
    return 0;
}
}   // namespace f4m_142b2d2a0

// @f4 0x142b2d2e0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchYUVEAlpha''   d3d1x_shaderdescs.cpp:38607
namespace f4m_142b2d2f0 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTGEAlpha_size;
extern int DAT_143890098;
extern void* DAT_1438900f8;
extern void* DAT_143890100;
extern void* DAT_143890108;
extern void* DAT_143890110;
extern void* DAT_143890118;
extern void* DAT_143890120;
extern void* DAT_143890128;
extern void* DAT_143890130;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchYUVEAlpha()
{
    DAT_143890098 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTGEAlpha_size;
    DAT_1438900f8 = 0;
    DAT_143890100 = 0;
    DAT_143890108 = 0;
    DAT_143890110 = 0;
    DAT_143890118 = 0;
    DAT_143890120 = 0;
    DAT_143890128 = 0;
    DAT_143890130 = 0;
    return 0;
}
}   // namespace f4m_142b2d2f0

// @f4 0x142b2d330
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchYUVEAlphaTexDensity''   d3d1x_shaderdescs.cpp:38624
namespace f4m_142b2d340 {
extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTGEAlpha_size;
extern uint32_t DAT_143890158;
extern void* DAT_1438901b8;
extern void* DAT_1438901c0;
extern void* DAT_1438901c8;
extern void* DAT_1438901d0;
extern void* DAT_1438901d8;
extern void* DAT_1438901e0;
extern void* DAT_1438901e8;
extern void* DAT_1438901f0;

// Dynamic initializer: copies the default value and clears the eight pointers that follow it.
void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchYUVEAlphaTexDensity()
{
    DAT_143890158 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTGEAlpha_size;
    DAT_1438901b8 = 0;
    DAT_1438901c0 = 0;
    DAT_1438901c8 = 0;
    DAT_1438901d0 = 0;
    DAT_1438901d8 = 0;
    DAT_1438901e0 = 0;
    DAT_1438901e8 = 0;
    DAT_1438901f0 = 0;
}
}   // namespace f4m_142b2d340

// @f4 0x142b2d380
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBatchYUVTexDensity''   d3d1x_shaderdescs.cpp:38590
namespace f4m_142b2d390 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTG_size;
extern int DAT_14388ffd8;
extern void* DAT_143890038;
extern void* DAT_143890040;
extern void* DAT_143890048;
extern void* DAT_143890050;
extern void* DAT_143890058;
extern void* DAT_143890060;
extern void* DAT_143890068;
extern void* DAT_143890070;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBatchYUVTexDensity()
{
    DAT_14388ffd8 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTG_size;
    DAT_143890038 = 0;
    DAT_143890040 = 0;
    DAT_143890048 = 0;
    DAT_143890050 = 0;
    DAT_143890058 = 0;
    DAT_143890060 = 0;
    DAT_143890068 = 0;
    DAT_143890070 = 0;
    return 0;
}
}   // namespace f4m_142b2d390

// @f4 0x142b2d3d0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VBox1Blur''   d3d1x_shaderdescs.cpp:38975
namespace f4m_142b2d3e0 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTGCxform_size;
extern int DAT_143891118;
extern void* DAT_143891178;
extern void* DAT_143891180;
extern void* DAT_143891188;
extern void* DAT_143891190;
extern void* DAT_143891198;
extern void* DAT_1438911a0;
extern void* DAT_1438911a8;
extern void* DAT_1438911b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VBox1Blur()
{
    DAT_143891118 = Render_D3D1x_pBinary_D3D1xFL11X_VBatchTexTGCxform_size;
    DAT_143891178 = 0;
    DAT_143891180 = 0;
    DAT_143891188 = 0;
    DAT_143891190 = 0;
    DAT_143891198 = 0;
    DAT_1438911a0 = 0;
    DAT_1438911a8 = 0;
    DAT_1438911b0 = 0;
    return 0;
}
}   // namespace f4m_142b2d3e0

// @f4 0x142b2d420
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VDrawableCopyPixels''   d3d1x_shaderdescs.cpp:38992
namespace f4m_142b2d430 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VDrawableCopyPixels_size;
extern int DAT_1438911d8;
extern void* DAT_143891238;
extern void* DAT_143891240;
extern void* DAT_143891248;
extern void* DAT_143891250;
extern void* DAT_143891258;
extern void* DAT_143891260;
extern void* DAT_143891268;
extern void* DAT_143891270;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VDrawableCopyPixels()
{
    DAT_1438911d8 = Render_D3D1x_pBinary_D3D1xFL11X_VDrawableCopyPixels_size;
    DAT_143891238 = 0;
    DAT_143891240 = 0;
    DAT_143891248 = 0;
    DAT_143891250 = 0;
    DAT_143891258 = 0;
    DAT_143891260 = 0;
    DAT_143891268 = 0;
    DAT_143891270 = 0;
    return 0;
}
}   // namespace f4m_142b2d430

// @f4 0x142b2d470
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VDrawableCopyPixelsAlpha''   d3d1x_shaderdescs.cpp:39009
namespace f4m_142b2d480 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VDrawableCopyPixelsAlpha_size;
extern int DAT_143891298;
extern void* DAT_1438912f8;
extern void* DAT_143891300;
extern void* DAT_143891308;
extern void* DAT_143891310;
extern void* DAT_143891318;
extern void* DAT_143891320;
extern void* DAT_143891328;
extern void* DAT_143891330;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VDrawableCopyPixelsAlpha()
{
    DAT_143891298 = Render_D3D1x_pBinary_D3D1xFL11X_VDrawableCopyPixelsAlpha_size;
    DAT_1438912f8 = 0;
    DAT_143891300 = 0;
    DAT_143891308 = 0;
    DAT_143891310 = 0;
    DAT_143891318 = 0;
    DAT_143891320 = 0;
    DAT_143891328 = 0;
    DAT_143891330 = 0;
    return 0;
}
}   // namespace f4m_142b2d480

// @f4 0x142b2d4c0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dSolid''   d3d1x_shaderdescs.cpp:38272
namespace f4m_142b2d4d0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dSolid_size;
extern uint32_t DAT_14388f198;
extern char DAT_14388f1d8[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dSolid()
{
    DAT_14388f198 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dSolid_size;
    memset(DAT_14388f1d8, 0, 0x60);
}
}   // namespace f4m_142b2d4d0

// @f4 0x142b2d4e0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dTexTG''   d3d1x_shaderdescs.cpp:37471
namespace f4m_142b2d4f0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTG_size;
extern uint32_t DAT_14388cf18;
extern char DAT_14388cf58[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dTexTG()
{
    DAT_14388cf18 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTG_size;
    memset(DAT_14388cf58, 0, 0x60);
}
}   // namespace f4m_142b2d4f0

// @f4 0x142b2d500
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dTexTGCxform''   d3d1x_shaderdescs.cpp:37537
namespace f4m_142b2d510 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTGCxform_size;
extern uint32_t DAT_14388d218;
extern char DAT_14388d258[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dTexTGCxform()
{
    DAT_14388d218 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTGCxform_size;
    memset(DAT_14388d258, 0, 0x60);
}
}   // namespace f4m_142b2d510

// @f4 0x142b2d520
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dTexTGCxformEAlpha''   d3d1x_shaderdescs.cpp:37553
namespace f4m_142b2d530 {
// Reloads the cached counter and clears the active result slots.
// src: reasoned name - resets a block of global state to a fresh counter value.
void ResetGlobalSearchState()
{
    extern int32_t Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTGCxformEAlpha_size;
    extern int32_t DAT_14388d2d8;
    extern uint64_t DAT_14388d338;
    extern uint64_t DAT_14388d340;
    extern uint64_t DAT_14388d348;
    extern uint64_t DAT_14388d350;
    extern uint64_t DAT_14388d358;
    extern uint64_t DAT_14388d360;
    extern uint64_t DAT_14388d368;
    extern uint64_t DAT_14388d370;

    DAT_14388d2d8 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTGCxformEAlpha_size;
    DAT_14388d338 = 0;
    DAT_14388d340 = 0;
    DAT_14388d348 = 0;
    DAT_14388d350 = 0;
    DAT_14388d358 = 0;
    DAT_14388d360 = 0;
    DAT_14388d368 = 0;
    DAT_14388d370 = 0;
}
}   // namespace f4m_142b2d530

// @f4 0x142b2d570
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dTexTGEAlpha''   d3d1x_shaderdescs.cpp:37503
namespace f4m_142b2d580 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTGEAlpha_size;
extern int DAT_14388d098;
extern void* DAT_14388d0f8;
extern void* DAT_14388d100;
extern void* DAT_14388d108;
extern void* DAT_14388d110;
extern void* DAT_14388d118;
extern void* DAT_14388d120;
extern void* DAT_14388d128;
extern void* DAT_14388d130;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dTexTGEAlpha()
{
    DAT_14388d098 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTGEAlpha_size;
    DAT_14388d0f8 = 0;
    DAT_14388d100 = 0;
    DAT_14388d108 = 0;
    DAT_14388d110 = 0;
    DAT_14388d118 = 0;
    DAT_14388d120 = 0;
    DAT_14388d128 = 0;
    DAT_14388d130 = 0;
    return 0;
}
}   // namespace f4m_142b2d580

// @f4 0x142b2d5c0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dTexTGEAlphaTexDensity''   d3d1x_shaderdescs.cpp:37520
namespace f4m_142b2d5d0 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTGEAlpha_size;
extern int DAT_14388d158;
extern void* DAT_14388d1b8;
extern void* DAT_14388d1c0;
extern void* DAT_14388d1c8;
extern void* DAT_14388d1d0;
extern void* DAT_14388d1d8;
extern void* DAT_14388d1e0;
extern void* DAT_14388d1e8;
extern void* DAT_14388d1f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dTexTGEAlphaTexDensity()
{
    DAT_14388d158 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTGEAlpha_size;
    DAT_14388d1b8 = 0;
    DAT_14388d1c0 = 0;
    DAT_14388d1c8 = 0;
    DAT_14388d1d0 = 0;
    DAT_14388d1d8 = 0;
    DAT_14388d1e0 = 0;
    DAT_14388d1e8 = 0;
    DAT_14388d1f0 = 0;
    return 0;
}
}   // namespace f4m_142b2d5d0

// @f4 0x142b2d610
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dTexTGTexDensity''   d3d1x_shaderdescs.cpp:37487
namespace f4m_142b2d620 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTG_size;
extern uint32_t DAT_14388cfd8;
extern char DAT_14388d018[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dTexTGTexDensity()
{
    DAT_14388cfd8 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTG_size;
    memset(DAT_14388d018, 0, 0x60);
}
}   // namespace f4m_142b2d620

// @f4 0x142b2d630
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dTexTGTexTG''   d3d1x_shaderdescs.cpp:37640
namespace f4m_142b2d640 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTGTexTG_size;
extern int DAT_14388d698;
extern void* DAT_14388d6f8;
extern void* DAT_14388d700;
extern void* DAT_14388d708;
extern void* DAT_14388d710;
extern void* DAT_14388d718;
extern void* DAT_14388d720;
extern void* DAT_14388d728;
extern void* DAT_14388d730;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dTexTGTexTG()
{
    DAT_14388d698 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTGTexTG_size;
    DAT_14388d6f8 = 0;
    DAT_14388d700 = 0;
    DAT_14388d708 = 0;
    DAT_14388d710 = 0;
    DAT_14388d718 = 0;
    DAT_14388d720 = 0;
    DAT_14388d728 = 0;
    DAT_14388d730 = 0;
    return 0;
}
}   // namespace f4m_142b2d640

// @f4 0x142b2d680
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dTexTGTexTGCxform''   d3d1x_shaderdescs.cpp:37674
namespace f4m_142b2d690 {
extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTGTexTGCxform_size;
extern uint32_t DAT_14388d818;

extern void* DAT_14388d878;
extern void* DAT_14388d880;
extern void* DAT_14388d888;
extern void* DAT_14388d890;
extern void* DAT_14388d898;
extern void* DAT_14388d8a0;
extern void* DAT_14388d8a8;
extern void* DAT_14388d8b0;

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dTexTGTexTGCxform()
{
    DAT_14388d818 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTGTexTGCxform_size;
    DAT_14388d878 = 0;
    DAT_14388d880 = 0;
    DAT_14388d888 = 0;
    DAT_14388d890 = 0;
    DAT_14388d898 = 0;
    DAT_14388d8a0 = 0;
    DAT_14388d8a8 = 0;
    DAT_14388d8b0 = 0;
}
}   // namespace f4m_142b2d690

// @f4 0x142b2d6d0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dTexTGTexTGTexDensity''   d3d1x_shaderdescs.cpp:37657
namespace f4m_142b2d6e0 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTGTexTG_size;
extern int DAT_14388d758;
extern void* DAT_14388d7b8;
extern void* DAT_14388d7c0;
extern void* DAT_14388d7c8;
extern void* DAT_14388d7d0;
extern void* DAT_14388d7d8;
extern void* DAT_14388d7e0;
extern void* DAT_14388d7e8;
extern void* DAT_14388d7f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dTexTGTexTGTexDensity()
{
    DAT_14388d758 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTGTexTG_size;
    DAT_14388d7b8 = 0;
    DAT_14388d7c0 = 0;
    DAT_14388d7c8 = 0;
    DAT_14388d7d0 = 0;
    DAT_14388d7d8 = 0;
    DAT_14388d7e0 = 0;
    DAT_14388d7e8 = 0;
    DAT_14388d7f0 = 0;
    return 0;
}
}   // namespace f4m_142b2d6e0

// @f4 0x142b2d720
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dTexTGVertex''   d3d1x_shaderdescs.cpp:37691
namespace f4m_142b2d730 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTGVertex_size;
    extern uint32_t DAT_14388d8d8;
    extern uint64_t DAT_14388d958;
    extern uint64_t DAT_14388d960;
    extern uint64_t DAT_14388d968;
    extern uint64_t DAT_14388d970;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dTexTGVertex()
{
    DAT_14388d8d8 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTGVertex_size;
    DAT_14388d958 = 0;
    DAT_14388d960 = 0;
    DAT_14388d968 = 0;
    DAT_14388d970 = 0;
}
}   // namespace f4m_142b2d730

// @f4 0x142b2d750
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dTexTGVertexCxform''   d3d1x_shaderdescs.cpp:37727
namespace f4m_142b2d760 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTGVertexCxform_size;
    extern uint32_t DAT_14388da58;
    extern uint64_t DAT_14388dad8;
    extern uint64_t DAT_14388dae0;
    extern uint64_t DAT_14388dae8;
    extern uint64_t DAT_14388daf0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dTexTGVertexCxform()
{
    DAT_14388da58 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTGVertexCxform_size;
    DAT_14388dad8 = 0;
    DAT_14388dae0 = 0;
    DAT_14388dae8 = 0;
    DAT_14388daf0 = 0;
}
}   // namespace f4m_142b2d760

// @f4 0x142b2d780
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dTexTGVertexTexDensity''   d3d1x_shaderdescs.cpp:37709
namespace f4m_142b2d790 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTGVertex_size;
    extern uint32_t DAT_14388d998;
    extern uint64_t DAT_14388da18;
    extern uint64_t DAT_14388da20;
    extern uint64_t DAT_14388da28;
    extern uint64_t DAT_14388da30;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dTexTGVertexTexDensity()
{
    DAT_14388d998 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTGVertex_size;
    DAT_14388da18 = 0;
    DAT_14388da20 = 0;
    DAT_14388da28 = 0;
    DAT_14388da30 = 0;
}
}   // namespace f4m_142b2d790

// @f4 0x142b2d7b0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dTexUV''   d3d1x_shaderdescs.cpp:38324
namespace f4m_142b2d7c0 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexUV_size;
extern int DAT_14388f3d8;
extern void* DAT_14388f438;
extern void* DAT_14388f440;
extern void* DAT_14388f448;
extern void* DAT_14388f450;
extern void* DAT_14388f458;
extern void* DAT_14388f460;
extern void* DAT_14388f468;
extern void* DAT_14388f470;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dTexUV()
{
    DAT_14388f3d8 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexUV_size;
    DAT_14388f438 = 0;
    DAT_14388f440 = 0;
    DAT_14388f448 = 0;
    DAT_14388f450 = 0;
    DAT_14388f458 = 0;
    DAT_14388f460 = 0;
    DAT_14388f468 = 0;
    DAT_14388f470 = 0;
    return 0;
}
}   // namespace f4m_142b2d7c0

// @f4 0x142b2d800
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dTexUVCxform''   d3d1x_shaderdescs.cpp:38358
namespace f4m_142b2d810 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexUVCxform_size;
extern int DAT_14388f558;
extern void* DAT_14388f5b8;
extern void* DAT_14388f5c0;
extern void* DAT_14388f5c8;
extern void* DAT_14388f5d0;
extern void* DAT_14388f5d8;
extern void* DAT_14388f5e0;
extern void* DAT_14388f5e8;
extern void* DAT_14388f5f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dTexUVCxform()
{
    DAT_14388f558 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexUVCxform_size;
    DAT_14388f5b8 = 0;
    DAT_14388f5c0 = 0;
    DAT_14388f5c8 = 0;
    DAT_14388f5d0 = 0;
    DAT_14388f5d8 = 0;
    DAT_14388f5e0 = 0;
    DAT_14388f5e8 = 0;
    DAT_14388f5f0 = 0;
    return 0;
}
}   // namespace f4m_142b2d810

// @f4 0x142b2d850
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dTexUVTexDensity''   d3d1x_shaderdescs.cpp:38341
namespace f4m_142b2d860 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexUV_size;
extern int DAT_14388f498;
extern void* DAT_14388f4f8;
extern void* DAT_14388f500;
extern void* DAT_14388f508;
extern void* DAT_14388f510;
extern void* DAT_14388f518;
extern void* DAT_14388f520;
extern void* DAT_14388f528;
extern void* DAT_14388f530;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dTexUVTexDensity()
{
    DAT_14388f498 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexUV_size;
    DAT_14388f4f8 = 0;
    DAT_14388f500 = 0;
    DAT_14388f508 = 0;
    DAT_14388f510 = 0;
    DAT_14388f518 = 0;
    DAT_14388f520 = 0;
    DAT_14388f528 = 0;
    DAT_14388f530 = 0;
    return 0;
}
}   // namespace f4m_142b2d860

// @f4 0x142b2d8a0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dText''   d3d1x_shaderdescs.cpp:38288
namespace f4m_142b2d8b0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dText_size;
    extern uint32_t DAT_14388f258;
    extern uint64_t DAT_14388f2d8;
    extern uint64_t DAT_14388f2e0;
    extern uint64_t DAT_14388f2e8;
    extern uint64_t DAT_14388f2f0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dText()
{
    DAT_14388f258 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dText_size;
    DAT_14388f2d8 = 0;
    DAT_14388f2e0 = 0;
    DAT_14388f2e8 = 0;
    DAT_14388f2f0 = 0;
}
}   // namespace f4m_142b2d8b0

// @f4 0x142b2d8d0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dTextTexDensity''   d3d1x_shaderdescs.cpp:38306
namespace f4m_142b2d8e0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dText_size;
    extern uint32_t DAT_14388f318;
    extern uint64_t DAT_14388f398;
    extern uint64_t DAT_14388f3a0;
    extern uint64_t DAT_14388f3a8;
    extern uint64_t DAT_14388f3b0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dTextTexDensity()
{
    DAT_14388f318 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dText_size;
    DAT_14388f398 = 0;
    DAT_14388f3a0 = 0;
    DAT_14388f3a8 = 0;
    DAT_14388f3b0 = 0;
}
}   // namespace f4m_142b2d8e0

// @f4 0x142b2d900
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dVertex''   d3d1x_shaderdescs.cpp:37570
namespace f4m_142b2d910 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dVertex_size;
extern int DAT_14388d398;
extern void* DAT_14388d3f8;
extern void* DAT_14388d400;
extern void* DAT_14388d408;
extern void* DAT_14388d410;
extern void* DAT_14388d418;
extern void* DAT_14388d420;
extern void* DAT_14388d428;
extern void* DAT_14388d430;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dVertex()
{
    DAT_14388d398 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dVertex_size;
    DAT_14388d3f8 = 0;
    DAT_14388d400 = 0;
    DAT_14388d408 = 0;
    DAT_14388d410 = 0;
    DAT_14388d418 = 0;
    DAT_14388d420 = 0;
    DAT_14388d428 = 0;
    DAT_14388d430 = 0;
    return 0;
}
}   // namespace f4m_142b2d910

// @f4 0x142b2d950
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dVertexCxform''   d3d1x_shaderdescs.cpp:37605
namespace f4m_142b2d960 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dVertexCxform_size;
extern int DAT_14388d518;
extern void* DAT_14388d578;
extern void* DAT_14388d580;
extern void* DAT_14388d588;
extern void* DAT_14388d590;
extern void* DAT_14388d598;
extern void* DAT_14388d5a0;
extern void* DAT_14388d5a8;
extern void* DAT_14388d5b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dVertexCxform()
{
    DAT_14388d518 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dVertexCxform_size;
    DAT_14388d578 = 0;
    DAT_14388d580 = 0;
    DAT_14388d588 = 0;
    DAT_14388d590 = 0;
    DAT_14388d598 = 0;
    DAT_14388d5a0 = 0;
    DAT_14388d5a8 = 0;
    DAT_14388d5b0 = 0;
    return 0;
}
}   // namespace f4m_142b2d960

// @f4 0x142b2d9a0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dVertexCxformEAlpha''   d3d1x_shaderdescs.cpp:37622
namespace f4m_142b2d9b0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dVertexCxformEAlpha_size;
    extern uint32_t DAT_14388d5d8;
    extern uint64_t DAT_14388d658;
    extern uint64_t DAT_14388d660;
    extern uint64_t DAT_14388d668;
    extern uint64_t DAT_14388d670;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dVertexCxformEAlpha()
{
    DAT_14388d5d8 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dVertexCxformEAlpha_size;
    DAT_14388d658 = 0;
    DAT_14388d660 = 0;
    DAT_14388d668 = 0;
    DAT_14388d670 = 0;
}
}   // namespace f4m_142b2d9b0

// @f4 0x142b2d9d0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dVertexEAlpha''   d3d1x_shaderdescs.cpp:37587
namespace f4m_142b2d9e0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dVertexEAlpha_size;
    extern uint32_t DAT_14388d458;
    extern uint64_t DAT_14388d4d8;
    extern uint64_t DAT_14388d4e0;
    extern uint64_t DAT_14388d4e8;
    extern uint64_t DAT_14388d4f0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dVertexEAlpha()
{
    DAT_14388d458 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dVertexEAlpha_size;
    DAT_14388d4d8 = 0;
    DAT_14388d4e0 = 0;
    DAT_14388d4e8 = 0;
    DAT_14388d4f0 = 0;
}
}   // namespace f4m_142b2d9e0

// @f4 0x142b2da00
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dYUV''   d3d1x_shaderdescs.cpp:38876
namespace f4m_142b2da10 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTG_size;
extern uint32_t DAT_143890c98;
extern char DAT_143890cd8[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dYUV()
{
    DAT_143890c98 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTG_size;
    memset(DAT_143890cd8, 0, 0x60);
}
}   // namespace f4m_142b2da10

// @f4 0x142b2da20
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dYUVCxform''   d3d1x_shaderdescs.cpp:38942
namespace f4m_142b2da30 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTGCxform_size;
extern uint32_t DAT_143890f98;
extern char DAT_143890fd8[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dYUVCxform()
{
    DAT_143890f98 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTGCxform_size;
    memset(DAT_143890fd8, 0, 0x60);
}
}   // namespace f4m_142b2da30

// @f4 0x142b2da40
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dYUVCxformEAlpha''   d3d1x_shaderdescs.cpp:38958
namespace f4m_142b2da50 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTGCxformEAlpha_size;
extern int DAT_143891058;
extern void* DAT_1438910b8;
extern void* DAT_1438910c0;
extern void* DAT_1438910c8;
extern void* DAT_1438910d0;
extern void* DAT_1438910d8;
extern void* DAT_1438910e0;
extern void* DAT_1438910e8;
extern void* DAT_1438910f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dYUVCxformEAlpha()
{
    DAT_143891058 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTGCxformEAlpha_size;
    DAT_1438910b8 = 0;
    DAT_1438910c0 = 0;
    DAT_1438910c8 = 0;
    DAT_1438910d0 = 0;
    DAT_1438910d8 = 0;
    DAT_1438910e0 = 0;
    DAT_1438910e8 = 0;
    DAT_1438910f0 = 0;
    return 0;
}
}   // namespace f4m_142b2da50

// @f4 0x142b2da90
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dYUVEAlpha''   d3d1x_shaderdescs.cpp:38908
namespace f4m_142b2daa0 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTGEAlpha_size;
extern int DAT_143890e18;
extern void* DAT_143890e78;
extern void* DAT_143890e80;
extern void* DAT_143890e88;
extern void* DAT_143890e90;
extern void* DAT_143890e98;
extern void* DAT_143890ea0;
extern void* DAT_143890ea8;
extern void* DAT_143890eb0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dYUVEAlpha()
{
    DAT_143890e18 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTGEAlpha_size;
    DAT_143890e78 = 0;
    DAT_143890e80 = 0;
    DAT_143890e88 = 0;
    DAT_143890e90 = 0;
    DAT_143890e98 = 0;
    DAT_143890ea0 = 0;
    DAT_143890ea8 = 0;
    DAT_143890eb0 = 0;
    return 0;
}
}   // namespace f4m_142b2daa0

// @f4 0x142b2dae0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dYUVEAlphaTexDensity''   d3d1x_shaderdescs.cpp:38925
namespace f4m_142b2daf0 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTGEAlpha_size;
extern int DAT_143890ed8;
extern void* DAT_143890f38;
extern void* DAT_143890f40;
extern void* DAT_143890f48;
extern void* DAT_143890f50;
extern void* DAT_143890f58;
extern void* DAT_143890f60;
extern void* DAT_143890f68;
extern void* DAT_143890f70;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dYUVEAlphaTexDensity()
{
    DAT_143890ed8 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTGEAlpha_size;
    DAT_143890f38 = 0;
    DAT_143890f40 = 0;
    DAT_143890f48 = 0;
    DAT_143890f50 = 0;
    DAT_143890f58 = 0;
    DAT_143890f60 = 0;
    DAT_143890f68 = 0;
    DAT_143890f70 = 0;
    return 0;
}
}   // namespace f4m_142b2daf0

// @f4 0x142b2db30
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dYUVTexDensity''   d3d1x_shaderdescs.cpp:38892
namespace f4m_142b2db40 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTG_size;
extern uint32_t DAT_143890d58;
extern char DAT_143890d98[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedPosition3dYUVTexDensity()
{
    DAT_143890d58 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedPosition3dTexTG_size;
    memset(DAT_143890d98, 0, 0x60);
}
}   // namespace f4m_142b2db40

// @f4 0x142b2db50
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedSolid''   d3d1x_shaderdescs.cpp:38169
namespace f4m_142b2db60 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VInstancedSolid_size;
extern uint32_t DAT_14388ed18;
extern char DAT_14388ed58[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedSolid()
{
    DAT_14388ed18 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedSolid_size;
    memset(DAT_14388ed58, 0, 0x60);
}
}   // namespace f4m_142b2db60

// @f4 0x142b2db70
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedTexTG''   d3d1x_shaderdescs.cpp:37197
namespace f4m_142b2db80 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTG_size;
extern uint32_t DAT_14388c318;
extern char DAT_14388c358[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedTexTG()
{
    DAT_14388c318 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTG_size;
    memset(DAT_14388c358, 0, 0x60);
}
}   // namespace f4m_142b2db80

// @f4 0x142b2db90
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedTexTGCxform''   d3d1x_shaderdescs.cpp:37263
namespace f4m_142b2dba0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTGCxform_size;
extern uint32_t DAT_14388c618;
extern char DAT_14388c658[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedTexTGCxform()
{
    DAT_14388c618 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTGCxform_size;
    memset(DAT_14388c658, 0, 0x60);
}
}   // namespace f4m_142b2dba0

// @f4 0x142b2dbb0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedTexTGCxformEAlpha''   d3d1x_shaderdescs.cpp:37279
namespace f4m_142b2dbc0 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTGCxformEAlpha_size;
extern int DAT_14388c6d8;
extern void* DAT_14388c738;
extern void* DAT_14388c740;
extern void* DAT_14388c748;
extern void* DAT_14388c750;
extern void* DAT_14388c758;
extern void* DAT_14388c760;
extern void* DAT_14388c768;
extern void* DAT_14388c770;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedTexTGCxformEAlpha()
{
    DAT_14388c6d8 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTGCxformEAlpha_size;
    DAT_14388c738 = 0;
    DAT_14388c740 = 0;
    DAT_14388c748 = 0;
    DAT_14388c750 = 0;
    DAT_14388c758 = 0;
    DAT_14388c760 = 0;
    DAT_14388c768 = 0;
    DAT_14388c770 = 0;
    return 0;
}
}   // namespace f4m_142b2dbc0

// @f4 0x142b2dc00
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedTexTGEAlpha''   d3d1x_shaderdescs.cpp:37229
namespace f4m_142b2dc10 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTGEAlpha_size;
extern int DAT_14388c498;
extern void* DAT_14388c4f8;
extern void* DAT_14388c500;
extern void* DAT_14388c508;
extern void* DAT_14388c510;
extern void* DAT_14388c518;
extern void* DAT_14388c520;
extern void* DAT_14388c528;
extern void* DAT_14388c530;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedTexTGEAlpha()
{
    DAT_14388c498 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTGEAlpha_size;
    DAT_14388c4f8 = 0;
    DAT_14388c500 = 0;
    DAT_14388c508 = 0;
    DAT_14388c510 = 0;
    DAT_14388c518 = 0;
    DAT_14388c520 = 0;
    DAT_14388c528 = 0;
    DAT_14388c530 = 0;
    return 0;
}
}   // namespace f4m_142b2dc10

// @f4 0x142b2dc50
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedTexTGEAlphaTexDensity''   d3d1x_shaderdescs.cpp:37246
namespace f4m_142b2dc60 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTGEAlpha_size;
extern int DAT_14388c558;
extern void* DAT_14388c5b8;
extern void* DAT_14388c5c0;
extern void* DAT_14388c5c8;
extern void* DAT_14388c5d0;
extern void* DAT_14388c5d8;
extern void* DAT_14388c5e0;
extern void* DAT_14388c5e8;
extern void* DAT_14388c5f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedTexTGEAlphaTexDensity()
{
    DAT_14388c558 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTGEAlpha_size;
    DAT_14388c5b8 = 0;
    DAT_14388c5c0 = 0;
    DAT_14388c5c8 = 0;
    DAT_14388c5d0 = 0;
    DAT_14388c5d8 = 0;
    DAT_14388c5e0 = 0;
    DAT_14388c5e8 = 0;
    DAT_14388c5f0 = 0;
    return 0;
}
}   // namespace f4m_142b2dc60

// @f4 0x142b2dca0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedTexTGTexDensity''   d3d1x_shaderdescs.cpp:37213
namespace f4m_142b2dcb0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTG_size;
extern uint32_t DAT_14388c3d8;
extern char DAT_14388c418[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedTexTGTexDensity()
{
    DAT_14388c3d8 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTG_size;
    memset(DAT_14388c418, 0, 0x60);
}
}   // namespace f4m_142b2dcb0

// @f4 0x142b2dcc0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedTexTGTexTG''   d3d1x_shaderdescs.cpp:37366
namespace f4m_142b2dcd0 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTGTexTG_size;
extern int DAT_14388ca98;
extern void* DAT_14388caf8;
extern void* DAT_14388cb00;
extern void* DAT_14388cb08;
extern void* DAT_14388cb10;
extern void* DAT_14388cb18;
extern void* DAT_14388cb20;
extern void* DAT_14388cb28;
extern void* DAT_14388cb30;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedTexTGTexTG()
{
    DAT_14388ca98 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTGTexTG_size;
    DAT_14388caf8 = 0;
    DAT_14388cb00 = 0;
    DAT_14388cb08 = 0;
    DAT_14388cb10 = 0;
    DAT_14388cb18 = 0;
    DAT_14388cb20 = 0;
    DAT_14388cb28 = 0;
    DAT_14388cb30 = 0;
    return 0;
}
}   // namespace f4m_142b2dcd0

// @f4 0x142b2dd10
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedTexTGTexTGCxform''   d3d1x_shaderdescs.cpp:37400
namespace f4m_142b2dd20 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTGTexTGCxform_size;
extern int DAT_14388cc18;
extern void* DAT_14388cc78;
extern void* DAT_14388cc80;
extern void* DAT_14388cc88;
extern void* DAT_14388cc90;
extern void* DAT_14388cc98;
extern void* DAT_14388cca0;
extern void* DAT_14388cca8;
extern void* DAT_14388ccb0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedTexTGTexTGCxform()
{
    DAT_14388cc18 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTGTexTGCxform_size;
    DAT_14388cc78 = 0;
    DAT_14388cc80 = 0;
    DAT_14388cc88 = 0;
    DAT_14388cc90 = 0;
    DAT_14388cc98 = 0;
    DAT_14388cca0 = 0;
    DAT_14388cca8 = 0;
    DAT_14388ccb0 = 0;
    return 0;
}
}   // namespace f4m_142b2dd20

// @f4 0x142b2dd60
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedTexTGTexTGTexDensity''   d3d1x_shaderdescs.cpp:37383
namespace f4m_142b2dd70 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTGTexTG_size;
extern int DAT_14388cb58;
extern void* DAT_14388cbb8;
extern void* DAT_14388cbc0;
extern void* DAT_14388cbc8;
extern void* DAT_14388cbd0;
extern void* DAT_14388cbd8;
extern void* DAT_14388cbe0;
extern void* DAT_14388cbe8;
extern void* DAT_14388cbf0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedTexTGTexTGTexDensity()
{
    DAT_14388cb58 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTGTexTG_size;
    DAT_14388cbb8 = 0;
    DAT_14388cbc0 = 0;
    DAT_14388cbc8 = 0;
    DAT_14388cbd0 = 0;
    DAT_14388cbd8 = 0;
    DAT_14388cbe0 = 0;
    DAT_14388cbe8 = 0;
    DAT_14388cbf0 = 0;
    return 0;
}
}   // namespace f4m_142b2dd70

// @f4 0x142b2ddb0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedTexTGVertex''   d3d1x_shaderdescs.cpp:37417
namespace f4m_142b2ddc0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTGVertex_size;
    extern uint32_t DAT_14388ccd8;
    extern uint64_t DAT_14388cd58;
    extern uint64_t DAT_14388cd60;
    extern uint64_t DAT_14388cd68;
    extern uint64_t DAT_14388cd70;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedTexTGVertex()
{
    DAT_14388ccd8 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTGVertex_size;
    DAT_14388cd58 = 0;
    DAT_14388cd60 = 0;
    DAT_14388cd68 = 0;
    DAT_14388cd70 = 0;
}
}   // namespace f4m_142b2ddc0

// @f4 0x142b2dde0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedTexTGVertexCxform''   d3d1x_shaderdescs.cpp:37453
namespace f4m_142b2ddf0 {
// Initializes the D3D11 vertex shader descriptor's binary size and trailing attribute slot.
// src: PDB 1.10.155  Scaleform::Render::D3D1x::ShaderDesc_VS_D3D1xFL11X_VInstancedTexTGVertexCxform

extern const unsigned Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTGVertexCxform_size;   // shader bytecode header: binary size
extern unsigned DAT_14388ce58;         // BinarySize
extern unsigned __int64 DAT_14388ced8; // Attributes[3].Name
extern unsigned __int64 DAT_14388cee0; // Attributes[3].Attr
extern unsigned __int64 DAT_14388cee8; // Attributes[3].SemanticName
extern unsigned __int64 DAT_14388cef0; // Attributes[3].SemanticIndex / Format

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedTexTGVertexCxform()
{
    DAT_14388ce58 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTGVertexCxform_size;
    DAT_14388ced8 = 0;
    DAT_14388cee0 = 0;
    DAT_14388cee8 = 0;
    DAT_14388cef0 = 0;
}
}   // namespace f4m_142b2ddf0

// @f4 0x142b2de10
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedTexTGVertexTexDensity''   d3d1x_shaderdescs.cpp:37435
namespace f4m_142b2de20 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTGVertex_size;
    extern uint32_t DAT_14388cd98;
    extern uint64_t DAT_14388ce18;
    extern uint64_t DAT_14388ce20;
    extern uint64_t DAT_14388ce28;
    extern uint64_t DAT_14388ce30;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedTexTGVertexTexDensity()
{
    DAT_14388cd98 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTGVertex_size;
    DAT_14388ce18 = 0;
    DAT_14388ce20 = 0;
    DAT_14388ce28 = 0;
    DAT_14388ce30 = 0;
}
}   // namespace f4m_142b2de20

// @f4 0x142b2de40
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedTexUV''   d3d1x_shaderdescs.cpp:38221
namespace f4m_142b2de50 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexUV_size;
extern int DAT_14388ef58;
extern void* DAT_14388efb8;
extern void* DAT_14388efc0;
extern void* DAT_14388efc8;
extern void* DAT_14388efd0;
extern void* DAT_14388efd8;
extern void* DAT_14388efe0;
extern void* DAT_14388efe8;
extern void* DAT_14388eff0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedTexUV()
{
    DAT_14388ef58 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexUV_size;
    DAT_14388efb8 = 0;
    DAT_14388efc0 = 0;
    DAT_14388efc8 = 0;
    DAT_14388efd0 = 0;
    DAT_14388efd8 = 0;
    DAT_14388efe0 = 0;
    DAT_14388efe8 = 0;
    DAT_14388eff0 = 0;
    return 0;
}
}   // namespace f4m_142b2de50

// @f4 0x142b2de90
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedTexUVCxform''   d3d1x_shaderdescs.cpp:38255
namespace f4m_142b2dea0 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexUVCxform_size;
extern int DAT_14388f0d8;
extern void* DAT_14388f138;
extern void* DAT_14388f140;
extern void* DAT_14388f148;
extern void* DAT_14388f150;
extern void* DAT_14388f158;
extern void* DAT_14388f160;
extern void* DAT_14388f168;
extern void* DAT_14388f170;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedTexUVCxform()
{
    DAT_14388f0d8 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexUVCxform_size;
    DAT_14388f138 = 0;
    DAT_14388f140 = 0;
    DAT_14388f148 = 0;
    DAT_14388f150 = 0;
    DAT_14388f158 = 0;
    DAT_14388f160 = 0;
    DAT_14388f168 = 0;
    DAT_14388f170 = 0;
    return 0;
}
}   // namespace f4m_142b2dea0

// @f4 0x142b2dee0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedTexUVTexDensity''   d3d1x_shaderdescs.cpp:38238
namespace f4m_142b2def0 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexUV_size;
extern int DAT_14388f018;
extern void* DAT_14388f078;
extern void* DAT_14388f080;
extern void* DAT_14388f088;
extern void* DAT_14388f090;
extern void* DAT_14388f098;
extern void* DAT_14388f0a0;
extern void* DAT_14388f0a8;
extern void* DAT_14388f0b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedTexUVTexDensity()
{
    DAT_14388f018 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexUV_size;
    DAT_14388f078 = 0;
    DAT_14388f080 = 0;
    DAT_14388f088 = 0;
    DAT_14388f090 = 0;
    DAT_14388f098 = 0;
    DAT_14388f0a0 = 0;
    DAT_14388f0a8 = 0;
    DAT_14388f0b0 = 0;
    return 0;
}
}   // namespace f4m_142b2def0

// @f4 0x142b2df30
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedText''   d3d1x_shaderdescs.cpp:38185
namespace f4m_142b2df40 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VInstancedText_size;
    extern uint32_t DAT_14388edd8;
    extern uint64_t DAT_14388ee58;
    extern uint64_t DAT_14388ee60;
    extern uint64_t DAT_14388ee68;
    extern uint64_t DAT_14388ee70;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedText()
{
    DAT_14388edd8 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedText_size;
    DAT_14388ee58 = 0;
    DAT_14388ee60 = 0;
    DAT_14388ee68 = 0;
    DAT_14388ee70 = 0;
}
}   // namespace f4m_142b2df40

// @f4 0x142b2df60
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedTextTexDensity''   d3d1x_shaderdescs.cpp:38203
namespace f4m_142b2df70 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VInstancedText_size;
    extern uint32_t DAT_14388ee98;
    extern uint64_t DAT_14388ef18;
    extern uint64_t DAT_14388ef20;
    extern uint64_t DAT_14388ef28;
    extern uint64_t DAT_14388ef30;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedTextTexDensity()
{
    DAT_14388ee98 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedText_size;
    DAT_14388ef18 = 0;
    DAT_14388ef20 = 0;
    DAT_14388ef28 = 0;
    DAT_14388ef30 = 0;
}
}   // namespace f4m_142b2df70

// @f4 0x142b2df90
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedVertex''   d3d1x_shaderdescs.cpp:37296
namespace f4m_142b2dfa0 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VInstancedVertex_size;
extern int DAT_14388c798;
extern void* DAT_14388c7f8;
extern void* DAT_14388c800;
extern void* DAT_14388c808;
extern void* DAT_14388c810;
extern void* DAT_14388c818;
extern void* DAT_14388c820;
extern void* DAT_14388c828;
extern void* DAT_14388c830;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedVertex()
{
    DAT_14388c798 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedVertex_size;
    DAT_14388c7f8 = 0;
    DAT_14388c800 = 0;
    DAT_14388c808 = 0;
    DAT_14388c810 = 0;
    DAT_14388c818 = 0;
    DAT_14388c820 = 0;
    DAT_14388c828 = 0;
    DAT_14388c830 = 0;
    return 0;
}
}   // namespace f4m_142b2dfa0

// @f4 0x142b2dfe0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedVertexCxform''   d3d1x_shaderdescs.cpp:37331
namespace f4m_142b2dff0 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VInstancedVertexCxform_size;
extern int DAT_14388c918;
extern void* DAT_14388c978;
extern void* DAT_14388c980;
extern void* DAT_14388c988;
extern void* DAT_14388c990;
extern void* DAT_14388c998;
extern void* DAT_14388c9a0;
extern void* DAT_14388c9a8;
extern void* DAT_14388c9b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedVertexCxform()
{
    DAT_14388c918 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedVertexCxform_size;
    DAT_14388c978 = 0;
    DAT_14388c980 = 0;
    DAT_14388c988 = 0;
    DAT_14388c990 = 0;
    DAT_14388c998 = 0;
    DAT_14388c9a0 = 0;
    DAT_14388c9a8 = 0;
    DAT_14388c9b0 = 0;
    return 0;
}
}   // namespace f4m_142b2dff0

// @f4 0x142b2e030
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedVertexCxformEAlpha''   d3d1x_shaderdescs.cpp:37348
namespace f4m_142b2e040 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VInstancedVertexCxformEAlpha_size;
    extern uint32_t DAT_14388c9d8;
    extern uint64_t DAT_14388ca58;
    extern uint64_t DAT_14388ca60;
    extern uint64_t DAT_14388ca68;
    extern uint64_t DAT_14388ca70;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedVertexCxformEAlpha()
{
    DAT_14388c9d8 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedVertexCxformEAlpha_size;
    DAT_14388ca58 = 0;
    DAT_14388ca60 = 0;
    DAT_14388ca68 = 0;
    DAT_14388ca70 = 0;
}
}   // namespace f4m_142b2e040

// @f4 0x142b2e060
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedVertexEAlpha''   d3d1x_shaderdescs.cpp:37313
namespace f4m_142b2e070 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VInstancedVertexEAlpha_size;
    extern uint32_t DAT_14388c858;
    extern uint64_t DAT_14388c8d8;
    extern uint64_t DAT_14388c8e0;
    extern uint64_t DAT_14388c8e8;
    extern uint64_t DAT_14388c8f0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedVertexEAlpha()
{
    DAT_14388c858 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedVertexEAlpha_size;
    DAT_14388c8d8 = 0;
    DAT_14388c8e0 = 0;
    DAT_14388c8e8 = 0;
    DAT_14388c8f0 = 0;
}
}   // namespace f4m_142b2e070

// @f4 0x142b2e090
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedYUV''   d3d1x_shaderdescs.cpp:38777
namespace f4m_142b2e0a0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTG_size;
extern uint32_t DAT_143890818;
extern char DAT_143890858[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedYUV()
{
    DAT_143890818 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTG_size;
    memset(DAT_143890858, 0, 0x60);
}
}   // namespace f4m_142b2e0a0

// @f4 0x142b2e0b0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedYUVCxform''   d3d1x_shaderdescs.cpp:38843
namespace f4m_142b2e0c0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTGCxform_size;
extern uint32_t DAT_143890b18;
extern char DAT_143890b58[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedYUVCxform()
{
    DAT_143890b18 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTGCxform_size;
    memset(DAT_143890b58, 0, 0x60);
}
}   // namespace f4m_142b2e0c0

// @f4 0x142b2e0d0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedYUVCxformEAlpha''   d3d1x_shaderdescs.cpp:38859
namespace f4m_142b2e0e0 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTGCxformEAlpha_size;
extern int DAT_143890bd8;
extern void* DAT_143890c38;
extern void* DAT_143890c40;
extern void* DAT_143890c48;
extern void* DAT_143890c50;
extern void* DAT_143890c58;
extern void* DAT_143890c60;
extern void* DAT_143890c68;
extern void* DAT_143890c70;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedYUVCxformEAlpha()
{
    DAT_143890bd8 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTGCxformEAlpha_size;
    DAT_143890c38 = 0;
    DAT_143890c40 = 0;
    DAT_143890c48 = 0;
    DAT_143890c50 = 0;
    DAT_143890c58 = 0;
    DAT_143890c60 = 0;
    DAT_143890c68 = 0;
    DAT_143890c70 = 0;
    return 0;
}
}   // namespace f4m_142b2e0e0

// @f4 0x142b2e120
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedYUVEAlpha''   d3d1x_shaderdescs.cpp:38809
namespace f4m_142b2e130 {
// Globals this routine touches, each bound to its original address.  src: reasoned name (the mirrored counter and the
// cleared cache slots are the only state this reset writes).
extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTGEAlpha_size;  // live value copied into the mirror
extern uint32_t DAT_143890998;  // mirrored copy of the live value
extern uint64_t DAT_1438909f8;  // cache slots cleared below
extern uint64_t DAT_143890a00;
extern uint64_t DAT_143890a08;
extern uint64_t DAT_143890a10;
extern uint64_t DAT_143890a18;
extern uint64_t DAT_143890a20;
extern uint64_t DAT_143890a28;
extern uint64_t DAT_143890a30;

// Copy the live counter into its mirror and clear the cached slots.  src: reasoned name (state reset)
void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedYUVEAlpha(void)
{
    DAT_143890998 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTGEAlpha_size;
    DAT_1438909f8 = 0;
    DAT_143890a00 = 0;
    DAT_143890a08 = 0;
    DAT_143890a10 = 0;
    DAT_143890a18 = 0;
    DAT_143890a20 = 0;
    DAT_143890a28 = 0;
    DAT_143890a30 = 0;
}
}   // namespace f4m_142b2e130

// @f4 0x142b2e170
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedYUVEAlphaTexDensity''   d3d1x_shaderdescs.cpp:38826
namespace f4m_142b2e180 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTGEAlpha_size;
extern int DAT_143890a58;
extern void* DAT_143890ab8;
extern void* DAT_143890ac0;
extern void* DAT_143890ac8;
extern void* DAT_143890ad0;
extern void* DAT_143890ad8;
extern void* DAT_143890ae0;
extern void* DAT_143890ae8;
extern void* DAT_143890af0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedYUVEAlphaTexDensity()
{
    DAT_143890a58 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTGEAlpha_size;
    DAT_143890ab8 = 0;
    DAT_143890ac0 = 0;
    DAT_143890ac8 = 0;
    DAT_143890ad0 = 0;
    DAT_143890ad8 = 0;
    DAT_143890ae0 = 0;
    DAT_143890ae8 = 0;
    DAT_143890af0 = 0;
    return 0;
}
}   // namespace f4m_142b2e180

// @f4 0x142b2e1c0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VInstancedYUVTexDensity''   d3d1x_shaderdescs.cpp:38793
namespace f4m_142b2e1d0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTG_size;
extern uint32_t DAT_1438908d8;
extern char DAT_143890918[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VInstancedYUVTexDensity()
{
    DAT_1438908d8 = Render_D3D1x_pBinary_D3D1xFL11X_VInstancedTexTG_size;
    memset(DAT_143890918, 0, 0x60);
}
}   // namespace f4m_142b2e1d0

// @f4 0x142b2e1e0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VPosition3dSolid''   d3d1x_shaderdescs.cpp:37848
namespace f4m_142b2e1f0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dSolid_size;
extern uint32_t DAT_14388df98;
extern char DAT_14388dfd8[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VPosition3dSolid()
{
    DAT_14388df98 = Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dSolid_size;
    memset(DAT_14388dfd8, 0, 0x60);
}
}   // namespace f4m_142b2e1f0

// @f4 0x142b2e200
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VPosition3dTexTG''   d3d1x_shaderdescs.cpp:36365
namespace f4m_142b2e210 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTG_size;
extern uint32_t DAT_143889f18;
extern char DAT_143889f58[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VPosition3dTexTG()
{
    DAT_143889f18 = Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTG_size;
    memset(DAT_143889f58, 0, 0x60);
}
}   // namespace f4m_142b2e210

// @f4 0x142b2e220
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VPosition3dTexTGCxform''   d3d1x_shaderdescs.cpp:36431
namespace f4m_142b2e230 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTGCxform_size;
extern uint32_t DAT_14388a218;
extern char DAT_14388a258[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VPosition3dTexTGCxform()
{
    DAT_14388a218 = Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTGCxform_size;
    memset(DAT_14388a258, 0, 0x60);
}
}   // namespace f4m_142b2e230

// @f4 0x142b2e240
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VPosition3dTexTGCxformEAlpha''   d3d1x_shaderdescs.cpp:36447
namespace f4m_142b2e250 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTGCxformEAlpha_size;
extern int DAT_14388a2d8;
extern void* DAT_14388a338;
extern void* DAT_14388a340;
extern void* DAT_14388a348;
extern void* DAT_14388a350;
extern void* DAT_14388a358;
extern void* DAT_14388a360;
extern void* DAT_14388a368;
extern void* DAT_14388a370;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VPosition3dTexTGCxformEAlpha()
{
    DAT_14388a2d8 = Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTGCxformEAlpha_size;
    DAT_14388a338 = 0;
    DAT_14388a340 = 0;
    DAT_14388a348 = 0;
    DAT_14388a350 = 0;
    DAT_14388a358 = 0;
    DAT_14388a360 = 0;
    DAT_14388a368 = 0;
    DAT_14388a370 = 0;
    return 0;
}
}   // namespace f4m_142b2e250

// @f4 0x142b2e290
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VPosition3dTexTGEAlpha''   d3d1x_shaderdescs.cpp:36397
namespace f4m_142b2e2a0 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTGEAlpha_size;
extern int DAT_14388a098;
extern void* DAT_14388a0f8;
extern void* DAT_14388a100;
extern void* DAT_14388a108;
extern void* DAT_14388a110;
extern void* DAT_14388a118;
extern void* DAT_14388a120;
extern void* DAT_14388a128;
extern void* DAT_14388a130;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VPosition3dTexTGEAlpha()
{
    DAT_14388a098 = Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTGEAlpha_size;
    DAT_14388a0f8 = 0;
    DAT_14388a100 = 0;
    DAT_14388a108 = 0;
    DAT_14388a110 = 0;
    DAT_14388a118 = 0;
    DAT_14388a120 = 0;
    DAT_14388a128 = 0;
    DAT_14388a130 = 0;
    return 0;
}
}   // namespace f4m_142b2e2a0

// @f4 0x142b2e2e0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VPosition3dTexTGEAlphaTexDensity''   d3d1x_shaderdescs.cpp:36414
namespace f4m_142b2e2f0 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTGEAlpha_size;
extern int DAT_14388a158;
extern void* DAT_14388a1b8;
extern void* DAT_14388a1c0;
extern void* DAT_14388a1c8;
extern void* DAT_14388a1d0;
extern void* DAT_14388a1d8;
extern void* DAT_14388a1e0;
extern void* DAT_14388a1e8;
extern void* DAT_14388a1f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VPosition3dTexTGEAlphaTexDensity()
{
    DAT_14388a158 = Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTGEAlpha_size;
    DAT_14388a1b8 = 0;
    DAT_14388a1c0 = 0;
    DAT_14388a1c8 = 0;
    DAT_14388a1d0 = 0;
    DAT_14388a1d8 = 0;
    DAT_14388a1e0 = 0;
    DAT_14388a1e8 = 0;
    DAT_14388a1f0 = 0;
    return 0;
}
}   // namespace f4m_142b2e2f0

// @f4 0x142b2e330
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VPosition3dTexTGTexDensity''   d3d1x_shaderdescs.cpp:36381
namespace f4m_142b2e340 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTG_size;
extern uint32_t DAT_143889fd8;
extern char DAT_14388a018[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VPosition3dTexTGTexDensity()
{
    DAT_143889fd8 = Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTG_size;
    memset(DAT_14388a018, 0, 0x60);
}
}   // namespace f4m_142b2e340

// @f4 0x142b2e350
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VPosition3dTexTGTexTG''   d3d1x_shaderdescs.cpp:36534
namespace f4m_142b2e360 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTGTexTG_size;
extern int DAT_14388a698;
extern void* DAT_14388a6f8;
extern void* DAT_14388a700;
extern void* DAT_14388a708;
extern void* DAT_14388a710;
extern void* DAT_14388a718;
extern void* DAT_14388a720;
extern void* DAT_14388a728;
extern void* DAT_14388a730;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VPosition3dTexTGTexTG()
{
    DAT_14388a698 = Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTGTexTG_size;
    DAT_14388a6f8 = 0;
    DAT_14388a700 = 0;
    DAT_14388a708 = 0;
    DAT_14388a710 = 0;
    DAT_14388a718 = 0;
    DAT_14388a720 = 0;
    DAT_14388a728 = 0;
    DAT_14388a730 = 0;
    return 0;
}
}   // namespace f4m_142b2e360

// @f4 0x142b2e3a0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VPosition3dTexTGTexTGCxform''   d3d1x_shaderdescs.cpp:36568
namespace f4m_142b2e3b0 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTGTexTGCxform_size;
extern int DAT_14388a818;
extern void* DAT_14388a878;
extern void* DAT_14388a880;
extern void* DAT_14388a888;
extern void* DAT_14388a890;
extern void* DAT_14388a898;
extern void* DAT_14388a8a0;
extern void* DAT_14388a8a8;
extern void* DAT_14388a8b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VPosition3dTexTGTexTGCxform()
{
    DAT_14388a818 = Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTGTexTGCxform_size;
    DAT_14388a878 = 0;
    DAT_14388a880 = 0;
    DAT_14388a888 = 0;
    DAT_14388a890 = 0;
    DAT_14388a898 = 0;
    DAT_14388a8a0 = 0;
    DAT_14388a8a8 = 0;
    DAT_14388a8b0 = 0;
    return 0;
}
}   // namespace f4m_142b2e3b0

// @f4 0x142b2e3f0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VPosition3dTexTGTexTGTexDensity''   d3d1x_shaderdescs.cpp:36551
namespace f4m_142b2e400 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTGTexTG_size;
extern uint32_t DAT_14388a758;
extern void* DAT_14388a7b8[8];

// src: reasoned name from the DXBC descriptor and the eight adjacent slots it initializes.
void InitializeD3DShaderDescriptorSlots()
{
    DAT_14388a758 = Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTGTexTG_size;
    for (unsigned int slot = 0; slot < 8; ++slot) {
        DAT_14388a7b8[slot] = nullptr;
    }
}
}   // namespace f4m_142b2e400

// @f4 0x142b2e440
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VPosition3dTexTGVertex''   d3d1x_shaderdescs.cpp:36585
namespace f4m_142b2e450 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTGVertex_size;
    extern uint32_t DAT_14388a8d8;
    extern uint64_t DAT_14388a958;
    extern uint64_t DAT_14388a960;
    extern uint64_t DAT_14388a968;
    extern uint64_t DAT_14388a970;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VPosition3dTexTGVertex()
{
    DAT_14388a8d8 = Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTGVertex_size;
    DAT_14388a958 = 0;
    DAT_14388a960 = 0;
    DAT_14388a968 = 0;
    DAT_14388a970 = 0;
}
}   // namespace f4m_142b2e450

// @f4 0x142b2e470
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VPosition3dTexTGVertexCxform''   d3d1x_shaderdescs.cpp:36621
namespace f4m_142b2e480 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTGVertexCxform_size;
    extern uint32_t DAT_14388aa58;
    extern uint64_t DAT_14388aad8;
    extern uint64_t DAT_14388aae0;
    extern uint64_t DAT_14388aae8;
    extern uint64_t DAT_14388aaf0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VPosition3dTexTGVertexCxform()
{
    DAT_14388aa58 = Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTGVertexCxform_size;
    DAT_14388aad8 = 0;
    DAT_14388aae0 = 0;
    DAT_14388aae8 = 0;
    DAT_14388aaf0 = 0;
}
}   // namespace f4m_142b2e480

// @f4 0x142b2e4a0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VPosition3dTexTGVertexTexDensity''   d3d1x_shaderdescs.cpp:36603
namespace f4m_142b2e4b0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTGVertex_size;
    extern uint32_t DAT_14388a998;
    extern uint64_t DAT_14388aa18;
    extern uint64_t DAT_14388aa20;
    extern uint64_t DAT_14388aa28;
    extern uint64_t DAT_14388aa30;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VPosition3dTexTGVertexTexDensity()
{
    DAT_14388a998 = Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTGVertex_size;
    DAT_14388aa18 = 0;
    DAT_14388aa20 = 0;
    DAT_14388aa28 = 0;
    DAT_14388aa30 = 0;
}
}   // namespace f4m_142b2e4b0

// @f4 0x142b2e4d0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VPosition3dTexUV''   d3d1x_shaderdescs.cpp:37900
namespace f4m_142b2e4e0 {
extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexUV_size;
extern uint32_t DAT_14388e1d8;
extern uint64_t DAT_14388e238;
extern uint64_t DAT_14388e240;
extern uint64_t DAT_14388e248;
extern uint64_t DAT_14388e250;
extern uint64_t DAT_14388e258;
extern uint64_t DAT_14388e260;
extern uint64_t DAT_14388e268;
extern uint64_t DAT_14388e270;

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VPosition3dTexUV()
{
    DAT_14388e1d8 = Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexUV_size;
    DAT_14388e238 = 0;
    DAT_14388e240 = 0;
    DAT_14388e248 = 0;
    DAT_14388e250 = 0;
    DAT_14388e258 = 0;
    DAT_14388e260 = 0;
    DAT_14388e268 = 0;
    DAT_14388e270 = 0;
}
}   // namespace f4m_142b2e4e0

// @f4 0x142b2e520
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VPosition3dTexUVCxform''   d3d1x_shaderdescs.cpp:37934
namespace f4m_142b2e530 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexUVCxform_size;
extern int DAT_14388e358;
extern void* DAT_14388e3b8;
extern void* DAT_14388e3c0;
extern void* DAT_14388e3c8;
extern void* DAT_14388e3d0;
extern void* DAT_14388e3d8;
extern void* DAT_14388e3e0;
extern void* DAT_14388e3e8;
extern void* DAT_14388e3f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VPosition3dTexUVCxform()
{
    DAT_14388e358 = Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexUVCxform_size;
    DAT_14388e3b8 = 0;
    DAT_14388e3c0 = 0;
    DAT_14388e3c8 = 0;
    DAT_14388e3d0 = 0;
    DAT_14388e3d8 = 0;
    DAT_14388e3e0 = 0;
    DAT_14388e3e8 = 0;
    DAT_14388e3f0 = 0;
    return 0;
}
}   // namespace f4m_142b2e530

// @f4 0x142b2e570
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VPosition3dTexUVTexDensity''   d3d1x_shaderdescs.cpp:37917
namespace f4m_142b2e580 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexUV_size;
extern int DAT_14388e298;
extern void* DAT_14388e2f8;
extern void* DAT_14388e300;
extern void* DAT_14388e308;
extern void* DAT_14388e310;
extern void* DAT_14388e318;
extern void* DAT_14388e320;
extern void* DAT_14388e328;
extern void* DAT_14388e330;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VPosition3dTexUVTexDensity()
{
    DAT_14388e298 = Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexUV_size;
    DAT_14388e2f8 = 0;
    DAT_14388e300 = 0;
    DAT_14388e308 = 0;
    DAT_14388e310 = 0;
    DAT_14388e318 = 0;
    DAT_14388e320 = 0;
    DAT_14388e328 = 0;
    DAT_14388e330 = 0;
    return 0;
}
}   // namespace f4m_142b2e580

// @f4 0x142b2e5c0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VPosition3dText''   d3d1x_shaderdescs.cpp:37864
namespace f4m_142b2e5d0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dText_size;
    extern uint32_t DAT_14388e058;
    extern uint64_t DAT_14388e0d8;
    extern uint64_t DAT_14388e0e0;
    extern uint64_t DAT_14388e0e8;
    extern uint64_t DAT_14388e0f0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VPosition3dText()
{
    DAT_14388e058 = Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dText_size;
    DAT_14388e0d8 = 0;
    DAT_14388e0e0 = 0;
    DAT_14388e0e8 = 0;
    DAT_14388e0f0 = 0;
}
}   // namespace f4m_142b2e5d0

// @f4 0x142b2e5f0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VPosition3dTextTexDensity''   d3d1x_shaderdescs.cpp:37882
namespace f4m_142b2e600 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dText_size;
    extern uint32_t DAT_14388e118;
    extern uint64_t DAT_14388e198;
    extern uint64_t DAT_14388e1a0;
    extern uint64_t DAT_14388e1a8;
    extern uint64_t DAT_14388e1b0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VPosition3dTextTexDensity()
{
    DAT_14388e118 = Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dText_size;
    DAT_14388e198 = 0;
    DAT_14388e1a0 = 0;
    DAT_14388e1a8 = 0;
    DAT_14388e1b0 = 0;
}
}   // namespace f4m_142b2e600

// @f4 0x142b2e620
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VPosition3dVertex''   d3d1x_shaderdescs.cpp:36464
namespace f4m_142b2e630 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dVertex_size;
extern int DAT_14388a398;
extern void* DAT_14388a3f8;
extern void* DAT_14388a400;
extern void* DAT_14388a408;
extern void* DAT_14388a410;
extern void* DAT_14388a418;
extern void* DAT_14388a420;
extern void* DAT_14388a428;
extern void* DAT_14388a430;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VPosition3dVertex()
{
    DAT_14388a398 = Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dVertex_size;
    DAT_14388a3f8 = 0;
    DAT_14388a400 = 0;
    DAT_14388a408 = 0;
    DAT_14388a410 = 0;
    DAT_14388a418 = 0;
    DAT_14388a420 = 0;
    DAT_14388a428 = 0;
    DAT_14388a430 = 0;
    return 0;
}
}   // namespace f4m_142b2e630

// @f4 0x142b2e670
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VPosition3dVertexCxform''   d3d1x_shaderdescs.cpp:36499
namespace f4m_142b2e680 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dVertexCxform_size;
extern int DAT_14388a518;
extern void* DAT_14388a578;
extern void* DAT_14388a580;
extern void* DAT_14388a588;
extern void* DAT_14388a590;
extern void* DAT_14388a598;
extern void* DAT_14388a5a0;
extern void* DAT_14388a5a8;
extern void* DAT_14388a5b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VPosition3dVertexCxform()
{
    DAT_14388a518 = Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dVertexCxform_size;
    DAT_14388a578 = 0;
    DAT_14388a580 = 0;
    DAT_14388a588 = 0;
    DAT_14388a590 = 0;
    DAT_14388a598 = 0;
    DAT_14388a5a0 = 0;
    DAT_14388a5a8 = 0;
    DAT_14388a5b0 = 0;
    return 0;
}
}   // namespace f4m_142b2e680

// @f4 0x142b2e6c0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VPosition3dVertexCxformEAlpha''   d3d1x_shaderdescs.cpp:36516
namespace f4m_142b2e6d0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dVertexCxformEAlpha_size;
    extern uint32_t DAT_14388a5d8;
    extern uint64_t DAT_14388a658;
    extern uint64_t DAT_14388a660;
    extern uint64_t DAT_14388a668;
    extern uint64_t DAT_14388a670;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VPosition3dVertexCxformEAlpha()
{
    DAT_14388a5d8 = Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dVertexCxformEAlpha_size;
    DAT_14388a658 = 0;
    DAT_14388a660 = 0;
    DAT_14388a668 = 0;
    DAT_14388a670 = 0;
}
}   // namespace f4m_142b2e6d0

// @f4 0x142b2e6f0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VPosition3dVertexEAlpha''   d3d1x_shaderdescs.cpp:36481
namespace f4m_142b2e700 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dVertexEAlpha_size;
    extern uint32_t DAT_14388a458;
    extern uint64_t DAT_14388a4d8;
    extern uint64_t DAT_14388a4e0;
    extern uint64_t DAT_14388a4e8;
    extern uint64_t DAT_14388a4f0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VPosition3dVertexEAlpha()
{
    DAT_14388a458 = Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dVertexEAlpha_size;
    DAT_14388a4d8 = 0;
    DAT_14388a4e0 = 0;
    DAT_14388a4e8 = 0;
    DAT_14388a4f0 = 0;
}
}   // namespace f4m_142b2e700

// @f4 0x142b2e720
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VPosition3dYUV''   d3d1x_shaderdescs.cpp:38474
namespace f4m_142b2e730 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTG_size;
extern uint32_t DAT_14388fa98;
extern char DAT_14388fad8[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VPosition3dYUV()
{
    DAT_14388fa98 = Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTG_size;
    memset(DAT_14388fad8, 0, 0x60);
}
}   // namespace f4m_142b2e730

// @f4 0x142b2e740
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VPosition3dYUVCxform''   d3d1x_shaderdescs.cpp:38540
namespace f4m_142b2e750 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTGCxform_size;
extern uint32_t DAT_14388fd98;
extern char DAT_14388fdd8[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VPosition3dYUVCxform()
{
    DAT_14388fd98 = Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTGCxform_size;
    memset(DAT_14388fdd8, 0, 0x60);
}
}   // namespace f4m_142b2e750

// @f4 0x142b2e760
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VPosition3dYUVCxformEAlpha''   d3d1x_shaderdescs.cpp:38556
namespace f4m_142b2e770 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTGCxformEAlpha_size;
extern int DAT_14388fe58;
extern void* DAT_14388feb8;
extern void* DAT_14388fec0;
extern void* DAT_14388fec8;
extern void* DAT_14388fed0;
extern void* DAT_14388fed8;
extern void* DAT_14388fee0;
extern void* DAT_14388fee8;
extern void* DAT_14388fef0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VPosition3dYUVCxformEAlpha()
{
    DAT_14388fe58 = Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTGCxformEAlpha_size;
    DAT_14388feb8 = 0;
    DAT_14388fec0 = 0;
    DAT_14388fec8 = 0;
    DAT_14388fed0 = 0;
    DAT_14388fed8 = 0;
    DAT_14388fee0 = 0;
    DAT_14388fee8 = 0;
    DAT_14388fef0 = 0;
    return 0;
}
}   // namespace f4m_142b2e770

// @f4 0x142b2e7b0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VPosition3dYUVEAlpha''   d3d1x_shaderdescs.cpp:38506
namespace f4m_142b2e7c0 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTGEAlpha_size;
extern int DAT_14388fc18;
extern void* DAT_14388fc78;
extern void* DAT_14388fc80;
extern void* DAT_14388fc88;
extern void* DAT_14388fc90;
extern void* DAT_14388fc98;
extern void* DAT_14388fca0;
extern void* DAT_14388fca8;
extern void* DAT_14388fcb0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VPosition3dYUVEAlpha()
{
    DAT_14388fc18 = Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTGEAlpha_size;
    DAT_14388fc78 = 0;
    DAT_14388fc80 = 0;
    DAT_14388fc88 = 0;
    DAT_14388fc90 = 0;
    DAT_14388fc98 = 0;
    DAT_14388fca0 = 0;
    DAT_14388fca8 = 0;
    DAT_14388fcb0 = 0;
    return 0;
}
}   // namespace f4m_142b2e7c0

// @f4 0x142b2e800
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VPosition3dYUVEAlphaTexDensity''   d3d1x_shaderdescs.cpp:38523
namespace f4m_142b2e810 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTGEAlpha_size;
extern int DAT_14388fcd8;
extern void* DAT_14388fd38;
extern void* DAT_14388fd40;
extern void* DAT_14388fd48;
extern void* DAT_14388fd50;
extern void* DAT_14388fd58;
extern void* DAT_14388fd60;
extern void* DAT_14388fd68;
extern void* DAT_14388fd70;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VPosition3dYUVEAlphaTexDensity()
{
    DAT_14388fcd8 = Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTGEAlpha_size;
    DAT_14388fd38 = 0;
    DAT_14388fd40 = 0;
    DAT_14388fd48 = 0;
    DAT_14388fd50 = 0;
    DAT_14388fd58 = 0;
    DAT_14388fd60 = 0;
    DAT_14388fd68 = 0;
    DAT_14388fd70 = 0;
    return 0;
}
}   // namespace f4m_142b2e810

// @f4 0x142b2e850
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VPosition3dYUVTexDensity''   d3d1x_shaderdescs.cpp:38490
namespace f4m_142b2e860 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTG_size;
extern uint32_t DAT_14388fb58;
extern char DAT_14388fb98[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VPosition3dYUVTexDensity()
{
    DAT_14388fb58 = Render_D3D1x_pBinary_D3D1xFL11X_VPosition3dTexTG_size;
    memset(DAT_14388fb98, 0, 0x60);
}
}   // namespace f4m_142b2e860

// @f4 0x142b2e870
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VSolid''   d3d1x_shaderdescs.cpp:37745
namespace f4m_142b2e880 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VSolid_size;
extern uint32_t DAT_14388db18;
extern char DAT_14388db58[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VSolid()
{
    DAT_14388db18 = Render_D3D1x_pBinary_D3D1xFL11X_VSolid_size;
    memset(DAT_14388db58, 0, 0x60);
}
}   // namespace f4m_142b2e880

// @f4 0x142b2e890
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VTexTG''   d3d1x_shaderdescs.cpp:36091
namespace f4m_142b2e8a0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VTexTG_size;
extern uint32_t DAT_143889318;
extern char DAT_143889358[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VTexTG()
{
    DAT_143889318 = Render_D3D1x_pBinary_D3D1xFL11X_VTexTG_size;
    memset(DAT_143889358, 0, 0x60);
}
}   // namespace f4m_142b2e8a0

// @f4 0x142b2e8b0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VTexTGCxform''   d3d1x_shaderdescs.cpp:36157
namespace f4m_142b2e8c0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VTexTGCxform_size;
extern uint32_t DAT_143889618;
extern char DAT_143889658[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VTexTGCxform()
{
    DAT_143889618 = Render_D3D1x_pBinary_D3D1xFL11X_VTexTGCxform_size;
    memset(DAT_143889658, 0, 0x60);
}
}   // namespace f4m_142b2e8c0

// @f4 0x142b2e8d0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VTexTGCxformEAlpha''   d3d1x_shaderdescs.cpp:36173
namespace f4m_142b2e8e0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VTexTGCxformEAlpha_size;
extern uint32_t DAT_1438896d8;
extern void* DAT_143889738[8];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VTexTGCxformEAlpha()
{
    DAT_1438896d8 = Render_D3D1x_pBinary_D3D1xFL11X_VTexTGCxformEAlpha_size;
    memset(DAT_143889738, 0, sizeof(DAT_143889738));
}
}   // namespace f4m_142b2e8e0

// @f4 0x142b2e920
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VTexTGEAlpha''   d3d1x_shaderdescs.cpp:36123
namespace f4m_142b2e930 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VTexTGEAlpha_size;
extern int DAT_143889498;
extern void* DAT_1438894f8;
extern void* DAT_143889500;
extern void* DAT_143889508;
extern void* DAT_143889510;
extern void* DAT_143889518;
extern void* DAT_143889520;
extern void* DAT_143889528;
extern void* DAT_143889530;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VTexTGEAlpha()
{
    DAT_143889498 = Render_D3D1x_pBinary_D3D1xFL11X_VTexTGEAlpha_size;
    DAT_1438894f8 = 0;
    DAT_143889500 = 0;
    DAT_143889508 = 0;
    DAT_143889510 = 0;
    DAT_143889518 = 0;
    DAT_143889520 = 0;
    DAT_143889528 = 0;
    DAT_143889530 = 0;
    return 0;
}
}   // namespace f4m_142b2e930

// @f4 0x142b2e970
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VTexTGEAlphaTexDensity''   d3d1x_shaderdescs.cpp:36140
namespace f4m_142b2e980 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VTexTGEAlpha_size;
extern uint32_t DAT_143889558;
extern void* DAT_1438895b8;
extern void* DAT_1438895c0;
extern void* DAT_1438895c8;
extern void* DAT_1438895d0;
extern void* DAT_1438895d8;
extern void* DAT_1438895e0;
extern void* DAT_1438895e8;
extern void* DAT_1438895f0;

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VTexTGEAlphaTexDensity()
{
    DAT_143889558 = Render_D3D1x_pBinary_D3D1xFL11X_VTexTGEAlpha_size;
    DAT_1438895b8 = 0;
    DAT_1438895c0 = 0;
    DAT_1438895c8 = 0;
    DAT_1438895d0 = 0;
    DAT_1438895d8 = 0;
    DAT_1438895e0 = 0;
    DAT_1438895e8 = 0;
    DAT_1438895f0 = 0;
}
}   // namespace f4m_142b2e980

// @f4 0x142b2e9c0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VTexTGTexDensity''   d3d1x_shaderdescs.cpp:36107
namespace f4m_142b2e9d0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VTexTG_size;
extern uint32_t DAT_1438893d8;
extern char DAT_143889418[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VTexTGTexDensity()
{
    DAT_1438893d8 = Render_D3D1x_pBinary_D3D1xFL11X_VTexTG_size;
    memset(DAT_143889418, 0, 0x60);
}
}   // namespace f4m_142b2e9d0

// @f4 0x142b2e9e0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VTexTGTexTG''   d3d1x_shaderdescs.cpp:36260
namespace f4m_142b2e9f0 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VTexTGTexTG_size;
extern int DAT_143889a98;
extern void* DAT_143889af8;
extern void* DAT_143889b00;
extern void* DAT_143889b08;
extern void* DAT_143889b10;
extern void* DAT_143889b18;
extern void* DAT_143889b20;
extern void* DAT_143889b28;
extern void* DAT_143889b30;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VTexTGTexTG()
{
    DAT_143889a98 = Render_D3D1x_pBinary_D3D1xFL11X_VTexTGTexTG_size;
    DAT_143889af8 = 0;
    DAT_143889b00 = 0;
    DAT_143889b08 = 0;
    DAT_143889b10 = 0;
    DAT_143889b18 = 0;
    DAT_143889b20 = 0;
    DAT_143889b28 = 0;
    DAT_143889b30 = 0;
    return 0;
}
}   // namespace f4m_142b2e9f0

// @f4 0x142b2ea30
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VTexTGTexTGCxform''   d3d1x_shaderdescs.cpp:36294
namespace f4m_142b2ea40 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VTexTGTexTGCxform_size;
extern int DAT_143889c18;
extern void* DAT_143889c78;
extern void* DAT_143889c80;
extern void* DAT_143889c88;
extern void* DAT_143889c90;
extern void* DAT_143889c98;
extern void* DAT_143889ca0;
extern void* DAT_143889ca8;
extern void* DAT_143889cb0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VTexTGTexTGCxform()
{
    DAT_143889c18 = Render_D3D1x_pBinary_D3D1xFL11X_VTexTGTexTGCxform_size;
    DAT_143889c78 = 0;
    DAT_143889c80 = 0;
    DAT_143889c88 = 0;
    DAT_143889c90 = 0;
    DAT_143889c98 = 0;
    DAT_143889ca0 = 0;
    DAT_143889ca8 = 0;
    DAT_143889cb0 = 0;
    return 0;
}
}   // namespace f4m_142b2ea40

// @f4 0x142b2ea80
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VTexTGTexTGTexDensity''   d3d1x_shaderdescs.cpp:36277
namespace f4m_142b2ea90 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VTexTGTexTG_size;
extern int DAT_143889b58;
extern void* DAT_143889bb8;
extern void* DAT_143889bc0;
extern void* DAT_143889bc8;
extern void* DAT_143889bd0;
extern void* DAT_143889bd8;
extern void* DAT_143889be0;
extern void* DAT_143889be8;
extern void* DAT_143889bf0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VTexTGTexTGTexDensity()
{
    DAT_143889b58 = Render_D3D1x_pBinary_D3D1xFL11X_VTexTGTexTG_size;
    DAT_143889bb8 = 0;
    DAT_143889bc0 = 0;
    DAT_143889bc8 = 0;
    DAT_143889bd0 = 0;
    DAT_143889bd8 = 0;
    DAT_143889be0 = 0;
    DAT_143889be8 = 0;
    DAT_143889bf0 = 0;
    return 0;
}
}   // namespace f4m_142b2ea90

// @f4 0x142b2ead0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VTexTGVertex''   d3d1x_shaderdescs.cpp:36311
namespace f4m_142b2eae0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VTexTGVertex_size;
    extern uint32_t DAT_143889cd8;
    extern uint64_t DAT_143889d58;
    extern uint64_t DAT_143889d60;
    extern uint64_t DAT_143889d68;
    extern uint64_t DAT_143889d70;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VTexTGVertex()
{
    DAT_143889cd8 = Render_D3D1x_pBinary_D3D1xFL11X_VTexTGVertex_size;
    DAT_143889d58 = 0;
    DAT_143889d60 = 0;
    DAT_143889d68 = 0;
    DAT_143889d70 = 0;
}
}   // namespace f4m_142b2eae0

// @f4 0x142b2eb00
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VTexTGVertexCxform''   d3d1x_shaderdescs.cpp:36347
namespace f4m_142b2eb10 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VTexTGVertexCxform_size;
    extern uint32_t DAT_143889e58;
    extern uint64_t DAT_143889ed8;
    extern uint64_t DAT_143889ee0;
    extern uint64_t DAT_143889ee8;
    extern uint64_t DAT_143889ef0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VTexTGVertexCxform()
{
    DAT_143889e58 = Render_D3D1x_pBinary_D3D1xFL11X_VTexTGVertexCxform_size;
    DAT_143889ed8 = 0;
    DAT_143889ee0 = 0;
    DAT_143889ee8 = 0;
    DAT_143889ef0 = 0;
}
}   // namespace f4m_142b2eb10

// @f4 0x142b2eb30
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VTexTGVertexTexDensity''   d3d1x_shaderdescs.cpp:36329
namespace f4m_142b2eb40 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VTexTGVertex_size;
    extern uint32_t DAT_143889d98;
    extern uint64_t DAT_143889e18;
    extern uint64_t DAT_143889e20;
    extern uint64_t DAT_143889e28;
    extern uint64_t DAT_143889e30;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VTexTGVertexTexDensity()
{
    DAT_143889d98 = Render_D3D1x_pBinary_D3D1xFL11X_VTexTGVertex_size;
    DAT_143889e18 = 0;
    DAT_143889e20 = 0;
    DAT_143889e28 = 0;
    DAT_143889e30 = 0;
}
}   // namespace f4m_142b2eb40

// @f4 0x142b2eb60
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VTexUV''   d3d1x_shaderdescs.cpp:37797
namespace f4m_142b2eb70 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VTexUV_size;
extern int DAT_14388dd58;
extern void* DAT_14388ddb8;
extern void* DAT_14388ddc0;
extern void* DAT_14388ddc8;
extern void* DAT_14388ddd0;
extern void* DAT_14388ddd8;
extern void* DAT_14388dde0;
extern void* DAT_14388dde8;
extern void* DAT_14388ddf0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VTexUV()
{
    DAT_14388dd58 = Render_D3D1x_pBinary_D3D1xFL11X_VTexUV_size;
    DAT_14388ddb8 = 0;
    DAT_14388ddc0 = 0;
    DAT_14388ddc8 = 0;
    DAT_14388ddd0 = 0;
    DAT_14388ddd8 = 0;
    DAT_14388dde0 = 0;
    DAT_14388dde8 = 0;
    DAT_14388ddf0 = 0;
    return 0;
}
}   // namespace f4m_142b2eb70

// @f4 0x142b2ebb0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VTexUVCxform''   d3d1x_shaderdescs.cpp:37831
namespace f4m_142b2ebc0 {
// Shader descriptor setup for VS_D3D1xFL11X_VTexUVCxform. // src: PDB 1.10.155
extern const unsigned Render_D3D1x_pBinary_D3D1xFL11X_VTexUVCxform_size;
extern unsigned DAT_14388ded8;
extern unsigned __int64 DAT_14388df38;
extern unsigned __int64 DAT_14388df40;
extern unsigned __int64 DAT_14388df48;
extern unsigned __int64 DAT_14388df50;
extern unsigned __int64 DAT_14388df58;
extern unsigned __int64 DAT_14388df60;
extern unsigned __int64 DAT_14388df68;
extern unsigned __int64 DAT_14388df70;

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VTexUVCxform()
{
    DAT_14388ded8 = Render_D3D1x_pBinary_D3D1xFL11X_VTexUVCxform_size;

    DAT_14388df38 = 0;
    DAT_14388df40 = 0;
    DAT_14388df48 = 0;
    DAT_14388df50 = 0;
    DAT_14388df58 = 0;
    DAT_14388df60 = 0;
    DAT_14388df68 = 0;
    DAT_14388df70 = 0;
}
}   // namespace f4m_142b2ebc0

// @f4 0x142b2ec00
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VTexUVTexDensity''   d3d1x_shaderdescs.cpp:37814
namespace f4m_142b2ec10 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VTexUV_size;
extern int DAT_14388de18;
extern void* DAT_14388de78;
extern void* DAT_14388de80;
extern void* DAT_14388de88;
extern void* DAT_14388de90;
extern void* DAT_14388de98;
extern void* DAT_14388dea0;
extern void* DAT_14388dea8;
extern void* DAT_14388deb0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VTexUVTexDensity()
{
    DAT_14388de18 = Render_D3D1x_pBinary_D3D1xFL11X_VTexUV_size;
    DAT_14388de78 = 0;
    DAT_14388de80 = 0;
    DAT_14388de88 = 0;
    DAT_14388de90 = 0;
    DAT_14388de98 = 0;
    DAT_14388dea0 = 0;
    DAT_14388dea8 = 0;
    DAT_14388deb0 = 0;
    return 0;
}
}   // namespace f4m_142b2ec10

// @f4 0x142b2ec50
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VText''   d3d1x_shaderdescs.cpp:37761
namespace f4m_142b2ec60 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VText_size;
    extern uint32_t DAT_14388dbd8;
    extern uint64_t DAT_14388dc58;
    extern uint64_t DAT_14388dc60;
    extern uint64_t DAT_14388dc68;
    extern uint64_t DAT_14388dc70;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VText()
{
    DAT_14388dbd8 = Render_D3D1x_pBinary_D3D1xFL11X_VText_size;
    DAT_14388dc58 = 0;
    DAT_14388dc60 = 0;
    DAT_14388dc68 = 0;
    DAT_14388dc70 = 0;
}
}   // namespace f4m_142b2ec60

// @f4 0x142b2ec80
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VTextTexDensity''   d3d1x_shaderdescs.cpp:37779
namespace f4m_142b2ec90 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VText_size;
    extern uint32_t DAT_14388dc98;
    extern uint64_t DAT_14388dd18;
    extern uint64_t DAT_14388dd20;
    extern uint64_t DAT_14388dd28;
    extern uint64_t DAT_14388dd30;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VTextTexDensity()
{
    DAT_14388dc98 = Render_D3D1x_pBinary_D3D1xFL11X_VText_size;
    DAT_14388dd18 = 0;
    DAT_14388dd20 = 0;
    DAT_14388dd28 = 0;
    DAT_14388dd30 = 0;
}
}   // namespace f4m_142b2ec90

// @f4 0x142b2ecb0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VVertex''   d3d1x_shaderdescs.cpp:36190
namespace f4m_142b2ecc0 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VVertex_size;
extern int DAT_143889798;
extern void* DAT_1438897f8;
extern void* DAT_143889800;
extern void* DAT_143889808;
extern void* DAT_143889810;
extern void* DAT_143889818;
extern void* DAT_143889820;
extern void* DAT_143889828;
extern void* DAT_143889830;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VVertex()
{
    DAT_143889798 = Render_D3D1x_pBinary_D3D1xFL11X_VVertex_size;
    DAT_1438897f8 = 0;
    DAT_143889800 = 0;
    DAT_143889808 = 0;
    DAT_143889810 = 0;
    DAT_143889818 = 0;
    DAT_143889820 = 0;
    DAT_143889828 = 0;
    DAT_143889830 = 0;
    return 0;
}
}   // namespace f4m_142b2ecc0

// @f4 0x142b2ed00
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VVertexCxform''   d3d1x_shaderdescs.cpp:36225
namespace f4m_142b2ed10 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VVertexCxform_size;
extern int DAT_143889918;
extern void* DAT_143889978;
extern void* DAT_143889980;
extern void* DAT_143889988;
extern void* DAT_143889990;
extern void* DAT_143889998;
extern void* DAT_1438899a0;
extern void* DAT_1438899a8;
extern void* DAT_1438899b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VVertexCxform()
{
    DAT_143889918 = Render_D3D1x_pBinary_D3D1xFL11X_VVertexCxform_size;
    DAT_143889978 = 0;
    DAT_143889980 = 0;
    DAT_143889988 = 0;
    DAT_143889990 = 0;
    DAT_143889998 = 0;
    DAT_1438899a0 = 0;
    DAT_1438899a8 = 0;
    DAT_1438899b0 = 0;
    return 0;
}
}   // namespace f4m_142b2ed10

// @f4 0x142b2ed50
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VVertexCxformEAlpha''   d3d1x_shaderdescs.cpp:36242
namespace f4m_142b2ed60 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VVertexCxformEAlpha_size;
    extern uint32_t DAT_1438899d8;
    extern uint64_t DAT_143889a58;
    extern uint64_t DAT_143889a60;
    extern uint64_t DAT_143889a68;
    extern uint64_t DAT_143889a70;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VVertexCxformEAlpha()
{
    DAT_1438899d8 = Render_D3D1x_pBinary_D3D1xFL11X_VVertexCxformEAlpha_size;
    DAT_143889a58 = 0;
    DAT_143889a60 = 0;
    DAT_143889a68 = 0;
    DAT_143889a70 = 0;
}
}   // namespace f4m_142b2ed60

// @f4 0x142b2ed80
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VVertexEAlpha''   d3d1x_shaderdescs.cpp:36207
namespace f4m_142b2ed90 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VVertexEAlpha_size;
    extern uint32_t DAT_143889858;
    extern uint64_t DAT_1438898d8;
    extern uint64_t DAT_1438898e0;
    extern uint64_t DAT_1438898e8;
    extern uint64_t DAT_1438898f0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VVertexEAlpha()
{
    DAT_143889858 = Render_D3D1x_pBinary_D3D1xFL11X_VVertexEAlpha_size;
    DAT_1438898d8 = 0;
    DAT_1438898e0 = 0;
    DAT_1438898e8 = 0;
    DAT_1438898f0 = 0;
}
}   // namespace f4m_142b2ed90

// @f4 0x142b2edb0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VYUV''   d3d1x_shaderdescs.cpp:38375
namespace f4m_142b2edc0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VTexTG_size;
extern uint32_t DAT_14388f618;
extern char DAT_14388f658[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VYUV()
{
    DAT_14388f618 = Render_D3D1x_pBinary_D3D1xFL11X_VTexTG_size;
    memset(DAT_14388f658, 0, 0x60);
}
}   // namespace f4m_142b2edc0

// @f4 0x142b2edd0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VYUVCxform''   d3d1x_shaderdescs.cpp:38441
namespace f4m_142b2ede0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VTexTGCxform_size;
extern uint32_t DAT_14388f918;
extern char DAT_14388f958[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VYUVCxform()
{
    DAT_14388f918 = Render_D3D1x_pBinary_D3D1xFL11X_VTexTGCxform_size;
    memset(DAT_14388f958, 0, 0x60);
}
}   // namespace f4m_142b2ede0

// @f4 0x142b2edf0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VYUVCxformEAlpha''   d3d1x_shaderdescs.cpp:38457
namespace f4m_142b2ee00 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VTexTGCxformEAlpha_size;
extern int DAT_14388f9d8;
extern void* DAT_14388fa38;
extern void* DAT_14388fa40;
extern void* DAT_14388fa48;
extern void* DAT_14388fa50;
extern void* DAT_14388fa58;
extern void* DAT_14388fa60;
extern void* DAT_14388fa68;
extern void* DAT_14388fa70;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VYUVCxformEAlpha()
{
    DAT_14388f9d8 = Render_D3D1x_pBinary_D3D1xFL11X_VTexTGCxformEAlpha_size;
    DAT_14388fa38 = 0;
    DAT_14388fa40 = 0;
    DAT_14388fa48 = 0;
    DAT_14388fa50 = 0;
    DAT_14388fa58 = 0;
    DAT_14388fa60 = 0;
    DAT_14388fa68 = 0;
    DAT_14388fa70 = 0;
    return 0;
}
}   // namespace f4m_142b2ee00

// @f4 0x142b2ee40
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VYUVEAlpha''   d3d1x_shaderdescs.cpp:38407
namespace f4m_142b2ee50 {
extern int Render_D3D1x_pBinary_D3D1xFL11X_VTexTGEAlpha_size;
extern int DAT_14388f798;
extern void* DAT_14388f7f8;
extern void* DAT_14388f800;
extern void* DAT_14388f808;
extern void* DAT_14388f810;
extern void* DAT_14388f818;
extern void* DAT_14388f820;
extern void* DAT_14388f828;
extern void* DAT_14388f830;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VYUVEAlpha()
{
    DAT_14388f798 = Render_D3D1x_pBinary_D3D1xFL11X_VTexTGEAlpha_size;
    DAT_14388f7f8 = 0;
    DAT_14388f800 = 0;
    DAT_14388f808 = 0;
    DAT_14388f810 = 0;
    DAT_14388f818 = 0;
    DAT_14388f820 = 0;
    DAT_14388f828 = 0;
    DAT_14388f830 = 0;
    return 0;
}
}   // namespace f4m_142b2ee50

// @f4 0x142b2ee90
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VYUVEAlphaTexDensity''   d3d1x_shaderdescs.cpp:38424
namespace f4m_142b2eea0 {
// The start-up state reset by this initializer.  src: reasoned name
struct StartupGlobals {
    void* first;    // 0x00
    void* second;   // 0x08
    void* third;    // 0x10
    void* fourth;   // 0x18
    void* fifth;    // 0x20
    void* sixth;    // 0x28
    void* seventh;  // 0x30
    void* eighth;   // 0x38
};

extern int32_t Render_D3D1x_pBinary_D3D1xFL11X_VTexTGEAlpha_size;
extern int32_t DAT_14388f858;
extern StartupGlobals DAT_14388f8b8;

// Copies the default value and clears the stored state.  src: reasoned name
void StartupGlobals_Reset()
{
    DAT_14388f858 = Render_D3D1x_pBinary_D3D1xFL11X_VTexTGEAlpha_size;
    DAT_14388f8b8.first = 0;
    DAT_14388f8b8.second = 0;
    DAT_14388f8b8.third = 0;
    DAT_14388f8b8.fourth = 0;
    DAT_14388f8b8.fifth = 0;
    DAT_14388f8b8.sixth = 0;
    DAT_14388f8b8.seventh = 0;
    DAT_14388f8b8.eighth = 0;
}
}   // namespace f4m_142b2eea0

// @f4 0x142b2eee0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL11X_VYUVTexDensity''   d3d1x_shaderdescs.cpp:38391
namespace f4m_142b2eef0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL11X_VTexTG_size;
extern uint32_t DAT_14388f6d8;
extern char DAT_14388f718[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL11X_VYUVTexDensity()
{
    DAT_14388f6d8 = Render_D3D1x_pBinary_D3D1xFL11X_VTexTG_size;
    memset(DAT_14388f718, 0, 0x60);
}
}   // namespace f4m_142b2eef0

// @f4 0x142b2ef00
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchPosition3dSolid''   d3d1x_shaderdescs.cpp:30517
namespace f4m_142b2ef10 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dSolid_size;
extern int DAT_14387c4d8;
extern void* DAT_14387c538;
extern void* DAT_14387c540;
extern void* DAT_14387c548;
extern void* DAT_14387c550;
extern void* DAT_14387c558;
extern void* DAT_14387c560;
extern void* DAT_14387c568;
extern void* DAT_14387c570;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchPosition3dSolid()
{
    DAT_14387c4d8 = Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dSolid_size;
    DAT_14387c538 = 0;
    DAT_14387c540 = 0;
    DAT_14387c548 = 0;
    DAT_14387c550 = 0;
    DAT_14387c558 = 0;
    DAT_14387c560 = 0;
    DAT_14387c568 = 0;
    DAT_14387c570 = 0;
    return 0;
}
}   // namespace f4m_142b2ef10

// @f4 0x142b2ef50
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchPosition3dTexTG''   d3d1x_shaderdescs.cpp:30099
namespace f4m_142b2ef60 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dTexTG_size;
extern int DAT_14387b2d8;
extern void* DAT_14387b338;
extern void* DAT_14387b340;
extern void* DAT_14387b348;
extern void* DAT_14387b350;
extern void* DAT_14387b358;
extern void* DAT_14387b360;
extern void* DAT_14387b368;
extern void* DAT_14387b370;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchPosition3dTexTG()
{
    DAT_14387b2d8 = Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dTexTG_size;
    DAT_14387b338 = 0;
    DAT_14387b340 = 0;
    DAT_14387b348 = 0;
    DAT_14387b350 = 0;
    DAT_14387b358 = 0;
    DAT_14387b360 = 0;
    DAT_14387b368 = 0;
    DAT_14387b370 = 0;
    return 0;
}
}   // namespace f4m_142b2ef60

// @f4 0x142b2efa0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchPosition3dTexTGCxform''   d3d1x_shaderdescs.cpp:30133
namespace f4m_142b2efb0 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dTexTGCxform_size;
extern int DAT_14387b458;
extern void* DAT_14387b4b8;
extern void* DAT_14387b4c0;
extern void* DAT_14387b4c8;
extern void* DAT_14387b4d0;
extern void* DAT_14387b4d8;
extern void* DAT_14387b4e0;
extern void* DAT_14387b4e8;
extern void* DAT_14387b4f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchPosition3dTexTGCxform()
{
    DAT_14387b458 = Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dTexTGCxform_size;
    DAT_14387b4b8 = 0;
    DAT_14387b4c0 = 0;
    DAT_14387b4c8 = 0;
    DAT_14387b4d0 = 0;
    DAT_14387b4d8 = 0;
    DAT_14387b4e0 = 0;
    DAT_14387b4e8 = 0;
    DAT_14387b4f0 = 0;
    return 0;
}
}   // namespace f4m_142b2efb0

// @f4 0x142b2eff0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchPosition3dTexTGCxformEAlpha''   d3d1x_shaderdescs.cpp:30150
namespace f4m_142b2f000 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dTexTGCxformEAlpha_size;
extern int DAT_14387b518;
extern void* DAT_14387b578;
extern void* DAT_14387b580;
extern void* DAT_14387b588;
extern void* DAT_14387b590;
extern void* DAT_14387b598;
extern void* DAT_14387b5a0;
extern void* DAT_14387b5a8;
extern void* DAT_14387b5b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchPosition3dTexTGCxformEAlpha()
{
    DAT_14387b518 = Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dTexTGCxformEAlpha_size;
    DAT_14387b578 = 0;
    DAT_14387b580 = 0;
    DAT_14387b588 = 0;
    DAT_14387b590 = 0;
    DAT_14387b598 = 0;
    DAT_14387b5a0 = 0;
    DAT_14387b5a8 = 0;
    DAT_14387b5b0 = 0;
    return 0;
}
}   // namespace f4m_142b2f000

// @f4 0x142b2f040
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchPosition3dTexTGEAlpha''   d3d1x_shaderdescs.cpp:30116
namespace f4m_142b2f050 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dTexTGEAlpha_size;
extern int DAT_14387b398;
extern void* DAT_14387b3f8;
extern void* DAT_14387b400;
extern void* DAT_14387b408;
extern void* DAT_14387b410;
extern void* DAT_14387b418;
extern void* DAT_14387b420;
extern void* DAT_14387b428;
extern void* DAT_14387b430;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchPosition3dTexTGEAlpha()
{
    DAT_14387b398 = Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dTexTGEAlpha_size;
    DAT_14387b3f8 = 0;
    DAT_14387b400 = 0;
    DAT_14387b408 = 0;
    DAT_14387b410 = 0;
    DAT_14387b418 = 0;
    DAT_14387b420 = 0;
    DAT_14387b428 = 0;
    DAT_14387b430 = 0;
    return 0;
}
}   // namespace f4m_142b2f050

// @f4 0x142b2f090
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchPosition3dTexTGTexTG''   d3d1x_shaderdescs.cpp:30239
namespace f4m_142b2f0a0 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dTexTGTexTG_size;
extern int DAT_14387b8d8;
extern void* DAT_14387b938;
extern void* DAT_14387b940;
extern void* DAT_14387b948;
extern void* DAT_14387b950;
extern void* DAT_14387b958;
extern void* DAT_14387b960;
extern void* DAT_14387b968;
extern void* DAT_14387b970;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchPosition3dTexTGTexTG()
{
    DAT_14387b8d8 = Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dTexTGTexTG_size;
    DAT_14387b938 = 0;
    DAT_14387b940 = 0;
    DAT_14387b948 = 0;
    DAT_14387b950 = 0;
    DAT_14387b958 = 0;
    DAT_14387b960 = 0;
    DAT_14387b968 = 0;
    DAT_14387b970 = 0;
    return 0;
}
}   // namespace f4m_142b2f0a0

// @f4 0x142b2f0e0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchPosition3dTexTGTexTGCxform''   d3d1x_shaderdescs.cpp:30256
namespace f4m_142b2f0f0 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dTexTGTexTGCxform_size;
extern int DAT_14387b998;
extern void* DAT_14387b9f8;
extern void* DAT_14387ba00;
extern void* DAT_14387ba08;
extern void* DAT_14387ba10;
extern void* DAT_14387ba18;
extern void* DAT_14387ba20;
extern void* DAT_14387ba28;
extern void* DAT_14387ba30;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchPosition3dTexTGTexTGCxform()
{
    DAT_14387b998 = Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dTexTGTexTGCxform_size;
    DAT_14387b9f8 = 0;
    DAT_14387ba00 = 0;
    DAT_14387ba08 = 0;
    DAT_14387ba10 = 0;
    DAT_14387ba18 = 0;
    DAT_14387ba20 = 0;
    DAT_14387ba28 = 0;
    DAT_14387ba30 = 0;
    return 0;
}
}   // namespace f4m_142b2f0f0

// @f4 0x142b2f130
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchPosition3dTexTGVertex''   d3d1x_shaderdescs.cpp:30273
namespace f4m_142b2f140 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dTexTGVertex_size;
    extern uint32_t DAT_14387ba58;
    extern uint64_t DAT_14387bad8;
    extern uint64_t DAT_14387bae0;
    extern uint64_t DAT_14387bae8;
    extern uint64_t DAT_14387baf0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchPosition3dTexTGVertex()
{
    DAT_14387ba58 = Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dTexTGVertex_size;
    DAT_14387bad8 = 0;
    DAT_14387bae0 = 0;
    DAT_14387bae8 = 0;
    DAT_14387baf0 = 0;
}
}   // namespace f4m_142b2f140

// @f4 0x142b2f160
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchPosition3dTexTGVertexCxform''   d3d1x_shaderdescs.cpp:30291
namespace f4m_142b2f170 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dTexTGVertexCxform_size;
    extern uint32_t DAT_14387bb18;
    extern uint64_t DAT_14387bb98;
    extern uint64_t DAT_14387bba0;
    extern uint64_t DAT_14387bba8;
    extern uint64_t DAT_14387bbb0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchPosition3dTexTGVertexCxform()
{
    DAT_14387bb18 = Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dTexTGVertexCxform_size;
    DAT_14387bb98 = 0;
    DAT_14387bba0 = 0;
    DAT_14387bba8 = 0;
    DAT_14387bbb0 = 0;
}
}   // namespace f4m_142b2f170

// @f4 0x142b2f190
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchPosition3dTexUV''   d3d1x_shaderdescs.cpp:30553
namespace f4m_142b2f1a0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dTexUV_size;
    extern uint32_t DAT_14387c658;
    extern uint64_t DAT_14387c6d8;
    extern uint64_t DAT_14387c6e0;
    extern uint64_t DAT_14387c6e8;
    extern uint64_t DAT_14387c6f0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchPosition3dTexUV()
{
    DAT_14387c658 = Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dTexUV_size;
    DAT_14387c6d8 = 0;
    DAT_14387c6e0 = 0;
    DAT_14387c6e8 = 0;
    DAT_14387c6f0 = 0;
}
}   // namespace f4m_142b2f1a0

// @f4 0x142b2f1c0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchPosition3dTexUVCxform''   d3d1x_shaderdescs.cpp:30571
namespace f4m_142b2f1d0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dTexUVCxform_size;
    extern uint32_t DAT_14387c718;
    extern uint64_t DAT_14387c798;
    extern uint64_t DAT_14387c7a0;
    extern uint64_t DAT_14387c7a8;
    extern uint64_t DAT_14387c7b0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchPosition3dTexUVCxform()
{
    DAT_14387c718 = Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dTexUVCxform_size;
    DAT_14387c798 = 0;
    DAT_14387c7a0 = 0;
    DAT_14387c7a8 = 0;
    DAT_14387c7b0 = 0;
}
}   // namespace f4m_142b2f1d0

// @f4 0x142b2f200
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchPosition3dVertex''   d3d1x_shaderdescs.cpp:30167
namespace f4m_142b2f210 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dVertex_size;
    extern uint32_t DAT_14387b5d8;
    extern uint64_t DAT_14387b658;
    extern uint64_t DAT_14387b660;
    extern uint64_t DAT_14387b668;
    extern uint64_t DAT_14387b670;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchPosition3dVertex()
{
    DAT_14387b5d8 = Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dVertex_size;
    DAT_14387b658 = 0;
    DAT_14387b660 = 0;
    DAT_14387b668 = 0;
    DAT_14387b670 = 0;
}
}   // namespace f4m_142b2f210

// @f4 0x142b2f230
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchPosition3dVertexCxform''   d3d1x_shaderdescs.cpp:30203
namespace f4m_142b2f240 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dVertexCxform_size;
extern uint32_t DAT_14387b758;
extern void* DAT_14387b7d8;
extern void* DAT_14387b7e0;
extern void* DAT_14387b7e8;
extern void* DAT_14387b7f0;

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchPosition3dVertexCxform()
{
    DAT_14387b758 = Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dVertexCxform_size;
    DAT_14387b7d8 = 0;
    DAT_14387b7e0 = 0;
    DAT_14387b7e8 = 0;
    DAT_14387b7f0 = 0;
}
}   // namespace f4m_142b2f240

// @f4 0x142b2f260
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchPosition3dVertexCxformEAlpha''   d3d1x_shaderdescs.cpp:30221
namespace f4m_142b2f270 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dVertexCxformEAlpha_size;
    extern uint32_t DAT_14387b818;
    extern uint64_t DAT_14387b898;
    extern uint64_t DAT_14387b8a0;
    extern uint64_t DAT_14387b8a8;
    extern uint64_t DAT_14387b8b0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchPosition3dVertexCxformEAlpha()
{
    DAT_14387b818 = Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dVertexCxformEAlpha_size;
    DAT_14387b898 = 0;
    DAT_14387b8a0 = 0;
    DAT_14387b8a8 = 0;
    DAT_14387b8b0 = 0;
}
}   // namespace f4m_142b2f270

// @f4 0x142b2f290
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchPosition3dVertexEAlpha''   d3d1x_shaderdescs.cpp:30185
namespace f4m_142b2f2a0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dVertexEAlpha_size;
    extern uint32_t DAT_14387b698;
    extern uint64_t DAT_14387b718;
    extern uint64_t DAT_14387b720;
    extern uint64_t DAT_14387b728;
    extern uint64_t DAT_14387b730;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchPosition3dVertexEAlpha()
{
    DAT_14387b698 = Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dVertexEAlpha_size;
    DAT_14387b718 = 0;
    DAT_14387b720 = 0;
    DAT_14387b728 = 0;
    DAT_14387b730 = 0;
}
}   // namespace f4m_142b2f2a0

// @f4 0x142b2f2c0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchPosition3dYUV''   d3d1x_shaderdescs.cpp:30789
namespace f4m_142b2f2d0 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dTexTG_size;
extern int DAT_14387d0d8;
extern void* DAT_14387d138;
extern void* DAT_14387d140;
extern void* DAT_14387d148;
extern void* DAT_14387d150;
extern void* DAT_14387d158;
extern void* DAT_14387d160;
extern void* DAT_14387d168;
extern void* DAT_14387d170;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchPosition3dYUV()
{
    DAT_14387d0d8 = Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dTexTG_size;
    DAT_14387d138 = 0;
    DAT_14387d140 = 0;
    DAT_14387d148 = 0;
    DAT_14387d150 = 0;
    DAT_14387d158 = 0;
    DAT_14387d160 = 0;
    DAT_14387d168 = 0;
    DAT_14387d170 = 0;
    return 0;
}
}   // namespace f4m_142b2f2d0

// @f4 0x142b2f310
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchPosition3dYUVCxform''   d3d1x_shaderdescs.cpp:30823
namespace f4m_142b2f320 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dTexTGCxform_size;
extern int DAT_14387d258;
extern void* DAT_14387d2b8;
extern void* DAT_14387d2c0;
extern void* DAT_14387d2c8;
extern void* DAT_14387d2d0;
extern void* DAT_14387d2d8;
extern void* DAT_14387d2e0;
extern void* DAT_14387d2e8;
extern void* DAT_14387d2f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchPosition3dYUVCxform()
{
    DAT_14387d258 = Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dTexTGCxform_size;
    DAT_14387d2b8 = 0;
    DAT_14387d2c0 = 0;
    DAT_14387d2c8 = 0;
    DAT_14387d2d0 = 0;
    DAT_14387d2d8 = 0;
    DAT_14387d2e0 = 0;
    DAT_14387d2e8 = 0;
    DAT_14387d2f0 = 0;
    return 0;
}
}   // namespace f4m_142b2f320

// @f4 0x142b2f360
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchPosition3dYUVCxformEAlpha''   d3d1x_shaderdescs.cpp:30840
namespace f4m_142b2f370 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dTexTGCxformEAlpha_size;
extern int DAT_14387d318;
extern void* DAT_14387d378;
extern void* DAT_14387d380;
extern void* DAT_14387d388;
extern void* DAT_14387d390;
extern void* DAT_14387d398;
extern void* DAT_14387d3a0;
extern void* DAT_14387d3a8;
extern void* DAT_14387d3b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchPosition3dYUVCxformEAlpha()
{
    DAT_14387d318 = Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dTexTGCxformEAlpha_size;
    DAT_14387d378 = 0;
    DAT_14387d380 = 0;
    DAT_14387d388 = 0;
    DAT_14387d390 = 0;
    DAT_14387d398 = 0;
    DAT_14387d3a0 = 0;
    DAT_14387d3a8 = 0;
    DAT_14387d3b0 = 0;
    return 0;
}
}   // namespace f4m_142b2f370

// @f4 0x142b2f3b0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchPosition3dYUVEAlpha''   d3d1x_shaderdescs.cpp:30806
namespace f4m_142b2f3c0 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dTexTGEAlpha_size;
extern int DAT_14387d198;
extern void* DAT_14387d1f8;
extern void* DAT_14387d200;
extern void* DAT_14387d208;
extern void* DAT_14387d210;
extern void* DAT_14387d218;
extern void* DAT_14387d220;
extern void* DAT_14387d228;
extern void* DAT_14387d230;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchPosition3dYUVEAlpha()
{
    DAT_14387d198 = Render_D3D1x_pBinary_D3D1xFL91_VBatchPosition3dTexTGEAlpha_size;
    DAT_14387d1f8 = 0;
    DAT_14387d200 = 0;
    DAT_14387d208 = 0;
    DAT_14387d210 = 0;
    DAT_14387d218 = 0;
    DAT_14387d220 = 0;
    DAT_14387d228 = 0;
    DAT_14387d230 = 0;
    return 0;
}
}   // namespace f4m_142b2f3c0

// @f4 0x142b2f400
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchSolid''   d3d1x_shaderdescs.cpp:30445
namespace f4m_142b2f410 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VBatchSolid_size;
extern int DAT_14387c1d8;
extern void* DAT_14387c238;
extern void* DAT_14387c240;
extern void* DAT_14387c248;
extern void* DAT_14387c250;
extern void* DAT_14387c258;
extern void* DAT_14387c260;
extern void* DAT_14387c268;
extern void* DAT_14387c270;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchSolid()
{
    DAT_14387c1d8 = Render_D3D1x_pBinary_D3D1xFL91_VBatchSolid_size;
    DAT_14387c238 = 0;
    DAT_14387c240 = 0;
    DAT_14387c248 = 0;
    DAT_14387c250 = 0;
    DAT_14387c258 = 0;
    DAT_14387c260 = 0;
    DAT_14387c268 = 0;
    DAT_14387c270 = 0;
    return 0;
}
}   // namespace f4m_142b2f410

// @f4 0x142b2f450
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchTexTG''   d3d1x_shaderdescs.cpp:29889
namespace f4m_142b2f460 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VBatchTexTG_size;
extern int DAT_14387a9d8;
extern void* DAT_14387aa38;
extern void* DAT_14387aa40;
extern void* DAT_14387aa48;
extern void* DAT_14387aa50;
extern void* DAT_14387aa58;
extern void* DAT_14387aa60;
extern void* DAT_14387aa68;
extern void* DAT_14387aa70;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchTexTG()
{
    DAT_14387a9d8 = Render_D3D1x_pBinary_D3D1xFL91_VBatchTexTG_size;
    DAT_14387aa38 = 0;
    DAT_14387aa40 = 0;
    DAT_14387aa48 = 0;
    DAT_14387aa50 = 0;
    DAT_14387aa58 = 0;
    DAT_14387aa60 = 0;
    DAT_14387aa68 = 0;
    DAT_14387aa70 = 0;
    return 0;
}
}   // namespace f4m_142b2f460

// @f4 0x142b2f4a0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchTexTGCxform''   d3d1x_shaderdescs.cpp:29923
namespace f4m_142b2f4b0 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VBatchTexTGCxform_size;
extern int DAT_14387ab58;
extern void* DAT_14387abb8;
extern void* DAT_14387abc0;
extern void* DAT_14387abc8;
extern void* DAT_14387abd0;
extern void* DAT_14387abd8;
extern void* DAT_14387abe0;
extern void* DAT_14387abe8;
extern void* DAT_14387abf0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchTexTGCxform()
{
    DAT_14387ab58 = Render_D3D1x_pBinary_D3D1xFL91_VBatchTexTGCxform_size;
    DAT_14387abb8 = 0;
    DAT_14387abc0 = 0;
    DAT_14387abc8 = 0;
    DAT_14387abd0 = 0;
    DAT_14387abd8 = 0;
    DAT_14387abe0 = 0;
    DAT_14387abe8 = 0;
    DAT_14387abf0 = 0;
    return 0;
}
}   // namespace f4m_142b2f4b0

// @f4 0x142b2f4f0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchTexTGCxformEAlpha''   d3d1x_shaderdescs.cpp:29940
namespace f4m_142b2f500 {
extern uint32_t Render_D3D1x_pBinary_D3D1xFL91_VBatchTexTGCxformEAlpha_size;
extern uint32_t DAT_14387ac18;

extern void* DAT_14387ac78;
extern void* DAT_14387ac80;
extern void* DAT_14387ac88;
extern void* DAT_14387ac90;
extern void* DAT_14387ac98;
extern void* DAT_14387aca0;
extern void* DAT_14387aca8;
extern void* DAT_14387acb0;

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchTexTGCxformEAlpha()
{
    DAT_14387ac18 = Render_D3D1x_pBinary_D3D1xFL91_VBatchTexTGCxformEAlpha_size;
    DAT_14387ac78 = 0;
    DAT_14387ac80 = 0;
    DAT_14387ac88 = 0;
    DAT_14387ac90 = 0;
    DAT_14387ac98 = 0;
    DAT_14387aca0 = 0;
    DAT_14387aca8 = 0;
    DAT_14387acb0 = 0;
}
}   // namespace f4m_142b2f500

// @f4 0x142b2f540
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchTexTGEAlpha''   d3d1x_shaderdescs.cpp:29906
namespace f4m_142b2f550 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VBatchTexTGEAlpha_size;
extern int DAT_14387aa98;
extern void* DAT_14387aaf8;
extern void* DAT_14387ab00;
extern void* DAT_14387ab08;
extern void* DAT_14387ab10;
extern void* DAT_14387ab18;
extern void* DAT_14387ab20;
extern void* DAT_14387ab28;
extern void* DAT_14387ab30;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchTexTGEAlpha()
{
    DAT_14387aa98 = Render_D3D1x_pBinary_D3D1xFL91_VBatchTexTGEAlpha_size;
    DAT_14387aaf8 = 0;
    DAT_14387ab00 = 0;
    DAT_14387ab08 = 0;
    DAT_14387ab10 = 0;
    DAT_14387ab18 = 0;
    DAT_14387ab20 = 0;
    DAT_14387ab28 = 0;
    DAT_14387ab30 = 0;
    return 0;
}
}   // namespace f4m_142b2f550

// @f4 0x142b2f590
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchTexTGTexTG''   d3d1x_shaderdescs.cpp:30029
namespace f4m_142b2f5a0 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VBatchTexTGTexTG_size;
extern int DAT_14387afd8;
extern void* DAT_14387b038;
extern void* DAT_14387b040;
extern void* DAT_14387b048;
extern void* DAT_14387b050;
extern void* DAT_14387b058;
extern void* DAT_14387b060;
extern void* DAT_14387b068;
extern void* DAT_14387b070;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchTexTGTexTG()
{
    DAT_14387afd8 = Render_D3D1x_pBinary_D3D1xFL91_VBatchTexTGTexTG_size;
    DAT_14387b038 = 0;
    DAT_14387b040 = 0;
    DAT_14387b048 = 0;
    DAT_14387b050 = 0;
    DAT_14387b058 = 0;
    DAT_14387b060 = 0;
    DAT_14387b068 = 0;
    DAT_14387b070 = 0;
    return 0;
}
}   // namespace f4m_142b2f5a0

// @f4 0x142b2f5e0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchTexTGTexTGCxform''   d3d1x_shaderdescs.cpp:30046
namespace f4m_142b2f5f0 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VBatchTexTGTexTGCxform_size;
extern int DAT_14387b098;
extern void* DAT_14387b0f8;
extern void* DAT_14387b100;
extern void* DAT_14387b108;
extern void* DAT_14387b110;
extern void* DAT_14387b118;
extern void* DAT_14387b120;
extern void* DAT_14387b128;
extern void* DAT_14387b130;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchTexTGTexTGCxform()
{
    DAT_14387b098 = Render_D3D1x_pBinary_D3D1xFL91_VBatchTexTGTexTGCxform_size;
    DAT_14387b0f8 = 0;
    DAT_14387b100 = 0;
    DAT_14387b108 = 0;
    DAT_14387b110 = 0;
    DAT_14387b118 = 0;
    DAT_14387b120 = 0;
    DAT_14387b128 = 0;
    DAT_14387b130 = 0;
    return 0;
}
}   // namespace f4m_142b2f5f0

// @f4 0x142b2f630
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchTexTGVertex''   d3d1x_shaderdescs.cpp:30063
namespace f4m_142b2f640 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL91_VBatchTexTGVertex_size;
    extern uint32_t DAT_14387b158;
    extern uint64_t DAT_14387b1d8;
    extern uint64_t DAT_14387b1e0;
    extern uint64_t DAT_14387b1e8;
    extern uint64_t DAT_14387b1f0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchTexTGVertex()
{
    DAT_14387b158 = Render_D3D1x_pBinary_D3D1xFL91_VBatchTexTGVertex_size;
    DAT_14387b1d8 = 0;
    DAT_14387b1e0 = 0;
    DAT_14387b1e8 = 0;
    DAT_14387b1f0 = 0;
}
}   // namespace f4m_142b2f640

// @f4 0x142b2f660
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchTexTGVertexCxform''   d3d1x_shaderdescs.cpp:30081
namespace f4m_142b2f670 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL91_VBatchTexTGVertexCxform_size;
    extern uint32_t DAT_14387b218;
    extern uint64_t DAT_14387b298;
    extern uint64_t DAT_14387b2a0;
    extern uint64_t DAT_14387b2a8;
    extern uint64_t DAT_14387b2b0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchTexTGVertexCxform()
{
    DAT_14387b218 = Render_D3D1x_pBinary_D3D1xFL91_VBatchTexTGVertexCxform_size;
    DAT_14387b298 = 0;
    DAT_14387b2a0 = 0;
    DAT_14387b2a8 = 0;
    DAT_14387b2b0 = 0;
}
}   // namespace f4m_142b2f670

// @f4 0x142b2f690
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchTexUV''   d3d1x_shaderdescs.cpp:30481
namespace f4m_142b2f6a0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL91_VBatchTexUV_size;
    extern uint32_t DAT_14387c358;
    extern uint64_t DAT_14387c3d8;
    extern uint64_t DAT_14387c3e0;
    extern uint64_t DAT_14387c3e8;
    extern uint64_t DAT_14387c3f0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchTexUV()
{
    DAT_14387c358 = Render_D3D1x_pBinary_D3D1xFL91_VBatchTexUV_size;
    DAT_14387c3d8 = 0;
    DAT_14387c3e0 = 0;
    DAT_14387c3e8 = 0;
    DAT_14387c3f0 = 0;
}
}   // namespace f4m_142b2f6a0

// @f4 0x142b2f6c0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchTexUVCxform''   d3d1x_shaderdescs.cpp:30499
namespace f4m_142b2f6d0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL91_VBatchTexUVCxform_size;
    extern uint32_t DAT_14387c418;
    extern uint64_t DAT_14387c498;
    extern uint64_t DAT_14387c4a0;
    extern uint64_t DAT_14387c4a8;
    extern uint64_t DAT_14387c4b0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchTexUVCxform()
{
    DAT_14387c418 = Render_D3D1x_pBinary_D3D1xFL91_VBatchTexUVCxform_size;
    DAT_14387c498 = 0;
    DAT_14387c4a0 = 0;
    DAT_14387c4a8 = 0;
    DAT_14387c4b0 = 0;
}
}   // namespace f4m_142b2f6d0

// @f4 0x142b2f700
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchVertex''   d3d1x_shaderdescs.cpp:29957
namespace f4m_142b2f710 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL91_VBatchVertex_size;
    extern uint32_t DAT_14387acd8;
    extern uint64_t DAT_14387ad58;
    extern uint64_t DAT_14387ad60;
    extern uint64_t DAT_14387ad68;
    extern uint64_t DAT_14387ad70;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchVertex()
{
    DAT_14387acd8 = Render_D3D1x_pBinary_D3D1xFL91_VBatchVertex_size;
    DAT_14387ad58 = 0;
    DAT_14387ad60 = 0;
    DAT_14387ad68 = 0;
    DAT_14387ad70 = 0;
}
}   // namespace f4m_142b2f710

// @f4 0x142b2f730
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchVertexCxform''   d3d1x_shaderdescs.cpp:29993
namespace f4m_142b2f740 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL91_VBatchVertexCxform_size;
    extern uint32_t DAT_14387ae58;
    extern uint64_t DAT_14387aed8;
    extern uint64_t DAT_14387aee0;
    extern uint64_t DAT_14387aee8;
    extern uint64_t DAT_14387aef0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchVertexCxform()
{
    DAT_14387ae58 = Render_D3D1x_pBinary_D3D1xFL91_VBatchVertexCxform_size;
    DAT_14387aed8 = 0;
    DAT_14387aee0 = 0;
    DAT_14387aee8 = 0;
    DAT_14387aef0 = 0;
}
}   // namespace f4m_142b2f740

// @f4 0x142b2f760
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchVertexCxformEAlpha''   d3d1x_shaderdescs.cpp:30011
namespace f4m_142b2f770 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL91_VBatchVertexCxformEAlpha_size;
    extern uint32_t DAT_14387af18;
    extern uint64_t DAT_14387af98;
    extern uint64_t DAT_14387afa0;
    extern uint64_t DAT_14387afa8;
    extern uint64_t DAT_14387afb0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchVertexCxformEAlpha()
{
    DAT_14387af18 = Render_D3D1x_pBinary_D3D1xFL91_VBatchVertexCxformEAlpha_size;
    DAT_14387af98 = 0;
    DAT_14387afa0 = 0;
    DAT_14387afa8 = 0;
    DAT_14387afb0 = 0;
}
}   // namespace f4m_142b2f770

// @f4 0x142b2f790
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchVertexEAlpha''   d3d1x_shaderdescs.cpp:29975
namespace f4m_142b2f7a0 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL91_VBatchVertexEAlpha_size;
    extern uint32_t DAT_14387ad98;
    extern uint64_t DAT_14387ae18;
    extern uint64_t DAT_14387ae20;
    extern uint64_t DAT_14387ae28;
    extern uint64_t DAT_14387ae30;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchVertexEAlpha()
{
    DAT_14387ad98 = Render_D3D1x_pBinary_D3D1xFL91_VBatchVertexEAlpha_size;
    DAT_14387ae18 = 0;
    DAT_14387ae20 = 0;
    DAT_14387ae28 = 0;
    DAT_14387ae30 = 0;
}
}   // namespace f4m_142b2f7a0

// @f4 0x142b2f7c0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchYUV''   d3d1x_shaderdescs.cpp:30721
namespace f4m_142b2f7d0 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VBatchTexTG_size;
extern int DAT_14387cdd8;
extern void* DAT_14387ce38;
extern void* DAT_14387ce40;
extern void* DAT_14387ce48;
extern void* DAT_14387ce50;
extern void* DAT_14387ce58;
extern void* DAT_14387ce60;
extern void* DAT_14387ce68;
extern void* DAT_14387ce70;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchYUV()
{
    DAT_14387cdd8 = Render_D3D1x_pBinary_D3D1xFL91_VBatchTexTG_size;
    DAT_14387ce38 = 0;
    DAT_14387ce40 = 0;
    DAT_14387ce48 = 0;
    DAT_14387ce50 = 0;
    DAT_14387ce58 = 0;
    DAT_14387ce60 = 0;
    DAT_14387ce68 = 0;
    DAT_14387ce70 = 0;
    return 0;
}
}   // namespace f4m_142b2f7d0

// @f4 0x142b2f810
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchYUVCxform''   d3d1x_shaderdescs.cpp:30755
namespace f4m_142b2f820 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VBatchTexTGCxform_size;
extern int DAT_14387cf58;
extern void* DAT_14387cfb8;
extern void* DAT_14387cfc0;
extern void* DAT_14387cfc8;
extern void* DAT_14387cfd0;
extern void* DAT_14387cfd8;
extern void* DAT_14387cfe0;
extern void* DAT_14387cfe8;
extern void* DAT_14387cff0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchYUVCxform()
{
    DAT_14387cf58 = Render_D3D1x_pBinary_D3D1xFL91_VBatchTexTGCxform_size;
    DAT_14387cfb8 = 0;
    DAT_14387cfc0 = 0;
    DAT_14387cfc8 = 0;
    DAT_14387cfd0 = 0;
    DAT_14387cfd8 = 0;
    DAT_14387cfe0 = 0;
    DAT_14387cfe8 = 0;
    DAT_14387cff0 = 0;
    return 0;
}
}   // namespace f4m_142b2f820

// @f4 0x142b2f860
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchYUVCxformEAlpha''   d3d1x_shaderdescs.cpp:30772
namespace f4m_142b2f870 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VBatchTexTGCxformEAlpha_size;
extern int DAT_14387d018;
extern void* DAT_14387d078;
extern void* DAT_14387d080;
extern void* DAT_14387d088;
extern void* DAT_14387d090;
extern void* DAT_14387d098;
extern void* DAT_14387d0a0;
extern void* DAT_14387d0a8;
extern void* DAT_14387d0b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchYUVCxformEAlpha()
{
    DAT_14387d018 = Render_D3D1x_pBinary_D3D1xFL91_VBatchTexTGCxformEAlpha_size;
    DAT_14387d078 = 0;
    DAT_14387d080 = 0;
    DAT_14387d088 = 0;
    DAT_14387d090 = 0;
    DAT_14387d098 = 0;
    DAT_14387d0a0 = 0;
    DAT_14387d0a8 = 0;
    DAT_14387d0b0 = 0;
    return 0;
}
}   // namespace f4m_142b2f870

// @f4 0x142b2f8b0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VBatchYUVEAlpha''   d3d1x_shaderdescs.cpp:30738
namespace f4m_142b2f8c0 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VBatchTexTGEAlpha_size;
extern int DAT_14387ce98;
extern void* DAT_14387cef8;
extern void* DAT_14387cf00;
extern void* DAT_14387cf08;
extern void* DAT_14387cf10;
extern void* DAT_14387cf18;
extern void* DAT_14387cf20;
extern void* DAT_14387cf28;
extern void* DAT_14387cf30;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VBatchYUVEAlpha()
{
    DAT_14387ce98 = Render_D3D1x_pBinary_D3D1xFL91_VBatchTexTGEAlpha_size;
    DAT_14387cef8 = 0;
    DAT_14387cf00 = 0;
    DAT_14387cf08 = 0;
    DAT_14387cf10 = 0;
    DAT_14387cf18 = 0;
    DAT_14387cf20 = 0;
    DAT_14387cf28 = 0;
    DAT_14387cf30 = 0;
    return 0;
}
}   // namespace f4m_142b2f8c0

// @f4 0x142b2f900
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VDrawableCopyPixels''   d3d1x_shaderdescs.cpp:30857
namespace f4m_142b2f910 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VDrawableCopyPixels_size;
extern int DAT_14387d3d8;
extern void* DAT_14387d438;
extern void* DAT_14387d440;
extern void* DAT_14387d448;
extern void* DAT_14387d450;
extern void* DAT_14387d458;
extern void* DAT_14387d460;
extern void* DAT_14387d468;
extern void* DAT_14387d470;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VDrawableCopyPixels()
{
    DAT_14387d3d8 = Render_D3D1x_pBinary_D3D1xFL91_VDrawableCopyPixels_size;
    DAT_14387d438 = 0;
    DAT_14387d440 = 0;
    DAT_14387d448 = 0;
    DAT_14387d450 = 0;
    DAT_14387d458 = 0;
    DAT_14387d460 = 0;
    DAT_14387d468 = 0;
    DAT_14387d470 = 0;
    return 0;
}
}   // namespace f4m_142b2f910

// @f4 0x142b2f950
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VDrawableCopyPixelsAlpha''   d3d1x_shaderdescs.cpp:30874
namespace f4m_142b2f960 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VDrawableCopyPixelsAlpha_size;
extern int DAT_14387d498;
extern void* DAT_14387d4f8;
extern void* DAT_14387d500;
extern void* DAT_14387d508;
extern void* DAT_14387d510;
extern void* DAT_14387d518;
extern void* DAT_14387d520;
extern void* DAT_14387d528;
extern void* DAT_14387d530;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VDrawableCopyPixelsAlpha()
{
    DAT_14387d498 = Render_D3D1x_pBinary_D3D1xFL91_VDrawableCopyPixelsAlpha_size;
    DAT_14387d4f8 = 0;
    DAT_14387d500 = 0;
    DAT_14387d508 = 0;
    DAT_14387d510 = 0;
    DAT_14387d518 = 0;
    DAT_14387d520 = 0;
    DAT_14387d528 = 0;
    DAT_14387d530 = 0;
    return 0;
}
}   // namespace f4m_142b2f960

// @f4 0x142b2f9a0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VPosition3dSolid''   d3d1x_shaderdescs.cpp:30377
namespace f4m_142b2f9b0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL91_VPosition3dSolid_size;
extern uint32_t DAT_14387bed8;
extern char DAT_14387bf18[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VPosition3dSolid()
{
    DAT_14387bed8 = Render_D3D1x_pBinary_D3D1xFL91_VPosition3dSolid_size;
    memset(DAT_14387bf18, 0, 0x60);
}
}   // namespace f4m_142b2f9b0

// @f4 0x142b2f9c0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VPosition3dTexTG''   d3d1x_shaderdescs.cpp:29683
namespace f4m_142b2f9d0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL91_VPosition3dTexTG_size;
extern uint32_t DAT_14387a0d8;
extern char DAT_14387a118[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VPosition3dTexTG()
{
    DAT_14387a0d8 = Render_D3D1x_pBinary_D3D1xFL91_VPosition3dTexTG_size;
    memset(DAT_14387a118, 0, 0x60);
}
}   // namespace f4m_142b2f9d0

// @f4 0x142b2f9e0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VPosition3dTexTGCxform''   d3d1x_shaderdescs.cpp:29716
namespace f4m_142b2f9f0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL91_VPosition3dTexTGCxform_size;
extern uint32_t DAT_14387a258;
extern char DAT_14387a298[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VPosition3dTexTGCxform()
{
    DAT_14387a258 = Render_D3D1x_pBinary_D3D1xFL91_VPosition3dTexTGCxform_size;
    memset(DAT_14387a298, 0, 0x60);
}
}   // namespace f4m_142b2f9f0

// @f4 0x142b2fa00
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VPosition3dTexTGCxformEAlpha''   d3d1x_shaderdescs.cpp:29732
namespace f4m_142b2fa10 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VPosition3dTexTGCxformEAlpha_size;
extern int DAT_14387a318;
extern void* DAT_14387a378;
extern void* DAT_14387a380;
extern void* DAT_14387a388;
extern void* DAT_14387a390;
extern void* DAT_14387a398;
extern void* DAT_14387a3a0;
extern void* DAT_14387a3a8;
extern void* DAT_14387a3b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VPosition3dTexTGCxformEAlpha()
{
    DAT_14387a318 = Render_D3D1x_pBinary_D3D1xFL91_VPosition3dTexTGCxformEAlpha_size;
    DAT_14387a378 = 0;
    DAT_14387a380 = 0;
    DAT_14387a388 = 0;
    DAT_14387a390 = 0;
    DAT_14387a398 = 0;
    DAT_14387a3a0 = 0;
    DAT_14387a3a8 = 0;
    DAT_14387a3b0 = 0;
    return 0;
}
}   // namespace f4m_142b2fa10

// @f4 0x142b2fa50
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VPosition3dTexTGEAlpha''   d3d1x_shaderdescs.cpp:29699
namespace f4m_142b2fa60 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VPosition3dTexTGEAlpha_size;
extern int DAT_14387a198;
extern void* DAT_14387a1f8;
extern void* DAT_14387a200;
extern void* DAT_14387a208;
extern void* DAT_14387a210;
extern void* DAT_14387a218;
extern void* DAT_14387a220;
extern void* DAT_14387a228;
extern void* DAT_14387a230;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VPosition3dTexTGEAlpha()
{
    DAT_14387a198 = Render_D3D1x_pBinary_D3D1xFL91_VPosition3dTexTGEAlpha_size;
    DAT_14387a1f8 = 0;
    DAT_14387a200 = 0;
    DAT_14387a208 = 0;
    DAT_14387a210 = 0;
    DAT_14387a218 = 0;
    DAT_14387a220 = 0;
    DAT_14387a228 = 0;
    DAT_14387a230 = 0;
    return 0;
}
}   // namespace f4m_142b2fa60

// @f4 0x142b2faa0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VPosition3dTexTGTexTG''   d3d1x_shaderdescs.cpp:29819
namespace f4m_142b2fab0 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VPosition3dTexTGTexTG_size;
extern int DAT_14387a6d8;
extern void* DAT_14387a738;
extern void* DAT_14387a740;
extern void* DAT_14387a748;
extern void* DAT_14387a750;
extern void* DAT_14387a758;
extern void* DAT_14387a760;
extern void* DAT_14387a768;
extern void* DAT_14387a770;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VPosition3dTexTGTexTG()
{
    DAT_14387a6d8 = Render_D3D1x_pBinary_D3D1xFL91_VPosition3dTexTGTexTG_size;
    DAT_14387a738 = 0;
    DAT_14387a740 = 0;
    DAT_14387a748 = 0;
    DAT_14387a750 = 0;
    DAT_14387a758 = 0;
    DAT_14387a760 = 0;
    DAT_14387a768 = 0;
    DAT_14387a770 = 0;
    return 0;
}
}   // namespace f4m_142b2fab0

// @f4 0x142b2faf0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VPosition3dTexTGTexTGCxform''   d3d1x_shaderdescs.cpp:29836
namespace f4m_142b2fb00 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VPosition3dTexTGTexTGCxform_size;
extern int DAT_14387a798;
extern void* DAT_14387a7f8;
extern void* DAT_14387a800;
extern void* DAT_14387a808;
extern void* DAT_14387a810;
extern void* DAT_14387a818;
extern void* DAT_14387a820;
extern void* DAT_14387a828;
extern void* DAT_14387a830;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VPosition3dTexTGTexTGCxform()
{
    DAT_14387a798 = Render_D3D1x_pBinary_D3D1xFL91_VPosition3dTexTGTexTGCxform_size;
    DAT_14387a7f8 = 0;
    DAT_14387a800 = 0;
    DAT_14387a808 = 0;
    DAT_14387a810 = 0;
    DAT_14387a818 = 0;
    DAT_14387a820 = 0;
    DAT_14387a828 = 0;
    DAT_14387a830 = 0;
    return 0;
}
}   // namespace f4m_142b2fb00

// @f4 0x142b2fb40
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VPosition3dTexTGVertex''   d3d1x_shaderdescs.cpp:29853
namespace f4m_142b2fb50 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL91_VPosition3dTexTGVertex_size;
    extern uint32_t DAT_14387a858;
    extern uint64_t DAT_14387a8d8;
    extern uint64_t DAT_14387a8e0;
    extern uint64_t DAT_14387a8e8;
    extern uint64_t DAT_14387a8f0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VPosition3dTexTGVertex()
{
    DAT_14387a858 = Render_D3D1x_pBinary_D3D1xFL91_VPosition3dTexTGVertex_size;
    DAT_14387a8d8 = 0;
    DAT_14387a8e0 = 0;
    DAT_14387a8e8 = 0;
    DAT_14387a8f0 = 0;
}
}   // namespace f4m_142b2fb50

// @f4 0x142b2fb70
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VPosition3dTexTGVertexCxform''   d3d1x_shaderdescs.cpp:29871
namespace f4m_142b2fb80 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL91_VPosition3dTexTGVertexCxform_size;
    extern uint32_t DAT_14387a918;
    extern uint64_t DAT_14387a998;
    extern uint64_t DAT_14387a9a0;
    extern uint64_t DAT_14387a9a8;
    extern uint64_t DAT_14387a9b0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VPosition3dTexTGVertexCxform()
{
    DAT_14387a918 = Render_D3D1x_pBinary_D3D1xFL91_VPosition3dTexTGVertexCxform_size;
    DAT_14387a998 = 0;
    DAT_14387a9a0 = 0;
    DAT_14387a9a8 = 0;
    DAT_14387a9b0 = 0;
}
}   // namespace f4m_142b2fb80

// @f4 0x142b2fba0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VPosition3dTexUV''   d3d1x_shaderdescs.cpp:30411
namespace f4m_142b2fbb0 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VPosition3dTexUV_size;
extern int DAT_14387c058;
extern void* DAT_14387c0b8;
extern void* DAT_14387c0c0;
extern void* DAT_14387c0c8;
extern void* DAT_14387c0d0;
extern void* DAT_14387c0d8;
extern void* DAT_14387c0e0;
extern void* DAT_14387c0e8;
extern void* DAT_14387c0f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VPosition3dTexUV()
{
    DAT_14387c058 = Render_D3D1x_pBinary_D3D1xFL91_VPosition3dTexUV_size;
    DAT_14387c0b8 = 0;
    DAT_14387c0c0 = 0;
    DAT_14387c0c8 = 0;
    DAT_14387c0d0 = 0;
    DAT_14387c0d8 = 0;
    DAT_14387c0e0 = 0;
    DAT_14387c0e8 = 0;
    DAT_14387c0f0 = 0;
    return 0;
}
}   // namespace f4m_142b2fbb0

// @f4 0x142b2fbf0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VPosition3dTexUVCxform''   d3d1x_shaderdescs.cpp:30428
namespace f4m_142b2fc00 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VPosition3dTexUVCxform_size;
extern int DAT_14387c118;
extern void* DAT_14387c178;
extern void* DAT_14387c180;
extern void* DAT_14387c188;
extern void* DAT_14387c190;
extern void* DAT_14387c198;
extern void* DAT_14387c1a0;
extern void* DAT_14387c1a8;
extern void* DAT_14387c1b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VPosition3dTexUVCxform()
{
    DAT_14387c118 = Render_D3D1x_pBinary_D3D1xFL91_VPosition3dTexUVCxform_size;
    DAT_14387c178 = 0;
    DAT_14387c180 = 0;
    DAT_14387c188 = 0;
    DAT_14387c190 = 0;
    DAT_14387c198 = 0;
    DAT_14387c1a0 = 0;
    DAT_14387c1a8 = 0;
    DAT_14387c1b0 = 0;
    return 0;
}
}   // namespace f4m_142b2fc00

// @f4 0x142b2fc40
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VPosition3dText''   d3d1x_shaderdescs.cpp:30393
namespace f4m_142b2fc50 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL91_VPosition3dText_size;
    extern uint32_t DAT_14387bf98;
    extern uint64_t DAT_14387c018;
    extern uint64_t DAT_14387c020;
    extern uint64_t DAT_14387c028;
    extern uint64_t DAT_14387c030;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VPosition3dText()
{
    DAT_14387bf98 = Render_D3D1x_pBinary_D3D1xFL91_VPosition3dText_size;
    DAT_14387c018 = 0;
    DAT_14387c020 = 0;
    DAT_14387c028 = 0;
    DAT_14387c030 = 0;
}
}   // namespace f4m_142b2fc50

// @f4 0x142b2fc70
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VPosition3dVertex''   d3d1x_shaderdescs.cpp:29749
namespace f4m_142b2fc80 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VPosition3dVertex_size;
extern int DAT_14387a3d8;
extern void* DAT_14387a438;
extern void* DAT_14387a440;
extern void* DAT_14387a448;
extern void* DAT_14387a450;
extern void* DAT_14387a458;
extern void* DAT_14387a460;
extern void* DAT_14387a468;
extern void* DAT_14387a470;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VPosition3dVertex()
{
    DAT_14387a3d8 = Render_D3D1x_pBinary_D3D1xFL91_VPosition3dVertex_size;
    DAT_14387a438 = 0;
    DAT_14387a440 = 0;
    DAT_14387a448 = 0;
    DAT_14387a450 = 0;
    DAT_14387a458 = 0;
    DAT_14387a460 = 0;
    DAT_14387a468 = 0;
    DAT_14387a470 = 0;
    return 0;
}
}   // namespace f4m_142b2fc80

// @f4 0x142b2fcc0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VPosition3dVertexCxform''   d3d1x_shaderdescs.cpp:29784
namespace f4m_142b2fcd0 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VPosition3dVertexCxform_size;
extern int DAT_14387a558;
extern void* DAT_14387a5b8;
extern void* DAT_14387a5c0;
extern void* DAT_14387a5c8;
extern void* DAT_14387a5d0;
extern void* DAT_14387a5d8;
extern void* DAT_14387a5e0;
extern void* DAT_14387a5e8;
extern void* DAT_14387a5f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VPosition3dVertexCxform()
{
    DAT_14387a558 = Render_D3D1x_pBinary_D3D1xFL91_VPosition3dVertexCxform_size;
    DAT_14387a5b8 = 0;
    DAT_14387a5c0 = 0;
    DAT_14387a5c8 = 0;
    DAT_14387a5d0 = 0;
    DAT_14387a5d8 = 0;
    DAT_14387a5e0 = 0;
    DAT_14387a5e8 = 0;
    DAT_14387a5f0 = 0;
    return 0;
}
}   // namespace f4m_142b2fcd0

// @f4 0x142b2fd10
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VPosition3dVertexCxformEAlpha''   d3d1x_shaderdescs.cpp:29801
namespace f4m_142b2fd20 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL91_VPosition3dVertexCxformEAlpha_size;
    extern uint32_t DAT_14387a618;
    extern uint64_t DAT_14387a698;
    extern uint64_t DAT_14387a6a0;
    extern uint64_t DAT_14387a6a8;
    extern uint64_t DAT_14387a6b0;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VPosition3dVertexCxformEAlpha()
{
    DAT_14387a618 = Render_D3D1x_pBinary_D3D1xFL91_VPosition3dVertexCxformEAlpha_size;
    DAT_14387a698 = 0;
    DAT_14387a6a0 = 0;
    DAT_14387a6a8 = 0;
    DAT_14387a6b0 = 0;
}
}   // namespace f4m_142b2fd20

// @f4 0x142b2fd40
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VPosition3dVertexEAlpha''   d3d1x_shaderdescs.cpp:29766
namespace f4m_142b2fd50 {
extern "C" {
    extern uint32_t Render_D3D1x_pBinary_D3D1xFL91_VPosition3dVertexEAlpha_size;
    extern uint32_t DAT_14387a498;
    extern uint64_t DAT_14387a518;
    extern uint64_t DAT_14387a520;
    extern uint64_t DAT_14387a528;
    extern uint64_t DAT_14387a530;
}

extern "C" void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VPosition3dVertexEAlpha()
{
    DAT_14387a498 = Render_D3D1x_pBinary_D3D1xFL91_VPosition3dVertexEAlpha_size;
    DAT_14387a518 = 0;
    DAT_14387a520 = 0;
    DAT_14387a528 = 0;
    DAT_14387a530 = 0;
}
}   // namespace f4m_142b2fd50

// @f4 0x142b2fd70
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VPosition3dYUV''   d3d1x_shaderdescs.cpp:30655
namespace f4m_142b2fd80 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL91_VPosition3dTexTG_size;
extern uint32_t DAT_14387cad8;
extern char DAT_14387cb18[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VPosition3dYUV()
{
    DAT_14387cad8 = Render_D3D1x_pBinary_D3D1xFL91_VPosition3dTexTG_size;
    memset(DAT_14387cb18, 0, 0x60);
}
}   // namespace f4m_142b2fd80

// @f4 0x142b2fd90
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VPosition3dYUVCxform''   d3d1x_shaderdescs.cpp:30688
namespace f4m_142b2fda0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL91_VPosition3dTexTGCxform_size;
extern uint32_t DAT_14387cc58;
extern char DAT_14387cc98[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VPosition3dYUVCxform()
{
    DAT_14387cc58 = Render_D3D1x_pBinary_D3D1xFL91_VPosition3dTexTGCxform_size;
    memset(DAT_14387cc98, 0, 0x60);
}
}   // namespace f4m_142b2fda0

// @f4 0x142b2fdb0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VPosition3dYUVCxformEAlpha''   d3d1x_shaderdescs.cpp:30704
namespace f4m_142b2fdc0 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VPosition3dTexTGCxformEAlpha_size;
extern int DAT_14387cd18;
extern void* DAT_14387cd78;
extern void* DAT_14387cd80;
extern void* DAT_14387cd88;
extern void* DAT_14387cd90;
extern void* DAT_14387cd98;
extern void* DAT_14387cda0;
extern void* DAT_14387cda8;
extern void* DAT_14387cdb0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VPosition3dYUVCxformEAlpha()
{
    DAT_14387cd18 = Render_D3D1x_pBinary_D3D1xFL91_VPosition3dTexTGCxformEAlpha_size;
    DAT_14387cd78 = 0;
    DAT_14387cd80 = 0;
    DAT_14387cd88 = 0;
    DAT_14387cd90 = 0;
    DAT_14387cd98 = 0;
    DAT_14387cda0 = 0;
    DAT_14387cda8 = 0;
    DAT_14387cdb0 = 0;
    return 0;
}
}   // namespace f4m_142b2fdc0

// @f4 0x142b2fe00
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VPosition3dYUVEAlpha''   d3d1x_shaderdescs.cpp:30671
namespace f4m_142b2fe10 {
// Global state block reset by its static initializer.
struct StaticStateBlock {
    uint32_t mode;
    uint8_t reserved[0x5c];
    void* entries[8];
};

extern StaticStateBlock DAT_14387cb98;
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL91_VPosition3dTexTGEAlpha_size;   // the initial mode

// src: reasoned name (dynamic initializer: sets the block's mode and clears its entry table)
void InitStaticStateBlock_14387cb98()
{
    DAT_14387cb98.mode = Render_D3D1x_pBinary_D3D1xFL91_VPosition3dTexTGEAlpha_size;
    for (int i = 0; i < 8; ++i) {
        DAT_14387cb98.entries[i] = nullptr;
    }
}
}   // namespace f4m_142b2fe10

// @f4 0x142b2fe50
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VSolid''   d3d1x_shaderdescs.cpp:30309
namespace f4m_142b2fe60 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL91_VSolid_size;
extern uint32_t DAT_14387bbd8;
extern char DAT_14387bc18[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VSolid()
{
    DAT_14387bbd8 = Render_D3D1x_pBinary_D3D1xFL91_VSolid_size;
    memset(DAT_14387bc18, 0, 0x60);
}
}   // namespace f4m_142b2fe60

// @f4 0x142b2fe70
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VTexTG''   d3d1x_shaderdescs.cpp:29477
namespace f4m_142b2fe80 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL91_VTexTG_size;
extern uint32_t DAT_1438797d8;
extern char DAT_143879818[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VTexTG()
{
    DAT_1438797d8 = Render_D3D1x_pBinary_D3D1xFL91_VTexTG_size;
    memset(DAT_143879818, 0, 0x60);
}
}   // namespace f4m_142b2fe80

// @f4 0x142b2fe90
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VTexTGCxform''   d3d1x_shaderdescs.cpp:29510
namespace f4m_142b2fea0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL91_VTexTGCxform_size;
extern uint32_t DAT_143879958;
extern char DAT_143879998[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VTexTGCxform()
{
    DAT_143879958 = Render_D3D1x_pBinary_D3D1xFL91_VTexTGCxform_size;
    memset(DAT_143879998, 0, 0x60);
}
}   // namespace f4m_142b2fea0

// @f4 0x142b2feb0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VTexTGCxformEAlpha''   d3d1x_shaderdescs.cpp:29526
namespace f4m_142b2fec0 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VTexTGCxformEAlpha_size;
extern int DAT_143879a18;
extern void* DAT_143879a78;
extern void* DAT_143879a80;
extern void* DAT_143879a88;
extern void* DAT_143879a90;
extern void* DAT_143879a98;
extern void* DAT_143879aa0;
extern void* DAT_143879aa8;
extern void* DAT_143879ab0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VTexTGCxformEAlpha()
{
    DAT_143879a18 = Render_D3D1x_pBinary_D3D1xFL91_VTexTGCxformEAlpha_size;
    DAT_143879a78 = 0;
    DAT_143879a80 = 0;
    DAT_143879a88 = 0;
    DAT_143879a90 = 0;
    DAT_143879a98 = 0;
    DAT_143879aa0 = 0;
    DAT_143879aa8 = 0;
    DAT_143879ab0 = 0;
    return 0;
}
}   // namespace f4m_142b2fec0

// @f4 0x142b2ff00
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VTexTGEAlpha''   d3d1x_shaderdescs.cpp:29493
namespace f4m_142b2ff10 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VTexTGEAlpha_size;
extern int DAT_143879898;
extern void* DAT_1438798f8;
extern void* DAT_143879900;
extern void* DAT_143879908;
extern void* DAT_143879910;
extern void* DAT_143879918;
extern void* DAT_143879920;
extern void* DAT_143879928;
extern void* DAT_143879930;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VTexTGEAlpha()
{
    DAT_143879898 = Render_D3D1x_pBinary_D3D1xFL91_VTexTGEAlpha_size;
    DAT_1438798f8 = 0;
    DAT_143879900 = 0;
    DAT_143879908 = 0;
    DAT_143879910 = 0;
    DAT_143879918 = 0;
    DAT_143879920 = 0;
    DAT_143879928 = 0;
    DAT_143879930 = 0;
    return 0;
}
}   // namespace f4m_142b2ff10

// @f4 0x142b2ff50
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VTexTGTexTG''   d3d1x_shaderdescs.cpp:29613
namespace f4m_142b2ff60 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VTexTGTexTG_size;
extern int DAT_143879dd8;
extern void* DAT_143879e38;
extern void* DAT_143879e40;
extern void* DAT_143879e48;
extern void* DAT_143879e50;
extern void* DAT_143879e58;
extern void* DAT_143879e60;
extern void* DAT_143879e68;
extern void* DAT_143879e70;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VTexTGTexTG()
{
    DAT_143879dd8 = Render_D3D1x_pBinary_D3D1xFL91_VTexTGTexTG_size;
    DAT_143879e38 = 0;
    DAT_143879e40 = 0;
    DAT_143879e48 = 0;
    DAT_143879e50 = 0;
    DAT_143879e58 = 0;
    DAT_143879e60 = 0;
    DAT_143879e68 = 0;
    DAT_143879e70 = 0;
    return 0;
}
}   // namespace f4m_142b2ff60

// @f4 0x142b2ffa0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VTexTGTexTGCxform''   d3d1x_shaderdescs.cpp:29630
namespace f4m_142b2ffb0 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VTexTGTexTGCxform_size;
extern int DAT_143879e98;
extern void* DAT_143879ef8;
extern void* DAT_143879f00;
extern void* DAT_143879f08;
extern void* DAT_143879f10;
extern void* DAT_143879f18;
extern void* DAT_143879f20;
extern void* DAT_143879f28;
extern void* DAT_143879f30;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VTexTGTexTGCxform()
{
    DAT_143879e98 = Render_D3D1x_pBinary_D3D1xFL91_VTexTGTexTGCxform_size;
    DAT_143879ef8 = 0;
    DAT_143879f00 = 0;
    DAT_143879f08 = 0;
    DAT_143879f10 = 0;
    DAT_143879f18 = 0;
    DAT_143879f20 = 0;
    DAT_143879f28 = 0;
    DAT_143879f30 = 0;
    return 0;
}
}   // namespace f4m_142b2ffb0

// @f4 0x142b2fff0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VTexTGVertex''   d3d1x_shaderdescs.cpp:29647
namespace f4m_142b30000 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VTexTGVertex_size;
extern int DAT_143879f58;
extern void* DAT_143879fd8;
extern void* DAT_143879fe0;
extern void* DAT_143879fe8;
extern void* DAT_143879ff0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VTexTGVertex()
{
    DAT_143879f58 = Render_D3D1x_pBinary_D3D1xFL91_VTexTGVertex_size;
    DAT_143879fd8 = 0;
    DAT_143879fe0 = 0;
    DAT_143879fe8 = 0;
    DAT_143879ff0 = 0;
    return 0;
}
}   // namespace f4m_142b30000

// @f4 0x142b30020
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VTexTGVertexCxform''   d3d1x_shaderdescs.cpp:29665
namespace f4m_142b30030 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VTexTGVertexCxform_size;
extern int DAT_14387a018;
extern void* DAT_14387a098;
extern void* DAT_14387a0a0;
extern void* DAT_14387a0a8;
extern void* DAT_14387a0b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VTexTGVertexCxform()
{
    DAT_14387a018 = Render_D3D1x_pBinary_D3D1xFL91_VTexTGVertexCxform_size;
    DAT_14387a098 = 0;
    DAT_14387a0a0 = 0;
    DAT_14387a0a8 = 0;
    DAT_14387a0b0 = 0;
    return 0;
}
}   // namespace f4m_142b30030

// @f4 0x142b30050
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VTexUV''   d3d1x_shaderdescs.cpp:30343
namespace f4m_142b30060 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VTexUV_size;
extern int DAT_14387bd58;
extern void* DAT_14387bdb8;
extern void* DAT_14387bdc0;
extern void* DAT_14387bdc8;
extern void* DAT_14387bdd0;
extern void* DAT_14387bdd8;
extern void* DAT_14387bde0;
extern void* DAT_14387bde8;
extern void* DAT_14387bdf0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VTexUV()
{
    DAT_14387bd58 = Render_D3D1x_pBinary_D3D1xFL91_VTexUV_size;
    DAT_14387bdb8 = 0;
    DAT_14387bdc0 = 0;
    DAT_14387bdc8 = 0;
    DAT_14387bdd0 = 0;
    DAT_14387bdd8 = 0;
    DAT_14387bde0 = 0;
    DAT_14387bde8 = 0;
    DAT_14387bdf0 = 0;
    return 0;
}
}   // namespace f4m_142b30060

// @f4 0x142b300a0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VTexUVCxform''   d3d1x_shaderdescs.cpp:30360
namespace f4m_142b300b0 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VTexUVCxform_size;
extern int DAT_14387be18;
extern void* DAT_14387be78;
extern void* DAT_14387be80;
extern void* DAT_14387be88;
extern void* DAT_14387be90;
extern void* DAT_14387be98;
extern void* DAT_14387bea0;
extern void* DAT_14387bea8;
extern void* DAT_14387beb0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VTexUVCxform()
{
    DAT_14387be18 = Render_D3D1x_pBinary_D3D1xFL91_VTexUVCxform_size;
    DAT_14387be78 = 0;
    DAT_14387be80 = 0;
    DAT_14387be88 = 0;
    DAT_14387be90 = 0;
    DAT_14387be98 = 0;
    DAT_14387bea0 = 0;
    DAT_14387bea8 = 0;
    DAT_14387beb0 = 0;
    return 0;
}
}   // namespace f4m_142b300b0

// @f4 0x142b300f0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VText''   d3d1x_shaderdescs.cpp:30325
namespace f4m_142b30100 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VText_size;
extern int DAT_14387bc98;
extern void* DAT_14387bd18;
extern void* DAT_14387bd20;
extern void* DAT_14387bd28;
extern void* DAT_14387bd30;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VText()
{
    DAT_14387bc98 = Render_D3D1x_pBinary_D3D1xFL91_VText_size;
    DAT_14387bd18 = 0;
    DAT_14387bd20 = 0;
    DAT_14387bd28 = 0;
    DAT_14387bd30 = 0;
    return 0;
}
}   // namespace f4m_142b30100

// @f4 0x142b30120
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VVertex''   d3d1x_shaderdescs.cpp:29543
namespace f4m_142b30130 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VVertex_size;
extern int DAT_143879ad8;
extern void* DAT_143879b38;
extern void* DAT_143879b40;
extern void* DAT_143879b48;
extern void* DAT_143879b50;
extern void* DAT_143879b58;
extern void* DAT_143879b60;
extern void* DAT_143879b68;
extern void* DAT_143879b70;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VVertex()
{
    DAT_143879ad8 = Render_D3D1x_pBinary_D3D1xFL91_VVertex_size;
    DAT_143879b38 = 0;
    DAT_143879b40 = 0;
    DAT_143879b48 = 0;
    DAT_143879b50 = 0;
    DAT_143879b58 = 0;
    DAT_143879b60 = 0;
    DAT_143879b68 = 0;
    DAT_143879b70 = 0;
    return 0;
}
}   // namespace f4m_142b30130

// @f4 0x142b30170
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VVertexCxform''   d3d1x_shaderdescs.cpp:29578
namespace f4m_142b30180 {
// The module's shared state: one setting dword refreshed from the engine defaults, and
// eight runtime slots cleared to empty before first use.
extern unsigned int Render_D3D1x_pBinary_D3D1xFL91_VVertexCxform_size;
extern unsigned int DAT_143879c58;
extern unsigned long long DAT_143879cb8;
extern unsigned long long DAT_143879cc0;
extern unsigned long long DAT_143879cc8;
extern unsigned long long DAT_143879cd0;
extern unsigned long long DAT_143879cd8;
extern unsigned long long DAT_143879ce0;
extern unsigned long long DAT_143879ce8;
extern unsigned long long DAT_143879cf0;

// One-time reset of the module state: the setting dword is refreshed from its default and
// the eight runtime slots are cleared.
void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VVertexCxform() {
    DAT_143879c58 = Render_D3D1x_pBinary_D3D1xFL91_VVertexCxform_size;
    DAT_143879cb8 = 0;
    DAT_143879cc0 = 0;
    DAT_143879cc8 = 0;
    DAT_143879cd0 = 0;
    DAT_143879cd8 = 0;
    DAT_143879ce0 = 0;
    DAT_143879ce8 = 0;
    DAT_143879cf0 = 0;
}
}   // namespace f4m_142b30180

// @f4 0x142b301c0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VVertexCxformEAlpha''   d3d1x_shaderdescs.cpp:29595
namespace f4m_142b301d0 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VVertexCxformEAlpha_size;
extern int DAT_143879d18;
extern void* DAT_143879d98;
extern void* DAT_143879da0;
extern void* DAT_143879da8;
extern void* DAT_143879db0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VVertexCxformEAlpha()
{
    DAT_143879d18 = Render_D3D1x_pBinary_D3D1xFL91_VVertexCxformEAlpha_size;
    DAT_143879d98 = 0;
    DAT_143879da0 = 0;
    DAT_143879da8 = 0;
    DAT_143879db0 = 0;
    return 0;
}
}   // namespace f4m_142b301d0

// @f4 0x142b301f0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VVertexEAlpha''   d3d1x_shaderdescs.cpp:29560
namespace f4m_142b30200 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VVertexEAlpha_size;
extern int DAT_143879b98;
extern void* DAT_143879c18;
extern void* DAT_143879c20;
extern void* DAT_143879c28;
extern void* DAT_143879c30;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VVertexEAlpha()
{
    DAT_143879b98 = Render_D3D1x_pBinary_D3D1xFL91_VVertexEAlpha_size;
    DAT_143879c18 = 0;
    DAT_143879c20 = 0;
    DAT_143879c28 = 0;
    DAT_143879c30 = 0;
    return 0;
}
}   // namespace f4m_142b30200

// @f4 0x142b30220
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VYUV''   d3d1x_shaderdescs.cpp:30589
namespace f4m_142b30230 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL91_VTexTG_size;
extern uint32_t DAT_14387c7d8;
extern char DAT_14387c818[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VYUV()
{
    DAT_14387c7d8 = Render_D3D1x_pBinary_D3D1xFL91_VTexTG_size;
    memset(DAT_14387c818, 0, 0x60);
}
}   // namespace f4m_142b30230

// @f4 0x142b30240
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VYUVCxform''   d3d1x_shaderdescs.cpp:30622
namespace f4m_142b30250 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL91_VTexTGCxform_size;
extern uint32_t DAT_14387c958;
extern char DAT_14387c998[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VYUVCxform()
{
    DAT_14387c958 = Render_D3D1x_pBinary_D3D1xFL91_VTexTGCxform_size;
    memset(DAT_14387c998, 0, 0x60);
}
}   // namespace f4m_142b30250

// @f4 0x142b30260
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VYUVCxformEAlpha''   d3d1x_shaderdescs.cpp:30638
namespace f4m_142b30270 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VTexTGCxformEAlpha_size;
extern int DAT_14387ca18;
extern void* DAT_14387ca78;
extern void* DAT_14387ca80;
extern void* DAT_14387ca88;
extern void* DAT_14387ca90;
extern void* DAT_14387ca98;
extern void* DAT_14387caa0;
extern void* DAT_14387caa8;
extern void* DAT_14387cab0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VYUVCxformEAlpha()
{
    DAT_14387ca18 = Render_D3D1x_pBinary_D3D1xFL91_VTexTGCxformEAlpha_size;
    DAT_14387ca78 = 0;
    DAT_14387ca80 = 0;
    DAT_14387ca88 = 0;
    DAT_14387ca90 = 0;
    DAT_14387ca98 = 0;
    DAT_14387caa0 = 0;
    DAT_14387caa8 = 0;
    DAT_14387cab0 = 0;
    return 0;
}
}   // namespace f4m_142b30270

// @f4 0x142b302b0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL91_VYUVEAlpha''   d3d1x_shaderdescs.cpp:30605
namespace f4m_142b302c0 {
extern int Render_D3D1x_pBinary_D3D1xFL91_VTexTGEAlpha_size;
extern int DAT_14387c898;
extern void* DAT_14387c8f8;
extern void* DAT_14387c900;
extern void* DAT_14387c908;
extern void* DAT_14387c910;
extern void* DAT_14387c918;
extern void* DAT_14387c920;
extern void* DAT_14387c928;
extern void* DAT_14387c930;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL91_VYUVEAlpha()
{
    DAT_14387c898 = Render_D3D1x_pBinary_D3D1xFL91_VTexTGEAlpha_size;
    DAT_14387c8f8 = 0;
    DAT_14387c900 = 0;
    DAT_14387c908 = 0;
    DAT_14387c910 = 0;
    DAT_14387c918 = 0;
    DAT_14387c920 = 0;
    DAT_14387c928 = 0;
    DAT_14387c930 = 0;
    return 0;
}
}   // namespace f4m_142b302c0

// @f4 0x142b30300
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchPosition3dSolid''   d3d1x_shaderdescs.cpp:32096
namespace f4m_142b30310 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dSolid_size;
extern int DAT_143880258;
extern void* DAT_1438802b8;
extern void* DAT_1438802c0;
extern void* DAT_1438802c8;
extern void* DAT_1438802d0;
extern void* DAT_1438802d8;
extern void* DAT_1438802e0;
extern void* DAT_1438802e8;
extern void* DAT_1438802f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchPosition3dSolid()
{
    DAT_143880258 = Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dSolid_size;
    DAT_1438802b8 = 0;
    DAT_1438802c0 = 0;
    DAT_1438802c8 = 0;
    DAT_1438802d0 = 0;
    DAT_1438802d8 = 0;
    DAT_1438802e0 = 0;
    DAT_1438802e8 = 0;
    DAT_1438802f0 = 0;
    return 0;
}
}   // namespace f4m_142b30310

// @f4 0x142b30350
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchPosition3dTexTG''   d3d1x_shaderdescs.cpp:31678
namespace f4m_142b30360 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dTexTG_size;
extern int DAT_14387f058;
extern void* DAT_14387f0b8;
extern void* DAT_14387f0c0;
extern void* DAT_14387f0c8;
extern void* DAT_14387f0d0;
extern void* DAT_14387f0d8;
extern void* DAT_14387f0e0;
extern void* DAT_14387f0e8;
extern void* DAT_14387f0f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchPosition3dTexTG()
{
    DAT_14387f058 = Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dTexTG_size;
    DAT_14387f0b8 = 0;
    DAT_14387f0c0 = 0;
    DAT_14387f0c8 = 0;
    DAT_14387f0d0 = 0;
    DAT_14387f0d8 = 0;
    DAT_14387f0e0 = 0;
    DAT_14387f0e8 = 0;
    DAT_14387f0f0 = 0;
    return 0;
}
}   // namespace f4m_142b30360

// @f4 0x142b303a0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchPosition3dTexTGCxform''   d3d1x_shaderdescs.cpp:31712
namespace f4m_142b303b0 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dTexTGCxform_size;
extern int DAT_14387f1d8;
extern void* DAT_14387f238;
extern void* DAT_14387f240;
extern void* DAT_14387f248;
extern void* DAT_14387f250;
extern void* DAT_14387f258;
extern void* DAT_14387f260;
extern void* DAT_14387f268;
extern void* DAT_14387f270;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchPosition3dTexTGCxform()
{
    DAT_14387f1d8 = Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dTexTGCxform_size;
    DAT_14387f238 = 0;
    DAT_14387f240 = 0;
    DAT_14387f248 = 0;
    DAT_14387f250 = 0;
    DAT_14387f258 = 0;
    DAT_14387f260 = 0;
    DAT_14387f268 = 0;
    DAT_14387f270 = 0;
    return 0;
}
}   // namespace f4m_142b303b0

// @f4 0x142b303f0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchPosition3dTexTGCxformEAlpha''   d3d1x_shaderdescs.cpp:31729
namespace f4m_142b30400 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dTexTGCxformEAlpha_size;
extern int DAT_14387f298;
extern void* DAT_14387f2f8;
extern void* DAT_14387f300;
extern void* DAT_14387f308;
extern void* DAT_14387f310;
extern void* DAT_14387f318;
extern void* DAT_14387f320;
extern void* DAT_14387f328;
extern void* DAT_14387f330;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchPosition3dTexTGCxformEAlpha()
{
    DAT_14387f298 = Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dTexTGCxformEAlpha_size;
    DAT_14387f2f8 = 0;
    DAT_14387f300 = 0;
    DAT_14387f308 = 0;
    DAT_14387f310 = 0;
    DAT_14387f318 = 0;
    DAT_14387f320 = 0;
    DAT_14387f328 = 0;
    DAT_14387f330 = 0;
    return 0;
}
}   // namespace f4m_142b30400

// @f4 0x142b30440
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchPosition3dTexTGEAlpha''   d3d1x_shaderdescs.cpp:31695
namespace f4m_142b30450 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dTexTGEAlpha_size;
extern int DAT_14387f118;
extern void* DAT_14387f178;
extern void* DAT_14387f180;
extern void* DAT_14387f188;
extern void* DAT_14387f190;
extern void* DAT_14387f198;
extern void* DAT_14387f1a0;
extern void* DAT_14387f1a8;
extern void* DAT_14387f1b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchPosition3dTexTGEAlpha()
{
    DAT_14387f118 = Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dTexTGEAlpha_size;
    DAT_14387f178 = 0;
    DAT_14387f180 = 0;
    DAT_14387f188 = 0;
    DAT_14387f190 = 0;
    DAT_14387f198 = 0;
    DAT_14387f1a0 = 0;
    DAT_14387f1a8 = 0;
    DAT_14387f1b0 = 0;
    return 0;
}
}   // namespace f4m_142b30450

// @f4 0x142b30490
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchPosition3dTexTGTexTG''   d3d1x_shaderdescs.cpp:31818
namespace f4m_142b304a0 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dTexTGTexTG_size;
extern int DAT_14387f658;
extern void* DAT_14387f6b8;
extern void* DAT_14387f6c0;
extern void* DAT_14387f6c8;
extern void* DAT_14387f6d0;
extern void* DAT_14387f6d8;
extern void* DAT_14387f6e0;
extern void* DAT_14387f6e8;
extern void* DAT_14387f6f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchPosition3dTexTGTexTG()
{
    DAT_14387f658 = Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dTexTGTexTG_size;
    DAT_14387f6b8 = 0;
    DAT_14387f6c0 = 0;
    DAT_14387f6c8 = 0;
    DAT_14387f6d0 = 0;
    DAT_14387f6d8 = 0;
    DAT_14387f6e0 = 0;
    DAT_14387f6e8 = 0;
    DAT_14387f6f0 = 0;
    return 0;
}
}   // namespace f4m_142b304a0

// @f4 0x142b304e0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchPosition3dTexTGTexTGCxform''   d3d1x_shaderdescs.cpp:31835
namespace f4m_142b304f0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dTexTGTexTGCxform_size;

// Global settings block: a limit taken from the default and eight empty slots.
struct GlobalSlots
{
    uint32_t limit;      // 0x00
    uint8_t pad04[0x5c];
    void* slots[8];      // 0x60
};

extern GlobalSlots DAT_14387f718;

// Initializes the global settings block at startup.
void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchPosition3dTexTGTexTGCxform()
{
    DAT_14387f718.limit = Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dTexTGTexTGCxform_size;
    for (int i = 0; i < 8; ++i)
        DAT_14387f718.slots[i] = 0;
}
}   // namespace f4m_142b304f0

// @f4 0x142b30530
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchPosition3dTexTGVertex''   d3d1x_shaderdescs.cpp:31852
namespace f4m_142b30540 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dTexTGVertex_size;
extern int DAT_14387f7d8;
extern void* DAT_14387f858;
extern void* DAT_14387f860;
extern void* DAT_14387f868;
extern void* DAT_14387f870;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchPosition3dTexTGVertex()
{
    DAT_14387f7d8 = Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dTexTGVertex_size;
    DAT_14387f858 = 0;
    DAT_14387f860 = 0;
    DAT_14387f868 = 0;
    DAT_14387f870 = 0;
    return 0;
}
}   // namespace f4m_142b30540

// @f4 0x142b30560
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchPosition3dTexTGVertexCxform''   d3d1x_shaderdescs.cpp:31870
namespace f4m_142b30570 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dTexTGVertexCxform_size;
extern int DAT_14387f898;
extern void* DAT_14387f918;
extern void* DAT_14387f920;
extern void* DAT_14387f928;
extern void* DAT_14387f930;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchPosition3dTexTGVertexCxform()
{
    DAT_14387f898 = Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dTexTGVertexCxform_size;
    DAT_14387f918 = 0;
    DAT_14387f920 = 0;
    DAT_14387f928 = 0;
    DAT_14387f930 = 0;
    return 0;
}
}   // namespace f4m_142b30570

// @f4 0x142b30590
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchPosition3dTexUV''   d3d1x_shaderdescs.cpp:32132
namespace f4m_142b305a0 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dTexUV_size;
extern int DAT_1438803d8;
extern void* DAT_143880458;
extern void* DAT_143880460;
extern void* DAT_143880468;
extern void* DAT_143880470;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchPosition3dTexUV()
{
    DAT_1438803d8 = Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dTexUV_size;
    DAT_143880458 = 0;
    DAT_143880460 = 0;
    DAT_143880468 = 0;
    DAT_143880470 = 0;
    return 0;
}
}   // namespace f4m_142b305a0

// @f4 0x142b305c0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchPosition3dTexUVCxform''   d3d1x_shaderdescs.cpp:32150
namespace f4m_142b305d0 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dTexUVCxform_size;
extern int DAT_143880498;
extern void* DAT_143880518;
extern void* DAT_143880520;
extern void* DAT_143880528;
extern void* DAT_143880530;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchPosition3dTexUVCxform()
{
    DAT_143880498 = Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dTexUVCxform_size;
    DAT_143880518 = 0;
    DAT_143880520 = 0;
    DAT_143880528 = 0;
    DAT_143880530 = 0;
    return 0;
}
}   // namespace f4m_142b305d0

// @f4 0x142b30600
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchPosition3dVertex''   d3d1x_shaderdescs.cpp:31746
namespace f4m_142b30610 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dVertex_size;
extern int DAT_14387f358;
extern void* DAT_14387f3d8;
extern void* DAT_14387f3e0;
extern void* DAT_14387f3e8;
extern void* DAT_14387f3f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchPosition3dVertex()
{
    DAT_14387f358 = Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dVertex_size;
    DAT_14387f3d8 = 0;
    DAT_14387f3e0 = 0;
    DAT_14387f3e8 = 0;
    DAT_14387f3f0 = 0;
    return 0;
}
}   // namespace f4m_142b30610

// @f4 0x142b30630
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchPosition3dVertexCxform''   d3d1x_shaderdescs.cpp:31782
namespace f4m_142b30640 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dVertexCxform_size;
extern int DAT_14387f4d8;
extern void* DAT_14387f558;
extern void* DAT_14387f560;
extern void* DAT_14387f568;
extern void* DAT_14387f570;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchPosition3dVertexCxform()
{
    DAT_14387f4d8 = Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dVertexCxform_size;
    DAT_14387f558 = 0;
    DAT_14387f560 = 0;
    DAT_14387f568 = 0;
    DAT_14387f570 = 0;
    return 0;
}
}   // namespace f4m_142b30640

// @f4 0x142b30660
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchPosition3dVertexCxformEAlpha''   d3d1x_shaderdescs.cpp:31800
namespace f4m_142b30670 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dVertexCxformEAlpha_size;
extern int DAT_14387f598;
extern void* DAT_14387f618;
extern void* DAT_14387f620;
extern void* DAT_14387f628;
extern void* DAT_14387f630;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchPosition3dVertexCxformEAlpha()
{
    DAT_14387f598 = Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dVertexCxformEAlpha_size;
    DAT_14387f618 = 0;
    DAT_14387f620 = 0;
    DAT_14387f628 = 0;
    DAT_14387f630 = 0;
    return 0;
}
}   // namespace f4m_142b30670

// @f4 0x142b30690
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchPosition3dVertexEAlpha''   d3d1x_shaderdescs.cpp:31764
namespace f4m_142b306a0 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dVertexEAlpha_size;
extern int DAT_14387f418;
extern void* DAT_14387f498;
extern void* DAT_14387f4a0;
extern void* DAT_14387f4a8;
extern void* DAT_14387f4b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchPosition3dVertexEAlpha()
{
    DAT_14387f418 = Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dVertexEAlpha_size;
    DAT_14387f498 = 0;
    DAT_14387f4a0 = 0;
    DAT_14387f4a8 = 0;
    DAT_14387f4b0 = 0;
    return 0;
}
}   // namespace f4m_142b306a0

// @f4 0x142b306c0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchPosition3dYUV''   d3d1x_shaderdescs.cpp:32368
namespace f4m_142b306d0 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dTexTG_size;
extern int DAT_143880e58;
extern void* DAT_143880eb8;
extern void* DAT_143880ec0;
extern void* DAT_143880ec8;
extern void* DAT_143880ed0;
extern void* DAT_143880ed8;
extern void* DAT_143880ee0;
extern void* DAT_143880ee8;
extern void* DAT_143880ef0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchPosition3dYUV()
{
    DAT_143880e58 = Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dTexTG_size;
    DAT_143880eb8 = 0;
    DAT_143880ec0 = 0;
    DAT_143880ec8 = 0;
    DAT_143880ed0 = 0;
    DAT_143880ed8 = 0;
    DAT_143880ee0 = 0;
    DAT_143880ee8 = 0;
    DAT_143880ef0 = 0;
    return 0;
}
}   // namespace f4m_142b306d0

// @f4 0x142b30710
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchPosition3dYUVCxform''   d3d1x_shaderdescs.cpp:32402
namespace f4m_142b30720 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dTexTGCxform_size;
extern int DAT_143880fd8;
extern void* DAT_143881038;
extern void* DAT_143881040;
extern void* DAT_143881048;
extern void* DAT_143881050;
extern void* DAT_143881058;
extern void* DAT_143881060;
extern void* DAT_143881068;
extern void* DAT_143881070;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchPosition3dYUVCxform()
{
    DAT_143880fd8 = Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dTexTGCxform_size;
    DAT_143881038 = 0;
    DAT_143881040 = 0;
    DAT_143881048 = 0;
    DAT_143881050 = 0;
    DAT_143881058 = 0;
    DAT_143881060 = 0;
    DAT_143881068 = 0;
    DAT_143881070 = 0;
    return 0;
}
}   // namespace f4m_142b30720

// @f4 0x142b30760
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchPosition3dYUVCxformEAlpha''   d3d1x_shaderdescs.cpp:32419
namespace f4m_142b30770 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dTexTGCxformEAlpha_size;
extern int DAT_143881098;
extern void* DAT_1438810f8;
extern void* DAT_143881100;
extern void* DAT_143881108;
extern void* DAT_143881110;
extern void* DAT_143881118;
extern void* DAT_143881120;
extern void* DAT_143881128;
extern void* DAT_143881130;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchPosition3dYUVCxformEAlpha()
{
    DAT_143881098 = Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dTexTGCxformEAlpha_size;
    DAT_1438810f8 = 0;
    DAT_143881100 = 0;
    DAT_143881108 = 0;
    DAT_143881110 = 0;
    DAT_143881118 = 0;
    DAT_143881120 = 0;
    DAT_143881128 = 0;
    DAT_143881130 = 0;
    return 0;
}
}   // namespace f4m_142b30770

// @f4 0x142b307b0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchPosition3dYUVEAlpha''   d3d1x_shaderdescs.cpp:32385
namespace f4m_142b307c0 {
// Initializes the D3D11 vertex shader descriptor's binary size and its unused
// trailing attribute slots.
// src: PDB 1.10.155  ShaderDesc_VS_D3D1xFL93_VBatchPosition3dYUVEAlpha

extern const unsigned Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dTexTGEAlpha_size;   // shader bytecode header: binary size
extern unsigned DAT_143880f18;         // BinarySize
extern unsigned __int64 DAT_143880f78; // Attributes[2].Name
extern unsigned __int64 DAT_143880f80; // Attributes[2].Attr
extern unsigned __int64 DAT_143880f88; // Attributes[2].SemanticName
extern unsigned __int64 DAT_143880f90; // Attributes[2].SemanticIndex / Format
extern unsigned __int64 DAT_143880f98; // Attributes[3].Name
extern unsigned __int64 DAT_143880fa0; // Attributes[3].Attr
extern unsigned __int64 DAT_143880fa8; // Attributes[3].SemanticName
extern unsigned __int64 DAT_143880fb0; // Attributes[3].SemanticIndex / Format

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchPosition3dYUVEAlpha()
{
    DAT_143880f18 = Render_D3D1x_pBinary_D3D1xFL93_VBatchPosition3dTexTGEAlpha_size;
    DAT_143880f78 = 0;
    DAT_143880f80 = 0;
    DAT_143880f88 = 0;
    DAT_143880f90 = 0;
    DAT_143880f98 = 0;
    DAT_143880fa0 = 0;
    DAT_143880fa8 = 0;
    DAT_143880fb0 = 0;
}
}   // namespace f4m_142b307c0

// @f4 0x142b30800
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchSolid''   d3d1x_shaderdescs.cpp:32024
namespace f4m_142b30810 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchSolid_size;
extern int DAT_14387ff58;
extern void* DAT_14387ffb8;
extern void* DAT_14387ffc0;
extern void* DAT_14387ffc8;
extern void* DAT_14387ffd0;
extern void* DAT_14387ffd8;
extern void* DAT_14387ffe0;
extern void* DAT_14387ffe8;
extern void* DAT_14387fff0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchSolid()
{
    DAT_14387ff58 = Render_D3D1x_pBinary_D3D1xFL93_VBatchSolid_size;
    DAT_14387ffb8 = 0;
    DAT_14387ffc0 = 0;
    DAT_14387ffc8 = 0;
    DAT_14387ffd0 = 0;
    DAT_14387ffd8 = 0;
    DAT_14387ffe0 = 0;
    DAT_14387ffe8 = 0;
    DAT_14387fff0 = 0;
    return 0;
}
}   // namespace f4m_142b30810

// @f4 0x142b30850
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchTexTG''   d3d1x_shaderdescs.cpp:31468
namespace f4m_142b30860 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchTexTG_size;
extern int DAT_14387e758;
extern void* DAT_14387e7b8;
extern void* DAT_14387e7c0;
extern void* DAT_14387e7c8;
extern void* DAT_14387e7d0;
extern void* DAT_14387e7d8;
extern void* DAT_14387e7e0;
extern void* DAT_14387e7e8;
extern void* DAT_14387e7f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchTexTG()
{
    DAT_14387e758 = Render_D3D1x_pBinary_D3D1xFL93_VBatchTexTG_size;
    DAT_14387e7b8 = 0;
    DAT_14387e7c0 = 0;
    DAT_14387e7c8 = 0;
    DAT_14387e7d0 = 0;
    DAT_14387e7d8 = 0;
    DAT_14387e7e0 = 0;
    DAT_14387e7e8 = 0;
    DAT_14387e7f0 = 0;
    return 0;
}
}   // namespace f4m_142b30860

// @f4 0x142b308a0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchTexTGCxform''   d3d1x_shaderdescs.cpp:31502
namespace f4m_142b308b0 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchTexTGCxform_size;
extern int DAT_14387e8d8;
extern void* DAT_14387e938;
extern void* DAT_14387e940;
extern void* DAT_14387e948;
extern void* DAT_14387e950;
extern void* DAT_14387e958;
extern void* DAT_14387e960;
extern void* DAT_14387e968;
extern void* DAT_14387e970;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchTexTGCxform()
{
    DAT_14387e8d8 = Render_D3D1x_pBinary_D3D1xFL93_VBatchTexTGCxform_size;
    DAT_14387e938 = 0;
    DAT_14387e940 = 0;
    DAT_14387e948 = 0;
    DAT_14387e950 = 0;
    DAT_14387e958 = 0;
    DAT_14387e960 = 0;
    DAT_14387e968 = 0;
    DAT_14387e970 = 0;
    return 0;
}
}   // namespace f4m_142b308b0

// @f4 0x142b308f0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchTexTGCxformEAlpha''   d3d1x_shaderdescs.cpp:31519
namespace f4m_142b30900 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchTexTGCxformEAlpha_size;
extern int DAT_14387e998;
extern void* DAT_14387e9f8;
extern void* DAT_14387ea00;
extern void* DAT_14387ea08;
extern void* DAT_14387ea10;
extern void* DAT_14387ea18;
extern void* DAT_14387ea20;
extern void* DAT_14387ea28;
extern void* DAT_14387ea30;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchTexTGCxformEAlpha()
{
    DAT_14387e998 = Render_D3D1x_pBinary_D3D1xFL93_VBatchTexTGCxformEAlpha_size;
    DAT_14387e9f8 = 0;
    DAT_14387ea00 = 0;
    DAT_14387ea08 = 0;
    DAT_14387ea10 = 0;
    DAT_14387ea18 = 0;
    DAT_14387ea20 = 0;
    DAT_14387ea28 = 0;
    DAT_14387ea30 = 0;
    return 0;
}
}   // namespace f4m_142b30900

// @f4 0x142b30940
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchTexTGEAlpha''   d3d1x_shaderdescs.cpp:31485
namespace f4m_142b30950 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchTexTGEAlpha_size;
extern int DAT_14387e818;
extern void* DAT_14387e878;
extern void* DAT_14387e880;
extern void* DAT_14387e888;
extern void* DAT_14387e890;
extern void* DAT_14387e898;
extern void* DAT_14387e8a0;
extern void* DAT_14387e8a8;
extern void* DAT_14387e8b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchTexTGEAlpha()
{
    DAT_14387e818 = Render_D3D1x_pBinary_D3D1xFL93_VBatchTexTGEAlpha_size;
    DAT_14387e878 = 0;
    DAT_14387e880 = 0;
    DAT_14387e888 = 0;
    DAT_14387e890 = 0;
    DAT_14387e898 = 0;
    DAT_14387e8a0 = 0;
    DAT_14387e8a8 = 0;
    DAT_14387e8b0 = 0;
    return 0;
}
}   // namespace f4m_142b30950

// @f4 0x142b30990
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchTexTGTexTG''   d3d1x_shaderdescs.cpp:31608
namespace f4m_142b309a0 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchTexTGTexTG_size;
extern int DAT_14387ed58;
extern void* DAT_14387edb8;
extern void* DAT_14387edc0;
extern void* DAT_14387edc8;
extern void* DAT_14387edd0;
extern void* DAT_14387edd8;
extern void* DAT_14387ede0;
extern void* DAT_14387ede8;
extern void* DAT_14387edf0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchTexTGTexTG()
{
    DAT_14387ed58 = Render_D3D1x_pBinary_D3D1xFL93_VBatchTexTGTexTG_size;
    DAT_14387edb8 = 0;
    DAT_14387edc0 = 0;
    DAT_14387edc8 = 0;
    DAT_14387edd0 = 0;
    DAT_14387edd8 = 0;
    DAT_14387ede0 = 0;
    DAT_14387ede8 = 0;
    DAT_14387edf0 = 0;
    return 0;
}
}   // namespace f4m_142b309a0

// @f4 0x142b309e0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchTexTGTexTGCxform''   d3d1x_shaderdescs.cpp:31625
namespace f4m_142b309f0 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchTexTGTexTGCxform_size;
extern int DAT_14387ee18;
extern void* DAT_14387ee78;
extern void* DAT_14387ee80;
extern void* DAT_14387ee88;
extern void* DAT_14387ee90;
extern void* DAT_14387ee98;
extern void* DAT_14387eea0;
extern void* DAT_14387eea8;
extern void* DAT_14387eeb0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchTexTGTexTGCxform()
{
    DAT_14387ee18 = Render_D3D1x_pBinary_D3D1xFL93_VBatchTexTGTexTGCxform_size;
    DAT_14387ee78 = 0;
    DAT_14387ee80 = 0;
    DAT_14387ee88 = 0;
    DAT_14387ee90 = 0;
    DAT_14387ee98 = 0;
    DAT_14387eea0 = 0;
    DAT_14387eea8 = 0;
    DAT_14387eeb0 = 0;
    return 0;
}
}   // namespace f4m_142b309f0

// @f4 0x142b30a30
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchTexTGVertex''   d3d1x_shaderdescs.cpp:31642
namespace f4m_142b30a40 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchTexTGVertex_size;
extern int DAT_14387eed8;
extern void* DAT_14387ef58;
extern void* DAT_14387ef60;
extern void* DAT_14387ef68;
extern void* DAT_14387ef70;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchTexTGVertex()
{
    DAT_14387eed8 = Render_D3D1x_pBinary_D3D1xFL93_VBatchTexTGVertex_size;
    DAT_14387ef58 = 0;
    DAT_14387ef60 = 0;
    DAT_14387ef68 = 0;
    DAT_14387ef70 = 0;
    return 0;
}
}   // namespace f4m_142b30a40

// @f4 0x142b30a60
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchTexTGVertexCxform''   d3d1x_shaderdescs.cpp:31660
namespace f4m_142b30a70 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchTexTGVertexCxform_size;
extern int DAT_14387ef98;
extern void* DAT_14387f018;
extern void* DAT_14387f020;
extern void* DAT_14387f028;
extern void* DAT_14387f030;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchTexTGVertexCxform()
{
    DAT_14387ef98 = Render_D3D1x_pBinary_D3D1xFL93_VBatchTexTGVertexCxform_size;
    DAT_14387f018 = 0;
    DAT_14387f020 = 0;
    DAT_14387f028 = 0;
    DAT_14387f030 = 0;
    return 0;
}
}   // namespace f4m_142b30a70

// @f4 0x142b30a90
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchTexUV''   d3d1x_shaderdescs.cpp:32060
namespace f4m_142b30aa0 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchTexUV_size;
extern int DAT_1438800d8;
extern void* DAT_143880158;
extern void* DAT_143880160;
extern void* DAT_143880168;
extern void* DAT_143880170;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchTexUV()
{
    DAT_1438800d8 = Render_D3D1x_pBinary_D3D1xFL93_VBatchTexUV_size;
    DAT_143880158 = 0;
    DAT_143880160 = 0;
    DAT_143880168 = 0;
    DAT_143880170 = 0;
    return 0;
}
}   // namespace f4m_142b30aa0

// @f4 0x142b30ac0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchTexUVCxform''   d3d1x_shaderdescs.cpp:32078
namespace f4m_142b30ad0 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchTexUVCxform_size;
extern int DAT_143880198;
extern void* DAT_143880218;
extern void* DAT_143880220;
extern void* DAT_143880228;
extern void* DAT_143880230;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchTexUVCxform()
{
    DAT_143880198 = Render_D3D1x_pBinary_D3D1xFL93_VBatchTexUVCxform_size;
    DAT_143880218 = 0;
    DAT_143880220 = 0;
    DAT_143880228 = 0;
    DAT_143880230 = 0;
    return 0;
}
}   // namespace f4m_142b30ad0

// @f4 0x142b30b00
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchVertex''   d3d1x_shaderdescs.cpp:31536
namespace f4m_142b30b10 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchVertex_size;
extern int DAT_14387ea58;
extern void* DAT_14387ead8;
extern void* DAT_14387eae0;
extern void* DAT_14387eae8;
extern void* DAT_14387eaf0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchVertex()
{
    DAT_14387ea58 = Render_D3D1x_pBinary_D3D1xFL93_VBatchVertex_size;
    DAT_14387ead8 = 0;
    DAT_14387eae0 = 0;
    DAT_14387eae8 = 0;
    DAT_14387eaf0 = 0;
    return 0;
}
}   // namespace f4m_142b30b10

// @f4 0x142b30b30
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchVertexCxform''   d3d1x_shaderdescs.cpp:31572
namespace f4m_142b30b40 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchVertexCxform_size;
extern int DAT_14387ebd8;
extern void* DAT_14387ec58;
extern void* DAT_14387ec60;
extern void* DAT_14387ec68;
extern void* DAT_14387ec70;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchVertexCxform()
{
    DAT_14387ebd8 = Render_D3D1x_pBinary_D3D1xFL93_VBatchVertexCxform_size;
    DAT_14387ec58 = 0;
    DAT_14387ec60 = 0;
    DAT_14387ec68 = 0;
    DAT_14387ec70 = 0;
    return 0;
}
}   // namespace f4m_142b30b40

// @f4 0x142b30b60
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchVertexCxformEAlpha''   d3d1x_shaderdescs.cpp:31590
namespace f4m_142b30b70 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchVertexCxformEAlpha_size;
extern int DAT_14387ec98;
extern void* DAT_14387ed18;
extern void* DAT_14387ed20;
extern void* DAT_14387ed28;
extern void* DAT_14387ed30;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchVertexCxformEAlpha()
{
    DAT_14387ec98 = Render_D3D1x_pBinary_D3D1xFL93_VBatchVertexCxformEAlpha_size;
    DAT_14387ed18 = 0;
    DAT_14387ed20 = 0;
    DAT_14387ed28 = 0;
    DAT_14387ed30 = 0;
    return 0;
}
}   // namespace f4m_142b30b70

// @f4 0x142b30b90
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchVertexEAlpha''   d3d1x_shaderdescs.cpp:31554
namespace f4m_142b30ba0 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchVertexEAlpha_size;
extern int DAT_14387eb18;
extern void* DAT_14387eb98;
extern void* DAT_14387eba0;
extern void* DAT_14387eba8;
extern void* DAT_14387ebb0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchVertexEAlpha()
{
    DAT_14387eb18 = Render_D3D1x_pBinary_D3D1xFL93_VBatchVertexEAlpha_size;
    DAT_14387eb98 = 0;
    DAT_14387eba0 = 0;
    DAT_14387eba8 = 0;
    DAT_14387ebb0 = 0;
    return 0;
}
}   // namespace f4m_142b30ba0

// @f4 0x142b30bc0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchYUV''   d3d1x_shaderdescs.cpp:32300
namespace f4m_142b30bd0 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchTexTG_size;
extern int DAT_143880b58;
extern void* DAT_143880bb8;
extern void* DAT_143880bc0;
extern void* DAT_143880bc8;
extern void* DAT_143880bd0;
extern void* DAT_143880bd8;
extern void* DAT_143880be0;
extern void* DAT_143880be8;
extern void* DAT_143880bf0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchYUV()
{
    DAT_143880b58 = Render_D3D1x_pBinary_D3D1xFL93_VBatchTexTG_size;
    DAT_143880bb8 = 0;
    DAT_143880bc0 = 0;
    DAT_143880bc8 = 0;
    DAT_143880bd0 = 0;
    DAT_143880bd8 = 0;
    DAT_143880be0 = 0;
    DAT_143880be8 = 0;
    DAT_143880bf0 = 0;
    return 0;
}
}   // namespace f4m_142b30bd0

// @f4 0x142b30c10
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchYUVCxform''   d3d1x_shaderdescs.cpp:32334
namespace f4m_142b30c20 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchTexTGCxform_size;
extern int DAT_143880cd8;
extern void* DAT_143880d38;
extern void* DAT_143880d40;
extern void* DAT_143880d48;
extern void* DAT_143880d50;
extern void* DAT_143880d58;
extern void* DAT_143880d60;
extern void* DAT_143880d68;
extern void* DAT_143880d70;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchYUVCxform()
{
    DAT_143880cd8 = Render_D3D1x_pBinary_D3D1xFL93_VBatchTexTGCxform_size;
    DAT_143880d38 = 0;
    DAT_143880d40 = 0;
    DAT_143880d48 = 0;
    DAT_143880d50 = 0;
    DAT_143880d58 = 0;
    DAT_143880d60 = 0;
    DAT_143880d68 = 0;
    DAT_143880d70 = 0;
    return 0;
}
}   // namespace f4m_142b30c20

// @f4 0x142b30c60
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchYUVCxformEAlpha''   d3d1x_shaderdescs.cpp:32351
namespace f4m_142b30c70 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchTexTGCxformEAlpha_size;
extern int DAT_143880d98;
extern void* DAT_143880df8;
extern void* DAT_143880e00;
extern void* DAT_143880e08;
extern void* DAT_143880e10;
extern void* DAT_143880e18;
extern void* DAT_143880e20;
extern void* DAT_143880e28;
extern void* DAT_143880e30;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchYUVCxformEAlpha()
{
    DAT_143880d98 = Render_D3D1x_pBinary_D3D1xFL93_VBatchTexTGCxformEAlpha_size;
    DAT_143880df8 = 0;
    DAT_143880e00 = 0;
    DAT_143880e08 = 0;
    DAT_143880e10 = 0;
    DAT_143880e18 = 0;
    DAT_143880e20 = 0;
    DAT_143880e28 = 0;
    DAT_143880e30 = 0;
    return 0;
}
}   // namespace f4m_142b30c70

// @f4 0x142b30cb0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VBatchYUVEAlpha''   d3d1x_shaderdescs.cpp:32317
namespace f4m_142b30cc0 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VBatchTexTGEAlpha_size;
extern int DAT_143880c18;
extern void* DAT_143880c78;
extern void* DAT_143880c80;
extern void* DAT_143880c88;
extern void* DAT_143880c90;
extern void* DAT_143880c98;
extern void* DAT_143880ca0;
extern void* DAT_143880ca8;
extern void* DAT_143880cb0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VBatchYUVEAlpha()
{
    DAT_143880c18 = Render_D3D1x_pBinary_D3D1xFL93_VBatchTexTGEAlpha_size;
    DAT_143880c78 = 0;
    DAT_143880c80 = 0;
    DAT_143880c88 = 0;
    DAT_143880c90 = 0;
    DAT_143880c98 = 0;
    DAT_143880ca0 = 0;
    DAT_143880ca8 = 0;
    DAT_143880cb0 = 0;
    return 0;
}
}   // namespace f4m_142b30cc0

// @f4 0x142b30d00
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VDrawableCopyPixels''   d3d1x_shaderdescs.cpp:32436
namespace f4m_142b30d10 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VDrawableCopyPixels_size;
extern int DAT_143881158;
extern void* DAT_1438811b8;
extern void* DAT_1438811c0;
extern void* DAT_1438811c8;
extern void* DAT_1438811d0;
extern void* DAT_1438811d8;
extern void* DAT_1438811e0;
extern void* DAT_1438811e8;
extern void* DAT_1438811f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VDrawableCopyPixels()
{
    DAT_143881158 = Render_D3D1x_pBinary_D3D1xFL93_VDrawableCopyPixels_size;
    DAT_1438811b8 = 0;
    DAT_1438811c0 = 0;
    DAT_1438811c8 = 0;
    DAT_1438811d0 = 0;
    DAT_1438811d8 = 0;
    DAT_1438811e0 = 0;
    DAT_1438811e8 = 0;
    DAT_1438811f0 = 0;
    return 0;
}
}   // namespace f4m_142b30d10

// @f4 0x142b30d50
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VDrawableCopyPixelsAlpha''   d3d1x_shaderdescs.cpp:32453
namespace f4m_142b30d60 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VDrawableCopyPixelsAlpha_size;
extern int DAT_143881218;
extern void* DAT_143881278;
extern void* DAT_143881280;
extern void* DAT_143881288;
extern void* DAT_143881290;
extern void* DAT_143881298;
extern void* DAT_1438812a0;
extern void* DAT_1438812a8;
extern void* DAT_1438812b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VDrawableCopyPixelsAlpha()
{
    DAT_143881218 = Render_D3D1x_pBinary_D3D1xFL93_VDrawableCopyPixelsAlpha_size;
    DAT_143881278 = 0;
    DAT_143881280 = 0;
    DAT_143881288 = 0;
    DAT_143881290 = 0;
    DAT_143881298 = 0;
    DAT_1438812a0 = 0;
    DAT_1438812a8 = 0;
    DAT_1438812b0 = 0;
    return 0;
}
}   // namespace f4m_142b30d60

// @f4 0x142b30da0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VPosition3dSolid''   d3d1x_shaderdescs.cpp:31956
namespace f4m_142b30db0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL93_VPosition3dSolid_size;
extern uint32_t DAT_14387fc58;
extern char DAT_14387fc98[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VPosition3dSolid()
{
    DAT_14387fc58 = Render_D3D1x_pBinary_D3D1xFL93_VPosition3dSolid_size;
    memset(DAT_14387fc98, 0, 0x60);
}
}   // namespace f4m_142b30db0

// @f4 0x142b30dc0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VPosition3dTexTG''   d3d1x_shaderdescs.cpp:31262
namespace f4m_142b30dd0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL93_VPosition3dTexTG_size;
extern uint32_t DAT_14387de58;
extern char DAT_14387de98[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VPosition3dTexTG()
{
    DAT_14387de58 = Render_D3D1x_pBinary_D3D1xFL93_VPosition3dTexTG_size;
    memset(DAT_14387de98, 0, 0x60);
}
}   // namespace f4m_142b30dd0

// @f4 0x142b30de0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VPosition3dTexTGCxform''   d3d1x_shaderdescs.cpp:31295
namespace f4m_142b30df0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL93_VPosition3dTexTGCxform_size;
extern uint32_t DAT_14387dfd8;
extern char DAT_14387e018[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VPosition3dTexTGCxform()
{
    DAT_14387dfd8 = Render_D3D1x_pBinary_D3D1xFL93_VPosition3dTexTGCxform_size;
    memset(DAT_14387e018, 0, 0x60);
}
}   // namespace f4m_142b30df0

// @f4 0x142b30e00
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VPosition3dTexTGCxformEAlpha''   d3d1x_shaderdescs.cpp:31311
namespace f4m_142b30e10 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VPosition3dTexTGCxformEAlpha_size;
extern int DAT_14387e098;
extern void* DAT_14387e0f8;
extern void* DAT_14387e100;
extern void* DAT_14387e108;
extern void* DAT_14387e110;
extern void* DAT_14387e118;
extern void* DAT_14387e120;
extern void* DAT_14387e128;
extern void* DAT_14387e130;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VPosition3dTexTGCxformEAlpha()
{
    DAT_14387e098 = Render_D3D1x_pBinary_D3D1xFL93_VPosition3dTexTGCxformEAlpha_size;
    DAT_14387e0f8 = 0;
    DAT_14387e100 = 0;
    DAT_14387e108 = 0;
    DAT_14387e110 = 0;
    DAT_14387e118 = 0;
    DAT_14387e120 = 0;
    DAT_14387e128 = 0;
    DAT_14387e130 = 0;
    return 0;
}
}   // namespace f4m_142b30e10

// @f4 0x142b30e50
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VPosition3dTexTGEAlpha''   d3d1x_shaderdescs.cpp:31278
namespace f4m_142b30e60 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VPosition3dTexTGEAlpha_size;
extern int DAT_14387df18;
extern void* DAT_14387df78;
extern void* DAT_14387df80;
extern void* DAT_14387df88;
extern void* DAT_14387df90;
extern void* DAT_14387df98;
extern void* DAT_14387dfa0;
extern void* DAT_14387dfa8;
extern void* DAT_14387dfb0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VPosition3dTexTGEAlpha()
{
    DAT_14387df18 = Render_D3D1x_pBinary_D3D1xFL93_VPosition3dTexTGEAlpha_size;
    DAT_14387df78 = 0;
    DAT_14387df80 = 0;
    DAT_14387df88 = 0;
    DAT_14387df90 = 0;
    DAT_14387df98 = 0;
    DAT_14387dfa0 = 0;
    DAT_14387dfa8 = 0;
    DAT_14387dfb0 = 0;
    return 0;
}
}   // namespace f4m_142b30e60

// @f4 0x142b30ea0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VPosition3dTexTGTexTG''   d3d1x_shaderdescs.cpp:31398
namespace f4m_142b30eb0 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VPosition3dTexTGTexTG_size;
extern int DAT_14387e458;
extern void* DAT_14387e4b8;
extern void* DAT_14387e4c0;
extern void* DAT_14387e4c8;
extern void* DAT_14387e4d0;
extern void* DAT_14387e4d8;
extern void* DAT_14387e4e0;
extern void* DAT_14387e4e8;
extern void* DAT_14387e4f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VPosition3dTexTGTexTG()
{
    DAT_14387e458 = Render_D3D1x_pBinary_D3D1xFL93_VPosition3dTexTGTexTG_size;
    DAT_14387e4b8 = 0;
    DAT_14387e4c0 = 0;
    DAT_14387e4c8 = 0;
    DAT_14387e4d0 = 0;
    DAT_14387e4d8 = 0;
    DAT_14387e4e0 = 0;
    DAT_14387e4e8 = 0;
    DAT_14387e4f0 = 0;
    return 0;
}
}   // namespace f4m_142b30eb0

// @f4 0x142b30ef0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VPosition3dTexTGTexTGCxform''   d3d1x_shaderdescs.cpp:31415
namespace f4m_142b30f00 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VPosition3dTexTGTexTGCxform_size;
extern int DAT_14387e518;
extern void* DAT_14387e578;
extern void* DAT_14387e580;
extern void* DAT_14387e588;
extern void* DAT_14387e590;
extern void* DAT_14387e598;
extern void* DAT_14387e5a0;
extern void* DAT_14387e5a8;
extern void* DAT_14387e5b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VPosition3dTexTGTexTGCxform()
{
    DAT_14387e518 = Render_D3D1x_pBinary_D3D1xFL93_VPosition3dTexTGTexTGCxform_size;
    DAT_14387e578 = 0;
    DAT_14387e580 = 0;
    DAT_14387e588 = 0;
    DAT_14387e590 = 0;
    DAT_14387e598 = 0;
    DAT_14387e5a0 = 0;
    DAT_14387e5a8 = 0;
    DAT_14387e5b0 = 0;
    return 0;
}
}   // namespace f4m_142b30f00

// @f4 0x142b30f40
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VPosition3dTexTGVertex''   d3d1x_shaderdescs.cpp:31432
namespace f4m_142b30f50 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VPosition3dTexTGVertex_size;
extern int DAT_14387e5d8;
extern void* DAT_14387e658;
extern void* DAT_14387e660;
extern void* DAT_14387e668;
extern void* DAT_14387e670;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VPosition3dTexTGVertex()
{
    DAT_14387e5d8 = Render_D3D1x_pBinary_D3D1xFL93_VPosition3dTexTGVertex_size;
    DAT_14387e658 = 0;
    DAT_14387e660 = 0;
    DAT_14387e668 = 0;
    DAT_14387e670 = 0;
    return 0;
}
}   // namespace f4m_142b30f50

// @f4 0x142b30f70
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VPosition3dTexTGVertexCxform''   d3d1x_shaderdescs.cpp:31450
namespace f4m_142b30f80 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VPosition3dTexTGVertexCxform_size;
extern int DAT_14387e698;
extern void* DAT_14387e718;
extern void* DAT_14387e720;
extern void* DAT_14387e728;
extern void* DAT_14387e730;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VPosition3dTexTGVertexCxform()
{
    DAT_14387e698 = Render_D3D1x_pBinary_D3D1xFL93_VPosition3dTexTGVertexCxform_size;
    DAT_14387e718 = 0;
    DAT_14387e720 = 0;
    DAT_14387e728 = 0;
    DAT_14387e730 = 0;
    return 0;
}
}   // namespace f4m_142b30f80

// @f4 0x142b30fa0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VPosition3dTexUV''   d3d1x_shaderdescs.cpp:31990
namespace f4m_142b30fb0 {
// The module's shared state: one setting dword refreshed from the engine defaults, and
// eight runtime slots cleared to empty before first use.
extern unsigned int Render_D3D1x_pBinary_D3D1xFL93_VPosition3dTexUV_size;
extern unsigned int DAT_14387fdd8;
extern unsigned long long DAT_14387fe38;
extern unsigned long long DAT_14387fe40;
extern unsigned long long DAT_14387fe48;
extern unsigned long long DAT_14387fe50;
extern unsigned long long DAT_14387fe58;
extern unsigned long long DAT_14387fe60;
extern unsigned long long DAT_14387fe68;
extern unsigned long long DAT_14387fe70;

// One-time reset of the module state: the setting dword is refreshed from its default and
// the eight runtime slots are cleared.
void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VPosition3dTexUV() {
    DAT_14387fdd8 = Render_D3D1x_pBinary_D3D1xFL93_VPosition3dTexUV_size;
    DAT_14387fe38 = 0;
    DAT_14387fe40 = 0;
    DAT_14387fe48 = 0;
    DAT_14387fe50 = 0;
    DAT_14387fe58 = 0;
    DAT_14387fe60 = 0;
    DAT_14387fe68 = 0;
    DAT_14387fe70 = 0;
}
}   // namespace f4m_142b30fb0

// @f4 0x142b30ff0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VPosition3dTexUVCxform''   d3d1x_shaderdescs.cpp:32007
namespace f4m_142b31000 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VPosition3dTexUVCxform_size;
extern int DAT_14387fe98;
extern void* DAT_14387fef8;
extern void* DAT_14387ff00;
extern void* DAT_14387ff08;
extern void* DAT_14387ff10;
extern void* DAT_14387ff18;
extern void* DAT_14387ff20;
extern void* DAT_14387ff28;
extern void* DAT_14387ff30;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VPosition3dTexUVCxform()
{
    DAT_14387fe98 = Render_D3D1x_pBinary_D3D1xFL93_VPosition3dTexUVCxform_size;
    DAT_14387fef8 = 0;
    DAT_14387ff00 = 0;
    DAT_14387ff08 = 0;
    DAT_14387ff10 = 0;
    DAT_14387ff18 = 0;
    DAT_14387ff20 = 0;
    DAT_14387ff28 = 0;
    DAT_14387ff30 = 0;
    return 0;
}
}   // namespace f4m_142b31000

// @f4 0x142b31040
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VPosition3dText''   d3d1x_shaderdescs.cpp:31972
namespace f4m_142b31050 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VPosition3dText_size;
extern int DAT_14387fd18;
extern void* DAT_14387fd98;
extern void* DAT_14387fda0;
extern void* DAT_14387fda8;
extern void* DAT_14387fdb0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VPosition3dText()
{
    DAT_14387fd18 = Render_D3D1x_pBinary_D3D1xFL93_VPosition3dText_size;
    DAT_14387fd98 = 0;
    DAT_14387fda0 = 0;
    DAT_14387fda8 = 0;
    DAT_14387fdb0 = 0;
    return 0;
}
}   // namespace f4m_142b31050

// @f4 0x142b31070
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VPosition3dVertex''   d3d1x_shaderdescs.cpp:31328
namespace f4m_142b31080 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VPosition3dVertex_size;
extern int DAT_14387e158;
extern void* DAT_14387e1b8;
extern void* DAT_14387e1c0;
extern void* DAT_14387e1c8;
extern void* DAT_14387e1d0;
extern void* DAT_14387e1d8;
extern void* DAT_14387e1e0;
extern void* DAT_14387e1e8;
extern void* DAT_14387e1f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VPosition3dVertex()
{
    DAT_14387e158 = Render_D3D1x_pBinary_D3D1xFL93_VPosition3dVertex_size;
    DAT_14387e1b8 = 0;
    DAT_14387e1c0 = 0;
    DAT_14387e1c8 = 0;
    DAT_14387e1d0 = 0;
    DAT_14387e1d8 = 0;
    DAT_14387e1e0 = 0;
    DAT_14387e1e8 = 0;
    DAT_14387e1f0 = 0;
    return 0;
}
}   // namespace f4m_142b31080

// @f4 0x142b310c0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VPosition3dVertexCxform''   d3d1x_shaderdescs.cpp:31363
namespace f4m_142b310d0 {
extern uint32_t Render_D3D1x_pBinary_D3D1xFL93_VPosition3dVertexCxform_size;

extern uint32_t DAT_14387e2d8;
extern void* DAT_14387e338;
extern void* DAT_14387e340;
extern void* DAT_14387e348;
extern void* DAT_14387e350;
extern void* DAT_14387e358;
extern void* DAT_14387e360;
extern void* DAT_14387e368;
extern void* DAT_14387e370;

// Static initializer: copies the default id and clears the eight pointer slots.
void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VPosition3dVertexCxform()
{
    DAT_14387e2d8 = Render_D3D1x_pBinary_D3D1xFL93_VPosition3dVertexCxform_size;
    DAT_14387e338 = 0;
    DAT_14387e340 = 0;
    DAT_14387e348 = 0;
    DAT_14387e350 = 0;
    DAT_14387e358 = 0;
    DAT_14387e360 = 0;
    DAT_14387e368 = 0;
    DAT_14387e370 = 0;
}
}   // namespace f4m_142b310d0

// @f4 0x142b31110
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VPosition3dVertexCxformEAlpha''   d3d1x_shaderdescs.cpp:31380
namespace f4m_142b31120 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VPosition3dVertexCxformEAlpha_size;
extern int DAT_14387e398;
extern void* DAT_14387e418;
extern void* DAT_14387e420;
extern void* DAT_14387e428;
extern void* DAT_14387e430;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VPosition3dVertexCxformEAlpha()
{
    DAT_14387e398 = Render_D3D1x_pBinary_D3D1xFL93_VPosition3dVertexCxformEAlpha_size;
    DAT_14387e418 = 0;
    DAT_14387e420 = 0;
    DAT_14387e428 = 0;
    DAT_14387e430 = 0;
    return 0;
}
}   // namespace f4m_142b31120

// @f4 0x142b31140
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VPosition3dVertexEAlpha''   d3d1x_shaderdescs.cpp:31345
namespace f4m_142b31150 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VPosition3dVertexEAlpha_size;
extern int DAT_14387e218;
extern void* DAT_14387e298;
extern void* DAT_14387e2a0;
extern void* DAT_14387e2a8;
extern void* DAT_14387e2b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VPosition3dVertexEAlpha()
{
    DAT_14387e218 = Render_D3D1x_pBinary_D3D1xFL93_VPosition3dVertexEAlpha_size;
    DAT_14387e298 = 0;
    DAT_14387e2a0 = 0;
    DAT_14387e2a8 = 0;
    DAT_14387e2b0 = 0;
    return 0;
}
}   // namespace f4m_142b31150

// @f4 0x142b31170
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VPosition3dYUV''   d3d1x_shaderdescs.cpp:32234
namespace f4m_142b31180 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL93_VPosition3dTexTG_size;
extern uint32_t DAT_143880858;
extern char DAT_143880898[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VPosition3dYUV()
{
    DAT_143880858 = Render_D3D1x_pBinary_D3D1xFL93_VPosition3dTexTG_size;
    memset(DAT_143880898, 0, 0x60);
}
}   // namespace f4m_142b31180

// @f4 0x142b31190
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VPosition3dYUVCxform''   d3d1x_shaderdescs.cpp:32267
namespace f4m_142b311a0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL93_VPosition3dTexTGCxform_size;
extern uint32_t DAT_1438809d8;
extern char DAT_143880a18[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VPosition3dYUVCxform()
{
    DAT_1438809d8 = Render_D3D1x_pBinary_D3D1xFL93_VPosition3dTexTGCxform_size;
    memset(DAT_143880a18, 0, 0x60);
}
}   // namespace f4m_142b311a0

// @f4 0x142b311b0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VPosition3dYUVCxformEAlpha''   d3d1x_shaderdescs.cpp:32283
namespace f4m_142b311c0 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VPosition3dTexTGCxformEAlpha_size;
extern int DAT_143880a98;
extern void* DAT_143880af8;
extern void* DAT_143880b00;
extern void* DAT_143880b08;
extern void* DAT_143880b10;
extern void* DAT_143880b18;
extern void* DAT_143880b20;
extern void* DAT_143880b28;
extern void* DAT_143880b30;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VPosition3dYUVCxformEAlpha()
{
    DAT_143880a98 = Render_D3D1x_pBinary_D3D1xFL93_VPosition3dTexTGCxformEAlpha_size;
    DAT_143880af8 = 0;
    DAT_143880b00 = 0;
    DAT_143880b08 = 0;
    DAT_143880b10 = 0;
    DAT_143880b18 = 0;
    DAT_143880b20 = 0;
    DAT_143880b28 = 0;
    DAT_143880b30 = 0;
    return 0;
}
}   // namespace f4m_142b311c0

// @f4 0x142b31200
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VPosition3dYUVEAlpha''   d3d1x_shaderdescs.cpp:32250
namespace f4m_142b31210 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VPosition3dTexTGEAlpha_size;
extern int DAT_143880918;
extern void* DAT_143880978;
extern void* DAT_143880980;
extern void* DAT_143880988;
extern void* DAT_143880990;
extern void* DAT_143880998;
extern void* DAT_1438809a0;
extern void* DAT_1438809a8;
extern void* DAT_1438809b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VPosition3dYUVEAlpha()
{
    DAT_143880918 = Render_D3D1x_pBinary_D3D1xFL93_VPosition3dTexTGEAlpha_size;
    DAT_143880978 = 0;
    DAT_143880980 = 0;
    DAT_143880988 = 0;
    DAT_143880990 = 0;
    DAT_143880998 = 0;
    DAT_1438809a0 = 0;
    DAT_1438809a8 = 0;
    DAT_1438809b0 = 0;
    return 0;
}
}   // namespace f4m_142b31210

// @f4 0x142b31250
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VSolid''   d3d1x_shaderdescs.cpp:31888
namespace f4m_142b31260 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL93_VSolid_size;
extern uint32_t DAT_14387f958;
extern char DAT_14387f998[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VSolid()
{
    DAT_14387f958 = Render_D3D1x_pBinary_D3D1xFL93_VSolid_size;
    memset(DAT_14387f998, 0, 0x60);
}
}   // namespace f4m_142b31260

// @f4 0x142b31270
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VTexTG''   d3d1x_shaderdescs.cpp:31056
namespace f4m_142b31280 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL93_VTexTG_size;
extern uint32_t DAT_14387d558;
extern char DAT_14387d598[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VTexTG()
{
    DAT_14387d558 = Render_D3D1x_pBinary_D3D1xFL93_VTexTG_size;
    memset(DAT_14387d598, 0, 0x60);
}
}   // namespace f4m_142b31280

// @f4 0x142b31290
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VTexTGCxform''   d3d1x_shaderdescs.cpp:31089
namespace f4m_142b312a0 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL93_VTexTGCxform_size;
extern uint32_t DAT_14387d6d8;
extern char DAT_14387d718[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VTexTGCxform()
{
    DAT_14387d6d8 = Render_D3D1x_pBinary_D3D1xFL93_VTexTGCxform_size;
    memset(DAT_14387d718, 0, 0x60);
}
}   // namespace f4m_142b312a0

// @f4 0x142b312b0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VTexTGCxformEAlpha''   d3d1x_shaderdescs.cpp:31105
namespace f4m_142b312c0 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VTexTGCxformEAlpha_size;
extern int DAT_14387d798;
extern void* DAT_14387d7f8;
extern void* DAT_14387d800;
extern void* DAT_14387d808;
extern void* DAT_14387d810;
extern void* DAT_14387d818;
extern void* DAT_14387d820;
extern void* DAT_14387d828;
extern void* DAT_14387d830;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VTexTGCxformEAlpha()
{
    DAT_14387d798 = Render_D3D1x_pBinary_D3D1xFL93_VTexTGCxformEAlpha_size;
    DAT_14387d7f8 = 0;
    DAT_14387d800 = 0;
    DAT_14387d808 = 0;
    DAT_14387d810 = 0;
    DAT_14387d818 = 0;
    DAT_14387d820 = 0;
    DAT_14387d828 = 0;
    DAT_14387d830 = 0;
    return 0;
}
}   // namespace f4m_142b312c0

// @f4 0x142b31300
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VTexTGEAlpha''   d3d1x_shaderdescs.cpp:31072
namespace f4m_142b31310 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VTexTGEAlpha_size;
extern int DAT_14387d618;
extern void* DAT_14387d678;
extern void* DAT_14387d680;
extern void* DAT_14387d688;
extern void* DAT_14387d690;
extern void* DAT_14387d698;
extern void* DAT_14387d6a0;
extern void* DAT_14387d6a8;
extern void* DAT_14387d6b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VTexTGEAlpha()
{
    DAT_14387d618 = Render_D3D1x_pBinary_D3D1xFL93_VTexTGEAlpha_size;
    DAT_14387d678 = 0;
    DAT_14387d680 = 0;
    DAT_14387d688 = 0;
    DAT_14387d690 = 0;
    DAT_14387d698 = 0;
    DAT_14387d6a0 = 0;
    DAT_14387d6a8 = 0;
    DAT_14387d6b0 = 0;
    return 0;
}
}   // namespace f4m_142b31310

// @f4 0x142b31350
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VTexTGTexTG''   d3d1x_shaderdescs.cpp:31192
namespace f4m_142b31360 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VTexTGTexTG_size;
extern int DAT_14387db58;
extern void* DAT_14387dbb8;
extern void* DAT_14387dbc0;
extern void* DAT_14387dbc8;
extern void* DAT_14387dbd0;
extern void* DAT_14387dbd8;
extern void* DAT_14387dbe0;
extern void* DAT_14387dbe8;
extern void* DAT_14387dbf0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VTexTGTexTG()
{
    DAT_14387db58 = Render_D3D1x_pBinary_D3D1xFL93_VTexTGTexTG_size;
    DAT_14387dbb8 = 0;
    DAT_14387dbc0 = 0;
    DAT_14387dbc8 = 0;
    DAT_14387dbd0 = 0;
    DAT_14387dbd8 = 0;
    DAT_14387dbe0 = 0;
    DAT_14387dbe8 = 0;
    DAT_14387dbf0 = 0;
    return 0;
}
}   // namespace f4m_142b31360

// @f4 0x142b313a0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VTexTGTexTGCxform''   d3d1x_shaderdescs.cpp:31209
namespace f4m_142b313b0 {
// .rdata constant holding the shader's binary size (1480).
extern const unsigned Render_D3D1x_pBinary_D3D1xFL93_VTexTGTexTGCxform_size;

// ShaderDesc_VS_D3D1xFL93_VTexTGTexTGCxform  // src: PDB 1.10.155
extern unsigned DAT_14387dc18; // BinarySize
extern unsigned __int64 DAT_14387dc78; // Attributes[2].Name
extern unsigned __int64 DAT_14387dc80; // Attributes[2].Attr
extern unsigned __int64 DAT_14387dc88; // Attributes[2].SemanticName
extern unsigned __int64 DAT_14387dc90; // Attributes[2].SemanticIndex + Format
extern unsigned __int64 DAT_14387dc98; // Attributes[3].Name
extern unsigned __int64 DAT_14387dca0; // Attributes[3].Attr
extern unsigned __int64 DAT_14387dca8; // Attributes[3].SemanticName
extern unsigned __int64 DAT_14387dcb0; // Attributes[3].SemanticIndex + Format

// Scaleform::Render::D3D1x::dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VTexTGTexTGCxform'  // src: PDB 1.10.155
__int64 Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VTexTGTexTGCxform()
{
    DAT_14387dc18 = Render_D3D1x_pBinary_D3D1xFL93_VTexTGTexTGCxform_size;
    DAT_14387dc78 = 0;
    DAT_14387dc80 = 0;
    DAT_14387dc88 = 0;
    DAT_14387dc90 = 0;
    DAT_14387dc98 = 0;
    DAT_14387dca0 = 0;
    DAT_14387dca8 = 0;
    DAT_14387dcb0 = 0;
    return 0;
}
}   // namespace f4m_142b313b0

// @f4 0x142b313f0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VTexTGVertex''   d3d1x_shaderdescs.cpp:31226
namespace f4m_142b31400 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL93_VTexTGVertex_size;
extern uint32_t DAT_14387dcd8;
extern void* DAT_14387dd58;
extern void* DAT_14387dd60;
extern void* DAT_14387dd68;
extern void* DAT_14387dd70;

// Resets a group of globals: copies the default value and clears four pointers.
void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VTexTGVertex()
{
    DAT_14387dcd8 = Render_D3D1x_pBinary_D3D1xFL93_VTexTGVertex_size;
    DAT_14387dd58 = 0;
    DAT_14387dd60 = 0;
    DAT_14387dd68 = 0;
    DAT_14387dd70 = 0;
}
}   // namespace f4m_142b31400

// @f4 0x142b31420
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VTexTGVertexCxform''   d3d1x_shaderdescs.cpp:31244
namespace f4m_142b31430 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VTexTGVertexCxform_size;
extern int DAT_14387dd98;
extern void* DAT_14387de18;
extern void* DAT_14387de20;
extern void* DAT_14387de28;
extern void* DAT_14387de30;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VTexTGVertexCxform()
{
    DAT_14387dd98 = Render_D3D1x_pBinary_D3D1xFL93_VTexTGVertexCxform_size;
    DAT_14387de18 = 0;
    DAT_14387de20 = 0;
    DAT_14387de28 = 0;
    DAT_14387de30 = 0;
    return 0;
}
}   // namespace f4m_142b31430

// @f4 0x142b31450
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VTexUV''   d3d1x_shaderdescs.cpp:31922
namespace f4m_142b31460 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VTexUV_size;
extern int DAT_14387fad8;
extern void* DAT_14387fb38;
extern void* DAT_14387fb40;
extern void* DAT_14387fb48;
extern void* DAT_14387fb50;
extern void* DAT_14387fb58;
extern void* DAT_14387fb60;
extern void* DAT_14387fb68;
extern void* DAT_14387fb70;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VTexUV()
{
    DAT_14387fad8 = Render_D3D1x_pBinary_D3D1xFL93_VTexUV_size;
    DAT_14387fb38 = 0;
    DAT_14387fb40 = 0;
    DAT_14387fb48 = 0;
    DAT_14387fb50 = 0;
    DAT_14387fb58 = 0;
    DAT_14387fb60 = 0;
    DAT_14387fb68 = 0;
    DAT_14387fb70 = 0;
    return 0;
}
}   // namespace f4m_142b31460

// @f4 0x142b314a0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VTexUVCxform''   d3d1x_shaderdescs.cpp:31939
namespace f4m_142b314b0 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VTexUVCxform_size;
extern int DAT_14387fb98;
extern void* DAT_14387fbf8;
extern void* DAT_14387fc00;
extern void* DAT_14387fc08;
extern void* DAT_14387fc10;
extern void* DAT_14387fc18;
extern void* DAT_14387fc20;
extern void* DAT_14387fc28;
extern void* DAT_14387fc30;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VTexUVCxform()
{
    DAT_14387fb98 = Render_D3D1x_pBinary_D3D1xFL93_VTexUVCxform_size;
    DAT_14387fbf8 = 0;
    DAT_14387fc00 = 0;
    DAT_14387fc08 = 0;
    DAT_14387fc10 = 0;
    DAT_14387fc18 = 0;
    DAT_14387fc20 = 0;
    DAT_14387fc28 = 0;
    DAT_14387fc30 = 0;
    return 0;
}
}   // namespace f4m_142b314b0

// @f4 0x142b314f0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VText''   d3d1x_shaderdescs.cpp:31904
namespace f4m_142b31500 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VText_size;
extern int DAT_14387fa18;
extern void* DAT_14387fa98;
extern void* DAT_14387faa0;
extern void* DAT_14387faa8;
extern void* DAT_14387fab0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VText()
{
    DAT_14387fa18 = Render_D3D1x_pBinary_D3D1xFL93_VText_size;
    DAT_14387fa98 = 0;
    DAT_14387faa0 = 0;
    DAT_14387faa8 = 0;
    DAT_14387fab0 = 0;
    return 0;
}
}   // namespace f4m_142b31500

// @f4 0x142b31520
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VVertex''   d3d1x_shaderdescs.cpp:31122
namespace f4m_142b31530 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VVertex_size;
extern int DAT_14387d858;
extern void* DAT_14387d8b8;
extern void* DAT_14387d8c0;
extern void* DAT_14387d8c8;
extern void* DAT_14387d8d0;
extern void* DAT_14387d8d8;
extern void* DAT_14387d8e0;
extern void* DAT_14387d8e8;
extern void* DAT_14387d8f0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VVertex()
{
    DAT_14387d858 = Render_D3D1x_pBinary_D3D1xFL93_VVertex_size;
    DAT_14387d8b8 = 0;
    DAT_14387d8c0 = 0;
    DAT_14387d8c8 = 0;
    DAT_14387d8d0 = 0;
    DAT_14387d8d8 = 0;
    DAT_14387d8e0 = 0;
    DAT_14387d8e8 = 0;
    DAT_14387d8f0 = 0;
    return 0;
}
}   // namespace f4m_142b31530

// @f4 0x142b31570
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VVertexCxform''   d3d1x_shaderdescs.cpp:31157
namespace f4m_142b31580 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VVertexCxform_size;
extern int DAT_14387d9d8;
extern void* DAT_14387da38;
extern void* DAT_14387da40;
extern void* DAT_14387da48;
extern void* DAT_14387da50;
extern void* DAT_14387da58;
extern void* DAT_14387da60;
extern void* DAT_14387da68;
extern void* DAT_14387da70;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VVertexCxform()
{
    DAT_14387d9d8 = Render_D3D1x_pBinary_D3D1xFL93_VVertexCxform_size;
    DAT_14387da38 = 0;
    DAT_14387da40 = 0;
    DAT_14387da48 = 0;
    DAT_14387da50 = 0;
    DAT_14387da58 = 0;
    DAT_14387da60 = 0;
    DAT_14387da68 = 0;
    DAT_14387da70 = 0;
    return 0;
}
}   // namespace f4m_142b31580

// @f4 0x142b315c0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VVertexCxformEAlpha''   d3d1x_shaderdescs.cpp:31174
namespace f4m_142b315d0 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VVertexCxformEAlpha_size;
extern int DAT_14387da98;
extern void* DAT_14387db18;
extern void* DAT_14387db20;
extern void* DAT_14387db28;
extern void* DAT_14387db30;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VVertexCxformEAlpha()
{
    DAT_14387da98 = Render_D3D1x_pBinary_D3D1xFL93_VVertexCxformEAlpha_size;
    DAT_14387db18 = 0;
    DAT_14387db20 = 0;
    DAT_14387db28 = 0;
    DAT_14387db30 = 0;
    return 0;
}
}   // namespace f4m_142b315d0

// @f4 0x142b315f0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VVertexEAlpha''   d3d1x_shaderdescs.cpp:31139
namespace f4m_142b31600 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VVertexEAlpha_size;
extern int DAT_14387d918;
extern void* DAT_14387d998;
extern void* DAT_14387d9a0;
extern void* DAT_14387d9a8;
extern void* DAT_14387d9b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VVertexEAlpha()
{
    DAT_14387d918 = Render_D3D1x_pBinary_D3D1xFL93_VVertexEAlpha_size;
    DAT_14387d998 = 0;
    DAT_14387d9a0 = 0;
    DAT_14387d9a8 = 0;
    DAT_14387d9b0 = 0;
    return 0;
}
}   // namespace f4m_142b31600

// @f4 0x142b31620
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VYUV''   d3d1x_shaderdescs.cpp:32168
namespace f4m_142b31630 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL93_VTexTG_size;
extern uint32_t DAT_143880558;
extern char DAT_143880598[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VYUV()
{
    DAT_143880558 = Render_D3D1x_pBinary_D3D1xFL93_VTexTG_size;
    memset(DAT_143880598, 0, 0x60);
}
}   // namespace f4m_142b31630

// @f4 0x142b31640
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VYUVCxform''   d3d1x_shaderdescs.cpp:32201
namespace f4m_142b31650 {
extern const uint32_t Render_D3D1x_pBinary_D3D1xFL93_VTexTGCxform_size;
extern uint32_t DAT_1438806d8;
extern char DAT_143880718[0x60];

void Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VYUVCxform()
{
    DAT_1438806d8 = Render_D3D1x_pBinary_D3D1xFL93_VTexTGCxform_size;
    memset(DAT_143880718, 0, 0x60);
}
}   // namespace f4m_142b31650

// @f4 0x142b31660
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VYUVCxformEAlpha''   d3d1x_shaderdescs.cpp:32217
namespace f4m_142b31670 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VTexTGCxformEAlpha_size;
extern int DAT_143880798;
extern void* DAT_1438807f8;
extern void* DAT_143880800;
extern void* DAT_143880808;
extern void* DAT_143880810;
extern void* DAT_143880818;
extern void* DAT_143880820;
extern void* DAT_143880828;
extern void* DAT_143880830;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VYUVCxformEAlpha()
{
    DAT_143880798 = Render_D3D1x_pBinary_D3D1xFL93_VTexTGCxformEAlpha_size;
    DAT_1438807f8 = 0;
    DAT_143880800 = 0;
    DAT_143880808 = 0;
    DAT_143880810 = 0;
    DAT_143880818 = 0;
    DAT_143880820 = 0;
    DAT_143880828 = 0;
    DAT_143880830 = 0;
    return 0;
}
}   // namespace f4m_142b31670

// @f4 0x142b316b0
// Scaleform::Render::D3D1x::`dynamic initializer for 'ShaderDesc_VS_D3D1xFL93_VYUVEAlpha''   d3d1x_shaderdescs.cpp:32184
namespace f4m_142b316c0 {
extern int Render_D3D1x_pBinary_D3D1xFL93_VTexTGEAlpha_size;
extern int DAT_143880618;
extern void* DAT_143880678;
extern void* DAT_143880680;
extern void* DAT_143880688;
extern void* DAT_143880690;
extern void* DAT_143880698;
extern void* DAT_1438806a0;
extern void* DAT_1438806a8;
extern void* DAT_1438806b0;

int Render_D3D1x_init_ShaderDesc_VS_D3D1xFL93_VYUVEAlpha()
{
    DAT_143880618 = Render_D3D1x_pBinary_D3D1xFL93_VTexTGEAlpha_size;
    DAT_143880678 = 0;
    DAT_143880680 = 0;
    DAT_143880688 = 0;
    DAT_143880690 = 0;
    DAT_143880698 = 0;
    DAT_1438806a0 = 0;
    DAT_1438806a8 = 0;
    DAT_1438806b0 = 0;
    return 0;
}
}   // namespace f4m_142b316c0
