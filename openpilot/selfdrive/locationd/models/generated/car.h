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
void car_err_fun(double *nom_x, double *delta_x, double *out_3132886806194307717);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_7492035309196906605);
void car_H_mod_fun(double *state, double *out_5440110605959092781);
void car_f_fun(double *state, double dt, double *out_240409864653291510);
void car_F_fun(double *state, double dt, double *out_225949660386307016);
void car_h_25(double *state, double *unused, double *out_4994537042142625063);
void car_H_25(double *state, double *unused, double *out_6509610507860428884);
void car_h_24(double *state, double *unused, double *out_3768188578989880380);
void car_H_24(double *state, double *unused, double *out_933064085128287436);
void car_h_30(double *state, double *unused, double *out_1776298184207725873);
void car_H_30(double *state, double *unused, double *out_1981914177732820686);
void car_h_26(double *state, double *unused, double *out_832788331306063438);
void car_H_26(double *state, double *unused, double *out_2768107188986372660);
void car_h_27(double *state, double *unused, double *out_8450533763906080908);
void car_H_27(double *state, double *unused, double *out_192849134067604225);
void car_h_29(double *state, double *unused, double *out_4813084235652058558);
void car_H_29(double *state, double *unused, double *out_2492145522047212870);
void car_h_28(double *state, double *unused, double *out_2993447606010404929);
void car_H_28(double *state, double *unused, double *out_2590253495022317704);
void car_h_31(double *state, double *unused, double *out_2046811051787140102);
void car_H_31(double *state, double *unused, double *out_2141899086753021184);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}