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
void car_err_fun(double *nom_x, double *delta_x, double *out_2557322849803547986);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5765229719436172910);
void car_H_mod_fun(double *state, double *out_4993685610586663967);
void car_f_fun(double *state, double dt, double *out_8982882565322377632);
void car_F_fun(double *state, double dt, double *out_4748477287244053725);
void car_h_25(double *state, double *unused, double *out_1098514991416862874);
void car_H_25(double *state, double *unused, double *out_1470704960597172290);
void car_h_24(double *state, double *unused, double *out_7272360124903645870);
void car_H_24(double *state, double *unused, double *out_2087220638205150846);
void car_h_30(double *state, double *unused, double *out_941328323065733729);
void car_H_30(double *state, double *unused, double *out_5998401290724780488);
void car_h_26(double *state, double *unused, double *out_8376471757494434542);
void car_H_26(double *state, double *unused, double *out_5212208279471228514);
void car_h_27(double *state, double *unused, double *out_155005138515200439);
void car_H_27(double *state, double *unused, double *out_3774807219540837271);
void car_h_29(double *state, double *unused, double *out_1663076997742963922);
void car_H_29(double *state, double *unused, double *out_5488169946410388304);
void car_h_28(double *state, double *unused, double *out_2881780912929132246);
void car_H_28(double *state, double *unused, double *out_7876175110229632738);
void car_h_31(double *state, double *unused, double *out_7869350217767213810);
void car_H_31(double *state, double *unused, double *out_1440058998720211862);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_mass(double x);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}