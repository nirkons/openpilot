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
void err_fun(double *nom_x, double *delta_x, double *out_136998336922599670) {
   out_136998336922599670[0] = delta_x[0] + nom_x[0];
   out_136998336922599670[1] = delta_x[1] + nom_x[1];
   out_136998336922599670[2] = delta_x[2] + nom_x[2];
   out_136998336922599670[3] = delta_x[3] + nom_x[3];
   out_136998336922599670[4] = delta_x[4] + nom_x[4];
   out_136998336922599670[5] = delta_x[5] + nom_x[5];
   out_136998336922599670[6] = delta_x[6] + nom_x[6];
   out_136998336922599670[7] = delta_x[7] + nom_x[7];
   out_136998336922599670[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5454664814738615682) {
   out_5454664814738615682[0] = -nom_x[0] + true_x[0];
   out_5454664814738615682[1] = -nom_x[1] + true_x[1];
   out_5454664814738615682[2] = -nom_x[2] + true_x[2];
   out_5454664814738615682[3] = -nom_x[3] + true_x[3];
   out_5454664814738615682[4] = -nom_x[4] + true_x[4];
   out_5454664814738615682[5] = -nom_x[5] + true_x[5];
   out_5454664814738615682[6] = -nom_x[6] + true_x[6];
   out_5454664814738615682[7] = -nom_x[7] + true_x[7];
   out_5454664814738615682[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_6276394203625417349) {
   out_6276394203625417349[0] = 1.0;
   out_6276394203625417349[1] = 0.0;
   out_6276394203625417349[2] = 0.0;
   out_6276394203625417349[3] = 0.0;
   out_6276394203625417349[4] = 0.0;
   out_6276394203625417349[5] = 0.0;
   out_6276394203625417349[6] = 0.0;
   out_6276394203625417349[7] = 0.0;
   out_6276394203625417349[8] = 0.0;
   out_6276394203625417349[9] = 0.0;
   out_6276394203625417349[10] = 1.0;
   out_6276394203625417349[11] = 0.0;
   out_6276394203625417349[12] = 0.0;
   out_6276394203625417349[13] = 0.0;
   out_6276394203625417349[14] = 0.0;
   out_6276394203625417349[15] = 0.0;
   out_6276394203625417349[16] = 0.0;
   out_6276394203625417349[17] = 0.0;
   out_6276394203625417349[18] = 0.0;
   out_6276394203625417349[19] = 0.0;
   out_6276394203625417349[20] = 1.0;
   out_6276394203625417349[21] = 0.0;
   out_6276394203625417349[22] = 0.0;
   out_6276394203625417349[23] = 0.0;
   out_6276394203625417349[24] = 0.0;
   out_6276394203625417349[25] = 0.0;
   out_6276394203625417349[26] = 0.0;
   out_6276394203625417349[27] = 0.0;
   out_6276394203625417349[28] = 0.0;
   out_6276394203625417349[29] = 0.0;
   out_6276394203625417349[30] = 1.0;
   out_6276394203625417349[31] = 0.0;
   out_6276394203625417349[32] = 0.0;
   out_6276394203625417349[33] = 0.0;
   out_6276394203625417349[34] = 0.0;
   out_6276394203625417349[35] = 0.0;
   out_6276394203625417349[36] = 0.0;
   out_6276394203625417349[37] = 0.0;
   out_6276394203625417349[38] = 0.0;
   out_6276394203625417349[39] = 0.0;
   out_6276394203625417349[40] = 1.0;
   out_6276394203625417349[41] = 0.0;
   out_6276394203625417349[42] = 0.0;
   out_6276394203625417349[43] = 0.0;
   out_6276394203625417349[44] = 0.0;
   out_6276394203625417349[45] = 0.0;
   out_6276394203625417349[46] = 0.0;
   out_6276394203625417349[47] = 0.0;
   out_6276394203625417349[48] = 0.0;
   out_6276394203625417349[49] = 0.0;
   out_6276394203625417349[50] = 1.0;
   out_6276394203625417349[51] = 0.0;
   out_6276394203625417349[52] = 0.0;
   out_6276394203625417349[53] = 0.0;
   out_6276394203625417349[54] = 0.0;
   out_6276394203625417349[55] = 0.0;
   out_6276394203625417349[56] = 0.0;
   out_6276394203625417349[57] = 0.0;
   out_6276394203625417349[58] = 0.0;
   out_6276394203625417349[59] = 0.0;
   out_6276394203625417349[60] = 1.0;
   out_6276394203625417349[61] = 0.0;
   out_6276394203625417349[62] = 0.0;
   out_6276394203625417349[63] = 0.0;
   out_6276394203625417349[64] = 0.0;
   out_6276394203625417349[65] = 0.0;
   out_6276394203625417349[66] = 0.0;
   out_6276394203625417349[67] = 0.0;
   out_6276394203625417349[68] = 0.0;
   out_6276394203625417349[69] = 0.0;
   out_6276394203625417349[70] = 1.0;
   out_6276394203625417349[71] = 0.0;
   out_6276394203625417349[72] = 0.0;
   out_6276394203625417349[73] = 0.0;
   out_6276394203625417349[74] = 0.0;
   out_6276394203625417349[75] = 0.0;
   out_6276394203625417349[76] = 0.0;
   out_6276394203625417349[77] = 0.0;
   out_6276394203625417349[78] = 0.0;
   out_6276394203625417349[79] = 0.0;
   out_6276394203625417349[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_5354944200154864625) {
   out_5354944200154864625[0] = state[0];
   out_5354944200154864625[1] = state[1];
   out_5354944200154864625[2] = state[2];
   out_5354944200154864625[3] = state[3];
   out_5354944200154864625[4] = state[4];
   out_5354944200154864625[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_5354944200154864625[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_5354944200154864625[7] = state[7];
   out_5354944200154864625[8] = state[8];
}
void F_fun(double *state, double dt, double *out_6892703909372596228) {
   out_6892703909372596228[0] = 1;
   out_6892703909372596228[1] = 0;
   out_6892703909372596228[2] = 0;
   out_6892703909372596228[3] = 0;
   out_6892703909372596228[4] = 0;
   out_6892703909372596228[5] = 0;
   out_6892703909372596228[6] = 0;
   out_6892703909372596228[7] = 0;
   out_6892703909372596228[8] = 0;
   out_6892703909372596228[9] = 0;
   out_6892703909372596228[10] = 1;
   out_6892703909372596228[11] = 0;
   out_6892703909372596228[12] = 0;
   out_6892703909372596228[13] = 0;
   out_6892703909372596228[14] = 0;
   out_6892703909372596228[15] = 0;
   out_6892703909372596228[16] = 0;
   out_6892703909372596228[17] = 0;
   out_6892703909372596228[18] = 0;
   out_6892703909372596228[19] = 0;
   out_6892703909372596228[20] = 1;
   out_6892703909372596228[21] = 0;
   out_6892703909372596228[22] = 0;
   out_6892703909372596228[23] = 0;
   out_6892703909372596228[24] = 0;
   out_6892703909372596228[25] = 0;
   out_6892703909372596228[26] = 0;
   out_6892703909372596228[27] = 0;
   out_6892703909372596228[28] = 0;
   out_6892703909372596228[29] = 0;
   out_6892703909372596228[30] = 1;
   out_6892703909372596228[31] = 0;
   out_6892703909372596228[32] = 0;
   out_6892703909372596228[33] = 0;
   out_6892703909372596228[34] = 0;
   out_6892703909372596228[35] = 0;
   out_6892703909372596228[36] = 0;
   out_6892703909372596228[37] = 0;
   out_6892703909372596228[38] = 0;
   out_6892703909372596228[39] = 0;
   out_6892703909372596228[40] = 1;
   out_6892703909372596228[41] = 0;
   out_6892703909372596228[42] = 0;
   out_6892703909372596228[43] = 0;
   out_6892703909372596228[44] = 0;
   out_6892703909372596228[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_6892703909372596228[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_6892703909372596228[47] = -dt*stiffness_front*state[0]/state[1];
   out_6892703909372596228[48] = -dt*stiffness_front*state[0]/state[1];
   out_6892703909372596228[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_6892703909372596228[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_6892703909372596228[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_6892703909372596228[52] = dt*stiffness_front*state[0]/state[1];
   out_6892703909372596228[53] = -9.8100000000000005*dt;
   out_6892703909372596228[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_6892703909372596228[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_6892703909372596228[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6892703909372596228[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6892703909372596228[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_6892703909372596228[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_6892703909372596228[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_6892703909372596228[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6892703909372596228[62] = 0;
   out_6892703909372596228[63] = 0;
   out_6892703909372596228[64] = 0;
   out_6892703909372596228[65] = 0;
   out_6892703909372596228[66] = 0;
   out_6892703909372596228[67] = 0;
   out_6892703909372596228[68] = 0;
   out_6892703909372596228[69] = 0;
   out_6892703909372596228[70] = 1;
   out_6892703909372596228[71] = 0;
   out_6892703909372596228[72] = 0;
   out_6892703909372596228[73] = 0;
   out_6892703909372596228[74] = 0;
   out_6892703909372596228[75] = 0;
   out_6892703909372596228[76] = 0;
   out_6892703909372596228[77] = 0;
   out_6892703909372596228[78] = 0;
   out_6892703909372596228[79] = 0;
   out_6892703909372596228[80] = 1;
}
void h_25(double *state, double *unused, double *out_843310239422860554) {
   out_843310239422860554[0] = state[6];
}
void H_25(double *state, double *unused, double *out_1372702378440752509) {
   out_1372702378440752509[0] = 0;
   out_1372702378440752509[1] = 0;
   out_1372702378440752509[2] = 0;
   out_1372702378440752509[3] = 0;
   out_1372702378440752509[4] = 0;
   out_1372702378440752509[5] = 0;
   out_1372702378440752509[6] = 1;
   out_1372702378440752509[7] = 0;
   out_1372702378440752509[8] = 0;
}
void h_24(double *state, double *unused, double *out_3179533840147891662) {
   out_3179533840147891662[0] = state[4];
   out_3179533840147891662[1] = state[5];
}
void H_24(double *state, double *unused, double *out_3057972077386851293) {
   out_3057972077386851293[0] = 0;
   out_3057972077386851293[1] = 0;
   out_3057972077386851293[2] = 0;
   out_3057972077386851293[3] = 0;
   out_3057972077386851293[4] = 1;
   out_3057972077386851293[5] = 0;
   out_3057972077386851293[6] = 0;
   out_3057972077386851293[7] = 0;
   out_3057972077386851293[8] = 0;
   out_3057972077386851293[9] = 0;
   out_3057972077386851293[10] = 0;
   out_3057972077386851293[11] = 0;
   out_3057972077386851293[12] = 0;
   out_3057972077386851293[13] = 0;
   out_3057972077386851293[14] = 1;
   out_3057972077386851293[15] = 0;
   out_3057972077386851293[16] = 0;
   out_3057972077386851293[17] = 0;
}
void h_30(double *state, double *unused, double *out_4480759767676882904) {
   out_4480759767676882904[0] = state[4];
}
void H_30(double *state, double *unused, double *out_1145630580066496118) {
   out_1145630580066496118[0] = 0;
   out_1145630580066496118[1] = 0;
   out_1145630580066496118[2] = 0;
   out_1145630580066496118[3] = 0;
   out_1145630580066496118[4] = 1;
   out_1145630580066496118[5] = 0;
   out_1145630580066496118[6] = 0;
   out_1145630580066496118[7] = 0;
   out_1145630580066496118[8] = 0;
}
void h_26(double *state, double *unused, double *out_4237077152191809422) {
   out_4237077152191809422[0] = state[7];
}
void H_26(double *state, double *unused, double *out_5114205697314808733) {
   out_5114205697314808733[0] = 0;
   out_5114205697314808733[1] = 0;
   out_5114205697314808733[2] = 0;
   out_5114205697314808733[3] = 0;
   out_5114205697314808733[4] = 0;
   out_5114205697314808733[5] = 0;
   out_5114205697314808733[6] = 0;
   out_5114205697314808733[7] = 1;
   out_5114205697314808733[8] = 0;
}
void h_27(double *state, double *unused, double *out_324433561653281183) {
   out_324433561653281183[0] = state[3];
}
void H_27(double *state, double *unused, double *out_1029132731733928793) {
   out_1029132731733928793[0] = 0;
   out_1029132731733928793[1] = 0;
   out_1029132731733928793[2] = 0;
   out_1029132731733928793[3] = 1;
   out_1029132731733928793[4] = 0;
   out_1029132731733928793[5] = 0;
   out_1029132731733928793[6] = 0;
   out_1029132731733928793[7] = 0;
   out_1029132731733928793[8] = 0;
}
void h_29(double *state, double *unused, double *out_8964311038371823067) {
   out_8964311038371823067[0] = state[1];
}
void H_29(double *state, double *unused, double *out_1655861924380888302) {
   out_1655861924380888302[0] = 0;
   out_1655861924380888302[1] = 1;
   out_1655861924380888302[2] = 0;
   out_1655861924380888302[3] = 0;
   out_1655861924380888302[4] = 0;
   out_1655861924380888302[5] = 0;
   out_1655861924380888302[6] = 0;
   out_1655861924380888302[7] = 0;
   out_1655861924380888302[8] = 0;
}
void h_28(double *state, double *unused, double *out_3136985664923134566) {
   out_3136985664923134566[0] = state[0];
}
void H_28(double *state, double *unused, double *out_3426537092688642272) {
   out_3426537092688642272[0] = 1;
   out_3426537092688642272[1] = 0;
   out_3426537092688642272[2] = 0;
   out_3426537092688642272[3] = 0;
   out_3426537092688642272[4] = 0;
   out_3426537092688642272[5] = 0;
   out_3426537092688642272[6] = 0;
   out_3426537092688642272[7] = 0;
   out_3426537092688642272[8] = 0;
}
void h_31(double *state, double *unused, double *out_1444728397036224108) {
   out_1444728397036224108[0] = state[8];
}
void H_31(double *state, double *unused, double *out_5740413799548160209) {
   out_5740413799548160209[0] = 0;
   out_5740413799548160209[1] = 0;
   out_5740413799548160209[2] = 0;
   out_5740413799548160209[3] = 0;
   out_5740413799548160209[4] = 0;
   out_5740413799548160209[5] = 0;
   out_5740413799548160209[6] = 0;
   out_5740413799548160209[7] = 0;
   out_5740413799548160209[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_136998336922599670) {
  err_fun(nom_x, delta_x, out_136998336922599670);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5454664814738615682) {
  inv_err_fun(nom_x, true_x, out_5454664814738615682);
}
void car_H_mod_fun(double *state, double *out_6276394203625417349) {
  H_mod_fun(state, out_6276394203625417349);
}
void car_f_fun(double *state, double dt, double *out_5354944200154864625) {
  f_fun(state,  dt, out_5354944200154864625);
}
void car_F_fun(double *state, double dt, double *out_6892703909372596228) {
  F_fun(state,  dt, out_6892703909372596228);
}
void car_h_25(double *state, double *unused, double *out_843310239422860554) {
  h_25(state, unused, out_843310239422860554);
}
void car_H_25(double *state, double *unused, double *out_1372702378440752509) {
  H_25(state, unused, out_1372702378440752509);
}
void car_h_24(double *state, double *unused, double *out_3179533840147891662) {
  h_24(state, unused, out_3179533840147891662);
}
void car_H_24(double *state, double *unused, double *out_3057972077386851293) {
  H_24(state, unused, out_3057972077386851293);
}
void car_h_30(double *state, double *unused, double *out_4480759767676882904) {
  h_30(state, unused, out_4480759767676882904);
}
void car_H_30(double *state, double *unused, double *out_1145630580066496118) {
  H_30(state, unused, out_1145630580066496118);
}
void car_h_26(double *state, double *unused, double *out_4237077152191809422) {
  h_26(state, unused, out_4237077152191809422);
}
void car_H_26(double *state, double *unused, double *out_5114205697314808733) {
  H_26(state, unused, out_5114205697314808733);
}
void car_h_27(double *state, double *unused, double *out_324433561653281183) {
  h_27(state, unused, out_324433561653281183);
}
void car_H_27(double *state, double *unused, double *out_1029132731733928793) {
  H_27(state, unused, out_1029132731733928793);
}
void car_h_29(double *state, double *unused, double *out_8964311038371823067) {
  h_29(state, unused, out_8964311038371823067);
}
void car_H_29(double *state, double *unused, double *out_1655861924380888302) {
  H_29(state, unused, out_1655861924380888302);
}
void car_h_28(double *state, double *unused, double *out_3136985664923134566) {
  h_28(state, unused, out_3136985664923134566);
}
void car_H_28(double *state, double *unused, double *out_3426537092688642272) {
  H_28(state, unused, out_3426537092688642272);
}
void car_h_31(double *state, double *unused, double *out_1444728397036224108) {
  h_31(state, unused, out_1444728397036224108);
}
void car_H_31(double *state, double *unused, double *out_5740413799548160209) {
  H_31(state, unused, out_5740413799548160209);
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
