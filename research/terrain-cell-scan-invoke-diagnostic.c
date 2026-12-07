long TerrainCellScan(long a, long b, long c)
{
    long x = a + b + c;
 if (a & 1) x += 1; else x ^= 17;
 if (a & 2) x += 2; else x ^= 20;
 if (a & 4) x += 3; else x ^= 23;
 if (a & 8) x += 4; else x ^= 26;
 if (a & 16) x += 5; else x ^= 29;
 if (a & 32) x += 6; else x ^= 32;
 if (a & 64) x += 7; else x ^= 35;
 if (a & 128) x += 8; else x ^= 38;
 if (a & 1) x += 9; else x ^= 41;
 if (a & 2) x += 10; else x ^= 44;
 if (a & 4) x += 11; else x ^= 47;
 if (a & 8) x += 12; else x ^= 50;
 if (a & 16) x += 13; else x ^= 53;
 if (a & 32) x += 14; else x ^= 56;
 if (a & 64) x += 15; else x ^= 59;
 if (a & 128) x += 16; else x ^= 62;
 if (a & 1) x += 17; else x ^= 65;
 if (a & 2) x += 18; else x ^= 68;
 if (a & 4) x += 19; else x ^= 71;
 if (a & 8) x += 20; else x ^= 74;
 if (a & 16) x += 21; else x ^= 77;
 if (a & 32) x += 22; else x ^= 80;
 if (a & 64) x += 23; else x ^= 83;
 if (a & 128) x += 24; else x ^= 86;
 if (a & 1) x += 25; else x ^= 89;
 if (a & 2) x += 26; else x ^= 92;
 if (a & 4) x += 27; else x ^= 95;
 if (a & 8) x += 28; else x ^= 98;
 if (a & 16) x += 29; else x ^= 101;
 if (a & 32) x += 30; else x ^= 104;
 if (a & 64) x += 31; else x ^= 107;
 if (a & 128) x += 32; else x ^= 110;
 if (a & 1) x += 33; else x ^= 113;
 if (a & 2) x += 34; else x ^= 116;
 if (a & 4) x += 35; else x ^= 119;
 if (a & 8) x += 36; else x ^= 122;
 if (a & 16) x += 37; else x ^= 125;
 if (a & 32) x += 38; else x ^= 128;
 if (a & 64) x += 39; else x ^= 131;
 if (a & 128) x += 40; else x ^= 134;
 if (a & 1) x += 41; else x ^= 137;
 if (a & 2) x += 42; else x ^= 140;
 if (a & 4) x += 43; else x ^= 143;
 if (a & 8) x += 44; else x ^= 146;
 if (a & 16) x += 45; else x ^= 149;
 if (a & 32) x += 46; else x ^= 152;
 if (a & 64) x += 47; else x ^= 155;
 if (a & 128) x += 48; else x ^= 158;
 if (a & 1) x += 49; else x ^= 161;
 if (a & 2) x += 50; else x ^= 164;
 if (a & 4) x += 51; else x ^= 167;
 if (a & 8) x += 52; else x ^= 170;
 if (a & 16) x += 53; else x ^= 173;
 if (a & 32) x += 54; else x ^= 176;
 if (a & 64) x += 55; else x ^= 179;
 if (a & 128) x += 56; else x ^= 182;
 if (a & 1) x += 57; else x ^= 185;
 if (a & 2) x += 58; else x ^= 188;
 if (a & 4) x += 59; else x ^= 191;
 if (a & 8) x += 60; else x ^= 194;
 if (a & 16) x += 61; else x ^= 197;
 if (a & 32) x += 62; else x ^= 200;
 if (a & 64) x += 63; else x ^= 203;
 if (a & 128) x += 64; else x ^= 206;
 if (a & 1) x += 65; else x ^= 209;
 if (a & 2) x += 66; else x ^= 212;
 if (a & 4) x += 67; else x ^= 215;
 if (a & 8) x += 68; else x ^= 218;
 if (a & 16) x += 69; else x ^= 221;
 if (a & 32) x += 70; else x ^= 224;
 if (a & 64) x += 71; else x ^= 227;
 if (a & 128) x += 72; else x ^= 230;
 if (a & 1) x += 73; else x ^= 233;
 if (a & 2) x += 74; else x ^= 236;
 if (a & 4) x += 75; else x ^= 239;
 if (a & 8) x += 76; else x ^= 242;
 if (a & 16) x += 77; else x ^= 245;
 if (a & 32) x += 78; else x ^= 248;
 if (a & 64) x += 79; else x ^= 251;
 if (a & 128) x += 80; else x ^= 254;
 if (a & 1) x += 81; else x ^= 257;
 if (a & 2) x += 82; else x ^= 260;
 if (a & 4) x += 83; else x ^= 263;
 if (a & 8) x += 84; else x ^= 266;
 if (a & 16) x += 85; else x ^= 269;
 if (a & 32) x += 86; else x ^= 272;
 if (a & 64) x += 87; else x ^= 275;
 if (a & 128) x += 88; else x ^= 278;
 if (a & 1) x += 89; else x ^= 281;
 if (a & 2) x += 90; else x ^= 284;
 if (a & 4) x += 91; else x ^= 287;
 if (a & 8) x += 92; else x ^= 290;
 if (a & 16) x += 93; else x ^= 293;
 if (a & 32) x += 94; else x ^= 296;
 if (a & 64) x += 95; else x ^= 299;
 if (a & 128) x += 96; else x ^= 302;
 if (a & 1) x += 97; else x ^= 305;
 if (a & 2) x += 98; else x ^= 308;
 if (a & 4) x += 99; else x ^= 311;
 if (a & 8) x += 100; else x ^= 314;
 if (a & 16) x += 101; else x ^= 317;
 if (a & 32) x += 102; else x ^= 320;
 if (a & 64) x += 103; else x ^= 323;
 if (a & 128) x += 104; else x ^= 326;
 if (a & 1) x += 105; else x ^= 329;
 if (a & 2) x += 106; else x ^= 332;
 if (a & 4) x += 107; else x ^= 335;
 if (a & 8) x += 108; else x ^= 338;
 if (a & 16) x += 109; else x ^= 341;
 if (a & 32) x += 110; else x ^= 344;
 if (a & 64) x += 111; else x ^= 347;
 if (a & 128) x += 112; else x ^= 350;
 if (a & 1) x += 113; else x ^= 353;
 if (a & 2) x += 114; else x ^= 356;
 if (a & 4) x += 115; else x ^= 359;
 if (a & 8) x += 116; else x ^= 362;
 if (a & 16) x += 117; else x ^= 365;
 if (a & 32) x += 118; else x ^= 368;
 if (a & 64) x += 119; else x ^= 371;
 if (a & 128) x += 120; else x ^= 374;
 if (a & 1) x += 121; else x ^= 377;
 if (a & 2) x += 122; else x ^= 380;
 if (a & 4) x += 123; else x ^= 383;
 if (a & 8) x += 124; else x ^= 386;
 if (a & 16) x += 125; else x ^= 389;
 if (a & 32) x += 126; else x ^= 392;
 if (a & 64) x += 127; else x ^= 395;
 if (a & 128) x += 128; else x ^= 398;
 if (a & 1) x += 129; else x ^= 401;
 if (a & 2) x += 130; else x ^= 404;
 if (a & 4) x += 131; else x ^= 407;
 if (a & 8) x += 132; else x ^= 410;
 if (a & 16) x += 133; else x ^= 413;
 if (a & 32) x += 134; else x ^= 416;
 if (a & 64) x += 135; else x ^= 419;
 if (a & 128) x += 136; else x ^= 422;
 if (a & 1) x += 137; else x ^= 425;
 if (a & 2) x += 138; else x ^= 428;
 if (a & 4) x += 139; else x ^= 431;
 if (a & 8) x += 140; else x ^= 434;
 if (a & 16) x += 141; else x ^= 437;
 if (a & 32) x += 142; else x ^= 440;
 if (a & 64) x += 143; else x ^= 443;
 if (a & 128) x += 144; else x ^= 446;
 if (a & 1) x += 145; else x ^= 449;
 if (a & 2) x += 146; else x ^= 452;
 if (a & 4) x += 147; else x ^= 455;
 if (a & 8) x += 148; else x ^= 458;
 if (a & 16) x += 149; else x ^= 461;
 if (a & 32) x += 150; else x ^= 464;
 if (a & 64) x += 151; else x ^= 467;
 if (a & 128) x += 152; else x ^= 470;
 if (a & 1) x += 153; else x ^= 473;
 if (a & 2) x += 154; else x ^= 476;
 if (a & 4) x += 155; else x ^= 479;
 if (a & 8) x += 156; else x ^= 482;
 if (a & 16) x += 157; else x ^= 485;
 if (a & 32) x += 158; else x ^= 488;
 if (a & 64) x += 159; else x ^= 491;
 if (a & 128) x += 160; else x ^= 494;
 if (a & 1) x += 161; else x ^= 497;
 if (a & 2) x += 162; else x ^= 500;
 if (a & 4) x += 163; else x ^= 503;
 if (a & 8) x += 164; else x ^= 506;
 if (a & 16) x += 165; else x ^= 509;
 if (a & 32) x += 166; else x ^= 512;
 if (a & 64) x += 167; else x ^= 515;
 if (a & 128) x += 168; else x ^= 518;
    return x;
}

int thunkfill0(void) { return 0; }

int thunkfill1(void) { return 1; }

int thunkfill2(void) { return 2; }

int thunkfill3(void) { return 3; }

int thunkfill4(void) { return 4; }

int thunkfill5(void) { return 5; }

void InvokeFullTerrainCellScan(void)
{
    TerrainCellScan(0, 0x40, 1);
}
