#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_5355823884921396832);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3674923795638276531);
void pose_H_mod_fun(double *state, double *out_5376171960193421519);
void pose_f_fun(double *state, double dt, double *out_3815398947254812702);
void pose_F_fun(double *state, double dt, double *out_233270712529399381);
void pose_h_4(double *state, double *unused, double *out_9005208615051535439);
void pose_H_4(double *state, double *unused, double *out_2101949881402472266);
void pose_h_10(double *state, double *unused, double *out_1970279033995613060);
void pose_H_10(double *state, double *unused, double *out_6331390711387832978);
void pose_h_13(double *state, double *unused, double *out_5704956212191255006);
void pose_H_13(double *state, double *unused, double *out_5314223706734805067);
void pose_h_14(double *state, double *unused, double *out_8880471652323747083);
void pose_H_14(double *state, double *unused, double *out_6065190737741956795);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}