/****************************************************************
*****************************************************************
    _/    _/  _/_/_/  _/       Numerical Simulation Laboratory
   _/_/  _/ _/       _/       Physics Department
  _/  _/_/    _/    _/       Universita' degli Studi di Milano
 _/    _/       _/ _/       Prof. D.E. Galli
_/    _/  _/_/_/  _/_/_/_/ email: Davide.Galli@unimi.it
*****************************************************************
*****************************************************************/

#define EXERCISE_N "exercise 04.*"

#include "MD_MC.h"

#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <ostream>

int main(int argc, char* argv[]) {
    std::cout << "\n---\nNumerical Simulation Laboratory: " << EXERCISE_N << "\n---" << std::endl;

    // Read input file name
    if (argc != 2) {
        std::cerr << std::endl
                  << "Usage: " << argv[0] << " <input_file>" << std::endl
                  << std::endl;
        return 1;
    }

    Input(argv[1]);  // Inizialization
    Equilibrate();   // Equilibrate
    int nconf = 1;
    for (int iblk = 1; iblk <= nblk; ++iblk)  // Simulation
    {
        if (nstep == 1 && !(iblk % (nblk / 100))) {
            std::cout << int((100. * iblk) / nblk) << "%\r" << std::flush;
        }
        Reset(iblk);  // Reset block averages
        if (nstep > 1) {
            std::cout << "Block number " << iblk << std::endl;
        }
        for (int istep = 1; istep <= nstep; ++istep) {
            if (!(istep % 100)) std::cout << int(100. * istep / nstep) << "%\r" << std::flush;
            Move();
            Measure();
            Accumulate();  // Update block averages
            if (!(istep % 10)) {
                // ConfXYZ(nconf); //Write actual configuration in XYZ format // Commented to avoid "std::filesystem full"!
                nconf += 1;
            }
        }
        Averages(iblk);  // Print results for current block
    }
    ConfFinal();  // Write final configuration

    // Close output files
    epot_out_file.close();
    ekin_out_file.close();
    etot_out_file.close();
    temp_out_file.close();
    press_out_file.close();

    return 0;
}

