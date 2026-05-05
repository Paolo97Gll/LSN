/**
 * @file 01.2.cpp
 * @author Paolo Galli (paolo.galli6@studenti.unimi.it)
 * @brief Exercise 01.2
 * @date A.A. 2022/2023
 */

#define EXERCISE_N "exercise 01.2"

#include <armadillo>
#include <array>
#include <fstream>

#include "enumerate.hpp"
#include "random.hpp"

int main() {
    std::cout << "\n---\nNumerical Simulation Laboratory: " << EXERCISE_N << "\n---" << std::endl;

    // random number generator
    Random rnd{100};

    // other global vars
    std::ofstream file{};

    /* */

    const uint n_realizations = 1e4;
    const std::array<uint, 4> N_list{1, 2, 10, 100};

    arma::mat unif(n_realizations, 4, arma::fill::zeros),
        exp(n_realizations, 4, arma::fill::zeros),
        cl(n_realizations, 4, arma::fill::zeros);

    std::cout << "  => Computing values using " << n_realizations << " realizations using uniform, exponential and Cauchy-Lorentz distributions" << std::endl;

    // compute
    for (auto [i, n_throws] : enumerate(N_list)) {
        for (arma::uword j{}; j < n_realizations; ++j) {
            for (uint k{}; k < n_throws; ++k) {
                unif(j, i) += rnd.uniform();
                exp(j, i) += rnd.exp(1);
                cl(j, i) += rnd.cauchy_lorentz(0, 1);
            }
            unif(j, i) /= n_throws;
            exp(j, i) /= n_throws;
            cl(j, i) /= n_throws;
        }
    }

    // save data

    file.open("data/01.2-uniform.csv");
    file << "# Computed using " << n_realizations << " realizations of S_N = mean_N(x_i) with x_i from uniform distribution" << std::endl;
    file << "N=1,N=2,N=10,N=100" << std::endl;
    unif.save(file, arma::file_type::csv_ascii);
    file.close();

    file.open("data/01.2-exponential.csv");
    file << "# Computed using " << n_realizations << " realizations of S_N = mean_N(x_i) with x_i from exponential distribution" << std::endl;
    file << "N=1,N=2,N=10,N=100" << std::endl;
    exp.save(file, arma::file_type::csv_ascii);
    file.close();

    file.open("data/01.2-cauchy_lorentz.csv");
    file << "# Computed using " << n_realizations << " realizations of S_N = mean_N(x_i) with x_i from Cauchy-Lorentz distribution" << std::endl;
    file << "N=1,N=2,N=10,N=100" << std::endl;
    cl.save(file, arma::file_type::csv_ascii);
    file.close();

    /* */

    std::cout << "---\nEND\n---\n " << std::endl;
    return 0;
}
