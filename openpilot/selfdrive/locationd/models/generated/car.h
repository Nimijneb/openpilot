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
void car_err_fun(double *nom_x, double *delta_x, double *out_3243261123802944483);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8356707575797369518);
void car_H_mod_fun(double *state, double *out_6814853983878549178);
void car_f_fun(double *state, double dt, double *out_3165418571473627770);
void car_F_fun(double *state, double dt, double *out_2936949555243498850);
void car_h_25(double *state, double *unused, double *out_3752670508912365645);
void car_H_25(double *state, double *unused, double *out_8108841451185637290);
void car_h_24(double *state, double *unused, double *out_5760728444763082249);
void car_H_24(double *state, double *unused, double *out_8112194838545045764);
void car_h_30(double *state, double *unused, double *out_1773386927638657468);
void car_H_30(double *state, double *unused, double *out_3421212281032297571);
void car_h_26(double *state, double *unused, double *out_7416116798719614303);
void car_H_26(double *state, double *unused, double *out_4367338132311581066);
void car_h_27(double *state, double *unused, double *out_8447622507337012503);
void car_H_27(double *state, double *unused, double *out_5595975592832722482);
void car_h_29(double *state, double *unused, double *out_3228286340022188177);
void car_H_29(double *state, double *unused, double *out_2910980936717905387);
void car_h_28(double *state, double *unused, double *out_9055611713470876678);
void car_H_28(double *state, double *unused, double *out_7993379953787435961);
void car_h_31(double *state, double *unused, double *out_5686030518177185707);
void car_H_31(double *state, double *unused, double *out_8139487413062597718);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}