void Input(char* input_file) {
    std::ifstream ReadInput, ReadConf, ReadVelocity, Primes, Seed;

    std::cout << std::endl
              << "Classic Lennard-Jones fluid" << std::endl;
    std::cout << "MD(NVE) / MC(NVT) simulation" << std::endl;
    std::cout << "Interatomic potential v(r) = 4 * [(1/r)^12 - (1/r)^6]" << std::endl;
    std::cout << "Boltzmann weight std::exp(- beta * sum_{i<j} v(r_ij) ), beta = 1/T" << std::endl;
    std::cout << "The program uses Lennard-Jones units" << std::endl
              << std::endl;

    // Read input informations
    ReadInput.open(input_file);
    if (!ReadInput.is_open()) {
        std::cerr << "Error: Unable to open input file " << input_file << std::endl;
        exit(1);
    }

    // Read seed for random numbers
    ReadInput >> primes_line;
    int p1, p2;
    Primes.open("Primes");
    if (!Primes.is_open()) {
        std::cerr << "Error: Unable to open Primes file" << std::endl;
        exit(1);
    }
    for (int i{}; i < primes_line; ++i)
        Primes >> p1 >> p2;
    Primes.close();

    std::getline(ReadInput, output_name);
    std::getline(ReadInput, output_name);
    output_name = "data/" + output_name;
    if (!std::filesystem::exists(output_name)) {
        std::filesystem::create_directory(output_name);
    }

    ReadInput >> iNVET;
    ReadInput >> restart;

    if (restart)
        Seed.open(output_name + "/seed.out");
    else
        Seed.open("seed.in");
    if (!Seed.is_open()) {
        std::cerr << "Error: Unable to open seed file" << std::endl;
        exit(1);
    }
    Seed >> seed[0] >> seed[1] >> seed[2] >> seed[3];
    rnd.SetRandom(seed, p1, p2);
    Seed.close();

    ReadInput >> temp;
    beta = 1. / temp;
    std::cout << "Temperature = " << temp << std::endl;

    ReadInput >> npart;
    std::cout << "Number of particles = " << npart << std::endl;

    ReadInput >> rho;
    std::cout << "Density of particles = " << rho << std::endl;
    vol = (double)npart / rho;
    box = std::pow(vol, 1. / 3.);
    std::cout << "Volume of the simulation box = " << vol << std::endl;
    std::cout << "Edge of the simulation box = " << box << std::endl;

    ReadInput >> rcut;
    std::cout << "Cutoff of the interatomic potential = " << rcut << std::endl
              << std::endl;

    ReadInput >> delta;
    ReadInput >> nblk;
    ReadInput >> nstep;
    ReadInput >> eqsteps;

    if (iNVET) {
        std::cout << "The program perform Metropolis moves with uniform translations" << std::endl;
        std::cout << "Moves parameter = " << delta << std::endl;
    }
    std::cout << "Number of blocks = " << nblk << std::endl;
    std::cout << "Number of steps in one block = " << nstep << std::endl;
    std::cout << "Equilibration steps = " << eqsteps << std::endl
              << std::endl;
    ReadInput.close();

    // Prepare arrays for measurements
    iv = 0;       // Potential energy
    it = 1;       // Temperature
    ik = 2;       // Kinetic energy
    ie = 3;       // Total energy
    ip = 4;       // Pressure
    n_props = 5;  // Number of observables

    // Read initial configuration
    std::cout << "Read initial configuration" << std::endl
              << std::endl;
    if (restart) {
        ReadConf.open(output_name + "/config.out");
        if (!ReadConf.is_open()) {
            std::cerr << "Error: Unable to open config file" << std::endl;
            exit(1);
        }
        ReadVelocity.open(output_name + "/velocity.out");
        if (!ReadVelocity.is_open()) {
            std::cerr << "Error: Unable to open velocity file" << std::endl;
            exit(1);
        }
        for (int i = 0; i < npart; ++i) ReadVelocity >> vx[i] >> vy[i] >> vz[i];
    } else {
        ReadConf.open("config.in");
        if (!ReadConf.is_open()) {
            std::cerr << "Error: Unable to open config file" << std::endl;
            exit(1);
        }
        std::cout << "Prepare velocities with center of mass velocity equal to zero " << std::endl;
        double sumv[3] = {0., 0., 0.};
        for (int i = 0; i < npart; ++i) {
            vx[i] = rnd.Gauss(0., std::sqrt(temp));
            vy[i] = rnd.Gauss(0., std::sqrt(temp));
            vz[i] = rnd.Gauss(0., std::sqrt(temp));
            sumv[0] += vx[i];
            sumv[1] += vy[i];
            sumv[2] += vz[i];
        }
        for (int idim = 0; idim < 3; ++idim) sumv[idim] /= (double)npart;
        double sumv2 = 0., fs;
        for (int i = 0; i < npart; ++i) {
            vx[i] = vx[i] - sumv[0];
            vy[i] = vy[i] - sumv[1];
            vz[i] = vz[i] - sumv[2];
            sumv2 += std::pow(vx[i], 2) + std::pow(vy[i], 2) + std::pow(vz[i], 2);
        }
        sumv2 /= (double)npart;
        fs = std::sqrt(3 * temp / sumv2);  // fs = velocity scale factor
        std::cout << "velocity scale factor: " << fs << std::endl
                  << std::endl;
        for (int i = 0; i < npart; ++i) {
            vx[i] *= fs;
            vy[i] *= fs;
            vz[i] *= fs;
        }
    }

    for (int i = 0; i < npart; ++i) {
        ReadConf >> x[i] >> y[i] >> z[i];
        x[i] = Pbc(x[i] * box);
        y[i] = Pbc(y[i] * box);
        z[i] = Pbc(z[i] * box);
    }
    ReadConf.close();

    for (int i = 0; i < npart; ++i) {
        if (iNVET) {
            xold[i] = x[i];
            yold[i] = y[i];
            zold[i] = z[i];
        } else {
            xold[i] = Pbc(x[i] - vx[i] * delta);
            yold[i] = Pbc(y[i] - vy[i] * delta);
            zold[i] = Pbc(z[i] - vz[i] * delta);
        }
    }

    // Evaluate properties of the initial configuration
    Measure();

    // Print initial values for measured properties
    std::cout << "Initial potential energy = " << walker[iv] / (double)npart << std::endl;
    std::cout << "Initial kinetic energy   = " << walker[ik] / (double)npart << std::endl;
    std::cout << "Initial total energy     = " << walker[ie] / (double)npart << std::endl;
    std::cout << "Initial temperature      = " << walker[it] << std::endl;
    std::cout << "Initial pressure         = " << walker[ip] << std::endl;

    // Prepare output files
    epot_out_file.open(output_name + "/output_epot.csv", restart ? std::ios::app : std::ios::trunc);
    epot_out_file.precision(15);
    ekin_out_file.open(output_name + "/output_ekin.csv", restart ? std::ios::app : std::ios::trunc);
    ekin_out_file.precision(15);
    etot_out_file.open(output_name + "/output_etot.csv", restart ? std::ios::app : std::ios::trunc);
    etot_out_file.precision(15);
    temp_out_file.open(output_name + "/output_temp.csv", restart ? std::ios::app : std::ios::trunc);
    temp_out_file.precision(15);
    press_out_file.open(output_name + "/output_press.csv", restart ? std::ios::app : std::ios::trunc);
    press_out_file.precision(15);

    // Save initial values for measured properties
    if (!restart) {
        epot_out_file << "Block,Value,Average,Error" << std::endl;
        ekin_out_file << "Block,Value,Average,Error" << std::endl;
        etot_out_file << "Block,Value,Average,Error" << std::endl;
        temp_out_file << "Block,Value,Average,Error" << std::endl;
        press_out_file << "Block,Value,Average,Error" << std::endl;
        if (eqsteps == 0) {
            epot_out_file << 0 << "," << walker[iv] / (double)npart << "," << walker[iv] / (double)npart << "," << 0 << std::endl;
            ekin_out_file << 0 << "," << walker[ik] / (double)npart << "," << walker[ik] / (double)npart << "," << 0 << std::endl;
            etot_out_file << 0 << "," << walker[ie] / (double)npart << "," << walker[ie] / (double)npart << "," << 0 << std::endl;
            temp_out_file << 0 << "," << walker[it] << "," << walker[it] << "," << 0 << std::endl;
            press_out_file << 0 << "," << walker[ip] << "," << walker[ip] << "," << 0 << std::endl;
        }
    }

    std::cout << std::endl
              << "----------------------------" << std::endl
              << std::endl;

    return;
}

