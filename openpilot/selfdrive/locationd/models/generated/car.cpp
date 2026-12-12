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
void err_fun(double *nom_x, double *delta_x, double *out_7400967505583540033) {
   out_7400967505583540033[0] = delta_x[0] + nom_x[0];
   out_7400967505583540033[1] = delta_x[1] + nom_x[1];
   out_7400967505583540033[2] = delta_x[2] + nom_x[2];
   out_7400967505583540033[3] = delta_x[3] + nom_x[3];
   out_7400967505583540033[4] = delta_x[4] + nom_x[4];
   out_7400967505583540033[5] = delta_x[5] + nom_x[5];
   out_7400967505583540033[6] = delta_x[6] + nom_x[6];
   out_7400967505583540033[7] = delta_x[7] + nom_x[7];
   out_7400967505583540033[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8424254416785451975) {
   out_8424254416785451975[0] = -nom_x[0] + true_x[0];
   out_8424254416785451975[1] = -nom_x[1] + true_x[1];
   out_8424254416785451975[2] = -nom_x[2] + true_x[2];
   out_8424254416785451975[3] = -nom_x[3] + true_x[3];
   out_8424254416785451975[4] = -nom_x[4] + true_x[4];
   out_8424254416785451975[5] = -nom_x[5] + true_x[5];
   out_8424254416785451975[6] = -nom_x[6] + true_x[6];
   out_8424254416785451975[7] = -nom_x[7] + true_x[7];
   out_8424254416785451975[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_5314172599072213115) {
   out_5314172599072213115[0] = 1.0;
   out_5314172599072213115[1] = 0.0;
   out_5314172599072213115[2] = 0.0;
   out_5314172599072213115[3] = 0.0;
   out_5314172599072213115[4] = 0.0;
   out_5314172599072213115[5] = 0.0;
   out_5314172599072213115[6] = 0.0;
   out_5314172599072213115[7] = 0.0;
   out_5314172599072213115[8] = 0.0;
   out_5314172599072213115[9] = 0.0;
   out_5314172599072213115[10] = 1.0;
   out_5314172599072213115[11] = 0.0;
   out_5314172599072213115[12] = 0.0;
   out_5314172599072213115[13] = 0.0;
   out_5314172599072213115[14] = 0.0;
   out_5314172599072213115[15] = 0.0;
   out_5314172599072213115[16] = 0.0;
   out_5314172599072213115[17] = 0.0;
   out_5314172599072213115[18] = 0.0;
   out_5314172599072213115[19] = 0.0;
   out_5314172599072213115[20] = 1.0;
   out_5314172599072213115[21] = 0.0;
   out_5314172599072213115[22] = 0.0;
   out_5314172599072213115[23] = 0.0;
   out_5314172599072213115[24] = 0.0;
   out_5314172599072213115[25] = 0.0;
   out_5314172599072213115[26] = 0.0;
   out_5314172599072213115[27] = 0.0;
   out_5314172599072213115[28] = 0.0;
   out_5314172599072213115[29] = 0.0;
   out_5314172599072213115[30] = 1.0;
   out_5314172599072213115[31] = 0.0;
   out_5314172599072213115[32] = 0.0;
   out_5314172599072213115[33] = 0.0;
   out_5314172599072213115[34] = 0.0;
   out_5314172599072213115[35] = 0.0;
   out_5314172599072213115[36] = 0.0;
   out_5314172599072213115[37] = 0.0;
   out_5314172599072213115[38] = 0.0;
   out_5314172599072213115[39] = 0.0;
   out_5314172599072213115[40] = 1.0;
   out_5314172599072213115[41] = 0.0;
   out_5314172599072213115[42] = 0.0;
   out_5314172599072213115[43] = 0.0;
   out_5314172599072213115[44] = 0.0;
   out_5314172599072213115[45] = 0.0;
   out_5314172599072213115[46] = 0.0;
   out_5314172599072213115[47] = 0.0;
   out_5314172599072213115[48] = 0.0;
   out_5314172599072213115[49] = 0.0;
   out_5314172599072213115[50] = 1.0;
   out_5314172599072213115[51] = 0.0;
   out_5314172599072213115[52] = 0.0;
   out_5314172599072213115[53] = 0.0;
   out_5314172599072213115[54] = 0.0;
   out_5314172599072213115[55] = 0.0;
   out_5314172599072213115[56] = 0.0;
   out_5314172599072213115[57] = 0.0;
   out_5314172599072213115[58] = 0.0;
   out_5314172599072213115[59] = 0.0;
   out_5314172599072213115[60] = 1.0;
   out_5314172599072213115[61] = 0.0;
   out_5314172599072213115[62] = 0.0;
   out_5314172599072213115[63] = 0.0;
   out_5314172599072213115[64] = 0.0;
   out_5314172599072213115[65] = 0.0;
   out_5314172599072213115[66] = 0.0;
   out_5314172599072213115[67] = 0.0;
   out_5314172599072213115[68] = 0.0;
   out_5314172599072213115[69] = 0.0;
   out_5314172599072213115[70] = 1.0;
   out_5314172599072213115[71] = 0.0;
   out_5314172599072213115[72] = 0.0;
   out_5314172599072213115[73] = 0.0;
   out_5314172599072213115[74] = 0.0;
   out_5314172599072213115[75] = 0.0;
   out_5314172599072213115[76] = 0.0;
   out_5314172599072213115[77] = 0.0;
   out_5314172599072213115[78] = 0.0;
   out_5314172599072213115[79] = 0.0;
   out_5314172599072213115[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_4768790113672530462) {
   out_4768790113672530462[0] = state[0];
   out_4768790113672530462[1] = state[1];
   out_4768790113672530462[2] = state[2];
   out_4768790113672530462[3] = state[3];
   out_4768790113672530462[4] = state[4];
   out_4768790113672530462[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_4768790113672530462[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_4768790113672530462[7] = state[7];
   out_4768790113672530462[8] = state[8];
}
void F_fun(double *state, double dt, double *out_45379166414271258) {
   out_45379166414271258[0] = 1;
   out_45379166414271258[1] = 0;
   out_45379166414271258[2] = 0;
   out_45379166414271258[3] = 0;
   out_45379166414271258[4] = 0;
   out_45379166414271258[5] = 0;
   out_45379166414271258[6] = 0;
   out_45379166414271258[7] = 0;
   out_45379166414271258[8] = 0;
   out_45379166414271258[9] = 0;
   out_45379166414271258[10] = 1;
   out_45379166414271258[11] = 0;
   out_45379166414271258[12] = 0;
   out_45379166414271258[13] = 0;
   out_45379166414271258[14] = 0;
   out_45379166414271258[15] = 0;
   out_45379166414271258[16] = 0;
   out_45379166414271258[17] = 0;
   out_45379166414271258[18] = 0;
   out_45379166414271258[19] = 0;
   out_45379166414271258[20] = 1;
   out_45379166414271258[21] = 0;
   out_45379166414271258[22] = 0;
   out_45379166414271258[23] = 0;
   out_45379166414271258[24] = 0;
   out_45379166414271258[25] = 0;
   out_45379166414271258[26] = 0;
   out_45379166414271258[27] = 0;
   out_45379166414271258[28] = 0;
   out_45379166414271258[29] = 0;
   out_45379166414271258[30] = 1;
   out_45379166414271258[31] = 0;
   out_45379166414271258[32] = 0;
   out_45379166414271258[33] = 0;
   out_45379166414271258[34] = 0;
   out_45379166414271258[35] = 0;
   out_45379166414271258[36] = 0;
   out_45379166414271258[37] = 0;
   out_45379166414271258[38] = 0;
   out_45379166414271258[39] = 0;
   out_45379166414271258[40] = 1;
   out_45379166414271258[41] = 0;
   out_45379166414271258[42] = 0;
   out_45379166414271258[43] = 0;
   out_45379166414271258[44] = 0;
   out_45379166414271258[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_45379166414271258[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_45379166414271258[47] = -dt*stiffness_front*state[0]/state[1];
   out_45379166414271258[48] = -dt*stiffness_front*state[0]/state[1];
   out_45379166414271258[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_45379166414271258[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_45379166414271258[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_45379166414271258[52] = dt*stiffness_front*state[0]/state[1];
   out_45379166414271258[53] = -9.8100000000000005*dt;
   out_45379166414271258[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_45379166414271258[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_45379166414271258[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_45379166414271258[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_45379166414271258[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_45379166414271258[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_45379166414271258[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_45379166414271258[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_45379166414271258[62] = 0;
   out_45379166414271258[63] = 0;
   out_45379166414271258[64] = 0;
   out_45379166414271258[65] = 0;
   out_45379166414271258[66] = 0;
   out_45379166414271258[67] = 0;
   out_45379166414271258[68] = 0;
   out_45379166414271258[69] = 0;
   out_45379166414271258[70] = 1;
   out_45379166414271258[71] = 0;
   out_45379166414271258[72] = 0;
   out_45379166414271258[73] = 0;
   out_45379166414271258[74] = 0;
   out_45379166414271258[75] = 0;
   out_45379166414271258[76] = 0;
   out_45379166414271258[77] = 0;
   out_45379166414271258[78] = 0;
   out_45379166414271258[79] = 0;
   out_45379166414271258[80] = 1;
}
void h_25(double *state, double *unused, double *out_8001884902601536781) {
   out_8001884902601536781[0] = state[6];
}
void H_25(double *state, double *unused, double *out_8228879649452673661) {
   out_8228879649452673661[0] = 0;
   out_8228879649452673661[1] = 0;
   out_8228879649452673661[2] = 0;
   out_8228879649452673661[3] = 0;
   out_8228879649452673661[4] = 0;
   out_8228879649452673661[5] = 0;
   out_8228879649452673661[6] = 1;
   out_8228879649452673661[7] = 0;
   out_8228879649452673661[8] = 0;
}
void h_24(double *state, double *unused, double *out_4077999592449440173) {
   out_4077999592449440173[0] = state[4];
   out_4077999592449440173[1] = state[5];
}
void H_24(double *state, double *unused, double *out_6051665225845523688) {
   out_6051665225845523688[0] = 0;
   out_6051665225845523688[1] = 0;
   out_6051665225845523688[2] = 0;
   out_6051665225845523688[3] = 0;
   out_6051665225845523688[4] = 1;
   out_6051665225845523688[5] = 0;
   out_6051665225845523688[6] = 0;
   out_6051665225845523688[7] = 0;
   out_6051665225845523688[8] = 0;
   out_6051665225845523688[9] = 0;
   out_6051665225845523688[10] = 0;
   out_6051665225845523688[11] = 0;
   out_6051665225845523688[12] = 0;
   out_6051665225845523688[13] = 0;
   out_6051665225845523688[14] = 1;
   out_6051665225845523688[15] = 0;
   out_6051665225845523688[16] = 0;
   out_6051665225845523688[17] = 0;
}
void h_30(double *state, double *unused, double *out_1231049676251185845) {
   out_1231049676251185845[0] = state[4];
}
void H_30(double *state, double *unused, double *out_5710546690945425034) {
   out_5710546690945425034[0] = 0;
   out_5710546690945425034[1] = 0;
   out_5710546690945425034[2] = 0;
   out_5710546690945425034[3] = 0;
   out_5710546690945425034[4] = 1;
   out_5710546690945425034[5] = 0;
   out_5710546690945425034[6] = 0;
   out_5710546690945425034[7] = 0;
   out_5710546690945425034[8] = 0;
}
void h_26(double *state, double *unused, double *out_627733791574708328) {
   out_627733791574708328[0] = state[7];
}
void H_26(double *state, double *unused, double *out_6476361105382821731) {
   out_6476361105382821731[0] = 0;
   out_6476361105382821731[1] = 0;
   out_6476361105382821731[2] = 0;
   out_6476361105382821731[3] = 0;
   out_6476361105382821731[4] = 0;
   out_6476361105382821731[5] = 0;
   out_6476361105382821731[6] = 0;
   out_6476361105382821731[7] = 1;
   out_6476361105382821731[8] = 0;
}
void h_27(double *state, double *unused, double *out_5443185903447169190) {
   out_5443185903447169190[0] = state[3];
}
void H_27(double *state, double *unused, double *out_7885310002745849945) {
   out_7885310002745849945[0] = 0;
   out_7885310002745849945[1] = 0;
   out_7885310002745849945[2] = 0;
   out_7885310002745849945[3] = 1;
   out_7885310002745849945[4] = 0;
   out_7885310002745849945[5] = 0;
   out_7885310002745849945[6] = 0;
   out_7885310002745849945[7] = 0;
   out_7885310002745849945[8] = 0;
}
void h_29(double *state, double *unused, double *out_1805736375193146840) {
   out_1805736375193146840[0] = state[1];
}
void H_29(double *state, double *unused, double *out_5200315346631032850) {
   out_5200315346631032850[0] = 0;
   out_5200315346631032850[1] = 1;
   out_5200315346631032850[2] = 0;
   out_5200315346631032850[3] = 0;
   out_5200315346631032850[4] = 0;
   out_5200315346631032850[5] = 0;
   out_5200315346631032850[6] = 0;
   out_5200315346631032850[7] = 0;
   out_5200315346631032850[8] = 0;
}
void h_28(double *state, double *unused, double *out_6386695756348831625) {
   out_6386695756348831625[0] = state[0];
}
void H_28(double *state, double *unused, double *out_8164029710008988192) {
   out_8164029710008988192[0] = 1;
   out_8164029710008988192[1] = 0;
   out_8164029710008988192[2] = 0;
   out_8164029710008988192[3] = 0;
   out_8164029710008988192[4] = 0;
   out_8164029710008988192[5] = 0;
   out_8164029710008988192[6] = 0;
   out_8164029710008988192[7] = 0;
   out_8164029710008988192[8] = 0;
}
void h_31(double *state, double *unused, double *out_8994227778479131668) {
   out_8994227778479131668[0] = state[8];
}
void H_31(double *state, double *unused, double *out_5850153003149470255) {
   out_5850153003149470255[0] = 0;
   out_5850153003149470255[1] = 0;
   out_5850153003149470255[2] = 0;
   out_5850153003149470255[3] = 0;
   out_5850153003149470255[4] = 0;
   out_5850153003149470255[5] = 0;
   out_5850153003149470255[6] = 0;
   out_5850153003149470255[7] = 0;
   out_5850153003149470255[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_7400967505583540033) {
  err_fun(nom_x, delta_x, out_7400967505583540033);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8424254416785451975) {
  inv_err_fun(nom_x, true_x, out_8424254416785451975);
}
void car_H_mod_fun(double *state, double *out_5314172599072213115) {
  H_mod_fun(state, out_5314172599072213115);
}
void car_f_fun(double *state, double dt, double *out_4768790113672530462) {
  f_fun(state,  dt, out_4768790113672530462);
}
void car_F_fun(double *state, double dt, double *out_45379166414271258) {
  F_fun(state,  dt, out_45379166414271258);
}
void car_h_25(double *state, double *unused, double *out_8001884902601536781) {
  h_25(state, unused, out_8001884902601536781);
}
void car_H_25(double *state, double *unused, double *out_8228879649452673661) {
  H_25(state, unused, out_8228879649452673661);
}
void car_h_24(double *state, double *unused, double *out_4077999592449440173) {
  h_24(state, unused, out_4077999592449440173);
}
void car_H_24(double *state, double *unused, double *out_6051665225845523688) {
  H_24(state, unused, out_6051665225845523688);
}
void car_h_30(double *state, double *unused, double *out_1231049676251185845) {
  h_30(state, unused, out_1231049676251185845);
}
void car_H_30(double *state, double *unused, double *out_5710546690945425034) {
  H_30(state, unused, out_5710546690945425034);
}
void car_h_26(double *state, double *unused, double *out_627733791574708328) {
  h_26(state, unused, out_627733791574708328);
}
void car_H_26(double *state, double *unused, double *out_6476361105382821731) {
  H_26(state, unused, out_6476361105382821731);
}
void car_h_27(double *state, double *unused, double *out_5443185903447169190) {
  h_27(state, unused, out_5443185903447169190);
}
void car_H_27(double *state, double *unused, double *out_7885310002745849945) {
  H_27(state, unused, out_7885310002745849945);
}
void car_h_29(double *state, double *unused, double *out_1805736375193146840) {
  h_29(state, unused, out_1805736375193146840);
}
void car_H_29(double *state, double *unused, double *out_5200315346631032850) {
  H_29(state, unused, out_5200315346631032850);
}
void car_h_28(double *state, double *unused, double *out_6386695756348831625) {
  h_28(state, unused, out_6386695756348831625);
}
void car_H_28(double *state, double *unused, double *out_8164029710008988192) {
  H_28(state, unused, out_8164029710008988192);
}
void car_h_31(double *state, double *unused, double *out_8994227778479131668) {
  h_31(state, unused, out_8994227778479131668);
}
void car_H_31(double *state, double *unused, double *out_5850153003149470255) {
  H_31(state, unused, out_5850153003149470255);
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
