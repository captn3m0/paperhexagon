// Secret-ending director schedule + private frame counter.
// current_time must stay 0 during the ending, so we count frames here.
int g_ending_frame = -1;   // external linkage: read by the movie exact-replay in superhex.cpp
// Captured from orig.x86_64's stage-4 ending (frame-driven; audio-independent).
// 146 wave spawns, 20 palette changes, 7 wall-speed steps.
// Captured with the ending reseeded srand(12345); the port, seeded identically,
// replays these exact wave ids so its ofRandom() wall layouts match the original's.
static const int END_WAVE_EF[146] = {59,299,539,779,1019,1259,1499,1739,1919,2099,2299,2333,2367,2481,2515,2629,2743,2777,2811,2851,2965,3079,3193,3295,3409,3523,3625,3713,3801,3898,3978,4066,4163,4251,4348,4436,4462,4550,4638,4726,4814,4920,5026,5114,5202,5290,5378,5466,5572,5660,5766,5854,5942,6048,6074,6105,6211,6299,6325,6351,6439,6527,6553,6584,6610,6698,6759,6830,6861,6892,6918,6949,7020,7046,7077,7160,7197,7234,7260,7297,7323,7349,7417,7457,7497,7537,7643,7723,7769,7809,7849,7895,8001,8041,8121,8201,8241,8281,8392,8432,8472,8605,8651,8691,8731,8777,8837,8897,8957,9027,9087,9147,9207,9267,9327,9387,9447,9507,9532,9557,9582,9607,9632,9657,9682,9707,9732,9757,9782,9807,9832,9857,9882,9907,9932,9957,9982,10007,10032,10057,10082,10107,10132,10157,10182,10207};
static const int END_WAVE_ID[146] = {200,200,200,200,200,200,200,110,110,113,202,201,101,202,101,101,201,202,202,101,101,101,109,101,108,110,101,107,102,110,108,102,107,102,111,200,112,112,111,113,104,104,111,113,101,111,112,104,111,103,113,111,103,202,202,103,107,202,202,108,107,202,202,202,107,202,300,300,300,300,300,300,300,300,500,301,301,301,301,301,301,301,300,300,300,300,500,300,300,300,300,300,300,500,500,300,300,500,202,202,107,202,202,202,202,202,202,202,202,202,202,202,202,202,202,202,202,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001,1001};
static const int END_PAL_EF[20] = {1534,2221,2315,2392,2476,2518,2602,2644,2728,2770,2854,2896,2909,3602,4290,6015,6721,7377,8752,9459};
static const int END_PAL_ID[20] = {9,10,11,12,13,14,15,10,11,12,13,14,7,6,5,1,3,0,200,30};
static const int END_SPEED_EF[7] = {0,1545,2235,3615,7380,8760,9465};
static const int END_SPEED_ID[7] = {5,20,35,45,30,20,40};
static const int END_WAVE_N = 146;
static const int END_PAL_N = 20;
static const int END_SPEED_N = 7;
static const int END_GAMECOMPLETE_EF = 10530;
// Deterministic camera DIRECTOR (the original's stage-4 state machine writes these;
// updatevisualeffects then GENERATES the actual rotation/morph from them — nothing
// is injected). Rotation: at each phase boundary set check_collisions_flag (the
// spin dir/speed) and trigger a rotation kick (rotation_effect_state=1). Morph:
// morph_state=1 steps the polygon down a side (hexagon->pentagon->square), =3 back up.
static const int END_ROT_EF[10]  = {1536,2232,2916,3612,4296,6024,6732,7380,8760,9468};
static const int END_ROT_CCF[10] = {1,   2,   3,   4,   3,   5,   6,   5,   2,   8};
static const int END_ROT_N = 10;
static const int END_MORPH_EF[4]   = {6732,7128,7380,8292};
static const int END_MORPH_F140[4] = {1,   1,   2,   2};  // 1=step down a side, 2=step back up (updatevisualeffects then advances to its internal state 3)
static const int END_MORPH_N = 4;
