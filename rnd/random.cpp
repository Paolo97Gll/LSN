/****************************************************************
*****************************************************************
    _/    _/  _/_/_/  _/       Numerical Simulation Laboratory
   _/_/  _/ _/       _/       Physics Department
  _/  _/_/    _/    _/       Universita' degli Studi di Milano
 _/    _/       _/ _/       Prof. D.E. Galli
_/    _/  _/_/_/  _/_/_/_/ email: Davide.Galli@unimi.it
*****************************************************************
*****************************************************************/

/*
 * Modified by Paolo Galli
 * A.A. 2022/2023
 */

#include "random.hpp"

#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <stdexcept>

///////////////////////////////////////////////////////////////

Random::Random(const int seed[], const int p1, const int p2) {
    _set_random(seed, p1, p2);
}

Random::Random(const int primes_line_number, const char* primes_file, const char* seed_file) {
    _set_random(primes_line_number, primes_file, seed_file);
}

//////////////
// UTILITIES

void Random::save_seed(const char* seed_output_file) const {
    std::ofstream file{seed_output_file};
    if (!file.is_open()) {
        file.close();
        throw std::invalid_argument{"seed_output_file: critical error writing " + std::string{seed_output_file}};
    }
    file << "RANDOMSEED " << _l1 << " " << _l2 << " " << _l3 << " " << _l4 << std::endl;
    file.close();
}

void Random::reload(const int seed[], const int p1, const int p2) {
    _set_random(seed, p1, p2);
}

void Random::reload(const int primes_line_number, const char* primes_file, const char* seed_file) {
    _set_random(primes_line_number, primes_file, seed_file);
}

///////////////
// GENERATORS

double Random::uniform() {
    const double twom12 = 0.000244140625;
    int i1, i2, i3, i4;
    double r;

    i1 = _l1 * _m4 + _l2 * _m3 + _l3 * _m2 + _l4 * _m1 + _n1;
    i2 = _l2 * _m4 + _l3 * _m3 + _l4 * _m2 + _n2;
    i3 = _l3 * _m4 + _l4 * _m3 + _n3;
    i4 = _l4 * _m4 + _n4;
    _l4 = i4 % 4096;
    i3 = i3 + i4 / 4096;
    _l3 = i3 % 4096;
    i2 = i2 + i3 / 4096;
    _l2 = i2 % 4096;
    _l1 = (i1 + i2 / 4096) % 4096;
    r = twom12 * (_l1 + twom12 * (_l2 + twom12 * (_l3 + twom12 * (_l4))));

    return r;
}

template <>
int Random::uniform(const double min, const double max) {
    if (min > max) throw std::invalid_argument{"The value of min must be lower than max"};
    if (fmod(min, 1)) std::cout << "WARNING: min=" << min << " is non integer!";
    if (fmod(max, 1)) std::cout << "WARNING: max=" << max << " is non integer!";
    double number = min + (max - min) * uniform();
    if (number < 0) number -= 1;
    return static_cast<int>(number);
}

template <>
unsigned int Random::uniform(const double min, const double max) {
    if (min > max) throw std::invalid_argument{"The value of min must be lower than max"};
    if (min < 0) throw std::invalid_argument{"The value of min must be non negative"};
    if (fmod(min, 1)) std::cout << "WARNING: min=" << min << " is non integer!";
    if (fmod(max, 1)) std::cout << "WARNING: max=" << max << " is non integer!";
    double number = min + (max - min) * uniform();
    if (number < 0) number -= 1;
    return static_cast<unsigned int>(number);
}

template <>
double Random::uniform(const double min, const double max) {
    if (min > max) throw std::invalid_argument{"The value of min must be lower than max"};
    return min + (max - min) * uniform();
}

double Random::exp(const double lambda) {
    return -1. / lambda * log(1 - uniform());
}

double Random::gauss(const double mean, const double sigma) {
    return mean + sqrt(-2. * log(1. - uniform())) * cos(2. * M_PI * uniform()) * sigma;
}

double Random::cauchy_lorentz(const double mean, const double gamma) {
    double number{};
    while (0 == number) number = uniform();  // exclude 0, otherwise tan(-pi/2) = -inf and error!
    return mean + gamma * tan(M_PI * (number - .5));
}

///////////////////
// INITIALIZATION

void Random::_set_random(const int seed[], const int p1, const int p2) {
    _m1 = 502;
    _m2 = 1521;
    _m3 = 4071;
    _m4 = 2107;
    _l1 = seed[0];
    _l2 = seed[1];
    _l3 = seed[2];
    _l4 = seed[3];
    _n1 = 0;
    _n2 = 0;
    _n3 = p1;
    _n4 = p2;
}

void Random::_set_random(const int primes_line_number, const char* primes_file, const char* seed_file) {
    // load seed
    std::ifstream seed_input{seed_file};
    if (!seed_input.is_open()) {
        seed_input.close();
        throw std::invalid_argument{"seed_file: file " + std::string{seed_file} + " do not exist!"};
    }
    std::string property;
    int seed[4]{};
    while (!seed_input.eof()) {
        seed_input >> property;
        if ("RANDOMSEED" == property)
            seed_input >> seed[0] >> seed[1] >> seed[2] >> seed[3];
    }
    seed_input.close();

    // load primes
    std::ifstream primes_input{primes_file};
    if (!primes_input.is_open()) {
        primes_input.close();
        throw std::invalid_argument{"primes_file: file " + std::string{primes_file} + " do not exist!"};
    }
    int p1{}, p2{};
    for (int i{}; i < primes_line_number; ++i) primes_input >> p1 >> p2;
    primes_input.close();

    // initialize
    _set_random(seed, p1, p2);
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
