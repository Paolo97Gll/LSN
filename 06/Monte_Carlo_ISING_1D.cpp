/****************************************************************
*****************************************************************
    _/    _/  _/_/_/  _/       Numerical Simulation Laboratory
   _/_/  _/ _/       _/       Physics Department
  _/  _/_/    _/    _/       Universita' degli Studi di Milano
 _/    _/       _/ _/       Prof. D.E. Galli
_/    _/  _/_/_/  _/_/_/_/ email: Davide.Galli@unimi.it
*****************************************************************
*****************************************************************/

#define EXERCISE_N "exercise 06.*"

#include "Monte_Carlo_ISING_1D.h"

#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <ostream>
#include <string>
#include <vector>

#define COMPUTE_EQ_STEPS 10000

int main(int argc, char* argv[]) {
    std::cout << "\n---\nNumerical Simulation Laboratory: " << EXERCISE_N << "\n---" << std::endl;

    // Read input file name
    if (argc != 2) {
        std::cerr << std::endl
                  << "Usage: " << argv[0] << " <input_file>" << std::endl
                  << std::endl;
        return 1;
    }

    Input(argv[1]);                           // Inizialization
    Equilibrate();                            // Equilibration
    for (int iblk = 1; iblk <= nblk; ++iblk)  // Simulation
    {
        Reset(iblk);  // Reset block averages
        for (int istep = 1; istep <= nstep; ++istep) {
            if (!(istep % 100)) std::cout << int(100. * istep / nstep) << "%\r" << std::flush;
            Move(metro);
            Measure();
            Accumulate();  // Update block averages
        }
        Averages(iblk);  // Print results for current block
    }
    ConfFinal();  // Write final configuration

    return 0;
}

void Input(char* input_file) {
    std::ifstream ReadInput;

    std::cout << "Classic 1D Ising model             " << std::endl;
    std::cout << "Monte Carlo simulation             " << std::endl
              << std::endl;
    std::cout << "Nearest neighbour interaction      " << std::endl
              << std::endl;
    std::cout << "Boltzmann weight std::exp(- beta * H ), beta = 1/T " << std::endl
              << std::endl;
    std::cout << "The program uses k_B=1 and mu_B=1 units " << std::endl;

    // Read input informations
    ReadInput.open(input_file);

    // Read seed for random numbers
    ReadInput >> primes_line;
    int p1, p2;
    std::ifstream Primes("Primes");
    for (int i{}; i < primes_line; ++i)
        Primes >> p1 >> p2;
    Primes.close();

    ReadInput >> temp;
    beta = 1. / temp;
    std::cout << "Temperature = " << temp << std::endl;

    ReadInput >> nspin;
    std::cout << "Number of spins = " << nspin << std::endl;

    ReadInput >> J;
    std::cout << "Exchange interaction = " << J << std::endl;

    ReadInput >> h;
    std::cout << "External field = " << h << std::endl
              << std::endl;

    ReadInput >> metro;  // if=1 Metropolis else Gibbs
    ReadInput >> nblk;
    ReadInput >> nstep;
    ReadInput >> compute_eq;  // if 1, compute the data for choosing the equilibration steps
    ReadInput >> eqsteps;
    ReadInput >> restart;

    output_name = std::string{"data/"} + (metro ? "metro/" : "gibbs/");
    if (!std::filesystem::exists(output_name)) {
        std::filesystem::create_directory(output_name);
    }
    output_name += std::string{input_file}.back();
    if (compute_eq) output_name += "_eq";
    if (!std::filesystem::exists(output_name)) {
        std::filesystem::create_directory(output_name);
    }

    std::ifstream Seed;
    if (restart)
        Seed.open(output_name + "/seed.out");
    else
        Seed.open("seed.in");
    Seed >> seed[0] >> seed[1] >> seed[2] >> seed[3];
    rnd.SetRandom(seed, p1, p2);
    Seed.close();

    if (metro == 1)
        std::cout << "The program perform Metropolis moves" << std::endl;
    else
        std::cout << "The program perform Gibbs moves" << std::endl;
    std::cout << "Number of blocks = " << nblk << std::endl;
    std::cout << "Number of steps in one block = " << nstep << std::endl;
    std::cout << "Number of equilibration steps = " << eqsteps << std::endl
              << std::endl;
    ReadInput.close();

    // Prepare arrays for measurements
    iu = 0;  // Energy
    ic = 1;  // Heat capacity
    im = 2;  // Magnetization
    ix = 3;  // Magnetic susceptibility

    n_props = 4;  // Number of observables

    // initial configuration
    if (restart) {
        std::ifstream ReadConf;
        ReadConf.open(output_name + "/config.final");
        for (int i = 0; i < nspin; ++i) {
            ReadConf >> s[i];
        }
        ReadConf.close();
    } else {
        for (int i = 0; i < nspin; ++i)
            s[i] = (rnd.Rannyu() >= 0.5) ? 1. : -1.;
    }

    // Evaluate energy etc. of the initial configuration
    Measure();

    // Print initial values for the potential energy and virial
    std::cout << "Initial energy = " << walker[iu] / (double)nspin << std::endl;

    // Save initial values for measured properties
    if (!restart) {
        std::ofstream Ene, Heat, Mag, Chi;

        if (h == 0) Ene.open(output_name + "/output_ene.csv");
        if (h == 0) Heat.open(output_name + "/output_heat.csv");
        if (h == 0) Chi.open(output_name + "/output_chi.csv");
        if (h != 0) Mag.open(output_name + "/output_mag.csv");

        if (h == 0) Ene << "Block,Value,Average,Error" << std::endl
                        << 0 << "," << walker[iu] / (double)nspin << "," << walker[iu] / (double)nspin << "," << 0 << std::endl;
        if (h == 0) Heat << "Block,Value,Average,Error" << std::endl
                         << 0 << "," << walker[ic] / (double)nspin << "," << walker[ic] / (double)nspin << "," << 0 << std::endl;
        if (h == 0) Chi << "Block,Value,Average,Error" << std::endl
                        << 0 << "," << walker[ix] / (double)nspin << "," << walker[ix] / (double)nspin << "," << 0 << std::endl;
        if (h != 0) Mag << "Block,Value,Average,Error" << std::endl
                        << 0 << "," << walker[im] / (double)nspin << "," << walker[im] / (double)nspin << "," << 0 << std::endl;

        if (h == 0) Ene.close();
        if (h == 0) Heat.close();
        if (h == 0) Chi.close();
        if (h != 0) Mag.close();
    }

    std::cout << std::endl
              << "----------------------------" << std::endl
              << std::endl;
}