void Equilibrate() {
    std::cout << "Wait, equilibrating the system..." << std::endl
              << std::endl;
    for (int i{}; i < eqsteps; ++i) {
        Move();
        if (!(i % 100)) std::cout << int(100. * i / eqsteps) << "%\r" << std::flush;
    }
    std::cout << "----------------------------" << std::endl
              << std::endl;
}

void Move() {
    int o;
    double p, energy_old, energy_new;
    double xnew, ynew, znew;

    if (iNVET)  // Monte Carlo (NVT) move
    {
        for (int i = 0; i < npart; ++i) {
            // Select randomly a particle (for C++ syntax, 0 <= o <= npart-1)
            o = (int)(rnd.Rannyu() * npart);

            // Old
            energy_old = Boltzmann(x[o], y[o], z[o], o);

            // New
            x[o] = Pbc(x[o] + delta * (rnd.Rannyu() - 0.5));
            y[o] = Pbc(y[o] + delta * (rnd.Rannyu() - 0.5));
            z[o] = Pbc(z[o] + delta * (rnd.Rannyu() - 0.5));

            energy_new = Boltzmann(x[o], y[o], z[o], o);

            // Metropolis test
            p = std::exp(beta * (energy_old - energy_new));
            if (p >= rnd.Rannyu()) {
                // Update
                xold[o] = x[o];
                yold[o] = y[o];
                zold[o] = z[o];
                ++accepted;
            } else {
                x[o] = xold[o];
                y[o] = yold[o];
                z[o] = zold[o];
            }
            ++attempted;
        }
    } else  // Molecular Dynamics (NVE) move
    {
        double fx[m_part], fy[m_part], fz[m_part];

        for (int i = 0; i < npart; ++i) {  // Force acting on particle i
            fx[i] = Force(i, 0);
            fy[i] = Force(i, 1);
            fz[i] = Force(i, 2);
        }

        for (int i = 0; i < npart; ++i) {  // Verlet integration scheme

            xnew = Pbc(2. * x[i] - xold[i] + fx[i] * std::pow(delta, 2));
            ynew = Pbc(2. * y[i] - yold[i] + fy[i] * std::pow(delta, 2));
            znew = Pbc(2. * z[i] - zold[i] + fz[i] * std::pow(delta, 2));

            vx[i] = Pbc(xnew - xold[i]) / (2. * delta);
            vy[i] = Pbc(ynew - yold[i]) / (2. * delta);
            vz[i] = Pbc(znew - zold[i]) / (2. * delta);

            xold[i] = x[i];
            yold[i] = y[i];
            zold[i] = z[i];

            x[i] = xnew;
            y[i] = ynew;
            z[i] = znew;

            ++accepted;
            ++attempted;
        }
    }
    return;
}

