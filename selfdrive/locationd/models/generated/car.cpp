#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double mass;

void set_mass(double x){ mass = x;}

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_5463613961267144117) {
   out_5463613961267144117[0] = delta_x[0] + nom_x[0];
   out_5463613961267144117[1] = delta_x[1] + nom_x[1];
   out_5463613961267144117[2] = delta_x[2] + nom_x[2];
   out_5463613961267144117[3] = delta_x[3] + nom_x[3];
   out_5463613961267144117[4] = delta_x[4] + nom_x[4];
   out_5463613961267144117[5] = delta_x[5] + nom_x[5];
   out_5463613961267144117[6] = delta_x[6] + nom_x[6];
   out_5463613961267144117[7] = delta_x[7] + nom_x[7];
   out_5463613961267144117[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_2266507513741189646) {
   out_2266507513741189646[0] = -nom_x[0] + true_x[0];
   out_2266507513741189646[1] = -nom_x[1] + true_x[1];
   out_2266507513741189646[2] = -nom_x[2] + true_x[2];
   out_2266507513741189646[3] = -nom_x[3] + true_x[3];
   out_2266507513741189646[4] = -nom_x[4] + true_x[4];
   out_2266507513741189646[5] = -nom_x[5] + true_x[5];
   out_2266507513741189646[6] = -nom_x[6] + true_x[6];
   out_2266507513741189646[7] = -nom_x[7] + true_x[7];
   out_2266507513741189646[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_2916099252578849799) {
   out_2916099252578849799[0] = 1.0;
   out_2916099252578849799[1] = 0.0;
   out_2916099252578849799[2] = 0.0;
   out_2916099252578849799[3] = 0.0;
   out_2916099252578849799[4] = 0.0;
   out_2916099252578849799[5] = 0.0;
   out_2916099252578849799[6] = 0.0;
   out_2916099252578849799[7] = 0.0;
   out_2916099252578849799[8] = 0.0;
   out_2916099252578849799[9] = 0.0;
   out_2916099252578849799[10] = 1.0;
   out_2916099252578849799[11] = 0.0;
   out_2916099252578849799[12] = 0.0;
   out_2916099252578849799[13] = 0.0;
   out_2916099252578849799[14] = 0.0;
   out_2916099252578849799[15] = 0.0;
   out_2916099252578849799[16] = 0.0;
   out_2916099252578849799[17] = 0.0;
   out_2916099252578849799[18] = 0.0;
   out_2916099252578849799[19] = 0.0;
   out_2916099252578849799[20] = 1.0;
   out_2916099252578849799[21] = 0.0;
   out_2916099252578849799[22] = 0.0;
   out_2916099252578849799[23] = 0.0;
   out_2916099252578849799[24] = 0.0;
   out_2916099252578849799[25] = 0.0;
   out_2916099252578849799[26] = 0.0;
   out_2916099252578849799[27] = 0.0;
   out_2916099252578849799[28] = 0.0;
   out_2916099252578849799[29] = 0.0;
   out_2916099252578849799[30] = 1.0;
   out_2916099252578849799[31] = 0.0;
   out_2916099252578849799[32] = 0.0;
   out_2916099252578849799[33] = 0.0;
   out_2916099252578849799[34] = 0.0;
   out_2916099252578849799[35] = 0.0;
   out_2916099252578849799[36] = 0.0;
   out_2916099252578849799[37] = 0.0;
   out_2916099252578849799[38] = 0.0;
   out_2916099252578849799[39] = 0.0;
   out_2916099252578849799[40] = 1.0;
   out_2916099252578849799[41] = 0.0;
   out_2916099252578849799[42] = 0.0;
   out_2916099252578849799[43] = 0.0;
   out_2916099252578849799[44] = 0.0;
   out_2916099252578849799[45] = 0.0;
   out_2916099252578849799[46] = 0.0;
   out_2916099252578849799[47] = 0.0;
   out_2916099252578849799[48] = 0.0;
   out_2916099252578849799[49] = 0.0;
   out_2916099252578849799[50] = 1.0;
   out_2916099252578849799[51] = 0.0;
   out_2916099252578849799[52] = 0.0;
   out_2916099252578849799[53] = 0.0;
   out_2916099252578849799[54] = 0.0;
   out_2916099252578849799[55] = 0.0;
   out_2916099252578849799[56] = 0.0;
   out_2916099252578849799[57] = 0.0;
   out_2916099252578849799[58] = 0.0;
   out_2916099252578849799[59] = 0.0;
   out_2916099252578849799[60] = 1.0;
   out_2916099252578849799[61] = 0.0;
   out_2916099252578849799[62] = 0.0;
   out_2916099252578849799[63] = 0.0;
   out_2916099252578849799[64] = 0.0;
   out_2916099252578849799[65] = 0.0;
   out_2916099252578849799[66] = 0.0;
   out_2916099252578849799[67] = 0.0;
   out_2916099252578849799[68] = 0.0;
   out_2916099252578849799[69] = 0.0;
   out_2916099252578849799[70] = 1.0;
   out_2916099252578849799[71] = 0.0;
   out_2916099252578849799[72] = 0.0;
   out_2916099252578849799[73] = 0.0;
   out_2916099252578849799[74] = 0.0;
   out_2916099252578849799[75] = 0.0;
   out_2916099252578849799[76] = 0.0;
   out_2916099252578849799[77] = 0.0;
   out_2916099252578849799[78] = 0.0;
   out_2916099252578849799[79] = 0.0;
   out_2916099252578849799[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_3442956008046144536) {
   out_3442956008046144536[0] = state[0];
   out_3442956008046144536[1] = state[1];
   out_3442956008046144536[2] = state[2];
   out_3442956008046144536[3] = state[3];
   out_3442956008046144536[4] = state[4];
   out_3442956008046144536[5] = dt*((-state[4] + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*state[4]))*state[6] - 9.8000000000000007*state[8] + stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(mass*state[1]) + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/(mass*state[4])) + state[5];
   out_3442956008046144536[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_3442956008046144536[7] = state[7];
   out_3442956008046144536[8] = state[8];
}
void F_fun(double *state, double dt, double *out_1649450867227343662) {
   out_1649450867227343662[0] = 1;
   out_1649450867227343662[1] = 0;
   out_1649450867227343662[2] = 0;
   out_1649450867227343662[3] = 0;
   out_1649450867227343662[4] = 0;
   out_1649450867227343662[5] = 0;
   out_1649450867227343662[6] = 0;
   out_1649450867227343662[7] = 0;
   out_1649450867227343662[8] = 0;
   out_1649450867227343662[9] = 0;
   out_1649450867227343662[10] = 1;
   out_1649450867227343662[11] = 0;
   out_1649450867227343662[12] = 0;
   out_1649450867227343662[13] = 0;
   out_1649450867227343662[14] = 0;
   out_1649450867227343662[15] = 0;
   out_1649450867227343662[16] = 0;
   out_1649450867227343662[17] = 0;
   out_1649450867227343662[18] = 0;
   out_1649450867227343662[19] = 0;
   out_1649450867227343662[20] = 1;
   out_1649450867227343662[21] = 0;
   out_1649450867227343662[22] = 0;
   out_1649450867227343662[23] = 0;
   out_1649450867227343662[24] = 0;
   out_1649450867227343662[25] = 0;
   out_1649450867227343662[26] = 0;
   out_1649450867227343662[27] = 0;
   out_1649450867227343662[28] = 0;
   out_1649450867227343662[29] = 0;
   out_1649450867227343662[30] = 1;
   out_1649450867227343662[31] = 0;
   out_1649450867227343662[32] = 0;
   out_1649450867227343662[33] = 0;
   out_1649450867227343662[34] = 0;
   out_1649450867227343662[35] = 0;
   out_1649450867227343662[36] = 0;
   out_1649450867227343662[37] = 0;
   out_1649450867227343662[38] = 0;
   out_1649450867227343662[39] = 0;
   out_1649450867227343662[40] = 1;
   out_1649450867227343662[41] = 0;
   out_1649450867227343662[42] = 0;
   out_1649450867227343662[43] = 0;
   out_1649450867227343662[44] = 0;
   out_1649450867227343662[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/(mass*state[1]) + (-stiffness_front - stiffness_rear)*state[5]/(mass*state[4]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/(mass*state[4]));
   out_1649450867227343662[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(mass*pow(state[1], 2));
   out_1649450867227343662[47] = -dt*stiffness_front*state[0]/(mass*state[1]);
   out_1649450867227343662[48] = -dt*stiffness_front*state[0]/(mass*state[1]);
   out_1649450867227343662[49] = dt*((-1 - (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*pow(state[4], 2)))*state[6] - (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/(mass*pow(state[4], 2)));
   out_1649450867227343662[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/(mass*state[4]) + 1;
   out_1649450867227343662[51] = dt*(-state[4] + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*state[4]));
   out_1649450867227343662[52] = dt*stiffness_front*state[0]/(mass*state[1]);
   out_1649450867227343662[53] = -9.8000000000000007*dt;
   out_1649450867227343662[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_1649450867227343662[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_1649450867227343662[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1649450867227343662[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1649450867227343662[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_1649450867227343662[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_1649450867227343662[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_1649450867227343662[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1649450867227343662[62] = 0;
   out_1649450867227343662[63] = 0;
   out_1649450867227343662[64] = 0;
   out_1649450867227343662[65] = 0;
   out_1649450867227343662[66] = 0;
   out_1649450867227343662[67] = 0;
   out_1649450867227343662[68] = 0;
   out_1649450867227343662[69] = 0;
   out_1649450867227343662[70] = 1;
   out_1649450867227343662[71] = 0;
   out_1649450867227343662[72] = 0;
   out_1649450867227343662[73] = 0;
   out_1649450867227343662[74] = 0;
   out_1649450867227343662[75] = 0;
   out_1649450867227343662[76] = 0;
   out_1649450867227343662[77] = 0;
   out_1649450867227343662[78] = 0;
   out_1649450867227343662[79] = 0;
   out_1649450867227343662[80] = 1;
}
void h_25(double *state, double *unused, double *out_5116755518888699517) {
   out_5116755518888699517[0] = state[6];
}
void H_25(double *state, double *unused, double *out_4220438362770821419) {
   out_4220438362770821419[0] = 0;
   out_4220438362770821419[1] = 0;
   out_4220438362770821419[2] = 0;
   out_4220438362770821419[3] = 0;
   out_4220438362770821419[4] = 0;
   out_4220438362770821419[5] = 0;
   out_4220438362770821419[6] = 1;
   out_4220438362770821419[7] = 0;
   out_4220438362770821419[8] = 0;
}
void h_24(double *state, double *unused, double *out_227042120936643487) {
   out_227042120936643487[0] = state[4];
   out_227042120936643487[1] = state[5];
}
void H_24(double *state, double *unused, double *out_1590947268251955546) {
   out_1590947268251955546[0] = 0;
   out_1590947268251955546[1] = 0;
   out_1590947268251955546[2] = 0;
   out_1590947268251955546[3] = 0;
   out_1590947268251955546[4] = 1;
   out_1590947268251955546[5] = 0;
   out_1590947268251955546[6] = 0;
   out_1590947268251955546[7] = 0;
   out_1590947268251955546[8] = 0;
   out_1590947268251955546[9] = 0;
   out_1590947268251955546[10] = 0;
   out_1590947268251955546[11] = 0;
   out_1590947268251955546[12] = 0;
   out_1590947268251955546[13] = 0;
   out_1590947268251955546[14] = 1;
   out_1590947268251955546[15] = 0;
   out_1590947268251955546[16] = 0;
   out_1590947268251955546[17] = 0;
}
void h_30(double *state, double *unused, double *out_5077117073081951881) {
   out_5077117073081951881[0] = state[4];
}
void H_30(double *state, double *unused, double *out_4349777309914061489) {
   out_4349777309914061489[0] = 0;
   out_4349777309914061489[1] = 0;
   out_4349777309914061489[2] = 0;
   out_4349777309914061489[3] = 0;
   out_4349777309914061489[4] = 1;
   out_4349777309914061489[5] = 0;
   out_4349777309914061489[6] = 0;
   out_4349777309914061489[7] = 0;
   out_4349777309914061489[8] = 0;
}
void h_26(double *state, double *unused, double *out_5680432957758429398) {
   out_5680432957758429398[0] = state[7];
}
void H_26(double *state, double *unused, double *out_7961941681644877643) {
   out_7961941681644877643[0] = 0;
   out_7961941681644877643[1] = 0;
   out_7961941681644877643[2] = 0;
   out_7961941681644877643[3] = 0;
   out_7961941681644877643[4] = 0;
   out_7961941681644877643[5] = 0;
   out_7961941681644877643[6] = 0;
   out_7961941681644877643[7] = 1;
   out_7961941681644877643[8] = 0;
}
void h_27(double *state, double *unused, double *out_525974352192257318) {
   out_525974352192257318[0] = state[3];
}
void H_27(double *state, double *unused, double *out_6524540621714486400) {
   out_6524540621714486400[0] = 0;
   out_6524540621714486400[1] = 0;
   out_6524540621714486400[2] = 0;
   out_6524540621714486400[3] = 1;
   out_6524540621714486400[4] = 0;
   out_6524540621714486400[5] = 0;
   out_6524540621714486400[6] = 0;
   out_6524540621714486400[7] = 0;
   out_6524540621714486400[8] = 0;
}
void h_29(double *state, double *unused, double *out_651756157783720348) {
   out_651756157783720348[0] = state[1];
}
void H_29(double *state, double *unused, double *out_3839545965599669305) {
   out_3839545965599669305[0] = 0;
   out_3839545965599669305[1] = 1;
   out_3839545965599669305[2] = 0;
   out_3839545965599669305[3] = 0;
   out_3839545965599669305[4] = 0;
   out_3839545965599669305[5] = 0;
   out_3839545965599669305[6] = 0;
   out_3839545965599669305[7] = 0;
   out_3839545965599669305[8] = 0;
}
void h_28(double *state, double *unused, double *out_1164473482543423642) {
   out_1164473482543423642[0] = state[0];
}
void H_28(double *state, double *unused, double *out_8921944982669199879) {
   out_8921944982669199879[0] = 1;
   out_8921944982669199879[1] = 0;
   out_8921944982669199879[2] = 0;
   out_8921944982669199879[3] = 0;
   out_8921944982669199879[4] = 0;
   out_8921944982669199879[5] = 0;
   out_8921944982669199879[6] = 0;
   out_8921944982669199879[7] = 0;
   out_8921944982669199879[8] = 0;
}
void h_31(double *state, double *unused, double *out_3025067522839705160) {
   out_3025067522839705160[0] = state[8];
}
void H_31(double *state, double *unused, double *out_4189792400893860991) {
   out_4189792400893860991[0] = 0;
   out_4189792400893860991[1] = 0;
   out_4189792400893860991[2] = 0;
   out_4189792400893860991[3] = 0;
   out_4189792400893860991[4] = 0;
   out_4189792400893860991[5] = 0;
   out_4189792400893860991[6] = 0;
   out_4189792400893860991[7] = 0;
   out_4189792400893860991[8] = 1;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_5463613961267144117) {
  err_fun(nom_x, delta_x, out_5463613961267144117);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_2266507513741189646) {
  inv_err_fun(nom_x, true_x, out_2266507513741189646);
}
void car_H_mod_fun(double *state, double *out_2916099252578849799) {
  H_mod_fun(state, out_2916099252578849799);
}
void car_f_fun(double *state, double dt, double *out_3442956008046144536) {
  f_fun(state,  dt, out_3442956008046144536);
}
void car_F_fun(double *state, double dt, double *out_1649450867227343662) {
  F_fun(state,  dt, out_1649450867227343662);
}
void car_h_25(double *state, double *unused, double *out_5116755518888699517) {
  h_25(state, unused, out_5116755518888699517);
}
void car_H_25(double *state, double *unused, double *out_4220438362770821419) {
  H_25(state, unused, out_4220438362770821419);
}
void car_h_24(double *state, double *unused, double *out_227042120936643487) {
  h_24(state, unused, out_227042120936643487);
}
void car_H_24(double *state, double *unused, double *out_1590947268251955546) {
  H_24(state, unused, out_1590947268251955546);
}
void car_h_30(double *state, double *unused, double *out_5077117073081951881) {
  h_30(state, unused, out_5077117073081951881);
}
void car_H_30(double *state, double *unused, double *out_4349777309914061489) {
  H_30(state, unused, out_4349777309914061489);
}
void car_h_26(double *state, double *unused, double *out_5680432957758429398) {
  h_26(state, unused, out_5680432957758429398);
}
void car_H_26(double *state, double *unused, double *out_7961941681644877643) {
  H_26(state, unused, out_7961941681644877643);
}
void car_h_27(double *state, double *unused, double *out_525974352192257318) {
  h_27(state, unused, out_525974352192257318);
}
void car_H_27(double *state, double *unused, double *out_6524540621714486400) {
  H_27(state, unused, out_6524540621714486400);
}
void car_h_29(double *state, double *unused, double *out_651756157783720348) {
  h_29(state, unused, out_651756157783720348);
}
void car_H_29(double *state, double *unused, double *out_3839545965599669305) {
  H_29(state, unused, out_3839545965599669305);
}
void car_h_28(double *state, double *unused, double *out_1164473482543423642) {
  h_28(state, unused, out_1164473482543423642);
}
void car_H_28(double *state, double *unused, double *out_8921944982669199879) {
  H_28(state, unused, out_8921944982669199879);
}
void car_h_31(double *state, double *unused, double *out_3025067522839705160) {
  h_31(state, unused, out_3025067522839705160);
}
void car_H_31(double *state, double *unused, double *out_4189792400893860991) {
  H_31(state, unused, out_4189792400893860991);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_mass(double x) {
  set_mass(x);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "mass", car_set_mass },
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
