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
void err_fun(double *nom_x, double *delta_x, double *out_6954904114830035129) {
   out_6954904114830035129[0] = delta_x[0] + nom_x[0];
   out_6954904114830035129[1] = delta_x[1] + nom_x[1];
   out_6954904114830035129[2] = delta_x[2] + nom_x[2];
   out_6954904114830035129[3] = delta_x[3] + nom_x[3];
   out_6954904114830035129[4] = delta_x[4] + nom_x[4];
   out_6954904114830035129[5] = delta_x[5] + nom_x[5];
   out_6954904114830035129[6] = delta_x[6] + nom_x[6];
   out_6954904114830035129[7] = delta_x[7] + nom_x[7];
   out_6954904114830035129[8] = delta_x[8] + nom_x[8];
   out_6954904114830035129[9] = delta_x[9] + nom_x[9];
   out_6954904114830035129[10] = delta_x[10] + nom_x[10];
   out_6954904114830035129[11] = delta_x[11] + nom_x[11];
   out_6954904114830035129[12] = delta_x[12] + nom_x[12];
   out_6954904114830035129[13] = delta_x[13] + nom_x[13];
   out_6954904114830035129[14] = delta_x[14] + nom_x[14];
   out_6954904114830035129[15] = delta_x[15] + nom_x[15];
   out_6954904114830035129[16] = delta_x[16] + nom_x[16];
   out_6954904114830035129[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_2227782925584016685) {
   out_2227782925584016685[0] = -nom_x[0] + true_x[0];
   out_2227782925584016685[1] = -nom_x[1] + true_x[1];
   out_2227782925584016685[2] = -nom_x[2] + true_x[2];
   out_2227782925584016685[3] = -nom_x[3] + true_x[3];
   out_2227782925584016685[4] = -nom_x[4] + true_x[4];
   out_2227782925584016685[5] = -nom_x[5] + true_x[5];
   out_2227782925584016685[6] = -nom_x[6] + true_x[6];
   out_2227782925584016685[7] = -nom_x[7] + true_x[7];
   out_2227782925584016685[8] = -nom_x[8] + true_x[8];
   out_2227782925584016685[9] = -nom_x[9] + true_x[9];
   out_2227782925584016685[10] = -nom_x[10] + true_x[10];
   out_2227782925584016685[11] = -nom_x[11] + true_x[11];
   out_2227782925584016685[12] = -nom_x[12] + true_x[12];
   out_2227782925584016685[13] = -nom_x[13] + true_x[13];
   out_2227782925584016685[14] = -nom_x[14] + true_x[14];
   out_2227782925584016685[15] = -nom_x[15] + true_x[15];
   out_2227782925584016685[16] = -nom_x[16] + true_x[16];
   out_2227782925584016685[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_86495766422351657) {
   out_86495766422351657[0] = 1.0;
   out_86495766422351657[1] = 0.0;
   out_86495766422351657[2] = 0.0;
   out_86495766422351657[3] = 0.0;
   out_86495766422351657[4] = 0.0;
   out_86495766422351657[5] = 0.0;
   out_86495766422351657[6] = 0.0;
   out_86495766422351657[7] = 0.0;
   out_86495766422351657[8] = 0.0;
   out_86495766422351657[9] = 0.0;
   out_86495766422351657[10] = 0.0;
   out_86495766422351657[11] = 0.0;
   out_86495766422351657[12] = 0.0;
   out_86495766422351657[13] = 0.0;
   out_86495766422351657[14] = 0.0;
   out_86495766422351657[15] = 0.0;
   out_86495766422351657[16] = 0.0;
   out_86495766422351657[17] = 0.0;
   out_86495766422351657[18] = 0.0;
   out_86495766422351657[19] = 1.0;
   out_86495766422351657[20] = 0.0;
   out_86495766422351657[21] = 0.0;
   out_86495766422351657[22] = 0.0;
   out_86495766422351657[23] = 0.0;
   out_86495766422351657[24] = 0.0;
   out_86495766422351657[25] = 0.0;
   out_86495766422351657[26] = 0.0;
   out_86495766422351657[27] = 0.0;
   out_86495766422351657[28] = 0.0;
   out_86495766422351657[29] = 0.0;
   out_86495766422351657[30] = 0.0;
   out_86495766422351657[31] = 0.0;
   out_86495766422351657[32] = 0.0;
   out_86495766422351657[33] = 0.0;
   out_86495766422351657[34] = 0.0;
   out_86495766422351657[35] = 0.0;
   out_86495766422351657[36] = 0.0;
   out_86495766422351657[37] = 0.0;
   out_86495766422351657[38] = 1.0;
   out_86495766422351657[39] = 0.0;
   out_86495766422351657[40] = 0.0;
   out_86495766422351657[41] = 0.0;
   out_86495766422351657[42] = 0.0;
   out_86495766422351657[43] = 0.0;
   out_86495766422351657[44] = 0.0;
   out_86495766422351657[45] = 0.0;
   out_86495766422351657[46] = 0.0;
   out_86495766422351657[47] = 0.0;
   out_86495766422351657[48] = 0.0;
   out_86495766422351657[49] = 0.0;
   out_86495766422351657[50] = 0.0;
   out_86495766422351657[51] = 0.0;
   out_86495766422351657[52] = 0.0;
   out_86495766422351657[53] = 0.0;
   out_86495766422351657[54] = 0.0;
   out_86495766422351657[55] = 0.0;
   out_86495766422351657[56] = 0.0;
   out_86495766422351657[57] = 1.0;
   out_86495766422351657[58] = 0.0;
   out_86495766422351657[59] = 0.0;
   out_86495766422351657[60] = 0.0;
   out_86495766422351657[61] = 0.0;
   out_86495766422351657[62] = 0.0;
   out_86495766422351657[63] = 0.0;
   out_86495766422351657[64] = 0.0;
   out_86495766422351657[65] = 0.0;
   out_86495766422351657[66] = 0.0;
   out_86495766422351657[67] = 0.0;
   out_86495766422351657[68] = 0.0;
   out_86495766422351657[69] = 0.0;
   out_86495766422351657[70] = 0.0;
   out_86495766422351657[71] = 0.0;
   out_86495766422351657[72] = 0.0;
   out_86495766422351657[73] = 0.0;
   out_86495766422351657[74] = 0.0;
   out_86495766422351657[75] = 0.0;
   out_86495766422351657[76] = 1.0;
   out_86495766422351657[77] = 0.0;
   out_86495766422351657[78] = 0.0;
   out_86495766422351657[79] = 0.0;
   out_86495766422351657[80] = 0.0;
   out_86495766422351657[81] = 0.0;
   out_86495766422351657[82] = 0.0;
   out_86495766422351657[83] = 0.0;
   out_86495766422351657[84] = 0.0;
   out_86495766422351657[85] = 0.0;
   out_86495766422351657[86] = 0.0;
   out_86495766422351657[87] = 0.0;
   out_86495766422351657[88] = 0.0;
   out_86495766422351657[89] = 0.0;
   out_86495766422351657[90] = 0.0;
   out_86495766422351657[91] = 0.0;
   out_86495766422351657[92] = 0.0;
   out_86495766422351657[93] = 0.0;
   out_86495766422351657[94] = 0.0;
   out_86495766422351657[95] = 1.0;
   out_86495766422351657[96] = 0.0;
   out_86495766422351657[97] = 0.0;
   out_86495766422351657[98] = 0.0;
   out_86495766422351657[99] = 0.0;
   out_86495766422351657[100] = 0.0;
   out_86495766422351657[101] = 0.0;
   out_86495766422351657[102] = 0.0;
   out_86495766422351657[103] = 0.0;
   out_86495766422351657[104] = 0.0;
   out_86495766422351657[105] = 0.0;
   out_86495766422351657[106] = 0.0;
   out_86495766422351657[107] = 0.0;
   out_86495766422351657[108] = 0.0;
   out_86495766422351657[109] = 0.0;
   out_86495766422351657[110] = 0.0;
   out_86495766422351657[111] = 0.0;
   out_86495766422351657[112] = 0.0;
   out_86495766422351657[113] = 0.0;
   out_86495766422351657[114] = 1.0;
   out_86495766422351657[115] = 0.0;
   out_86495766422351657[116] = 0.0;
   out_86495766422351657[117] = 0.0;
   out_86495766422351657[118] = 0.0;
   out_86495766422351657[119] = 0.0;
   out_86495766422351657[120] = 0.0;
   out_86495766422351657[121] = 0.0;
   out_86495766422351657[122] = 0.0;
   out_86495766422351657[123] = 0.0;
   out_86495766422351657[124] = 0.0;
   out_86495766422351657[125] = 0.0;
   out_86495766422351657[126] = 0.0;
   out_86495766422351657[127] = 0.0;
   out_86495766422351657[128] = 0.0;
   out_86495766422351657[129] = 0.0;
   out_86495766422351657[130] = 0.0;
   out_86495766422351657[131] = 0.0;
   out_86495766422351657[132] = 0.0;
   out_86495766422351657[133] = 1.0;
   out_86495766422351657[134] = 0.0;
   out_86495766422351657[135] = 0.0;
   out_86495766422351657[136] = 0.0;
   out_86495766422351657[137] = 0.0;
   out_86495766422351657[138] = 0.0;
   out_86495766422351657[139] = 0.0;
   out_86495766422351657[140] = 0.0;
   out_86495766422351657[141] = 0.0;
   out_86495766422351657[142] = 0.0;
   out_86495766422351657[143] = 0.0;
   out_86495766422351657[144] = 0.0;
   out_86495766422351657[145] = 0.0;
   out_86495766422351657[146] = 0.0;
   out_86495766422351657[147] = 0.0;
   out_86495766422351657[148] = 0.0;
   out_86495766422351657[149] = 0.0;
   out_86495766422351657[150] = 0.0;
   out_86495766422351657[151] = 0.0;
   out_86495766422351657[152] = 1.0;
   out_86495766422351657[153] = 0.0;
   out_86495766422351657[154] = 0.0;
   out_86495766422351657[155] = 0.0;
   out_86495766422351657[156] = 0.0;
   out_86495766422351657[157] = 0.0;
   out_86495766422351657[158] = 0.0;
   out_86495766422351657[159] = 0.0;
   out_86495766422351657[160] = 0.0;
   out_86495766422351657[161] = 0.0;
   out_86495766422351657[162] = 0.0;
   out_86495766422351657[163] = 0.0;
   out_86495766422351657[164] = 0.0;
   out_86495766422351657[165] = 0.0;
   out_86495766422351657[166] = 0.0;
   out_86495766422351657[167] = 0.0;
   out_86495766422351657[168] = 0.0;
   out_86495766422351657[169] = 0.0;
   out_86495766422351657[170] = 0.0;
   out_86495766422351657[171] = 1.0;
   out_86495766422351657[172] = 0.0;
   out_86495766422351657[173] = 0.0;
   out_86495766422351657[174] = 0.0;
   out_86495766422351657[175] = 0.0;
   out_86495766422351657[176] = 0.0;
   out_86495766422351657[177] = 0.0;
   out_86495766422351657[178] = 0.0;
   out_86495766422351657[179] = 0.0;
   out_86495766422351657[180] = 0.0;
   out_86495766422351657[181] = 0.0;
   out_86495766422351657[182] = 0.0;
   out_86495766422351657[183] = 0.0;
   out_86495766422351657[184] = 0.0;
   out_86495766422351657[185] = 0.0;
   out_86495766422351657[186] = 0.0;
   out_86495766422351657[187] = 0.0;
   out_86495766422351657[188] = 0.0;
   out_86495766422351657[189] = 0.0;
   out_86495766422351657[190] = 1.0;
   out_86495766422351657[191] = 0.0;
   out_86495766422351657[192] = 0.0;
   out_86495766422351657[193] = 0.0;
   out_86495766422351657[194] = 0.0;
   out_86495766422351657[195] = 0.0;
   out_86495766422351657[196] = 0.0;
   out_86495766422351657[197] = 0.0;
   out_86495766422351657[198] = 0.0;
   out_86495766422351657[199] = 0.0;
   out_86495766422351657[200] = 0.0;
   out_86495766422351657[201] = 0.0;
   out_86495766422351657[202] = 0.0;
   out_86495766422351657[203] = 0.0;
   out_86495766422351657[204] = 0.0;
   out_86495766422351657[205] = 0.0;
   out_86495766422351657[206] = 0.0;
   out_86495766422351657[207] = 0.0;
   out_86495766422351657[208] = 0.0;
   out_86495766422351657[209] = 1.0;
   out_86495766422351657[210] = 0.0;
   out_86495766422351657[211] = 0.0;
   out_86495766422351657[212] = 0.0;
   out_86495766422351657[213] = 0.0;
   out_86495766422351657[214] = 0.0;
   out_86495766422351657[215] = 0.0;
   out_86495766422351657[216] = 0.0;
   out_86495766422351657[217] = 0.0;
   out_86495766422351657[218] = 0.0;
   out_86495766422351657[219] = 0.0;
   out_86495766422351657[220] = 0.0;
   out_86495766422351657[221] = 0.0;
   out_86495766422351657[222] = 0.0;
   out_86495766422351657[223] = 0.0;
   out_86495766422351657[224] = 0.0;
   out_86495766422351657[225] = 0.0;
   out_86495766422351657[226] = 0.0;
   out_86495766422351657[227] = 0.0;
   out_86495766422351657[228] = 1.0;
   out_86495766422351657[229] = 0.0;
   out_86495766422351657[230] = 0.0;
   out_86495766422351657[231] = 0.0;
   out_86495766422351657[232] = 0.0;
   out_86495766422351657[233] = 0.0;
   out_86495766422351657[234] = 0.0;
   out_86495766422351657[235] = 0.0;
   out_86495766422351657[236] = 0.0;
   out_86495766422351657[237] = 0.0;
   out_86495766422351657[238] = 0.0;
   out_86495766422351657[239] = 0.0;
   out_86495766422351657[240] = 0.0;
   out_86495766422351657[241] = 0.0;
   out_86495766422351657[242] = 0.0;
   out_86495766422351657[243] = 0.0;
   out_86495766422351657[244] = 0.0;
   out_86495766422351657[245] = 0.0;
   out_86495766422351657[246] = 0.0;
   out_86495766422351657[247] = 1.0;
   out_86495766422351657[248] = 0.0;
   out_86495766422351657[249] = 0.0;
   out_86495766422351657[250] = 0.0;
   out_86495766422351657[251] = 0.0;
   out_86495766422351657[252] = 0.0;
   out_86495766422351657[253] = 0.0;
   out_86495766422351657[254] = 0.0;
   out_86495766422351657[255] = 0.0;
   out_86495766422351657[256] = 0.0;
   out_86495766422351657[257] = 0.0;
   out_86495766422351657[258] = 0.0;
   out_86495766422351657[259] = 0.0;
   out_86495766422351657[260] = 0.0;
   out_86495766422351657[261] = 0.0;
   out_86495766422351657[262] = 0.0;
   out_86495766422351657[263] = 0.0;
   out_86495766422351657[264] = 0.0;
   out_86495766422351657[265] = 0.0;
   out_86495766422351657[266] = 1.0;
   out_86495766422351657[267] = 0.0;
   out_86495766422351657[268] = 0.0;
   out_86495766422351657[269] = 0.0;
   out_86495766422351657[270] = 0.0;
   out_86495766422351657[271] = 0.0;
   out_86495766422351657[272] = 0.0;
   out_86495766422351657[273] = 0.0;
   out_86495766422351657[274] = 0.0;
   out_86495766422351657[275] = 0.0;
   out_86495766422351657[276] = 0.0;
   out_86495766422351657[277] = 0.0;
   out_86495766422351657[278] = 0.0;
   out_86495766422351657[279] = 0.0;
   out_86495766422351657[280] = 0.0;
   out_86495766422351657[281] = 0.0;
   out_86495766422351657[282] = 0.0;
   out_86495766422351657[283] = 0.0;
   out_86495766422351657[284] = 0.0;
   out_86495766422351657[285] = 1.0;
   out_86495766422351657[286] = 0.0;
   out_86495766422351657[287] = 0.0;
   out_86495766422351657[288] = 0.0;
   out_86495766422351657[289] = 0.0;
   out_86495766422351657[290] = 0.0;
   out_86495766422351657[291] = 0.0;
   out_86495766422351657[292] = 0.0;
   out_86495766422351657[293] = 0.0;
   out_86495766422351657[294] = 0.0;
   out_86495766422351657[295] = 0.0;
   out_86495766422351657[296] = 0.0;
   out_86495766422351657[297] = 0.0;
   out_86495766422351657[298] = 0.0;
   out_86495766422351657[299] = 0.0;
   out_86495766422351657[300] = 0.0;
   out_86495766422351657[301] = 0.0;
   out_86495766422351657[302] = 0.0;
   out_86495766422351657[303] = 0.0;
   out_86495766422351657[304] = 1.0;
   out_86495766422351657[305] = 0.0;
   out_86495766422351657[306] = 0.0;
   out_86495766422351657[307] = 0.0;
   out_86495766422351657[308] = 0.0;
   out_86495766422351657[309] = 0.0;
   out_86495766422351657[310] = 0.0;
   out_86495766422351657[311] = 0.0;
   out_86495766422351657[312] = 0.0;
   out_86495766422351657[313] = 0.0;
   out_86495766422351657[314] = 0.0;
   out_86495766422351657[315] = 0.0;
   out_86495766422351657[316] = 0.0;
   out_86495766422351657[317] = 0.0;
   out_86495766422351657[318] = 0.0;
   out_86495766422351657[319] = 0.0;
   out_86495766422351657[320] = 0.0;
   out_86495766422351657[321] = 0.0;
   out_86495766422351657[322] = 0.0;
   out_86495766422351657[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_5195381808907291934) {
   out_5195381808907291934[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_5195381808907291934[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_5195381808907291934[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_5195381808907291934[3] = dt*state[12] + state[3];
   out_5195381808907291934[4] = dt*state[13] + state[4];
   out_5195381808907291934[5] = dt*state[14] + state[5];
   out_5195381808907291934[6] = state[6];
   out_5195381808907291934[7] = state[7];
   out_5195381808907291934[8] = state[8];
   out_5195381808907291934[9] = state[9];
   out_5195381808907291934[10] = state[10];
   out_5195381808907291934[11] = state[11];
   out_5195381808907291934[12] = state[12];
   out_5195381808907291934[13] = state[13];
   out_5195381808907291934[14] = state[14];
   out_5195381808907291934[15] = state[15];
   out_5195381808907291934[16] = state[16];
   out_5195381808907291934[17] = state[17];
}
void F_fun(double *state, double dt, double *out_1474666712923458311) {
   out_1474666712923458311[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1474666712923458311[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1474666712923458311[2] = 0;
   out_1474666712923458311[3] = 0;
   out_1474666712923458311[4] = 0;
   out_1474666712923458311[5] = 0;
   out_1474666712923458311[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1474666712923458311[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1474666712923458311[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1474666712923458311[9] = 0;
   out_1474666712923458311[10] = 0;
   out_1474666712923458311[11] = 0;
   out_1474666712923458311[12] = 0;
   out_1474666712923458311[13] = 0;
   out_1474666712923458311[14] = 0;
   out_1474666712923458311[15] = 0;
   out_1474666712923458311[16] = 0;
   out_1474666712923458311[17] = 0;
   out_1474666712923458311[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1474666712923458311[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1474666712923458311[20] = 0;
   out_1474666712923458311[21] = 0;
   out_1474666712923458311[22] = 0;
   out_1474666712923458311[23] = 0;
   out_1474666712923458311[24] = 0;
   out_1474666712923458311[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1474666712923458311[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1474666712923458311[27] = 0;
   out_1474666712923458311[28] = 0;
   out_1474666712923458311[29] = 0;
   out_1474666712923458311[30] = 0;
   out_1474666712923458311[31] = 0;
   out_1474666712923458311[32] = 0;
   out_1474666712923458311[33] = 0;
   out_1474666712923458311[34] = 0;
   out_1474666712923458311[35] = 0;
   out_1474666712923458311[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1474666712923458311[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1474666712923458311[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1474666712923458311[39] = 0;
   out_1474666712923458311[40] = 0;
   out_1474666712923458311[41] = 0;
   out_1474666712923458311[42] = 0;
   out_1474666712923458311[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1474666712923458311[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1474666712923458311[45] = 0;
   out_1474666712923458311[46] = 0;
   out_1474666712923458311[47] = 0;
   out_1474666712923458311[48] = 0;
   out_1474666712923458311[49] = 0;
   out_1474666712923458311[50] = 0;
   out_1474666712923458311[51] = 0;
   out_1474666712923458311[52] = 0;
   out_1474666712923458311[53] = 0;
   out_1474666712923458311[54] = 0;
   out_1474666712923458311[55] = 0;
   out_1474666712923458311[56] = 0;
   out_1474666712923458311[57] = 1;
   out_1474666712923458311[58] = 0;
   out_1474666712923458311[59] = 0;
   out_1474666712923458311[60] = 0;
   out_1474666712923458311[61] = 0;
   out_1474666712923458311[62] = 0;
   out_1474666712923458311[63] = 0;
   out_1474666712923458311[64] = 0;
   out_1474666712923458311[65] = 0;
   out_1474666712923458311[66] = dt;
   out_1474666712923458311[67] = 0;
   out_1474666712923458311[68] = 0;
   out_1474666712923458311[69] = 0;
   out_1474666712923458311[70] = 0;
   out_1474666712923458311[71] = 0;
   out_1474666712923458311[72] = 0;
   out_1474666712923458311[73] = 0;
   out_1474666712923458311[74] = 0;
   out_1474666712923458311[75] = 0;
   out_1474666712923458311[76] = 1;
   out_1474666712923458311[77] = 0;
   out_1474666712923458311[78] = 0;
   out_1474666712923458311[79] = 0;
   out_1474666712923458311[80] = 0;
   out_1474666712923458311[81] = 0;
   out_1474666712923458311[82] = 0;
   out_1474666712923458311[83] = 0;
   out_1474666712923458311[84] = 0;
   out_1474666712923458311[85] = dt;
   out_1474666712923458311[86] = 0;
   out_1474666712923458311[87] = 0;
   out_1474666712923458311[88] = 0;
   out_1474666712923458311[89] = 0;
   out_1474666712923458311[90] = 0;
   out_1474666712923458311[91] = 0;
   out_1474666712923458311[92] = 0;
   out_1474666712923458311[93] = 0;
   out_1474666712923458311[94] = 0;
   out_1474666712923458311[95] = 1;
   out_1474666712923458311[96] = 0;
   out_1474666712923458311[97] = 0;
   out_1474666712923458311[98] = 0;
   out_1474666712923458311[99] = 0;
   out_1474666712923458311[100] = 0;
   out_1474666712923458311[101] = 0;
   out_1474666712923458311[102] = 0;
   out_1474666712923458311[103] = 0;
   out_1474666712923458311[104] = dt;
   out_1474666712923458311[105] = 0;
   out_1474666712923458311[106] = 0;
   out_1474666712923458311[107] = 0;
   out_1474666712923458311[108] = 0;
   out_1474666712923458311[109] = 0;
   out_1474666712923458311[110] = 0;
   out_1474666712923458311[111] = 0;
   out_1474666712923458311[112] = 0;
   out_1474666712923458311[113] = 0;
   out_1474666712923458311[114] = 1;
   out_1474666712923458311[115] = 0;
   out_1474666712923458311[116] = 0;
   out_1474666712923458311[117] = 0;
   out_1474666712923458311[118] = 0;
   out_1474666712923458311[119] = 0;
   out_1474666712923458311[120] = 0;
   out_1474666712923458311[121] = 0;
   out_1474666712923458311[122] = 0;
   out_1474666712923458311[123] = 0;
   out_1474666712923458311[124] = 0;
   out_1474666712923458311[125] = 0;
   out_1474666712923458311[126] = 0;
   out_1474666712923458311[127] = 0;
   out_1474666712923458311[128] = 0;
   out_1474666712923458311[129] = 0;
   out_1474666712923458311[130] = 0;
   out_1474666712923458311[131] = 0;
   out_1474666712923458311[132] = 0;
   out_1474666712923458311[133] = 1;
   out_1474666712923458311[134] = 0;
   out_1474666712923458311[135] = 0;
   out_1474666712923458311[136] = 0;
   out_1474666712923458311[137] = 0;
   out_1474666712923458311[138] = 0;
   out_1474666712923458311[139] = 0;
   out_1474666712923458311[140] = 0;
   out_1474666712923458311[141] = 0;
   out_1474666712923458311[142] = 0;
   out_1474666712923458311[143] = 0;
   out_1474666712923458311[144] = 0;
   out_1474666712923458311[145] = 0;
   out_1474666712923458311[146] = 0;
   out_1474666712923458311[147] = 0;
   out_1474666712923458311[148] = 0;
   out_1474666712923458311[149] = 0;
   out_1474666712923458311[150] = 0;
   out_1474666712923458311[151] = 0;
   out_1474666712923458311[152] = 1;
   out_1474666712923458311[153] = 0;
   out_1474666712923458311[154] = 0;
   out_1474666712923458311[155] = 0;
   out_1474666712923458311[156] = 0;
   out_1474666712923458311[157] = 0;
   out_1474666712923458311[158] = 0;
   out_1474666712923458311[159] = 0;
   out_1474666712923458311[160] = 0;
   out_1474666712923458311[161] = 0;
   out_1474666712923458311[162] = 0;
   out_1474666712923458311[163] = 0;
   out_1474666712923458311[164] = 0;
   out_1474666712923458311[165] = 0;
   out_1474666712923458311[166] = 0;
   out_1474666712923458311[167] = 0;
   out_1474666712923458311[168] = 0;
   out_1474666712923458311[169] = 0;
   out_1474666712923458311[170] = 0;
   out_1474666712923458311[171] = 1;
   out_1474666712923458311[172] = 0;
   out_1474666712923458311[173] = 0;
   out_1474666712923458311[174] = 0;
   out_1474666712923458311[175] = 0;
   out_1474666712923458311[176] = 0;
   out_1474666712923458311[177] = 0;
   out_1474666712923458311[178] = 0;
   out_1474666712923458311[179] = 0;
   out_1474666712923458311[180] = 0;
   out_1474666712923458311[181] = 0;
   out_1474666712923458311[182] = 0;
   out_1474666712923458311[183] = 0;
   out_1474666712923458311[184] = 0;
   out_1474666712923458311[185] = 0;
   out_1474666712923458311[186] = 0;
   out_1474666712923458311[187] = 0;
   out_1474666712923458311[188] = 0;
   out_1474666712923458311[189] = 0;
   out_1474666712923458311[190] = 1;
   out_1474666712923458311[191] = 0;
   out_1474666712923458311[192] = 0;
   out_1474666712923458311[193] = 0;
   out_1474666712923458311[194] = 0;
   out_1474666712923458311[195] = 0;
   out_1474666712923458311[196] = 0;
   out_1474666712923458311[197] = 0;
   out_1474666712923458311[198] = 0;
   out_1474666712923458311[199] = 0;
   out_1474666712923458311[200] = 0;
   out_1474666712923458311[201] = 0;
   out_1474666712923458311[202] = 0;
   out_1474666712923458311[203] = 0;
   out_1474666712923458311[204] = 0;
   out_1474666712923458311[205] = 0;
   out_1474666712923458311[206] = 0;
   out_1474666712923458311[207] = 0;
   out_1474666712923458311[208] = 0;
   out_1474666712923458311[209] = 1;
   out_1474666712923458311[210] = 0;
   out_1474666712923458311[211] = 0;
   out_1474666712923458311[212] = 0;
   out_1474666712923458311[213] = 0;
   out_1474666712923458311[214] = 0;
   out_1474666712923458311[215] = 0;
   out_1474666712923458311[216] = 0;
   out_1474666712923458311[217] = 0;
   out_1474666712923458311[218] = 0;
   out_1474666712923458311[219] = 0;
   out_1474666712923458311[220] = 0;
   out_1474666712923458311[221] = 0;
   out_1474666712923458311[222] = 0;
   out_1474666712923458311[223] = 0;
   out_1474666712923458311[224] = 0;
   out_1474666712923458311[225] = 0;
   out_1474666712923458311[226] = 0;
   out_1474666712923458311[227] = 0;
   out_1474666712923458311[228] = 1;
   out_1474666712923458311[229] = 0;
   out_1474666712923458311[230] = 0;
   out_1474666712923458311[231] = 0;
   out_1474666712923458311[232] = 0;
   out_1474666712923458311[233] = 0;
   out_1474666712923458311[234] = 0;
   out_1474666712923458311[235] = 0;
   out_1474666712923458311[236] = 0;
   out_1474666712923458311[237] = 0;
   out_1474666712923458311[238] = 0;
   out_1474666712923458311[239] = 0;
   out_1474666712923458311[240] = 0;
   out_1474666712923458311[241] = 0;
   out_1474666712923458311[242] = 0;
   out_1474666712923458311[243] = 0;
   out_1474666712923458311[244] = 0;
   out_1474666712923458311[245] = 0;
   out_1474666712923458311[246] = 0;
   out_1474666712923458311[247] = 1;
   out_1474666712923458311[248] = 0;
   out_1474666712923458311[249] = 0;
   out_1474666712923458311[250] = 0;
   out_1474666712923458311[251] = 0;
   out_1474666712923458311[252] = 0;
   out_1474666712923458311[253] = 0;
   out_1474666712923458311[254] = 0;
   out_1474666712923458311[255] = 0;
   out_1474666712923458311[256] = 0;
   out_1474666712923458311[257] = 0;
   out_1474666712923458311[258] = 0;
   out_1474666712923458311[259] = 0;
   out_1474666712923458311[260] = 0;
   out_1474666712923458311[261] = 0;
   out_1474666712923458311[262] = 0;
   out_1474666712923458311[263] = 0;
   out_1474666712923458311[264] = 0;
   out_1474666712923458311[265] = 0;
   out_1474666712923458311[266] = 1;
   out_1474666712923458311[267] = 0;
   out_1474666712923458311[268] = 0;
   out_1474666712923458311[269] = 0;
   out_1474666712923458311[270] = 0;
   out_1474666712923458311[271] = 0;
   out_1474666712923458311[272] = 0;
   out_1474666712923458311[273] = 0;
   out_1474666712923458311[274] = 0;
   out_1474666712923458311[275] = 0;
   out_1474666712923458311[276] = 0;
   out_1474666712923458311[277] = 0;
   out_1474666712923458311[278] = 0;
   out_1474666712923458311[279] = 0;
   out_1474666712923458311[280] = 0;
   out_1474666712923458311[281] = 0;
   out_1474666712923458311[282] = 0;
   out_1474666712923458311[283] = 0;
   out_1474666712923458311[284] = 0;
   out_1474666712923458311[285] = 1;
   out_1474666712923458311[286] = 0;
   out_1474666712923458311[287] = 0;
   out_1474666712923458311[288] = 0;
   out_1474666712923458311[289] = 0;
   out_1474666712923458311[290] = 0;
   out_1474666712923458311[291] = 0;
   out_1474666712923458311[292] = 0;
   out_1474666712923458311[293] = 0;
   out_1474666712923458311[294] = 0;
   out_1474666712923458311[295] = 0;
   out_1474666712923458311[296] = 0;
   out_1474666712923458311[297] = 0;
   out_1474666712923458311[298] = 0;
   out_1474666712923458311[299] = 0;
   out_1474666712923458311[300] = 0;
   out_1474666712923458311[301] = 0;
   out_1474666712923458311[302] = 0;
   out_1474666712923458311[303] = 0;
   out_1474666712923458311[304] = 1;
   out_1474666712923458311[305] = 0;
   out_1474666712923458311[306] = 0;
   out_1474666712923458311[307] = 0;
   out_1474666712923458311[308] = 0;
   out_1474666712923458311[309] = 0;
   out_1474666712923458311[310] = 0;
   out_1474666712923458311[311] = 0;
   out_1474666712923458311[312] = 0;
   out_1474666712923458311[313] = 0;
   out_1474666712923458311[314] = 0;
   out_1474666712923458311[315] = 0;
   out_1474666712923458311[316] = 0;
   out_1474666712923458311[317] = 0;
   out_1474666712923458311[318] = 0;
   out_1474666712923458311[319] = 0;
   out_1474666712923458311[320] = 0;
   out_1474666712923458311[321] = 0;
   out_1474666712923458311[322] = 0;
   out_1474666712923458311[323] = 1;
}
void h_4(double *state, double *unused, double *out_5216510913955891449) {
   out_5216510913955891449[0] = state[6] + state[9];
   out_5216510913955891449[1] = state[7] + state[10];
   out_5216510913955891449[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_4426334615520972667) {
   out_4426334615520972667[0] = 0;
   out_4426334615520972667[1] = 0;
   out_4426334615520972667[2] = 0;
   out_4426334615520972667[3] = 0;
   out_4426334615520972667[4] = 0;
   out_4426334615520972667[5] = 0;
   out_4426334615520972667[6] = 1;
   out_4426334615520972667[7] = 0;
   out_4426334615520972667[8] = 0;
   out_4426334615520972667[9] = 1;
   out_4426334615520972667[10] = 0;
   out_4426334615520972667[11] = 0;
   out_4426334615520972667[12] = 0;
   out_4426334615520972667[13] = 0;
   out_4426334615520972667[14] = 0;
   out_4426334615520972667[15] = 0;
   out_4426334615520972667[16] = 0;
   out_4426334615520972667[17] = 0;
   out_4426334615520972667[18] = 0;
   out_4426334615520972667[19] = 0;
   out_4426334615520972667[20] = 0;
   out_4426334615520972667[21] = 0;
   out_4426334615520972667[22] = 0;
   out_4426334615520972667[23] = 0;
   out_4426334615520972667[24] = 0;
   out_4426334615520972667[25] = 1;
   out_4426334615520972667[26] = 0;
   out_4426334615520972667[27] = 0;
   out_4426334615520972667[28] = 1;
   out_4426334615520972667[29] = 0;
   out_4426334615520972667[30] = 0;
   out_4426334615520972667[31] = 0;
   out_4426334615520972667[32] = 0;
   out_4426334615520972667[33] = 0;
   out_4426334615520972667[34] = 0;
   out_4426334615520972667[35] = 0;
   out_4426334615520972667[36] = 0;
   out_4426334615520972667[37] = 0;
   out_4426334615520972667[38] = 0;
   out_4426334615520972667[39] = 0;
   out_4426334615520972667[40] = 0;
   out_4426334615520972667[41] = 0;
   out_4426334615520972667[42] = 0;
   out_4426334615520972667[43] = 0;
   out_4426334615520972667[44] = 1;
   out_4426334615520972667[45] = 0;
   out_4426334615520972667[46] = 0;
   out_4426334615520972667[47] = 1;
   out_4426334615520972667[48] = 0;
   out_4426334615520972667[49] = 0;
   out_4426334615520972667[50] = 0;
   out_4426334615520972667[51] = 0;
   out_4426334615520972667[52] = 0;
   out_4426334615520972667[53] = 0;
}
void h_10(double *state, double *unused, double *out_1764353264245769108) {
   out_1764353264245769108[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_1764353264245769108[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_1764353264245769108[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_7002023485500109085) {
   out_7002023485500109085[0] = 0;
   out_7002023485500109085[1] = 9.8100000000000005*cos(state[1]);
   out_7002023485500109085[2] = 0;
   out_7002023485500109085[3] = 0;
   out_7002023485500109085[4] = -state[8];
   out_7002023485500109085[5] = state[7];
   out_7002023485500109085[6] = 0;
   out_7002023485500109085[7] = state[5];
   out_7002023485500109085[8] = -state[4];
   out_7002023485500109085[9] = 0;
   out_7002023485500109085[10] = 0;
   out_7002023485500109085[11] = 0;
   out_7002023485500109085[12] = 1;
   out_7002023485500109085[13] = 0;
   out_7002023485500109085[14] = 0;
   out_7002023485500109085[15] = 1;
   out_7002023485500109085[16] = 0;
   out_7002023485500109085[17] = 0;
   out_7002023485500109085[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_7002023485500109085[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_7002023485500109085[20] = 0;
   out_7002023485500109085[21] = state[8];
   out_7002023485500109085[22] = 0;
   out_7002023485500109085[23] = -state[6];
   out_7002023485500109085[24] = -state[5];
   out_7002023485500109085[25] = 0;
   out_7002023485500109085[26] = state[3];
   out_7002023485500109085[27] = 0;
   out_7002023485500109085[28] = 0;
   out_7002023485500109085[29] = 0;
   out_7002023485500109085[30] = 0;
   out_7002023485500109085[31] = 1;
   out_7002023485500109085[32] = 0;
   out_7002023485500109085[33] = 0;
   out_7002023485500109085[34] = 1;
   out_7002023485500109085[35] = 0;
   out_7002023485500109085[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_7002023485500109085[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_7002023485500109085[38] = 0;
   out_7002023485500109085[39] = -state[7];
   out_7002023485500109085[40] = state[6];
   out_7002023485500109085[41] = 0;
   out_7002023485500109085[42] = state[4];
   out_7002023485500109085[43] = -state[3];
   out_7002023485500109085[44] = 0;
   out_7002023485500109085[45] = 0;
   out_7002023485500109085[46] = 0;
   out_7002023485500109085[47] = 0;
   out_7002023485500109085[48] = 0;
   out_7002023485500109085[49] = 0;
   out_7002023485500109085[50] = 1;
   out_7002023485500109085[51] = 0;
   out_7002023485500109085[52] = 0;
   out_7002023485500109085[53] = 1;
}
void h_13(double *state, double *unused, double *out_6981694680616002641) {
   out_6981694680616002641[0] = state[3];
   out_6981694680616002641[1] = state[4];
   out_6981694680616002641[2] = state[5];
}
void H_13(double *state, double *unused, double *out_6409778249871878020) {
   out_6409778249871878020[0] = 0;
   out_6409778249871878020[1] = 0;
   out_6409778249871878020[2] = 0;
   out_6409778249871878020[3] = 1;
   out_6409778249871878020[4] = 0;
   out_6409778249871878020[5] = 0;
   out_6409778249871878020[6] = 0;
   out_6409778249871878020[7] = 0;
   out_6409778249871878020[8] = 0;
   out_6409778249871878020[9] = 0;
   out_6409778249871878020[10] = 0;
   out_6409778249871878020[11] = 0;
   out_6409778249871878020[12] = 0;
   out_6409778249871878020[13] = 0;
   out_6409778249871878020[14] = 0;
   out_6409778249871878020[15] = 0;
   out_6409778249871878020[16] = 0;
   out_6409778249871878020[17] = 0;
   out_6409778249871878020[18] = 0;
   out_6409778249871878020[19] = 0;
   out_6409778249871878020[20] = 0;
   out_6409778249871878020[21] = 0;
   out_6409778249871878020[22] = 1;
   out_6409778249871878020[23] = 0;
   out_6409778249871878020[24] = 0;
   out_6409778249871878020[25] = 0;
   out_6409778249871878020[26] = 0;
   out_6409778249871878020[27] = 0;
   out_6409778249871878020[28] = 0;
   out_6409778249871878020[29] = 0;
   out_6409778249871878020[30] = 0;
   out_6409778249871878020[31] = 0;
   out_6409778249871878020[32] = 0;
   out_6409778249871878020[33] = 0;
   out_6409778249871878020[34] = 0;
   out_6409778249871878020[35] = 0;
   out_6409778249871878020[36] = 0;
   out_6409778249871878020[37] = 0;
   out_6409778249871878020[38] = 0;
   out_6409778249871878020[39] = 0;
   out_6409778249871878020[40] = 0;
   out_6409778249871878020[41] = 1;
   out_6409778249871878020[42] = 0;
   out_6409778249871878020[43] = 0;
   out_6409778249871878020[44] = 0;
   out_6409778249871878020[45] = 0;
   out_6409778249871878020[46] = 0;
   out_6409778249871878020[47] = 0;
   out_6409778249871878020[48] = 0;
   out_6409778249871878020[49] = 0;
   out_6409778249871878020[50] = 0;
   out_6409778249871878020[51] = 0;
   out_6409778249871878020[52] = 0;
   out_6409778249871878020[53] = 0;
}
void h_14(double *state, double *unused, double *out_6342405051160402732) {
   out_6342405051160402732[0] = state[6];
   out_6342405051160402732[1] = state[7];
   out_6342405051160402732[2] = state[8];
}
void H_14(double *state, double *unused, double *out_8389575471860457196) {
   out_8389575471860457196[0] = 0;
   out_8389575471860457196[1] = 0;
   out_8389575471860457196[2] = 0;
   out_8389575471860457196[3] = 0;
   out_8389575471860457196[4] = 0;
   out_8389575471860457196[5] = 0;
   out_8389575471860457196[6] = 1;
   out_8389575471860457196[7] = 0;
   out_8389575471860457196[8] = 0;
   out_8389575471860457196[9] = 0;
   out_8389575471860457196[10] = 0;
   out_8389575471860457196[11] = 0;
   out_8389575471860457196[12] = 0;
   out_8389575471860457196[13] = 0;
   out_8389575471860457196[14] = 0;
   out_8389575471860457196[15] = 0;
   out_8389575471860457196[16] = 0;
   out_8389575471860457196[17] = 0;
   out_8389575471860457196[18] = 0;
   out_8389575471860457196[19] = 0;
   out_8389575471860457196[20] = 0;
   out_8389575471860457196[21] = 0;
   out_8389575471860457196[22] = 0;
   out_8389575471860457196[23] = 0;
   out_8389575471860457196[24] = 0;
   out_8389575471860457196[25] = 1;
   out_8389575471860457196[26] = 0;
   out_8389575471860457196[27] = 0;
   out_8389575471860457196[28] = 0;
   out_8389575471860457196[29] = 0;
   out_8389575471860457196[30] = 0;
   out_8389575471860457196[31] = 0;
   out_8389575471860457196[32] = 0;
   out_8389575471860457196[33] = 0;
   out_8389575471860457196[34] = 0;
   out_8389575471860457196[35] = 0;
   out_8389575471860457196[36] = 0;
   out_8389575471860457196[37] = 0;
   out_8389575471860457196[38] = 0;
   out_8389575471860457196[39] = 0;
   out_8389575471860457196[40] = 0;
   out_8389575471860457196[41] = 0;
   out_8389575471860457196[42] = 0;
   out_8389575471860457196[43] = 0;
   out_8389575471860457196[44] = 1;
   out_8389575471860457196[45] = 0;
   out_8389575471860457196[46] = 0;
   out_8389575471860457196[47] = 0;
   out_8389575471860457196[48] = 0;
   out_8389575471860457196[49] = 0;
   out_8389575471860457196[50] = 0;
   out_8389575471860457196[51] = 0;
   out_8389575471860457196[52] = 0;
   out_8389575471860457196[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_6954904114830035129) {
  err_fun(nom_x, delta_x, out_6954904114830035129);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2227782925584016685) {
  inv_err_fun(nom_x, true_x, out_2227782925584016685);
}
void pose_H_mod_fun(double *state, double *out_86495766422351657) {
  H_mod_fun(state, out_86495766422351657);
}
void pose_f_fun(double *state, double dt, double *out_5195381808907291934) {
  f_fun(state,  dt, out_5195381808907291934);
}
void pose_F_fun(double *state, double dt, double *out_1474666712923458311) {
  F_fun(state,  dt, out_1474666712923458311);
}
void pose_h_4(double *state, double *unused, double *out_5216510913955891449) {
  h_4(state, unused, out_5216510913955891449);
}
void pose_H_4(double *state, double *unused, double *out_4426334615520972667) {
  H_4(state, unused, out_4426334615520972667);
}
void pose_h_10(double *state, double *unused, double *out_1764353264245769108) {
  h_10(state, unused, out_1764353264245769108);
}
void pose_H_10(double *state, double *unused, double *out_7002023485500109085) {
  H_10(state, unused, out_7002023485500109085);
}
void pose_h_13(double *state, double *unused, double *out_6981694680616002641) {
  h_13(state, unused, out_6981694680616002641);
}
void pose_H_13(double *state, double *unused, double *out_6409778249871878020) {
  H_13(state, unused, out_6409778249871878020);
}
void pose_h_14(double *state, double *unused, double *out_6342405051160402732) {
  h_14(state, unused, out_6342405051160402732);
}
void pose_H_14(double *state, double *unused, double *out_8389575471860457196) {
  H_14(state, unused, out_8389575471860457196);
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
