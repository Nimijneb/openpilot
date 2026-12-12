#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_7764717565162135079);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4282895506392593285);
void pose_H_mod_fun(double *state, double *out_6665184817429205786);
void pose_f_fun(double *state, double dt, double *out_4625861174451709135);
void pose_F_fun(double *state, double dt, double *out_2129302871082383561);
void pose_h_4(double *state, double *unused, double *out_6271000671033840537);
void pose_H_4(double *state, double *unused, double *out_3464774916327735762);
void pose_h_10(double *state, double *unused, double *out_1984256257290973774);
void pose_H_10(double *state, double *unused, double *out_7518137665162921243);
void pose_h_13(double *state, double *unused, double *out_6519895521724074680);
void pose_H_13(double *state, double *unused, double *out_4029376836009579866);
void pose_h_14(double *state, double *unused, double *out_1007516241798773682);
void pose_H_14(double *state, double *unused, double *out_381986484032363466);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}