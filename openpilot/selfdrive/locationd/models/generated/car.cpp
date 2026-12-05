#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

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
void err_fun(double *nom_x, double *delta_x, double *out_309704936086577935) {
   out_309704936086577935[0] = delta_x[0] + nom_x[0];
   out_309704936086577935[1] = delta_x[1] + nom_x[1];
   out_309704936086577935[2] = delta_x[2] + nom_x[2];
   out_309704936086577935[3] = delta_x[3] + nom_x[3];
   out_309704936086577935[4] = delta_x[4] + nom_x[4];
   out_309704936086577935[5] = delta_x[5] + nom_x[5];
   out_309704936086577935[6] = delta_x[6] + nom_x[6];
   out_309704936086577935[7] = delta_x[7] + nom_x[7];
   out_309704936086577935[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4292482297454273017) {
   out_4292482297454273017[0] = -nom_x[0] + true_x[0];
   out_4292482297454273017[1] = -nom_x[1] + true_x[1];
   out_4292482297454273017[2] = -nom_x[2] + true_x[2];
   out_4292482297454273017[3] = -nom_x[3] + true_x[3];
   out_4292482297454273017[4] = -nom_x[4] + true_x[4];
   out_4292482297454273017[5] = -nom_x[5] + true_x[5];
   out_4292482297454273017[6] = -nom_x[6] + true_x[6];
   out_4292482297454273017[7] = -nom_x[7] + true_x[7];
   out_4292482297454273017[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_6034673185062838320) {
   out_6034673185062838320[0] = 1.0;
   out_6034673185062838320[1] = 0.0;
   out_6034673185062838320[2] = 0.0;
   out_6034673185062838320[3] = 0.0;
   out_6034673185062838320[4] = 0.0;
   out_6034673185062838320[5] = 0.0;
   out_6034673185062838320[6] = 0.0;
   out_6034673185062838320[7] = 0.0;
   out_6034673185062838320[8] = 0.0;
   out_6034673185062838320[9] = 0.0;
   out_6034673185062838320[10] = 1.0;
   out_6034673185062838320[11] = 0.0;
   out_6034673185062838320[12] = 0.0;
   out_6034673185062838320[13] = 0.0;
   out_6034673185062838320[14] = 0.0;
   out_6034673185062838320[15] = 0.0;
   out_6034673185062838320[16] = 0.0;
   out_6034673185062838320[17] = 0.0;
   out_6034673185062838320[18] = 0.0;
   out_6034673185062838320[19] = 0.0;
   out_6034673185062838320[20] = 1.0;
   out_6034673185062838320[21] = 0.0;
   out_6034673185062838320[22] = 0.0;
   out_6034673185062838320[23] = 0.0;
   out_6034673185062838320[24] = 0.0;
   out_6034673185062838320[25] = 0.0;
   out_6034673185062838320[26] = 0.0;
   out_6034673185062838320[27] = 0.0;
   out_6034673185062838320[28] = 0.0;
   out_6034673185062838320[29] = 0.0;
   out_6034673185062838320[30] = 1.0;
   out_6034673185062838320[31] = 0.0;
   out_6034673185062838320[32] = 0.0;
   out_6034673185062838320[33] = 0.0;
   out_6034673185062838320[34] = 0.0;
   out_6034673185062838320[35] = 0.0;
   out_6034673185062838320[36] = 0.0;
   out_6034673185062838320[37] = 0.0;
   out_6034673185062838320[38] = 0.0;
   out_6034673185062838320[39] = 0.0;
   out_6034673185062838320[40] = 1.0;
   out_6034673185062838320[41] = 0.0;
   out_6034673185062838320[42] = 0.0;
   out_6034673185062838320[43] = 0.0;
   out_6034673185062838320[44] = 0.0;
   out_6034673185062838320[45] = 0.0;
   out_6034673185062838320[46] = 0.0;
   out_6034673185062838320[47] = 0.0;
   out_6034673185062838320[48] = 0.0;
   out_6034673185062838320[49] = 0.0;
   out_6034673185062838320[50] = 1.0;
   out_6034673185062838320[51] = 0.0;
   out_6034673185062838320[52] = 0.0;
   out_6034673185062838320[53] = 0.0;
   out_6034673185062838320[54] = 0.0;
   out_6034673185062838320[55] = 0.0;
   out_6034673185062838320[56] = 0.0;
   out_6034673185062838320[57] = 0.0;
   out_6034673185062838320[58] = 0.0;
   out_6034673185062838320[59] = 0.0;
   out_6034673185062838320[60] = 1.0;
   out_6034673185062838320[61] = 0.0;
   out_6034673185062838320[62] = 0.0;
   out_6034673185062838320[63] = 0.0;
   out_6034673185062838320[64] = 0.0;
   out_6034673185062838320[65] = 0.0;
   out_6034673185062838320[66] = 0.0;
   out_6034673185062838320[67] = 0.0;
   out_6034673185062838320[68] = 0.0;
   out_6034673185062838320[69] = 0.0;
   out_6034673185062838320[70] = 1.0;
   out_6034673185062838320[71] = 0.0;
   out_6034673185062838320[72] = 0.0;
   out_6034673185062838320[73] = 0.0;
   out_6034673185062838320[74] = 0.0;
   out_6034673185062838320[75] = 0.0;
   out_6034673185062838320[76] = 0.0;
   out_6034673185062838320[77] = 0.0;
   out_6034673185062838320[78] = 0.0;
   out_6034673185062838320[79] = 0.0;
   out_6034673185062838320[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_4966937275506465127) {
   out_4966937275506465127[0] = state[0];
   out_4966937275506465127[1] = state[1];
   out_4966937275506465127[2] = state[2];
   out_4966937275506465127[3] = state[3];
   out_4966937275506465127[4] = state[4];
   out_4966937275506465127[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_4966937275506465127[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_4966937275506465127[7] = state[7];
   out_4966937275506465127[8] = state[8];
}
void F_fun(double *state, double dt, double *out_8694488478091872569) {
   out_8694488478091872569[0] = 1;
   out_8694488478091872569[1] = 0;
   out_8694488478091872569[2] = 0;
   out_8694488478091872569[3] = 0;
   out_8694488478091872569[4] = 0;
   out_8694488478091872569[5] = 0;
   out_8694488478091872569[6] = 0;
   out_8694488478091872569[7] = 0;
   out_8694488478091872569[8] = 0;
   out_8694488478091872569[9] = 0;
   out_8694488478091872569[10] = 1;
   out_8694488478091872569[11] = 0;
   out_8694488478091872569[12] = 0;
   out_8694488478091872569[13] = 0;
   out_8694488478091872569[14] = 0;
   out_8694488478091872569[15] = 0;
   out_8694488478091872569[16] = 0;
   out_8694488478091872569[17] = 0;
   out_8694488478091872569[18] = 0;
   out_8694488478091872569[19] = 0;
   out_8694488478091872569[20] = 1;
   out_8694488478091872569[21] = 0;
   out_8694488478091872569[22] = 0;
   out_8694488478091872569[23] = 0;
   out_8694488478091872569[24] = 0;
   out_8694488478091872569[25] = 0;
   out_8694488478091872569[26] = 0;
   out_8694488478091872569[27] = 0;
   out_8694488478091872569[28] = 0;
   out_8694488478091872569[29] = 0;
   out_8694488478091872569[30] = 1;
   out_8694488478091872569[31] = 0;
   out_8694488478091872569[32] = 0;
   out_8694488478091872569[33] = 0;
   out_8694488478091872569[34] = 0;
   out_8694488478091872569[35] = 0;
   out_8694488478091872569[36] = 0;
   out_8694488478091872569[37] = 0;
   out_8694488478091872569[38] = 0;
   out_8694488478091872569[39] = 0;
   out_8694488478091872569[40] = 1;
   out_8694488478091872569[41] = 0;
   out_8694488478091872569[42] = 0;
   out_8694488478091872569[43] = 0;
   out_8694488478091872569[44] = 0;
   out_8694488478091872569[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_8694488478091872569[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_8694488478091872569[47] = -dt*stiffness_front*state[0]/state[1];
   out_8694488478091872569[48] = -dt*stiffness_front*state[0]/state[1];
   out_8694488478091872569[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_8694488478091872569[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_8694488478091872569[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_8694488478091872569[52] = dt*stiffness_front*state[0]/state[1];
   out_8694488478091872569[53] = -9.8100000000000005*dt;
   out_8694488478091872569[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_8694488478091872569[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_8694488478091872569[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8694488478091872569[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8694488478091872569[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_8694488478091872569[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_8694488478091872569[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_8694488478091872569[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8694488478091872569[62] = 0;
   out_8694488478091872569[63] = 0;
   out_8694488478091872569[64] = 0;
   out_8694488478091872569[65] = 0;
   out_8694488478091872569[66] = 0;
   out_8694488478091872569[67] = 0;
   out_8694488478091872569[68] = 0;
   out_8694488478091872569[69] = 0;
   out_8694488478091872569[70] = 1;
   out_8694488478091872569[71] = 0;
   out_8694488478091872569[72] = 0;
   out_8694488478091872569[73] = 0;
   out_8694488478091872569[74] = 0;
   out_8694488478091872569[75] = 0;
   out_8694488478091872569[76] = 0;
   out_8694488478091872569[77] = 0;
   out_8694488478091872569[78] = 0;
   out_8694488478091872569[79] = 0;
   out_8694488478091872569[80] = 1;
}
void h_25(double *state, double *unused, double *out_4340253087553318907) {
   out_4340253087553318907[0] = state[6];
}
void H_25(double *state, double *unused, double *out_2511624546417473172) {
   out_2511624546417473172[0] = 0;
   out_2511624546417473172[1] = 0;
   out_2511624546417473172[2] = 0;
   out_2511624546417473172[3] = 0;
   out_2511624546417473172[4] = 0;
   out_2511624546417473172[5] = 0;
   out_2511624546417473172[6] = 1;
   out_2511624546417473172[7] = 0;
   out_2511624546417473172[8] = 0;
}
void h_24(double *state, double *unused, double *out_8452721477383105111) {
   out_8452721477383105111[0] = state[4];
   out_8452721477383105111[1] = state[5];
}
void H_24(double *state, double *unused, double *out_6069550145219796308) {
   out_6069550145219796308[0] = 0;
   out_6069550145219796308[1] = 0;
   out_6069550145219796308[2] = 0;
   out_6069550145219796308[3] = 0;
   out_6069550145219796308[4] = 1;
   out_6069550145219796308[5] = 0;
   out_6069550145219796308[6] = 0;
   out_6069550145219796308[7] = 0;
   out_6069550145219796308[8] = 0;
   out_6069550145219796308[9] = 0;
   out_6069550145219796308[10] = 0;
   out_6069550145219796308[11] = 0;
   out_6069550145219796308[12] = 0;
   out_6069550145219796308[13] = 0;
   out_6069550145219796308[14] = 1;
   out_6069550145219796308[15] = 0;
   out_6069550145219796308[16] = 0;
   out_6069550145219796308[17] = 0;
}
void h_30(double *state, double *unused, double *out_1392527097197833946) {
   out_1392527097197833946[0] = state[4];
}
void H_30(double *state, double *unused, double *out_9018429185800461689) {
   out_9018429185800461689[0] = 0;
   out_9018429185800461689[1] = 0;
   out_9018429185800461689[2] = 0;
   out_9018429185800461689[3] = 0;
   out_9018429185800461689[4] = 1;
   out_9018429185800461689[5] = 0;
   out_9018429185800461689[6] = 0;
   out_9018429185800461689[7] = 0;
   out_9018429185800461689[8] = 0;
}
void h_26(double *state, double *unused, double *out_2374611190533132058) {
   out_2374611190533132058[0] = state[7];
}
void H_26(double *state, double *unused, double *out_1229878772456583052) {
   out_1229878772456583052[0] = 0;
   out_1229878772456583052[1] = 0;
   out_1229878772456583052[2] = 0;
   out_1229878772456583052[3] = 0;
   out_1229878772456583052[4] = 0;
   out_1229878772456583052[5] = 0;
   out_1229878772456583052[6] = 0;
   out_1229878772456583052[7] = 1;
   out_1229878772456583052[8] = 0;
}
void h_27(double *state, double *unused, double *out_6197720426527998033) {
   out_6197720426527998033[0] = state[3];
}
void H_27(double *state, double *unused, double *out_7253551576108665016) {
   out_7253551576108665016[0] = 0;
   out_7253551576108665016[1] = 0;
   out_7253551576108665016[2] = 0;
   out_7253551576108665016[3] = 1;
   out_7253551576108665016[4] = 0;
   out_7253551576108665016[5] = 0;
   out_7253551576108665016[6] = 0;
   out_7253551576108665016[7] = 0;
   out_7253551576108665016[8] = 0;
}
void h_29(double *state, double *unused, double *out_6958628281258343811) {
   out_6958628281258343811[0] = state[1];
}
void H_29(double *state, double *unused, double *out_8508197841486069505) {
   out_8508197841486069505[0] = 0;
   out_8508197841486069505[1] = 1;
   out_8508197841486069505[2] = 0;
   out_8508197841486069505[3] = 0;
   out_8508197841486069505[4] = 0;
   out_8508197841486069505[5] = 0;
   out_8508197841486069505[6] = 0;
   out_8508197841486069505[7] = 0;
   out_8508197841486069505[8] = 0;
}
void h_28(double *state, double *unused, double *out_8320548991899314027) {
   out_8320548991899314027[0] = state[0];
}
void H_28(double *state, double *unused, double *out_4856147215153951537) {
   out_4856147215153951537[0] = 1;
   out_4856147215153951537[1] = 0;
   out_4856147215153951537[2] = 0;
   out_4856147215153951537[3] = 0;
   out_4856147215153951537[4] = 0;
   out_4856147215153951537[5] = 0;
   out_4856147215153951537[6] = 0;
   out_4856147215153951537[7] = 0;
   out_4856147215153951537[8] = 0;
}
void h_31(double *state, double *unused, double *out_6972156317236202049) {
   out_6972156317236202049[0] = state[8];
}
void H_31(double *state, double *unused, double *out_2542270508294433600) {
   out_2542270508294433600[0] = 0;
   out_2542270508294433600[1] = 0;
   out_2542270508294433600[2] = 0;
   out_2542270508294433600[3] = 0;
   out_2542270508294433600[4] = 0;
   out_2542270508294433600[5] = 0;
   out_2542270508294433600[6] = 0;
   out_2542270508294433600[7] = 0;
   out_2542270508294433600[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_309704936086577935) {
  err_fun(nom_x, delta_x, out_309704936086577935);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4292482297454273017) {
  inv_err_fun(nom_x, true_x, out_4292482297454273017);
}
void car_H_mod_fun(double *state, double *out_6034673185062838320) {
  H_mod_fun(state, out_6034673185062838320);
}
void car_f_fun(double *state, double dt, double *out_4966937275506465127) {
  f_fun(state,  dt, out_4966937275506465127);
}
void car_F_fun(double *state, double dt, double *out_8694488478091872569) {
  F_fun(state,  dt, out_8694488478091872569);
}
void car_h_25(double *state, double *unused, double *out_4340253087553318907) {
  h_25(state, unused, out_4340253087553318907);
}
void car_H_25(double *state, double *unused, double *out_2511624546417473172) {
  H_25(state, unused, out_2511624546417473172);
}
void car_h_24(double *state, double *unused, double *out_8452721477383105111) {
  h_24(state, unused, out_8452721477383105111);
}
void car_H_24(double *state, double *unused, double *out_6069550145219796308) {
  H_24(state, unused, out_6069550145219796308);
}
void car_h_30(double *state, double *unused, double *out_1392527097197833946) {
  h_30(state, unused, out_1392527097197833946);
}
void car_H_30(double *state, double *unused, double *out_9018429185800461689) {
  H_30(state, unused, out_9018429185800461689);
}
void car_h_26(double *state, double *unused, double *out_2374611190533132058) {
  h_26(state, unused, out_2374611190533132058);
}
void car_H_26(double *state, double *unused, double *out_1229878772456583052) {
  H_26(state, unused, out_1229878772456583052);
}
void car_h_27(double *state, double *unused, double *out_6197720426527998033) {
  h_27(state, unused, out_6197720426527998033);
}
void car_H_27(double *state, double *unused, double *out_7253551576108665016) {
  H_27(state, unused, out_7253551576108665016);
}
void car_h_29(double *state, double *unused, double *out_6958628281258343811) {
  h_29(state, unused, out_6958628281258343811);
}
void car_H_29(double *state, double *unused, double *out_8508197841486069505) {
  H_29(state, unused, out_8508197841486069505);
}
void car_h_28(double *state, double *unused, double *out_8320548991899314027) {
  h_28(state, unused, out_8320548991899314027);
}
void car_H_28(double *state, double *unused, double *out_4856147215153951537) {
  H_28(state, unused, out_4856147215153951537);
}
void car_h_31(double *state, double *unused, double *out_6972156317236202049) {
  h_31(state, unused, out_6972156317236202049);
}
void car_H_31(double *state, double *unused, double *out_2542270508294433600) {
  H_31(state, unused, out_2542270508294433600);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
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
