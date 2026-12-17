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
void car_err_fun(double *nom_x, double *delta_x, double *out_4466105834562919721);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6916670675788322945);
void car_H_mod_fun(double *state, double *out_6559363721481512707);
void car_f_fun(double *state, double dt, double *out_8120609353749446680);
void car_F_fun(double *state, double dt, double *out_1118298374336720544);
void car_h_25(double *state, double *unused, double *out_8893182347964539991);
void car_H_25(double *state, double *unused, double *out_2633824504430724530);
void car_h_24(double *state, double *unused, double *out_188660742006744579);
void car_H_24(double *state, double *unused, double *out_7380333831397233564);
void car_h_30(double *state, double *unused, double *out_2122347121614189055);
void car_H_30(double *state, double *unused, double *out_115491545923475903);
void car_h_26(double *state, double *unused, double *out_3812794956349870015);
void car_H_26(double *state, double *unused, double *out_670701465330076071);
void car_h_27(double *state, double *unused, double *out_4551888458084165980);
void car_H_27(double *state, double *unused, double *out_2108102525260467314);
void car_h_29(double *state, double *unused, double *out_7124020389275034700);
void car_H_29(double *state, double *unused, double *out_394739798390916281);
void car_h_28(double *state, double *unused, double *out_8552988379739355073);
void car_H_28(double *state, double *unused, double *out_4687659218678614293);
void car_h_31(double *state, double *unused, double *out_1790296468924339184);
void car_H_31(double *state, double *unused, double *out_4442850746081092723);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}