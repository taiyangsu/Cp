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
void err_fun(double *nom_x, double *delta_x, double *out_2557322849803547986) {
   out_2557322849803547986[0] = delta_x[0] + nom_x[0];
   out_2557322849803547986[1] = delta_x[1] + nom_x[1];
   out_2557322849803547986[2] = delta_x[2] + nom_x[2];
   out_2557322849803547986[3] = delta_x[3] + nom_x[3];
   out_2557322849803547986[4] = delta_x[4] + nom_x[4];
   out_2557322849803547986[5] = delta_x[5] + nom_x[5];
   out_2557322849803547986[6] = delta_x[6] + nom_x[6];
   out_2557322849803547986[7] = delta_x[7] + nom_x[7];
   out_2557322849803547986[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5765229719436172910) {
   out_5765229719436172910[0] = -nom_x[0] + true_x[0];
   out_5765229719436172910[1] = -nom_x[1] + true_x[1];
   out_5765229719436172910[2] = -nom_x[2] + true_x[2];
   out_5765229719436172910[3] = -nom_x[3] + true_x[3];
   out_5765229719436172910[4] = -nom_x[4] + true_x[4];
   out_5765229719436172910[5] = -nom_x[5] + true_x[5];
   out_5765229719436172910[6] = -nom_x[6] + true_x[6];
   out_5765229719436172910[7] = -nom_x[7] + true_x[7];
   out_5765229719436172910[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_4993685610586663967) {
   out_4993685610586663967[0] = 1.0;
   out_4993685610586663967[1] = 0.0;
   out_4993685610586663967[2] = 0.0;
   out_4993685610586663967[3] = 0.0;
   out_4993685610586663967[4] = 0.0;
   out_4993685610586663967[5] = 0.0;
   out_4993685610586663967[6] = 0.0;
   out_4993685610586663967[7] = 0.0;
   out_4993685610586663967[8] = 0.0;
   out_4993685610586663967[9] = 0.0;
   out_4993685610586663967[10] = 1.0;
   out_4993685610586663967[11] = 0.0;
   out_4993685610586663967[12] = 0.0;
   out_4993685610586663967[13] = 0.0;
   out_4993685610586663967[14] = 0.0;
   out_4993685610586663967[15] = 0.0;
   out_4993685610586663967[16] = 0.0;
   out_4993685610586663967[17] = 0.0;
   out_4993685610586663967[18] = 0.0;
   out_4993685610586663967[19] = 0.0;
   out_4993685610586663967[20] = 1.0;
   out_4993685610586663967[21] = 0.0;
   out_4993685610586663967[22] = 0.0;
   out_4993685610586663967[23] = 0.0;
   out_4993685610586663967[24] = 0.0;
   out_4993685610586663967[25] = 0.0;
   out_4993685610586663967[26] = 0.0;
   out_4993685610586663967[27] = 0.0;
   out_4993685610586663967[28] = 0.0;
   out_4993685610586663967[29] = 0.0;
   out_4993685610586663967[30] = 1.0;
   out_4993685610586663967[31] = 0.0;
   out_4993685610586663967[32] = 0.0;
   out_4993685610586663967[33] = 0.0;
   out_4993685610586663967[34] = 0.0;
   out_4993685610586663967[35] = 0.0;
   out_4993685610586663967[36] = 0.0;
   out_4993685610586663967[37] = 0.0;
   out_4993685610586663967[38] = 0.0;
   out_4993685610586663967[39] = 0.0;
   out_4993685610586663967[40] = 1.0;
   out_4993685610586663967[41] = 0.0;
   out_4993685610586663967[42] = 0.0;
   out_4993685610586663967[43] = 0.0;
   out_4993685610586663967[44] = 0.0;
   out_4993685610586663967[45] = 0.0;
   out_4993685610586663967[46] = 0.0;
   out_4993685610586663967[47] = 0.0;
   out_4993685610586663967[48] = 0.0;
   out_4993685610586663967[49] = 0.0;
   out_4993685610586663967[50] = 1.0;
   out_4993685610586663967[51] = 0.0;
   out_4993685610586663967[52] = 0.0;
   out_4993685610586663967[53] = 0.0;
   out_4993685610586663967[54] = 0.0;
   out_4993685610586663967[55] = 0.0;
   out_4993685610586663967[56] = 0.0;
   out_4993685610586663967[57] = 0.0;
   out_4993685610586663967[58] = 0.0;
   out_4993685610586663967[59] = 0.0;
   out_4993685610586663967[60] = 1.0;
   out_4993685610586663967[61] = 0.0;
   out_4993685610586663967[62] = 0.0;
   out_4993685610586663967[63] = 0.0;
   out_4993685610586663967[64] = 0.0;
   out_4993685610586663967[65] = 0.0;
   out_4993685610586663967[66] = 0.0;
   out_4993685610586663967[67] = 0.0;
   out_4993685610586663967[68] = 0.0;
   out_4993685610586663967[69] = 0.0;
   out_4993685610586663967[70] = 1.0;
   out_4993685610586663967[71] = 0.0;
   out_4993685610586663967[72] = 0.0;
   out_4993685610586663967[73] = 0.0;
   out_4993685610586663967[74] = 0.0;
   out_4993685610586663967[75] = 0.0;
   out_4993685610586663967[76] = 0.0;
   out_4993685610586663967[77] = 0.0;
   out_4993685610586663967[78] = 0.0;
   out_4993685610586663967[79] = 0.0;
   out_4993685610586663967[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_8982882565322377632) {
   out_8982882565322377632[0] = state[0];
   out_8982882565322377632[1] = state[1];
   out_8982882565322377632[2] = state[2];
   out_8982882565322377632[3] = state[3];
   out_8982882565322377632[4] = state[4];
   out_8982882565322377632[5] = dt*((-state[4] + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*state[4]))*state[6] - 9.8000000000000007*state[8] + stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(mass*state[1]) + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/(mass*state[4])) + state[5];
   out_8982882565322377632[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_8982882565322377632[7] = state[7];
   out_8982882565322377632[8] = state[8];
}
void F_fun(double *state, double dt, double *out_4748477287244053725) {
   out_4748477287244053725[0] = 1;
   out_4748477287244053725[1] = 0;
   out_4748477287244053725[2] = 0;
   out_4748477287244053725[3] = 0;
   out_4748477287244053725[4] = 0;
   out_4748477287244053725[5] = 0;
   out_4748477287244053725[6] = 0;
   out_4748477287244053725[7] = 0;
   out_4748477287244053725[8] = 0;
   out_4748477287244053725[9] = 0;
   out_4748477287244053725[10] = 1;
   out_4748477287244053725[11] = 0;
   out_4748477287244053725[12] = 0;
   out_4748477287244053725[13] = 0;
   out_4748477287244053725[14] = 0;
   out_4748477287244053725[15] = 0;
   out_4748477287244053725[16] = 0;
   out_4748477287244053725[17] = 0;
   out_4748477287244053725[18] = 0;
   out_4748477287244053725[19] = 0;
   out_4748477287244053725[20] = 1;
   out_4748477287244053725[21] = 0;
   out_4748477287244053725[22] = 0;
   out_4748477287244053725[23] = 0;
   out_4748477287244053725[24] = 0;
   out_4748477287244053725[25] = 0;
   out_4748477287244053725[26] = 0;
   out_4748477287244053725[27] = 0;
   out_4748477287244053725[28] = 0;
   out_4748477287244053725[29] = 0;
   out_4748477287244053725[30] = 1;
   out_4748477287244053725[31] = 0;
   out_4748477287244053725[32] = 0;
   out_4748477287244053725[33] = 0;
   out_4748477287244053725[34] = 0;
   out_4748477287244053725[35] = 0;
   out_4748477287244053725[36] = 0;
   out_4748477287244053725[37] = 0;
   out_4748477287244053725[38] = 0;
   out_4748477287244053725[39] = 0;
   out_4748477287244053725[40] = 1;
   out_4748477287244053725[41] = 0;
   out_4748477287244053725[42] = 0;
   out_4748477287244053725[43] = 0;
   out_4748477287244053725[44] = 0;
   out_4748477287244053725[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/(mass*state[1]) + (-stiffness_front - stiffness_rear)*state[5]/(mass*state[4]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/(mass*state[4]));
   out_4748477287244053725[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(mass*pow(state[1], 2));
   out_4748477287244053725[47] = -dt*stiffness_front*state[0]/(mass*state[1]);
   out_4748477287244053725[48] = -dt*stiffness_front*state[0]/(mass*state[1]);
   out_4748477287244053725[49] = dt*((-1 - (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*pow(state[4], 2)))*state[6] - (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/(mass*pow(state[4], 2)));
   out_4748477287244053725[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/(mass*state[4]) + 1;
   out_4748477287244053725[51] = dt*(-state[4] + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*state[4]));
   out_4748477287244053725[52] = dt*stiffness_front*state[0]/(mass*state[1]);
   out_4748477287244053725[53] = -9.8000000000000007*dt;
   out_4748477287244053725[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_4748477287244053725[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_4748477287244053725[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4748477287244053725[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4748477287244053725[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_4748477287244053725[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_4748477287244053725[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_4748477287244053725[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4748477287244053725[62] = 0;
   out_4748477287244053725[63] = 0;
   out_4748477287244053725[64] = 0;
   out_4748477287244053725[65] = 0;
   out_4748477287244053725[66] = 0;
   out_4748477287244053725[67] = 0;
   out_4748477287244053725[68] = 0;
   out_4748477287244053725[69] = 0;
   out_4748477287244053725[70] = 1;
   out_4748477287244053725[71] = 0;
   out_4748477287244053725[72] = 0;
   out_4748477287244053725[73] = 0;
   out_4748477287244053725[74] = 0;
   out_4748477287244053725[75] = 0;
   out_4748477287244053725[76] = 0;
   out_4748477287244053725[77] = 0;
   out_4748477287244053725[78] = 0;
   out_4748477287244053725[79] = 0;
   out_4748477287244053725[80] = 1;
}
void h_25(double *state, double *unused, double *out_1098514991416862874) {
   out_1098514991416862874[0] = state[6];
}
void H_25(double *state, double *unused, double *out_1470704960597172290) {
   out_1470704960597172290[0] = 0;
   out_1470704960597172290[1] = 0;
   out_1470704960597172290[2] = 0;
   out_1470704960597172290[3] = 0;
   out_1470704960597172290[4] = 0;
   out_1470704960597172290[5] = 0;
   out_1470704960597172290[6] = 1;
   out_1470704960597172290[7] = 0;
   out_1470704960597172290[8] = 0;
}
void h_24(double *state, double *unused, double *out_7272360124903645870) {
   out_7272360124903645870[0] = state[4];
   out_7272360124903645870[1] = state[5];
}
void H_24(double *state, double *unused, double *out_2087220638205150846) {
   out_2087220638205150846[0] = 0;
   out_2087220638205150846[1] = 0;
   out_2087220638205150846[2] = 0;
   out_2087220638205150846[3] = 0;
   out_2087220638205150846[4] = 1;
   out_2087220638205150846[5] = 0;
   out_2087220638205150846[6] = 0;
   out_2087220638205150846[7] = 0;
   out_2087220638205150846[8] = 0;
   out_2087220638205150846[9] = 0;
   out_2087220638205150846[10] = 0;
   out_2087220638205150846[11] = 0;
   out_2087220638205150846[12] = 0;
   out_2087220638205150846[13] = 0;
   out_2087220638205150846[14] = 1;
   out_2087220638205150846[15] = 0;
   out_2087220638205150846[16] = 0;
   out_2087220638205150846[17] = 0;
}
void h_30(double *state, double *unused, double *out_941328323065733729) {
   out_941328323065733729[0] = state[4];
}
void H_30(double *state, double *unused, double *out_5998401290724780488) {
   out_5998401290724780488[0] = 0;
   out_5998401290724780488[1] = 0;
   out_5998401290724780488[2] = 0;
   out_5998401290724780488[3] = 0;
   out_5998401290724780488[4] = 1;
   out_5998401290724780488[5] = 0;
   out_5998401290724780488[6] = 0;
   out_5998401290724780488[7] = 0;
   out_5998401290724780488[8] = 0;
}
void h_26(double *state, double *unused, double *out_8376471757494434542) {
   out_8376471757494434542[0] = state[7];
}
void H_26(double *state, double *unused, double *out_5212208279471228514) {
   out_5212208279471228514[0] = 0;
   out_5212208279471228514[1] = 0;
   out_5212208279471228514[2] = 0;
   out_5212208279471228514[3] = 0;
   out_5212208279471228514[4] = 0;
   out_5212208279471228514[5] = 0;
   out_5212208279471228514[6] = 0;
   out_5212208279471228514[7] = 1;
   out_5212208279471228514[8] = 0;
}
void h_27(double *state, double *unused, double *out_155005138515200439) {
   out_155005138515200439[0] = state[3];
}
void H_27(double *state, double *unused, double *out_3774807219540837271) {
   out_3774807219540837271[0] = 0;
   out_3774807219540837271[1] = 0;
   out_3774807219540837271[2] = 0;
   out_3774807219540837271[3] = 1;
   out_3774807219540837271[4] = 0;
   out_3774807219540837271[5] = 0;
   out_3774807219540837271[6] = 0;
   out_3774807219540837271[7] = 0;
   out_3774807219540837271[8] = 0;
}
void h_29(double *state, double *unused, double *out_1663076997742963922) {
   out_1663076997742963922[0] = state[1];
}
void H_29(double *state, double *unused, double *out_5488169946410388304) {
   out_5488169946410388304[0] = 0;
   out_5488169946410388304[1] = 1;
   out_5488169946410388304[2] = 0;
   out_5488169946410388304[3] = 0;
   out_5488169946410388304[4] = 0;
   out_5488169946410388304[5] = 0;
   out_5488169946410388304[6] = 0;
   out_5488169946410388304[7] = 0;
   out_5488169946410388304[8] = 0;
}
void h_28(double *state, double *unused, double *out_2881780912929132246) {
   out_2881780912929132246[0] = state[0];
}
void H_28(double *state, double *unused, double *out_7876175110229632738) {
   out_7876175110229632738[0] = 1;
   out_7876175110229632738[1] = 0;
   out_7876175110229632738[2] = 0;
   out_7876175110229632738[3] = 0;
   out_7876175110229632738[4] = 0;
   out_7876175110229632738[5] = 0;
   out_7876175110229632738[6] = 0;
   out_7876175110229632738[7] = 0;
   out_7876175110229632738[8] = 0;
}
void h_31(double *state, double *unused, double *out_7869350217767213810) {
   out_7869350217767213810[0] = state[8];
}
void H_31(double *state, double *unused, double *out_1440058998720211862) {
   out_1440058998720211862[0] = 0;
   out_1440058998720211862[1] = 0;
   out_1440058998720211862[2] = 0;
   out_1440058998720211862[3] = 0;
   out_1440058998720211862[4] = 0;
   out_1440058998720211862[5] = 0;
   out_1440058998720211862[6] = 0;
   out_1440058998720211862[7] = 0;
   out_1440058998720211862[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_2557322849803547986) {
  err_fun(nom_x, delta_x, out_2557322849803547986);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5765229719436172910) {
  inv_err_fun(nom_x, true_x, out_5765229719436172910);
}
void car_H_mod_fun(double *state, double *out_4993685610586663967) {
  H_mod_fun(state, out_4993685610586663967);
}
void car_f_fun(double *state, double dt, double *out_8982882565322377632) {
  f_fun(state,  dt, out_8982882565322377632);
}
void car_F_fun(double *state, double dt, double *out_4748477287244053725) {
  F_fun(state,  dt, out_4748477287244053725);
}
void car_h_25(double *state, double *unused, double *out_1098514991416862874) {
  h_25(state, unused, out_1098514991416862874);
}
void car_H_25(double *state, double *unused, double *out_1470704960597172290) {
  H_25(state, unused, out_1470704960597172290);
}
void car_h_24(double *state, double *unused, double *out_7272360124903645870) {
  h_24(state, unused, out_7272360124903645870);
}
void car_H_24(double *state, double *unused, double *out_2087220638205150846) {
  H_24(state, unused, out_2087220638205150846);
}
void car_h_30(double *state, double *unused, double *out_941328323065733729) {
  h_30(state, unused, out_941328323065733729);
}
void car_H_30(double *state, double *unused, double *out_5998401290724780488) {
  H_30(state, unused, out_5998401290724780488);
}
void car_h_26(double *state, double *unused, double *out_8376471757494434542) {
  h_26(state, unused, out_8376471757494434542);
}
void car_H_26(double *state, double *unused, double *out_5212208279471228514) {
  H_26(state, unused, out_5212208279471228514);
}
void car_h_27(double *state, double *unused, double *out_155005138515200439) {
  h_27(state, unused, out_155005138515200439);
}
void car_H_27(double *state, double *unused, double *out_3774807219540837271) {
  H_27(state, unused, out_3774807219540837271);
}
void car_h_29(double *state, double *unused, double *out_1663076997742963922) {
  h_29(state, unused, out_1663076997742963922);
}
void car_H_29(double *state, double *unused, double *out_5488169946410388304) {
  H_29(state, unused, out_5488169946410388304);
}
void car_h_28(double *state, double *unused, double *out_2881780912929132246) {
  h_28(state, unused, out_2881780912929132246);
}
void car_H_28(double *state, double *unused, double *out_7876175110229632738) {
  H_28(state, unused, out_7876175110229632738);
}
void car_h_31(double *state, double *unused, double *out_7869350217767213810) {
  h_31(state, unused, out_7869350217767213810);
}
void car_H_31(double *state, double *unused, double *out_1440058998720211862) {
  H_31(state, unused, out_1440058998720211862);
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
