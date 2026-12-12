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
void err_fun(double *nom_x, double *delta_x, double *out_5355823884921396832) {
   out_5355823884921396832[0] = delta_x[0] + nom_x[0];
   out_5355823884921396832[1] = delta_x[1] + nom_x[1];
   out_5355823884921396832[2] = delta_x[2] + nom_x[2];
   out_5355823884921396832[3] = delta_x[3] + nom_x[3];
   out_5355823884921396832[4] = delta_x[4] + nom_x[4];
   out_5355823884921396832[5] = delta_x[5] + nom_x[5];
   out_5355823884921396832[6] = delta_x[6] + nom_x[6];
   out_5355823884921396832[7] = delta_x[7] + nom_x[7];
   out_5355823884921396832[8] = delta_x[8] + nom_x[8];
   out_5355823884921396832[9] = delta_x[9] + nom_x[9];
   out_5355823884921396832[10] = delta_x[10] + nom_x[10];
   out_5355823884921396832[11] = delta_x[11] + nom_x[11];
   out_5355823884921396832[12] = delta_x[12] + nom_x[12];
   out_5355823884921396832[13] = delta_x[13] + nom_x[13];
   out_5355823884921396832[14] = delta_x[14] + nom_x[14];
   out_5355823884921396832[15] = delta_x[15] + nom_x[15];
   out_5355823884921396832[16] = delta_x[16] + nom_x[16];
   out_5355823884921396832[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3674923795638276531) {
   out_3674923795638276531[0] = -nom_x[0] + true_x[0];
   out_3674923795638276531[1] = -nom_x[1] + true_x[1];
   out_3674923795638276531[2] = -nom_x[2] + true_x[2];
   out_3674923795638276531[3] = -nom_x[3] + true_x[3];
   out_3674923795638276531[4] = -nom_x[4] + true_x[4];
   out_3674923795638276531[5] = -nom_x[5] + true_x[5];
   out_3674923795638276531[6] = -nom_x[6] + true_x[6];
   out_3674923795638276531[7] = -nom_x[7] + true_x[7];
   out_3674923795638276531[8] = -nom_x[8] + true_x[8];
   out_3674923795638276531[9] = -nom_x[9] + true_x[9];
   out_3674923795638276531[10] = -nom_x[10] + true_x[10];
   out_3674923795638276531[11] = -nom_x[11] + true_x[11];
   out_3674923795638276531[12] = -nom_x[12] + true_x[12];
   out_3674923795638276531[13] = -nom_x[13] + true_x[13];
   out_3674923795638276531[14] = -nom_x[14] + true_x[14];
   out_3674923795638276531[15] = -nom_x[15] + true_x[15];
   out_3674923795638276531[16] = -nom_x[16] + true_x[16];
   out_3674923795638276531[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_5376171960193421519) {
   out_5376171960193421519[0] = 1.0;
   out_5376171960193421519[1] = 0.0;
   out_5376171960193421519[2] = 0.0;
   out_5376171960193421519[3] = 0.0;
   out_5376171960193421519[4] = 0.0;
   out_5376171960193421519[5] = 0.0;
   out_5376171960193421519[6] = 0.0;
   out_5376171960193421519[7] = 0.0;
   out_5376171960193421519[8] = 0.0;
   out_5376171960193421519[9] = 0.0;
   out_5376171960193421519[10] = 0.0;
   out_5376171960193421519[11] = 0.0;
   out_5376171960193421519[12] = 0.0;
   out_5376171960193421519[13] = 0.0;
   out_5376171960193421519[14] = 0.0;
   out_5376171960193421519[15] = 0.0;
   out_5376171960193421519[16] = 0.0;
   out_5376171960193421519[17] = 0.0;
   out_5376171960193421519[18] = 0.0;
   out_5376171960193421519[19] = 1.0;
   out_5376171960193421519[20] = 0.0;
   out_5376171960193421519[21] = 0.0;
   out_5376171960193421519[22] = 0.0;
   out_5376171960193421519[23] = 0.0;
   out_5376171960193421519[24] = 0.0;
   out_5376171960193421519[25] = 0.0;
   out_5376171960193421519[26] = 0.0;
   out_5376171960193421519[27] = 0.0;
   out_5376171960193421519[28] = 0.0;
   out_5376171960193421519[29] = 0.0;
   out_5376171960193421519[30] = 0.0;
   out_5376171960193421519[31] = 0.0;
   out_5376171960193421519[32] = 0.0;
   out_5376171960193421519[33] = 0.0;
   out_5376171960193421519[34] = 0.0;
   out_5376171960193421519[35] = 0.0;
   out_5376171960193421519[36] = 0.0;
   out_5376171960193421519[37] = 0.0;
   out_5376171960193421519[38] = 1.0;
   out_5376171960193421519[39] = 0.0;
   out_5376171960193421519[40] = 0.0;
   out_5376171960193421519[41] = 0.0;
   out_5376171960193421519[42] = 0.0;
   out_5376171960193421519[43] = 0.0;
   out_5376171960193421519[44] = 0.0;
   out_5376171960193421519[45] = 0.0;
   out_5376171960193421519[46] = 0.0;
   out_5376171960193421519[47] = 0.0;
   out_5376171960193421519[48] = 0.0;
   out_5376171960193421519[49] = 0.0;
   out_5376171960193421519[50] = 0.0;
   out_5376171960193421519[51] = 0.0;
   out_5376171960193421519[52] = 0.0;
   out_5376171960193421519[53] = 0.0;
   out_5376171960193421519[54] = 0.0;
   out_5376171960193421519[55] = 0.0;
   out_5376171960193421519[56] = 0.0;
   out_5376171960193421519[57] = 1.0;
   out_5376171960193421519[58] = 0.0;
   out_5376171960193421519[59] = 0.0;
   out_5376171960193421519[60] = 0.0;
   out_5376171960193421519[61] = 0.0;
   out_5376171960193421519[62] = 0.0;
   out_5376171960193421519[63] = 0.0;
   out_5376171960193421519[64] = 0.0;
   out_5376171960193421519[65] = 0.0;
   out_5376171960193421519[66] = 0.0;
   out_5376171960193421519[67] = 0.0;
   out_5376171960193421519[68] = 0.0;
   out_5376171960193421519[69] = 0.0;
   out_5376171960193421519[70] = 0.0;
   out_5376171960193421519[71] = 0.0;
   out_5376171960193421519[72] = 0.0;
   out_5376171960193421519[73] = 0.0;
   out_5376171960193421519[74] = 0.0;
   out_5376171960193421519[75] = 0.0;
   out_5376171960193421519[76] = 1.0;
   out_5376171960193421519[77] = 0.0;
   out_5376171960193421519[78] = 0.0;
   out_5376171960193421519[79] = 0.0;
   out_5376171960193421519[80] = 0.0;
   out_5376171960193421519[81] = 0.0;
   out_5376171960193421519[82] = 0.0;
   out_5376171960193421519[83] = 0.0;
   out_5376171960193421519[84] = 0.0;
   out_5376171960193421519[85] = 0.0;
   out_5376171960193421519[86] = 0.0;
   out_5376171960193421519[87] = 0.0;
   out_5376171960193421519[88] = 0.0;
   out_5376171960193421519[89] = 0.0;
   out_5376171960193421519[90] = 0.0;
   out_5376171960193421519[91] = 0.0;
   out_5376171960193421519[92] = 0.0;
   out_5376171960193421519[93] = 0.0;
   out_5376171960193421519[94] = 0.0;
   out_5376171960193421519[95] = 1.0;
   out_5376171960193421519[96] = 0.0;
   out_5376171960193421519[97] = 0.0;
   out_5376171960193421519[98] = 0.0;
   out_5376171960193421519[99] = 0.0;
   out_5376171960193421519[100] = 0.0;
   out_5376171960193421519[101] = 0.0;
   out_5376171960193421519[102] = 0.0;
   out_5376171960193421519[103] = 0.0;
   out_5376171960193421519[104] = 0.0;
   out_5376171960193421519[105] = 0.0;
   out_5376171960193421519[106] = 0.0;
   out_5376171960193421519[107] = 0.0;
   out_5376171960193421519[108] = 0.0;
   out_5376171960193421519[109] = 0.0;
   out_5376171960193421519[110] = 0.0;
   out_5376171960193421519[111] = 0.0;
   out_5376171960193421519[112] = 0.0;
   out_5376171960193421519[113] = 0.0;
   out_5376171960193421519[114] = 1.0;
   out_5376171960193421519[115] = 0.0;
   out_5376171960193421519[116] = 0.0;
   out_5376171960193421519[117] = 0.0;
   out_5376171960193421519[118] = 0.0;
   out_5376171960193421519[119] = 0.0;
   out_5376171960193421519[120] = 0.0;
   out_5376171960193421519[121] = 0.0;
   out_5376171960193421519[122] = 0.0;
   out_5376171960193421519[123] = 0.0;
   out_5376171960193421519[124] = 0.0;
   out_5376171960193421519[125] = 0.0;
   out_5376171960193421519[126] = 0.0;
   out_5376171960193421519[127] = 0.0;
   out_5376171960193421519[128] = 0.0;
   out_5376171960193421519[129] = 0.0;
   out_5376171960193421519[130] = 0.0;
   out_5376171960193421519[131] = 0.0;
   out_5376171960193421519[132] = 0.0;
   out_5376171960193421519[133] = 1.0;
   out_5376171960193421519[134] = 0.0;
   out_5376171960193421519[135] = 0.0;
   out_5376171960193421519[136] = 0.0;
   out_5376171960193421519[137] = 0.0;
   out_5376171960193421519[138] = 0.0;
   out_5376171960193421519[139] = 0.0;
   out_5376171960193421519[140] = 0.0;
   out_5376171960193421519[141] = 0.0;
   out_5376171960193421519[142] = 0.0;
   out_5376171960193421519[143] = 0.0;
   out_5376171960193421519[144] = 0.0;
   out_5376171960193421519[145] = 0.0;
   out_5376171960193421519[146] = 0.0;
   out_5376171960193421519[147] = 0.0;
   out_5376171960193421519[148] = 0.0;
   out_5376171960193421519[149] = 0.0;
   out_5376171960193421519[150] = 0.0;
   out_5376171960193421519[151] = 0.0;
   out_5376171960193421519[152] = 1.0;
   out_5376171960193421519[153] = 0.0;
   out_5376171960193421519[154] = 0.0;
   out_5376171960193421519[155] = 0.0;
   out_5376171960193421519[156] = 0.0;
   out_5376171960193421519[157] = 0.0;
   out_5376171960193421519[158] = 0.0;
   out_5376171960193421519[159] = 0.0;
   out_5376171960193421519[160] = 0.0;
   out_5376171960193421519[161] = 0.0;
   out_5376171960193421519[162] = 0.0;
   out_5376171960193421519[163] = 0.0;
   out_5376171960193421519[164] = 0.0;
   out_5376171960193421519[165] = 0.0;
   out_5376171960193421519[166] = 0.0;
   out_5376171960193421519[167] = 0.0;
   out_5376171960193421519[168] = 0.0;
   out_5376171960193421519[169] = 0.0;
   out_5376171960193421519[170] = 0.0;
   out_5376171960193421519[171] = 1.0;
   out_5376171960193421519[172] = 0.0;
   out_5376171960193421519[173] = 0.0;
   out_5376171960193421519[174] = 0.0;
   out_5376171960193421519[175] = 0.0;
   out_5376171960193421519[176] = 0.0;
   out_5376171960193421519[177] = 0.0;
   out_5376171960193421519[178] = 0.0;
   out_5376171960193421519[179] = 0.0;
   out_5376171960193421519[180] = 0.0;
   out_5376171960193421519[181] = 0.0;
   out_5376171960193421519[182] = 0.0;
   out_5376171960193421519[183] = 0.0;
   out_5376171960193421519[184] = 0.0;
   out_5376171960193421519[185] = 0.0;
   out_5376171960193421519[186] = 0.0;
   out_5376171960193421519[187] = 0.0;
   out_5376171960193421519[188] = 0.0;
   out_5376171960193421519[189] = 0.0;
   out_5376171960193421519[190] = 1.0;
   out_5376171960193421519[191] = 0.0;
   out_5376171960193421519[192] = 0.0;
   out_5376171960193421519[193] = 0.0;
   out_5376171960193421519[194] = 0.0;
   out_5376171960193421519[195] = 0.0;
   out_5376171960193421519[196] = 0.0;
   out_5376171960193421519[197] = 0.0;
   out_5376171960193421519[198] = 0.0;
   out_5376171960193421519[199] = 0.0;
   out_5376171960193421519[200] = 0.0;
   out_5376171960193421519[201] = 0.0;
   out_5376171960193421519[202] = 0.0;
   out_5376171960193421519[203] = 0.0;
   out_5376171960193421519[204] = 0.0;
   out_5376171960193421519[205] = 0.0;
   out_5376171960193421519[206] = 0.0;
   out_5376171960193421519[207] = 0.0;
   out_5376171960193421519[208] = 0.0;
   out_5376171960193421519[209] = 1.0;
   out_5376171960193421519[210] = 0.0;
   out_5376171960193421519[211] = 0.0;
   out_5376171960193421519[212] = 0.0;
   out_5376171960193421519[213] = 0.0;
   out_5376171960193421519[214] = 0.0;
   out_5376171960193421519[215] = 0.0;
   out_5376171960193421519[216] = 0.0;
   out_5376171960193421519[217] = 0.0;
   out_5376171960193421519[218] = 0.0;
   out_5376171960193421519[219] = 0.0;
   out_5376171960193421519[220] = 0.0;
   out_5376171960193421519[221] = 0.0;
   out_5376171960193421519[222] = 0.0;
   out_5376171960193421519[223] = 0.0;
   out_5376171960193421519[224] = 0.0;
   out_5376171960193421519[225] = 0.0;
   out_5376171960193421519[226] = 0.0;
   out_5376171960193421519[227] = 0.0;
   out_5376171960193421519[228] = 1.0;
   out_5376171960193421519[229] = 0.0;
   out_5376171960193421519[230] = 0.0;
   out_5376171960193421519[231] = 0.0;
   out_5376171960193421519[232] = 0.0;
   out_5376171960193421519[233] = 0.0;
   out_5376171960193421519[234] = 0.0;
   out_5376171960193421519[235] = 0.0;
   out_5376171960193421519[236] = 0.0;
   out_5376171960193421519[237] = 0.0;
   out_5376171960193421519[238] = 0.0;
   out_5376171960193421519[239] = 0.0;
   out_5376171960193421519[240] = 0.0;
   out_5376171960193421519[241] = 0.0;
   out_5376171960193421519[242] = 0.0;
   out_5376171960193421519[243] = 0.0;
   out_5376171960193421519[244] = 0.0;
   out_5376171960193421519[245] = 0.0;
   out_5376171960193421519[246] = 0.0;
   out_5376171960193421519[247] = 1.0;
   out_5376171960193421519[248] = 0.0;
   out_5376171960193421519[249] = 0.0;
   out_5376171960193421519[250] = 0.0;
   out_5376171960193421519[251] = 0.0;
   out_5376171960193421519[252] = 0.0;
   out_5376171960193421519[253] = 0.0;
   out_5376171960193421519[254] = 0.0;
   out_5376171960193421519[255] = 0.0;
   out_5376171960193421519[256] = 0.0;
   out_5376171960193421519[257] = 0.0;
   out_5376171960193421519[258] = 0.0;
   out_5376171960193421519[259] = 0.0;
   out_5376171960193421519[260] = 0.0;
   out_5376171960193421519[261] = 0.0;
   out_5376171960193421519[262] = 0.0;
   out_5376171960193421519[263] = 0.0;
   out_5376171960193421519[264] = 0.0;
   out_5376171960193421519[265] = 0.0;
   out_5376171960193421519[266] = 1.0;
   out_5376171960193421519[267] = 0.0;
   out_5376171960193421519[268] = 0.0;
   out_5376171960193421519[269] = 0.0;
   out_5376171960193421519[270] = 0.0;
   out_5376171960193421519[271] = 0.0;
   out_5376171960193421519[272] = 0.0;
   out_5376171960193421519[273] = 0.0;
   out_5376171960193421519[274] = 0.0;
   out_5376171960193421519[275] = 0.0;
   out_5376171960193421519[276] = 0.0;
   out_5376171960193421519[277] = 0.0;
   out_5376171960193421519[278] = 0.0;
   out_5376171960193421519[279] = 0.0;
   out_5376171960193421519[280] = 0.0;
   out_5376171960193421519[281] = 0.0;
   out_5376171960193421519[282] = 0.0;
   out_5376171960193421519[283] = 0.0;
   out_5376171960193421519[284] = 0.0;
   out_5376171960193421519[285] = 1.0;
   out_5376171960193421519[286] = 0.0;
   out_5376171960193421519[287] = 0.0;
   out_5376171960193421519[288] = 0.0;
   out_5376171960193421519[289] = 0.0;
   out_5376171960193421519[290] = 0.0;
   out_5376171960193421519[291] = 0.0;
   out_5376171960193421519[292] = 0.0;
   out_5376171960193421519[293] = 0.0;
   out_5376171960193421519[294] = 0.0;
   out_5376171960193421519[295] = 0.0;
   out_5376171960193421519[296] = 0.0;
   out_5376171960193421519[297] = 0.0;
   out_5376171960193421519[298] = 0.0;
   out_5376171960193421519[299] = 0.0;
   out_5376171960193421519[300] = 0.0;
   out_5376171960193421519[301] = 0.0;
   out_5376171960193421519[302] = 0.0;
   out_5376171960193421519[303] = 0.0;
   out_5376171960193421519[304] = 1.0;
   out_5376171960193421519[305] = 0.0;
   out_5376171960193421519[306] = 0.0;
   out_5376171960193421519[307] = 0.0;
   out_5376171960193421519[308] = 0.0;
   out_5376171960193421519[309] = 0.0;
   out_5376171960193421519[310] = 0.0;
   out_5376171960193421519[311] = 0.0;
   out_5376171960193421519[312] = 0.0;
   out_5376171960193421519[313] = 0.0;
   out_5376171960193421519[314] = 0.0;
   out_5376171960193421519[315] = 0.0;
   out_5376171960193421519[316] = 0.0;
   out_5376171960193421519[317] = 0.0;
   out_5376171960193421519[318] = 0.0;
   out_5376171960193421519[319] = 0.0;
   out_5376171960193421519[320] = 0.0;
   out_5376171960193421519[321] = 0.0;
   out_5376171960193421519[322] = 0.0;
   out_5376171960193421519[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_3815398947254812702) {
   out_3815398947254812702[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_3815398947254812702[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_3815398947254812702[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_3815398947254812702[3] = dt*state[12] + state[3];
   out_3815398947254812702[4] = dt*state[13] + state[4];
   out_3815398947254812702[5] = dt*state[14] + state[5];
   out_3815398947254812702[6] = state[6];
   out_3815398947254812702[7] = state[7];
   out_3815398947254812702[8] = state[8];
   out_3815398947254812702[9] = state[9];
   out_3815398947254812702[10] = state[10];
   out_3815398947254812702[11] = state[11];
   out_3815398947254812702[12] = state[12];
   out_3815398947254812702[13] = state[13];
   out_3815398947254812702[14] = state[14];
   out_3815398947254812702[15] = state[15];
   out_3815398947254812702[16] = state[16];
   out_3815398947254812702[17] = state[17];
}
void F_fun(double *state, double dt, double *out_233270712529399381) {
   out_233270712529399381[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_233270712529399381[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_233270712529399381[2] = 0;
   out_233270712529399381[3] = 0;
   out_233270712529399381[4] = 0;
   out_233270712529399381[5] = 0;
   out_233270712529399381[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_233270712529399381[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_233270712529399381[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_233270712529399381[9] = 0;
   out_233270712529399381[10] = 0;
   out_233270712529399381[11] = 0;
   out_233270712529399381[12] = 0;
   out_233270712529399381[13] = 0;
   out_233270712529399381[14] = 0;
   out_233270712529399381[15] = 0;
   out_233270712529399381[16] = 0;
   out_233270712529399381[17] = 0;
   out_233270712529399381[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_233270712529399381[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_233270712529399381[20] = 0;
   out_233270712529399381[21] = 0;
   out_233270712529399381[22] = 0;
   out_233270712529399381[23] = 0;
   out_233270712529399381[24] = 0;
   out_233270712529399381[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_233270712529399381[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_233270712529399381[27] = 0;
   out_233270712529399381[28] = 0;
   out_233270712529399381[29] = 0;
   out_233270712529399381[30] = 0;
   out_233270712529399381[31] = 0;
   out_233270712529399381[32] = 0;
   out_233270712529399381[33] = 0;
   out_233270712529399381[34] = 0;
   out_233270712529399381[35] = 0;
   out_233270712529399381[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_233270712529399381[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_233270712529399381[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_233270712529399381[39] = 0;
   out_233270712529399381[40] = 0;
   out_233270712529399381[41] = 0;
   out_233270712529399381[42] = 0;
   out_233270712529399381[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_233270712529399381[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_233270712529399381[45] = 0;
   out_233270712529399381[46] = 0;
   out_233270712529399381[47] = 0;
   out_233270712529399381[48] = 0;
   out_233270712529399381[49] = 0;
   out_233270712529399381[50] = 0;
   out_233270712529399381[51] = 0;
   out_233270712529399381[52] = 0;
   out_233270712529399381[53] = 0;
   out_233270712529399381[54] = 0;
   out_233270712529399381[55] = 0;
   out_233270712529399381[56] = 0;
   out_233270712529399381[57] = 1;
   out_233270712529399381[58] = 0;
   out_233270712529399381[59] = 0;
   out_233270712529399381[60] = 0;
   out_233270712529399381[61] = 0;
   out_233270712529399381[62] = 0;
   out_233270712529399381[63] = 0;
   out_233270712529399381[64] = 0;
   out_233270712529399381[65] = 0;
   out_233270712529399381[66] = dt;
   out_233270712529399381[67] = 0;
   out_233270712529399381[68] = 0;
   out_233270712529399381[69] = 0;
   out_233270712529399381[70] = 0;
   out_233270712529399381[71] = 0;
   out_233270712529399381[72] = 0;
   out_233270712529399381[73] = 0;
   out_233270712529399381[74] = 0;
   out_233270712529399381[75] = 0;
   out_233270712529399381[76] = 1;
   out_233270712529399381[77] = 0;
   out_233270712529399381[78] = 0;
   out_233270712529399381[79] = 0;
   out_233270712529399381[80] = 0;
   out_233270712529399381[81] = 0;
   out_233270712529399381[82] = 0;
   out_233270712529399381[83] = 0;
   out_233270712529399381[84] = 0;
   out_233270712529399381[85] = dt;
   out_233270712529399381[86] = 0;
   out_233270712529399381[87] = 0;
   out_233270712529399381[88] = 0;
   out_233270712529399381[89] = 0;
   out_233270712529399381[90] = 0;
   out_233270712529399381[91] = 0;
   out_233270712529399381[92] = 0;
   out_233270712529399381[93] = 0;
   out_233270712529399381[94] = 0;
   out_233270712529399381[95] = 1;
   out_233270712529399381[96] = 0;
   out_233270712529399381[97] = 0;
   out_233270712529399381[98] = 0;
   out_233270712529399381[99] = 0;
   out_233270712529399381[100] = 0;
   out_233270712529399381[101] = 0;
   out_233270712529399381[102] = 0;
   out_233270712529399381[103] = 0;
   out_233270712529399381[104] = dt;
   out_233270712529399381[105] = 0;
   out_233270712529399381[106] = 0;
   out_233270712529399381[107] = 0;
   out_233270712529399381[108] = 0;
   out_233270712529399381[109] = 0;
   out_233270712529399381[110] = 0;
   out_233270712529399381[111] = 0;
   out_233270712529399381[112] = 0;
   out_233270712529399381[113] = 0;
   out_233270712529399381[114] = 1;
   out_233270712529399381[115] = 0;
   out_233270712529399381[116] = 0;
   out_233270712529399381[117] = 0;
   out_233270712529399381[118] = 0;
   out_233270712529399381[119] = 0;
   out_233270712529399381[120] = 0;
   out_233270712529399381[121] = 0;
   out_233270712529399381[122] = 0;
   out_233270712529399381[123] = 0;
   out_233270712529399381[124] = 0;
   out_233270712529399381[125] = 0;
   out_233270712529399381[126] = 0;
   out_233270712529399381[127] = 0;
   out_233270712529399381[128] = 0;
   out_233270712529399381[129] = 0;
   out_233270712529399381[130] = 0;
   out_233270712529399381[131] = 0;
   out_233270712529399381[132] = 0;
   out_233270712529399381[133] = 1;
   out_233270712529399381[134] = 0;
   out_233270712529399381[135] = 0;
   out_233270712529399381[136] = 0;
   out_233270712529399381[137] = 0;
   out_233270712529399381[138] = 0;
   out_233270712529399381[139] = 0;
   out_233270712529399381[140] = 0;
   out_233270712529399381[141] = 0;
   out_233270712529399381[142] = 0;
   out_233270712529399381[143] = 0;
   out_233270712529399381[144] = 0;
   out_233270712529399381[145] = 0;
   out_233270712529399381[146] = 0;
   out_233270712529399381[147] = 0;
   out_233270712529399381[148] = 0;
   out_233270712529399381[149] = 0;
   out_233270712529399381[150] = 0;
   out_233270712529399381[151] = 0;
   out_233270712529399381[152] = 1;
   out_233270712529399381[153] = 0;
   out_233270712529399381[154] = 0;
   out_233270712529399381[155] = 0;
   out_233270712529399381[156] = 0;
   out_233270712529399381[157] = 0;
   out_233270712529399381[158] = 0;
   out_233270712529399381[159] = 0;
   out_233270712529399381[160] = 0;
   out_233270712529399381[161] = 0;
   out_233270712529399381[162] = 0;
   out_233270712529399381[163] = 0;
   out_233270712529399381[164] = 0;
   out_233270712529399381[165] = 0;
   out_233270712529399381[166] = 0;
   out_233270712529399381[167] = 0;
   out_233270712529399381[168] = 0;
   out_233270712529399381[169] = 0;
   out_233270712529399381[170] = 0;
   out_233270712529399381[171] = 1;
   out_233270712529399381[172] = 0;
   out_233270712529399381[173] = 0;
   out_233270712529399381[174] = 0;
   out_233270712529399381[175] = 0;
   out_233270712529399381[176] = 0;
   out_233270712529399381[177] = 0;
   out_233270712529399381[178] = 0;
   out_233270712529399381[179] = 0;
   out_233270712529399381[180] = 0;
   out_233270712529399381[181] = 0;
   out_233270712529399381[182] = 0;
   out_233270712529399381[183] = 0;
   out_233270712529399381[184] = 0;
   out_233270712529399381[185] = 0;
   out_233270712529399381[186] = 0;
   out_233270712529399381[187] = 0;
   out_233270712529399381[188] = 0;
   out_233270712529399381[189] = 0;
   out_233270712529399381[190] = 1;
   out_233270712529399381[191] = 0;
   out_233270712529399381[192] = 0;
   out_233270712529399381[193] = 0;
   out_233270712529399381[194] = 0;
   out_233270712529399381[195] = 0;
   out_233270712529399381[196] = 0;
   out_233270712529399381[197] = 0;
   out_233270712529399381[198] = 0;
   out_233270712529399381[199] = 0;
   out_233270712529399381[200] = 0;
   out_233270712529399381[201] = 0;
   out_233270712529399381[202] = 0;
   out_233270712529399381[203] = 0;
   out_233270712529399381[204] = 0;
   out_233270712529399381[205] = 0;
   out_233270712529399381[206] = 0;
   out_233270712529399381[207] = 0;
   out_233270712529399381[208] = 0;
   out_233270712529399381[209] = 1;
   out_233270712529399381[210] = 0;
   out_233270712529399381[211] = 0;
   out_233270712529399381[212] = 0;
   out_233270712529399381[213] = 0;
   out_233270712529399381[214] = 0;
   out_233270712529399381[215] = 0;
   out_233270712529399381[216] = 0;
   out_233270712529399381[217] = 0;
   out_233270712529399381[218] = 0;
   out_233270712529399381[219] = 0;
   out_233270712529399381[220] = 0;
   out_233270712529399381[221] = 0;
   out_233270712529399381[222] = 0;
   out_233270712529399381[223] = 0;
   out_233270712529399381[224] = 0;
   out_233270712529399381[225] = 0;
   out_233270712529399381[226] = 0;
   out_233270712529399381[227] = 0;
   out_233270712529399381[228] = 1;
   out_233270712529399381[229] = 0;
   out_233270712529399381[230] = 0;
   out_233270712529399381[231] = 0;
   out_233270712529399381[232] = 0;
   out_233270712529399381[233] = 0;
   out_233270712529399381[234] = 0;
   out_233270712529399381[235] = 0;
   out_233270712529399381[236] = 0;
   out_233270712529399381[237] = 0;
   out_233270712529399381[238] = 0;
   out_233270712529399381[239] = 0;
   out_233270712529399381[240] = 0;
   out_233270712529399381[241] = 0;
   out_233270712529399381[242] = 0;
   out_233270712529399381[243] = 0;
   out_233270712529399381[244] = 0;
   out_233270712529399381[245] = 0;
   out_233270712529399381[246] = 0;
   out_233270712529399381[247] = 1;
   out_233270712529399381[248] = 0;
   out_233270712529399381[249] = 0;
   out_233270712529399381[250] = 0;
   out_233270712529399381[251] = 0;
   out_233270712529399381[252] = 0;
   out_233270712529399381[253] = 0;
   out_233270712529399381[254] = 0;
   out_233270712529399381[255] = 0;
   out_233270712529399381[256] = 0;
   out_233270712529399381[257] = 0;
   out_233270712529399381[258] = 0;
   out_233270712529399381[259] = 0;
   out_233270712529399381[260] = 0;
   out_233270712529399381[261] = 0;
   out_233270712529399381[262] = 0;
   out_233270712529399381[263] = 0;
   out_233270712529399381[264] = 0;
   out_233270712529399381[265] = 0;
   out_233270712529399381[266] = 1;
   out_233270712529399381[267] = 0;
   out_233270712529399381[268] = 0;
   out_233270712529399381[269] = 0;
   out_233270712529399381[270] = 0;
   out_233270712529399381[271] = 0;
   out_233270712529399381[272] = 0;
   out_233270712529399381[273] = 0;
   out_233270712529399381[274] = 0;
   out_233270712529399381[275] = 0;
   out_233270712529399381[276] = 0;
   out_233270712529399381[277] = 0;
   out_233270712529399381[278] = 0;
   out_233270712529399381[279] = 0;
   out_233270712529399381[280] = 0;
   out_233270712529399381[281] = 0;
   out_233270712529399381[282] = 0;
   out_233270712529399381[283] = 0;
   out_233270712529399381[284] = 0;
   out_233270712529399381[285] = 1;
   out_233270712529399381[286] = 0;
   out_233270712529399381[287] = 0;
   out_233270712529399381[288] = 0;
   out_233270712529399381[289] = 0;
   out_233270712529399381[290] = 0;
   out_233270712529399381[291] = 0;
   out_233270712529399381[292] = 0;
   out_233270712529399381[293] = 0;
   out_233270712529399381[294] = 0;
   out_233270712529399381[295] = 0;
   out_233270712529399381[296] = 0;
   out_233270712529399381[297] = 0;
   out_233270712529399381[298] = 0;
   out_233270712529399381[299] = 0;
   out_233270712529399381[300] = 0;
   out_233270712529399381[301] = 0;
   out_233270712529399381[302] = 0;
   out_233270712529399381[303] = 0;
   out_233270712529399381[304] = 1;
   out_233270712529399381[305] = 0;
   out_233270712529399381[306] = 0;
   out_233270712529399381[307] = 0;
   out_233270712529399381[308] = 0;
   out_233270712529399381[309] = 0;
   out_233270712529399381[310] = 0;
   out_233270712529399381[311] = 0;
   out_233270712529399381[312] = 0;
   out_233270712529399381[313] = 0;
   out_233270712529399381[314] = 0;
   out_233270712529399381[315] = 0;
   out_233270712529399381[316] = 0;
   out_233270712529399381[317] = 0;
   out_233270712529399381[318] = 0;
   out_233270712529399381[319] = 0;
   out_233270712529399381[320] = 0;
   out_233270712529399381[321] = 0;
   out_233270712529399381[322] = 0;
   out_233270712529399381[323] = 1;
}
void h_4(double *state, double *unused, double *out_9005208615051535439) {
   out_9005208615051535439[0] = state[6] + state[9];
   out_9005208615051535439[1] = state[7] + state[10];
   out_9005208615051535439[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_2101949881402472266) {
   out_2101949881402472266[0] = 0;
   out_2101949881402472266[1] = 0;
   out_2101949881402472266[2] = 0;
   out_2101949881402472266[3] = 0;
   out_2101949881402472266[4] = 0;
   out_2101949881402472266[5] = 0;
   out_2101949881402472266[6] = 1;
   out_2101949881402472266[7] = 0;
   out_2101949881402472266[8] = 0;
   out_2101949881402472266[9] = 1;
   out_2101949881402472266[10] = 0;
   out_2101949881402472266[11] = 0;
   out_2101949881402472266[12] = 0;
   out_2101949881402472266[13] = 0;
   out_2101949881402472266[14] = 0;
   out_2101949881402472266[15] = 0;
   out_2101949881402472266[16] = 0;
   out_2101949881402472266[17] = 0;
   out_2101949881402472266[18] = 0;
   out_2101949881402472266[19] = 0;
   out_2101949881402472266[20] = 0;
   out_2101949881402472266[21] = 0;
   out_2101949881402472266[22] = 0;
   out_2101949881402472266[23] = 0;
   out_2101949881402472266[24] = 0;
   out_2101949881402472266[25] = 1;
   out_2101949881402472266[26] = 0;
   out_2101949881402472266[27] = 0;
   out_2101949881402472266[28] = 1;
   out_2101949881402472266[29] = 0;
   out_2101949881402472266[30] = 0;
   out_2101949881402472266[31] = 0;
   out_2101949881402472266[32] = 0;
   out_2101949881402472266[33] = 0;
   out_2101949881402472266[34] = 0;
   out_2101949881402472266[35] = 0;
   out_2101949881402472266[36] = 0;
   out_2101949881402472266[37] = 0;
   out_2101949881402472266[38] = 0;
   out_2101949881402472266[39] = 0;
   out_2101949881402472266[40] = 0;
   out_2101949881402472266[41] = 0;
   out_2101949881402472266[42] = 0;
   out_2101949881402472266[43] = 0;
   out_2101949881402472266[44] = 1;
   out_2101949881402472266[45] = 0;
   out_2101949881402472266[46] = 0;
   out_2101949881402472266[47] = 1;
   out_2101949881402472266[48] = 0;
   out_2101949881402472266[49] = 0;
   out_2101949881402472266[50] = 0;
   out_2101949881402472266[51] = 0;
   out_2101949881402472266[52] = 0;
   out_2101949881402472266[53] = 0;
}
void h_10(double *state, double *unused, double *out_1970279033995613060) {
   out_1970279033995613060[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_1970279033995613060[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_1970279033995613060[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_6331390711387832978) {
   out_6331390711387832978[0] = 0;
   out_6331390711387832978[1] = 9.8100000000000005*cos(state[1]);
   out_6331390711387832978[2] = 0;
   out_6331390711387832978[3] = 0;
   out_6331390711387832978[4] = -state[8];
   out_6331390711387832978[5] = state[7];
   out_6331390711387832978[6] = 0;
   out_6331390711387832978[7] = state[5];
   out_6331390711387832978[8] = -state[4];
   out_6331390711387832978[9] = 0;
   out_6331390711387832978[10] = 0;
   out_6331390711387832978[11] = 0;
   out_6331390711387832978[12] = 1;
   out_6331390711387832978[13] = 0;
   out_6331390711387832978[14] = 0;
   out_6331390711387832978[15] = 1;
   out_6331390711387832978[16] = 0;
   out_6331390711387832978[17] = 0;
   out_6331390711387832978[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_6331390711387832978[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_6331390711387832978[20] = 0;
   out_6331390711387832978[21] = state[8];
   out_6331390711387832978[22] = 0;
   out_6331390711387832978[23] = -state[6];
   out_6331390711387832978[24] = -state[5];
   out_6331390711387832978[25] = 0;
   out_6331390711387832978[26] = state[3];
   out_6331390711387832978[27] = 0;
   out_6331390711387832978[28] = 0;
   out_6331390711387832978[29] = 0;
   out_6331390711387832978[30] = 0;
   out_6331390711387832978[31] = 1;
   out_6331390711387832978[32] = 0;
   out_6331390711387832978[33] = 0;
   out_6331390711387832978[34] = 1;
   out_6331390711387832978[35] = 0;
   out_6331390711387832978[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_6331390711387832978[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_6331390711387832978[38] = 0;
   out_6331390711387832978[39] = -state[7];
   out_6331390711387832978[40] = state[6];
   out_6331390711387832978[41] = 0;
   out_6331390711387832978[42] = state[4];
   out_6331390711387832978[43] = -state[3];
   out_6331390711387832978[44] = 0;
   out_6331390711387832978[45] = 0;
   out_6331390711387832978[46] = 0;
   out_6331390711387832978[47] = 0;
   out_6331390711387832978[48] = 0;
   out_6331390711387832978[49] = 0;
   out_6331390711387832978[50] = 1;
   out_6331390711387832978[51] = 0;
   out_6331390711387832978[52] = 0;
   out_6331390711387832978[53] = 1;
}
void h_13(double *state, double *unused, double *out_5704956212191255006) {
   out_5704956212191255006[0] = state[3];
   out_5704956212191255006[1] = state[4];
   out_5704956212191255006[2] = state[5];
}
void H_13(double *state, double *unused, double *out_5314223706734805067) {
   out_5314223706734805067[0] = 0;
   out_5314223706734805067[1] = 0;
   out_5314223706734805067[2] = 0;
   out_5314223706734805067[3] = 1;
   out_5314223706734805067[4] = 0;
   out_5314223706734805067[5] = 0;
   out_5314223706734805067[6] = 0;
   out_5314223706734805067[7] = 0;
   out_5314223706734805067[8] = 0;
   out_5314223706734805067[9] = 0;
   out_5314223706734805067[10] = 0;
   out_5314223706734805067[11] = 0;
   out_5314223706734805067[12] = 0;
   out_5314223706734805067[13] = 0;
   out_5314223706734805067[14] = 0;
   out_5314223706734805067[15] = 0;
   out_5314223706734805067[16] = 0;
   out_5314223706734805067[17] = 0;
   out_5314223706734805067[18] = 0;
   out_5314223706734805067[19] = 0;
   out_5314223706734805067[20] = 0;
   out_5314223706734805067[21] = 0;
   out_5314223706734805067[22] = 1;
   out_5314223706734805067[23] = 0;
   out_5314223706734805067[24] = 0;
   out_5314223706734805067[25] = 0;
   out_5314223706734805067[26] = 0;
   out_5314223706734805067[27] = 0;
   out_5314223706734805067[28] = 0;
   out_5314223706734805067[29] = 0;
   out_5314223706734805067[30] = 0;
   out_5314223706734805067[31] = 0;
   out_5314223706734805067[32] = 0;
   out_5314223706734805067[33] = 0;
   out_5314223706734805067[34] = 0;
   out_5314223706734805067[35] = 0;
   out_5314223706734805067[36] = 0;
   out_5314223706734805067[37] = 0;
   out_5314223706734805067[38] = 0;
   out_5314223706734805067[39] = 0;
   out_5314223706734805067[40] = 0;
   out_5314223706734805067[41] = 1;
   out_5314223706734805067[42] = 0;
   out_5314223706734805067[43] = 0;
   out_5314223706734805067[44] = 0;
   out_5314223706734805067[45] = 0;
   out_5314223706734805067[46] = 0;
   out_5314223706734805067[47] = 0;
   out_5314223706734805067[48] = 0;
   out_5314223706734805067[49] = 0;
   out_5314223706734805067[50] = 0;
   out_5314223706734805067[51] = 0;
   out_5314223706734805067[52] = 0;
   out_5314223706734805067[53] = 0;
}
void h_14(double *state, double *unused, double *out_8880471652323747083) {
   out_8880471652323747083[0] = state[6];
   out_8880471652323747083[1] = state[7];
   out_8880471652323747083[2] = state[8];
}
void H_14(double *state, double *unused, double *out_6065190737741956795) {
   out_6065190737741956795[0] = 0;
   out_6065190737741956795[1] = 0;
   out_6065190737741956795[2] = 0;
   out_6065190737741956795[3] = 0;
   out_6065190737741956795[4] = 0;
   out_6065190737741956795[5] = 0;
   out_6065190737741956795[6] = 1;
   out_6065190737741956795[7] = 0;
   out_6065190737741956795[8] = 0;
   out_6065190737741956795[9] = 0;
   out_6065190737741956795[10] = 0;
   out_6065190737741956795[11] = 0;
   out_6065190737741956795[12] = 0;
   out_6065190737741956795[13] = 0;
   out_6065190737741956795[14] = 0;
   out_6065190737741956795[15] = 0;
   out_6065190737741956795[16] = 0;
   out_6065190737741956795[17] = 0;
   out_6065190737741956795[18] = 0;
   out_6065190737741956795[19] = 0;
   out_6065190737741956795[20] = 0;
   out_6065190737741956795[21] = 0;
   out_6065190737741956795[22] = 0;
   out_6065190737741956795[23] = 0;
   out_6065190737741956795[24] = 0;
   out_6065190737741956795[25] = 1;
   out_6065190737741956795[26] = 0;
   out_6065190737741956795[27] = 0;
   out_6065190737741956795[28] = 0;
   out_6065190737741956795[29] = 0;
   out_6065190737741956795[30] = 0;
   out_6065190737741956795[31] = 0;
   out_6065190737741956795[32] = 0;
   out_6065190737741956795[33] = 0;
   out_6065190737741956795[34] = 0;
   out_6065190737741956795[35] = 0;
   out_6065190737741956795[36] = 0;
   out_6065190737741956795[37] = 0;
   out_6065190737741956795[38] = 0;
   out_6065190737741956795[39] = 0;
   out_6065190737741956795[40] = 0;
   out_6065190737741956795[41] = 0;
   out_6065190737741956795[42] = 0;
   out_6065190737741956795[43] = 0;
   out_6065190737741956795[44] = 1;
   out_6065190737741956795[45] = 0;
   out_6065190737741956795[46] = 0;
   out_6065190737741956795[47] = 0;
   out_6065190737741956795[48] = 0;
   out_6065190737741956795[49] = 0;
   out_6065190737741956795[50] = 0;
   out_6065190737741956795[51] = 0;
   out_6065190737741956795[52] = 0;
   out_6065190737741956795[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_5355823884921396832) {
  err_fun(nom_x, delta_x, out_5355823884921396832);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3674923795638276531) {
  inv_err_fun(nom_x, true_x, out_3674923795638276531);
}
void pose_H_mod_fun(double *state, double *out_5376171960193421519) {
  H_mod_fun(state, out_5376171960193421519);
}
void pose_f_fun(double *state, double dt, double *out_3815398947254812702) {
  f_fun(state,  dt, out_3815398947254812702);
}
void pose_F_fun(double *state, double dt, double *out_233270712529399381) {
  F_fun(state,  dt, out_233270712529399381);
}
void pose_h_4(double *state, double *unused, double *out_9005208615051535439) {
  h_4(state, unused, out_9005208615051535439);
}
void pose_H_4(double *state, double *unused, double *out_2101949881402472266) {
  H_4(state, unused, out_2101949881402472266);
}
void pose_h_10(double *state, double *unused, double *out_1970279033995613060) {
  h_10(state, unused, out_1970279033995613060);
}
void pose_H_10(double *state, double *unused, double *out_6331390711387832978) {
  H_10(state, unused, out_6331390711387832978);
}
void pose_h_13(double *state, double *unused, double *out_5704956212191255006) {
  h_13(state, unused, out_5704956212191255006);
}
void pose_H_13(double *state, double *unused, double *out_5314223706734805067) {
  H_13(state, unused, out_5314223706734805067);
}
void pose_h_14(double *state, double *unused, double *out_8880471652323747083) {
  h_14(state, unused, out_8880471652323747083);
}
void pose_H_14(double *state, double *unused, double *out_6065190737741956795) {
  H_14(state, unused, out_6065190737741956795);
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