double Boltzmann(double xx, double yy, double zz, int ip) {
    double ene = 0.;
    double dx, dy, dz, dr;

    for (int i = 0; i < npart; ++i) {
        if (i != ip) {
            // distance ip-i in pbc
            dx = Pbc(xx - x[i]);
            dy = Pbc(yy - y[i]);
            dz = Pbc(zz - z[i]);

            dr = std::pow(dx, 2) + std::pow(dy, 2) + std::pow(dz, 2);
            dr = std::sqrt(dr);

            if (dr < rcut) {
                ene += 1. / std::pow(dr, 12) - 1. / std::pow(dr, 6);
            }
        }
    }

    return 4. * ene;
}

double Force(int ip, int idir) {  // Compute forces as -Grad_ip V(r)
    double f = 0.;
    double dvec[3], dr;

    for (int i = 0; i < npart; ++i) {
        if (i != ip) {
            dvec[0] = Pbc(x[ip] - x[i]);  // distance ip-i in pbc
            dvec[1] = Pbc(y[ip] - y[i]);
            dvec[2] = Pbc(z[ip] - z[i]);

            dr = std::pow(dvec[0], 2) + std::pow(dvec[1], 2) + std::pow(dvec[2], 2);
            dr = std::sqrt(dr);

            if (dr < rcut) {
                f += dvec[idir] * (48. / std::pow(dr, 14) - 24. / std::pow(dr, 8));  // -Grad_ip V(r)
            }
        }
    }

    return f;
}

void Measure()  // Properties measurement
{
    double v = 0., kin = 0., w = 0.;
    double vij, wij;
    double dx, dy, dz, dr;

    // cycle over pairs of particles
    for (int i = 0; i < npart - 1; ++i) {
        for (int j = i + 1; j < npart; ++j) {
            // distance i-j in pbc
            dx = Pbc(x[i] - x[j]);
            dy = Pbc(y[i] - y[j]);
            dz = Pbc(z[i] - z[j]);

            dr = dx * dx + dy * dy + dz * dz;
            dr = std::sqrt(dr);

            if (dr < rcut) {
                vij = 1. / std::pow(dr, 12) - 1. / std::pow(dr, 6);
                wij = 48. / std::pow(dr, 12) - 24. / std::pow(dr, 6);
                v += vij;
                w += wij;
            }
        }
    }

    for (int i = 0; i < npart; ++i) {
        kin += 0.5 * (std::pow(vx[i], 2) + std::pow(vy[i], 2) + std::pow(vz[i], 2));
    }

    walker[iv] = 4. * v;                                  // Potential energy
    walker[ik] = kin;                                     // Kinetic energy
    walker[ie] = walker[iv] + walker[ik];                 // Total energy
    walker[it] = (2. / 3.) * walker[ik] / (double)npart;  // Temperature
    walker[ip] = rho * walker[it] + w / (3. * vol);       // Pressure

    return;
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
        blk_av[i] = blk_av[i] + walker[i];
    }
    ++blk_norm;
}

