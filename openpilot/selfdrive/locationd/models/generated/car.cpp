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
void err_fun(double *nom_x, double *delta_x, double *out_3132886806194307717) {
   out_3132886806194307717[0] = delta_x[0] + nom_x[0];
   out_3132886806194307717[1] = delta_x[1] + nom_x[1];
   out_3132886806194307717[2] = delta_x[2] + nom_x[2];
   out_3132886806194307717[3] = delta_x[3] + nom_x[3];
   out_3132886806194307717[4] = delta_x[4] + nom_x[4];
   out_3132886806194307717[5] = delta_x[5] + nom_x[5];
   out_3132886806194307717[6] = delta_x[6] + nom_x[6];
   out_3132886806194307717[7] = delta_x[7] + nom_x[7];
   out_3132886806194307717[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7492035309196906605) {
   out_7492035309196906605[0] = -nom_x[0] + true_x[0];
   out_7492035309196906605[1] = -nom_x[1] + true_x[1];
   out_7492035309196906605[2] = -nom_x[2] + true_x[2];
   out_7492035309196906605[3] = -nom_x[3] + true_x[3];
   out_7492035309196906605[4] = -nom_x[4] + true_x[4];
   out_7492035309196906605[5] = -nom_x[5] + true_x[5];
   out_7492035309196906605[6] = -nom_x[6] + true_x[6];
   out_7492035309196906605[7] = -nom_x[7] + true_x[7];
   out_7492035309196906605[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_5440110605959092781) {
   out_5440110605959092781[0] = 1.0;
   out_5440110605959092781[1] = 0.0;
   out_5440110605959092781[2] = 0.0;
   out_5440110605959092781[3] = 0.0;
   out_5440110605959092781[4] = 0.0;
   out_5440110605959092781[5] = 0.0;
   out_5440110605959092781[6] = 0.0;
   out_5440110605959092781[7] = 0.0;
   out_5440110605959092781[8] = 0.0;
   out_5440110605959092781[9] = 0.0;
   out_5440110605959092781[10] = 1.0;
   out_5440110605959092781[11] = 0.0;
   out_5440110605959092781[12] = 0.0;
   out_5440110605959092781[13] = 0.0;
   out_5440110605959092781[14] = 0.0;
   out_5440110605959092781[15] = 0.0;
   out_5440110605959092781[16] = 0.0;
   out_5440110605959092781[17] = 0.0;
   out_5440110605959092781[18] = 0.0;
   out_5440110605959092781[19] = 0.0;
   out_5440110605959092781[20] = 1.0;
   out_5440110605959092781[21] = 0.0;
   out_5440110605959092781[22] = 0.0;
   out_5440110605959092781[23] = 0.0;
   out_5440110605959092781[24] = 0.0;
   out_5440110605959092781[25] = 0.0;
   out_5440110605959092781[26] = 0.0;
   out_5440110605959092781[27] = 0.0;
   out_5440110605959092781[28] = 0.0;
   out_5440110605959092781[29] = 0.0;
   out_5440110605959092781[30] = 1.0;
   out_5440110605959092781[31] = 0.0;
   out_5440110605959092781[32] = 0.0;
   out_5440110605959092781[33] = 0.0;
   out_5440110605959092781[34] = 0.0;
   out_5440110605959092781[35] = 0.0;
   out_5440110605959092781[36] = 0.0;
   out_5440110605959092781[37] = 0.0;
   out_5440110605959092781[38] = 0.0;
   out_5440110605959092781[39] = 0.0;
   out_5440110605959092781[40] = 1.0;
   out_5440110605959092781[41] = 0.0;
   out_5440110605959092781[42] = 0.0;
   out_5440110605959092781[43] = 0.0;
   out_5440110605959092781[44] = 0.0;
   out_5440110605959092781[45] = 0.0;
   out_5440110605959092781[46] = 0.0;
   out_5440110605959092781[47] = 0.0;
   out_5440110605959092781[48] = 0.0;
   out_5440110605959092781[49] = 0.0;
   out_5440110605959092781[50] = 1.0;
   out_5440110605959092781[51] = 0.0;
   out_5440110605959092781[52] = 0.0;
   out_5440110605959092781[53] = 0.0;
   out_5440110605959092781[54] = 0.0;
   out_5440110605959092781[55] = 0.0;
   out_5440110605959092781[56] = 0.0;
   out_5440110605959092781[57] = 0.0;
   out_5440110605959092781[58] = 0.0;
   out_5440110605959092781[59] = 0.0;
   out_5440110605959092781[60] = 1.0;
   out_5440110605959092781[61] = 0.0;
   out_5440110605959092781[62] = 0.0;
   out_5440110605959092781[63] = 0.0;
   out_5440110605959092781[64] = 0.0;
   out_5440110605959092781[65] = 0.0;
   out_5440110605959092781[66] = 0.0;
   out_5440110605959092781[67] = 0.0;
   out_5440110605959092781[68] = 0.0;
   out_5440110605959092781[69] = 0.0;
   out_5440110605959092781[70] = 1.0;
   out_5440110605959092781[71] = 0.0;
   out_5440110605959092781[72] = 0.0;
   out_5440110605959092781[73] = 0.0;
   out_5440110605959092781[74] = 0.0;
   out_5440110605959092781[75] = 0.0;
   out_5440110605959092781[76] = 0.0;
   out_5440110605959092781[77] = 0.0;
   out_5440110605959092781[78] = 0.0;
   out_5440110605959092781[79] = 0.0;
   out_5440110605959092781[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_240409864653291510) {
   out_240409864653291510[0] = state[0];
   out_240409864653291510[1] = state[1];
   out_240409864653291510[2] = state[2];
   out_240409864653291510[3] = state[3];
   out_240409864653291510[4] = state[4];
   out_240409864653291510[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_240409864653291510[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_240409864653291510[7] = state[7];
   out_240409864653291510[8] = state[8];
}
void F_fun(double *state, double dt, double *out_225949660386307016) {
   out_225949660386307016[0] = 1;
   out_225949660386307016[1] = 0;
   out_225949660386307016[2] = 0;
   out_225949660386307016[3] = 0;
   out_225949660386307016[4] = 0;
   out_225949660386307016[5] = 0;
   out_225949660386307016[6] = 0;
   out_225949660386307016[7] = 0;
   out_225949660386307016[8] = 0;
   out_225949660386307016[9] = 0;
   out_225949660386307016[10] = 1;
   out_225949660386307016[11] = 0;
   out_225949660386307016[12] = 0;
   out_225949660386307016[13] = 0;
   out_225949660386307016[14] = 0;
   out_225949660386307016[15] = 0;
   out_225949660386307016[16] = 0;
   out_225949660386307016[17] = 0;
   out_225949660386307016[18] = 0;
   out_225949660386307016[19] = 0;
   out_225949660386307016[20] = 1;
   out_225949660386307016[21] = 0;
   out_225949660386307016[22] = 0;
   out_225949660386307016[23] = 0;
   out_225949660386307016[24] = 0;
   out_225949660386307016[25] = 0;
   out_225949660386307016[26] = 0;
   out_225949660386307016[27] = 0;
   out_225949660386307016[28] = 0;
   out_225949660386307016[29] = 0;
   out_225949660386307016[30] = 1;
   out_225949660386307016[31] = 0;
   out_225949660386307016[32] = 0;
   out_225949660386307016[33] = 0;
   out_225949660386307016[34] = 0;
   out_225949660386307016[35] = 0;
   out_225949660386307016[36] = 0;
   out_225949660386307016[37] = 0;
   out_225949660386307016[38] = 0;
   out_225949660386307016[39] = 0;
   out_225949660386307016[40] = 1;
   out_225949660386307016[41] = 0;
   out_225949660386307016[42] = 0;
   out_225949660386307016[43] = 0;
   out_225949660386307016[44] = 0;
   out_225949660386307016[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_225949660386307016[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_225949660386307016[47] = -dt*stiffness_front*state[0]/state[1];
   out_225949660386307016[48] = -dt*stiffness_front*state[0]/state[1];
   out_225949660386307016[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_225949660386307016[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_225949660386307016[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_225949660386307016[52] = dt*stiffness_front*state[0]/state[1];
   out_225949660386307016[53] = -9.8100000000000005*dt;
   out_225949660386307016[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_225949660386307016[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_225949660386307016[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_225949660386307016[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_225949660386307016[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_225949660386307016[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_225949660386307016[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_225949660386307016[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_225949660386307016[62] = 0;
   out_225949660386307016[63] = 0;
   out_225949660386307016[64] = 0;
   out_225949660386307016[65] = 0;
   out_225949660386307016[66] = 0;
   out_225949660386307016[67] = 0;
   out_225949660386307016[68] = 0;
   out_225949660386307016[69] = 0;
   out_225949660386307016[70] = 1;
   out_225949660386307016[71] = 0;
   out_225949660386307016[72] = 0;
   out_225949660386307016[73] = 0;
   out_225949660386307016[74] = 0;
   out_225949660386307016[75] = 0;
   out_225949660386307016[76] = 0;
   out_225949660386307016[77] = 0;
   out_225949660386307016[78] = 0;
   out_225949660386307016[79] = 0;
   out_225949660386307016[80] = 1;
}
void h_25(double *state, double *unused, double *out_4994537042142625063) {
   out_4994537042142625063[0] = state[6];
}
void H_25(double *state, double *unused, double *out_6509610507860428884) {
   out_6509610507860428884[0] = 0;
   out_6509610507860428884[1] = 0;
   out_6509610507860428884[2] = 0;
   out_6509610507860428884[3] = 0;
   out_6509610507860428884[4] = 0;
   out_6509610507860428884[5] = 0;
   out_6509610507860428884[6] = 1;
   out_6509610507860428884[7] = 0;
   out_6509610507860428884[8] = 0;
}
void h_24(double *state, double *unused, double *out_3768188578989880380) {
   out_3768188578989880380[0] = state[4];
   out_3768188578989880380[1] = state[5];
}
void H_24(double *state, double *unused, double *out_933064085128287436) {
   out_933064085128287436[0] = 0;
   out_933064085128287436[1] = 0;
   out_933064085128287436[2] = 0;
   out_933064085128287436[3] = 0;
   out_933064085128287436[4] = 1;
   out_933064085128287436[5] = 0;
   out_933064085128287436[6] = 0;
   out_933064085128287436[7] = 0;
   out_933064085128287436[8] = 0;
   out_933064085128287436[9] = 0;
   out_933064085128287436[10] = 0;
   out_933064085128287436[11] = 0;
   out_933064085128287436[12] = 0;
   out_933064085128287436[13] = 0;
   out_933064085128287436[14] = 1;
   out_933064085128287436[15] = 0;
   out_933064085128287436[16] = 0;
   out_933064085128287436[17] = 0;
}
void h_30(double *state, double *unused, double *out_1776298184207725873) {
   out_1776298184207725873[0] = state[4];
}
void H_30(double *state, double *unused, double *out_1981914177732820686) {
   out_1981914177732820686[0] = 0;
   out_1981914177732820686[1] = 0;
   out_1981914177732820686[2] = 0;
   out_1981914177732820686[3] = 0;
   out_1981914177732820686[4] = 1;
   out_1981914177732820686[5] = 0;
   out_1981914177732820686[6] = 0;
   out_1981914177732820686[7] = 0;
   out_1981914177732820686[8] = 0;
}
void h_26(double *state, double *unused, double *out_832788331306063438) {
   out_832788331306063438[0] = state[7];
}
void H_26(double *state, double *unused, double *out_2768107188986372660) {
   out_2768107188986372660[0] = 0;
   out_2768107188986372660[1] = 0;
   out_2768107188986372660[2] = 0;
   out_2768107188986372660[3] = 0;
   out_2768107188986372660[4] = 0;
   out_2768107188986372660[5] = 0;
   out_2768107188986372660[6] = 0;
   out_2768107188986372660[7] = 1;
   out_2768107188986372660[8] = 0;
}
void h_27(double *state, double *unused, double *out_8450533763906080908) {
   out_8450533763906080908[0] = state[3];
}
void H_27(double *state, double *unused, double *out_192849134067604225) {
   out_192849134067604225[0] = 0;
   out_192849134067604225[1] = 0;
   out_192849134067604225[2] = 0;
   out_192849134067604225[3] = 1;
   out_192849134067604225[4] = 0;
   out_192849134067604225[5] = 0;
   out_192849134067604225[6] = 0;
   out_192849134067604225[7] = 0;
   out_192849134067604225[8] = 0;
}
void h_29(double *state, double *unused, double *out_4813084235652058558) {
   out_4813084235652058558[0] = state[1];
}
void H_29(double *state, double *unused, double *out_2492145522047212870) {
   out_2492145522047212870[0] = 0;
   out_2492145522047212870[1] = 1;
   out_2492145522047212870[2] = 0;
   out_2492145522047212870[3] = 0;
   out_2492145522047212870[4] = 0;
   out_2492145522047212870[5] = 0;
   out_2492145522047212870[6] = 0;
   out_2492145522047212870[7] = 0;
   out_2492145522047212870[8] = 0;
}
void h_28(double *state, double *unused, double *out_2993447606010404929) {
   out_2993447606010404929[0] = state[0];
}
void H_28(double *state, double *unused, double *out_2590253495022317704) {
   out_2590253495022317704[0] = 1;
   out_2590253495022317704[1] = 0;
   out_2590253495022317704[2] = 0;
   out_2590253495022317704[3] = 0;
   out_2590253495022317704[4] = 0;
   out_2590253495022317704[5] = 0;
   out_2590253495022317704[6] = 0;
   out_2590253495022317704[7] = 0;
   out_2590253495022317704[8] = 0;
}
void h_31(double *state, double *unused, double *out_2046811051787140102) {
   out_2046811051787140102[0] = state[8];
}
void H_31(double *state, double *unused, double *out_2141899086753021184) {
   out_2141899086753021184[0] = 0;
   out_2141899086753021184[1] = 0;
   out_2141899086753021184[2] = 0;
   out_2141899086753021184[3] = 0;
   out_2141899086753021184[4] = 0;
   out_2141899086753021184[5] = 0;
   out_2141899086753021184[6] = 0;
   out_2141899086753021184[7] = 0;
   out_2141899086753021184[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_3132886806194307717) {
  err_fun(nom_x, delta_x, out_3132886806194307717);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_7492035309196906605) {
  inv_err_fun(nom_x, true_x, out_7492035309196906605);
}
void car_H_mod_fun(double *state, double *out_5440110605959092781) {
  H_mod_fun(state, out_5440110605959092781);
}
void car_f_fun(double *state, double dt, double *out_240409864653291510) {
  f_fun(state,  dt, out_240409864653291510);
}
void car_F_fun(double *state, double dt, double *out_225949660386307016) {
  F_fun(state,  dt, out_225949660386307016);
}
void car_h_25(double *state, double *unused, double *out_4994537042142625063) {
  h_25(state, unused, out_4994537042142625063);
}
void car_H_25(double *state, double *unused, double *out_6509610507860428884) {
  H_25(state, unused, out_6509610507860428884);
}
void car_h_24(double *state, double *unused, double *out_3768188578989880380) {
  h_24(state, unused, out_3768188578989880380);
}
void car_H_24(double *state, double *unused, double *out_933064085128287436) {
  H_24(state, unused, out_933064085128287436);
}
void car_h_30(double *state, double *unused, double *out_1776298184207725873) {
  h_30(state, unused, out_1776298184207725873);
}
void car_H_30(double *state, double *unused, double *out_1981914177732820686) {
  H_30(state, unused, out_1981914177732820686);
}
void car_h_26(double *state, double *unused, double *out_832788331306063438) {
  h_26(state, unused, out_832788331306063438);
}
void car_H_26(double *state, double *unused, double *out_2768107188986372660) {
  H_26(state, unused, out_2768107188986372660);
}
void car_h_27(double *state, double *unused, double *out_8450533763906080908) {
  h_27(state, unused, out_8450533763906080908);
}
void car_H_27(double *state, double *unused, double *out_192849134067604225) {
  H_27(state, unused, out_192849134067604225);
}
void car_h_29(double *state, double *unused, double *out_4813084235652058558) {
  h_29(state, unused, out_4813084235652058558);
}
void car_H_29(double *state, double *unused, double *out_2492145522047212870) {
  H_29(state, unused, out_2492145522047212870);
}
void car_h_28(double *state, double *unused, double *out_2993447606010404929) {
  h_28(state, unused, out_2993447606010404929);
}
void car_H_28(double *state, double *unused, double *out_2590253495022317704) {
  H_28(state, unused, out_2590253495022317704);
}
void car_h_31(double *state, double *unused, double *out_2046811051787140102) {
  h_31(state, unused, out_2046811051787140102);
}
void car_H_31(double *state, double *unused, double *out_2141899086753021184) {
  H_31(state, unused, out_2141899086753021184);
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
