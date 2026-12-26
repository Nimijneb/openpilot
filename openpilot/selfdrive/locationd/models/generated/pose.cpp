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
void err_fun(double *nom_x, double *delta_x, double *out_5953672846794134947) {
   out_5953672846794134947[0] = delta_x[0] + nom_x[0];
   out_5953672846794134947[1] = delta_x[1] + nom_x[1];
   out_5953672846794134947[2] = delta_x[2] + nom_x[2];
   out_5953672846794134947[3] = delta_x[3] + nom_x[3];
   out_5953672846794134947[4] = delta_x[4] + nom_x[4];
   out_5953672846794134947[5] = delta_x[5] + nom_x[5];
   out_5953672846794134947[6] = delta_x[6] + nom_x[6];
   out_5953672846794134947[7] = delta_x[7] + nom_x[7];
   out_5953672846794134947[8] = delta_x[8] + nom_x[8];
   out_5953672846794134947[9] = delta_x[9] + nom_x[9];
   out_5953672846794134947[10] = delta_x[10] + nom_x[10];
   out_5953672846794134947[11] = delta_x[11] + nom_x[11];
   out_5953672846794134947[12] = delta_x[12] + nom_x[12];
   out_5953672846794134947[13] = delta_x[13] + nom_x[13];
   out_5953672846794134947[14] = delta_x[14] + nom_x[14];
   out_5953672846794134947[15] = delta_x[15] + nom_x[15];
   out_5953672846794134947[16] = delta_x[16] + nom_x[16];
   out_5953672846794134947[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3005184410766154072) {
   out_3005184410766154072[0] = -nom_x[0] + true_x[0];
   out_3005184410766154072[1] = -nom_x[1] + true_x[1];
   out_3005184410766154072[2] = -nom_x[2] + true_x[2];
   out_3005184410766154072[3] = -nom_x[3] + true_x[3];
   out_3005184410766154072[4] = -nom_x[4] + true_x[4];
   out_3005184410766154072[5] = -nom_x[5] + true_x[5];
   out_3005184410766154072[6] = -nom_x[6] + true_x[6];
   out_3005184410766154072[7] = -nom_x[7] + true_x[7];
   out_3005184410766154072[8] = -nom_x[8] + true_x[8];
   out_3005184410766154072[9] = -nom_x[9] + true_x[9];
   out_3005184410766154072[10] = -nom_x[10] + true_x[10];
   out_3005184410766154072[11] = -nom_x[11] + true_x[11];
   out_3005184410766154072[12] = -nom_x[12] + true_x[12];
   out_3005184410766154072[13] = -nom_x[13] + true_x[13];
   out_3005184410766154072[14] = -nom_x[14] + true_x[14];
   out_3005184410766154072[15] = -nom_x[15] + true_x[15];
   out_3005184410766154072[16] = -nom_x[16] + true_x[16];
   out_3005184410766154072[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_5499921319980901888) {
   out_5499921319980901888[0] = 1.0;
   out_5499921319980901888[1] = 0.0;
   out_5499921319980901888[2] = 0.0;
   out_5499921319980901888[3] = 0.0;
   out_5499921319980901888[4] = 0.0;
   out_5499921319980901888[5] = 0.0;
   out_5499921319980901888[6] = 0.0;
   out_5499921319980901888[7] = 0.0;
   out_5499921319980901888[8] = 0.0;
   out_5499921319980901888[9] = 0.0;
   out_5499921319980901888[10] = 0.0;
   out_5499921319980901888[11] = 0.0;
   out_5499921319980901888[12] = 0.0;
   out_5499921319980901888[13] = 0.0;
   out_5499921319980901888[14] = 0.0;
   out_5499921319980901888[15] = 0.0;
   out_5499921319980901888[16] = 0.0;
   out_5499921319980901888[17] = 0.0;
   out_5499921319980901888[18] = 0.0;
   out_5499921319980901888[19] = 1.0;
   out_5499921319980901888[20] = 0.0;
   out_5499921319980901888[21] = 0.0;
   out_5499921319980901888[22] = 0.0;
   out_5499921319980901888[23] = 0.0;
   out_5499921319980901888[24] = 0.0;
   out_5499921319980901888[25] = 0.0;
   out_5499921319980901888[26] = 0.0;
   out_5499921319980901888[27] = 0.0;
   out_5499921319980901888[28] = 0.0;
   out_5499921319980901888[29] = 0.0;
   out_5499921319980901888[30] = 0.0;
   out_5499921319980901888[31] = 0.0;
   out_5499921319980901888[32] = 0.0;
   out_5499921319980901888[33] = 0.0;
   out_5499921319980901888[34] = 0.0;
   out_5499921319980901888[35] = 0.0;
   out_5499921319980901888[36] = 0.0;
   out_5499921319980901888[37] = 0.0;
   out_5499921319980901888[38] = 1.0;
   out_5499921319980901888[39] = 0.0;
   out_5499921319980901888[40] = 0.0;
   out_5499921319980901888[41] = 0.0;
   out_5499921319980901888[42] = 0.0;
   out_5499921319980901888[43] = 0.0;
   out_5499921319980901888[44] = 0.0;
   out_5499921319980901888[45] = 0.0;
   out_5499921319980901888[46] = 0.0;
   out_5499921319980901888[47] = 0.0;
   out_5499921319980901888[48] = 0.0;
   out_5499921319980901888[49] = 0.0;
   out_5499921319980901888[50] = 0.0;
   out_5499921319980901888[51] = 0.0;
   out_5499921319980901888[52] = 0.0;
   out_5499921319980901888[53] = 0.0;
   out_5499921319980901888[54] = 0.0;
   out_5499921319980901888[55] = 0.0;
   out_5499921319980901888[56] = 0.0;
   out_5499921319980901888[57] = 1.0;
   out_5499921319980901888[58] = 0.0;
   out_5499921319980901888[59] = 0.0;
   out_5499921319980901888[60] = 0.0;
   out_5499921319980901888[61] = 0.0;
   out_5499921319980901888[62] = 0.0;
   out_5499921319980901888[63] = 0.0;
   out_5499921319980901888[64] = 0.0;
   out_5499921319980901888[65] = 0.0;
   out_5499921319980901888[66] = 0.0;
   out_5499921319980901888[67] = 0.0;
   out_5499921319980901888[68] = 0.0;
   out_5499921319980901888[69] = 0.0;
   out_5499921319980901888[70] = 0.0;
   out_5499921319980901888[71] = 0.0;
   out_5499921319980901888[72] = 0.0;
   out_5499921319980901888[73] = 0.0;
   out_5499921319980901888[74] = 0.0;
   out_5499921319980901888[75] = 0.0;
   out_5499921319980901888[76] = 1.0;
   out_5499921319980901888[77] = 0.0;
   out_5499921319980901888[78] = 0.0;
   out_5499921319980901888[79] = 0.0;
   out_5499921319980901888[80] = 0.0;
   out_5499921319980901888[81] = 0.0;
   out_5499921319980901888[82] = 0.0;
   out_5499921319980901888[83] = 0.0;
   out_5499921319980901888[84] = 0.0;
   out_5499921319980901888[85] = 0.0;
   out_5499921319980901888[86] = 0.0;
   out_5499921319980901888[87] = 0.0;
   out_5499921319980901888[88] = 0.0;
   out_5499921319980901888[89] = 0.0;
   out_5499921319980901888[90] = 0.0;
   out_5499921319980901888[91] = 0.0;
   out_5499921319980901888[92] = 0.0;
   out_5499921319980901888[93] = 0.0;
   out_5499921319980901888[94] = 0.0;
   out_5499921319980901888[95] = 1.0;
   out_5499921319980901888[96] = 0.0;
   out_5499921319980901888[97] = 0.0;
   out_5499921319980901888[98] = 0.0;
   out_5499921319980901888[99] = 0.0;
   out_5499921319980901888[100] = 0.0;
   out_5499921319980901888[101] = 0.0;
   out_5499921319980901888[102] = 0.0;
   out_5499921319980901888[103] = 0.0;
   out_5499921319980901888[104] = 0.0;
   out_5499921319980901888[105] = 0.0;
   out_5499921319980901888[106] = 0.0;
   out_5499921319980901888[107] = 0.0;
   out_5499921319980901888[108] = 0.0;
   out_5499921319980901888[109] = 0.0;
   out_5499921319980901888[110] = 0.0;
   out_5499921319980901888[111] = 0.0;
   out_5499921319980901888[112] = 0.0;
   out_5499921319980901888[113] = 0.0;
   out_5499921319980901888[114] = 1.0;
   out_5499921319980901888[115] = 0.0;
   out_5499921319980901888[116] = 0.0;
   out_5499921319980901888[117] = 0.0;
   out_5499921319980901888[118] = 0.0;
   out_5499921319980901888[119] = 0.0;
   out_5499921319980901888[120] = 0.0;
   out_5499921319980901888[121] = 0.0;
   out_5499921319980901888[122] = 0.0;
   out_5499921319980901888[123] = 0.0;
   out_5499921319980901888[124] = 0.0;
   out_5499921319980901888[125] = 0.0;
   out_5499921319980901888[126] = 0.0;
   out_5499921319980901888[127] = 0.0;
   out_5499921319980901888[128] = 0.0;
   out_5499921319980901888[129] = 0.0;
   out_5499921319980901888[130] = 0.0;
   out_5499921319980901888[131] = 0.0;
   out_5499921319980901888[132] = 0.0;
   out_5499921319980901888[133] = 1.0;
   out_5499921319980901888[134] = 0.0;
   out_5499921319980901888[135] = 0.0;
   out_5499921319980901888[136] = 0.0;
   out_5499921319980901888[137] = 0.0;
   out_5499921319980901888[138] = 0.0;
   out_5499921319980901888[139] = 0.0;
   out_5499921319980901888[140] = 0.0;
   out_5499921319980901888[141] = 0.0;
   out_5499921319980901888[142] = 0.0;
   out_5499921319980901888[143] = 0.0;
   out_5499921319980901888[144] = 0.0;
   out_5499921319980901888[145] = 0.0;
   out_5499921319980901888[146] = 0.0;
   out_5499921319980901888[147] = 0.0;
   out_5499921319980901888[148] = 0.0;
   out_5499921319980901888[149] = 0.0;
   out_5499921319980901888[150] = 0.0;
   out_5499921319980901888[151] = 0.0;
   out_5499921319980901888[152] = 1.0;
   out_5499921319980901888[153] = 0.0;
   out_5499921319980901888[154] = 0.0;
   out_5499921319980901888[155] = 0.0;
   out_5499921319980901888[156] = 0.0;
   out_5499921319980901888[157] = 0.0;
   out_5499921319980901888[158] = 0.0;
   out_5499921319980901888[159] = 0.0;
   out_5499921319980901888[160] = 0.0;
   out_5499921319980901888[161] = 0.0;
   out_5499921319980901888[162] = 0.0;
   out_5499921319980901888[163] = 0.0;
   out_5499921319980901888[164] = 0.0;
   out_5499921319980901888[165] = 0.0;
   out_5499921319980901888[166] = 0.0;
   out_5499921319980901888[167] = 0.0;
   out_5499921319980901888[168] = 0.0;
   out_5499921319980901888[169] = 0.0;
   out_5499921319980901888[170] = 0.0;
   out_5499921319980901888[171] = 1.0;
   out_5499921319980901888[172] = 0.0;
   out_5499921319980901888[173] = 0.0;
   out_5499921319980901888[174] = 0.0;
   out_5499921319980901888[175] = 0.0;
   out_5499921319980901888[176] = 0.0;
   out_5499921319980901888[177] = 0.0;
   out_5499921319980901888[178] = 0.0;
   out_5499921319980901888[179] = 0.0;
   out_5499921319980901888[180] = 0.0;
   out_5499921319980901888[181] = 0.0;
   out_5499921319980901888[182] = 0.0;
   out_5499921319980901888[183] = 0.0;
   out_5499921319980901888[184] = 0.0;
   out_5499921319980901888[185] = 0.0;
   out_5499921319980901888[186] = 0.0;
   out_5499921319980901888[187] = 0.0;
   out_5499921319980901888[188] = 0.0;
   out_5499921319980901888[189] = 0.0;
   out_5499921319980901888[190] = 1.0;
   out_5499921319980901888[191] = 0.0;
   out_5499921319980901888[192] = 0.0;
   out_5499921319980901888[193] = 0.0;
   out_5499921319980901888[194] = 0.0;
   out_5499921319980901888[195] = 0.0;
   out_5499921319980901888[196] = 0.0;
   out_5499921319980901888[197] = 0.0;
   out_5499921319980901888[198] = 0.0;
   out_5499921319980901888[199] = 0.0;
   out_5499921319980901888[200] = 0.0;
   out_5499921319980901888[201] = 0.0;
   out_5499921319980901888[202] = 0.0;
   out_5499921319980901888[203] = 0.0;
   out_5499921319980901888[204] = 0.0;
   out_5499921319980901888[205] = 0.0;
   out_5499921319980901888[206] = 0.0;
   out_5499921319980901888[207] = 0.0;
   out_5499921319980901888[208] = 0.0;
   out_5499921319980901888[209] = 1.0;
   out_5499921319980901888[210] = 0.0;
   out_5499921319980901888[211] = 0.0;
   out_5499921319980901888[212] = 0.0;
   out_5499921319980901888[213] = 0.0;
   out_5499921319980901888[214] = 0.0;
   out_5499921319980901888[215] = 0.0;
   out_5499921319980901888[216] = 0.0;
   out_5499921319980901888[217] = 0.0;
   out_5499921319980901888[218] = 0.0;
   out_5499921319980901888[219] = 0.0;
   out_5499921319980901888[220] = 0.0;
   out_5499921319980901888[221] = 0.0;
   out_5499921319980901888[222] = 0.0;
   out_5499921319980901888[223] = 0.0;
   out_5499921319980901888[224] = 0.0;
   out_5499921319980901888[225] = 0.0;
   out_5499921319980901888[226] = 0.0;
   out_5499921319980901888[227] = 0.0;
   out_5499921319980901888[228] = 1.0;
   out_5499921319980901888[229] = 0.0;
   out_5499921319980901888[230] = 0.0;
   out_5499921319980901888[231] = 0.0;
   out_5499921319980901888[232] = 0.0;
   out_5499921319980901888[233] = 0.0;
   out_5499921319980901888[234] = 0.0;
   out_5499921319980901888[235] = 0.0;
   out_5499921319980901888[236] = 0.0;
   out_5499921319980901888[237] = 0.0;
   out_5499921319980901888[238] = 0.0;
   out_5499921319980901888[239] = 0.0;
   out_5499921319980901888[240] = 0.0;
   out_5499921319980901888[241] = 0.0;
   out_5499921319980901888[242] = 0.0;
   out_5499921319980901888[243] = 0.0;
   out_5499921319980901888[244] = 0.0;
   out_5499921319980901888[245] = 0.0;
   out_5499921319980901888[246] = 0.0;
   out_5499921319980901888[247] = 1.0;
   out_5499921319980901888[248] = 0.0;
   out_5499921319980901888[249] = 0.0;
   out_5499921319980901888[250] = 0.0;
   out_5499921319980901888[251] = 0.0;
   out_5499921319980901888[252] = 0.0;
   out_5499921319980901888[253] = 0.0;
   out_5499921319980901888[254] = 0.0;
   out_5499921319980901888[255] = 0.0;
   out_5499921319980901888[256] = 0.0;
   out_5499921319980901888[257] = 0.0;
   out_5499921319980901888[258] = 0.0;
   out_5499921319980901888[259] = 0.0;
   out_5499921319980901888[260] = 0.0;
   out_5499921319980901888[261] = 0.0;
   out_5499921319980901888[262] = 0.0;
   out_5499921319980901888[263] = 0.0;
   out_5499921319980901888[264] = 0.0;
   out_5499921319980901888[265] = 0.0;
   out_5499921319980901888[266] = 1.0;
   out_5499921319980901888[267] = 0.0;
   out_5499921319980901888[268] = 0.0;
   out_5499921319980901888[269] = 0.0;
   out_5499921319980901888[270] = 0.0;
   out_5499921319980901888[271] = 0.0;
   out_5499921319980901888[272] = 0.0;
   out_5499921319980901888[273] = 0.0;
   out_5499921319980901888[274] = 0.0;
   out_5499921319980901888[275] = 0.0;
   out_5499921319980901888[276] = 0.0;
   out_5499921319980901888[277] = 0.0;
   out_5499921319980901888[278] = 0.0;
   out_5499921319980901888[279] = 0.0;
   out_5499921319980901888[280] = 0.0;
   out_5499921319980901888[281] = 0.0;
   out_5499921319980901888[282] = 0.0;
   out_5499921319980901888[283] = 0.0;
   out_5499921319980901888[284] = 0.0;
   out_5499921319980901888[285] = 1.0;
   out_5499921319980901888[286] = 0.0;
   out_5499921319980901888[287] = 0.0;
   out_5499921319980901888[288] = 0.0;
   out_5499921319980901888[289] = 0.0;
   out_5499921319980901888[290] = 0.0;
   out_5499921319980901888[291] = 0.0;
   out_5499921319980901888[292] = 0.0;
   out_5499921319980901888[293] = 0.0;
   out_5499921319980901888[294] = 0.0;
   out_5499921319980901888[295] = 0.0;
   out_5499921319980901888[296] = 0.0;
   out_5499921319980901888[297] = 0.0;
   out_5499921319980901888[298] = 0.0;
   out_5499921319980901888[299] = 0.0;
   out_5499921319980901888[300] = 0.0;
   out_5499921319980901888[301] = 0.0;
   out_5499921319980901888[302] = 0.0;
   out_5499921319980901888[303] = 0.0;
   out_5499921319980901888[304] = 1.0;
   out_5499921319980901888[305] = 0.0;
   out_5499921319980901888[306] = 0.0;
   out_5499921319980901888[307] = 0.0;
   out_5499921319980901888[308] = 0.0;
   out_5499921319980901888[309] = 0.0;
   out_5499921319980901888[310] = 0.0;
   out_5499921319980901888[311] = 0.0;
   out_5499921319980901888[312] = 0.0;
   out_5499921319980901888[313] = 0.0;
   out_5499921319980901888[314] = 0.0;
   out_5499921319980901888[315] = 0.0;
   out_5499921319980901888[316] = 0.0;
   out_5499921319980901888[317] = 0.0;
   out_5499921319980901888[318] = 0.0;
   out_5499921319980901888[319] = 0.0;
   out_5499921319980901888[320] = 0.0;
   out_5499921319980901888[321] = 0.0;
   out_5499921319980901888[322] = 0.0;
   out_5499921319980901888[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_3124488926368478973) {
   out_3124488926368478973[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_3124488926368478973[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_3124488926368478973[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_3124488926368478973[3] = dt*state[12] + state[3];
   out_3124488926368478973[4] = dt*state[13] + state[4];
   out_3124488926368478973[5] = dt*state[14] + state[5];
   out_3124488926368478973[6] = state[6];
   out_3124488926368478973[7] = state[7];
   out_3124488926368478973[8] = state[8];
   out_3124488926368478973[9] = state[9];
   out_3124488926368478973[10] = state[10];
   out_3124488926368478973[11] = state[11];
   out_3124488926368478973[12] = state[12];
   out_3124488926368478973[13] = state[13];
   out_3124488926368478973[14] = state[14];
   out_3124488926368478973[15] = state[15];
   out_3124488926368478973[16] = state[16];
   out_3124488926368478973[17] = state[17];
}
void F_fun(double *state, double dt, double *out_6548374881699135781) {
   out_6548374881699135781[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6548374881699135781[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6548374881699135781[2] = 0;
   out_6548374881699135781[3] = 0;
   out_6548374881699135781[4] = 0;
   out_6548374881699135781[5] = 0;
   out_6548374881699135781[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6548374881699135781[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6548374881699135781[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6548374881699135781[9] = 0;
   out_6548374881699135781[10] = 0;
   out_6548374881699135781[11] = 0;
   out_6548374881699135781[12] = 0;
   out_6548374881699135781[13] = 0;
   out_6548374881699135781[14] = 0;
   out_6548374881699135781[15] = 0;
   out_6548374881699135781[16] = 0;
   out_6548374881699135781[17] = 0;
   out_6548374881699135781[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6548374881699135781[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6548374881699135781[20] = 0;
   out_6548374881699135781[21] = 0;
   out_6548374881699135781[22] = 0;
   out_6548374881699135781[23] = 0;
   out_6548374881699135781[24] = 0;
   out_6548374881699135781[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6548374881699135781[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6548374881699135781[27] = 0;
   out_6548374881699135781[28] = 0;
   out_6548374881699135781[29] = 0;
   out_6548374881699135781[30] = 0;
   out_6548374881699135781[31] = 0;
   out_6548374881699135781[32] = 0;
   out_6548374881699135781[33] = 0;
   out_6548374881699135781[34] = 0;
   out_6548374881699135781[35] = 0;
   out_6548374881699135781[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6548374881699135781[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6548374881699135781[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6548374881699135781[39] = 0;
   out_6548374881699135781[40] = 0;
   out_6548374881699135781[41] = 0;
   out_6548374881699135781[42] = 0;
   out_6548374881699135781[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6548374881699135781[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6548374881699135781[45] = 0;
   out_6548374881699135781[46] = 0;
   out_6548374881699135781[47] = 0;
   out_6548374881699135781[48] = 0;
   out_6548374881699135781[49] = 0;
   out_6548374881699135781[50] = 0;
   out_6548374881699135781[51] = 0;
   out_6548374881699135781[52] = 0;
   out_6548374881699135781[53] = 0;
   out_6548374881699135781[54] = 0;
   out_6548374881699135781[55] = 0;
   out_6548374881699135781[56] = 0;
   out_6548374881699135781[57] = 1;
   out_6548374881699135781[58] = 0;
   out_6548374881699135781[59] = 0;
   out_6548374881699135781[60] = 0;
   out_6548374881699135781[61] = 0;
   out_6548374881699135781[62] = 0;
   out_6548374881699135781[63] = 0;
   out_6548374881699135781[64] = 0;
   out_6548374881699135781[65] = 0;
   out_6548374881699135781[66] = dt;
   out_6548374881699135781[67] = 0;
   out_6548374881699135781[68] = 0;
   out_6548374881699135781[69] = 0;
   out_6548374881699135781[70] = 0;
   out_6548374881699135781[71] = 0;
   out_6548374881699135781[72] = 0;
   out_6548374881699135781[73] = 0;
   out_6548374881699135781[74] = 0;
   out_6548374881699135781[75] = 0;
   out_6548374881699135781[76] = 1;
   out_6548374881699135781[77] = 0;
   out_6548374881699135781[78] = 0;
   out_6548374881699135781[79] = 0;
   out_6548374881699135781[80] = 0;
   out_6548374881699135781[81] = 0;
   out_6548374881699135781[82] = 0;
   out_6548374881699135781[83] = 0;
   out_6548374881699135781[84] = 0;
   out_6548374881699135781[85] = dt;
   out_6548374881699135781[86] = 0;
   out_6548374881699135781[87] = 0;
   out_6548374881699135781[88] = 0;
   out_6548374881699135781[89] = 0;
   out_6548374881699135781[90] = 0;
   out_6548374881699135781[91] = 0;
   out_6548374881699135781[92] = 0;
   out_6548374881699135781[93] = 0;
   out_6548374881699135781[94] = 0;
   out_6548374881699135781[95] = 1;
   out_6548374881699135781[96] = 0;
   out_6548374881699135781[97] = 0;
   out_6548374881699135781[98] = 0;
   out_6548374881699135781[99] = 0;
   out_6548374881699135781[100] = 0;
   out_6548374881699135781[101] = 0;
   out_6548374881699135781[102] = 0;
   out_6548374881699135781[103] = 0;
   out_6548374881699135781[104] = dt;
   out_6548374881699135781[105] = 0;
   out_6548374881699135781[106] = 0;
   out_6548374881699135781[107] = 0;
   out_6548374881699135781[108] = 0;
   out_6548374881699135781[109] = 0;
   out_6548374881699135781[110] = 0;
   out_6548374881699135781[111] = 0;
   out_6548374881699135781[112] = 0;
   out_6548374881699135781[113] = 0;
   out_6548374881699135781[114] = 1;
   out_6548374881699135781[115] = 0;
   out_6548374881699135781[116] = 0;
   out_6548374881699135781[117] = 0;
   out_6548374881699135781[118] = 0;
   out_6548374881699135781[119] = 0;
   out_6548374881699135781[120] = 0;
   out_6548374881699135781[121] = 0;
   out_6548374881699135781[122] = 0;
   out_6548374881699135781[123] = 0;
   out_6548374881699135781[124] = 0;
   out_6548374881699135781[125] = 0;
   out_6548374881699135781[126] = 0;
   out_6548374881699135781[127] = 0;
   out_6548374881699135781[128] = 0;
   out_6548374881699135781[129] = 0;
   out_6548374881699135781[130] = 0;
   out_6548374881699135781[131] = 0;
   out_6548374881699135781[132] = 0;
   out_6548374881699135781[133] = 1;
   out_6548374881699135781[134] = 0;
   out_6548374881699135781[135] = 0;
   out_6548374881699135781[136] = 0;
   out_6548374881699135781[137] = 0;
   out_6548374881699135781[138] = 0;
   out_6548374881699135781[139] = 0;
   out_6548374881699135781[140] = 0;
   out_6548374881699135781[141] = 0;
   out_6548374881699135781[142] = 0;
   out_6548374881699135781[143] = 0;
   out_6548374881699135781[144] = 0;
   out_6548374881699135781[145] = 0;
   out_6548374881699135781[146] = 0;
   out_6548374881699135781[147] = 0;
   out_6548374881699135781[148] = 0;
   out_6548374881699135781[149] = 0;
   out_6548374881699135781[150] = 0;
   out_6548374881699135781[151] = 0;
   out_6548374881699135781[152] = 1;
   out_6548374881699135781[153] = 0;
   out_6548374881699135781[154] = 0;
   out_6548374881699135781[155] = 0;
   out_6548374881699135781[156] = 0;
   out_6548374881699135781[157] = 0;
   out_6548374881699135781[158] = 0;
   out_6548374881699135781[159] = 0;
   out_6548374881699135781[160] = 0;
   out_6548374881699135781[161] = 0;
   out_6548374881699135781[162] = 0;
   out_6548374881699135781[163] = 0;
   out_6548374881699135781[164] = 0;
   out_6548374881699135781[165] = 0;
   out_6548374881699135781[166] = 0;
   out_6548374881699135781[167] = 0;
   out_6548374881699135781[168] = 0;
   out_6548374881699135781[169] = 0;
   out_6548374881699135781[170] = 0;
   out_6548374881699135781[171] = 1;
   out_6548374881699135781[172] = 0;
   out_6548374881699135781[173] = 0;
   out_6548374881699135781[174] = 0;
   out_6548374881699135781[175] = 0;
   out_6548374881699135781[176] = 0;
   out_6548374881699135781[177] = 0;
   out_6548374881699135781[178] = 0;
   out_6548374881699135781[179] = 0;
   out_6548374881699135781[180] = 0;
   out_6548374881699135781[181] = 0;
   out_6548374881699135781[182] = 0;
   out_6548374881699135781[183] = 0;
   out_6548374881699135781[184] = 0;
   out_6548374881699135781[185] = 0;
   out_6548374881699135781[186] = 0;
   out_6548374881699135781[187] = 0;
   out_6548374881699135781[188] = 0;
   out_6548374881699135781[189] = 0;
   out_6548374881699135781[190] = 1;
   out_6548374881699135781[191] = 0;
   out_6548374881699135781[192] = 0;
   out_6548374881699135781[193] = 0;
   out_6548374881699135781[194] = 0;
   out_6548374881699135781[195] = 0;
   out_6548374881699135781[196] = 0;
   out_6548374881699135781[197] = 0;
   out_6548374881699135781[198] = 0;
   out_6548374881699135781[199] = 0;
   out_6548374881699135781[200] = 0;
   out_6548374881699135781[201] = 0;
   out_6548374881699135781[202] = 0;
   out_6548374881699135781[203] = 0;
   out_6548374881699135781[204] = 0;
   out_6548374881699135781[205] = 0;
   out_6548374881699135781[206] = 0;
   out_6548374881699135781[207] = 0;
   out_6548374881699135781[208] = 0;
   out_6548374881699135781[209] = 1;
   out_6548374881699135781[210] = 0;
   out_6548374881699135781[211] = 0;
   out_6548374881699135781[212] = 0;
   out_6548374881699135781[213] = 0;
   out_6548374881699135781[214] = 0;
   out_6548374881699135781[215] = 0;
   out_6548374881699135781[216] = 0;
   out_6548374881699135781[217] = 0;
   out_6548374881699135781[218] = 0;
   out_6548374881699135781[219] = 0;
   out_6548374881699135781[220] = 0;
   out_6548374881699135781[221] = 0;
   out_6548374881699135781[222] = 0;
   out_6548374881699135781[223] = 0;
   out_6548374881699135781[224] = 0;
   out_6548374881699135781[225] = 0;
   out_6548374881699135781[226] = 0;
   out_6548374881699135781[227] = 0;
   out_6548374881699135781[228] = 1;
   out_6548374881699135781[229] = 0;
   out_6548374881699135781[230] = 0;
   out_6548374881699135781[231] = 0;
   out_6548374881699135781[232] = 0;
   out_6548374881699135781[233] = 0;
   out_6548374881699135781[234] = 0;
   out_6548374881699135781[235] = 0;
   out_6548374881699135781[236] = 0;
   out_6548374881699135781[237] = 0;
   out_6548374881699135781[238] = 0;
   out_6548374881699135781[239] = 0;
   out_6548374881699135781[240] = 0;
   out_6548374881699135781[241] = 0;
   out_6548374881699135781[242] = 0;
   out_6548374881699135781[243] = 0;
   out_6548374881699135781[244] = 0;
   out_6548374881699135781[245] = 0;
   out_6548374881699135781[246] = 0;
   out_6548374881699135781[247] = 1;
   out_6548374881699135781[248] = 0;
   out_6548374881699135781[249] = 0;
   out_6548374881699135781[250] = 0;
   out_6548374881699135781[251] = 0;
   out_6548374881699135781[252] = 0;
   out_6548374881699135781[253] = 0;
   out_6548374881699135781[254] = 0;
   out_6548374881699135781[255] = 0;
   out_6548374881699135781[256] = 0;
   out_6548374881699135781[257] = 0;
   out_6548374881699135781[258] = 0;
   out_6548374881699135781[259] = 0;
   out_6548374881699135781[260] = 0;
   out_6548374881699135781[261] = 0;
   out_6548374881699135781[262] = 0;
   out_6548374881699135781[263] = 0;
   out_6548374881699135781[264] = 0;
   out_6548374881699135781[265] = 0;
   out_6548374881699135781[266] = 1;
   out_6548374881699135781[267] = 0;
   out_6548374881699135781[268] = 0;
   out_6548374881699135781[269] = 0;
   out_6548374881699135781[270] = 0;
   out_6548374881699135781[271] = 0;
   out_6548374881699135781[272] = 0;
   out_6548374881699135781[273] = 0;
   out_6548374881699135781[274] = 0;
   out_6548374881699135781[275] = 0;
   out_6548374881699135781[276] = 0;
   out_6548374881699135781[277] = 0;
   out_6548374881699135781[278] = 0;
   out_6548374881699135781[279] = 0;
   out_6548374881699135781[280] = 0;
   out_6548374881699135781[281] = 0;
   out_6548374881699135781[282] = 0;
   out_6548374881699135781[283] = 0;
   out_6548374881699135781[284] = 0;
   out_6548374881699135781[285] = 1;
   out_6548374881699135781[286] = 0;
   out_6548374881699135781[287] = 0;
   out_6548374881699135781[288] = 0;
   out_6548374881699135781[289] = 0;
   out_6548374881699135781[290] = 0;
   out_6548374881699135781[291] = 0;
   out_6548374881699135781[292] = 0;
   out_6548374881699135781[293] = 0;
   out_6548374881699135781[294] = 0;
   out_6548374881699135781[295] = 0;
   out_6548374881699135781[296] = 0;
   out_6548374881699135781[297] = 0;
   out_6548374881699135781[298] = 0;
   out_6548374881699135781[299] = 0;
   out_6548374881699135781[300] = 0;
   out_6548374881699135781[301] = 0;
   out_6548374881699135781[302] = 0;
   out_6548374881699135781[303] = 0;
   out_6548374881699135781[304] = 1;
   out_6548374881699135781[305] = 0;
   out_6548374881699135781[306] = 0;
   out_6548374881699135781[307] = 0;
   out_6548374881699135781[308] = 0;
   out_6548374881699135781[309] = 0;
   out_6548374881699135781[310] = 0;
   out_6548374881699135781[311] = 0;
   out_6548374881699135781[312] = 0;
   out_6548374881699135781[313] = 0;
   out_6548374881699135781[314] = 0;
   out_6548374881699135781[315] = 0;
   out_6548374881699135781[316] = 0;
   out_6548374881699135781[317] = 0;
   out_6548374881699135781[318] = 0;
   out_6548374881699135781[319] = 0;
   out_6548374881699135781[320] = 0;
   out_6548374881699135781[321] = 0;
   out_6548374881699135781[322] = 0;
   out_6548374881699135781[323] = 1;
}
void h_4(double *state, double *unused, double *out_6857712832892291083) {
   out_6857712832892291083[0] = state[6] + state[9];
   out_6857712832892291083[1] = state[7] + state[10];
   out_6857712832892291083[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_1796736863992857466) {
   out_1796736863992857466[0] = 0;
   out_1796736863992857466[1] = 0;
   out_1796736863992857466[2] = 0;
   out_1796736863992857466[3] = 0;
   out_1796736863992857466[4] = 0;
   out_1796736863992857466[5] = 0;
   out_1796736863992857466[6] = 1;
   out_1796736863992857466[7] = 0;
   out_1796736863992857466[8] = 0;
   out_1796736863992857466[9] = 1;
   out_1796736863992857466[10] = 0;
   out_1796736863992857466[11] = 0;
   out_1796736863992857466[12] = 0;
   out_1796736863992857466[13] = 0;
   out_1796736863992857466[14] = 0;
   out_1796736863992857466[15] = 0;
   out_1796736863992857466[16] = 0;
   out_1796736863992857466[17] = 0;
   out_1796736863992857466[18] = 0;
   out_1796736863992857466[19] = 0;
   out_1796736863992857466[20] = 0;
   out_1796736863992857466[21] = 0;
   out_1796736863992857466[22] = 0;
   out_1796736863992857466[23] = 0;
   out_1796736863992857466[24] = 0;
   out_1796736863992857466[25] = 1;
   out_1796736863992857466[26] = 0;
   out_1796736863992857466[27] = 0;
   out_1796736863992857466[28] = 1;
   out_1796736863992857466[29] = 0;
   out_1796736863992857466[30] = 0;
   out_1796736863992857466[31] = 0;
   out_1796736863992857466[32] = 0;
   out_1796736863992857466[33] = 0;
   out_1796736863992857466[34] = 0;
   out_1796736863992857466[35] = 0;
   out_1796736863992857466[36] = 0;
   out_1796736863992857466[37] = 0;
   out_1796736863992857466[38] = 0;
   out_1796736863992857466[39] = 0;
   out_1796736863992857466[40] = 0;
   out_1796736863992857466[41] = 0;
   out_1796736863992857466[42] = 0;
   out_1796736863992857466[43] = 0;
   out_1796736863992857466[44] = 1;
   out_1796736863992857466[45] = 0;
   out_1796736863992857466[46] = 0;
   out_1796736863992857466[47] = 1;
   out_1796736863992857466[48] = 0;
   out_1796736863992857466[49] = 0;
   out_1796736863992857466[50] = 0;
   out_1796736863992857466[51] = 0;
   out_1796736863992857466[52] = 0;
   out_1796736863992857466[53] = 0;
}
void h_10(double *state, double *unused, double *out_550893376193665335) {
   out_550893376193665335[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_550893376193665335[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_550893376193665335[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_230021041491607876) {
   out_230021041491607876[0] = 0;
   out_230021041491607876[1] = 9.8100000000000005*cos(state[1]);
   out_230021041491607876[2] = 0;
   out_230021041491607876[3] = 0;
   out_230021041491607876[4] = -state[8];
   out_230021041491607876[5] = state[7];
   out_230021041491607876[6] = 0;
   out_230021041491607876[7] = state[5];
   out_230021041491607876[8] = -state[4];
   out_230021041491607876[9] = 0;
   out_230021041491607876[10] = 0;
   out_230021041491607876[11] = 0;
   out_230021041491607876[12] = 1;
   out_230021041491607876[13] = 0;
   out_230021041491607876[14] = 0;
   out_230021041491607876[15] = 1;
   out_230021041491607876[16] = 0;
   out_230021041491607876[17] = 0;
   out_230021041491607876[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_230021041491607876[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_230021041491607876[20] = 0;
   out_230021041491607876[21] = state[8];
   out_230021041491607876[22] = 0;
   out_230021041491607876[23] = -state[6];
   out_230021041491607876[24] = -state[5];
   out_230021041491607876[25] = 0;
   out_230021041491607876[26] = state[3];
   out_230021041491607876[27] = 0;
   out_230021041491607876[28] = 0;
   out_230021041491607876[29] = 0;
   out_230021041491607876[30] = 0;
   out_230021041491607876[31] = 1;
   out_230021041491607876[32] = 0;
   out_230021041491607876[33] = 0;
   out_230021041491607876[34] = 1;
   out_230021041491607876[35] = 0;
   out_230021041491607876[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_230021041491607876[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_230021041491607876[38] = 0;
   out_230021041491607876[39] = -state[7];
   out_230021041491607876[40] = state[6];
   out_230021041491607876[41] = 0;
   out_230021041491607876[42] = state[4];
   out_230021041491607876[43] = -state[3];
   out_230021041491607876[44] = 0;
   out_230021041491607876[45] = 0;
   out_230021041491607876[46] = 0;
   out_230021041491607876[47] = 0;
   out_230021041491607876[48] = 0;
   out_230021041491607876[49] = 0;
   out_230021041491607876[50] = 1;
   out_230021041491607876[51] = 0;
   out_230021041491607876[52] = 0;
   out_230021041491607876[53] = 1;
}
void h_13(double *state, double *unused, double *out_5627188277885695475) {
   out_5627188277885695475[0] = state[3];
   out_5627188277885695475[1] = state[4];
   out_5627188277885695475[2] = state[5];
}
void H_13(double *state, double *unused, double *out_5009010689325190267) {
   out_5009010689325190267[0] = 0;
   out_5009010689325190267[1] = 0;
   out_5009010689325190267[2] = 0;
   out_5009010689325190267[3] = 1;
   out_5009010689325190267[4] = 0;
   out_5009010689325190267[5] = 0;
   out_5009010689325190267[6] = 0;
   out_5009010689325190267[7] = 0;
   out_5009010689325190267[8] = 0;
   out_5009010689325190267[9] = 0;
   out_5009010689325190267[10] = 0;
   out_5009010689325190267[11] = 0;
   out_5009010689325190267[12] = 0;
   out_5009010689325190267[13] = 0;
   out_5009010689325190267[14] = 0;
   out_5009010689325190267[15] = 0;
   out_5009010689325190267[16] = 0;
   out_5009010689325190267[17] = 0;
   out_5009010689325190267[18] = 0;
   out_5009010689325190267[19] = 0;
   out_5009010689325190267[20] = 0;
   out_5009010689325190267[21] = 0;
   out_5009010689325190267[22] = 1;
   out_5009010689325190267[23] = 0;
   out_5009010689325190267[24] = 0;
   out_5009010689325190267[25] = 0;
   out_5009010689325190267[26] = 0;
   out_5009010689325190267[27] = 0;
   out_5009010689325190267[28] = 0;
   out_5009010689325190267[29] = 0;
   out_5009010689325190267[30] = 0;
   out_5009010689325190267[31] = 0;
   out_5009010689325190267[32] = 0;
   out_5009010689325190267[33] = 0;
   out_5009010689325190267[34] = 0;
   out_5009010689325190267[35] = 0;
   out_5009010689325190267[36] = 0;
   out_5009010689325190267[37] = 0;
   out_5009010689325190267[38] = 0;
   out_5009010689325190267[39] = 0;
   out_5009010689325190267[40] = 0;
   out_5009010689325190267[41] = 1;
   out_5009010689325190267[42] = 0;
   out_5009010689325190267[43] = 0;
   out_5009010689325190267[44] = 0;
   out_5009010689325190267[45] = 0;
   out_5009010689325190267[46] = 0;
   out_5009010689325190267[47] = 0;
   out_5009010689325190267[48] = 0;
   out_5009010689325190267[49] = 0;
   out_5009010689325190267[50] = 0;
   out_5009010689325190267[51] = 0;
   out_5009010689325190267[52] = 0;
   out_5009010689325190267[53] = 0;
}
void h_14(double *state, double *unused, double *out_5512224860033075624) {
   out_5512224860033075624[0] = state[6];
   out_5512224860033075624[1] = state[7];
   out_5512224860033075624[2] = state[8];
}
void H_14(double *state, double *unused, double *out_5759977720332341995) {
   out_5759977720332341995[0] = 0;
   out_5759977720332341995[1] = 0;
   out_5759977720332341995[2] = 0;
   out_5759977720332341995[3] = 0;
   out_5759977720332341995[4] = 0;
   out_5759977720332341995[5] = 0;
   out_5759977720332341995[6] = 1;
   out_5759977720332341995[7] = 0;
   out_5759977720332341995[8] = 0;
   out_5759977720332341995[9] = 0;
   out_5759977720332341995[10] = 0;
   out_5759977720332341995[11] = 0;
   out_5759977720332341995[12] = 0;
   out_5759977720332341995[13] = 0;
   out_5759977720332341995[14] = 0;
   out_5759977720332341995[15] = 0;
   out_5759977720332341995[16] = 0;
   out_5759977720332341995[17] = 0;
   out_5759977720332341995[18] = 0;
   out_5759977720332341995[19] = 0;
   out_5759977720332341995[20] = 0;
   out_5759977720332341995[21] = 0;
   out_5759977720332341995[22] = 0;
   out_5759977720332341995[23] = 0;
   out_5759977720332341995[24] = 0;
   out_5759977720332341995[25] = 1;
   out_5759977720332341995[26] = 0;
   out_5759977720332341995[27] = 0;
   out_5759977720332341995[28] = 0;
   out_5759977720332341995[29] = 0;
   out_5759977720332341995[30] = 0;
   out_5759977720332341995[31] = 0;
   out_5759977720332341995[32] = 0;
   out_5759977720332341995[33] = 0;
   out_5759977720332341995[34] = 0;
   out_5759977720332341995[35] = 0;
   out_5759977720332341995[36] = 0;
   out_5759977720332341995[37] = 0;
   out_5759977720332341995[38] = 0;
   out_5759977720332341995[39] = 0;
   out_5759977720332341995[40] = 0;
   out_5759977720332341995[41] = 0;
   out_5759977720332341995[42] = 0;
   out_5759977720332341995[43] = 0;
   out_5759977720332341995[44] = 1;
   out_5759977720332341995[45] = 0;
   out_5759977720332341995[46] = 0;
   out_5759977720332341995[47] = 0;
   out_5759977720332341995[48] = 0;
   out_5759977720332341995[49] = 0;
   out_5759977720332341995[50] = 0;
   out_5759977720332341995[51] = 0;
   out_5759977720332341995[52] = 0;
   out_5759977720332341995[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_5953672846794134947) {
  err_fun(nom_x, delta_x, out_5953672846794134947);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3005184410766154072) {
  inv_err_fun(nom_x, true_x, out_3005184410766154072);
}
void pose_H_mod_fun(double *state, double *out_5499921319980901888) {
  H_mod_fun(state, out_5499921319980901888);
}
void pose_f_fun(double *state, double dt, double *out_3124488926368478973) {
  f_fun(state,  dt, out_3124488926368478973);
}
void pose_F_fun(double *state, double dt, double *out_6548374881699135781) {
  F_fun(state,  dt, out_6548374881699135781);
}
void pose_h_4(double *state, double *unused, double *out_6857712832892291083) {
  h_4(state, unused, out_6857712832892291083);
}
void pose_H_4(double *state, double *unused, double *out_1796736863992857466) {
  H_4(state, unused, out_1796736863992857466);
}
void pose_h_10(double *state, double *unused, double *out_550893376193665335) {
  h_10(state, unused, out_550893376193665335);
}
void pose_H_10(double *state, double *unused, double *out_230021041491607876) {
  H_10(state, unused, out_230021041491607876);
}
void pose_h_13(double *state, double *unused, double *out_5627188277885695475) {
  h_13(state, unused, out_5627188277885695475);
}
void pose_H_13(double *state, double *unused, double *out_5009010689325190267) {
  H_13(state, unused, out_5009010689325190267);
}
void pose_h_14(double *state, double *unused, double *out_5512224860033075624) {
  h_14(state, unused, out_5512224860033075624);
}
void pose_H_14(double *state, double *unused, double *out_5759977720332341995) {
  H_14(state, unused, out_5759977720332341995);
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
