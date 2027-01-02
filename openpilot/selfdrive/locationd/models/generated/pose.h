#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_2504417344614539166);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_427060470655048031);
void pose_H_mod_fun(double *state, double *out_8668203607553734105);
void pose_f_fun(double *state, double dt, double *out_1259331131536409566);
void pose_F_fun(double *state, double dt, double *out_1122989210684985986);
void pose_h_4(double *state, double *unused, double *out_7409009784660886237);
void pose_H_4(double *state, double *unused, double *out_3930458659403858790);
void pose_h_10(double *state, double *unused, double *out_3264895834255437098);
void pose_H_10(double *state, double *unused, double *out_5108139748492283758);
void pose_h_13(double *state, double *unused, double *out_8959697665340772079);
void pose_H_13(double *state, double *unused, double *out_7142732484736191591);
void pose_h_14(double *state, double *unused, double *out_8705668260931884933);
void pose_H_14(double *state, double *unused, double *out_7893699515743343319);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}