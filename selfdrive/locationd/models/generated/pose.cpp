#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_429317125348788451) {
   out_429317125348788451[0] = delta_x[0] + nom_x[0];
   out_429317125348788451[1] = delta_x[1] + nom_x[1];
   out_429317125348788451[2] = delta_x[2] + nom_x[2];
   out_429317125348788451[3] = delta_x[3] + nom_x[3];
   out_429317125348788451[4] = delta_x[4] + nom_x[4];
   out_429317125348788451[5] = delta_x[5] + nom_x[5];
   out_429317125348788451[6] = delta_x[6] + nom_x[6];
   out_429317125348788451[7] = delta_x[7] + nom_x[7];
   out_429317125348788451[8] = delta_x[8] + nom_x[8];
   out_429317125348788451[9] = delta_x[9] + nom_x[9];
   out_429317125348788451[10] = delta_x[10] + nom_x[10];
   out_429317125348788451[11] = delta_x[11] + nom_x[11];
   out_429317125348788451[12] = delta_x[12] + nom_x[12];
   out_429317125348788451[13] = delta_x[13] + nom_x[13];
   out_429317125348788451[14] = delta_x[14] + nom_x[14];
   out_429317125348788451[15] = delta_x[15] + nom_x[15];
   out_429317125348788451[16] = delta_x[16] + nom_x[16];
   out_429317125348788451[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3742832771295022002) {
   out_3742832771295022002[0] = -nom_x[0] + true_x[0];
   out_3742832771295022002[1] = -nom_x[1] + true_x[1];
   out_3742832771295022002[2] = -nom_x[2] + true_x[2];
   out_3742832771295022002[3] = -nom_x[3] + true_x[3];
   out_3742832771295022002[4] = -nom_x[4] + true_x[4];
   out_3742832771295022002[5] = -nom_x[5] + true_x[5];
   out_3742832771295022002[6] = -nom_x[6] + true_x[6];
   out_3742832771295022002[7] = -nom_x[7] + true_x[7];
   out_3742832771295022002[8] = -nom_x[8] + true_x[8];
   out_3742832771295022002[9] = -nom_x[9] + true_x[9];
   out_3742832771295022002[10] = -nom_x[10] + true_x[10];
   out_3742832771295022002[11] = -nom_x[11] + true_x[11];
   out_3742832771295022002[12] = -nom_x[12] + true_x[12];
   out_3742832771295022002[13] = -nom_x[13] + true_x[13];
   out_3742832771295022002[14] = -nom_x[14] + true_x[14];
   out_3742832771295022002[15] = -nom_x[15] + true_x[15];
   out_3742832771295022002[16] = -nom_x[16] + true_x[16];
   out_3742832771295022002[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_5525492477221495982) {
   out_5525492477221495982[0] = 1.0;
   out_5525492477221495982[1] = 0.0;
   out_5525492477221495982[2] = 0.0;
   out_5525492477221495982[3] = 0.0;
   out_5525492477221495982[4] = 0.0;
   out_5525492477221495982[5] = 0.0;
   out_5525492477221495982[6] = 0.0;
   out_5525492477221495982[7] = 0.0;
   out_5525492477221495982[8] = 0.0;
   out_5525492477221495982[9] = 0.0;
   out_5525492477221495982[10] = 0.0;
   out_5525492477221495982[11] = 0.0;
   out_5525492477221495982[12] = 0.0;
   out_5525492477221495982[13] = 0.0;
   out_5525492477221495982[14] = 0.0;
   out_5525492477221495982[15] = 0.0;
   out_5525492477221495982[16] = 0.0;
   out_5525492477221495982[17] = 0.0;
   out_5525492477221495982[18] = 0.0;
   out_5525492477221495982[19] = 1.0;
   out_5525492477221495982[20] = 0.0;
   out_5525492477221495982[21] = 0.0;
   out_5525492477221495982[22] = 0.0;
   out_5525492477221495982[23] = 0.0;
   out_5525492477221495982[24] = 0.0;
   out_5525492477221495982[25] = 0.0;
   out_5525492477221495982[26] = 0.0;
   out_5525492477221495982[27] = 0.0;
   out_5525492477221495982[28] = 0.0;
   out_5525492477221495982[29] = 0.0;
   out_5525492477221495982[30] = 0.0;
   out_5525492477221495982[31] = 0.0;
   out_5525492477221495982[32] = 0.0;
   out_5525492477221495982[33] = 0.0;
   out_5525492477221495982[34] = 0.0;
   out_5525492477221495982[35] = 0.0;
   out_5525492477221495982[36] = 0.0;
   out_5525492477221495982[37] = 0.0;
   out_5525492477221495982[38] = 1.0;
   out_5525492477221495982[39] = 0.0;
   out_5525492477221495982[40] = 0.0;
   out_5525492477221495982[41] = 0.0;
   out_5525492477221495982[42] = 0.0;
   out_5525492477221495982[43] = 0.0;
   out_5525492477221495982[44] = 0.0;
   out_5525492477221495982[45] = 0.0;
   out_5525492477221495982[46] = 0.0;
   out_5525492477221495982[47] = 0.0;
   out_5525492477221495982[48] = 0.0;
   out_5525492477221495982[49] = 0.0;
   out_5525492477221495982[50] = 0.0;
   out_5525492477221495982[51] = 0.0;
   out_5525492477221495982[52] = 0.0;
   out_5525492477221495982[53] = 0.0;
   out_5525492477221495982[54] = 0.0;
   out_5525492477221495982[55] = 0.0;
   out_5525492477221495982[56] = 0.0;
   out_5525492477221495982[57] = 1.0;
   out_5525492477221495982[58] = 0.0;
   out_5525492477221495982[59] = 0.0;
   out_5525492477221495982[60] = 0.0;
   out_5525492477221495982[61] = 0.0;
   out_5525492477221495982[62] = 0.0;
   out_5525492477221495982[63] = 0.0;
   out_5525492477221495982[64] = 0.0;
   out_5525492477221495982[65] = 0.0;
   out_5525492477221495982[66] = 0.0;
   out_5525492477221495982[67] = 0.0;
   out_5525492477221495982[68] = 0.0;
   out_5525492477221495982[69] = 0.0;
   out_5525492477221495982[70] = 0.0;
   out_5525492477221495982[71] = 0.0;
   out_5525492477221495982[72] = 0.0;
   out_5525492477221495982[73] = 0.0;
   out_5525492477221495982[74] = 0.0;
   out_5525492477221495982[75] = 0.0;
   out_5525492477221495982[76] = 1.0;
   out_5525492477221495982[77] = 0.0;
   out_5525492477221495982[78] = 0.0;
   out_5525492477221495982[79] = 0.0;
   out_5525492477221495982[80] = 0.0;
   out_5525492477221495982[81] = 0.0;
   out_5525492477221495982[82] = 0.0;
   out_5525492477221495982[83] = 0.0;
   out_5525492477221495982[84] = 0.0;
   out_5525492477221495982[85] = 0.0;
   out_5525492477221495982[86] = 0.0;
   out_5525492477221495982[87] = 0.0;
   out_5525492477221495982[88] = 0.0;
   out_5525492477221495982[89] = 0.0;
   out_5525492477221495982[90] = 0.0;
   out_5525492477221495982[91] = 0.0;
   out_5525492477221495982[92] = 0.0;
   out_5525492477221495982[93] = 0.0;
   out_5525492477221495982[94] = 0.0;
   out_5525492477221495982[95] = 1.0;
   out_5525492477221495982[96] = 0.0;
   out_5525492477221495982[97] = 0.0;
   out_5525492477221495982[98] = 0.0;
   out_5525492477221495982[99] = 0.0;
   out_5525492477221495982[100] = 0.0;
   out_5525492477221495982[101] = 0.0;
   out_5525492477221495982[102] = 0.0;
   out_5525492477221495982[103] = 0.0;
   out_5525492477221495982[104] = 0.0;
   out_5525492477221495982[105] = 0.0;
   out_5525492477221495982[106] = 0.0;
   out_5525492477221495982[107] = 0.0;
   out_5525492477221495982[108] = 0.0;
   out_5525492477221495982[109] = 0.0;
   out_5525492477221495982[110] = 0.0;
   out_5525492477221495982[111] = 0.0;
   out_5525492477221495982[112] = 0.0;
   out_5525492477221495982[113] = 0.0;
   out_5525492477221495982[114] = 1.0;
   out_5525492477221495982[115] = 0.0;
   out_5525492477221495982[116] = 0.0;
   out_5525492477221495982[117] = 0.0;
   out_5525492477221495982[118] = 0.0;
   out_5525492477221495982[119] = 0.0;
   out_5525492477221495982[120] = 0.0;
   out_5525492477221495982[121] = 0.0;
   out_5525492477221495982[122] = 0.0;
   out_5525492477221495982[123] = 0.0;
   out_5525492477221495982[124] = 0.0;
   out_5525492477221495982[125] = 0.0;
   out_5525492477221495982[126] = 0.0;
   out_5525492477221495982[127] = 0.0;
   out_5525492477221495982[128] = 0.0;
   out_5525492477221495982[129] = 0.0;
   out_5525492477221495982[130] = 0.0;
   out_5525492477221495982[131] = 0.0;
   out_5525492477221495982[132] = 0.0;
   out_5525492477221495982[133] = 1.0;
   out_5525492477221495982[134] = 0.0;
   out_5525492477221495982[135] = 0.0;
   out_5525492477221495982[136] = 0.0;
   out_5525492477221495982[137] = 0.0;
   out_5525492477221495982[138] = 0.0;
   out_5525492477221495982[139] = 0.0;
   out_5525492477221495982[140] = 0.0;
   out_5525492477221495982[141] = 0.0;
   out_5525492477221495982[142] = 0.0;
   out_5525492477221495982[143] = 0.0;
   out_5525492477221495982[144] = 0.0;
   out_5525492477221495982[145] = 0.0;
   out_5525492477221495982[146] = 0.0;
   out_5525492477221495982[147] = 0.0;
   out_5525492477221495982[148] = 0.0;
   out_5525492477221495982[149] = 0.0;
   out_5525492477221495982[150] = 0.0;
   out_5525492477221495982[151] = 0.0;
   out_5525492477221495982[152] = 1.0;
   out_5525492477221495982[153] = 0.0;
   out_5525492477221495982[154] = 0.0;
   out_5525492477221495982[155] = 0.0;
   out_5525492477221495982[156] = 0.0;
   out_5525492477221495982[157] = 0.0;
   out_5525492477221495982[158] = 0.0;
   out_5525492477221495982[159] = 0.0;
   out_5525492477221495982[160] = 0.0;
   out_5525492477221495982[161] = 0.0;
   out_5525492477221495982[162] = 0.0;
   out_5525492477221495982[163] = 0.0;
   out_5525492477221495982[164] = 0.0;
   out_5525492477221495982[165] = 0.0;
   out_5525492477221495982[166] = 0.0;
   out_5525492477221495982[167] = 0.0;
   out_5525492477221495982[168] = 0.0;
   out_5525492477221495982[169] = 0.0;
   out_5525492477221495982[170] = 0.0;
   out_5525492477221495982[171] = 1.0;
   out_5525492477221495982[172] = 0.0;
   out_5525492477221495982[173] = 0.0;
   out_5525492477221495982[174] = 0.0;
   out_5525492477221495982[175] = 0.0;
   out_5525492477221495982[176] = 0.0;
   out_5525492477221495982[177] = 0.0;
   out_5525492477221495982[178] = 0.0;
   out_5525492477221495982[179] = 0.0;
   out_5525492477221495982[180] = 0.0;
   out_5525492477221495982[181] = 0.0;
   out_5525492477221495982[182] = 0.0;
   out_5525492477221495982[183] = 0.0;
   out_5525492477221495982[184] = 0.0;
   out_5525492477221495982[185] = 0.0;
   out_5525492477221495982[186] = 0.0;
   out_5525492477221495982[187] = 0.0;
   out_5525492477221495982[188] = 0.0;
   out_5525492477221495982[189] = 0.0;
   out_5525492477221495982[190] = 1.0;
   out_5525492477221495982[191] = 0.0;
   out_5525492477221495982[192] = 0.0;
   out_5525492477221495982[193] = 0.0;
   out_5525492477221495982[194] = 0.0;
   out_5525492477221495982[195] = 0.0;
   out_5525492477221495982[196] = 0.0;
   out_5525492477221495982[197] = 0.0;
   out_5525492477221495982[198] = 0.0;
   out_5525492477221495982[199] = 0.0;
   out_5525492477221495982[200] = 0.0;
   out_5525492477221495982[201] = 0.0;
   out_5525492477221495982[202] = 0.0;
   out_5525492477221495982[203] = 0.0;
   out_5525492477221495982[204] = 0.0;
   out_5525492477221495982[205] = 0.0;
   out_5525492477221495982[206] = 0.0;
   out_5525492477221495982[207] = 0.0;
   out_5525492477221495982[208] = 0.0;
   out_5525492477221495982[209] = 1.0;
   out_5525492477221495982[210] = 0.0;
   out_5525492477221495982[211] = 0.0;
   out_5525492477221495982[212] = 0.0;
   out_5525492477221495982[213] = 0.0;
   out_5525492477221495982[214] = 0.0;
   out_5525492477221495982[215] = 0.0;
   out_5525492477221495982[216] = 0.0;
   out_5525492477221495982[217] = 0.0;
   out_5525492477221495982[218] = 0.0;
   out_5525492477221495982[219] = 0.0;
   out_5525492477221495982[220] = 0.0;
   out_5525492477221495982[221] = 0.0;
   out_5525492477221495982[222] = 0.0;
   out_5525492477221495982[223] = 0.0;
   out_5525492477221495982[224] = 0.0;
   out_5525492477221495982[225] = 0.0;
   out_5525492477221495982[226] = 0.0;
   out_5525492477221495982[227] = 0.0;
   out_5525492477221495982[228] = 1.0;
   out_5525492477221495982[229] = 0.0;
   out_5525492477221495982[230] = 0.0;
   out_5525492477221495982[231] = 0.0;
   out_5525492477221495982[232] = 0.0;
   out_5525492477221495982[233] = 0.0;
   out_5525492477221495982[234] = 0.0;
   out_5525492477221495982[235] = 0.0;
   out_5525492477221495982[236] = 0.0;
   out_5525492477221495982[237] = 0.0;
   out_5525492477221495982[238] = 0.0;
   out_5525492477221495982[239] = 0.0;
   out_5525492477221495982[240] = 0.0;
   out_5525492477221495982[241] = 0.0;
   out_5525492477221495982[242] = 0.0;
   out_5525492477221495982[243] = 0.0;
   out_5525492477221495982[244] = 0.0;
   out_5525492477221495982[245] = 0.0;
   out_5525492477221495982[246] = 0.0;
   out_5525492477221495982[247] = 1.0;
   out_5525492477221495982[248] = 0.0;
   out_5525492477221495982[249] = 0.0;
   out_5525492477221495982[250] = 0.0;
   out_5525492477221495982[251] = 0.0;
   out_5525492477221495982[252] = 0.0;
   out_5525492477221495982[253] = 0.0;
   out_5525492477221495982[254] = 0.0;
   out_5525492477221495982[255] = 0.0;
   out_5525492477221495982[256] = 0.0;
   out_5525492477221495982[257] = 0.0;
   out_5525492477221495982[258] = 0.0;
   out_5525492477221495982[259] = 0.0;
   out_5525492477221495982[260] = 0.0;
   out_5525492477221495982[261] = 0.0;
   out_5525492477221495982[262] = 0.0;
   out_5525492477221495982[263] = 0.0;
   out_5525492477221495982[264] = 0.0;
   out_5525492477221495982[265] = 0.0;
   out_5525492477221495982[266] = 1.0;
   out_5525492477221495982[267] = 0.0;
   out_5525492477221495982[268] = 0.0;
   out_5525492477221495982[269] = 0.0;
   out_5525492477221495982[270] = 0.0;
   out_5525492477221495982[271] = 0.0;
   out_5525492477221495982[272] = 0.0;
   out_5525492477221495982[273] = 0.0;
   out_5525492477221495982[274] = 0.0;
   out_5525492477221495982[275] = 0.0;
   out_5525492477221495982[276] = 0.0;
   out_5525492477221495982[277] = 0.0;
   out_5525492477221495982[278] = 0.0;
   out_5525492477221495982[279] = 0.0;
   out_5525492477221495982[280] = 0.0;
   out_5525492477221495982[281] = 0.0;
   out_5525492477221495982[282] = 0.0;
   out_5525492477221495982[283] = 0.0;
   out_5525492477221495982[284] = 0.0;
   out_5525492477221495982[285] = 1.0;
   out_5525492477221495982[286] = 0.0;
   out_5525492477221495982[287] = 0.0;
   out_5525492477221495982[288] = 0.0;
   out_5525492477221495982[289] = 0.0;
   out_5525492477221495982[290] = 0.0;
   out_5525492477221495982[291] = 0.0;
   out_5525492477221495982[292] = 0.0;
   out_5525492477221495982[293] = 0.0;
   out_5525492477221495982[294] = 0.0;
   out_5525492477221495982[295] = 0.0;
   out_5525492477221495982[296] = 0.0;
   out_5525492477221495982[297] = 0.0;
   out_5525492477221495982[298] = 0.0;
   out_5525492477221495982[299] = 0.0;
   out_5525492477221495982[300] = 0.0;
   out_5525492477221495982[301] = 0.0;
   out_5525492477221495982[302] = 0.0;
   out_5525492477221495982[303] = 0.0;
   out_5525492477221495982[304] = 1.0;
   out_5525492477221495982[305] = 0.0;
   out_5525492477221495982[306] = 0.0;
   out_5525492477221495982[307] = 0.0;
   out_5525492477221495982[308] = 0.0;
   out_5525492477221495982[309] = 0.0;
   out_5525492477221495982[310] = 0.0;
   out_5525492477221495982[311] = 0.0;
   out_5525492477221495982[312] = 0.0;
   out_5525492477221495982[313] = 0.0;
   out_5525492477221495982[314] = 0.0;
   out_5525492477221495982[315] = 0.0;
   out_5525492477221495982[316] = 0.0;
   out_5525492477221495982[317] = 0.0;
   out_5525492477221495982[318] = 0.0;
   out_5525492477221495982[319] = 0.0;
   out_5525492477221495982[320] = 0.0;
   out_5525492477221495982[321] = 0.0;
   out_5525492477221495982[322] = 0.0;
   out_5525492477221495982[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_1966217152158734589) {
   out_1966217152158734589[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_1966217152158734589[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_1966217152158734589[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_1966217152158734589[3] = dt*state[12] + state[3];
   out_1966217152158734589[4] = dt*state[13] + state[4];
   out_1966217152158734589[5] = dt*state[14] + state[5];
   out_1966217152158734589[6] = state[6];
   out_1966217152158734589[7] = state[7];
   out_1966217152158734589[8] = state[8];
   out_1966217152158734589[9] = state[9];
   out_1966217152158734589[10] = state[10];
   out_1966217152158734589[11] = state[11];
   out_1966217152158734589[12] = state[12];
   out_1966217152158734589[13] = state[13];
   out_1966217152158734589[14] = state[14];
   out_1966217152158734589[15] = state[15];
   out_1966217152158734589[16] = state[16];
   out_1966217152158734589[17] = state[17];
}
void F_fun(double *state, double dt, double *out_1673440612708029171) {
   out_1673440612708029171[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1673440612708029171[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1673440612708029171[2] = 0;
   out_1673440612708029171[3] = 0;
   out_1673440612708029171[4] = 0;
   out_1673440612708029171[5] = 0;
   out_1673440612708029171[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1673440612708029171[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1673440612708029171[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1673440612708029171[9] = 0;
   out_1673440612708029171[10] = 0;
   out_1673440612708029171[11] = 0;
   out_1673440612708029171[12] = 0;
   out_1673440612708029171[13] = 0;
   out_1673440612708029171[14] = 0;
   out_1673440612708029171[15] = 0;
   out_1673440612708029171[16] = 0;
   out_1673440612708029171[17] = 0;
   out_1673440612708029171[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1673440612708029171[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1673440612708029171[20] = 0;
   out_1673440612708029171[21] = 0;
   out_1673440612708029171[22] = 0;
   out_1673440612708029171[23] = 0;
   out_1673440612708029171[24] = 0;
   out_1673440612708029171[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1673440612708029171[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1673440612708029171[27] = 0;
   out_1673440612708029171[28] = 0;
   out_1673440612708029171[29] = 0;
   out_1673440612708029171[30] = 0;
   out_1673440612708029171[31] = 0;
   out_1673440612708029171[32] = 0;
   out_1673440612708029171[33] = 0;
   out_1673440612708029171[34] = 0;
   out_1673440612708029171[35] = 0;
   out_1673440612708029171[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1673440612708029171[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1673440612708029171[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1673440612708029171[39] = 0;
   out_1673440612708029171[40] = 0;
   out_1673440612708029171[41] = 0;
   out_1673440612708029171[42] = 0;
   out_1673440612708029171[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1673440612708029171[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1673440612708029171[45] = 0;
   out_1673440612708029171[46] = 0;
   out_1673440612708029171[47] = 0;
   out_1673440612708029171[48] = 0;
   out_1673440612708029171[49] = 0;
   out_1673440612708029171[50] = 0;
   out_1673440612708029171[51] = 0;
   out_1673440612708029171[52] = 0;
   out_1673440612708029171[53] = 0;
   out_1673440612708029171[54] = 0;
   out_1673440612708029171[55] = 0;
   out_1673440612708029171[56] = 0;
   out_1673440612708029171[57] = 1;
   out_1673440612708029171[58] = 0;
   out_1673440612708029171[59] = 0;
   out_1673440612708029171[60] = 0;
   out_1673440612708029171[61] = 0;
   out_1673440612708029171[62] = 0;
   out_1673440612708029171[63] = 0;
   out_1673440612708029171[64] = 0;
   out_1673440612708029171[65] = 0;
   out_1673440612708029171[66] = dt;
   out_1673440612708029171[67] = 0;
   out_1673440612708029171[68] = 0;
   out_1673440612708029171[69] = 0;
   out_1673440612708029171[70] = 0;
   out_1673440612708029171[71] = 0;
   out_1673440612708029171[72] = 0;
   out_1673440612708029171[73] = 0;
   out_1673440612708029171[74] = 0;
   out_1673440612708029171[75] = 0;
   out_1673440612708029171[76] = 1;
   out_1673440612708029171[77] = 0;
   out_1673440612708029171[78] = 0;
   out_1673440612708029171[79] = 0;
   out_1673440612708029171[80] = 0;
   out_1673440612708029171[81] = 0;
   out_1673440612708029171[82] = 0;
   out_1673440612708029171[83] = 0;
   out_1673440612708029171[84] = 0;
   out_1673440612708029171[85] = dt;
   out_1673440612708029171[86] = 0;
   out_1673440612708029171[87] = 0;
   out_1673440612708029171[88] = 0;
   out_1673440612708029171[89] = 0;
   out_1673440612708029171[90] = 0;
   out_1673440612708029171[91] = 0;
   out_1673440612708029171[92] = 0;
   out_1673440612708029171[93] = 0;
   out_1673440612708029171[94] = 0;
   out_1673440612708029171[95] = 1;
   out_1673440612708029171[96] = 0;
   out_1673440612708029171[97] = 0;
   out_1673440612708029171[98] = 0;
   out_1673440612708029171[99] = 0;
   out_1673440612708029171[100] = 0;
   out_1673440612708029171[101] = 0;
   out_1673440612708029171[102] = 0;
   out_1673440612708029171[103] = 0;
   out_1673440612708029171[104] = dt;
   out_1673440612708029171[105] = 0;
   out_1673440612708029171[106] = 0;
   out_1673440612708029171[107] = 0;
   out_1673440612708029171[108] = 0;
   out_1673440612708029171[109] = 0;
   out_1673440612708029171[110] = 0;
   out_1673440612708029171[111] = 0;
   out_1673440612708029171[112] = 0;
   out_1673440612708029171[113] = 0;
   out_1673440612708029171[114] = 1;
   out_1673440612708029171[115] = 0;
   out_1673440612708029171[116] = 0;
   out_1673440612708029171[117] = 0;
   out_1673440612708029171[118] = 0;
   out_1673440612708029171[119] = 0;
   out_1673440612708029171[120] = 0;
   out_1673440612708029171[121] = 0;
   out_1673440612708029171[122] = 0;
   out_1673440612708029171[123] = 0;
   out_1673440612708029171[124] = 0;
   out_1673440612708029171[125] = 0;
   out_1673440612708029171[126] = 0;
   out_1673440612708029171[127] = 0;
   out_1673440612708029171[128] = 0;
   out_1673440612708029171[129] = 0;
   out_1673440612708029171[130] = 0;
   out_1673440612708029171[131] = 0;
   out_1673440612708029171[132] = 0;
   out_1673440612708029171[133] = 1;
   out_1673440612708029171[134] = 0;
   out_1673440612708029171[135] = 0;
   out_1673440612708029171[136] = 0;
   out_1673440612708029171[137] = 0;
   out_1673440612708029171[138] = 0;
   out_1673440612708029171[139] = 0;
   out_1673440612708029171[140] = 0;
   out_1673440612708029171[141] = 0;
   out_1673440612708029171[142] = 0;
   out_1673440612708029171[143] = 0;
   out_1673440612708029171[144] = 0;
   out_1673440612708029171[145] = 0;
   out_1673440612708029171[146] = 0;
   out_1673440612708029171[147] = 0;
   out_1673440612708029171[148] = 0;
   out_1673440612708029171[149] = 0;
   out_1673440612708029171[150] = 0;
   out_1673440612708029171[151] = 0;
   out_1673440612708029171[152] = 1;
   out_1673440612708029171[153] = 0;
   out_1673440612708029171[154] = 0;
   out_1673440612708029171[155] = 0;
   out_1673440612708029171[156] = 0;
   out_1673440612708029171[157] = 0;
   out_1673440612708029171[158] = 0;
   out_1673440612708029171[159] = 0;
   out_1673440612708029171[160] = 0;
   out_1673440612708029171[161] = 0;
   out_1673440612708029171[162] = 0;
   out_1673440612708029171[163] = 0;
   out_1673440612708029171[164] = 0;
   out_1673440612708029171[165] = 0;
   out_1673440612708029171[166] = 0;
   out_1673440612708029171[167] = 0;
   out_1673440612708029171[168] = 0;
   out_1673440612708029171[169] = 0;
   out_1673440612708029171[170] = 0;
   out_1673440612708029171[171] = 1;
   out_1673440612708029171[172] = 0;
   out_1673440612708029171[173] = 0;
   out_1673440612708029171[174] = 0;
   out_1673440612708029171[175] = 0;
   out_1673440612708029171[176] = 0;
   out_1673440612708029171[177] = 0;
   out_1673440612708029171[178] = 0;
   out_1673440612708029171[179] = 0;
   out_1673440612708029171[180] = 0;
   out_1673440612708029171[181] = 0;
   out_1673440612708029171[182] = 0;
   out_1673440612708029171[183] = 0;
   out_1673440612708029171[184] = 0;
   out_1673440612708029171[185] = 0;
   out_1673440612708029171[186] = 0;
   out_1673440612708029171[187] = 0;
   out_1673440612708029171[188] = 0;
   out_1673440612708029171[189] = 0;
   out_1673440612708029171[190] = 1;
   out_1673440612708029171[191] = 0;
   out_1673440612708029171[192] = 0;
   out_1673440612708029171[193] = 0;
   out_1673440612708029171[194] = 0;
   out_1673440612708029171[195] = 0;
   out_1673440612708029171[196] = 0;
   out_1673440612708029171[197] = 0;
   out_1673440612708029171[198] = 0;
   out_1673440612708029171[199] = 0;
   out_1673440612708029171[200] = 0;
   out_1673440612708029171[201] = 0;
   out_1673440612708029171[202] = 0;
   out_1673440612708029171[203] = 0;
   out_1673440612708029171[204] = 0;
   out_1673440612708029171[205] = 0;
   out_1673440612708029171[206] = 0;
   out_1673440612708029171[207] = 0;
   out_1673440612708029171[208] = 0;
   out_1673440612708029171[209] = 1;
   out_1673440612708029171[210] = 0;
   out_1673440612708029171[211] = 0;
   out_1673440612708029171[212] = 0;
   out_1673440612708029171[213] = 0;
   out_1673440612708029171[214] = 0;
   out_1673440612708029171[215] = 0;
   out_1673440612708029171[216] = 0;
   out_1673440612708029171[217] = 0;
   out_1673440612708029171[218] = 0;
   out_1673440612708029171[219] = 0;
   out_1673440612708029171[220] = 0;
   out_1673440612708029171[221] = 0;
   out_1673440612708029171[222] = 0;
   out_1673440612708029171[223] = 0;
   out_1673440612708029171[224] = 0;
   out_1673440612708029171[225] = 0;
   out_1673440612708029171[226] = 0;
   out_1673440612708029171[227] = 0;
   out_1673440612708029171[228] = 1;
   out_1673440612708029171[229] = 0;
   out_1673440612708029171[230] = 0;
   out_1673440612708029171[231] = 0;
   out_1673440612708029171[232] = 0;
   out_1673440612708029171[233] = 0;
   out_1673440612708029171[234] = 0;
   out_1673440612708029171[235] = 0;
   out_1673440612708029171[236] = 0;
   out_1673440612708029171[237] = 0;
   out_1673440612708029171[238] = 0;
   out_1673440612708029171[239] = 0;
   out_1673440612708029171[240] = 0;
   out_1673440612708029171[241] = 0;
   out_1673440612708029171[242] = 0;
   out_1673440612708029171[243] = 0;
   out_1673440612708029171[244] = 0;
   out_1673440612708029171[245] = 0;
   out_1673440612708029171[246] = 0;
   out_1673440612708029171[247] = 1;
   out_1673440612708029171[248] = 0;
   out_1673440612708029171[249] = 0;
   out_1673440612708029171[250] = 0;
   out_1673440612708029171[251] = 0;
   out_1673440612708029171[252] = 0;
   out_1673440612708029171[253] = 0;
   out_1673440612708029171[254] = 0;
   out_1673440612708029171[255] = 0;
   out_1673440612708029171[256] = 0;
   out_1673440612708029171[257] = 0;
   out_1673440612708029171[258] = 0;
   out_1673440612708029171[259] = 0;
   out_1673440612708029171[260] = 0;
   out_1673440612708029171[261] = 0;
   out_1673440612708029171[262] = 0;
   out_1673440612708029171[263] = 0;
   out_1673440612708029171[264] = 0;
   out_1673440612708029171[265] = 0;
   out_1673440612708029171[266] = 1;
   out_1673440612708029171[267] = 0;
   out_1673440612708029171[268] = 0;
   out_1673440612708029171[269] = 0;
   out_1673440612708029171[270] = 0;
   out_1673440612708029171[271] = 0;
   out_1673440612708029171[272] = 0;
   out_1673440612708029171[273] = 0;
   out_1673440612708029171[274] = 0;
   out_1673440612708029171[275] = 0;
   out_1673440612708029171[276] = 0;
   out_1673440612708029171[277] = 0;
   out_1673440612708029171[278] = 0;
   out_1673440612708029171[279] = 0;
   out_1673440612708029171[280] = 0;
   out_1673440612708029171[281] = 0;
   out_1673440612708029171[282] = 0;
   out_1673440612708029171[283] = 0;
   out_1673440612708029171[284] = 0;
   out_1673440612708029171[285] = 1;
   out_1673440612708029171[286] = 0;
   out_1673440612708029171[287] = 0;
   out_1673440612708029171[288] = 0;
   out_1673440612708029171[289] = 0;
   out_1673440612708029171[290] = 0;
   out_1673440612708029171[291] = 0;
   out_1673440612708029171[292] = 0;
   out_1673440612708029171[293] = 0;
   out_1673440612708029171[294] = 0;
   out_1673440612708029171[295] = 0;
   out_1673440612708029171[296] = 0;
   out_1673440612708029171[297] = 0;
   out_1673440612708029171[298] = 0;
   out_1673440612708029171[299] = 0;
   out_1673440612708029171[300] = 0;
   out_1673440612708029171[301] = 0;
   out_1673440612708029171[302] = 0;
   out_1673440612708029171[303] = 0;
   out_1673440612708029171[304] = 1;
   out_1673440612708029171[305] = 0;
   out_1673440612708029171[306] = 0;
   out_1673440612708029171[307] = 0;
   out_1673440612708029171[308] = 0;
   out_1673440612708029171[309] = 0;
   out_1673440612708029171[310] = 0;
   out_1673440612708029171[311] = 0;
   out_1673440612708029171[312] = 0;
   out_1673440612708029171[313] = 0;
   out_1673440612708029171[314] = 0;
   out_1673440612708029171[315] = 0;
   out_1673440612708029171[316] = 0;
   out_1673440612708029171[317] = 0;
   out_1673440612708029171[318] = 0;
   out_1673440612708029171[319] = 0;
   out_1673440612708029171[320] = 0;
   out_1673440612708029171[321] = 0;
   out_1673440612708029171[322] = 0;
   out_1673440612708029171[323] = 1;
}
void h_4(double *state, double *unused, double *out_9023995538877315213) {
   out_9023995538877315213[0] = state[6] + state[9];
   out_9023995538877315213[1] = state[7] + state[10];
   out_9023995538877315213[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_4771331475166783375) {
   out_4771331475166783375[0] = 0;
   out_4771331475166783375[1] = 0;
   out_4771331475166783375[2] = 0;
   out_4771331475166783375[3] = 0;
   out_4771331475166783375[4] = 0;
   out_4771331475166783375[5] = 0;
   out_4771331475166783375[6] = 1;
   out_4771331475166783375[7] = 0;
   out_4771331475166783375[8] = 0;
   out_4771331475166783375[9] = 1;
   out_4771331475166783375[10] = 0;
   out_4771331475166783375[11] = 0;
   out_4771331475166783375[12] = 0;
   out_4771331475166783375[13] = 0;
   out_4771331475166783375[14] = 0;
   out_4771331475166783375[15] = 0;
   out_4771331475166783375[16] = 0;
   out_4771331475166783375[17] = 0;
   out_4771331475166783375[18] = 0;
   out_4771331475166783375[19] = 0;
   out_4771331475166783375[20] = 0;
   out_4771331475166783375[21] = 0;
   out_4771331475166783375[22] = 0;
   out_4771331475166783375[23] = 0;
   out_4771331475166783375[24] = 0;
   out_4771331475166783375[25] = 1;
   out_4771331475166783375[26] = 0;
   out_4771331475166783375[27] = 0;
   out_4771331475166783375[28] = 1;
   out_4771331475166783375[29] = 0;
   out_4771331475166783375[30] = 0;
   out_4771331475166783375[31] = 0;
   out_4771331475166783375[32] = 0;
   out_4771331475166783375[33] = 0;
   out_4771331475166783375[34] = 0;
   out_4771331475166783375[35] = 0;
   out_4771331475166783375[36] = 0;
   out_4771331475166783375[37] = 0;
   out_4771331475166783375[38] = 0;
   out_4771331475166783375[39] = 0;
   out_4771331475166783375[40] = 0;
   out_4771331475166783375[41] = 0;
   out_4771331475166783375[42] = 0;
   out_4771331475166783375[43] = 0;
   out_4771331475166783375[44] = 1;
   out_4771331475166783375[45] = 0;
   out_4771331475166783375[46] = 0;
   out_4771331475166783375[47] = 1;
   out_4771331475166783375[48] = 0;
   out_4771331475166783375[49] = 0;
   out_4771331475166783375[50] = 0;
   out_4771331475166783375[51] = 0;
   out_4771331475166783375[52] = 0;
   out_4771331475166783375[53] = 0;
}
void h_10(double *state, double *unused, double *out_1456621831596792955) {
   out_1456621831596792955[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_1456621831596792955[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_1456621831596792955[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_6534650956768077069) {
   out_6534650956768077069[0] = 0;
   out_6534650956768077069[1] = 9.8100000000000005*cos(state[1]);
   out_6534650956768077069[2] = 0;
   out_6534650956768077069[3] = 0;
   out_6534650956768077069[4] = -state[8];
   out_6534650956768077069[5] = state[7];
   out_6534650956768077069[6] = 0;
   out_6534650956768077069[7] = state[5];
   out_6534650956768077069[8] = -state[4];
   out_6534650956768077069[9] = 0;
   out_6534650956768077069[10] = 0;
   out_6534650956768077069[11] = 0;
   out_6534650956768077069[12] = 1;
   out_6534650956768077069[13] = 0;
   out_6534650956768077069[14] = 0;
   out_6534650956768077069[15] = 1;
   out_6534650956768077069[16] = 0;
   out_6534650956768077069[17] = 0;
   out_6534650956768077069[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_6534650956768077069[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_6534650956768077069[20] = 0;
   out_6534650956768077069[21] = state[8];
   out_6534650956768077069[22] = 0;
   out_6534650956768077069[23] = -state[6];
   out_6534650956768077069[24] = -state[5];
   out_6534650956768077069[25] = 0;
   out_6534650956768077069[26] = state[3];
   out_6534650956768077069[27] = 0;
   out_6534650956768077069[28] = 0;
   out_6534650956768077069[29] = 0;
   out_6534650956768077069[30] = 0;
   out_6534650956768077069[31] = 1;
   out_6534650956768077069[32] = 0;
   out_6534650956768077069[33] = 0;
   out_6534650956768077069[34] = 1;
   out_6534650956768077069[35] = 0;
   out_6534650956768077069[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_6534650956768077069[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_6534650956768077069[38] = 0;
   out_6534650956768077069[39] = -state[7];
   out_6534650956768077069[40] = state[6];
   out_6534650956768077069[41] = 0;
   out_6534650956768077069[42] = state[4];
   out_6534650956768077069[43] = -state[3];
   out_6534650956768077069[44] = 0;
   out_6534650956768077069[45] = 0;
   out_6534650956768077069[46] = 0;
   out_6534650956768077069[47] = 0;
   out_6534650956768077069[48] = 0;
   out_6534650956768077069[49] = 0;
   out_6534650956768077069[50] = 1;
   out_6534650956768077069[51] = 0;
   out_6534650956768077069[52] = 0;
   out_6534650956768077069[53] = 1;
}
void h_13(double *state, double *unused, double *out_1992768563496168345) {
   out_1992768563496168345[0] = state[3];
   out_1992768563496168345[1] = state[4];
   out_1992768563496168345[2] = state[5];
}
void H_13(double *state, double *unused, double *out_1559057649834450574) {
   out_1559057649834450574[0] = 0;
   out_1559057649834450574[1] = 0;
   out_1559057649834450574[2] = 0;
   out_1559057649834450574[3] = 1;
   out_1559057649834450574[4] = 0;
   out_1559057649834450574[5] = 0;
   out_1559057649834450574[6] = 0;
   out_1559057649834450574[7] = 0;
   out_1559057649834450574[8] = 0;
   out_1559057649834450574[9] = 0;
   out_1559057649834450574[10] = 0;
   out_1559057649834450574[11] = 0;
   out_1559057649834450574[12] = 0;
   out_1559057649834450574[13] = 0;
   out_1559057649834450574[14] = 0;
   out_1559057649834450574[15] = 0;
   out_1559057649834450574[16] = 0;
   out_1559057649834450574[17] = 0;
   out_1559057649834450574[18] = 0;
   out_1559057649834450574[19] = 0;
   out_1559057649834450574[20] = 0;
   out_1559057649834450574[21] = 0;
   out_1559057649834450574[22] = 1;
   out_1559057649834450574[23] = 0;
   out_1559057649834450574[24] = 0;
   out_1559057649834450574[25] = 0;
   out_1559057649834450574[26] = 0;
   out_1559057649834450574[27] = 0;
   out_1559057649834450574[28] = 0;
   out_1559057649834450574[29] = 0;
   out_1559057649834450574[30] = 0;
   out_1559057649834450574[31] = 0;
   out_1559057649834450574[32] = 0;
   out_1559057649834450574[33] = 0;
   out_1559057649834450574[34] = 0;
   out_1559057649834450574[35] = 0;
   out_1559057649834450574[36] = 0;
   out_1559057649834450574[37] = 0;
   out_1559057649834450574[38] = 0;
   out_1559057649834450574[39] = 0;
   out_1559057649834450574[40] = 0;
   out_1559057649834450574[41] = 1;
   out_1559057649834450574[42] = 0;
   out_1559057649834450574[43] = 0;
   out_1559057649834450574[44] = 0;
   out_1559057649834450574[45] = 0;
   out_1559057649834450574[46] = 0;
   out_1559057649834450574[47] = 0;
   out_1559057649834450574[48] = 0;
   out_1559057649834450574[49] = 0;
   out_1559057649834450574[50] = 0;
   out_1559057649834450574[51] = 0;
   out_1559057649834450574[52] = 0;
   out_1559057649834450574[53] = 0;
}
void h_14(double *state, double *unused, double *out_868892539564163678) {
   out_868892539564163678[0] = state[6];
   out_868892539564163678[1] = state[7];
   out_868892539564163678[2] = state[8];
}
void H_14(double *state, double *unused, double *out_808090618827298846) {
   out_808090618827298846[0] = 0;
   out_808090618827298846[1] = 0;
   out_808090618827298846[2] = 0;
   out_808090618827298846[3] = 0;
   out_808090618827298846[4] = 0;
   out_808090618827298846[5] = 0;
   out_808090618827298846[6] = 1;
   out_808090618827298846[7] = 0;
   out_808090618827298846[8] = 0;
   out_808090618827298846[9] = 0;
   out_808090618827298846[10] = 0;
   out_808090618827298846[11] = 0;
   out_808090618827298846[12] = 0;
   out_808090618827298846[13] = 0;
   out_808090618827298846[14] = 0;
   out_808090618827298846[15] = 0;
   out_808090618827298846[16] = 0;
   out_808090618827298846[17] = 0;
   out_808090618827298846[18] = 0;
   out_808090618827298846[19] = 0;
   out_808090618827298846[20] = 0;
   out_808090618827298846[21] = 0;
   out_808090618827298846[22] = 0;
   out_808090618827298846[23] = 0;
   out_808090618827298846[24] = 0;
   out_808090618827298846[25] = 1;
   out_808090618827298846[26] = 0;
   out_808090618827298846[27] = 0;
   out_808090618827298846[28] = 0;
   out_808090618827298846[29] = 0;
   out_808090618827298846[30] = 0;
   out_808090618827298846[31] = 0;
   out_808090618827298846[32] = 0;
   out_808090618827298846[33] = 0;
   out_808090618827298846[34] = 0;
   out_808090618827298846[35] = 0;
   out_808090618827298846[36] = 0;
   out_808090618827298846[37] = 0;
   out_808090618827298846[38] = 0;
   out_808090618827298846[39] = 0;
   out_808090618827298846[40] = 0;
   out_808090618827298846[41] = 0;
   out_808090618827298846[42] = 0;
   out_808090618827298846[43] = 0;
   out_808090618827298846[44] = 1;
   out_808090618827298846[45] = 0;
   out_808090618827298846[46] = 0;
   out_808090618827298846[47] = 0;
   out_808090618827298846[48] = 0;
   out_808090618827298846[49] = 0;
   out_808090618827298846[50] = 0;
   out_808090618827298846[51] = 0;
   out_808090618827298846[52] = 0;
   out_808090618827298846[53] = 0;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_429317125348788451) {
  err_fun(nom_x, delta_x, out_429317125348788451);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3742832771295022002) {
  inv_err_fun(nom_x, true_x, out_3742832771295022002);
}
void pose_H_mod_fun(double *state, double *out_5525492477221495982) {
  H_mod_fun(state, out_5525492477221495982);
}
void pose_f_fun(double *state, double dt, double *out_1966217152158734589) {
  f_fun(state,  dt, out_1966217152158734589);
}
void pose_F_fun(double *state, double dt, double *out_1673440612708029171) {
  F_fun(state,  dt, out_1673440612708029171);
}
void pose_h_4(double *state, double *unused, double *out_9023995538877315213) {
  h_4(state, unused, out_9023995538877315213);
}
void pose_H_4(double *state, double *unused, double *out_4771331475166783375) {
  H_4(state, unused, out_4771331475166783375);
}
void pose_h_10(double *state, double *unused, double *out_1456621831596792955) {
  h_10(state, unused, out_1456621831596792955);
}
void pose_H_10(double *state, double *unused, double *out_6534650956768077069) {
  H_10(state, unused, out_6534650956768077069);
}
void pose_h_13(double *state, double *unused, double *out_1992768563496168345) {
  h_13(state, unused, out_1992768563496168345);
}
void pose_H_13(double *state, double *unused, double *out_1559057649834450574) {
  H_13(state, unused, out_1559057649834450574);
}
void pose_h_14(double *state, double *unused, double *out_868892539564163678) {
  h_14(state, unused, out_868892539564163678);
}
void pose_H_14(double *state, double *unused, double *out_808090618827298846) {
  H_14(state, unused, out_808090618827298846);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
