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
void live_H(double *in_vec, double *out_1980989868784501541);
void live_err_fun(double *nom_x, double *delta_x, double *out_6037710226344855311);
void live_inv_err_fun(double *nom_x, double *true_x, double *out_319119537481412276);
void live_H_mod_fun(double *state, double *out_2086428066999432424);
void live_f_fun(double *state, double dt, double *out_9005517952845840523);
void live_F_fun(double *state, double dt, double *out_7666281440311302031);
void live_h_4(double *state, double *unused, double *out_8106139042417342625);
void live_H_4(double *state, double *unused, double *out_2355849051293225661);
void live_h_9(double *state, double *unused, double *out_273248577985910514);
void live_H_9(double *state, double *unused, double *out_8803676087151878485);
void live_h_10(double *state, double *unused, double *out_158646969512352652);
void live_H_10(double *state, double *unused, double *out_460059516073297698);
void live_h_12(double *state, double *unused, double *out_2331599192820993259);
void live_H_12(double *state, double *unused, double *out_7375305459325187456);
void live_h_35(double *state, double *unused, double *out_8525802491913643370);
void live_H_35(double *state, double *unused, double *out_5722511108665833037);
void live_h_32(double *state, double *unused, double *out_4353207245884638124);
void live_H_32(double *state, double *unused, double *out_1503811870993923967);
void live_h_13(double *state, double *unused, double *out_5481530341256111403);
void live_H_13(double *state, double *unused, double *out_5779028380769668389);
void live_h_14(double *state, double *unused, double *out_273248577985910514);
void live_H_14(double *state, double *unused, double *out_8803676087151878485);
void live_h_33(double *state, double *unused, double *out_2831723569829719895);
void live_H_33(double *state, double *unused, double *out_8873068113304690641);
void live_predict(double *in_x, double *in_P, double *in_Q, double dt);
}