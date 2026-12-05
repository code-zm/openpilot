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
void car_err_fun(double *nom_x, double *delta_x, double *out_309704936086577935);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4292482297454273017);
void car_H_mod_fun(double *state, double *out_6034673185062838320);
void car_f_fun(double *state, double dt, double *out_4966937275506465127);
void car_F_fun(double *state, double dt, double *out_8694488478091872569);
void car_h_25(double *state, double *unused, double *out_4340253087553318907);
void car_H_25(double *state, double *unused, double *out_2511624546417473172);
void car_h_24(double *state, double *unused, double *out_8452721477383105111);
void car_H_24(double *state, double *unused, double *out_6069550145219796308);
void car_h_30(double *state, double *unused, double *out_1392527097197833946);
void car_H_30(double *state, double *unused, double *out_9018429185800461689);
void car_h_26(double *state, double *unused, double *out_2374611190533132058);
void car_H_26(double *state, double *unused, double *out_1229878772456583052);
void car_h_27(double *state, double *unused, double *out_6197720426527998033);
void car_H_27(double *state, double *unused, double *out_7253551576108665016);
void car_h_29(double *state, double *unused, double *out_6958628281258343811);
void car_H_29(double *state, double *unused, double *out_8508197841486069505);
void car_h_28(double *state, double *unused, double *out_8320548991899314027);
void car_H_28(double *state, double *unused, double *out_4856147215153951537);
void car_h_31(double *state, double *unused, double *out_6972156317236202049);
void car_H_31(double *state, double *unused, double *out_2542270508294433600);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}