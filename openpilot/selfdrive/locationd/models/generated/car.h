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
void car_err_fun(double *nom_x, double *delta_x, double *out_136998336922599670);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5454664814738615682);
void car_H_mod_fun(double *state, double *out_6276394203625417349);
void car_f_fun(double *state, double dt, double *out_5354944200154864625);
void car_F_fun(double *state, double dt, double *out_6892703909372596228);
void car_h_25(double *state, double *unused, double *out_843310239422860554);
void car_H_25(double *state, double *unused, double *out_1372702378440752509);
void car_h_24(double *state, double *unused, double *out_3179533840147891662);
void car_H_24(double *state, double *unused, double *out_3057972077386851293);
void car_h_30(double *state, double *unused, double *out_4480759767676882904);
void car_H_30(double *state, double *unused, double *out_1145630580066496118);
void car_h_26(double *state, double *unused, double *out_4237077152191809422);
void car_H_26(double *state, double *unused, double *out_5114205697314808733);
void car_h_27(double *state, double *unused, double *out_324433561653281183);
void car_H_27(double *state, double *unused, double *out_1029132731733928793);
void car_h_29(double *state, double *unused, double *out_8964311038371823067);
void car_H_29(double *state, double *unused, double *out_1655861924380888302);
void car_h_28(double *state, double *unused, double *out_3136985664923134566);
void car_H_28(double *state, double *unused, double *out_3426537092688642272);
void car_h_31(double *state, double *unused, double *out_1444728397036224108);
void car_H_31(double *state, double *unused, double *out_5740413799548160209);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}