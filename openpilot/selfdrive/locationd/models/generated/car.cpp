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
void err_fun(double *nom_x, double *delta_x, double *out_6890468877793013770) {
   out_6890468877793013770[0] = delta_x[0] + nom_x[0];
   out_6890468877793013770[1] = delta_x[1] + nom_x[1];
   out_6890468877793013770[2] = delta_x[2] + nom_x[2];
   out_6890468877793013770[3] = delta_x[3] + nom_x[3];
   out_6890468877793013770[4] = delta_x[4] + nom_x[4];
   out_6890468877793013770[5] = delta_x[5] + nom_x[5];
   out_6890468877793013770[6] = delta_x[6] + nom_x[6];
   out_6890468877793013770[7] = delta_x[7] + nom_x[7];
   out_6890468877793013770[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7482965015237344929) {
   out_7482965015237344929[0] = -nom_x[0] + true_x[0];
   out_7482965015237344929[1] = -nom_x[1] + true_x[1];
   out_7482965015237344929[2] = -nom_x[2] + true_x[2];
   out_7482965015237344929[3] = -nom_x[3] + true_x[3];
   out_7482965015237344929[4] = -nom_x[4] + true_x[4];
   out_7482965015237344929[5] = -nom_x[5] + true_x[5];
   out_7482965015237344929[6] = -nom_x[6] + true_x[6];
   out_7482965015237344929[7] = -nom_x[7] + true_x[7];
   out_7482965015237344929[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_2866321067012786154) {
   out_2866321067012786154[0] = 1.0;
   out_2866321067012786154[1] = 0.0;
   out_2866321067012786154[2] = 0.0;
   out_2866321067012786154[3] = 0.0;
   out_2866321067012786154[4] = 0.0;
   out_2866321067012786154[5] = 0.0;
   out_2866321067012786154[6] = 0.0;
   out_2866321067012786154[7] = 0.0;
   out_2866321067012786154[8] = 0.0;
   out_2866321067012786154[9] = 0.0;
   out_2866321067012786154[10] = 1.0;
   out_2866321067012786154[11] = 0.0;
   out_2866321067012786154[12] = 0.0;
   out_2866321067012786154[13] = 0.0;
   out_2866321067012786154[14] = 0.0;
   out_2866321067012786154[15] = 0.0;
   out_2866321067012786154[16] = 0.0;
   out_2866321067012786154[17] = 0.0;
   out_2866321067012786154[18] = 0.0;
   out_2866321067012786154[19] = 0.0;
   out_2866321067012786154[20] = 1.0;
   out_2866321067012786154[21] = 0.0;
   out_2866321067012786154[22] = 0.0;
   out_2866321067012786154[23] = 0.0;
   out_2866321067012786154[24] = 0.0;
   out_2866321067012786154[25] = 0.0;
   out_2866321067012786154[26] = 0.0;
   out_2866321067012786154[27] = 0.0;
   out_2866321067012786154[28] = 0.0;
   out_2866321067012786154[29] = 0.0;
   out_2866321067012786154[30] = 1.0;
   out_2866321067012786154[31] = 0.0;
   out_2866321067012786154[32] = 0.0;
   out_2866321067012786154[33] = 0.0;
   out_2866321067012786154[34] = 0.0;
   out_2866321067012786154[35] = 0.0;
   out_2866321067012786154[36] = 0.0;
   out_2866321067012786154[37] = 0.0;
   out_2866321067012786154[38] = 0.0;
   out_2866321067012786154[39] = 0.0;
   out_2866321067012786154[40] = 1.0;
   out_2866321067012786154[41] = 0.0;
   out_2866321067012786154[42] = 0.0;
   out_2866321067012786154[43] = 0.0;
   out_2866321067012786154[44] = 0.0;
   out_2866321067012786154[45] = 0.0;
   out_2866321067012786154[46] = 0.0;
   out_2866321067012786154[47] = 0.0;
   out_2866321067012786154[48] = 0.0;
   out_2866321067012786154[49] = 0.0;
   out_2866321067012786154[50] = 1.0;
   out_2866321067012786154[51] = 0.0;
   out_2866321067012786154[52] = 0.0;
   out_2866321067012786154[53] = 0.0;
   out_2866321067012786154[54] = 0.0;
   out_2866321067012786154[55] = 0.0;
   out_2866321067012786154[56] = 0.0;
   out_2866321067012786154[57] = 0.0;
   out_2866321067012786154[58] = 0.0;
   out_2866321067012786154[59] = 0.0;
   out_2866321067012786154[60] = 1.0;
   out_2866321067012786154[61] = 0.0;
   out_2866321067012786154[62] = 0.0;
   out_2866321067012786154[63] = 0.0;
   out_2866321067012786154[64] = 0.0;
   out_2866321067012786154[65] = 0.0;
   out_2866321067012786154[66] = 0.0;
   out_2866321067012786154[67] = 0.0;
   out_2866321067012786154[68] = 0.0;
   out_2866321067012786154[69] = 0.0;
   out_2866321067012786154[70] = 1.0;
   out_2866321067012786154[71] = 0.0;
   out_2866321067012786154[72] = 0.0;
   out_2866321067012786154[73] = 0.0;
   out_2866321067012786154[74] = 0.0;
   out_2866321067012786154[75] = 0.0;
   out_2866321067012786154[76] = 0.0;
   out_2866321067012786154[77] = 0.0;
   out_2866321067012786154[78] = 0.0;
   out_2866321067012786154[79] = 0.0;
   out_2866321067012786154[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_4675091559223309709) {
   out_4675091559223309709[0] = state[0];
   out_4675091559223309709[1] = state[1];
   out_4675091559223309709[2] = state[2];
   out_4675091559223309709[3] = state[3];
   out_4675091559223309709[4] = state[4];
   out_4675091559223309709[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_4675091559223309709[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_4675091559223309709[7] = state[7];
   out_4675091559223309709[8] = state[8];
}
void F_fun(double *state, double dt, double *out_7041992740625098446) {
   out_7041992740625098446[0] = 1;
   out_7041992740625098446[1] = 0;
   out_7041992740625098446[2] = 0;
   out_7041992740625098446[3] = 0;
   out_7041992740625098446[4] = 0;
   out_7041992740625098446[5] = 0;
   out_7041992740625098446[6] = 0;
   out_7041992740625098446[7] = 0;
   out_7041992740625098446[8] = 0;
   out_7041992740625098446[9] = 0;
   out_7041992740625098446[10] = 1;
   out_7041992740625098446[11] = 0;
   out_7041992740625098446[12] = 0;
   out_7041992740625098446[13] = 0;
   out_7041992740625098446[14] = 0;
   out_7041992740625098446[15] = 0;
   out_7041992740625098446[16] = 0;
   out_7041992740625098446[17] = 0;
   out_7041992740625098446[18] = 0;
   out_7041992740625098446[19] = 0;
   out_7041992740625098446[20] = 1;
   out_7041992740625098446[21] = 0;
   out_7041992740625098446[22] = 0;
   out_7041992740625098446[23] = 0;
   out_7041992740625098446[24] = 0;
   out_7041992740625098446[25] = 0;
   out_7041992740625098446[26] = 0;
   out_7041992740625098446[27] = 0;
   out_7041992740625098446[28] = 0;
   out_7041992740625098446[29] = 0;
   out_7041992740625098446[30] = 1;
   out_7041992740625098446[31] = 0;
   out_7041992740625098446[32] = 0;
   out_7041992740625098446[33] = 0;
   out_7041992740625098446[34] = 0;
   out_7041992740625098446[35] = 0;
   out_7041992740625098446[36] = 0;
   out_7041992740625098446[37] = 0;
   out_7041992740625098446[38] = 0;
   out_7041992740625098446[39] = 0;
   out_7041992740625098446[40] = 1;
   out_7041992740625098446[41] = 0;
   out_7041992740625098446[42] = 0;
   out_7041992740625098446[43] = 0;
   out_7041992740625098446[44] = 0;
   out_7041992740625098446[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_7041992740625098446[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_7041992740625098446[47] = -dt*stiffness_front*state[0]/state[1];
   out_7041992740625098446[48] = -dt*stiffness_front*state[0]/state[1];
   out_7041992740625098446[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_7041992740625098446[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_7041992740625098446[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_7041992740625098446[52] = dt*stiffness_front*state[0]/state[1];
   out_7041992740625098446[53] = -9.8100000000000005*dt;
   out_7041992740625098446[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_7041992740625098446[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_7041992740625098446[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7041992740625098446[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7041992740625098446[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_7041992740625098446[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_7041992740625098446[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_7041992740625098446[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7041992740625098446[62] = 0;
   out_7041992740625098446[63] = 0;
   out_7041992740625098446[64] = 0;
   out_7041992740625098446[65] = 0;
   out_7041992740625098446[66] = 0;
   out_7041992740625098446[67] = 0;
   out_7041992740625098446[68] = 0;
   out_7041992740625098446[69] = 0;
   out_7041992740625098446[70] = 1;
   out_7041992740625098446[71] = 0;
   out_7041992740625098446[72] = 0;
   out_7041992740625098446[73] = 0;
   out_7041992740625098446[74] = 0;
   out_7041992740625098446[75] = 0;
   out_7041992740625098446[76] = 0;
   out_7041992740625098446[77] = 0;
   out_7041992740625098446[78] = 0;
   out_7041992740625098446[79] = 0;
   out_7041992740625098446[80] = 1;
}
void h_25(double *state, double *unused, double *out_7932406487400743565) {
   out_7932406487400743565[0] = state[6];
}
void H_25(double *state, double *unused, double *out_7661151909940655263) {
   out_7661151909940655263[0] = 0;
   out_7661151909940655263[1] = 0;
   out_7661151909940655263[2] = 0;
   out_7661151909940655263[3] = 0;
   out_7661151909940655263[4] = 0;
   out_7661151909940655263[5] = 0;
   out_7661151909940655263[6] = 1;
   out_7661151909940655263[7] = 0;
   out_7661151909940655263[8] = 0;
}
void h_24(double *state, double *unused, double *out_5848801377219229840) {
   out_5848801377219229840[0] = state[4];
   out_5848801377219229840[1] = state[5];
}
void H_24(double *state, double *unused, double *out_2404911629386760327) {
   out_2404911629386760327[0] = 0;
   out_2404911629386760327[1] = 0;
   out_2404911629386760327[2] = 0;
   out_2404911629386760327[3] = 0;
   out_2404911629386760327[4] = 1;
   out_2404911629386760327[5] = 0;
   out_2404911629386760327[6] = 0;
   out_2404911629386760327[7] = 0;
   out_2404911629386760327[8] = 0;
   out_2404911629386760327[9] = 0;
   out_2404911629386760327[10] = 0;
   out_2404911629386760327[11] = 0;
   out_2404911629386760327[12] = 0;
   out_2404911629386760327[13] = 0;
   out_2404911629386760327[14] = 1;
   out_2404911629386760327[15] = 0;
   out_2404911629386760327[16] = 0;
   out_2404911629386760327[17] = 0;
}
void h_30(double *state, double *unused, double *out_4150743608006992190) {
   out_4150743608006992190[0] = state[4];
}
void H_30(double *state, double *unused, double *out_5142818951433406636) {
   out_5142818951433406636[0] = 0;
   out_5142818951433406636[1] = 0;
   out_5142818951433406636[2] = 0;
   out_5142818951433406636[3] = 0;
   out_5142818951433406636[4] = 1;
   out_5142818951433406636[5] = 0;
   out_5142818951433406636[6] = 0;
   out_5142818951433406636[7] = 0;
   out_5142818951433406636[8] = 0;
}
void h_26(double *state, double *unused, double *out_2982999806930850453) {
   out_2982999806930850453[0] = state[7];
}
void H_26(double *state, double *unused, double *out_7044088844894840129) {
   out_7044088844894840129[0] = 0;
   out_7044088844894840129[1] = 0;
   out_7044088844894840129[2] = 0;
   out_7044088844894840129[3] = 0;
   out_7044088844894840129[4] = 0;
   out_7044088844894840129[5] = 0;
   out_7044088844894840129[6] = 0;
   out_7044088844894840129[7] = 1;
   out_7044088844894840129[8] = 0;
}
void h_27(double *state, double *unused, double *out_8535722372077221082) {
   out_8535722372077221082[0] = state[3];
}
void H_27(double *state, double *unused, double *out_7317582263233831547) {
   out_7317582263233831547[0] = 0;
   out_7317582263233831547[1] = 0;
   out_7317582263233831547[2] = 0;
   out_7317582263233831547[3] = 1;
   out_7317582263233831547[4] = 0;
   out_7317582263233831547[5] = 0;
   out_7317582263233831547[6] = 0;
   out_7317582263233831547[7] = 0;
   out_7317582263233831547[8] = 0;
}
void h_29(double *state, double *unused, double *out_6963295711276845573) {
   out_6963295711276845573[0] = state[1];
}
void H_29(double *state, double *unused, double *out_4632587607119014452) {
   out_4632587607119014452[0] = 0;
   out_4632587607119014452[1] = 1;
   out_4632587607119014452[2] = 0;
   out_4632587607119014452[3] = 0;
   out_4632587607119014452[4] = 0;
   out_4632587607119014452[5] = 0;
   out_4632587607119014452[6] = 0;
   out_4632587607119014452[7] = 0;
   out_4632587607119014452[8] = 0;
}
void h_28(double *state, double *unused, double *out_5931317051268523431) {
   out_5931317051268523431[0] = state[0];
}
void H_28(double *state, double *unused, double *out_8731757449521006590) {
   out_8731757449521006590[0] = 1;
   out_8731757449521006590[1] = 0;
   out_8731757449521006590[2] = 0;
   out_8731757449521006590[3] = 0;
   out_8731757449521006590[4] = 0;
   out_8731757449521006590[5] = 0;
   out_8731757449521006590[6] = 0;
   out_8731757449521006590[7] = 0;
   out_8731757449521006590[8] = 0;
}
void h_31(double *state, double *unused, double *out_4070723010972241913) {
   out_4070723010972241913[0] = state[8];
}
void H_31(double *state, double *unused, double *out_6417880742661488653) {
   out_6417880742661488653[0] = 0;
   out_6417880742661488653[1] = 0;
   out_6417880742661488653[2] = 0;
   out_6417880742661488653[3] = 0;
   out_6417880742661488653[4] = 0;
   out_6417880742661488653[5] = 0;
   out_6417880742661488653[6] = 0;
   out_6417880742661488653[7] = 0;
   out_6417880742661488653[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_6890468877793013770) {
  err_fun(nom_x, delta_x, out_6890468877793013770);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_7482965015237344929) {
  inv_err_fun(nom_x, true_x, out_7482965015237344929);
}
void car_H_mod_fun(double *state, double *out_2866321067012786154) {
  H_mod_fun(state, out_2866321067012786154);
}
void car_f_fun(double *state, double dt, double *out_4675091559223309709) {
  f_fun(state,  dt, out_4675091559223309709);
}
void car_F_fun(double *state, double dt, double *out_7041992740625098446) {
  F_fun(state,  dt, out_7041992740625098446);
}
void car_h_25(double *state, double *unused, double *out_7932406487400743565) {
  h_25(state, unused, out_7932406487400743565);
}
void car_H_25(double *state, double *unused, double *out_7661151909940655263) {
  H_25(state, unused, out_7661151909940655263);
}
void car_h_24(double *state, double *unused, double *out_5848801377219229840) {
  h_24(state, unused, out_5848801377219229840);
}
void car_H_24(double *state, double *unused, double *out_2404911629386760327) {
  H_24(state, unused, out_2404911629386760327);
}
void car_h_30(double *state, double *unused, double *out_4150743608006992190) {
  h_30(state, unused, out_4150743608006992190);
}
void car_H_30(double *state, double *unused, double *out_5142818951433406636) {
  H_30(state, unused, out_5142818951433406636);
}
void car_h_26(double *state, double *unused, double *out_2982999806930850453) {
  h_26(state, unused, out_2982999806930850453);
}
void car_H_26(double *state, double *unused, double *out_7044088844894840129) {
  H_26(state, unused, out_7044088844894840129);
}
void car_h_27(double *state, double *unused, double *out_8535722372077221082) {
  h_27(state, unused, out_8535722372077221082);
}
void car_H_27(double *state, double *unused, double *out_7317582263233831547) {
  H_27(state, unused, out_7317582263233831547);
}
void car_h_29(double *state, double *unused, double *out_6963295711276845573) {
  h_29(state, unused, out_6963295711276845573);
}
void car_H_29(double *state, double *unused, double *out_4632587607119014452) {
  H_29(state, unused, out_4632587607119014452);
}
void car_h_28(double *state, double *unused, double *out_5931317051268523431) {
  h_28(state, unused, out_5931317051268523431);
}
void car_H_28(double *state, double *unused, double *out_8731757449521006590) {
  H_28(state, unused, out_8731757449521006590);
}
void car_h_31(double *state, double *unused, double *out_4070723010972241913) {
  h_31(state, unused, out_4070723010972241913);
}
void car_H_31(double *state, double *unused, double *out_6417880742661488653) {
  H_31(state, unused, out_6417880742661488653);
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
