// Secret-ending director schedule + private frame counter.
// current_time must stay 0 during the ending, so we count frames here.
int g_ending_frame = -1;   // external linkage: read by the movie exact-replay in superhex.cpp
// Captured from orig.x86_64's stage-4 ending (frame-driven; audio-independent).
// 142 wave spawns, 20 palette changes, 7 wall-speed steps.
// Weight-matched missing-wave subs (walls are ofRandom anyway): 202->200, 111->110.
static const int END_WAVE_EF[142] = {59,299,539,779,1019,1259,1499,1739,1809,1869,2049,2109,2169,2369,2483,2597,2711,2825,2939,3064,3178,3292,3394,3508,3633,3721,3818,3906,3994,4074,4154,4242,4330,4418,4524,4612,4700,4788,4894,4982,5070,5158,5264,5290,5396,5502,5528,5554,5642,5748,5854,5880,5986,6074,6100,6126,6152,6178,6284,6310,6336,6424,6455,6543,6569,6600,6688,6714,6832,6863,6889,6915,6941,6972,7043,7114,7170,7196,7222,7259,7296,7333,7364,7466,7512,7558,7598,7644,7750,7790,7870,7950,7990,8030,8136,8242,8379,8425,8465,8598,8644,8684,8817,8877,8937,8997,9067,9127,9187,9247,9307,9367,9427,9497,9522,9547,9572,9597,9622,9647,9672,9697,9722,9747,9772,9797,9822,9847,9872,9897,9922,9947,9972,9997,10022,10047,10072,10097,10122,10147,10172,10197};
static const int END_WAVE_ID[142] = {200,200,200,200,200,200,200,200,201,109,200,201,112,101,101,101,101,101,102,107,108,109,108,102,101,102,101,107,109,110,101,107,113,103,110,110,110,104,101,101,101,103,200,104,104,200,200,110,104,103,200,103,112,200,200,200,200,103,200,200,107,200,108,200,200,107,200,107,300,300,300,300,300,300,300,300,301,301,301,301,301,301,501,300,300,300,300,300,300,500,500,300,300,300,300,300,200,200,107,200,200,108,200,200,200,200,200,200,200,200,200,200,200,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001};
static const int END_PAL_EF[20] = {1534,2221,2315,2392,2476,2518,2602,2644,2728,2770,2854,2896,2909,3602,4290,6015,6721,7377,8752,9459};
static const int END_PAL_ID[20] = {9,10,11,12,13,14,15,10,11,12,13,14,7,6,5,1,3,0,200,30};
static const int END_SPEED_EF[7] = {0,1545,2235,3615,7380,8760,9465};
static const int END_SPEED_ID[7] = {5,20,35,45,30,20,40};
static const int END_WAVE_N = 142;
static const int END_PAL_N = 20;
static const int END_SPEED_N = 7;
static const int END_GAMECOMPLETE_EF = 10530;
// Deterministic camera DIRECTOR (the original's stage-4 state machine writes these;
// updatevisualeffects then GENERATES the actual rotation/morph from them — nothing
// is injected). Rotation: at each phase boundary set check_collisions_flag (the
// spin dir/speed) and trigger a rotation kick (rotation_effect_state=1). Morph:
// field_140=1 steps the polygon down a side (hexagon->pentagon->square), =3 back up.
static const int END_ROT_EF[10]  = {1536,2232,2916,3612,4296,6024,6732,7380,8760,9468};
static const int END_ROT_CCF[10] = {1,   2,   3,   4,   3,   5,   6,   5,   2,   8};
static const int END_ROT_N = 10;
static const int END_MORPH_EF[4]   = {6732,7128,7380,8292};
static const int END_MORPH_F140[4] = {1,   1,   2,   2};  // 1=step down a side, 2=step back up (updatevisualeffects then advances to its internal state 3)
static const int END_MORPH_N = 4;
