/****************************************************************
*****************************************************************
    _/    _/  _/_/_/  _/       Numerical Simulation Laboratory
   _/_/  _/ _/       _/       Physics Department
  _/  _/_/    _/    _/       Universita' degli Studi di Milano
 _/    _/       _/ _/       Prof. D.E. Galli
_/    _/  _/_/_/  _/_/_/_/ email: Davide.Galli@unimi.it
*****************************************************************
*****************************************************************/

#ifndef __fluid__
#define __fluid__

#include <fstream>
#include <string>

// Random numbers
#include "random.h"
int seed[4];
Random rnd;
int primes_line;

// parameters, observables
const int m_props = 5;
int n_props, iv, ik, it, ie, ip, iw;
double vtail, ptail, bin_size, nbins, sd;
double walker[m_props];

// averages
double blk_av[m_props], blk_norm, accepted, attempted;
double glob_av[m_props], glob_av2[m_props];
double stima_pot, stima_pres, stima_kin, stima_etot, stima_temp;
double err_pot, err_press, err_kin, err_etot, err_temp, err_gdir;

// configuration
const int m_part = 108;
double x[m_part], y[m_part], z[m_part];
double xold[m_part], yold[m_part], zold[m_part];
double vx[m_part], vy[m_part], vz[m_part];

// thermodynamical state
int npart;
double beta, temp, energy, vol, rho, box, rcut;

// simulation
int iNVET, nstep, nblk, restart, eqsteps;
double delta;
std::string output_name;

// files
std::ofstream epot_out_file, ekin_out_file, etot_out_file, temp_out_file, press_out_file;

// functions
void Input(char*);
void Equilibrate();
void Reset(int);
void Accumulate();
void Averages(int);
void Move();
void ConfFinal();
void ConfXYZ(int);
void Measure();
double Boltzmann(double, double, double, int);
double Pbc(double);
double Error(double, double, int);
double Force(int, int);

#endif

/****************************************************************
*****************************************************************
    _/    _/  _/_/_/  _/       Numerical Simulation Laboratory
   _/_/  _/ _/       _/       Physics Department
  _/  _/_/    _/    _/       Universita' degli Studi di Milano
 _/    _/       _/ _/       Prof. D.E. Galli
_/    _/  _/_/_/  _/_/_/_/ email: Davide.Galli@unimi.it
*****************************************************************
*****************************************************************/
