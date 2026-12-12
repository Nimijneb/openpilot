#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_3243261123802944483) {
   out_3243261123802944483[0] = delta_x[0] + nom_x[0];
   out_3243261123802944483[1] = delta_x[1] + nom_x[1];
   out_3243261123802944483[2] = delta_x[2] + nom_x[2];
   out_3243261123802944483[3] = delta_x[3] + nom_x[3];
   out_3243261123802944483[4] = delta_x[4] + nom_x[4];
   out_3243261123802944483[5] = delta_x[5] + nom_x[5];
   out_3243261123802944483[6] = delta_x[6] + nom_x[6];
   out_3243261123802944483[7] = delta_x[7] + nom_x[7];
   out_3243261123802944483[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8356707575797369518) {
   out_8356707575797369518[0] = -nom_x[0] + true_x[0];
   out_8356707575797369518[1] = -nom_x[1] + true_x[1];
   out_8356707575797369518[2] = -nom_x[2] + true_x[2];
   out_8356707575797369518[3] = -nom_x[3] + true_x[3];
   out_8356707575797369518[4] = -nom_x[4] + true_x[4];
   out_8356707575797369518[5] = -nom_x[5] + true_x[5];
   out_8356707575797369518[6] = -nom_x[6] + true_x[6];
   out_8356707575797369518[7] = -nom_x[7] + true_x[7];
   out_8356707575797369518[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_6814853983878549178) {
   out_6814853983878549178[0] = 1.0;
   out_6814853983878549178[1] = 0.0;
   out_6814853983878549178[2] = 0.0;
   out_6814853983878549178[3] = 0.0;
   out_6814853983878549178[4] = 0.0;
   out_6814853983878549178[5] = 0.0;
   out_6814853983878549178[6] = 0.0;
   out_6814853983878549178[7] = 0.0;
   out_6814853983878549178[8] = 0.0;
   out_6814853983878549178[9] = 0.0;
   out_6814853983878549178[10] = 1.0;
   out_6814853983878549178[11] = 0.0;
   out_6814853983878549178[12] = 0.0;
   out_6814853983878549178[13] = 0.0;
   out_6814853983878549178[14] = 0.0;
   out_6814853983878549178[15] = 0.0;
   out_6814853983878549178[16] = 0.0;
   out_6814853983878549178[17] = 0.0;
   out_6814853983878549178[18] = 0.0;
   out_6814853983878549178[19] = 0.0;
   out_6814853983878549178[20] = 1.0;
   out_6814853983878549178[21] = 0.0;
   out_6814853983878549178[22] = 0.0;
   out_6814853983878549178[23] = 0.0;
   out_6814853983878549178[24] = 0.0;
   out_6814853983878549178[25] = 0.0;
   out_6814853983878549178[26] = 0.0;
   out_6814853983878549178[27] = 0.0;
   out_6814853983878549178[28] = 0.0;
   out_6814853983878549178[29] = 0.0;
   out_6814853983878549178[30] = 1.0;
   out_6814853983878549178[31] = 0.0;
   out_6814853983878549178[32] = 0.0;
   out_6814853983878549178[33] = 0.0;
   out_6814853983878549178[34] = 0.0;
   out_6814853983878549178[35] = 0.0;
   out_6814853983878549178[36] = 0.0;
   out_6814853983878549178[37] = 0.0;
   out_6814853983878549178[38] = 0.0;
   out_6814853983878549178[39] = 0.0;
   out_6814853983878549178[40] = 1.0;
   out_6814853983878549178[41] = 0.0;
   out_6814853983878549178[42] = 0.0;
   out_6814853983878549178[43] = 0.0;
   out_6814853983878549178[44] = 0.0;
   out_6814853983878549178[45] = 0.0;
   out_6814853983878549178[46] = 0.0;
   out_6814853983878549178[47] = 0.0;
   out_6814853983878549178[48] = 0.0;
   out_6814853983878549178[49] = 0.0;
   out_6814853983878549178[50] = 1.0;
   out_6814853983878549178[51] = 0.0;
   out_6814853983878549178[52] = 0.0;
   out_6814853983878549178[53] = 0.0;
   out_6814853983878549178[54] = 0.0;
   out_6814853983878549178[55] = 0.0;
   out_6814853983878549178[56] = 0.0;
   out_6814853983878549178[57] = 0.0;
   out_6814853983878549178[58] = 0.0;
   out_6814853983878549178[59] = 0.0;
   out_6814853983878549178[60] = 1.0;
   out_6814853983878549178[61] = 0.0;
   out_6814853983878549178[62] = 0.0;
   out_6814853983878549178[63] = 0.0;
   out_6814853983878549178[64] = 0.0;
   out_6814853983878549178[65] = 0.0;
   out_6814853983878549178[66] = 0.0;
   out_6814853983878549178[67] = 0.0;
   out_6814853983878549178[68] = 0.0;
   out_6814853983878549178[69] = 0.0;
   out_6814853983878549178[70] = 1.0;
   out_6814853983878549178[71] = 0.0;
   out_6814853983878549178[72] = 0.0;
   out_6814853983878549178[73] = 0.0;
   out_6814853983878549178[74] = 0.0;
   out_6814853983878549178[75] = 0.0;
   out_6814853983878549178[76] = 0.0;
   out_6814853983878549178[77] = 0.0;
   out_6814853983878549178[78] = 0.0;
   out_6814853983878549178[79] = 0.0;
   out_6814853983878549178[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_3165418571473627770) {
   out_3165418571473627770[0] = state[0];
   out_3165418571473627770[1] = state[1];
   out_3165418571473627770[2] = state[2];
   out_3165418571473627770[3] = state[3];
   out_3165418571473627770[4] = state[4];
   out_3165418571473627770[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_3165418571473627770[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_3165418571473627770[7] = state[7];
   out_3165418571473627770[8] = state[8];
}
void F_fun(double *state, double dt, double *out_2936949555243498850) {
   out_2936949555243498850[0] = 1;
   out_2936949555243498850[1] = 0;
   out_2936949555243498850[2] = 0;
   out_2936949555243498850[3] = 0;
   out_2936949555243498850[4] = 0;
   out_2936949555243498850[5] = 0;
   out_2936949555243498850[6] = 0;
   out_2936949555243498850[7] = 0;
   out_2936949555243498850[8] = 0;
   out_2936949555243498850[9] = 0;
   out_2936949555243498850[10] = 1;
   out_2936949555243498850[11] = 0;
   out_2936949555243498850[12] = 0;
   out_2936949555243498850[13] = 0;
   out_2936949555243498850[14] = 0;
   out_2936949555243498850[15] = 0;
   out_2936949555243498850[16] = 0;
   out_2936949555243498850[17] = 0;
   out_2936949555243498850[18] = 0;
   out_2936949555243498850[19] = 0;
   out_2936949555243498850[20] = 1;
   out_2936949555243498850[21] = 0;
   out_2936949555243498850[22] = 0;
   out_2936949555243498850[23] = 0;
   out_2936949555243498850[24] = 0;
   out_2936949555243498850[25] = 0;
   out_2936949555243498850[26] = 0;
   out_2936949555243498850[27] = 0;
   out_2936949555243498850[28] = 0;
   out_2936949555243498850[29] = 0;
   out_2936949555243498850[30] = 1;
   out_2936949555243498850[31] = 0;
   out_2936949555243498850[32] = 0;
   out_2936949555243498850[33] = 0;
   out_2936949555243498850[34] = 0;
   out_2936949555243498850[35] = 0;
   out_2936949555243498850[36] = 0;
   out_2936949555243498850[37] = 0;
   out_2936949555243498850[38] = 0;
   out_2936949555243498850[39] = 0;
   out_2936949555243498850[40] = 1;
   out_2936949555243498850[41] = 0;
   out_2936949555243498850[42] = 0;
   out_2936949555243498850[43] = 0;
   out_2936949555243498850[44] = 0;
   out_2936949555243498850[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_2936949555243498850[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_2936949555243498850[47] = -dt*stiffness_front*state[0]/state[1];
   out_2936949555243498850[48] = -dt*stiffness_front*state[0]/state[1];
   out_2936949555243498850[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_2936949555243498850[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_2936949555243498850[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_2936949555243498850[52] = dt*stiffness_front*state[0]/state[1];
   out_2936949555243498850[53] = -9.8100000000000005*dt;
   out_2936949555243498850[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_2936949555243498850[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_2936949555243498850[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2936949555243498850[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2936949555243498850[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_2936949555243498850[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_2936949555243498850[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_2936949555243498850[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2936949555243498850[62] = 0;
   out_2936949555243498850[63] = 0;
   out_2936949555243498850[64] = 0;
   out_2936949555243498850[65] = 0;
   out_2936949555243498850[66] = 0;
   out_2936949555243498850[67] = 0;
   out_2936949555243498850[68] = 0;
   out_2936949555243498850[69] = 0;
   out_2936949555243498850[70] = 1;
   out_2936949555243498850[71] = 0;
   out_2936949555243498850[72] = 0;
   out_2936949555243498850[73] = 0;
   out_2936949555243498850[74] = 0;
   out_2936949555243498850[75] = 0;
   out_2936949555243498850[76] = 0;
   out_2936949555243498850[77] = 0;
   out_2936949555243498850[78] = 0;
   out_2936949555243498850[79] = 0;
   out_2936949555243498850[80] = 1;
}
void h_25(double *state, double *unused, double *out_3752670508912365645) {
   out_3752670508912365645[0] = state[6];
}
void H_25(double *state, double *unused, double *out_8108841451185637290) {
   out_8108841451185637290[0] = 0;
   out_8108841451185637290[1] = 0;
   out_8108841451185637290[2] = 0;
   out_8108841451185637290[3] = 0;
   out_8108841451185637290[4] = 0;
   out_8108841451185637290[5] = 0;
   out_8108841451185637290[6] = 1;
   out_8108841451185637290[7] = 0;
   out_8108841451185637290[8] = 0;
}
void h_24(double *state, double *unused, double *out_5760728444763082249) {
   out_5760728444763082249[0] = state[4];
   out_5760728444763082249[1] = state[5];
}
void H_24(double *state, double *unused, double *out_8112194838545045764) {
   out_8112194838545045764[0] = 0;
   out_8112194838545045764[1] = 0;
   out_8112194838545045764[2] = 0;
   out_8112194838545045764[3] = 0;
   out_8112194838545045764[4] = 1;
   out_8112194838545045764[5] = 0;
   out_8112194838545045764[6] = 0;
   out_8112194838545045764[7] = 0;
   out_8112194838545045764[8] = 0;
   out_8112194838545045764[9] = 0;
   out_8112194838545045764[10] = 0;
   out_8112194838545045764[11] = 0;
   out_8112194838545045764[12] = 0;
   out_8112194838545045764[13] = 0;
   out_8112194838545045764[14] = 1;
   out_8112194838545045764[15] = 0;
   out_8112194838545045764[16] = 0;
   out_8112194838545045764[17] = 0;
}
void h_30(double *state, double *unused, double *out_1773386927638657468) {
   out_1773386927638657468[0] = state[4];
}
void H_30(double *state, double *unused, double *out_3421212281032297571) {
   out_3421212281032297571[0] = 0;
   out_3421212281032297571[1] = 0;
   out_3421212281032297571[2] = 0;
   out_3421212281032297571[3] = 0;
   out_3421212281032297571[4] = 1;
   out_3421212281032297571[5] = 0;
   out_3421212281032297571[6] = 0;
   out_3421212281032297571[7] = 0;
   out_3421212281032297571[8] = 0;
}
void h_26(double *state, double *unused, double *out_7416116798719614303) {
   out_7416116798719614303[0] = state[7];
}
void H_26(double *state, double *unused, double *out_4367338132311581066) {
   out_4367338132311581066[0] = 0;
   out_4367338132311581066[1] = 0;
   out_4367338132311581066[2] = 0;
   out_4367338132311581066[3] = 0;
   out_4367338132311581066[4] = 0;
   out_4367338132311581066[5] = 0;
   out_4367338132311581066[6] = 0;
   out_4367338132311581066[7] = 1;
   out_4367338132311581066[8] = 0;
}
void h_27(double *state, double *unused, double *out_8447622507337012503) {
   out_8447622507337012503[0] = state[3];
}
void H_27(double *state, double *unused, double *out_5595975592832722482) {
   out_5595975592832722482[0] = 0;
   out_5595975592832722482[1] = 0;
   out_5595975592832722482[2] = 0;
   out_5595975592832722482[3] = 1;
   out_5595975592832722482[4] = 0;
   out_5595975592832722482[5] = 0;
   out_5595975592832722482[6] = 0;
   out_5595975592832722482[7] = 0;
   out_5595975592832722482[8] = 0;
}
void h_29(double *state, double *unused, double *out_3228286340022188177) {
   out_3228286340022188177[0] = state[1];
}
void H_29(double *state, double *unused, double *out_2910980936717905387) {
   out_2910980936717905387[0] = 0;
   out_2910980936717905387[1] = 1;
   out_2910980936717905387[2] = 0;
   out_2910980936717905387[3] = 0;
   out_2910980936717905387[4] = 0;
   out_2910980936717905387[5] = 0;
   out_2910980936717905387[6] = 0;
   out_2910980936717905387[7] = 0;
   out_2910980936717905387[8] = 0;
}
void h_28(double *state, double *unused, double *out_9055611713470876678) {
   out_9055611713470876678[0] = state[0];
}
void H_28(double *state, double *unused, double *out_7993379953787435961) {
   out_7993379953787435961[0] = 1;
   out_7993379953787435961[1] = 0;
   out_7993379953787435961[2] = 0;
   out_7993379953787435961[3] = 0;
   out_7993379953787435961[4] = 0;
   out_7993379953787435961[5] = 0;
   out_7993379953787435961[6] = 0;
   out_7993379953787435961[7] = 0;
   out_7993379953787435961[8] = 0;
}
void h_31(double *state, double *unused, double *out_5686030518177185707) {
   out_5686030518177185707[0] = state[8];
}
void H_31(double *state, double *unused, double *out_8139487413062597718) {
   out_8139487413062597718[0] = 0;
   out_8139487413062597718[1] = 0;
   out_8139487413062597718[2] = 0;
   out_8139487413062597718[3] = 0;
   out_8139487413062597718[4] = 0;
   out_8139487413062597718[5] = 0;
   out_8139487413062597718[6] = 0;
   out_8139487413062597718[7] = 0;
   out_8139487413062597718[8] = 1;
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

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_3243261123802944483) {
  err_fun(nom_x, delta_x, out_3243261123802944483);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8356707575797369518) {
  inv_err_fun(nom_x, true_x, out_8356707575797369518);
}
void car_H_mod_fun(double *state, double *out_6814853983878549178) {
  H_mod_fun(state, out_6814853983878549178);
}
void car_f_fun(double *state, double dt, double *out_3165418571473627770) {
  f_fun(state,  dt, out_3165418571473627770);
}
void car_F_fun(double *state, double dt, double *out_2936949555243498850) {
  F_fun(state,  dt, out_2936949555243498850);
}
void car_h_25(double *state, double *unused, double *out_3752670508912365645) {
  h_25(state, unused, out_3752670508912365645);
}
void car_H_25(double *state, double *unused, double *out_8108841451185637290) {
  H_25(state, unused, out_8108841451185637290);
}
void car_h_24(double *state, double *unused, double *out_5760728444763082249) {
  h_24(state, unused, out_5760728444763082249);
}
void car_H_24(double *state, double *unused, double *out_8112194838545045764) {
  H_24(state, unused, out_8112194838545045764);
}
void car_h_30(double *state, double *unused, double *out_1773386927638657468) {
  h_30(state, unused, out_1773386927638657468);
}
void car_H_30(double *state, double *unused, double *out_3421212281032297571) {
  H_30(state, unused, out_3421212281032297571);
}
void car_h_26(double *state, double *unused, double *out_7416116798719614303) {
  h_26(state, unused, out_7416116798719614303);
}
void car_H_26(double *state, double *unused, double *out_4367338132311581066) {
  H_26(state, unused, out_4367338132311581066);
}
void car_h_27(double *state, double *unused, double *out_8447622507337012503) {
  h_27(state, unused, out_8447622507337012503);
}
void car_H_27(double *state, double *unused, double *out_5595975592832722482) {
  H_27(state, unused, out_5595975592832722482);
}
void car_h_29(double *state, double *unused, double *out_3228286340022188177) {
  h_29(state, unused, out_3228286340022188177);
}
void car_H_29(double *state, double *unused, double *out_2910980936717905387) {
  H_29(state, unused, out_2910980936717905387);
}
void car_h_28(double *state, double *unused, double *out_9055611713470876678) {
  h_28(state, unused, out_9055611713470876678);
}
void car_H_28(double *state, double *unused, double *out_7993379953787435961) {
  H_28(state, unused, out_7993379953787435961);
}
void car_h_31(double *state, double *unused, double *out_5686030518177185707) {
  h_31(state, unused, out_5686030518177185707);
}
void car_H_31(double *state, double *unused, double *out_8139487413062597718) {
  H_31(state, unused, out_8139487413062597718);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