void Averages(int iblk)  // Print results for current block
{
    if (nstep > 1) {
        std::cout << "Acceptance rate " << accepted / attempted << std::endl
                  << std::endl;
    }

    stima_pot = blk_av[iv] / blk_norm / (double)npart;  // Potential energy
    glob_av[iv] += stima_pot;
    glob_av2[iv] += std::pow(stima_pot, 2);
    err_pot = Error(glob_av[iv], glob_av2[iv], iblk);

    stima_kin = blk_av[ik] / blk_norm / (double)npart;  // Kinetic energy
    glob_av[ik] += stima_kin;
    glob_av2[ik] += std::pow(stima_kin, 2);
    err_kin = Error(glob_av[ik], glob_av2[ik], iblk);

    stima_etot = blk_av[ie] / blk_norm / (double)npart;  // Total energy
    glob_av[ie] += stima_etot;
    glob_av2[ie] += std::pow(stima_etot, 2);
    err_etot = Error(glob_av[ie], glob_av2[ie], iblk);

    stima_temp = blk_av[it] / blk_norm;  // Temperature
    glob_av[it] += stima_temp;
    glob_av2[it] += std::pow(stima_temp, 2);
    err_temp = Error(glob_av[it], glob_av2[it], iblk);

    stima_pres = blk_av[ip] / blk_norm;  // Pressure
    glob_av[ip] += stima_pres;
    glob_av2[ip] += std::pow(stima_pres, 2);
    err_press = Error(glob_av[ip], glob_av2[ip], iblk);

    epot_out_file << iblk << "," << stima_pot << "," << glob_av[iv] / (double)iblk << "," << err_pot << std::endl;
    ekin_out_file << iblk << "," << stima_kin << "," << glob_av[ik] / (double)iblk << "," << err_kin << std::endl;
    etot_out_file << iblk << "," << stima_etot << "," << glob_av[ie] / (double)iblk << "," << err_etot << std::endl;
    temp_out_file << iblk << "," << stima_temp << "," << glob_av[it] / (double)iblk << "," << err_temp << std::endl;
    press_out_file << iblk << "," << stima_pres << "," << glob_av[ip] / (double)iblk << "," << err_press << std::endl;

    if (nstep > 1) {
        std::cout << "----------------------------" << std::endl
                  << std::endl;
    }
}

void ConfFinal() {
    std::ofstream WriteConf, WriteVelocity, WriteSeed;

    std::cout << "Print final configuration to file config.out" << std::endl
              << std::endl;
    WriteConf.open(output_name + "/config.out");
    WriteConf.precision(15);
    WriteVelocity.open(output_name + "/velocity.out");
    WriteVelocity.precision(15);
    for (int i = 0; i < npart; ++i) {
        WriteConf << x[i] / box << "   " << y[i] / box << "   " << z[i] / box << std::endl;
        WriteVelocity << vx[i] << "   " << vy[i] << "   " << vz[i] << std::endl;
    }
    WriteConf.close();
    WriteVelocity.close();

    rnd.SaveSeed(output_name + "/seed.out");
}

void ConfXYZ(int nconf) {  // Write configuration in .xyz format
    std::ofstream WriteXYZ;

    WriteXYZ.open(output_name + "/frames/config_" + std::to_string(nconf) + ".xyz");
    WriteXYZ.precision(15);
    WriteXYZ << npart << std::endl;
    WriteXYZ << "This is only a comment!" << std::endl;
    for (int i = 0; i < npart; ++i) {
        WriteXYZ << "LJ  " << Pbc(x[i]) << "   " << Pbc(y[i]) << "   " << Pbc(z[i]) << std::endl;
    }
    WriteXYZ.close();
}

double Pbc(double r)  // Algorithm for periodic boundary conditions with side L=box
{
    return r - box * std::rint(r / box);
}

double Error(double sum, double sum2, int iblk) {
    return std::sqrt(std::fabs(sum2 / (double)iblk - std::pow(sum / (double)iblk, 2)) / (double)iblk);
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
