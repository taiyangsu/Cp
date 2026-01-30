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
void err_fun(double *nom_x, double *delta_x, double *out_8226165263731686334) {
   out_8226165263731686334[0] = delta_x[0] + nom_x[0];
   out_8226165263731686334[1] = delta_x[1] + nom_x[1];
   out_8226165263731686334[2] = delta_x[2] + nom_x[2];
   out_8226165263731686334[3] = delta_x[3] + nom_x[3];
   out_8226165263731686334[4] = delta_x[4] + nom_x[4];
   out_8226165263731686334[5] = delta_x[5] + nom_x[5];
   out_8226165263731686334[6] = delta_x[6] + nom_x[6];
   out_8226165263731686334[7] = delta_x[7] + nom_x[7];
   out_8226165263731686334[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3487224045870959625) {
   out_3487224045870959625[0] = -nom_x[0] + true_x[0];
   out_3487224045870959625[1] = -nom_x[1] + true_x[1];
   out_3487224045870959625[2] = -nom_x[2] + true_x[2];
   out_3487224045870959625[3] = -nom_x[3] + true_x[3];
   out_3487224045870959625[4] = -nom_x[4] + true_x[4];
   out_3487224045870959625[5] = -nom_x[5] + true_x[5];
   out_3487224045870959625[6] = -nom_x[6] + true_x[6];
   out_3487224045870959625[7] = -nom_x[7] + true_x[7];
   out_3487224045870959625[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_7467464194575386872) {
   out_7467464194575386872[0] = 1.0;
   out_7467464194575386872[1] = 0.0;
   out_7467464194575386872[2] = 0.0;
   out_7467464194575386872[3] = 0.0;
   out_7467464194575386872[4] = 0.0;
   out_7467464194575386872[5] = 0.0;
   out_7467464194575386872[6] = 0.0;
   out_7467464194575386872[7] = 0.0;
   out_7467464194575386872[8] = 0.0;
   out_7467464194575386872[9] = 0.0;
   out_7467464194575386872[10] = 1.0;
   out_7467464194575386872[11] = 0.0;
   out_7467464194575386872[12] = 0.0;
   out_7467464194575386872[13] = 0.0;
   out_7467464194575386872[14] = 0.0;
   out_7467464194575386872[15] = 0.0;
   out_7467464194575386872[16] = 0.0;
   out_7467464194575386872[17] = 0.0;
   out_7467464194575386872[18] = 0.0;
   out_7467464194575386872[19] = 0.0;
   out_7467464194575386872[20] = 1.0;
   out_7467464194575386872[21] = 0.0;
   out_7467464194575386872[22] = 0.0;
   out_7467464194575386872[23] = 0.0;
   out_7467464194575386872[24] = 0.0;
   out_7467464194575386872[25] = 0.0;
   out_7467464194575386872[26] = 0.0;
   out_7467464194575386872[27] = 0.0;
   out_7467464194575386872[28] = 0.0;
   out_7467464194575386872[29] = 0.0;
   out_7467464194575386872[30] = 1.0;
   out_7467464194575386872[31] = 0.0;
   out_7467464194575386872[32] = 0.0;
   out_7467464194575386872[33] = 0.0;
   out_7467464194575386872[34] = 0.0;
   out_7467464194575386872[35] = 0.0;
   out_7467464194575386872[36] = 0.0;
   out_7467464194575386872[37] = 0.0;
   out_7467464194575386872[38] = 0.0;
   out_7467464194575386872[39] = 0.0;
   out_7467464194575386872[40] = 1.0;
   out_7467464194575386872[41] = 0.0;
   out_7467464194575386872[42] = 0.0;
   out_7467464194575386872[43] = 0.0;
   out_7467464194575386872[44] = 0.0;
   out_7467464194575386872[45] = 0.0;
   out_7467464194575386872[46] = 0.0;
   out_7467464194575386872[47] = 0.0;
   out_7467464194575386872[48] = 0.0;
   out_7467464194575386872[49] = 0.0;
   out_7467464194575386872[50] = 1.0;
   out_7467464194575386872[51] = 0.0;
   out_7467464194575386872[52] = 0.0;
   out_7467464194575386872[53] = 0.0;
   out_7467464194575386872[54] = 0.0;
   out_7467464194575386872[55] = 0.0;
   out_7467464194575386872[56] = 0.0;
   out_7467464194575386872[57] = 0.0;
   out_7467464194575386872[58] = 0.0;
   out_7467464194575386872[59] = 0.0;
   out_7467464194575386872[60] = 1.0;
   out_7467464194575386872[61] = 0.0;
   out_7467464194575386872[62] = 0.0;
   out_7467464194575386872[63] = 0.0;
   out_7467464194575386872[64] = 0.0;
   out_7467464194575386872[65] = 0.0;
   out_7467464194575386872[66] = 0.0;
   out_7467464194575386872[67] = 0.0;
   out_7467464194575386872[68] = 0.0;
   out_7467464194575386872[69] = 0.0;
   out_7467464194575386872[70] = 1.0;
   out_7467464194575386872[71] = 0.0;
   out_7467464194575386872[72] = 0.0;
   out_7467464194575386872[73] = 0.0;
   out_7467464194575386872[74] = 0.0;
   out_7467464194575386872[75] = 0.0;
   out_7467464194575386872[76] = 0.0;
   out_7467464194575386872[77] = 0.0;
   out_7467464194575386872[78] = 0.0;
   out_7467464194575386872[79] = 0.0;
   out_7467464194575386872[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_3526046823303050729) {
   out_3526046823303050729[0] = state[0];
   out_3526046823303050729[1] = state[1];
   out_3526046823303050729[2] = state[2];
   out_3526046823303050729[3] = state[3];
   out_3526046823303050729[4] = state[4];
   out_3526046823303050729[5] = dt*((-state[4] + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*state[4]))*state[6] - 9.8000000000000007*state[8] + stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(mass*state[1]) + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/(mass*state[4])) + state[5];
   out_3526046823303050729[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_3526046823303050729[7] = state[7];
   out_3526046823303050729[8] = state[8];
}
void F_fun(double *state, double dt, double *out_6573467796290114459) {
   out_6573467796290114459[0] = 1;
   out_6573467796290114459[1] = 0;
   out_6573467796290114459[2] = 0;
   out_6573467796290114459[3] = 0;
   out_6573467796290114459[4] = 0;
   out_6573467796290114459[5] = 0;
   out_6573467796290114459[6] = 0;
   out_6573467796290114459[7] = 0;
   out_6573467796290114459[8] = 0;
   out_6573467796290114459[9] = 0;
   out_6573467796290114459[10] = 1;
   out_6573467796290114459[11] = 0;
   out_6573467796290114459[12] = 0;
   out_6573467796290114459[13] = 0;
   out_6573467796290114459[14] = 0;
   out_6573467796290114459[15] = 0;
   out_6573467796290114459[16] = 0;
   out_6573467796290114459[17] = 0;
   out_6573467796290114459[18] = 0;
   out_6573467796290114459[19] = 0;
   out_6573467796290114459[20] = 1;
   out_6573467796290114459[21] = 0;
   out_6573467796290114459[22] = 0;
   out_6573467796290114459[23] = 0;
   out_6573467796290114459[24] = 0;
   out_6573467796290114459[25] = 0;
   out_6573467796290114459[26] = 0;
   out_6573467796290114459[27] = 0;
   out_6573467796290114459[28] = 0;
   out_6573467796290114459[29] = 0;
   out_6573467796290114459[30] = 1;
   out_6573467796290114459[31] = 0;
   out_6573467796290114459[32] = 0;
   out_6573467796290114459[33] = 0;
   out_6573467796290114459[34] = 0;
   out_6573467796290114459[35] = 0;
   out_6573467796290114459[36] = 0;
   out_6573467796290114459[37] = 0;
   out_6573467796290114459[38] = 0;
   out_6573467796290114459[39] = 0;
   out_6573467796290114459[40] = 1;
   out_6573467796290114459[41] = 0;
   out_6573467796290114459[42] = 0;
   out_6573467796290114459[43] = 0;
   out_6573467796290114459[44] = 0;
   out_6573467796290114459[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/(mass*state[1]) + (-stiffness_front - stiffness_rear)*state[5]/(mass*state[4]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/(mass*state[4]));
   out_6573467796290114459[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(mass*pow(state[1], 2));
   out_6573467796290114459[47] = -dt*stiffness_front*state[0]/(mass*state[1]);
   out_6573467796290114459[48] = -dt*stiffness_front*state[0]/(mass*state[1]);
   out_6573467796290114459[49] = dt*((-1 - (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*pow(state[4], 2)))*state[6] - (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/(mass*pow(state[4], 2)));
   out_6573467796290114459[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/(mass*state[4]) + 1;
   out_6573467796290114459[51] = dt*(-state[4] + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*state[4]));
   out_6573467796290114459[52] = dt*stiffness_front*state[0]/(mass*state[1]);
   out_6573467796290114459[53] = -9.8000000000000007*dt;
   out_6573467796290114459[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_6573467796290114459[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_6573467796290114459[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6573467796290114459[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6573467796290114459[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_6573467796290114459[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_6573467796290114459[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_6573467796290114459[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6573467796290114459[62] = 0;
   out_6573467796290114459[63] = 0;
   out_6573467796290114459[64] = 0;
   out_6573467796290114459[65] = 0;
   out_6573467796290114459[66] = 0;
   out_6573467796290114459[67] = 0;
   out_6573467796290114459[68] = 0;
   out_6573467796290114459[69] = 0;
   out_6573467796290114459[70] = 1;
   out_6573467796290114459[71] = 0;
   out_6573467796290114459[72] = 0;
   out_6573467796290114459[73] = 0;
   out_6573467796290114459[74] = 0;
   out_6573467796290114459[75] = 0;
   out_6573467796290114459[76] = 0;
   out_6573467796290114459[77] = 0;
   out_6573467796290114459[78] = 0;
   out_6573467796290114459[79] = 0;
   out_6573467796290114459[80] = 1;
}
void h_25(double *state, double *unused, double *out_1161016589350122501) {
   out_1161016589350122501[0] = state[6];
}
void H_25(double *state, double *unused, double *out_970441234685356921) {
   out_970441234685356921[0] = 0;
   out_970441234685356921[1] = 0;
   out_970441234685356921[2] = 0;
   out_970441234685356921[3] = 0;
   out_970441234685356921[4] = 0;
   out_970441234685356921[5] = 0;
   out_970441234685356921[6] = 1;
   out_970441234685356921[7] = 0;
   out_970441234685356921[8] = 0;
}
void h_24(double *state, double *unused, double *out_4963697257849991129) {
   out_4963697257849991129[0] = state[4];
   out_4963697257849991129[1] = state[5];
}
void H_24(double *state, double *unused, double *out_499983752642018197) {
   out_499983752642018197[0] = 0;
   out_499983752642018197[1] = 0;
   out_499983752642018197[2] = 0;
   out_499983752642018197[3] = 0;
   out_499983752642018197[4] = 1;
   out_499983752642018197[5] = 0;
   out_499983752642018197[6] = 0;
   out_499983752642018197[7] = 0;
   out_499983752642018197[8] = 0;
   out_499983752642018197[9] = 0;
   out_499983752642018197[10] = 0;
   out_499983752642018197[11] = 0;
   out_499983752642018197[12] = 0;
   out_499983752642018197[13] = 0;
   out_499983752642018197[14] = 1;
   out_499983752642018197[15] = 0;
   out_499983752642018197[16] = 0;
   out_499983752642018197[17] = 0;
}
void h_30(double *state, double *unused, double *out_1643841984651495341) {
   out_1643841984651495341[0] = state[4];
}
void H_30(double *state, double *unused, double *out_3557255095442251277) {
   out_3557255095442251277[0] = 0;
   out_3557255095442251277[1] = 0;
   out_3557255095442251277[2] = 0;
   out_3557255095442251277[3] = 0;
   out_3557255095442251277[4] = 1;
   out_3557255095442251277[5] = 0;
   out_3557255095442251277[6] = 0;
   out_3557255095442251277[7] = 0;
   out_3557255095442251277[8] = 0;
}
void h_26(double *state, double *unused, double *out_8438973355427694169) {
   out_8438973355427694169[0] = state[7];
}
void H_26(double *state, double *unused, double *out_2771062084188699303) {
   out_2771062084188699303[0] = 0;
   out_2771062084188699303[1] = 0;
   out_2771062084188699303[2] = 0;
   out_2771062084188699303[3] = 0;
   out_2771062084188699303[4] = 0;
   out_2771062084188699303[5] = 0;
   out_2771062084188699303[6] = 0;
   out_2771062084188699303[7] = 1;
   out_2771062084188699303[8] = 0;
}
void h_27(double *state, double *unused, double *out_7820952582656718264) {
   out_7820952582656718264[0] = state[3];
}
void H_27(double *state, double *unused, double *out_1333661024258308060) {
   out_1333661024258308060[0] = 0;
   out_1333661024258308060[1] = 0;
   out_1333661024258308060[2] = 0;
   out_1333661024258308060[3] = 1;
   out_1333661024258308060[4] = 0;
   out_1333661024258308060[5] = 0;
   out_1333661024258308060[6] = 0;
   out_1333661024258308060[7] = 0;
   out_1333661024258308060[8] = 0;
}
void h_29(double *state, double *unused, double *out_8422370740270081818) {
   out_8422370740270081818[0] = state[1];
}
void H_29(double *state, double *unused, double *out_3047023751127859093) {
   out_3047023751127859093[0] = 0;
   out_3047023751127859093[1] = 1;
   out_3047023751127859093[2] = 0;
   out_3047023751127859093[3] = 0;
   out_3047023751127859093[4] = 0;
   out_3047023751127859093[5] = 0;
   out_3047023751127859093[6] = 0;
   out_3047023751127859093[7] = 0;
   out_3047023751127859093[8] = 0;
}
void h_28(double *state, double *unused, double *out_2819279314995872619) {
   out_2819279314995872619[0] = state[0];
}
void H_28(double *state, double *unused, double *out_8129422768197389667) {
   out_8129422768197389667[0] = 1;
   out_8129422768197389667[1] = 0;
   out_8129422768197389667[2] = 0;
   out_8129422768197389667[3] = 0;
   out_8129422768197389667[4] = 0;
   out_8129422768197389667[5] = 0;
   out_8129422768197389667[6] = 0;
   out_8129422768197389667[7] = 0;
   out_8129422768197389667[8] = 0;
}
void h_31(double *state, double *unused, double *out_6198137396123001431) {
   out_6198137396123001431[0] = state[8];
}
void H_31(double *state, double *unused, double *out_1001087196562317349) {
   out_1001087196562317349[0] = 0;
   out_1001087196562317349[1] = 0;
   out_1001087196562317349[2] = 0;
   out_1001087196562317349[3] = 0;
   out_1001087196562317349[4] = 0;
   out_1001087196562317349[5] = 0;
   out_1001087196562317349[6] = 0;
   out_1001087196562317349[7] = 0;
   out_1001087196562317349[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_8226165263731686334) {
  err_fun(nom_x, delta_x, out_8226165263731686334);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3487224045870959625) {
  inv_err_fun(nom_x, true_x, out_3487224045870959625);
}
void car_H_mod_fun(double *state, double *out_7467464194575386872) {
  H_mod_fun(state, out_7467464194575386872);
}
void car_f_fun(double *state, double dt, double *out_3526046823303050729) {
  f_fun(state,  dt, out_3526046823303050729);
}
void car_F_fun(double *state, double dt, double *out_6573467796290114459) {
  F_fun(state,  dt, out_6573467796290114459);
}
void car_h_25(double *state, double *unused, double *out_1161016589350122501) {
  h_25(state, unused, out_1161016589350122501);
}
void car_H_25(double *state, double *unused, double *out_970441234685356921) {
  H_25(state, unused, out_970441234685356921);
}
void car_h_24(double *state, double *unused, double *out_4963697257849991129) {
  h_24(state, unused, out_4963697257849991129);
}
void car_H_24(double *state, double *unused, double *out_499983752642018197) {
  H_24(state, unused, out_499983752642018197);
}
void car_h_30(double *state, double *unused, double *out_1643841984651495341) {
  h_30(state, unused, out_1643841984651495341);
}
void car_H_30(double *state, double *unused, double *out_3557255095442251277) {
  H_30(state, unused, out_3557255095442251277);
}
void car_h_26(double *state, double *unused, double *out_8438973355427694169) {
  h_26(state, unused, out_8438973355427694169);
}
void car_H_26(double *state, double *unused, double *out_2771062084188699303) {
  H_26(state, unused, out_2771062084188699303);
}
void car_h_27(double *state, double *unused, double *out_7820952582656718264) {
  h_27(state, unused, out_7820952582656718264);
}
void car_H_27(double *state, double *unused, double *out_1333661024258308060) {
  H_27(state, unused, out_1333661024258308060);
}
void car_h_29(double *state, double *unused, double *out_8422370740270081818) {
  h_29(state, unused, out_8422370740270081818);
}
void car_H_29(double *state, double *unused, double *out_3047023751127859093) {
  H_29(state, unused, out_3047023751127859093);
}
void car_h_28(double *state, double *unused, double *out_2819279314995872619) {
  h_28(state, unused, out_2819279314995872619);
}
void car_H_28(double *state, double *unused, double *out_8129422768197389667) {
  H_28(state, unused, out_8129422768197389667);
}
void car_h_31(double *state, double *unused, double *out_6198137396123001431) {
  h_31(state, unused, out_6198137396123001431);
}
void car_H_31(double *state, double *unused, double *out_1001087196562317349) {
  H_31(state, unused, out_1001087196562317349);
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
