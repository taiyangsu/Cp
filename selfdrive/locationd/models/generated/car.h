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
void car_err_fun(double *nom_x, double *delta_x, double *out_5463613961267144117);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_2266507513741189646);
void car_H_mod_fun(double *state, double *out_2916099252578849799);
void car_f_fun(double *state, double dt, double *out_3442956008046144536);
void car_F_fun(double *state, double dt, double *out_1649450867227343662);
void car_h_25(double *state, double *unused, double *out_5116755518888699517);
void car_H_25(double *state, double *unused, double *out_4220438362770821419);
void car_h_24(double *state, double *unused, double *out_227042120936643487);
void car_H_24(double *state, double *unused, double *out_1590947268251955546);
void car_h_30(double *state, double *unused, double *out_5077117073081951881);
void car_H_30(double *state, double *unused, double *out_4349777309914061489);
void car_h_26(double *state, double *unused, double *out_5680432957758429398);
void car_H_26(double *state, double *unused, double *out_7961941681644877643);
void car_h_27(double *state, double *unused, double *out_525974352192257318);
void car_H_27(double *state, double *unused, double *out_6524540621714486400);
void car_h_29(double *state, double *unused, double *out_651756157783720348);
void car_H_29(double *state, double *unused, double *out_3839545965599669305);
void car_h_28(double *state, double *unused, double *out_1164473482543423642);
void car_H_28(double *state, double *unused, double *out_8921944982669199879);
void car_h_31(double *state, double *unused, double *out_3025067522839705160);
void car_H_31(double *state, double *unused, double *out_4189792400893860991);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_mass(double x);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}