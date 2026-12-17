#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_6954904114830035129);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2227782925584016685);
void pose_H_mod_fun(double *state, double *out_86495766422351657);
void pose_f_fun(double *state, double dt, double *out_5195381808907291934);
void pose_F_fun(double *state, double dt, double *out_1474666712923458311);
void pose_h_4(double *state, double *unused, double *out_5216510913955891449);
void pose_H_4(double *state, double *unused, double *out_4426334615520972667);
void pose_h_10(double *state, double *unused, double *out_1764353264245769108);
void pose_H_10(double *state, double *unused, double *out_7002023485500109085);
void pose_h_13(double *state, double *unused, double *out_6981694680616002641);
void pose_H_13(double *state, double *unused, double *out_6409778249871878020);
void pose_h_14(double *state, double *unused, double *out_6342405051160402732);
void pose_H_14(double *state, double *unused, double *out_8389575471860457196);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}