void Equilibrate() {
    std::cout << "Wait, equilibrating the system..." << std::endl
              << std::endl;
    for (int i{}; i < eqsteps; ++i) {
        Move(metro);
        if (!(i % 100)) std::cout << int(100. * i / eqsteps) << "%\r" << std::flush;
    }
    std::cout << "----------------------------" << std::endl
              << std::endl;
}

void Move(int metro) {
    double p, energy_old, energy_new, sm;
    double s_new;
    std::vector<int> index(nspin);
    for (int i{}; i < nspin; ++i) index[i] = i;

    for (int i = 0; i < nspin; ++i) {
        // Select randomly a particle (for C++ syntax, 0 <= o <= nspin-1)
        // int o = (int)(rnd.Rannyu() * nspin);
        int idx_o = (int)(rnd.Rannyu() * (nspin - i));
        int o = index[idx_o];
        index[idx_o] = index[nspin - i - 1];

        if (metro)  // Metropolis
        {
            // o = index[i];
            sm = s[o];
            energy_old = Boltzmann(sm, o);
            energy_new = Boltzmann(-sm, o);
            if (energy_new - energy_old < 0) {
                s[o] = -sm;
                ++accepted;
            } else {
                p = std::min(1., std::exp(-beta * (energy_new - energy_old)));
                if (rnd.Rannyu() < p) {
                    s[o] = -sm;
                    ++accepted;
                }
            }
            ++attempted;
        } else  // Gibbs sampling
        {
            s_new = (rnd.Rannyu() >= 0.5) ? 1. : -1.;
            p = 1. / (1. + std::exp(2. * beta * Boltzmann(s_new, o)));
            if (rnd.Rannyu() < p) {
                s[o] = s_new;
                ++accepted;
            } else {
                s[o] = -s_new;
            }
            ++attempted;
        }
    }
}

double Boltzmann(int sm, int ip) {
    double ene = -J * sm * (s[Pbc(ip - 1)] + s[Pbc(ip + 1)]) - h * sm;
    return ene;
}

void Measure() {
    double u = 0., m = 0.;

    // cycle over spins
    for (int i = 0; i < nspin; ++i) {
        u += -J * s[i] * s[Pbc(i + 1)] - 0.5 * h * (s[i] + s[Pbc(i + 1)]);
        m += s[i];
    }
    walker[iu] = u;
    walker[ic] = u * u;
    walker[im] = m;
    walker[ix] = m * m;
}

