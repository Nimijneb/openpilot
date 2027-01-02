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
void car_err_fun(double *nom_x, double *delta_x, double *out_6890468877793013770);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_7482965015237344929);
void car_H_mod_fun(double *state, double *out_2866321067012786154);
void car_f_fun(double *state, double dt, double *out_4675091559223309709);
void car_F_fun(double *state, double dt, double *out_7041992740625098446);
void car_h_25(double *state, double *unused, double *out_7932406487400743565);
void car_H_25(double *state, double *unused, double *out_7661151909940655263);
void car_h_24(double *state, double *unused, double *out_5848801377219229840);
void car_H_24(double *state, double *unused, double *out_2404911629386760327);
void car_h_30(double *state, double *unused, double *out_4150743608006992190);
void car_H_30(double *state, double *unused, double *out_5142818951433406636);
void car_h_26(double *state, double *unused, double *out_2982999806930850453);
void car_H_26(double *state, double *unused, double *out_7044088844894840129);
void car_h_27(double *state, double *unused, double *out_8535722372077221082);
void car_H_27(double *state, double *unused, double *out_7317582263233831547);
void car_h_29(double *state, double *unused, double *out_6963295711276845573);
void car_H_29(double *state, double *unused, double *out_4632587607119014452);
void car_h_28(double *state, double *unused, double *out_5931317051268523431);
void car_H_28(double *state, double *unused, double *out_8731757449521006590);
void car_h_31(double *state, double *unused, double *out_4070723010972241913);
void car_H_31(double *state, double *unused, double *out_6417880742661488653);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}