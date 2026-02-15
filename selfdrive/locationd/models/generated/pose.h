#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_429317125348788451);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3742832771295022002);
void pose_H_mod_fun(double *state, double *out_5525492477221495982);
void pose_f_fun(double *state, double dt, double *out_1966217152158734589);
void pose_F_fun(double *state, double dt, double *out_1673440612708029171);
void pose_h_4(double *state, double *unused, double *out_9023995538877315213);
void pose_H_4(double *state, double *unused, double *out_4771331475166783375);
void pose_h_10(double *state, double *unused, double *out_1456621831596792955);
void pose_H_10(double *state, double *unused, double *out_6534650956768077069);
void pose_h_13(double *state, double *unused, double *out_1992768563496168345);
void pose_H_13(double *state, double *unused, double *out_1559057649834450574);
void pose_h_14(double *state, double *unused, double *out_868892539564163678);
void pose_H_14(double *state, double *unused, double *out_808090618827298846);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}