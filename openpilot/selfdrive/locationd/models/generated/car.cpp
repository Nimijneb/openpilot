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
void err_fun(double *nom_x, double *delta_x, double *out_4466105834562919721) {
   out_4466105834562919721[0] = delta_x[0] + nom_x[0];
   out_4466105834562919721[1] = delta_x[1] + nom_x[1];
   out_4466105834562919721[2] = delta_x[2] + nom_x[2];
   out_4466105834562919721[3] = delta_x[3] + nom_x[3];
   out_4466105834562919721[4] = delta_x[4] + nom_x[4];
   out_4466105834562919721[5] = delta_x[5] + nom_x[5];
   out_4466105834562919721[6] = delta_x[6] + nom_x[6];
   out_4466105834562919721[7] = delta_x[7] + nom_x[7];
   out_4466105834562919721[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6916670675788322945) {
   out_6916670675788322945[0] = -nom_x[0] + true_x[0];
   out_6916670675788322945[1] = -nom_x[1] + true_x[1];
   out_6916670675788322945[2] = -nom_x[2] + true_x[2];
   out_6916670675788322945[3] = -nom_x[3] + true_x[3];
   out_6916670675788322945[4] = -nom_x[4] + true_x[4];
   out_6916670675788322945[5] = -nom_x[5] + true_x[5];
   out_6916670675788322945[6] = -nom_x[6] + true_x[6];
   out_6916670675788322945[7] = -nom_x[7] + true_x[7];
   out_6916670675788322945[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_6559363721481512707) {
   out_6559363721481512707[0] = 1.0;
   out_6559363721481512707[1] = 0.0;
   out_6559363721481512707[2] = 0.0;
   out_6559363721481512707[3] = 0.0;
   out_6559363721481512707[4] = 0.0;
   out_6559363721481512707[5] = 0.0;
   out_6559363721481512707[6] = 0.0;
   out_6559363721481512707[7] = 0.0;
   out_6559363721481512707[8] = 0.0;
   out_6559363721481512707[9] = 0.0;
   out_6559363721481512707[10] = 1.0;
   out_6559363721481512707[11] = 0.0;
   out_6559363721481512707[12] = 0.0;
   out_6559363721481512707[13] = 0.0;
   out_6559363721481512707[14] = 0.0;
   out_6559363721481512707[15] = 0.0;
   out_6559363721481512707[16] = 0.0;
   out_6559363721481512707[17] = 0.0;
   out_6559363721481512707[18] = 0.0;
   out_6559363721481512707[19] = 0.0;
   out_6559363721481512707[20] = 1.0;
   out_6559363721481512707[21] = 0.0;
   out_6559363721481512707[22] = 0.0;
   out_6559363721481512707[23] = 0.0;
   out_6559363721481512707[24] = 0.0;
   out_6559363721481512707[25] = 0.0;
   out_6559363721481512707[26] = 0.0;
   out_6559363721481512707[27] = 0.0;
   out_6559363721481512707[28] = 0.0;
   out_6559363721481512707[29] = 0.0;
   out_6559363721481512707[30] = 1.0;
   out_6559363721481512707[31] = 0.0;
   out_6559363721481512707[32] = 0.0;
   out_6559363721481512707[33] = 0.0;
   out_6559363721481512707[34] = 0.0;
   out_6559363721481512707[35] = 0.0;
   out_6559363721481512707[36] = 0.0;
   out_6559363721481512707[37] = 0.0;
   out_6559363721481512707[38] = 0.0;
   out_6559363721481512707[39] = 0.0;
   out_6559363721481512707[40] = 1.0;
   out_6559363721481512707[41] = 0.0;
   out_6559363721481512707[42] = 0.0;
   out_6559363721481512707[43] = 0.0;
   out_6559363721481512707[44] = 0.0;
   out_6559363721481512707[45] = 0.0;
   out_6559363721481512707[46] = 0.0;
   out_6559363721481512707[47] = 0.0;
   out_6559363721481512707[48] = 0.0;
   out_6559363721481512707[49] = 0.0;
   out_6559363721481512707[50] = 1.0;
   out_6559363721481512707[51] = 0.0;
   out_6559363721481512707[52] = 0.0;
   out_6559363721481512707[53] = 0.0;
   out_6559363721481512707[54] = 0.0;
   out_6559363721481512707[55] = 0.0;
   out_6559363721481512707[56] = 0.0;
   out_6559363721481512707[57] = 0.0;
   out_6559363721481512707[58] = 0.0;
   out_6559363721481512707[59] = 0.0;
   out_6559363721481512707[60] = 1.0;
   out_6559363721481512707[61] = 0.0;
   out_6559363721481512707[62] = 0.0;
   out_6559363721481512707[63] = 0.0;
   out_6559363721481512707[64] = 0.0;
   out_6559363721481512707[65] = 0.0;
   out_6559363721481512707[66] = 0.0;
   out_6559363721481512707[67] = 0.0;
   out_6559363721481512707[68] = 0.0;
   out_6559363721481512707[69] = 0.0;
   out_6559363721481512707[70] = 1.0;
   out_6559363721481512707[71] = 0.0;
   out_6559363721481512707[72] = 0.0;
   out_6559363721481512707[73] = 0.0;
   out_6559363721481512707[74] = 0.0;
   out_6559363721481512707[75] = 0.0;
   out_6559363721481512707[76] = 0.0;
   out_6559363721481512707[77] = 0.0;
   out_6559363721481512707[78] = 0.0;
   out_6559363721481512707[79] = 0.0;
   out_6559363721481512707[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_8120609353749446680) {
   out_8120609353749446680[0] = state[0];
   out_8120609353749446680[1] = state[1];
   out_8120609353749446680[2] = state[2];
   out_8120609353749446680[3] = state[3];
   out_8120609353749446680[4] = state[4];
   out_8120609353749446680[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_8120609353749446680[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_8120609353749446680[7] = state[7];
   out_8120609353749446680[8] = state[8];
}
void F_fun(double *state, double dt, double *out_1118298374336720544) {
   out_1118298374336720544[0] = 1;
   out_1118298374336720544[1] = 0;
   out_1118298374336720544[2] = 0;
   out_1118298374336720544[3] = 0;
   out_1118298374336720544[4] = 0;
   out_1118298374336720544[5] = 0;
   out_1118298374336720544[6] = 0;
   out_1118298374336720544[7] = 0;
   out_1118298374336720544[8] = 0;
   out_1118298374336720544[9] = 0;
   out_1118298374336720544[10] = 1;
   out_1118298374336720544[11] = 0;
   out_1118298374336720544[12] = 0;
   out_1118298374336720544[13] = 0;
   out_1118298374336720544[14] = 0;
   out_1118298374336720544[15] = 0;
   out_1118298374336720544[16] = 0;
   out_1118298374336720544[17] = 0;
   out_1118298374336720544[18] = 0;
   out_1118298374336720544[19] = 0;
   out_1118298374336720544[20] = 1;
   out_1118298374336720544[21] = 0;
   out_1118298374336720544[22] = 0;
   out_1118298374336720544[23] = 0;
   out_1118298374336720544[24] = 0;
   out_1118298374336720544[25] = 0;
   out_1118298374336720544[26] = 0;
   out_1118298374336720544[27] = 0;
   out_1118298374336720544[28] = 0;
   out_1118298374336720544[29] = 0;
   out_1118298374336720544[30] = 1;
   out_1118298374336720544[31] = 0;
   out_1118298374336720544[32] = 0;
   out_1118298374336720544[33] = 0;
   out_1118298374336720544[34] = 0;
   out_1118298374336720544[35] = 0;
   out_1118298374336720544[36] = 0;
   out_1118298374336720544[37] = 0;
   out_1118298374336720544[38] = 0;
   out_1118298374336720544[39] = 0;
   out_1118298374336720544[40] = 1;
   out_1118298374336720544[41] = 0;
   out_1118298374336720544[42] = 0;
   out_1118298374336720544[43] = 0;
   out_1118298374336720544[44] = 0;
   out_1118298374336720544[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_1118298374336720544[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_1118298374336720544[47] = -dt*stiffness_front*state[0]/state[1];
   out_1118298374336720544[48] = -dt*stiffness_front*state[0]/state[1];
   out_1118298374336720544[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_1118298374336720544[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_1118298374336720544[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_1118298374336720544[52] = dt*stiffness_front*state[0]/state[1];
   out_1118298374336720544[53] = -9.8100000000000005*dt;
   out_1118298374336720544[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_1118298374336720544[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_1118298374336720544[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1118298374336720544[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1118298374336720544[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_1118298374336720544[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_1118298374336720544[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_1118298374336720544[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1118298374336720544[62] = 0;
   out_1118298374336720544[63] = 0;
   out_1118298374336720544[64] = 0;
   out_1118298374336720544[65] = 0;
   out_1118298374336720544[66] = 0;
   out_1118298374336720544[67] = 0;
   out_1118298374336720544[68] = 0;
   out_1118298374336720544[69] = 0;
   out_1118298374336720544[70] = 1;
   out_1118298374336720544[71] = 0;
   out_1118298374336720544[72] = 0;
   out_1118298374336720544[73] = 0;
   out_1118298374336720544[74] = 0;
   out_1118298374336720544[75] = 0;
   out_1118298374336720544[76] = 0;
   out_1118298374336720544[77] = 0;
   out_1118298374336720544[78] = 0;
   out_1118298374336720544[79] = 0;
   out_1118298374336720544[80] = 1;
}
void h_25(double *state, double *unused, double *out_8893182347964539991) {
   out_8893182347964539991[0] = state[6];
}
void H_25(double *state, double *unused, double *out_2633824504430724530) {
   out_2633824504430724530[0] = 0;
   out_2633824504430724530[1] = 0;
   out_2633824504430724530[2] = 0;
   out_2633824504430724530[3] = 0;
   out_2633824504430724530[4] = 0;
   out_2633824504430724530[5] = 0;
   out_2633824504430724530[6] = 1;
   out_2633824504430724530[7] = 0;
   out_2633824504430724530[8] = 0;
}
void h_24(double *state, double *unused, double *out_188660742006744579) {
   out_188660742006744579[0] = state[4];
   out_188660742006744579[1] = state[5];
}
void H_24(double *state, double *unused, double *out_7380333831397233564) {
   out_7380333831397233564[0] = 0;
   out_7380333831397233564[1] = 0;
   out_7380333831397233564[2] = 0;
   out_7380333831397233564[3] = 0;
   out_7380333831397233564[4] = 1;
   out_7380333831397233564[5] = 0;
   out_7380333831397233564[6] = 0;
   out_7380333831397233564[7] = 0;
   out_7380333831397233564[8] = 0;
   out_7380333831397233564[9] = 0;
   out_7380333831397233564[10] = 0;
   out_7380333831397233564[11] = 0;
   out_7380333831397233564[12] = 0;
   out_7380333831397233564[13] = 0;
   out_7380333831397233564[14] = 1;
   out_7380333831397233564[15] = 0;
   out_7380333831397233564[16] = 0;
   out_7380333831397233564[17] = 0;
}
void h_30(double *state, double *unused, double *out_2122347121614189055) {
   out_2122347121614189055[0] = state[4];
}
void H_30(double *state, double *unused, double *out_115491545923475903) {
   out_115491545923475903[0] = 0;
   out_115491545923475903[1] = 0;
   out_115491545923475903[2] = 0;
   out_115491545923475903[3] = 0;
   out_115491545923475903[4] = 1;
   out_115491545923475903[5] = 0;
   out_115491545923475903[6] = 0;
   out_115491545923475903[7] = 0;
   out_115491545923475903[8] = 0;
}
void h_26(double *state, double *unused, double *out_3812794956349870015) {
   out_3812794956349870015[0] = state[7];
}
void H_26(double *state, double *unused, double *out_670701465330076071) {
   out_670701465330076071[0] = 0;
   out_670701465330076071[1] = 0;
   out_670701465330076071[2] = 0;
   out_670701465330076071[3] = 0;
   out_670701465330076071[4] = 0;
   out_670701465330076071[5] = 0;
   out_670701465330076071[6] = 0;
   out_670701465330076071[7] = 1;
   out_670701465330076071[8] = 0;
}
void h_27(double *state, double *unused, double *out_4551888458084165980) {
   out_4551888458084165980[0] = state[3];
}
void H_27(double *state, double *unused, double *out_2108102525260467314) {
   out_2108102525260467314[0] = 0;
   out_2108102525260467314[1] = 0;
   out_2108102525260467314[2] = 0;
   out_2108102525260467314[3] = 1;
   out_2108102525260467314[4] = 0;
   out_2108102525260467314[5] = 0;
   out_2108102525260467314[6] = 0;
   out_2108102525260467314[7] = 0;
   out_2108102525260467314[8] = 0;
}
void h_29(double *state, double *unused, double *out_7124020389275034700) {
   out_7124020389275034700[0] = state[1];
}
void H_29(double *state, double *unused, double *out_394739798390916281) {
   out_394739798390916281[0] = 0;
   out_394739798390916281[1] = 1;
   out_394739798390916281[2] = 0;
   out_394739798390916281[3] = 0;
   out_394739798390916281[4] = 0;
   out_394739798390916281[5] = 0;
   out_394739798390916281[6] = 0;
   out_394739798390916281[7] = 0;
   out_394739798390916281[8] = 0;
}
void h_28(double *state, double *unused, double *out_8552988379739355073) {
   out_8552988379739355073[0] = state[0];
}
void H_28(double *state, double *unused, double *out_4687659218678614293) {
   out_4687659218678614293[0] = 1;
   out_4687659218678614293[1] = 0;
   out_4687659218678614293[2] = 0;
   out_4687659218678614293[3] = 0;
   out_4687659218678614293[4] = 0;
   out_4687659218678614293[5] = 0;
   out_4687659218678614293[6] = 0;
   out_4687659218678614293[7] = 0;
   out_4687659218678614293[8] = 0;
}
void h_31(double *state, double *unused, double *out_1790296468924339184) {
   out_1790296468924339184[0] = state[8];
}
void H_31(double *state, double *unused, double *out_4442850746081092723) {
   out_4442850746081092723[0] = 0;
   out_4442850746081092723[1] = 0;
   out_4442850746081092723[2] = 0;
   out_4442850746081092723[3] = 0;
   out_4442850746081092723[4] = 0;
   out_4442850746081092723[5] = 0;
   out_4442850746081092723[6] = 0;
   out_4442850746081092723[7] = 0;
   out_4442850746081092723[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_4466105834562919721) {
  err_fun(nom_x, delta_x, out_4466105834562919721);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6916670675788322945) {
  inv_err_fun(nom_x, true_x, out_6916670675788322945);
}
void car_H_mod_fun(double *state, double *out_6559363721481512707) {
  H_mod_fun(state, out_6559363721481512707);
}
void car_f_fun(double *state, double dt, double *out_8120609353749446680) {
  f_fun(state,  dt, out_8120609353749446680);
}
void car_F_fun(double *state, double dt, double *out_1118298374336720544) {
  F_fun(state,  dt, out_1118298374336720544);
}
void car_h_25(double *state, double *unused, double *out_8893182347964539991) {
  h_25(state, unused, out_8893182347964539991);
}
void car_H_25(double *state, double *unused, double *out_2633824504430724530) {
  H_25(state, unused, out_2633824504430724530);
}
void car_h_24(double *state, double *unused, double *out_188660742006744579) {
  h_24(state, unused, out_188660742006744579);
}
void car_H_24(double *state, double *unused, double *out_7380333831397233564) {
  H_24(state, unused, out_7380333831397233564);
}
void car_h_30(double *state, double *unused, double *out_2122347121614189055) {
  h_30(state, unused, out_2122347121614189055);
}
void car_H_30(double *state, double *unused, double *out_115491545923475903) {
  H_30(state, unused, out_115491545923475903);
}
void car_h_26(double *state, double *unused, double *out_3812794956349870015) {
  h_26(state, unused, out_3812794956349870015);
}
void car_H_26(double *state, double *unused, double *out_670701465330076071) {
  H_26(state, unused, out_670701465330076071);
}
void car_h_27(double *state, double *unused, double *out_4551888458084165980) {
  h_27(state, unused, out_4551888458084165980);
}
void car_H_27(double *state, double *unused, double *out_2108102525260467314) {
  H_27(state, unused, out_2108102525260467314);
}
void car_h_29(double *state, double *unused, double *out_7124020389275034700) {
  h_29(state, unused, out_7124020389275034700);
}
void car_H_29(double *state, double *unused, double *out_394739798390916281) {
  H_29(state, unused, out_394739798390916281);
}
void car_h_28(double *state, double *unused, double *out_8552988379739355073) {
  h_28(state, unused, out_8552988379739355073);
}
void car_H_28(double *state, double *unused, double *out_4687659218678614293) {
  H_28(state, unused, out_4687659218678614293);
}
void car_h_31(double *state, double *unused, double *out_1790296468924339184) {
  h_31(state, unused, out_1790296468924339184);
}
void car_H_31(double *state, double *unused, double *out_4442850746081092723) {
  H_31(state, unused, out_4442850746081092723);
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
