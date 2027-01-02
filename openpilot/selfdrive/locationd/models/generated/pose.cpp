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
void err_fun(double *nom_x, double *delta_x, double *out_8994969084898449455) {
   out_8994969084898449455[0] = delta_x[0] + nom_x[0];
   out_8994969084898449455[1] = delta_x[1] + nom_x[1];
   out_8994969084898449455[2] = delta_x[2] + nom_x[2];
   out_8994969084898449455[3] = delta_x[3] + nom_x[3];
   out_8994969084898449455[4] = delta_x[4] + nom_x[4];
   out_8994969084898449455[5] = delta_x[5] + nom_x[5];
   out_8994969084898449455[6] = delta_x[6] + nom_x[6];
   out_8994969084898449455[7] = delta_x[7] + nom_x[7];
   out_8994969084898449455[8] = delta_x[8] + nom_x[8];
   out_8994969084898449455[9] = delta_x[9] + nom_x[9];
   out_8994969084898449455[10] = delta_x[10] + nom_x[10];
   out_8994969084898449455[11] = delta_x[11] + nom_x[11];
   out_8994969084898449455[12] = delta_x[12] + nom_x[12];
   out_8994969084898449455[13] = delta_x[13] + nom_x[13];
   out_8994969084898449455[14] = delta_x[14] + nom_x[14];
   out_8994969084898449455[15] = delta_x[15] + nom_x[15];
   out_8994969084898449455[16] = delta_x[16] + nom_x[16];
   out_8994969084898449455[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8027025376643698194) {
   out_8027025376643698194[0] = -nom_x[0] + true_x[0];
   out_8027025376643698194[1] = -nom_x[1] + true_x[1];
   out_8027025376643698194[2] = -nom_x[2] + true_x[2];
   out_8027025376643698194[3] = -nom_x[3] + true_x[3];
   out_8027025376643698194[4] = -nom_x[4] + true_x[4];
   out_8027025376643698194[5] = -nom_x[5] + true_x[5];
   out_8027025376643698194[6] = -nom_x[6] + true_x[6];
   out_8027025376643698194[7] = -nom_x[7] + true_x[7];
   out_8027025376643698194[8] = -nom_x[8] + true_x[8];
   out_8027025376643698194[9] = -nom_x[9] + true_x[9];
   out_8027025376643698194[10] = -nom_x[10] + true_x[10];
   out_8027025376643698194[11] = -nom_x[11] + true_x[11];
   out_8027025376643698194[12] = -nom_x[12] + true_x[12];
   out_8027025376643698194[13] = -nom_x[13] + true_x[13];
   out_8027025376643698194[14] = -nom_x[14] + true_x[14];
   out_8027025376643698194[15] = -nom_x[15] + true_x[15];
   out_8027025376643698194[16] = -nom_x[16] + true_x[16];
   out_8027025376643698194[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_2470149639249143953) {
   out_2470149639249143953[0] = 1.0;
   out_2470149639249143953[1] = 0.0;
   out_2470149639249143953[2] = 0.0;
   out_2470149639249143953[3] = 0.0;
   out_2470149639249143953[4] = 0.0;
   out_2470149639249143953[5] = 0.0;
   out_2470149639249143953[6] = 0.0;
   out_2470149639249143953[7] = 0.0;
   out_2470149639249143953[8] = 0.0;
   out_2470149639249143953[9] = 0.0;
   out_2470149639249143953[10] = 0.0;
   out_2470149639249143953[11] = 0.0;
   out_2470149639249143953[12] = 0.0;
   out_2470149639249143953[13] = 0.0;
   out_2470149639249143953[14] = 0.0;
   out_2470149639249143953[15] = 0.0;
   out_2470149639249143953[16] = 0.0;
   out_2470149639249143953[17] = 0.0;
   out_2470149639249143953[18] = 0.0;
   out_2470149639249143953[19] = 1.0;
   out_2470149639249143953[20] = 0.0;
   out_2470149639249143953[21] = 0.0;
   out_2470149639249143953[22] = 0.0;
   out_2470149639249143953[23] = 0.0;
   out_2470149639249143953[24] = 0.0;
   out_2470149639249143953[25] = 0.0;
   out_2470149639249143953[26] = 0.0;
   out_2470149639249143953[27] = 0.0;
   out_2470149639249143953[28] = 0.0;
   out_2470149639249143953[29] = 0.0;
   out_2470149639249143953[30] = 0.0;
   out_2470149639249143953[31] = 0.0;
   out_2470149639249143953[32] = 0.0;
   out_2470149639249143953[33] = 0.0;
   out_2470149639249143953[34] = 0.0;
   out_2470149639249143953[35] = 0.0;
   out_2470149639249143953[36] = 0.0;
   out_2470149639249143953[37] = 0.0;
   out_2470149639249143953[38] = 1.0;
   out_2470149639249143953[39] = 0.0;
   out_2470149639249143953[40] = 0.0;
   out_2470149639249143953[41] = 0.0;
   out_2470149639249143953[42] = 0.0;
   out_2470149639249143953[43] = 0.0;
   out_2470149639249143953[44] = 0.0;
   out_2470149639249143953[45] = 0.0;
   out_2470149639249143953[46] = 0.0;
   out_2470149639249143953[47] = 0.0;
   out_2470149639249143953[48] = 0.0;
   out_2470149639249143953[49] = 0.0;
   out_2470149639249143953[50] = 0.0;
   out_2470149639249143953[51] = 0.0;
   out_2470149639249143953[52] = 0.0;
   out_2470149639249143953[53] = 0.0;
   out_2470149639249143953[54] = 0.0;
   out_2470149639249143953[55] = 0.0;
   out_2470149639249143953[56] = 0.0;
   out_2470149639249143953[57] = 1.0;
   out_2470149639249143953[58] = 0.0;
   out_2470149639249143953[59] = 0.0;
   out_2470149639249143953[60] = 0.0;
   out_2470149639249143953[61] = 0.0;
   out_2470149639249143953[62] = 0.0;
   out_2470149639249143953[63] = 0.0;
   out_2470149639249143953[64] = 0.0;
   out_2470149639249143953[65] = 0.0;
   out_2470149639249143953[66] = 0.0;
   out_2470149639249143953[67] = 0.0;
   out_2470149639249143953[68] = 0.0;
   out_2470149639249143953[69] = 0.0;
   out_2470149639249143953[70] = 0.0;
   out_2470149639249143953[71] = 0.0;
   out_2470149639249143953[72] = 0.0;
   out_2470149639249143953[73] = 0.0;
   out_2470149639249143953[74] = 0.0;
   out_2470149639249143953[75] = 0.0;
   out_2470149639249143953[76] = 1.0;
   out_2470149639249143953[77] = 0.0;
   out_2470149639249143953[78] = 0.0;
   out_2470149639249143953[79] = 0.0;
   out_2470149639249143953[80] = 0.0;
   out_2470149639249143953[81] = 0.0;
   out_2470149639249143953[82] = 0.0;
   out_2470149639249143953[83] = 0.0;
   out_2470149639249143953[84] = 0.0;
   out_2470149639249143953[85] = 0.0;
   out_2470149639249143953[86] = 0.0;
   out_2470149639249143953[87] = 0.0;
   out_2470149639249143953[88] = 0.0;
   out_2470149639249143953[89] = 0.0;
   out_2470149639249143953[90] = 0.0;
   out_2470149639249143953[91] = 0.0;
   out_2470149639249143953[92] = 0.0;
   out_2470149639249143953[93] = 0.0;
   out_2470149639249143953[94] = 0.0;
   out_2470149639249143953[95] = 1.0;
   out_2470149639249143953[96] = 0.0;
   out_2470149639249143953[97] = 0.0;
   out_2470149639249143953[98] = 0.0;
   out_2470149639249143953[99] = 0.0;
   out_2470149639249143953[100] = 0.0;
   out_2470149639249143953[101] = 0.0;
   out_2470149639249143953[102] = 0.0;
   out_2470149639249143953[103] = 0.0;
   out_2470149639249143953[104] = 0.0;
   out_2470149639249143953[105] = 0.0;
   out_2470149639249143953[106] = 0.0;
   out_2470149639249143953[107] = 0.0;
   out_2470149639249143953[108] = 0.0;
   out_2470149639249143953[109] = 0.0;
   out_2470149639249143953[110] = 0.0;
   out_2470149639249143953[111] = 0.0;
   out_2470149639249143953[112] = 0.0;
   out_2470149639249143953[113] = 0.0;
   out_2470149639249143953[114] = 1.0;
   out_2470149639249143953[115] = 0.0;
   out_2470149639249143953[116] = 0.0;
   out_2470149639249143953[117] = 0.0;
   out_2470149639249143953[118] = 0.0;
   out_2470149639249143953[119] = 0.0;
   out_2470149639249143953[120] = 0.0;
   out_2470149639249143953[121] = 0.0;
   out_2470149639249143953[122] = 0.0;
   out_2470149639249143953[123] = 0.0;
   out_2470149639249143953[124] = 0.0;
   out_2470149639249143953[125] = 0.0;
   out_2470149639249143953[126] = 0.0;
   out_2470149639249143953[127] = 0.0;
   out_2470149639249143953[128] = 0.0;
   out_2470149639249143953[129] = 0.0;
   out_2470149639249143953[130] = 0.0;
   out_2470149639249143953[131] = 0.0;
   out_2470149639249143953[132] = 0.0;
   out_2470149639249143953[133] = 1.0;
   out_2470149639249143953[134] = 0.0;
   out_2470149639249143953[135] = 0.0;
   out_2470149639249143953[136] = 0.0;
   out_2470149639249143953[137] = 0.0;
   out_2470149639249143953[138] = 0.0;
   out_2470149639249143953[139] = 0.0;
   out_2470149639249143953[140] = 0.0;
   out_2470149639249143953[141] = 0.0;
   out_2470149639249143953[142] = 0.0;
   out_2470149639249143953[143] = 0.0;
   out_2470149639249143953[144] = 0.0;
   out_2470149639249143953[145] = 0.0;
   out_2470149639249143953[146] = 0.0;
   out_2470149639249143953[147] = 0.0;
   out_2470149639249143953[148] = 0.0;
   out_2470149639249143953[149] = 0.0;
   out_2470149639249143953[150] = 0.0;
   out_2470149639249143953[151] = 0.0;
   out_2470149639249143953[152] = 1.0;
   out_2470149639249143953[153] = 0.0;
   out_2470149639249143953[154] = 0.0;
   out_2470149639249143953[155] = 0.0;
   out_2470149639249143953[156] = 0.0;
   out_2470149639249143953[157] = 0.0;
   out_2470149639249143953[158] = 0.0;
   out_2470149639249143953[159] = 0.0;
   out_2470149639249143953[160] = 0.0;
   out_2470149639249143953[161] = 0.0;
   out_2470149639249143953[162] = 0.0;
   out_2470149639249143953[163] = 0.0;
   out_2470149639249143953[164] = 0.0;
   out_2470149639249143953[165] = 0.0;
   out_2470149639249143953[166] = 0.0;
   out_2470149639249143953[167] = 0.0;
   out_2470149639249143953[168] = 0.0;
   out_2470149639249143953[169] = 0.0;
   out_2470149639249143953[170] = 0.0;
   out_2470149639249143953[171] = 1.0;
   out_2470149639249143953[172] = 0.0;
   out_2470149639249143953[173] = 0.0;
   out_2470149639249143953[174] = 0.0;
   out_2470149639249143953[175] = 0.0;
   out_2470149639249143953[176] = 0.0;
   out_2470149639249143953[177] = 0.0;
   out_2470149639249143953[178] = 0.0;
   out_2470149639249143953[179] = 0.0;
   out_2470149639249143953[180] = 0.0;
   out_2470149639249143953[181] = 0.0;
   out_2470149639249143953[182] = 0.0;
   out_2470149639249143953[183] = 0.0;
   out_2470149639249143953[184] = 0.0;
   out_2470149639249143953[185] = 0.0;
   out_2470149639249143953[186] = 0.0;
   out_2470149639249143953[187] = 0.0;
   out_2470149639249143953[188] = 0.0;
   out_2470149639249143953[189] = 0.0;
   out_2470149639249143953[190] = 1.0;
   out_2470149639249143953[191] = 0.0;
   out_2470149639249143953[192] = 0.0;
   out_2470149639249143953[193] = 0.0;
   out_2470149639249143953[194] = 0.0;
   out_2470149639249143953[195] = 0.0;
   out_2470149639249143953[196] = 0.0;
   out_2470149639249143953[197] = 0.0;
   out_2470149639249143953[198] = 0.0;
   out_2470149639249143953[199] = 0.0;
   out_2470149639249143953[200] = 0.0;
   out_2470149639249143953[201] = 0.0;
   out_2470149639249143953[202] = 0.0;
   out_2470149639249143953[203] = 0.0;
   out_2470149639249143953[204] = 0.0;
   out_2470149639249143953[205] = 0.0;
   out_2470149639249143953[206] = 0.0;
   out_2470149639249143953[207] = 0.0;
   out_2470149639249143953[208] = 0.0;
   out_2470149639249143953[209] = 1.0;
   out_2470149639249143953[210] = 0.0;
   out_2470149639249143953[211] = 0.0;
   out_2470149639249143953[212] = 0.0;
   out_2470149639249143953[213] = 0.0;
   out_2470149639249143953[214] = 0.0;
   out_2470149639249143953[215] = 0.0;
   out_2470149639249143953[216] = 0.0;
   out_2470149639249143953[217] = 0.0;
   out_2470149639249143953[218] = 0.0;
   out_2470149639249143953[219] = 0.0;
   out_2470149639249143953[220] = 0.0;
   out_2470149639249143953[221] = 0.0;
   out_2470149639249143953[222] = 0.0;
   out_2470149639249143953[223] = 0.0;
   out_2470149639249143953[224] = 0.0;
   out_2470149639249143953[225] = 0.0;
   out_2470149639249143953[226] = 0.0;
   out_2470149639249143953[227] = 0.0;
   out_2470149639249143953[228] = 1.0;
   out_2470149639249143953[229] = 0.0;
   out_2470149639249143953[230] = 0.0;
   out_2470149639249143953[231] = 0.0;
   out_2470149639249143953[232] = 0.0;
   out_2470149639249143953[233] = 0.0;
   out_2470149639249143953[234] = 0.0;
   out_2470149639249143953[235] = 0.0;
   out_2470149639249143953[236] = 0.0;
   out_2470149639249143953[237] = 0.0;
   out_2470149639249143953[238] = 0.0;
   out_2470149639249143953[239] = 0.0;
   out_2470149639249143953[240] = 0.0;
   out_2470149639249143953[241] = 0.0;
   out_2470149639249143953[242] = 0.0;
   out_2470149639249143953[243] = 0.0;
   out_2470149639249143953[244] = 0.0;
   out_2470149639249143953[245] = 0.0;
   out_2470149639249143953[246] = 0.0;
   out_2470149639249143953[247] = 1.0;
   out_2470149639249143953[248] = 0.0;
   out_2470149639249143953[249] = 0.0;
   out_2470149639249143953[250] = 0.0;
   out_2470149639249143953[251] = 0.0;
   out_2470149639249143953[252] = 0.0;
   out_2470149639249143953[253] = 0.0;
   out_2470149639249143953[254] = 0.0;
   out_2470149639249143953[255] = 0.0;
   out_2470149639249143953[256] = 0.0;
   out_2470149639249143953[257] = 0.0;
   out_2470149639249143953[258] = 0.0;
   out_2470149639249143953[259] = 0.0;
   out_2470149639249143953[260] = 0.0;
   out_2470149639249143953[261] = 0.0;
   out_2470149639249143953[262] = 0.0;
   out_2470149639249143953[263] = 0.0;
   out_2470149639249143953[264] = 0.0;
   out_2470149639249143953[265] = 0.0;
   out_2470149639249143953[266] = 1.0;
   out_2470149639249143953[267] = 0.0;
   out_2470149639249143953[268] = 0.0;
   out_2470149639249143953[269] = 0.0;
   out_2470149639249143953[270] = 0.0;
   out_2470149639249143953[271] = 0.0;
   out_2470149639249143953[272] = 0.0;
   out_2470149639249143953[273] = 0.0;
   out_2470149639249143953[274] = 0.0;
   out_2470149639249143953[275] = 0.0;
   out_2470149639249143953[276] = 0.0;
   out_2470149639249143953[277] = 0.0;
   out_2470149639249143953[278] = 0.0;
   out_2470149639249143953[279] = 0.0;
   out_2470149639249143953[280] = 0.0;
   out_2470149639249143953[281] = 0.0;
   out_2470149639249143953[282] = 0.0;
   out_2470149639249143953[283] = 0.0;
   out_2470149639249143953[284] = 0.0;
   out_2470149639249143953[285] = 1.0;
   out_2470149639249143953[286] = 0.0;
   out_2470149639249143953[287] = 0.0;
   out_2470149639249143953[288] = 0.0;
   out_2470149639249143953[289] = 0.0;
   out_2470149639249143953[290] = 0.0;
   out_2470149639249143953[291] = 0.0;
   out_2470149639249143953[292] = 0.0;
   out_2470149639249143953[293] = 0.0;
   out_2470149639249143953[294] = 0.0;
   out_2470149639249143953[295] = 0.0;
   out_2470149639249143953[296] = 0.0;
   out_2470149639249143953[297] = 0.0;
   out_2470149639249143953[298] = 0.0;
   out_2470149639249143953[299] = 0.0;
   out_2470149639249143953[300] = 0.0;
   out_2470149639249143953[301] = 0.0;
   out_2470149639249143953[302] = 0.0;
   out_2470149639249143953[303] = 0.0;
   out_2470149639249143953[304] = 1.0;
   out_2470149639249143953[305] = 0.0;
   out_2470149639249143953[306] = 0.0;
   out_2470149639249143953[307] = 0.0;
   out_2470149639249143953[308] = 0.0;
   out_2470149639249143953[309] = 0.0;
   out_2470149639249143953[310] = 0.0;
   out_2470149639249143953[311] = 0.0;
   out_2470149639249143953[312] = 0.0;
   out_2470149639249143953[313] = 0.0;
   out_2470149639249143953[314] = 0.0;
   out_2470149639249143953[315] = 0.0;
   out_2470149639249143953[316] = 0.0;
   out_2470149639249143953[317] = 0.0;
   out_2470149639249143953[318] = 0.0;
   out_2470149639249143953[319] = 0.0;
   out_2470149639249143953[320] = 0.0;
   out_2470149639249143953[321] = 0.0;
   out_2470149639249143953[322] = 0.0;
   out_2470149639249143953[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_1959706100615295247) {
   out_1959706100615295247[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_1959706100615295247[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_1959706100615295247[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_1959706100615295247[3] = dt*state[12] + state[3];
   out_1959706100615295247[4] = dt*state[13] + state[4];
   out_1959706100615295247[5] = dt*state[14] + state[5];
   out_1959706100615295247[6] = state[6];
   out_1959706100615295247[7] = state[7];
   out_1959706100615295247[8] = state[8];
   out_1959706100615295247[9] = state[9];
   out_1959706100615295247[10] = state[10];
   out_1959706100615295247[11] = state[11];
   out_1959706100615295247[12] = state[12];
   out_1959706100615295247[13] = state[13];
   out_1959706100615295247[14] = state[14];
   out_1959706100615295247[15] = state[15];
   out_1959706100615295247[16] = state[16];
   out_1959706100615295247[17] = state[17];
}
void F_fun(double *state, double dt, double *out_7128558768721331322) {
   out_7128558768721331322[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7128558768721331322[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7128558768721331322[2] = 0;
   out_7128558768721331322[3] = 0;
   out_7128558768721331322[4] = 0;
   out_7128558768721331322[5] = 0;
   out_7128558768721331322[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7128558768721331322[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7128558768721331322[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7128558768721331322[9] = 0;
   out_7128558768721331322[10] = 0;
   out_7128558768721331322[11] = 0;
   out_7128558768721331322[12] = 0;
   out_7128558768721331322[13] = 0;
   out_7128558768721331322[14] = 0;
   out_7128558768721331322[15] = 0;
   out_7128558768721331322[16] = 0;
   out_7128558768721331322[17] = 0;
   out_7128558768721331322[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7128558768721331322[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7128558768721331322[20] = 0;
   out_7128558768721331322[21] = 0;
   out_7128558768721331322[22] = 0;
   out_7128558768721331322[23] = 0;
   out_7128558768721331322[24] = 0;
   out_7128558768721331322[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7128558768721331322[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7128558768721331322[27] = 0;
   out_7128558768721331322[28] = 0;
   out_7128558768721331322[29] = 0;
   out_7128558768721331322[30] = 0;
   out_7128558768721331322[31] = 0;
   out_7128558768721331322[32] = 0;
   out_7128558768721331322[33] = 0;
   out_7128558768721331322[34] = 0;
   out_7128558768721331322[35] = 0;
   out_7128558768721331322[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7128558768721331322[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7128558768721331322[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7128558768721331322[39] = 0;
   out_7128558768721331322[40] = 0;
   out_7128558768721331322[41] = 0;
   out_7128558768721331322[42] = 0;
   out_7128558768721331322[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7128558768721331322[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7128558768721331322[45] = 0;
   out_7128558768721331322[46] = 0;
   out_7128558768721331322[47] = 0;
   out_7128558768721331322[48] = 0;
   out_7128558768721331322[49] = 0;
   out_7128558768721331322[50] = 0;
   out_7128558768721331322[51] = 0;
   out_7128558768721331322[52] = 0;
   out_7128558768721331322[53] = 0;
   out_7128558768721331322[54] = 0;
   out_7128558768721331322[55] = 0;
   out_7128558768721331322[56] = 0;
   out_7128558768721331322[57] = 1;
   out_7128558768721331322[58] = 0;
   out_7128558768721331322[59] = 0;
   out_7128558768721331322[60] = 0;
   out_7128558768721331322[61] = 0;
   out_7128558768721331322[62] = 0;
   out_7128558768721331322[63] = 0;
   out_7128558768721331322[64] = 0;
   out_7128558768721331322[65] = 0;
   out_7128558768721331322[66] = dt;
   out_7128558768721331322[67] = 0;
   out_7128558768721331322[68] = 0;
   out_7128558768721331322[69] = 0;
   out_7128558768721331322[70] = 0;
   out_7128558768721331322[71] = 0;
   out_7128558768721331322[72] = 0;
   out_7128558768721331322[73] = 0;
   out_7128558768721331322[74] = 0;
   out_7128558768721331322[75] = 0;
   out_7128558768721331322[76] = 1;
   out_7128558768721331322[77] = 0;
   out_7128558768721331322[78] = 0;
   out_7128558768721331322[79] = 0;
   out_7128558768721331322[80] = 0;
   out_7128558768721331322[81] = 0;
   out_7128558768721331322[82] = 0;
   out_7128558768721331322[83] = 0;
   out_7128558768721331322[84] = 0;
   out_7128558768721331322[85] = dt;
   out_7128558768721331322[86] = 0;
   out_7128558768721331322[87] = 0;
   out_7128558768721331322[88] = 0;
   out_7128558768721331322[89] = 0;
   out_7128558768721331322[90] = 0;
   out_7128558768721331322[91] = 0;
   out_7128558768721331322[92] = 0;
   out_7128558768721331322[93] = 0;
   out_7128558768721331322[94] = 0;
   out_7128558768721331322[95] = 1;
   out_7128558768721331322[96] = 0;
   out_7128558768721331322[97] = 0;
   out_7128558768721331322[98] = 0;
   out_7128558768721331322[99] = 0;
   out_7128558768721331322[100] = 0;
   out_7128558768721331322[101] = 0;
   out_7128558768721331322[102] = 0;
   out_7128558768721331322[103] = 0;
   out_7128558768721331322[104] = dt;
   out_7128558768721331322[105] = 0;
   out_7128558768721331322[106] = 0;
   out_7128558768721331322[107] = 0;
   out_7128558768721331322[108] = 0;
   out_7128558768721331322[109] = 0;
   out_7128558768721331322[110] = 0;
   out_7128558768721331322[111] = 0;
   out_7128558768721331322[112] = 0;
   out_7128558768721331322[113] = 0;
   out_7128558768721331322[114] = 1;
   out_7128558768721331322[115] = 0;
   out_7128558768721331322[116] = 0;
   out_7128558768721331322[117] = 0;
   out_7128558768721331322[118] = 0;
   out_7128558768721331322[119] = 0;
   out_7128558768721331322[120] = 0;
   out_7128558768721331322[121] = 0;
   out_7128558768721331322[122] = 0;
   out_7128558768721331322[123] = 0;
   out_7128558768721331322[124] = 0;
   out_7128558768721331322[125] = 0;
   out_7128558768721331322[126] = 0;
   out_7128558768721331322[127] = 0;
   out_7128558768721331322[128] = 0;
   out_7128558768721331322[129] = 0;
   out_7128558768721331322[130] = 0;
   out_7128558768721331322[131] = 0;
   out_7128558768721331322[132] = 0;
   out_7128558768721331322[133] = 1;
   out_7128558768721331322[134] = 0;
   out_7128558768721331322[135] = 0;
   out_7128558768721331322[136] = 0;
   out_7128558768721331322[137] = 0;
   out_7128558768721331322[138] = 0;
   out_7128558768721331322[139] = 0;
   out_7128558768721331322[140] = 0;
   out_7128558768721331322[141] = 0;
   out_7128558768721331322[142] = 0;
   out_7128558768721331322[143] = 0;
   out_7128558768721331322[144] = 0;
   out_7128558768721331322[145] = 0;
   out_7128558768721331322[146] = 0;
   out_7128558768721331322[147] = 0;
   out_7128558768721331322[148] = 0;
   out_7128558768721331322[149] = 0;
   out_7128558768721331322[150] = 0;
   out_7128558768721331322[151] = 0;
   out_7128558768721331322[152] = 1;
   out_7128558768721331322[153] = 0;
   out_7128558768721331322[154] = 0;
   out_7128558768721331322[155] = 0;
   out_7128558768721331322[156] = 0;
   out_7128558768721331322[157] = 0;
   out_7128558768721331322[158] = 0;
   out_7128558768721331322[159] = 0;
   out_7128558768721331322[160] = 0;
   out_7128558768721331322[161] = 0;
   out_7128558768721331322[162] = 0;
   out_7128558768721331322[163] = 0;
   out_7128558768721331322[164] = 0;
   out_7128558768721331322[165] = 0;
   out_7128558768721331322[166] = 0;
   out_7128558768721331322[167] = 0;
   out_7128558768721331322[168] = 0;
   out_7128558768721331322[169] = 0;
   out_7128558768721331322[170] = 0;
   out_7128558768721331322[171] = 1;
   out_7128558768721331322[172] = 0;
   out_7128558768721331322[173] = 0;
   out_7128558768721331322[174] = 0;
   out_7128558768721331322[175] = 0;
   out_7128558768721331322[176] = 0;
   out_7128558768721331322[177] = 0;
   out_7128558768721331322[178] = 0;
   out_7128558768721331322[179] = 0;
   out_7128558768721331322[180] = 0;
   out_7128558768721331322[181] = 0;
   out_7128558768721331322[182] = 0;
   out_7128558768721331322[183] = 0;
   out_7128558768721331322[184] = 0;
   out_7128558768721331322[185] = 0;
   out_7128558768721331322[186] = 0;
   out_7128558768721331322[187] = 0;
   out_7128558768721331322[188] = 0;
   out_7128558768721331322[189] = 0;
   out_7128558768721331322[190] = 1;
   out_7128558768721331322[191] = 0;
   out_7128558768721331322[192] = 0;
   out_7128558768721331322[193] = 0;
   out_7128558768721331322[194] = 0;
   out_7128558768721331322[195] = 0;
   out_7128558768721331322[196] = 0;
   out_7128558768721331322[197] = 0;
   out_7128558768721331322[198] = 0;
   out_7128558768721331322[199] = 0;
   out_7128558768721331322[200] = 0;
   out_7128558768721331322[201] = 0;
   out_7128558768721331322[202] = 0;
   out_7128558768721331322[203] = 0;
   out_7128558768721331322[204] = 0;
   out_7128558768721331322[205] = 0;
   out_7128558768721331322[206] = 0;
   out_7128558768721331322[207] = 0;
   out_7128558768721331322[208] = 0;
   out_7128558768721331322[209] = 1;
   out_7128558768721331322[210] = 0;
   out_7128558768721331322[211] = 0;
   out_7128558768721331322[212] = 0;
   out_7128558768721331322[213] = 0;
   out_7128558768721331322[214] = 0;
   out_7128558768721331322[215] = 0;
   out_7128558768721331322[216] = 0;
   out_7128558768721331322[217] = 0;
   out_7128558768721331322[218] = 0;
   out_7128558768721331322[219] = 0;
   out_7128558768721331322[220] = 0;
   out_7128558768721331322[221] = 0;
   out_7128558768721331322[222] = 0;
   out_7128558768721331322[223] = 0;
   out_7128558768721331322[224] = 0;
   out_7128558768721331322[225] = 0;
   out_7128558768721331322[226] = 0;
   out_7128558768721331322[227] = 0;
   out_7128558768721331322[228] = 1;
   out_7128558768721331322[229] = 0;
   out_7128558768721331322[230] = 0;
   out_7128558768721331322[231] = 0;
   out_7128558768721331322[232] = 0;
   out_7128558768721331322[233] = 0;
   out_7128558768721331322[234] = 0;
   out_7128558768721331322[235] = 0;
   out_7128558768721331322[236] = 0;
   out_7128558768721331322[237] = 0;
   out_7128558768721331322[238] = 0;
   out_7128558768721331322[239] = 0;
   out_7128558768721331322[240] = 0;
   out_7128558768721331322[241] = 0;
   out_7128558768721331322[242] = 0;
   out_7128558768721331322[243] = 0;
   out_7128558768721331322[244] = 0;
   out_7128558768721331322[245] = 0;
   out_7128558768721331322[246] = 0;
   out_7128558768721331322[247] = 1;
   out_7128558768721331322[248] = 0;
   out_7128558768721331322[249] = 0;
   out_7128558768721331322[250] = 0;
   out_7128558768721331322[251] = 0;
   out_7128558768721331322[252] = 0;
   out_7128558768721331322[253] = 0;
   out_7128558768721331322[254] = 0;
   out_7128558768721331322[255] = 0;
   out_7128558768721331322[256] = 0;
   out_7128558768721331322[257] = 0;
   out_7128558768721331322[258] = 0;
   out_7128558768721331322[259] = 0;
   out_7128558768721331322[260] = 0;
   out_7128558768721331322[261] = 0;
   out_7128558768721331322[262] = 0;
   out_7128558768721331322[263] = 0;
   out_7128558768721331322[264] = 0;
   out_7128558768721331322[265] = 0;
   out_7128558768721331322[266] = 1;
   out_7128558768721331322[267] = 0;
   out_7128558768721331322[268] = 0;
   out_7128558768721331322[269] = 0;
   out_7128558768721331322[270] = 0;
   out_7128558768721331322[271] = 0;
   out_7128558768721331322[272] = 0;
   out_7128558768721331322[273] = 0;
   out_7128558768721331322[274] = 0;
   out_7128558768721331322[275] = 0;
   out_7128558768721331322[276] = 0;
   out_7128558768721331322[277] = 0;
   out_7128558768721331322[278] = 0;
   out_7128558768721331322[279] = 0;
   out_7128558768721331322[280] = 0;
   out_7128558768721331322[281] = 0;
   out_7128558768721331322[282] = 0;
   out_7128558768721331322[283] = 0;
   out_7128558768721331322[284] = 0;
   out_7128558768721331322[285] = 1;
   out_7128558768721331322[286] = 0;
   out_7128558768721331322[287] = 0;
   out_7128558768721331322[288] = 0;
   out_7128558768721331322[289] = 0;
   out_7128558768721331322[290] = 0;
   out_7128558768721331322[291] = 0;
   out_7128558768721331322[292] = 0;
   out_7128558768721331322[293] = 0;
   out_7128558768721331322[294] = 0;
   out_7128558768721331322[295] = 0;
   out_7128558768721331322[296] = 0;
   out_7128558768721331322[297] = 0;
   out_7128558768721331322[298] = 0;
   out_7128558768721331322[299] = 0;
   out_7128558768721331322[300] = 0;
   out_7128558768721331322[301] = 0;
   out_7128558768721331322[302] = 0;
   out_7128558768721331322[303] = 0;
   out_7128558768721331322[304] = 1;
   out_7128558768721331322[305] = 0;
   out_7128558768721331322[306] = 0;
   out_7128558768721331322[307] = 0;
   out_7128558768721331322[308] = 0;
   out_7128558768721331322[309] = 0;
   out_7128558768721331322[310] = 0;
   out_7128558768721331322[311] = 0;
   out_7128558768721331322[312] = 0;
   out_7128558768721331322[313] = 0;
   out_7128558768721331322[314] = 0;
   out_7128558768721331322[315] = 0;
   out_7128558768721331322[316] = 0;
   out_7128558768721331322[317] = 0;
   out_7128558768721331322[318] = 0;
   out_7128558768721331322[319] = 0;
   out_7128558768721331322[320] = 0;
   out_7128558768721331322[321] = 0;
   out_7128558768721331322[322] = 0;
   out_7128558768721331322[323] = 1;
}
void h_4(double *state, double *unused, double *out_3858602606893791840) {
   out_3858602606893791840[0] = state[6] + state[9];
   out_3858602606893791840[1] = state[7] + state[10];
   out_3858602606893791840[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_7622668024288224688) {
   out_7622668024288224688[0] = 0;
   out_7622668024288224688[1] = 0;
   out_7622668024288224688[2] = 0;
   out_7622668024288224688[3] = 0;
   out_7622668024288224688[4] = 0;
   out_7622668024288224688[5] = 0;
   out_7622668024288224688[6] = 1;
   out_7622668024288224688[7] = 0;
   out_7622668024288224688[8] = 0;
   out_7622668024288224688[9] = 1;
   out_7622668024288224688[10] = 0;
   out_7622668024288224688[11] = 0;
   out_7622668024288224688[12] = 0;
   out_7622668024288224688[13] = 0;
   out_7622668024288224688[14] = 0;
   out_7622668024288224688[15] = 0;
   out_7622668024288224688[16] = 0;
   out_7622668024288224688[17] = 0;
   out_7622668024288224688[18] = 0;
   out_7622668024288224688[19] = 0;
   out_7622668024288224688[20] = 0;
   out_7622668024288224688[21] = 0;
   out_7622668024288224688[22] = 0;
   out_7622668024288224688[23] = 0;
   out_7622668024288224688[24] = 0;
   out_7622668024288224688[25] = 1;
   out_7622668024288224688[26] = 0;
   out_7622668024288224688[27] = 0;
   out_7622668024288224688[28] = 1;
   out_7622668024288224688[29] = 0;
   out_7622668024288224688[30] = 0;
   out_7622668024288224688[31] = 0;
   out_7622668024288224688[32] = 0;
   out_7622668024288224688[33] = 0;
   out_7622668024288224688[34] = 0;
   out_7622668024288224688[35] = 0;
   out_7622668024288224688[36] = 0;
   out_7622668024288224688[37] = 0;
   out_7622668024288224688[38] = 0;
   out_7622668024288224688[39] = 0;
   out_7622668024288224688[40] = 0;
   out_7622668024288224688[41] = 0;
   out_7622668024288224688[42] = 0;
   out_7622668024288224688[43] = 0;
   out_7622668024288224688[44] = 1;
   out_7622668024288224688[45] = 0;
   out_7622668024288224688[46] = 0;
   out_7622668024288224688[47] = 1;
   out_7622668024288224688[48] = 0;
   out_7622668024288224688[49] = 0;
   out_7622668024288224688[50] = 0;
   out_7622668024288224688[51] = 0;
   out_7622668024288224688[52] = 0;
   out_7622668024288224688[53] = 0;
}
void h_10(double *state, double *unused, double *out_2258224512553455978) {
   out_2258224512553455978[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_2258224512553455978[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_2258224512553455978[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_4032706122661027927) {
   out_4032706122661027927[0] = 0;
   out_4032706122661027927[1] = 9.8100000000000005*cos(state[1]);
   out_4032706122661027927[2] = 0;
   out_4032706122661027927[3] = 0;
   out_4032706122661027927[4] = -state[8];
   out_4032706122661027927[5] = state[7];
   out_4032706122661027927[6] = 0;
   out_4032706122661027927[7] = state[5];
   out_4032706122661027927[8] = -state[4];
   out_4032706122661027927[9] = 0;
   out_4032706122661027927[10] = 0;
   out_4032706122661027927[11] = 0;
   out_4032706122661027927[12] = 1;
   out_4032706122661027927[13] = 0;
   out_4032706122661027927[14] = 0;
   out_4032706122661027927[15] = 1;
   out_4032706122661027927[16] = 0;
   out_4032706122661027927[17] = 0;
   out_4032706122661027927[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_4032706122661027927[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_4032706122661027927[20] = 0;
   out_4032706122661027927[21] = state[8];
   out_4032706122661027927[22] = 0;
   out_4032706122661027927[23] = -state[6];
   out_4032706122661027927[24] = -state[5];
   out_4032706122661027927[25] = 0;
   out_4032706122661027927[26] = state[3];
   out_4032706122661027927[27] = 0;
   out_4032706122661027927[28] = 0;
   out_4032706122661027927[29] = 0;
   out_4032706122661027927[30] = 0;
   out_4032706122661027927[31] = 1;
   out_4032706122661027927[32] = 0;
   out_4032706122661027927[33] = 0;
   out_4032706122661027927[34] = 1;
   out_4032706122661027927[35] = 0;
   out_4032706122661027927[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_4032706122661027927[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_4032706122661027927[38] = 0;
   out_4032706122661027927[39] = -state[7];
   out_4032706122661027927[40] = state[6];
   out_4032706122661027927[41] = 0;
   out_4032706122661027927[42] = state[4];
   out_4032706122661027927[43] = -state[3];
   out_4032706122661027927[44] = 0;
   out_4032706122661027927[45] = 0;
   out_4032706122661027927[46] = 0;
   out_4032706122661027927[47] = 0;
   out_4032706122661027927[48] = 0;
   out_4032706122661027927[49] = 0;
   out_4032706122661027927[50] = 1;
   out_4032706122661027927[51] = 0;
   out_4032706122661027927[52] = 0;
   out_4032706122661027927[53] = 1;
}
void h_13(double *state, double *unused, double *out_3224524009719958591) {
   out_3224524009719958591[0] = state[3];
   out_3224524009719958591[1] = state[4];
   out_3224524009719958591[2] = state[5];
}
void H_13(double *state, double *unused, double *out_7611802224088994127) {
   out_7611802224088994127[0] = 0;
   out_7611802224088994127[1] = 0;
   out_7611802224088994127[2] = 0;
   out_7611802224088994127[3] = 1;
   out_7611802224088994127[4] = 0;
   out_7611802224088994127[5] = 0;
   out_7611802224088994127[6] = 0;
   out_7611802224088994127[7] = 0;
   out_7611802224088994127[8] = 0;
   out_7611802224088994127[9] = 0;
   out_7611802224088994127[10] = 0;
   out_7611802224088994127[11] = 0;
   out_7611802224088994127[12] = 0;
   out_7611802224088994127[13] = 0;
   out_7611802224088994127[14] = 0;
   out_7611802224088994127[15] = 0;
   out_7611802224088994127[16] = 0;
   out_7611802224088994127[17] = 0;
   out_7611802224088994127[18] = 0;
   out_7611802224088994127[19] = 0;
   out_7611802224088994127[20] = 0;
   out_7611802224088994127[21] = 0;
   out_7611802224088994127[22] = 1;
   out_7611802224088994127[23] = 0;
   out_7611802224088994127[24] = 0;
   out_7611802224088994127[25] = 0;
   out_7611802224088994127[26] = 0;
   out_7611802224088994127[27] = 0;
   out_7611802224088994127[28] = 0;
   out_7611802224088994127[29] = 0;
   out_7611802224088994127[30] = 0;
   out_7611802224088994127[31] = 0;
   out_7611802224088994127[32] = 0;
   out_7611802224088994127[33] = 0;
   out_7611802224088994127[34] = 0;
   out_7611802224088994127[35] = 0;
   out_7611802224088994127[36] = 0;
   out_7611802224088994127[37] = 0;
   out_7611802224088994127[38] = 0;
   out_7611802224088994127[39] = 0;
   out_7611802224088994127[40] = 0;
   out_7611802224088994127[41] = 1;
   out_7611802224088994127[42] = 0;
   out_7611802224088994127[43] = 0;
   out_7611802224088994127[44] = 0;
   out_7611802224088994127[45] = 0;
   out_7611802224088994127[46] = 0;
   out_7611802224088994127[47] = 0;
   out_7611802224088994127[48] = 0;
   out_7611802224088994127[49] = 0;
   out_7611802224088994127[50] = 0;
   out_7611802224088994127[51] = 0;
   out_7611802224088994127[52] = 0;
   out_7611802224088994127[53] = 0;
}
void h_14(double *state, double *unused, double *out_8750640961643718112) {
   out_8750640961643718112[0] = state[6];
   out_8750640961643718112[1] = state[7];
   out_8750640961643718112[2] = state[8];
}
void H_14(double *state, double *unused, double *out_6860835193081842399) {
   out_6860835193081842399[0] = 0;
   out_6860835193081842399[1] = 0;
   out_6860835193081842399[2] = 0;
   out_6860835193081842399[3] = 0;
   out_6860835193081842399[4] = 0;
   out_6860835193081842399[5] = 0;
   out_6860835193081842399[6] = 1;
   out_6860835193081842399[7] = 0;
   out_6860835193081842399[8] = 0;
   out_6860835193081842399[9] = 0;
   out_6860835193081842399[10] = 0;
   out_6860835193081842399[11] = 0;
   out_6860835193081842399[12] = 0;
   out_6860835193081842399[13] = 0;
   out_6860835193081842399[14] = 0;
   out_6860835193081842399[15] = 0;
   out_6860835193081842399[16] = 0;
   out_6860835193081842399[17] = 0;
   out_6860835193081842399[18] = 0;
   out_6860835193081842399[19] = 0;
   out_6860835193081842399[20] = 0;
   out_6860835193081842399[21] = 0;
   out_6860835193081842399[22] = 0;
   out_6860835193081842399[23] = 0;
   out_6860835193081842399[24] = 0;
   out_6860835193081842399[25] = 1;
   out_6860835193081842399[26] = 0;
   out_6860835193081842399[27] = 0;
   out_6860835193081842399[28] = 0;
   out_6860835193081842399[29] = 0;
   out_6860835193081842399[30] = 0;
   out_6860835193081842399[31] = 0;
   out_6860835193081842399[32] = 0;
   out_6860835193081842399[33] = 0;
   out_6860835193081842399[34] = 0;
   out_6860835193081842399[35] = 0;
   out_6860835193081842399[36] = 0;
   out_6860835193081842399[37] = 0;
   out_6860835193081842399[38] = 0;
   out_6860835193081842399[39] = 0;
   out_6860835193081842399[40] = 0;
   out_6860835193081842399[41] = 0;
   out_6860835193081842399[42] = 0;
   out_6860835193081842399[43] = 0;
   out_6860835193081842399[44] = 1;
   out_6860835193081842399[45] = 0;
   out_6860835193081842399[46] = 0;
   out_6860835193081842399[47] = 0;
   out_6860835193081842399[48] = 0;
   out_6860835193081842399[49] = 0;
   out_6860835193081842399[50] = 0;
   out_6860835193081842399[51] = 0;
   out_6860835193081842399[52] = 0;
   out_6860835193081842399[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_8994969084898449455) {
  err_fun(nom_x, delta_x, out_8994969084898449455);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8027025376643698194) {
  inv_err_fun(nom_x, true_x, out_8027025376643698194);
}
void pose_H_mod_fun(double *state, double *out_2470149639249143953) {
  H_mod_fun(state, out_2470149639249143953);
}
void pose_f_fun(double *state, double dt, double *out_1959706100615295247) {
  f_fun(state,  dt, out_1959706100615295247);
}
void pose_F_fun(double *state, double dt, double *out_7128558768721331322) {
  F_fun(state,  dt, out_7128558768721331322);
}
void pose_h_4(double *state, double *unused, double *out_3858602606893791840) {
  h_4(state, unused, out_3858602606893791840);
}
void pose_H_4(double *state, double *unused, double *out_7622668024288224688) {
  H_4(state, unused, out_7622668024288224688);
}
void pose_h_10(double *state, double *unused, double *out_2258224512553455978) {
  h_10(state, unused, out_2258224512553455978);
}
void pose_H_10(double *state, double *unused, double *out_4032706122661027927) {
  H_10(state, unused, out_4032706122661027927);
}
void pose_h_13(double *state, double *unused, double *out_3224524009719958591) {
  h_13(state, unused, out_3224524009719958591);
}
void pose_H_13(double *state, double *unused, double *out_7611802224088994127) {
  H_13(state, unused, out_7611802224088994127);
}
void pose_h_14(double *state, double *unused, double *out_8750640961643718112) {
  h_14(state, unused, out_8750640961643718112);
}
void pose_H_14(double *state, double *unused, double *out_6860835193081842399) {
  H_14(state, unused, out_6860835193081842399);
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
