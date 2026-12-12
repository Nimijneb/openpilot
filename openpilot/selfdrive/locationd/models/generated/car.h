#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_7400967505583540033);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8424254416785451975);
void car_H_mod_fun(double *state, double *out_5314172599072213115);
void car_f_fun(double *state, double dt, double *out_4768790113672530462);
void car_F_fun(double *state, double dt, double *out_45379166414271258);
void car_h_25(double *state, double *unused, double *out_8001884902601536781);
void car_H_25(double *state, double *unused, double *out_8228879649452673661);
void car_h_24(double *state, double *unused, double *out_4077999592449440173);
void car_H_24(double *state, double *unused, double *out_6051665225845523688);
void car_h_30(double *state, double *unused, double *out_1231049676251185845);
void car_H_30(double *state, double *unused, double *out_5710546690945425034);
void car_h_26(double *state, double *unused, double *out_627733791574708328);
void car_H_26(double *state, double *unused, double *out_6476361105382821731);
void car_h_27(double *state, double *unused, double *out_5443185903447169190);
void car_H_27(double *state, double *unused, double *out_7885310002745849945);
void car_h_29(double *state, double *unused, double *out_1805736375193146840);
void car_H_29(double *state, double *unused, double *out_5200315346631032850);
void car_h_28(double *state, double *unused, double *out_6386695756348831625);
void car_H_28(double *state, double *unused, double *out_8164029710008988192);
void car_h_31(double *state, double *unused, double *out_8994227778479131668);
void car_H_31(double *state, double *unused, double *out_5850153003149470255);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}