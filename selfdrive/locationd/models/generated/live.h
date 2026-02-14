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
void live_H(double *in_vec, double *out_77577603748397409);
void live_err_fun(double *nom_x, double *delta_x, double *out_5115118812412227051);
void live_inv_err_fun(double *nom_x, double *true_x, double *out_7148557293318522214);
void live_H_mod_fun(double *state, double *out_8052018316049332799);
void live_f_fun(double *state, double dt, double *out_3555403669121887938);
void live_F_fun(double *state, double dt, double *out_7237169598939022343);
void live_h_4(double *state, double *unused, double *out_7382869288494277387);
void live_H_4(double *state, double *unused, double *out_2935121195242110032);
void live_h_9(double *state, double *unused, double *out_159138799256186362);
void live_H_9(double *state, double *unused, double *out_4352097740022337438);
void live_h_10(double *state, double *unused, double *out_3401477622085845528);
void live_H_10(double *state, double *unused, double *out_176807093361507377);
void live_h_12(double *state, double *unused, double *out_5922126945102274201);
void live_H_12(double *state, double *unused, double *out_9130364501424708588);
void live_h_35(double *state, double *unused, double *out_3620176010617699106);
void live_H_35(double *state, double *unused, double *out_6570816539959829319);
void live_h_32(double *state, double *unused, double *out_8357078829874458541);
void live_H_32(double *state, double *unused, double *out_562705647071237813);
void live_h_13(double *state, double *unused, double *out_8679681409984858244);
void live_H_13(double *state, double *unused, double *out_7740812357840361128);
void live_h_14(double *state, double *unused, double *out_159138799256186362);
void live_H_14(double *state, double *unused, double *out_4352097740022337438);
void live_h_33(double *state, double *unused, double *out_5461605556585657143);
void live_H_33(double *state, double *unused, double *out_7818616918305339843);
void live_predict(double *in_x, double *in_P, double *in_Q, double dt);
}