void Reset(int iblk)  // Reset block averages
{
    if (iblk == 1) {
        for (int i = 0; i < n_props; ++i) {
            glob_av[i] = 0;
            glob_av2[i] = 0;
        }
    }

    for (int i = 0; i < n_props; ++i) {
        blk_av[i] = 0;
    }
    blk_norm = 0;
    attempted = 0;
    accepted = 0;
}

void Accumulate()  // Update block averages
{
    for (int i = 0; i < n_props; ++i) {
        blk_av[i] += walker[i];
    }
    blk_norm += 1.;
}

void Averages(int iblk)  // Print results for current block
{
    std::ofstream Ene, Heat, Mag, Chi;
    // const int wd = 12;

    std::cout << "Block number " << iblk << std::endl;
    std::cout << "Acceptance rate " << accepted / attempted << std::endl
              << std::endl;

    if (h == 0) Ene.open(output_name + "/output_ene.csv", std::ios::app);
    if (h == 0) Heat.open(output_name + "/output_heat.csv", std::ios::app);
    if (h == 0) Chi.open(output_name + "/output_chi.csv", std::ios::app);
    if (h != 0) Mag.open(output_name + "/output_mag.csv", std::ios::app);

    stima_u = blk_av[iu] / (double)nspin / blk_norm;  // Energy
    glob_av[iu] += stima_u;
    glob_av2[iu] += stima_u * stima_u;
    err_u = Error(glob_av[iu], glob_av2[iu], iblk);

    stima_c = std::pow(beta, 2) * (blk_av[ic] / (double)nspin / blk_norm - std::pow(stima_u, 2) * (double)nspin);  // Heat capacity
    glob_av[ic] += stima_c;
    glob_av2[ic] += stima_c * stima_c;
    err_c = Error(glob_av[ic], glob_av2[ic], iblk);

    stima_x = beta * blk_av[ix] / (double)nspin / blk_norm;  // Magnetic susceptibility
    glob_av[ix] += stima_x;
    glob_av2[ix] += stima_x * stima_x;
    err_x = Error(glob_av[ix], glob_av2[ix], iblk);

    stima_m = blk_av[im] / (double)nspin / blk_norm;  // Magnetization
    glob_av[im] += stima_m;
    glob_av2[im] += stima_m * stima_m;
    err_m = Error(glob_av[im], glob_av2[im], iblk);

    if (h == 0) Ene << iblk << "," << stima_u << "," << glob_av[iu] / (double)iblk << "," << err_u << std::endl;
    if (h == 0) Heat << iblk << "," << stima_c << "," << glob_av[ic] / (double)iblk << "," << err_c << std::endl;
    if (h == 0) Chi << iblk << "," << stima_x << "," << glob_av[ix] / (double)iblk << "," << err_x << std::endl;
    if (h != 0) Mag << iblk << "," << stima_m << "," << glob_av[im] / (double)iblk << "," << err_m << std::endl;

    if (h == 0) Ene.close();
    if (h == 0) Heat.close();
    if (h == 0) Chi.close();
    if (h != 0) Mag.close();

    std::cout << "----------------------------" << std::endl
              << std::endl;
}

void ConfFinal() {
    std::ofstream WriteConf;

    std::cout << "Print final configuration" << std::endl
              << std::endl;
    WriteConf.open(output_name + "/config.final");
    for (int i = 0; i < nspin; ++i) {
        WriteConf << s[i] << std::endl;
    }
    WriteConf.close();

    rnd.SaveSeed(output_name + "/seed.out");
}

int Pbc(int i)  // Algorithm for periodic boundary conditions
{
    if (i >= nspin)
        i = i - nspin;
    else if (i < 0)
        i = i + nspin;
    return i;
}

double Error(double sum, double sum2, int iblk) {
    if (iblk == 1)
        return 0.;
    else
        return std::sqrt((sum2 / (double)iblk - std::pow(sum / (double)iblk, 2)) / (double)(iblk - 1));
}

/****************************************************************
*****************************************************************
    _/    _/  _/_/_/  _/       Numerical Simulation Laboratory
   _/_/  _/ _/       _/       Physics Department
  _/  _/_/    _/    _/       Universita' degli Studi di Milano
 _/    _/       _/ _/       Prof. D.E. Galli
_/    _/  _/_/_/  _/_/_/_/ email: Davide.Galli@unimi.it
*****************************************************************
*****************************************************************/
