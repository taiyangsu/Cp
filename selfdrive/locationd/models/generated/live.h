#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void live_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_9(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_12(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_35(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_32(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_33(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_H(double *in_vec, double *out_3020480737167381606);
void live_err_fun(double *nom_x, double *delta_x, double *out_7529240445396257686);
void live_inv_err_fun(double *nom_x, double *true_x, double *out_189512769496529675);
void live_H_mod_fun(double *state, double *out_2318451928949065868);
void live_f_fun(double *state, double dt, double *out_8190079133879519120);
void live_F_fun(double *state, double dt, double *out_7062807830262386554);
void live_h_4(double *state, double *unused, double *out_5124359657207219457);
void live_H_4(double *state, double *unused, double *out_4299663961754582221);
void live_h_9(double *state, double *unused, double *out_6105775102470831603);
void live_H_9(double *state, double *unused, double *out_6859861176690521925);
void live_h_10(double *state, double *unused, double *out_5958871262234371438);
void live_H_10(double *state, double *unused, double *out_268296124700797040);
void live_h_12(double *state, double *unused, double *out_6536801876476369250);
void live_H_12(double *state, double *unused, double *out_2081594415288150775);
void live_h_35(double *state, double *unused, double *out_915953501293537558);
void live_H_35(double *state, double *unused, double *out_6382060671597993891);
void live_h_32(double *state, double *unused, double *out_292003947211201030);
void live_H_32(double *state, double *unused, double *out_7797490804067930066);
void live_h_13(double *state, double *unused, double *out_6575774751947971765);
void live_H_13(double *state, double *unused, double *out_3582052834088380091);
void live_h_14(double *state, double *unused, double *out_6105775102470831603);
void live_H_14(double *state, double *unused, double *out_6859861176690521925);
void live_h_33(double *state, double *unused, double *out_4882983831108878738);
void live_H_33(double *state, double *unused, double *out_3814525621675720538);
void live_predict(double *in_x, double *in_P, double *in_Q, double dt);
}