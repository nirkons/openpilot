#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_8994969084898449455);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8027025376643698194);
void pose_H_mod_fun(double *state, double *out_2470149639249143953);
void pose_f_fun(double *state, double dt, double *out_1959706100615295247);
void pose_F_fun(double *state, double dt, double *out_7128558768721331322);
void pose_h_4(double *state, double *unused, double *out_3858602606893791840);
void pose_H_4(double *state, double *unused, double *out_7622668024288224688);
void pose_h_10(double *state, double *unused, double *out_2258224512553455978);
void pose_H_10(double *state, double *unused, double *out_4032706122661027927);
void pose_h_13(double *state, double *unused, double *out_3224524009719958591);
void pose_H_13(double *state, double *unused, double *out_7611802224088994127);
void pose_h_14(double *state, double *unused, double *out_8750640961643718112);
void pose_H_14(double *state, double *unused, double *out_6860835193081842399);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}