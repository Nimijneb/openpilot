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
void err_fun(double *nom_x, double *delta_x, double *out_2504417344614539166) {
   out_2504417344614539166[0] = delta_x[0] + nom_x[0];
   out_2504417344614539166[1] = delta_x[1] + nom_x[1];
   out_2504417344614539166[2] = delta_x[2] + nom_x[2];
   out_2504417344614539166[3] = delta_x[3] + nom_x[3];
   out_2504417344614539166[4] = delta_x[4] + nom_x[4];
   out_2504417344614539166[5] = delta_x[5] + nom_x[5];
   out_2504417344614539166[6] = delta_x[6] + nom_x[6];
   out_2504417344614539166[7] = delta_x[7] + nom_x[7];
   out_2504417344614539166[8] = delta_x[8] + nom_x[8];
   out_2504417344614539166[9] = delta_x[9] + nom_x[9];
   out_2504417344614539166[10] = delta_x[10] + nom_x[10];
   out_2504417344614539166[11] = delta_x[11] + nom_x[11];
   out_2504417344614539166[12] = delta_x[12] + nom_x[12];
   out_2504417344614539166[13] = delta_x[13] + nom_x[13];
   out_2504417344614539166[14] = delta_x[14] + nom_x[14];
   out_2504417344614539166[15] = delta_x[15] + nom_x[15];
   out_2504417344614539166[16] = delta_x[16] + nom_x[16];
   out_2504417344614539166[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_427060470655048031) {
   out_427060470655048031[0] = -nom_x[0] + true_x[0];
   out_427060470655048031[1] = -nom_x[1] + true_x[1];
   out_427060470655048031[2] = -nom_x[2] + true_x[2];
   out_427060470655048031[3] = -nom_x[3] + true_x[3];
   out_427060470655048031[4] = -nom_x[4] + true_x[4];
   out_427060470655048031[5] = -nom_x[5] + true_x[5];
   out_427060470655048031[6] = -nom_x[6] + true_x[6];
   out_427060470655048031[7] = -nom_x[7] + true_x[7];
   out_427060470655048031[8] = -nom_x[8] + true_x[8];
   out_427060470655048031[9] = -nom_x[9] + true_x[9];
   out_427060470655048031[10] = -nom_x[10] + true_x[10];
   out_427060470655048031[11] = -nom_x[11] + true_x[11];
   out_427060470655048031[12] = -nom_x[12] + true_x[12];
   out_427060470655048031[13] = -nom_x[13] + true_x[13];
   out_427060470655048031[14] = -nom_x[14] + true_x[14];
   out_427060470655048031[15] = -nom_x[15] + true_x[15];
   out_427060470655048031[16] = -nom_x[16] + true_x[16];
   out_427060470655048031[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_8668203607553734105) {
   out_8668203607553734105[0] = 1.0;
   out_8668203607553734105[1] = 0.0;
   out_8668203607553734105[2] = 0.0;
   out_8668203607553734105[3] = 0.0;
   out_8668203607553734105[4] = 0.0;
   out_8668203607553734105[5] = 0.0;
   out_8668203607553734105[6] = 0.0;
   out_8668203607553734105[7] = 0.0;
   out_8668203607553734105[8] = 0.0;
   out_8668203607553734105[9] = 0.0;
   out_8668203607553734105[10] = 0.0;
   out_8668203607553734105[11] = 0.0;
   out_8668203607553734105[12] = 0.0;
   out_8668203607553734105[13] = 0.0;
   out_8668203607553734105[14] = 0.0;
   out_8668203607553734105[15] = 0.0;
   out_8668203607553734105[16] = 0.0;
   out_8668203607553734105[17] = 0.0;
   out_8668203607553734105[18] = 0.0;
   out_8668203607553734105[19] = 1.0;
   out_8668203607553734105[20] = 0.0;
   out_8668203607553734105[21] = 0.0;
   out_8668203607553734105[22] = 0.0;
   out_8668203607553734105[23] = 0.0;
   out_8668203607553734105[24] = 0.0;
   out_8668203607553734105[25] = 0.0;
   out_8668203607553734105[26] = 0.0;
   out_8668203607553734105[27] = 0.0;
   out_8668203607553734105[28] = 0.0;
   out_8668203607553734105[29] = 0.0;
   out_8668203607553734105[30] = 0.0;
   out_8668203607553734105[31] = 0.0;
   out_8668203607553734105[32] = 0.0;
   out_8668203607553734105[33] = 0.0;
   out_8668203607553734105[34] = 0.0;
   out_8668203607553734105[35] = 0.0;
   out_8668203607553734105[36] = 0.0;
   out_8668203607553734105[37] = 0.0;
   out_8668203607553734105[38] = 1.0;
   out_8668203607553734105[39] = 0.0;
   out_8668203607553734105[40] = 0.0;
   out_8668203607553734105[41] = 0.0;
   out_8668203607553734105[42] = 0.0;
   out_8668203607553734105[43] = 0.0;
   out_8668203607553734105[44] = 0.0;
   out_8668203607553734105[45] = 0.0;
   out_8668203607553734105[46] = 0.0;
   out_8668203607553734105[47] = 0.0;
   out_8668203607553734105[48] = 0.0;
   out_8668203607553734105[49] = 0.0;
   out_8668203607553734105[50] = 0.0;
   out_8668203607553734105[51] = 0.0;
   out_8668203607553734105[52] = 0.0;
   out_8668203607553734105[53] = 0.0;
   out_8668203607553734105[54] = 0.0;
   out_8668203607553734105[55] = 0.0;
   out_8668203607553734105[56] = 0.0;
   out_8668203607553734105[57] = 1.0;
   out_8668203607553734105[58] = 0.0;
   out_8668203607553734105[59] = 0.0;
   out_8668203607553734105[60] = 0.0;
   out_8668203607553734105[61] = 0.0;
   out_8668203607553734105[62] = 0.0;
   out_8668203607553734105[63] = 0.0;
   out_8668203607553734105[64] = 0.0;
   out_8668203607553734105[65] = 0.0;
   out_8668203607553734105[66] = 0.0;
   out_8668203607553734105[67] = 0.0;
   out_8668203607553734105[68] = 0.0;
   out_8668203607553734105[69] = 0.0;
   out_8668203607553734105[70] = 0.0;
   out_8668203607553734105[71] = 0.0;
   out_8668203607553734105[72] = 0.0;
   out_8668203607553734105[73] = 0.0;
   out_8668203607553734105[74] = 0.0;
   out_8668203607553734105[75] = 0.0;
   out_8668203607553734105[76] = 1.0;
   out_8668203607553734105[77] = 0.0;
   out_8668203607553734105[78] = 0.0;
   out_8668203607553734105[79] = 0.0;
   out_8668203607553734105[80] = 0.0;
   out_8668203607553734105[81] = 0.0;
   out_8668203607553734105[82] = 0.0;
   out_8668203607553734105[83] = 0.0;
   out_8668203607553734105[84] = 0.0;
   out_8668203607553734105[85] = 0.0;
   out_8668203607553734105[86] = 0.0;
   out_8668203607553734105[87] = 0.0;
   out_8668203607553734105[88] = 0.0;
   out_8668203607553734105[89] = 0.0;
   out_8668203607553734105[90] = 0.0;
   out_8668203607553734105[91] = 0.0;
   out_8668203607553734105[92] = 0.0;
   out_8668203607553734105[93] = 0.0;
   out_8668203607553734105[94] = 0.0;
   out_8668203607553734105[95] = 1.0;
   out_8668203607553734105[96] = 0.0;
   out_8668203607553734105[97] = 0.0;
   out_8668203607553734105[98] = 0.0;
   out_8668203607553734105[99] = 0.0;
   out_8668203607553734105[100] = 0.0;
   out_8668203607553734105[101] = 0.0;
   out_8668203607553734105[102] = 0.0;
   out_8668203607553734105[103] = 0.0;
   out_8668203607553734105[104] = 0.0;
   out_8668203607553734105[105] = 0.0;
   out_8668203607553734105[106] = 0.0;
   out_8668203607553734105[107] = 0.0;
   out_8668203607553734105[108] = 0.0;
   out_8668203607553734105[109] = 0.0;
   out_8668203607553734105[110] = 0.0;
   out_8668203607553734105[111] = 0.0;
   out_8668203607553734105[112] = 0.0;
   out_8668203607553734105[113] = 0.0;
   out_8668203607553734105[114] = 1.0;
   out_8668203607553734105[115] = 0.0;
   out_8668203607553734105[116] = 0.0;
   out_8668203607553734105[117] = 0.0;
   out_8668203607553734105[118] = 0.0;
   out_8668203607553734105[119] = 0.0;
   out_8668203607553734105[120] = 0.0;
   out_8668203607553734105[121] = 0.0;
   out_8668203607553734105[122] = 0.0;
   out_8668203607553734105[123] = 0.0;
   out_8668203607553734105[124] = 0.0;
   out_8668203607553734105[125] = 0.0;
   out_8668203607553734105[126] = 0.0;
   out_8668203607553734105[127] = 0.0;
   out_8668203607553734105[128] = 0.0;
   out_8668203607553734105[129] = 0.0;
   out_8668203607553734105[130] = 0.0;
   out_8668203607553734105[131] = 0.0;
   out_8668203607553734105[132] = 0.0;
   out_8668203607553734105[133] = 1.0;
   out_8668203607553734105[134] = 0.0;
   out_8668203607553734105[135] = 0.0;
   out_8668203607553734105[136] = 0.0;
   out_8668203607553734105[137] = 0.0;
   out_8668203607553734105[138] = 0.0;
   out_8668203607553734105[139] = 0.0;
   out_8668203607553734105[140] = 0.0;
   out_8668203607553734105[141] = 0.0;
   out_8668203607553734105[142] = 0.0;
   out_8668203607553734105[143] = 0.0;
   out_8668203607553734105[144] = 0.0;
   out_8668203607553734105[145] = 0.0;
   out_8668203607553734105[146] = 0.0;
   out_8668203607553734105[147] = 0.0;
   out_8668203607553734105[148] = 0.0;
   out_8668203607553734105[149] = 0.0;
   out_8668203607553734105[150] = 0.0;
   out_8668203607553734105[151] = 0.0;
   out_8668203607553734105[152] = 1.0;
   out_8668203607553734105[153] = 0.0;
   out_8668203607553734105[154] = 0.0;
   out_8668203607553734105[155] = 0.0;
   out_8668203607553734105[156] = 0.0;
   out_8668203607553734105[157] = 0.0;
   out_8668203607553734105[158] = 0.0;
   out_8668203607553734105[159] = 0.0;
   out_8668203607553734105[160] = 0.0;
   out_8668203607553734105[161] = 0.0;
   out_8668203607553734105[162] = 0.0;
   out_8668203607553734105[163] = 0.0;
   out_8668203607553734105[164] = 0.0;
   out_8668203607553734105[165] = 0.0;
   out_8668203607553734105[166] = 0.0;
   out_8668203607553734105[167] = 0.0;
   out_8668203607553734105[168] = 0.0;
   out_8668203607553734105[169] = 0.0;
   out_8668203607553734105[170] = 0.0;
   out_8668203607553734105[171] = 1.0;
   out_8668203607553734105[172] = 0.0;
   out_8668203607553734105[173] = 0.0;
   out_8668203607553734105[174] = 0.0;
   out_8668203607553734105[175] = 0.0;
   out_8668203607553734105[176] = 0.0;
   out_8668203607553734105[177] = 0.0;
   out_8668203607553734105[178] = 0.0;
   out_8668203607553734105[179] = 0.0;
   out_8668203607553734105[180] = 0.0;
   out_8668203607553734105[181] = 0.0;
   out_8668203607553734105[182] = 0.0;
   out_8668203607553734105[183] = 0.0;
   out_8668203607553734105[184] = 0.0;
   out_8668203607553734105[185] = 0.0;
   out_8668203607553734105[186] = 0.0;
   out_8668203607553734105[187] = 0.0;
   out_8668203607553734105[188] = 0.0;
   out_8668203607553734105[189] = 0.0;
   out_8668203607553734105[190] = 1.0;
   out_8668203607553734105[191] = 0.0;
   out_8668203607553734105[192] = 0.0;
   out_8668203607553734105[193] = 0.0;
   out_8668203607553734105[194] = 0.0;
   out_8668203607553734105[195] = 0.0;
   out_8668203607553734105[196] = 0.0;
   out_8668203607553734105[197] = 0.0;
   out_8668203607553734105[198] = 0.0;
   out_8668203607553734105[199] = 0.0;
   out_8668203607553734105[200] = 0.0;
   out_8668203607553734105[201] = 0.0;
   out_8668203607553734105[202] = 0.0;
   out_8668203607553734105[203] = 0.0;
   out_8668203607553734105[204] = 0.0;
   out_8668203607553734105[205] = 0.0;
   out_8668203607553734105[206] = 0.0;
   out_8668203607553734105[207] = 0.0;
   out_8668203607553734105[208] = 0.0;
   out_8668203607553734105[209] = 1.0;
   out_8668203607553734105[210] = 0.0;
   out_8668203607553734105[211] = 0.0;
   out_8668203607553734105[212] = 0.0;
   out_8668203607553734105[213] = 0.0;
   out_8668203607553734105[214] = 0.0;
   out_8668203607553734105[215] = 0.0;
   out_8668203607553734105[216] = 0.0;
   out_8668203607553734105[217] = 0.0;
   out_8668203607553734105[218] = 0.0;
   out_8668203607553734105[219] = 0.0;
   out_8668203607553734105[220] = 0.0;
   out_8668203607553734105[221] = 0.0;
   out_8668203607553734105[222] = 0.0;
   out_8668203607553734105[223] = 0.0;
   out_8668203607553734105[224] = 0.0;
   out_8668203607553734105[225] = 0.0;
   out_8668203607553734105[226] = 0.0;
   out_8668203607553734105[227] = 0.0;
   out_8668203607553734105[228] = 1.0;
   out_8668203607553734105[229] = 0.0;
   out_8668203607553734105[230] = 0.0;
   out_8668203607553734105[231] = 0.0;
   out_8668203607553734105[232] = 0.0;
   out_8668203607553734105[233] = 0.0;
   out_8668203607553734105[234] = 0.0;
   out_8668203607553734105[235] = 0.0;
   out_8668203607553734105[236] = 0.0;
   out_8668203607553734105[237] = 0.0;
   out_8668203607553734105[238] = 0.0;
   out_8668203607553734105[239] = 0.0;
   out_8668203607553734105[240] = 0.0;
   out_8668203607553734105[241] = 0.0;
   out_8668203607553734105[242] = 0.0;
   out_8668203607553734105[243] = 0.0;
   out_8668203607553734105[244] = 0.0;
   out_8668203607553734105[245] = 0.0;
   out_8668203607553734105[246] = 0.0;
   out_8668203607553734105[247] = 1.0;
   out_8668203607553734105[248] = 0.0;
   out_8668203607553734105[249] = 0.0;
   out_8668203607553734105[250] = 0.0;
   out_8668203607553734105[251] = 0.0;
   out_8668203607553734105[252] = 0.0;
   out_8668203607553734105[253] = 0.0;
   out_8668203607553734105[254] = 0.0;
   out_8668203607553734105[255] = 0.0;
   out_8668203607553734105[256] = 0.0;
   out_8668203607553734105[257] = 0.0;
   out_8668203607553734105[258] = 0.0;
   out_8668203607553734105[259] = 0.0;
   out_8668203607553734105[260] = 0.0;
   out_8668203607553734105[261] = 0.0;
   out_8668203607553734105[262] = 0.0;
   out_8668203607553734105[263] = 0.0;
   out_8668203607553734105[264] = 0.0;
   out_8668203607553734105[265] = 0.0;
   out_8668203607553734105[266] = 1.0;
   out_8668203607553734105[267] = 0.0;
   out_8668203607553734105[268] = 0.0;
   out_8668203607553734105[269] = 0.0;
   out_8668203607553734105[270] = 0.0;
   out_8668203607553734105[271] = 0.0;
   out_8668203607553734105[272] = 0.0;
   out_8668203607553734105[273] = 0.0;
   out_8668203607553734105[274] = 0.0;
   out_8668203607553734105[275] = 0.0;
   out_8668203607553734105[276] = 0.0;
   out_8668203607553734105[277] = 0.0;
   out_8668203607553734105[278] = 0.0;
   out_8668203607553734105[279] = 0.0;
   out_8668203607553734105[280] = 0.0;
   out_8668203607553734105[281] = 0.0;
   out_8668203607553734105[282] = 0.0;
   out_8668203607553734105[283] = 0.0;
   out_8668203607553734105[284] = 0.0;
   out_8668203607553734105[285] = 1.0;
   out_8668203607553734105[286] = 0.0;
   out_8668203607553734105[287] = 0.0;
   out_8668203607553734105[288] = 0.0;
   out_8668203607553734105[289] = 0.0;
   out_8668203607553734105[290] = 0.0;
   out_8668203607553734105[291] = 0.0;
   out_8668203607553734105[292] = 0.0;
   out_8668203607553734105[293] = 0.0;
   out_8668203607553734105[294] = 0.0;
   out_8668203607553734105[295] = 0.0;
   out_8668203607553734105[296] = 0.0;
   out_8668203607553734105[297] = 0.0;
   out_8668203607553734105[298] = 0.0;
   out_8668203607553734105[299] = 0.0;
   out_8668203607553734105[300] = 0.0;
   out_8668203607553734105[301] = 0.0;
   out_8668203607553734105[302] = 0.0;
   out_8668203607553734105[303] = 0.0;
   out_8668203607553734105[304] = 1.0;
   out_8668203607553734105[305] = 0.0;
   out_8668203607553734105[306] = 0.0;
   out_8668203607553734105[307] = 0.0;
   out_8668203607553734105[308] = 0.0;
   out_8668203607553734105[309] = 0.0;
   out_8668203607553734105[310] = 0.0;
   out_8668203607553734105[311] = 0.0;
   out_8668203607553734105[312] = 0.0;
   out_8668203607553734105[313] = 0.0;
   out_8668203607553734105[314] = 0.0;
   out_8668203607553734105[315] = 0.0;
   out_8668203607553734105[316] = 0.0;
   out_8668203607553734105[317] = 0.0;
   out_8668203607553734105[318] = 0.0;
   out_8668203607553734105[319] = 0.0;
   out_8668203607553734105[320] = 0.0;
   out_8668203607553734105[321] = 0.0;
   out_8668203607553734105[322] = 0.0;
   out_8668203607553734105[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_1259331131536409566) {
   out_1259331131536409566[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_1259331131536409566[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_1259331131536409566[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_1259331131536409566[3] = dt*state[12] + state[3];
   out_1259331131536409566[4] = dt*state[13] + state[4];
   out_1259331131536409566[5] = dt*state[14] + state[5];
   out_1259331131536409566[6] = state[6];
   out_1259331131536409566[7] = state[7];
   out_1259331131536409566[8] = state[8];
   out_1259331131536409566[9] = state[9];
   out_1259331131536409566[10] = state[10];
   out_1259331131536409566[11] = state[11];
   out_1259331131536409566[12] = state[12];
   out_1259331131536409566[13] = state[13];
   out_1259331131536409566[14] = state[14];
   out_1259331131536409566[15] = state[15];
   out_1259331131536409566[16] = state[16];
   out_1259331131536409566[17] = state[17];
}
void F_fun(double *state, double dt, double *out_1122989210684985986) {
   out_1122989210684985986[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1122989210684985986[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1122989210684985986[2] = 0;
   out_1122989210684985986[3] = 0;
   out_1122989210684985986[4] = 0;
   out_1122989210684985986[5] = 0;
   out_1122989210684985986[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1122989210684985986[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1122989210684985986[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1122989210684985986[9] = 0;
   out_1122989210684985986[10] = 0;
   out_1122989210684985986[11] = 0;
   out_1122989210684985986[12] = 0;
   out_1122989210684985986[13] = 0;
   out_1122989210684985986[14] = 0;
   out_1122989210684985986[15] = 0;
   out_1122989210684985986[16] = 0;
   out_1122989210684985986[17] = 0;
   out_1122989210684985986[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1122989210684985986[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1122989210684985986[20] = 0;
   out_1122989210684985986[21] = 0;
   out_1122989210684985986[22] = 0;
   out_1122989210684985986[23] = 0;
   out_1122989210684985986[24] = 0;
   out_1122989210684985986[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1122989210684985986[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1122989210684985986[27] = 0;
   out_1122989210684985986[28] = 0;
   out_1122989210684985986[29] = 0;
   out_1122989210684985986[30] = 0;
   out_1122989210684985986[31] = 0;
   out_1122989210684985986[32] = 0;
   out_1122989210684985986[33] = 0;
   out_1122989210684985986[34] = 0;
   out_1122989210684985986[35] = 0;
   out_1122989210684985986[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1122989210684985986[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1122989210684985986[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1122989210684985986[39] = 0;
   out_1122989210684985986[40] = 0;
   out_1122989210684985986[41] = 0;
   out_1122989210684985986[42] = 0;
   out_1122989210684985986[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1122989210684985986[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1122989210684985986[45] = 0;
   out_1122989210684985986[46] = 0;
   out_1122989210684985986[47] = 0;
   out_1122989210684985986[48] = 0;
   out_1122989210684985986[49] = 0;
   out_1122989210684985986[50] = 0;
   out_1122989210684985986[51] = 0;
   out_1122989210684985986[52] = 0;
   out_1122989210684985986[53] = 0;
   out_1122989210684985986[54] = 0;
   out_1122989210684985986[55] = 0;
   out_1122989210684985986[56] = 0;
   out_1122989210684985986[57] = 1;
   out_1122989210684985986[58] = 0;
   out_1122989210684985986[59] = 0;
   out_1122989210684985986[60] = 0;
   out_1122989210684985986[61] = 0;
   out_1122989210684985986[62] = 0;
   out_1122989210684985986[63] = 0;
   out_1122989210684985986[64] = 0;
   out_1122989210684985986[65] = 0;
   out_1122989210684985986[66] = dt;
   out_1122989210684985986[67] = 0;
   out_1122989210684985986[68] = 0;
   out_1122989210684985986[69] = 0;
   out_1122989210684985986[70] = 0;
   out_1122989210684985986[71] = 0;
   out_1122989210684985986[72] = 0;
   out_1122989210684985986[73] = 0;
   out_1122989210684985986[74] = 0;
   out_1122989210684985986[75] = 0;
   out_1122989210684985986[76] = 1;
   out_1122989210684985986[77] = 0;
   out_1122989210684985986[78] = 0;
   out_1122989210684985986[79] = 0;
   out_1122989210684985986[80] = 0;
   out_1122989210684985986[81] = 0;
   out_1122989210684985986[82] = 0;
   out_1122989210684985986[83] = 0;
   out_1122989210684985986[84] = 0;
   out_1122989210684985986[85] = dt;
   out_1122989210684985986[86] = 0;
   out_1122989210684985986[87] = 0;
   out_1122989210684985986[88] = 0;
   out_1122989210684985986[89] = 0;
   out_1122989210684985986[90] = 0;
   out_1122989210684985986[91] = 0;
   out_1122989210684985986[92] = 0;
   out_1122989210684985986[93] = 0;
   out_1122989210684985986[94] = 0;
   out_1122989210684985986[95] = 1;
   out_1122989210684985986[96] = 0;
   out_1122989210684985986[97] = 0;
   out_1122989210684985986[98] = 0;
   out_1122989210684985986[99] = 0;
   out_1122989210684985986[100] = 0;
   out_1122989210684985986[101] = 0;
   out_1122989210684985986[102] = 0;
   out_1122989210684985986[103] = 0;
   out_1122989210684985986[104] = dt;
   out_1122989210684985986[105] = 0;
   out_1122989210684985986[106] = 0;
   out_1122989210684985986[107] = 0;
   out_1122989210684985986[108] = 0;
   out_1122989210684985986[109] = 0;
   out_1122989210684985986[110] = 0;
   out_1122989210684985986[111] = 0;
   out_1122989210684985986[112] = 0;
   out_1122989210684985986[113] = 0;
   out_1122989210684985986[114] = 1;
   out_1122989210684985986[115] = 0;
   out_1122989210684985986[116] = 0;
   out_1122989210684985986[117] = 0;
   out_1122989210684985986[118] = 0;
   out_1122989210684985986[119] = 0;
   out_1122989210684985986[120] = 0;
   out_1122989210684985986[121] = 0;
   out_1122989210684985986[122] = 0;
   out_1122989210684985986[123] = 0;
   out_1122989210684985986[124] = 0;
   out_1122989210684985986[125] = 0;
   out_1122989210684985986[126] = 0;
   out_1122989210684985986[127] = 0;
   out_1122989210684985986[128] = 0;
   out_1122989210684985986[129] = 0;
   out_1122989210684985986[130] = 0;
   out_1122989210684985986[131] = 0;
   out_1122989210684985986[132] = 0;
   out_1122989210684985986[133] = 1;
   out_1122989210684985986[134] = 0;
   out_1122989210684985986[135] = 0;
   out_1122989210684985986[136] = 0;
   out_1122989210684985986[137] = 0;
   out_1122989210684985986[138] = 0;
   out_1122989210684985986[139] = 0;
   out_1122989210684985986[140] = 0;
   out_1122989210684985986[141] = 0;
   out_1122989210684985986[142] = 0;
   out_1122989210684985986[143] = 0;
   out_1122989210684985986[144] = 0;
   out_1122989210684985986[145] = 0;
   out_1122989210684985986[146] = 0;
   out_1122989210684985986[147] = 0;
   out_1122989210684985986[148] = 0;
   out_1122989210684985986[149] = 0;
   out_1122989210684985986[150] = 0;
   out_1122989210684985986[151] = 0;
   out_1122989210684985986[152] = 1;
   out_1122989210684985986[153] = 0;
   out_1122989210684985986[154] = 0;
   out_1122989210684985986[155] = 0;
   out_1122989210684985986[156] = 0;
   out_1122989210684985986[157] = 0;
   out_1122989210684985986[158] = 0;
   out_1122989210684985986[159] = 0;
   out_1122989210684985986[160] = 0;
   out_1122989210684985986[161] = 0;
   out_1122989210684985986[162] = 0;
   out_1122989210684985986[163] = 0;
   out_1122989210684985986[164] = 0;
   out_1122989210684985986[165] = 0;
   out_1122989210684985986[166] = 0;
   out_1122989210684985986[167] = 0;
   out_1122989210684985986[168] = 0;
   out_1122989210684985986[169] = 0;
   out_1122989210684985986[170] = 0;
   out_1122989210684985986[171] = 1;
   out_1122989210684985986[172] = 0;
   out_1122989210684985986[173] = 0;
   out_1122989210684985986[174] = 0;
   out_1122989210684985986[175] = 0;
   out_1122989210684985986[176] = 0;
   out_1122989210684985986[177] = 0;
   out_1122989210684985986[178] = 0;
   out_1122989210684985986[179] = 0;
   out_1122989210684985986[180] = 0;
   out_1122989210684985986[181] = 0;
   out_1122989210684985986[182] = 0;
   out_1122989210684985986[183] = 0;
   out_1122989210684985986[184] = 0;
   out_1122989210684985986[185] = 0;
   out_1122989210684985986[186] = 0;
   out_1122989210684985986[187] = 0;
   out_1122989210684985986[188] = 0;
   out_1122989210684985986[189] = 0;
   out_1122989210684985986[190] = 1;
   out_1122989210684985986[191] = 0;
   out_1122989210684985986[192] = 0;
   out_1122989210684985986[193] = 0;
   out_1122989210684985986[194] = 0;
   out_1122989210684985986[195] = 0;
   out_1122989210684985986[196] = 0;
   out_1122989210684985986[197] = 0;
   out_1122989210684985986[198] = 0;
   out_1122989210684985986[199] = 0;
   out_1122989210684985986[200] = 0;
   out_1122989210684985986[201] = 0;
   out_1122989210684985986[202] = 0;
   out_1122989210684985986[203] = 0;
   out_1122989210684985986[204] = 0;
   out_1122989210684985986[205] = 0;
   out_1122989210684985986[206] = 0;
   out_1122989210684985986[207] = 0;
   out_1122989210684985986[208] = 0;
   out_1122989210684985986[209] = 1;
   out_1122989210684985986[210] = 0;
   out_1122989210684985986[211] = 0;
   out_1122989210684985986[212] = 0;
   out_1122989210684985986[213] = 0;
   out_1122989210684985986[214] = 0;
   out_1122989210684985986[215] = 0;
   out_1122989210684985986[216] = 0;
   out_1122989210684985986[217] = 0;
   out_1122989210684985986[218] = 0;
   out_1122989210684985986[219] = 0;
   out_1122989210684985986[220] = 0;
   out_1122989210684985986[221] = 0;
   out_1122989210684985986[222] = 0;
   out_1122989210684985986[223] = 0;
   out_1122989210684985986[224] = 0;
   out_1122989210684985986[225] = 0;
   out_1122989210684985986[226] = 0;
   out_1122989210684985986[227] = 0;
   out_1122989210684985986[228] = 1;
   out_1122989210684985986[229] = 0;
   out_1122989210684985986[230] = 0;
   out_1122989210684985986[231] = 0;
   out_1122989210684985986[232] = 0;
   out_1122989210684985986[233] = 0;
   out_1122989210684985986[234] = 0;
   out_1122989210684985986[235] = 0;
   out_1122989210684985986[236] = 0;
   out_1122989210684985986[237] = 0;
   out_1122989210684985986[238] = 0;
   out_1122989210684985986[239] = 0;
   out_1122989210684985986[240] = 0;
   out_1122989210684985986[241] = 0;
   out_1122989210684985986[242] = 0;
   out_1122989210684985986[243] = 0;
   out_1122989210684985986[244] = 0;
   out_1122989210684985986[245] = 0;
   out_1122989210684985986[246] = 0;
   out_1122989210684985986[247] = 1;
   out_1122989210684985986[248] = 0;
   out_1122989210684985986[249] = 0;
   out_1122989210684985986[250] = 0;
   out_1122989210684985986[251] = 0;
   out_1122989210684985986[252] = 0;
   out_1122989210684985986[253] = 0;
   out_1122989210684985986[254] = 0;
   out_1122989210684985986[255] = 0;
   out_1122989210684985986[256] = 0;
   out_1122989210684985986[257] = 0;
   out_1122989210684985986[258] = 0;
   out_1122989210684985986[259] = 0;
   out_1122989210684985986[260] = 0;
   out_1122989210684985986[261] = 0;
   out_1122989210684985986[262] = 0;
   out_1122989210684985986[263] = 0;
   out_1122989210684985986[264] = 0;
   out_1122989210684985986[265] = 0;
   out_1122989210684985986[266] = 1;
   out_1122989210684985986[267] = 0;
   out_1122989210684985986[268] = 0;
   out_1122989210684985986[269] = 0;
   out_1122989210684985986[270] = 0;
   out_1122989210684985986[271] = 0;
   out_1122989210684985986[272] = 0;
   out_1122989210684985986[273] = 0;
   out_1122989210684985986[274] = 0;
   out_1122989210684985986[275] = 0;
   out_1122989210684985986[276] = 0;
   out_1122989210684985986[277] = 0;
   out_1122989210684985986[278] = 0;
   out_1122989210684985986[279] = 0;
   out_1122989210684985986[280] = 0;
   out_1122989210684985986[281] = 0;
   out_1122989210684985986[282] = 0;
   out_1122989210684985986[283] = 0;
   out_1122989210684985986[284] = 0;
   out_1122989210684985986[285] = 1;
   out_1122989210684985986[286] = 0;
   out_1122989210684985986[287] = 0;
   out_1122989210684985986[288] = 0;
   out_1122989210684985986[289] = 0;
   out_1122989210684985986[290] = 0;
   out_1122989210684985986[291] = 0;
   out_1122989210684985986[292] = 0;
   out_1122989210684985986[293] = 0;
   out_1122989210684985986[294] = 0;
   out_1122989210684985986[295] = 0;
   out_1122989210684985986[296] = 0;
   out_1122989210684985986[297] = 0;
   out_1122989210684985986[298] = 0;
   out_1122989210684985986[299] = 0;
   out_1122989210684985986[300] = 0;
   out_1122989210684985986[301] = 0;
   out_1122989210684985986[302] = 0;
   out_1122989210684985986[303] = 0;
   out_1122989210684985986[304] = 1;
   out_1122989210684985986[305] = 0;
   out_1122989210684985986[306] = 0;
   out_1122989210684985986[307] = 0;
   out_1122989210684985986[308] = 0;
   out_1122989210684985986[309] = 0;
   out_1122989210684985986[310] = 0;
   out_1122989210684985986[311] = 0;
   out_1122989210684985986[312] = 0;
   out_1122989210684985986[313] = 0;
   out_1122989210684985986[314] = 0;
   out_1122989210684985986[315] = 0;
   out_1122989210684985986[316] = 0;
   out_1122989210684985986[317] = 0;
   out_1122989210684985986[318] = 0;
   out_1122989210684985986[319] = 0;
   out_1122989210684985986[320] = 0;
   out_1122989210684985986[321] = 0;
   out_1122989210684985986[322] = 0;
   out_1122989210684985986[323] = 1;
}
void h_4(double *state, double *unused, double *out_7409009784660886237) {
   out_7409009784660886237[0] = state[6] + state[9];
   out_7409009784660886237[1] = state[7] + state[10];
   out_7409009784660886237[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_3930458659403858790) {
   out_3930458659403858790[0] = 0;
   out_3930458659403858790[1] = 0;
   out_3930458659403858790[2] = 0;
   out_3930458659403858790[3] = 0;
   out_3930458659403858790[4] = 0;
   out_3930458659403858790[5] = 0;
   out_3930458659403858790[6] = 1;
   out_3930458659403858790[7] = 0;
   out_3930458659403858790[8] = 0;
   out_3930458659403858790[9] = 1;
   out_3930458659403858790[10] = 0;
   out_3930458659403858790[11] = 0;
   out_3930458659403858790[12] = 0;
   out_3930458659403858790[13] = 0;
   out_3930458659403858790[14] = 0;
   out_3930458659403858790[15] = 0;
   out_3930458659403858790[16] = 0;
   out_3930458659403858790[17] = 0;
   out_3930458659403858790[18] = 0;
   out_3930458659403858790[19] = 0;
   out_3930458659403858790[20] = 0;
   out_3930458659403858790[21] = 0;
   out_3930458659403858790[22] = 0;
   out_3930458659403858790[23] = 0;
   out_3930458659403858790[24] = 0;
   out_3930458659403858790[25] = 1;
   out_3930458659403858790[26] = 0;
   out_3930458659403858790[27] = 0;
   out_3930458659403858790[28] = 1;
   out_3930458659403858790[29] = 0;
   out_3930458659403858790[30] = 0;
   out_3930458659403858790[31] = 0;
   out_3930458659403858790[32] = 0;
   out_3930458659403858790[33] = 0;
   out_3930458659403858790[34] = 0;
   out_3930458659403858790[35] = 0;
   out_3930458659403858790[36] = 0;
   out_3930458659403858790[37] = 0;
   out_3930458659403858790[38] = 0;
   out_3930458659403858790[39] = 0;
   out_3930458659403858790[40] = 0;
   out_3930458659403858790[41] = 0;
   out_3930458659403858790[42] = 0;
   out_3930458659403858790[43] = 0;
   out_3930458659403858790[44] = 1;
   out_3930458659403858790[45] = 0;
   out_3930458659403858790[46] = 0;
   out_3930458659403858790[47] = 1;
   out_3930458659403858790[48] = 0;
   out_3930458659403858790[49] = 0;
   out_3930458659403858790[50] = 0;
   out_3930458659403858790[51] = 0;
   out_3930458659403858790[52] = 0;
   out_3930458659403858790[53] = 0;
}
void h_10(double *state, double *unused, double *out_3264895834255437098) {
   out_3264895834255437098[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_3264895834255437098[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_3264895834255437098[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_5108139748492283758) {
   out_5108139748492283758[0] = 0;
   out_5108139748492283758[1] = 9.8100000000000005*cos(state[1]);
   out_5108139748492283758[2] = 0;
   out_5108139748492283758[3] = 0;
   out_5108139748492283758[4] = -state[8];
   out_5108139748492283758[5] = state[7];
   out_5108139748492283758[6] = 0;
   out_5108139748492283758[7] = state[5];
   out_5108139748492283758[8] = -state[4];
   out_5108139748492283758[9] = 0;
   out_5108139748492283758[10] = 0;
   out_5108139748492283758[11] = 0;
   out_5108139748492283758[12] = 1;
   out_5108139748492283758[13] = 0;
   out_5108139748492283758[14] = 0;
   out_5108139748492283758[15] = 1;
   out_5108139748492283758[16] = 0;
   out_5108139748492283758[17] = 0;
   out_5108139748492283758[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_5108139748492283758[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_5108139748492283758[20] = 0;
   out_5108139748492283758[21] = state[8];
   out_5108139748492283758[22] = 0;
   out_5108139748492283758[23] = -state[6];
   out_5108139748492283758[24] = -state[5];
   out_5108139748492283758[25] = 0;
   out_5108139748492283758[26] = state[3];
   out_5108139748492283758[27] = 0;
   out_5108139748492283758[28] = 0;
   out_5108139748492283758[29] = 0;
   out_5108139748492283758[30] = 0;
   out_5108139748492283758[31] = 1;
   out_5108139748492283758[32] = 0;
   out_5108139748492283758[33] = 0;
   out_5108139748492283758[34] = 1;
   out_5108139748492283758[35] = 0;
   out_5108139748492283758[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_5108139748492283758[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_5108139748492283758[38] = 0;
   out_5108139748492283758[39] = -state[7];
   out_5108139748492283758[40] = state[6];
   out_5108139748492283758[41] = 0;
   out_5108139748492283758[42] = state[4];
   out_5108139748492283758[43] = -state[3];
   out_5108139748492283758[44] = 0;
   out_5108139748492283758[45] = 0;
   out_5108139748492283758[46] = 0;
   out_5108139748492283758[47] = 0;
   out_5108139748492283758[48] = 0;
   out_5108139748492283758[49] = 0;
   out_5108139748492283758[50] = 1;
   out_5108139748492283758[51] = 0;
   out_5108139748492283758[52] = 0;
   out_5108139748492283758[53] = 1;
}
void h_13(double *state, double *unused, double *out_8959697665340772079) {
   out_8959697665340772079[0] = state[3];
   out_8959697665340772079[1] = state[4];
   out_8959697665340772079[2] = state[5];
}
void H_13(double *state, double *unused, double *out_7142732484736191591) {
   out_7142732484736191591[0] = 0;
   out_7142732484736191591[1] = 0;
   out_7142732484736191591[2] = 0;
   out_7142732484736191591[3] = 1;
   out_7142732484736191591[4] = 0;
   out_7142732484736191591[5] = 0;
   out_7142732484736191591[6] = 0;
   out_7142732484736191591[7] = 0;
   out_7142732484736191591[8] = 0;
   out_7142732484736191591[9] = 0;
   out_7142732484736191591[10] = 0;
   out_7142732484736191591[11] = 0;
   out_7142732484736191591[12] = 0;
   out_7142732484736191591[13] = 0;
   out_7142732484736191591[14] = 0;
   out_7142732484736191591[15] = 0;
   out_7142732484736191591[16] = 0;
   out_7142732484736191591[17] = 0;
   out_7142732484736191591[18] = 0;
   out_7142732484736191591[19] = 0;
   out_7142732484736191591[20] = 0;
   out_7142732484736191591[21] = 0;
   out_7142732484736191591[22] = 1;
   out_7142732484736191591[23] = 0;
   out_7142732484736191591[24] = 0;
   out_7142732484736191591[25] = 0;
   out_7142732484736191591[26] = 0;
   out_7142732484736191591[27] = 0;
   out_7142732484736191591[28] = 0;
   out_7142732484736191591[29] = 0;
   out_7142732484736191591[30] = 0;
   out_7142732484736191591[31] = 0;
   out_7142732484736191591[32] = 0;
   out_7142732484736191591[33] = 0;
   out_7142732484736191591[34] = 0;
   out_7142732484736191591[35] = 0;
   out_7142732484736191591[36] = 0;
   out_7142732484736191591[37] = 0;
   out_7142732484736191591[38] = 0;
   out_7142732484736191591[39] = 0;
   out_7142732484736191591[40] = 0;
   out_7142732484736191591[41] = 1;
   out_7142732484736191591[42] = 0;
   out_7142732484736191591[43] = 0;
   out_7142732484736191591[44] = 0;
   out_7142732484736191591[45] = 0;
   out_7142732484736191591[46] = 0;
   out_7142732484736191591[47] = 0;
   out_7142732484736191591[48] = 0;
   out_7142732484736191591[49] = 0;
   out_7142732484736191591[50] = 0;
   out_7142732484736191591[51] = 0;
   out_7142732484736191591[52] = 0;
   out_7142732484736191591[53] = 0;
}
void h_14(double *state, double *unused, double *out_8705668260931884933) {
   out_8705668260931884933[0] = state[6];
   out_8705668260931884933[1] = state[7];
   out_8705668260931884933[2] = state[8];
}
void H_14(double *state, double *unused, double *out_7893699515743343319) {
   out_7893699515743343319[0] = 0;
   out_7893699515743343319[1] = 0;
   out_7893699515743343319[2] = 0;
   out_7893699515743343319[3] = 0;
   out_7893699515743343319[4] = 0;
   out_7893699515743343319[5] = 0;
   out_7893699515743343319[6] = 1;
   out_7893699515743343319[7] = 0;
   out_7893699515743343319[8] = 0;
   out_7893699515743343319[9] = 0;
   out_7893699515743343319[10] = 0;
   out_7893699515743343319[11] = 0;
   out_7893699515743343319[12] = 0;
   out_7893699515743343319[13] = 0;
   out_7893699515743343319[14] = 0;
   out_7893699515743343319[15] = 0;
   out_7893699515743343319[16] = 0;
   out_7893699515743343319[17] = 0;
   out_7893699515743343319[18] = 0;
   out_7893699515743343319[19] = 0;
   out_7893699515743343319[20] = 0;
   out_7893699515743343319[21] = 0;
   out_7893699515743343319[22] = 0;
   out_7893699515743343319[23] = 0;
   out_7893699515743343319[24] = 0;
   out_7893699515743343319[25] = 1;
   out_7893699515743343319[26] = 0;
   out_7893699515743343319[27] = 0;
   out_7893699515743343319[28] = 0;
   out_7893699515743343319[29] = 0;
   out_7893699515743343319[30] = 0;
   out_7893699515743343319[31] = 0;
   out_7893699515743343319[32] = 0;
   out_7893699515743343319[33] = 0;
   out_7893699515743343319[34] = 0;
   out_7893699515743343319[35] = 0;
   out_7893699515743343319[36] = 0;
   out_7893699515743343319[37] = 0;
   out_7893699515743343319[38] = 0;
   out_7893699515743343319[39] = 0;
   out_7893699515743343319[40] = 0;
   out_7893699515743343319[41] = 0;
   out_7893699515743343319[42] = 0;
   out_7893699515743343319[43] = 0;
   out_7893699515743343319[44] = 1;
   out_7893699515743343319[45] = 0;
   out_7893699515743343319[46] = 0;
   out_7893699515743343319[47] = 0;
   out_7893699515743343319[48] = 0;
   out_7893699515743343319[49] = 0;
   out_7893699515743343319[50] = 0;
   out_7893699515743343319[51] = 0;
   out_7893699515743343319[52] = 0;
   out_7893699515743343319[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_2504417344614539166) {
  err_fun(nom_x, delta_x, out_2504417344614539166);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_427060470655048031) {
  inv_err_fun(nom_x, true_x, out_427060470655048031);
}
void pose_H_mod_fun(double *state, double *out_8668203607553734105) {
  H_mod_fun(state, out_8668203607553734105);
}
void pose_f_fun(double *state, double dt, double *out_1259331131536409566) {
  f_fun(state,  dt, out_1259331131536409566);
}
void pose_F_fun(double *state, double dt, double *out_1122989210684985986) {
  F_fun(state,  dt, out_1122989210684985986);
}
void pose_h_4(double *state, double *unused, double *out_7409009784660886237) {
  h_4(state, unused, out_7409009784660886237);
}
void pose_H_4(double *state, double *unused, double *out_3930458659403858790) {
  H_4(state, unused, out_3930458659403858790);
}
void pose_h_10(double *state, double *unused, double *out_3264895834255437098) {
  h_10(state, unused, out_3264895834255437098);
}
void pose_H_10(double *state, double *unused, double *out_5108139748492283758) {
  H_10(state, unused, out_5108139748492283758);
}
void pose_h_13(double *state, double *unused, double *out_8959697665340772079) {
  h_13(state, unused, out_8959697665340772079);
}
void pose_H_13(double *state, double *unused, double *out_7142732484736191591) {
  H_13(state, unused, out_7142732484736191591);
}
void pose_h_14(double *state, double *unused, double *out_8705668260931884933) {
  h_14(state, unused, out_8705668260931884933);
}
void pose_H_14(double *state, double *unused, double *out_7893699515743343319) {
  H_14(state, unused, out_7893699515743343319);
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
