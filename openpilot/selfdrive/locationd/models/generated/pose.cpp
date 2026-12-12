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
void err_fun(double *nom_x, double *delta_x, double *out_7764717565162135079) {
   out_7764717565162135079[0] = delta_x[0] + nom_x[0];
   out_7764717565162135079[1] = delta_x[1] + nom_x[1];
   out_7764717565162135079[2] = delta_x[2] + nom_x[2];
   out_7764717565162135079[3] = delta_x[3] + nom_x[3];
   out_7764717565162135079[4] = delta_x[4] + nom_x[4];
   out_7764717565162135079[5] = delta_x[5] + nom_x[5];
   out_7764717565162135079[6] = delta_x[6] + nom_x[6];
   out_7764717565162135079[7] = delta_x[7] + nom_x[7];
   out_7764717565162135079[8] = delta_x[8] + nom_x[8];
   out_7764717565162135079[9] = delta_x[9] + nom_x[9];
   out_7764717565162135079[10] = delta_x[10] + nom_x[10];
   out_7764717565162135079[11] = delta_x[11] + nom_x[11];
   out_7764717565162135079[12] = delta_x[12] + nom_x[12];
   out_7764717565162135079[13] = delta_x[13] + nom_x[13];
   out_7764717565162135079[14] = delta_x[14] + nom_x[14];
   out_7764717565162135079[15] = delta_x[15] + nom_x[15];
   out_7764717565162135079[16] = delta_x[16] + nom_x[16];
   out_7764717565162135079[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4282895506392593285) {
   out_4282895506392593285[0] = -nom_x[0] + true_x[0];
   out_4282895506392593285[1] = -nom_x[1] + true_x[1];
   out_4282895506392593285[2] = -nom_x[2] + true_x[2];
   out_4282895506392593285[3] = -nom_x[3] + true_x[3];
   out_4282895506392593285[4] = -nom_x[4] + true_x[4];
   out_4282895506392593285[5] = -nom_x[5] + true_x[5];
   out_4282895506392593285[6] = -nom_x[6] + true_x[6];
   out_4282895506392593285[7] = -nom_x[7] + true_x[7];
   out_4282895506392593285[8] = -nom_x[8] + true_x[8];
   out_4282895506392593285[9] = -nom_x[9] + true_x[9];
   out_4282895506392593285[10] = -nom_x[10] + true_x[10];
   out_4282895506392593285[11] = -nom_x[11] + true_x[11];
   out_4282895506392593285[12] = -nom_x[12] + true_x[12];
   out_4282895506392593285[13] = -nom_x[13] + true_x[13];
   out_4282895506392593285[14] = -nom_x[14] + true_x[14];
   out_4282895506392593285[15] = -nom_x[15] + true_x[15];
   out_4282895506392593285[16] = -nom_x[16] + true_x[16];
   out_4282895506392593285[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_6665184817429205786) {
   out_6665184817429205786[0] = 1.0;
   out_6665184817429205786[1] = 0.0;
   out_6665184817429205786[2] = 0.0;
   out_6665184817429205786[3] = 0.0;
   out_6665184817429205786[4] = 0.0;
   out_6665184817429205786[5] = 0.0;
   out_6665184817429205786[6] = 0.0;
   out_6665184817429205786[7] = 0.0;
   out_6665184817429205786[8] = 0.0;
   out_6665184817429205786[9] = 0.0;
   out_6665184817429205786[10] = 0.0;
   out_6665184817429205786[11] = 0.0;
   out_6665184817429205786[12] = 0.0;
   out_6665184817429205786[13] = 0.0;
   out_6665184817429205786[14] = 0.0;
   out_6665184817429205786[15] = 0.0;
   out_6665184817429205786[16] = 0.0;
   out_6665184817429205786[17] = 0.0;
   out_6665184817429205786[18] = 0.0;
   out_6665184817429205786[19] = 1.0;
   out_6665184817429205786[20] = 0.0;
   out_6665184817429205786[21] = 0.0;
   out_6665184817429205786[22] = 0.0;
   out_6665184817429205786[23] = 0.0;
   out_6665184817429205786[24] = 0.0;
   out_6665184817429205786[25] = 0.0;
   out_6665184817429205786[26] = 0.0;
   out_6665184817429205786[27] = 0.0;
   out_6665184817429205786[28] = 0.0;
   out_6665184817429205786[29] = 0.0;
   out_6665184817429205786[30] = 0.0;
   out_6665184817429205786[31] = 0.0;
   out_6665184817429205786[32] = 0.0;
   out_6665184817429205786[33] = 0.0;
   out_6665184817429205786[34] = 0.0;
   out_6665184817429205786[35] = 0.0;
   out_6665184817429205786[36] = 0.0;
   out_6665184817429205786[37] = 0.0;
   out_6665184817429205786[38] = 1.0;
   out_6665184817429205786[39] = 0.0;
   out_6665184817429205786[40] = 0.0;
   out_6665184817429205786[41] = 0.0;
   out_6665184817429205786[42] = 0.0;
   out_6665184817429205786[43] = 0.0;
   out_6665184817429205786[44] = 0.0;
   out_6665184817429205786[45] = 0.0;
   out_6665184817429205786[46] = 0.0;
   out_6665184817429205786[47] = 0.0;
   out_6665184817429205786[48] = 0.0;
   out_6665184817429205786[49] = 0.0;
   out_6665184817429205786[50] = 0.0;
   out_6665184817429205786[51] = 0.0;
   out_6665184817429205786[52] = 0.0;
   out_6665184817429205786[53] = 0.0;
   out_6665184817429205786[54] = 0.0;
   out_6665184817429205786[55] = 0.0;
   out_6665184817429205786[56] = 0.0;
   out_6665184817429205786[57] = 1.0;
   out_6665184817429205786[58] = 0.0;
   out_6665184817429205786[59] = 0.0;
   out_6665184817429205786[60] = 0.0;
   out_6665184817429205786[61] = 0.0;
   out_6665184817429205786[62] = 0.0;
   out_6665184817429205786[63] = 0.0;
   out_6665184817429205786[64] = 0.0;
   out_6665184817429205786[65] = 0.0;
   out_6665184817429205786[66] = 0.0;
   out_6665184817429205786[67] = 0.0;
   out_6665184817429205786[68] = 0.0;
   out_6665184817429205786[69] = 0.0;
   out_6665184817429205786[70] = 0.0;
   out_6665184817429205786[71] = 0.0;
   out_6665184817429205786[72] = 0.0;
   out_6665184817429205786[73] = 0.0;
   out_6665184817429205786[74] = 0.0;
   out_6665184817429205786[75] = 0.0;
   out_6665184817429205786[76] = 1.0;
   out_6665184817429205786[77] = 0.0;
   out_6665184817429205786[78] = 0.0;
   out_6665184817429205786[79] = 0.0;
   out_6665184817429205786[80] = 0.0;
   out_6665184817429205786[81] = 0.0;
   out_6665184817429205786[82] = 0.0;
   out_6665184817429205786[83] = 0.0;
   out_6665184817429205786[84] = 0.0;
   out_6665184817429205786[85] = 0.0;
   out_6665184817429205786[86] = 0.0;
   out_6665184817429205786[87] = 0.0;
   out_6665184817429205786[88] = 0.0;
   out_6665184817429205786[89] = 0.0;
   out_6665184817429205786[90] = 0.0;
   out_6665184817429205786[91] = 0.0;
   out_6665184817429205786[92] = 0.0;
   out_6665184817429205786[93] = 0.0;
   out_6665184817429205786[94] = 0.0;
   out_6665184817429205786[95] = 1.0;
   out_6665184817429205786[96] = 0.0;
   out_6665184817429205786[97] = 0.0;
   out_6665184817429205786[98] = 0.0;
   out_6665184817429205786[99] = 0.0;
   out_6665184817429205786[100] = 0.0;
   out_6665184817429205786[101] = 0.0;
   out_6665184817429205786[102] = 0.0;
   out_6665184817429205786[103] = 0.0;
   out_6665184817429205786[104] = 0.0;
   out_6665184817429205786[105] = 0.0;
   out_6665184817429205786[106] = 0.0;
   out_6665184817429205786[107] = 0.0;
   out_6665184817429205786[108] = 0.0;
   out_6665184817429205786[109] = 0.0;
   out_6665184817429205786[110] = 0.0;
   out_6665184817429205786[111] = 0.0;
   out_6665184817429205786[112] = 0.0;
   out_6665184817429205786[113] = 0.0;
   out_6665184817429205786[114] = 1.0;
   out_6665184817429205786[115] = 0.0;
   out_6665184817429205786[116] = 0.0;
   out_6665184817429205786[117] = 0.0;
   out_6665184817429205786[118] = 0.0;
   out_6665184817429205786[119] = 0.0;
   out_6665184817429205786[120] = 0.0;
   out_6665184817429205786[121] = 0.0;
   out_6665184817429205786[122] = 0.0;
   out_6665184817429205786[123] = 0.0;
   out_6665184817429205786[124] = 0.0;
   out_6665184817429205786[125] = 0.0;
   out_6665184817429205786[126] = 0.0;
   out_6665184817429205786[127] = 0.0;
   out_6665184817429205786[128] = 0.0;
   out_6665184817429205786[129] = 0.0;
   out_6665184817429205786[130] = 0.0;
   out_6665184817429205786[131] = 0.0;
   out_6665184817429205786[132] = 0.0;
   out_6665184817429205786[133] = 1.0;
   out_6665184817429205786[134] = 0.0;
   out_6665184817429205786[135] = 0.0;
   out_6665184817429205786[136] = 0.0;
   out_6665184817429205786[137] = 0.0;
   out_6665184817429205786[138] = 0.0;
   out_6665184817429205786[139] = 0.0;
   out_6665184817429205786[140] = 0.0;
   out_6665184817429205786[141] = 0.0;
   out_6665184817429205786[142] = 0.0;
   out_6665184817429205786[143] = 0.0;
   out_6665184817429205786[144] = 0.0;
   out_6665184817429205786[145] = 0.0;
   out_6665184817429205786[146] = 0.0;
   out_6665184817429205786[147] = 0.0;
   out_6665184817429205786[148] = 0.0;
   out_6665184817429205786[149] = 0.0;
   out_6665184817429205786[150] = 0.0;
   out_6665184817429205786[151] = 0.0;
   out_6665184817429205786[152] = 1.0;
   out_6665184817429205786[153] = 0.0;
   out_6665184817429205786[154] = 0.0;
   out_6665184817429205786[155] = 0.0;
   out_6665184817429205786[156] = 0.0;
   out_6665184817429205786[157] = 0.0;
   out_6665184817429205786[158] = 0.0;
   out_6665184817429205786[159] = 0.0;
   out_6665184817429205786[160] = 0.0;
   out_6665184817429205786[161] = 0.0;
   out_6665184817429205786[162] = 0.0;
   out_6665184817429205786[163] = 0.0;
   out_6665184817429205786[164] = 0.0;
   out_6665184817429205786[165] = 0.0;
   out_6665184817429205786[166] = 0.0;
   out_6665184817429205786[167] = 0.0;
   out_6665184817429205786[168] = 0.0;
   out_6665184817429205786[169] = 0.0;
   out_6665184817429205786[170] = 0.0;
   out_6665184817429205786[171] = 1.0;
   out_6665184817429205786[172] = 0.0;
   out_6665184817429205786[173] = 0.0;
   out_6665184817429205786[174] = 0.0;
   out_6665184817429205786[175] = 0.0;
   out_6665184817429205786[176] = 0.0;
   out_6665184817429205786[177] = 0.0;
   out_6665184817429205786[178] = 0.0;
   out_6665184817429205786[179] = 0.0;
   out_6665184817429205786[180] = 0.0;
   out_6665184817429205786[181] = 0.0;
   out_6665184817429205786[182] = 0.0;
   out_6665184817429205786[183] = 0.0;
   out_6665184817429205786[184] = 0.0;
   out_6665184817429205786[185] = 0.0;
   out_6665184817429205786[186] = 0.0;
   out_6665184817429205786[187] = 0.0;
   out_6665184817429205786[188] = 0.0;
   out_6665184817429205786[189] = 0.0;
   out_6665184817429205786[190] = 1.0;
   out_6665184817429205786[191] = 0.0;
   out_6665184817429205786[192] = 0.0;
   out_6665184817429205786[193] = 0.0;
   out_6665184817429205786[194] = 0.0;
   out_6665184817429205786[195] = 0.0;
   out_6665184817429205786[196] = 0.0;
   out_6665184817429205786[197] = 0.0;
   out_6665184817429205786[198] = 0.0;
   out_6665184817429205786[199] = 0.0;
   out_6665184817429205786[200] = 0.0;
   out_6665184817429205786[201] = 0.0;
   out_6665184817429205786[202] = 0.0;
   out_6665184817429205786[203] = 0.0;
   out_6665184817429205786[204] = 0.0;
   out_6665184817429205786[205] = 0.0;
   out_6665184817429205786[206] = 0.0;
   out_6665184817429205786[207] = 0.0;
   out_6665184817429205786[208] = 0.0;
   out_6665184817429205786[209] = 1.0;
   out_6665184817429205786[210] = 0.0;
   out_6665184817429205786[211] = 0.0;
   out_6665184817429205786[212] = 0.0;
   out_6665184817429205786[213] = 0.0;
   out_6665184817429205786[214] = 0.0;
   out_6665184817429205786[215] = 0.0;
   out_6665184817429205786[216] = 0.0;
   out_6665184817429205786[217] = 0.0;
   out_6665184817429205786[218] = 0.0;
   out_6665184817429205786[219] = 0.0;
   out_6665184817429205786[220] = 0.0;
   out_6665184817429205786[221] = 0.0;
   out_6665184817429205786[222] = 0.0;
   out_6665184817429205786[223] = 0.0;
   out_6665184817429205786[224] = 0.0;
   out_6665184817429205786[225] = 0.0;
   out_6665184817429205786[226] = 0.0;
   out_6665184817429205786[227] = 0.0;
   out_6665184817429205786[228] = 1.0;
   out_6665184817429205786[229] = 0.0;
   out_6665184817429205786[230] = 0.0;
   out_6665184817429205786[231] = 0.0;
   out_6665184817429205786[232] = 0.0;
   out_6665184817429205786[233] = 0.0;
   out_6665184817429205786[234] = 0.0;
   out_6665184817429205786[235] = 0.0;
   out_6665184817429205786[236] = 0.0;
   out_6665184817429205786[237] = 0.0;
   out_6665184817429205786[238] = 0.0;
   out_6665184817429205786[239] = 0.0;
   out_6665184817429205786[240] = 0.0;
   out_6665184817429205786[241] = 0.0;
   out_6665184817429205786[242] = 0.0;
   out_6665184817429205786[243] = 0.0;
   out_6665184817429205786[244] = 0.0;
   out_6665184817429205786[245] = 0.0;
   out_6665184817429205786[246] = 0.0;
   out_6665184817429205786[247] = 1.0;
   out_6665184817429205786[248] = 0.0;
   out_6665184817429205786[249] = 0.0;
   out_6665184817429205786[250] = 0.0;
   out_6665184817429205786[251] = 0.0;
   out_6665184817429205786[252] = 0.0;
   out_6665184817429205786[253] = 0.0;
   out_6665184817429205786[254] = 0.0;
   out_6665184817429205786[255] = 0.0;
   out_6665184817429205786[256] = 0.0;
   out_6665184817429205786[257] = 0.0;
   out_6665184817429205786[258] = 0.0;
   out_6665184817429205786[259] = 0.0;
   out_6665184817429205786[260] = 0.0;
   out_6665184817429205786[261] = 0.0;
   out_6665184817429205786[262] = 0.0;
   out_6665184817429205786[263] = 0.0;
   out_6665184817429205786[264] = 0.0;
   out_6665184817429205786[265] = 0.0;
   out_6665184817429205786[266] = 1.0;
   out_6665184817429205786[267] = 0.0;
   out_6665184817429205786[268] = 0.0;
   out_6665184817429205786[269] = 0.0;
   out_6665184817429205786[270] = 0.0;
   out_6665184817429205786[271] = 0.0;
   out_6665184817429205786[272] = 0.0;
   out_6665184817429205786[273] = 0.0;
   out_6665184817429205786[274] = 0.0;
   out_6665184817429205786[275] = 0.0;
   out_6665184817429205786[276] = 0.0;
   out_6665184817429205786[277] = 0.0;
   out_6665184817429205786[278] = 0.0;
   out_6665184817429205786[279] = 0.0;
   out_6665184817429205786[280] = 0.0;
   out_6665184817429205786[281] = 0.0;
   out_6665184817429205786[282] = 0.0;
   out_6665184817429205786[283] = 0.0;
   out_6665184817429205786[284] = 0.0;
   out_6665184817429205786[285] = 1.0;
   out_6665184817429205786[286] = 0.0;
   out_6665184817429205786[287] = 0.0;
   out_6665184817429205786[288] = 0.0;
   out_6665184817429205786[289] = 0.0;
   out_6665184817429205786[290] = 0.0;
   out_6665184817429205786[291] = 0.0;
   out_6665184817429205786[292] = 0.0;
   out_6665184817429205786[293] = 0.0;
   out_6665184817429205786[294] = 0.0;
   out_6665184817429205786[295] = 0.0;
   out_6665184817429205786[296] = 0.0;
   out_6665184817429205786[297] = 0.0;
   out_6665184817429205786[298] = 0.0;
   out_6665184817429205786[299] = 0.0;
   out_6665184817429205786[300] = 0.0;
   out_6665184817429205786[301] = 0.0;
   out_6665184817429205786[302] = 0.0;
   out_6665184817429205786[303] = 0.0;
   out_6665184817429205786[304] = 1.0;
   out_6665184817429205786[305] = 0.0;
   out_6665184817429205786[306] = 0.0;
   out_6665184817429205786[307] = 0.0;
   out_6665184817429205786[308] = 0.0;
   out_6665184817429205786[309] = 0.0;
   out_6665184817429205786[310] = 0.0;
   out_6665184817429205786[311] = 0.0;
   out_6665184817429205786[312] = 0.0;
   out_6665184817429205786[313] = 0.0;
   out_6665184817429205786[314] = 0.0;
   out_6665184817429205786[315] = 0.0;
   out_6665184817429205786[316] = 0.0;
   out_6665184817429205786[317] = 0.0;
   out_6665184817429205786[318] = 0.0;
   out_6665184817429205786[319] = 0.0;
   out_6665184817429205786[320] = 0.0;
   out_6665184817429205786[321] = 0.0;
   out_6665184817429205786[322] = 0.0;
   out_6665184817429205786[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_4625861174451709135) {
   out_4625861174451709135[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_4625861174451709135[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_4625861174451709135[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_4625861174451709135[3] = dt*state[12] + state[3];
   out_4625861174451709135[4] = dt*state[13] + state[4];
   out_4625861174451709135[5] = dt*state[14] + state[5];
   out_4625861174451709135[6] = state[6];
   out_4625861174451709135[7] = state[7];
   out_4625861174451709135[8] = state[8];
   out_4625861174451709135[9] = state[9];
   out_4625861174451709135[10] = state[10];
   out_4625861174451709135[11] = state[11];
   out_4625861174451709135[12] = state[12];
   out_4625861174451709135[13] = state[13];
   out_4625861174451709135[14] = state[14];
   out_4625861174451709135[15] = state[15];
   out_4625861174451709135[16] = state[16];
   out_4625861174451709135[17] = state[17];
}
void F_fun(double *state, double dt, double *out_2129302871082383561) {
   out_2129302871082383561[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2129302871082383561[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2129302871082383561[2] = 0;
   out_2129302871082383561[3] = 0;
   out_2129302871082383561[4] = 0;
   out_2129302871082383561[5] = 0;
   out_2129302871082383561[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2129302871082383561[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2129302871082383561[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2129302871082383561[9] = 0;
   out_2129302871082383561[10] = 0;
   out_2129302871082383561[11] = 0;
   out_2129302871082383561[12] = 0;
   out_2129302871082383561[13] = 0;
   out_2129302871082383561[14] = 0;
   out_2129302871082383561[15] = 0;
   out_2129302871082383561[16] = 0;
   out_2129302871082383561[17] = 0;
   out_2129302871082383561[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2129302871082383561[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2129302871082383561[20] = 0;
   out_2129302871082383561[21] = 0;
   out_2129302871082383561[22] = 0;
   out_2129302871082383561[23] = 0;
   out_2129302871082383561[24] = 0;
   out_2129302871082383561[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2129302871082383561[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2129302871082383561[27] = 0;
   out_2129302871082383561[28] = 0;
   out_2129302871082383561[29] = 0;
   out_2129302871082383561[30] = 0;
   out_2129302871082383561[31] = 0;
   out_2129302871082383561[32] = 0;
   out_2129302871082383561[33] = 0;
   out_2129302871082383561[34] = 0;
   out_2129302871082383561[35] = 0;
   out_2129302871082383561[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2129302871082383561[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2129302871082383561[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2129302871082383561[39] = 0;
   out_2129302871082383561[40] = 0;
   out_2129302871082383561[41] = 0;
   out_2129302871082383561[42] = 0;
   out_2129302871082383561[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2129302871082383561[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2129302871082383561[45] = 0;
   out_2129302871082383561[46] = 0;
   out_2129302871082383561[47] = 0;
   out_2129302871082383561[48] = 0;
   out_2129302871082383561[49] = 0;
   out_2129302871082383561[50] = 0;
   out_2129302871082383561[51] = 0;
   out_2129302871082383561[52] = 0;
   out_2129302871082383561[53] = 0;
   out_2129302871082383561[54] = 0;
   out_2129302871082383561[55] = 0;
   out_2129302871082383561[56] = 0;
   out_2129302871082383561[57] = 1;
   out_2129302871082383561[58] = 0;
   out_2129302871082383561[59] = 0;
   out_2129302871082383561[60] = 0;
   out_2129302871082383561[61] = 0;
   out_2129302871082383561[62] = 0;
   out_2129302871082383561[63] = 0;
   out_2129302871082383561[64] = 0;
   out_2129302871082383561[65] = 0;
   out_2129302871082383561[66] = dt;
   out_2129302871082383561[67] = 0;
   out_2129302871082383561[68] = 0;
   out_2129302871082383561[69] = 0;
   out_2129302871082383561[70] = 0;
   out_2129302871082383561[71] = 0;
   out_2129302871082383561[72] = 0;
   out_2129302871082383561[73] = 0;
   out_2129302871082383561[74] = 0;
   out_2129302871082383561[75] = 0;
   out_2129302871082383561[76] = 1;
   out_2129302871082383561[77] = 0;
   out_2129302871082383561[78] = 0;
   out_2129302871082383561[79] = 0;
   out_2129302871082383561[80] = 0;
   out_2129302871082383561[81] = 0;
   out_2129302871082383561[82] = 0;
   out_2129302871082383561[83] = 0;
   out_2129302871082383561[84] = 0;
   out_2129302871082383561[85] = dt;
   out_2129302871082383561[86] = 0;
   out_2129302871082383561[87] = 0;
   out_2129302871082383561[88] = 0;
   out_2129302871082383561[89] = 0;
   out_2129302871082383561[90] = 0;
   out_2129302871082383561[91] = 0;
   out_2129302871082383561[92] = 0;
   out_2129302871082383561[93] = 0;
   out_2129302871082383561[94] = 0;
   out_2129302871082383561[95] = 1;
   out_2129302871082383561[96] = 0;
   out_2129302871082383561[97] = 0;
   out_2129302871082383561[98] = 0;
   out_2129302871082383561[99] = 0;
   out_2129302871082383561[100] = 0;
   out_2129302871082383561[101] = 0;
   out_2129302871082383561[102] = 0;
   out_2129302871082383561[103] = 0;
   out_2129302871082383561[104] = dt;
   out_2129302871082383561[105] = 0;
   out_2129302871082383561[106] = 0;
   out_2129302871082383561[107] = 0;
   out_2129302871082383561[108] = 0;
   out_2129302871082383561[109] = 0;
   out_2129302871082383561[110] = 0;
   out_2129302871082383561[111] = 0;
   out_2129302871082383561[112] = 0;
   out_2129302871082383561[113] = 0;
   out_2129302871082383561[114] = 1;
   out_2129302871082383561[115] = 0;
   out_2129302871082383561[116] = 0;
   out_2129302871082383561[117] = 0;
   out_2129302871082383561[118] = 0;
   out_2129302871082383561[119] = 0;
   out_2129302871082383561[120] = 0;
   out_2129302871082383561[121] = 0;
   out_2129302871082383561[122] = 0;
   out_2129302871082383561[123] = 0;
   out_2129302871082383561[124] = 0;
   out_2129302871082383561[125] = 0;
   out_2129302871082383561[126] = 0;
   out_2129302871082383561[127] = 0;
   out_2129302871082383561[128] = 0;
   out_2129302871082383561[129] = 0;
   out_2129302871082383561[130] = 0;
   out_2129302871082383561[131] = 0;
   out_2129302871082383561[132] = 0;
   out_2129302871082383561[133] = 1;
   out_2129302871082383561[134] = 0;
   out_2129302871082383561[135] = 0;
   out_2129302871082383561[136] = 0;
   out_2129302871082383561[137] = 0;
   out_2129302871082383561[138] = 0;
   out_2129302871082383561[139] = 0;
   out_2129302871082383561[140] = 0;
   out_2129302871082383561[141] = 0;
   out_2129302871082383561[142] = 0;
   out_2129302871082383561[143] = 0;
   out_2129302871082383561[144] = 0;
   out_2129302871082383561[145] = 0;
   out_2129302871082383561[146] = 0;
   out_2129302871082383561[147] = 0;
   out_2129302871082383561[148] = 0;
   out_2129302871082383561[149] = 0;
   out_2129302871082383561[150] = 0;
   out_2129302871082383561[151] = 0;
   out_2129302871082383561[152] = 1;
   out_2129302871082383561[153] = 0;
   out_2129302871082383561[154] = 0;
   out_2129302871082383561[155] = 0;
   out_2129302871082383561[156] = 0;
   out_2129302871082383561[157] = 0;
   out_2129302871082383561[158] = 0;
   out_2129302871082383561[159] = 0;
   out_2129302871082383561[160] = 0;
   out_2129302871082383561[161] = 0;
   out_2129302871082383561[162] = 0;
   out_2129302871082383561[163] = 0;
   out_2129302871082383561[164] = 0;
   out_2129302871082383561[165] = 0;
   out_2129302871082383561[166] = 0;
   out_2129302871082383561[167] = 0;
   out_2129302871082383561[168] = 0;
   out_2129302871082383561[169] = 0;
   out_2129302871082383561[170] = 0;
   out_2129302871082383561[171] = 1;
   out_2129302871082383561[172] = 0;
   out_2129302871082383561[173] = 0;
   out_2129302871082383561[174] = 0;
   out_2129302871082383561[175] = 0;
   out_2129302871082383561[176] = 0;
   out_2129302871082383561[177] = 0;
   out_2129302871082383561[178] = 0;
   out_2129302871082383561[179] = 0;
   out_2129302871082383561[180] = 0;
   out_2129302871082383561[181] = 0;
   out_2129302871082383561[182] = 0;
   out_2129302871082383561[183] = 0;
   out_2129302871082383561[184] = 0;
   out_2129302871082383561[185] = 0;
   out_2129302871082383561[186] = 0;
   out_2129302871082383561[187] = 0;
   out_2129302871082383561[188] = 0;
   out_2129302871082383561[189] = 0;
   out_2129302871082383561[190] = 1;
   out_2129302871082383561[191] = 0;
   out_2129302871082383561[192] = 0;
   out_2129302871082383561[193] = 0;
   out_2129302871082383561[194] = 0;
   out_2129302871082383561[195] = 0;
   out_2129302871082383561[196] = 0;
   out_2129302871082383561[197] = 0;
   out_2129302871082383561[198] = 0;
   out_2129302871082383561[199] = 0;
   out_2129302871082383561[200] = 0;
   out_2129302871082383561[201] = 0;
   out_2129302871082383561[202] = 0;
   out_2129302871082383561[203] = 0;
   out_2129302871082383561[204] = 0;
   out_2129302871082383561[205] = 0;
   out_2129302871082383561[206] = 0;
   out_2129302871082383561[207] = 0;
   out_2129302871082383561[208] = 0;
   out_2129302871082383561[209] = 1;
   out_2129302871082383561[210] = 0;
   out_2129302871082383561[211] = 0;
   out_2129302871082383561[212] = 0;
   out_2129302871082383561[213] = 0;
   out_2129302871082383561[214] = 0;
   out_2129302871082383561[215] = 0;
   out_2129302871082383561[216] = 0;
   out_2129302871082383561[217] = 0;
   out_2129302871082383561[218] = 0;
   out_2129302871082383561[219] = 0;
   out_2129302871082383561[220] = 0;
   out_2129302871082383561[221] = 0;
   out_2129302871082383561[222] = 0;
   out_2129302871082383561[223] = 0;
   out_2129302871082383561[224] = 0;
   out_2129302871082383561[225] = 0;
   out_2129302871082383561[226] = 0;
   out_2129302871082383561[227] = 0;
   out_2129302871082383561[228] = 1;
   out_2129302871082383561[229] = 0;
   out_2129302871082383561[230] = 0;
   out_2129302871082383561[231] = 0;
   out_2129302871082383561[232] = 0;
   out_2129302871082383561[233] = 0;
   out_2129302871082383561[234] = 0;
   out_2129302871082383561[235] = 0;
   out_2129302871082383561[236] = 0;
   out_2129302871082383561[237] = 0;
   out_2129302871082383561[238] = 0;
   out_2129302871082383561[239] = 0;
   out_2129302871082383561[240] = 0;
   out_2129302871082383561[241] = 0;
   out_2129302871082383561[242] = 0;
   out_2129302871082383561[243] = 0;
   out_2129302871082383561[244] = 0;
   out_2129302871082383561[245] = 0;
   out_2129302871082383561[246] = 0;
   out_2129302871082383561[247] = 1;
   out_2129302871082383561[248] = 0;
   out_2129302871082383561[249] = 0;
   out_2129302871082383561[250] = 0;
   out_2129302871082383561[251] = 0;
   out_2129302871082383561[252] = 0;
   out_2129302871082383561[253] = 0;
   out_2129302871082383561[254] = 0;
   out_2129302871082383561[255] = 0;
   out_2129302871082383561[256] = 0;
   out_2129302871082383561[257] = 0;
   out_2129302871082383561[258] = 0;
   out_2129302871082383561[259] = 0;
   out_2129302871082383561[260] = 0;
   out_2129302871082383561[261] = 0;
   out_2129302871082383561[262] = 0;
   out_2129302871082383561[263] = 0;
   out_2129302871082383561[264] = 0;
   out_2129302871082383561[265] = 0;
   out_2129302871082383561[266] = 1;
   out_2129302871082383561[267] = 0;
   out_2129302871082383561[268] = 0;
   out_2129302871082383561[269] = 0;
   out_2129302871082383561[270] = 0;
   out_2129302871082383561[271] = 0;
   out_2129302871082383561[272] = 0;
   out_2129302871082383561[273] = 0;
   out_2129302871082383561[274] = 0;
   out_2129302871082383561[275] = 0;
   out_2129302871082383561[276] = 0;
   out_2129302871082383561[277] = 0;
   out_2129302871082383561[278] = 0;
   out_2129302871082383561[279] = 0;
   out_2129302871082383561[280] = 0;
   out_2129302871082383561[281] = 0;
   out_2129302871082383561[282] = 0;
   out_2129302871082383561[283] = 0;
   out_2129302871082383561[284] = 0;
   out_2129302871082383561[285] = 1;
   out_2129302871082383561[286] = 0;
   out_2129302871082383561[287] = 0;
   out_2129302871082383561[288] = 0;
   out_2129302871082383561[289] = 0;
   out_2129302871082383561[290] = 0;
   out_2129302871082383561[291] = 0;
   out_2129302871082383561[292] = 0;
   out_2129302871082383561[293] = 0;
   out_2129302871082383561[294] = 0;
   out_2129302871082383561[295] = 0;
   out_2129302871082383561[296] = 0;
   out_2129302871082383561[297] = 0;
   out_2129302871082383561[298] = 0;
   out_2129302871082383561[299] = 0;
   out_2129302871082383561[300] = 0;
   out_2129302871082383561[301] = 0;
   out_2129302871082383561[302] = 0;
   out_2129302871082383561[303] = 0;
   out_2129302871082383561[304] = 1;
   out_2129302871082383561[305] = 0;
   out_2129302871082383561[306] = 0;
   out_2129302871082383561[307] = 0;
   out_2129302871082383561[308] = 0;
   out_2129302871082383561[309] = 0;
   out_2129302871082383561[310] = 0;
   out_2129302871082383561[311] = 0;
   out_2129302871082383561[312] = 0;
   out_2129302871082383561[313] = 0;
   out_2129302871082383561[314] = 0;
   out_2129302871082383561[315] = 0;
   out_2129302871082383561[316] = 0;
   out_2129302871082383561[317] = 0;
   out_2129302871082383561[318] = 0;
   out_2129302871082383561[319] = 0;
   out_2129302871082383561[320] = 0;
   out_2129302871082383561[321] = 0;
   out_2129302871082383561[322] = 0;
   out_2129302871082383561[323] = 1;
}
void h_4(double *state, double *unused, double *out_6271000671033840537) {
   out_6271000671033840537[0] = state[6] + state[9];
   out_6271000671033840537[1] = state[7] + state[10];
   out_6271000671033840537[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_3464774916327735762) {
   out_3464774916327735762[0] = 0;
   out_3464774916327735762[1] = 0;
   out_3464774916327735762[2] = 0;
   out_3464774916327735762[3] = 0;
   out_3464774916327735762[4] = 0;
   out_3464774916327735762[5] = 0;
   out_3464774916327735762[6] = 1;
   out_3464774916327735762[7] = 0;
   out_3464774916327735762[8] = 0;
   out_3464774916327735762[9] = 1;
   out_3464774916327735762[10] = 0;
   out_3464774916327735762[11] = 0;
   out_3464774916327735762[12] = 0;
   out_3464774916327735762[13] = 0;
   out_3464774916327735762[14] = 0;
   out_3464774916327735762[15] = 0;
   out_3464774916327735762[16] = 0;
   out_3464774916327735762[17] = 0;
   out_3464774916327735762[18] = 0;
   out_3464774916327735762[19] = 0;
   out_3464774916327735762[20] = 0;
   out_3464774916327735762[21] = 0;
   out_3464774916327735762[22] = 0;
   out_3464774916327735762[23] = 0;
   out_3464774916327735762[24] = 0;
   out_3464774916327735762[25] = 1;
   out_3464774916327735762[26] = 0;
   out_3464774916327735762[27] = 0;
   out_3464774916327735762[28] = 1;
   out_3464774916327735762[29] = 0;
   out_3464774916327735762[30] = 0;
   out_3464774916327735762[31] = 0;
   out_3464774916327735762[32] = 0;
   out_3464774916327735762[33] = 0;
   out_3464774916327735762[34] = 0;
   out_3464774916327735762[35] = 0;
   out_3464774916327735762[36] = 0;
   out_3464774916327735762[37] = 0;
   out_3464774916327735762[38] = 0;
   out_3464774916327735762[39] = 0;
   out_3464774916327735762[40] = 0;
   out_3464774916327735762[41] = 0;
   out_3464774916327735762[42] = 0;
   out_3464774916327735762[43] = 0;
   out_3464774916327735762[44] = 1;
   out_3464774916327735762[45] = 0;
   out_3464774916327735762[46] = 0;
   out_3464774916327735762[47] = 1;
   out_3464774916327735762[48] = 0;
   out_3464774916327735762[49] = 0;
   out_3464774916327735762[50] = 0;
   out_3464774916327735762[51] = 0;
   out_3464774916327735762[52] = 0;
   out_3464774916327735762[53] = 0;
}
void h_10(double *state, double *unused, double *out_1984256257290973774) {
   out_1984256257290973774[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_1984256257290973774[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_1984256257290973774[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_7518137665162921243) {
   out_7518137665162921243[0] = 0;
   out_7518137665162921243[1] = 9.8100000000000005*cos(state[1]);
   out_7518137665162921243[2] = 0;
   out_7518137665162921243[3] = 0;
   out_7518137665162921243[4] = -state[8];
   out_7518137665162921243[5] = state[7];
   out_7518137665162921243[6] = 0;
   out_7518137665162921243[7] = state[5];
   out_7518137665162921243[8] = -state[4];
   out_7518137665162921243[9] = 0;
   out_7518137665162921243[10] = 0;
   out_7518137665162921243[11] = 0;
   out_7518137665162921243[12] = 1;
   out_7518137665162921243[13] = 0;
   out_7518137665162921243[14] = 0;
   out_7518137665162921243[15] = 1;
   out_7518137665162921243[16] = 0;
   out_7518137665162921243[17] = 0;
   out_7518137665162921243[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_7518137665162921243[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_7518137665162921243[20] = 0;
   out_7518137665162921243[21] = state[8];
   out_7518137665162921243[22] = 0;
   out_7518137665162921243[23] = -state[6];
   out_7518137665162921243[24] = -state[5];
   out_7518137665162921243[25] = 0;
   out_7518137665162921243[26] = state[3];
   out_7518137665162921243[27] = 0;
   out_7518137665162921243[28] = 0;
   out_7518137665162921243[29] = 0;
   out_7518137665162921243[30] = 0;
   out_7518137665162921243[31] = 1;
   out_7518137665162921243[32] = 0;
   out_7518137665162921243[33] = 0;
   out_7518137665162921243[34] = 1;
   out_7518137665162921243[35] = 0;
   out_7518137665162921243[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_7518137665162921243[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_7518137665162921243[38] = 0;
   out_7518137665162921243[39] = -state[7];
   out_7518137665162921243[40] = state[6];
   out_7518137665162921243[41] = 0;
   out_7518137665162921243[42] = state[4];
   out_7518137665162921243[43] = -state[3];
   out_7518137665162921243[44] = 0;
   out_7518137665162921243[45] = 0;
   out_7518137665162921243[46] = 0;
   out_7518137665162921243[47] = 0;
   out_7518137665162921243[48] = 0;
   out_7518137665162921243[49] = 0;
   out_7518137665162921243[50] = 1;
   out_7518137665162921243[51] = 0;
   out_7518137665162921243[52] = 0;
   out_7518137665162921243[53] = 1;
}
void h_13(double *state, double *unused, double *out_6519895521724074680) {
   out_6519895521724074680[0] = state[3];
   out_6519895521724074680[1] = state[4];
   out_6519895521724074680[2] = state[5];
}
void H_13(double *state, double *unused, double *out_4029376836009579866) {
   out_4029376836009579866[0] = 0;
   out_4029376836009579866[1] = 0;
   out_4029376836009579866[2] = 0;
   out_4029376836009579866[3] = 1;
   out_4029376836009579866[4] = 0;
   out_4029376836009579866[5] = 0;
   out_4029376836009579866[6] = 0;
   out_4029376836009579866[7] = 0;
   out_4029376836009579866[8] = 0;
   out_4029376836009579866[9] = 0;
   out_4029376836009579866[10] = 0;
   out_4029376836009579866[11] = 0;
   out_4029376836009579866[12] = 0;
   out_4029376836009579866[13] = 0;
   out_4029376836009579866[14] = 0;
   out_4029376836009579866[15] = 0;
   out_4029376836009579866[16] = 0;
   out_4029376836009579866[17] = 0;
   out_4029376836009579866[18] = 0;
   out_4029376836009579866[19] = 0;
   out_4029376836009579866[20] = 0;
   out_4029376836009579866[21] = 0;
   out_4029376836009579866[22] = 1;
   out_4029376836009579866[23] = 0;
   out_4029376836009579866[24] = 0;
   out_4029376836009579866[25] = 0;
   out_4029376836009579866[26] = 0;
   out_4029376836009579866[27] = 0;
   out_4029376836009579866[28] = 0;
   out_4029376836009579866[29] = 0;
   out_4029376836009579866[30] = 0;
   out_4029376836009579866[31] = 0;
   out_4029376836009579866[32] = 0;
   out_4029376836009579866[33] = 0;
   out_4029376836009579866[34] = 0;
   out_4029376836009579866[35] = 0;
   out_4029376836009579866[36] = 0;
   out_4029376836009579866[37] = 0;
   out_4029376836009579866[38] = 0;
   out_4029376836009579866[39] = 0;
   out_4029376836009579866[40] = 0;
   out_4029376836009579866[41] = 1;
   out_4029376836009579866[42] = 0;
   out_4029376836009579866[43] = 0;
   out_4029376836009579866[44] = 0;
   out_4029376836009579866[45] = 0;
   out_4029376836009579866[46] = 0;
   out_4029376836009579866[47] = 0;
   out_4029376836009579866[48] = 0;
   out_4029376836009579866[49] = 0;
   out_4029376836009579866[50] = 0;
   out_4029376836009579866[51] = 0;
   out_4029376836009579866[52] = 0;
   out_4029376836009579866[53] = 0;
}
void h_14(double *state, double *unused, double *out_1007516241798773682) {
   out_1007516241798773682[0] = state[6];
   out_1007516241798773682[1] = state[7];
   out_1007516241798773682[2] = state[8];
}
void H_14(double *state, double *unused, double *out_381986484032363466) {
   out_381986484032363466[0] = 0;
   out_381986484032363466[1] = 0;
   out_381986484032363466[2] = 0;
   out_381986484032363466[3] = 0;
   out_381986484032363466[4] = 0;
   out_381986484032363466[5] = 0;
   out_381986484032363466[6] = 1;
   out_381986484032363466[7] = 0;
   out_381986484032363466[8] = 0;
   out_381986484032363466[9] = 0;
   out_381986484032363466[10] = 0;
   out_381986484032363466[11] = 0;
   out_381986484032363466[12] = 0;
   out_381986484032363466[13] = 0;
   out_381986484032363466[14] = 0;
   out_381986484032363466[15] = 0;
   out_381986484032363466[16] = 0;
   out_381986484032363466[17] = 0;
   out_381986484032363466[18] = 0;
   out_381986484032363466[19] = 0;
   out_381986484032363466[20] = 0;
   out_381986484032363466[21] = 0;
   out_381986484032363466[22] = 0;
   out_381986484032363466[23] = 0;
   out_381986484032363466[24] = 0;
   out_381986484032363466[25] = 1;
   out_381986484032363466[26] = 0;
   out_381986484032363466[27] = 0;
   out_381986484032363466[28] = 0;
   out_381986484032363466[29] = 0;
   out_381986484032363466[30] = 0;
   out_381986484032363466[31] = 0;
   out_381986484032363466[32] = 0;
   out_381986484032363466[33] = 0;
   out_381986484032363466[34] = 0;
   out_381986484032363466[35] = 0;
   out_381986484032363466[36] = 0;
   out_381986484032363466[37] = 0;
   out_381986484032363466[38] = 0;
   out_381986484032363466[39] = 0;
   out_381986484032363466[40] = 0;
   out_381986484032363466[41] = 0;
   out_381986484032363466[42] = 0;
   out_381986484032363466[43] = 0;
   out_381986484032363466[44] = 1;
   out_381986484032363466[45] = 0;
   out_381986484032363466[46] = 0;
   out_381986484032363466[47] = 0;
   out_381986484032363466[48] = 0;
   out_381986484032363466[49] = 0;
   out_381986484032363466[50] = 0;
   out_381986484032363466[51] = 0;
   out_381986484032363466[52] = 0;
   out_381986484032363466[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_7764717565162135079) {
  err_fun(nom_x, delta_x, out_7764717565162135079);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4282895506392593285) {
  inv_err_fun(nom_x, true_x, out_4282895506392593285);
}
void pose_H_mod_fun(double *state, double *out_6665184817429205786) {
  H_mod_fun(state, out_6665184817429205786);
}
void pose_f_fun(double *state, double dt, double *out_4625861174451709135) {
  f_fun(state,  dt, out_4625861174451709135);
}
void pose_F_fun(double *state, double dt, double *out_2129302871082383561) {
  F_fun(state,  dt, out_2129302871082383561);
}
void pose_h_4(double *state, double *unused, double *out_6271000671033840537) {
  h_4(state, unused, out_6271000671033840537);
}
void pose_H_4(double *state, double *unused, double *out_3464774916327735762) {
  H_4(state, unused, out_3464774916327735762);
}
void pose_h_10(double *state, double *unused, double *out_1984256257290973774) {
  h_10(state, unused, out_1984256257290973774);
}
void pose_H_10(double *state, double *unused, double *out_7518137665162921243) {
  H_10(state, unused, out_7518137665162921243);
}
void pose_h_13(double *state, double *unused, double *out_6519895521724074680) {
  h_13(state, unused, out_6519895521724074680);
}
void pose_H_13(double *state, double *unused, double *out_4029376836009579866) {
  H_13(state, unused, out_4029376836009579866);
}
void pose_h_14(double *state, double *unused, double *out_1007516241798773682) {
  h_14(state, unused, out_1007516241798773682);
}
void pose_H_14(double *state, double *unused, double *out_381986484032363466) {
  H_14(state, unused, out_381986484032363466);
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
