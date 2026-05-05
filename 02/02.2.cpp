/**
 * @file 02.2.cpp
 * @author Paolo Galli (paolo.galli6@studenti.unimi.it)
 * @brief Exercise 02.2
 * @date A.A. 2022/2023
 */

#define EXERCISE_N "exercise 02.2"

#include <armadillo>
#include <cmath>
#include <fstream>

#include "random.hpp"

int main() {
    std::cout << "\n---\nNumerical Simulation Laboratory: " << EXERCISE_N << "\n---" << std::endl;

    // random number generator
    Random rnd{100};

    // other global vars
    std::ofstream file{};
    const uint n_steps = 1e3,
               n_blocks = 1e2,
               rep_per_block = 1e2;
    const double lattice_constant = 1;

    /* 02.2.1 */

    std::cout << "02.2.1" << std::endl;

    {
        arma::mat A(n_blocks, n_steps, arma::fill::zeros),
            A2(n_blocks, n_steps);

        std::cout << "  => Computing values in cubic lattice using i=0..." << n_steps << " steps, " << n_blocks << " blocks and " << rep_per_block << " repetitions per block" << std::endl;

        // compute

        for (arma::uword block{}; block < n_blocks; ++block) {
            for (uint _{}; _ < rep_per_block; ++_) {
                arma::vec position(3, arma::fill::zeros);
                for (uint step{}; step < n_steps; ++step) {
                    position(rnd.uniform<int>(0, 3)) += (2 * rnd.uniform<int>(0, 2) - 1) * lattice_constant;
                    A(block, step) += std::pow(position(0), 2) + std::pow(position(1), 2) + std::pow(position(2), 2);
                }
            }
            A.row(block) = arma::sqrt(A.row(block) / rep_per_block);
            A2.row(block) = arma::pow(A.row(block), 2);
        }

        // extract values and error

        arma::mat result(n_steps, 2);
        result.col(0) = arma::sum(A).t() / n_blocks;
        result.col(1) = arma::sqrt(((arma::sum(A2).t() / n_blocks) - arma::pow(result.col(0), 2)) / n_blocks);

        // save data

        file.open("data/02.2-cubic.csv");
        file << "# Computed using i=0..." << n_steps << " steps, " << n_blocks << " blocks and " << rep_per_block << " repetitions per block" << std::endl;
        file << "value,value err" << std::endl;
        file << "0,0" << std::endl;
        result.save(file, arma::file_type::csv_ascii);
        file.close();
    }

    /* 02.2.2 */

    std::cout << "02.2.2" << std::endl;

    {
        arma::mat A(n_blocks, n_steps, arma::fill::zeros),
            A2(n_blocks, n_steps);

        std::cout << "  => Computing values in continuum using i=0..." << n_steps << " steps, " << n_blocks << " blocks and " << rep_per_block << " repetitions per block" << std::endl;

        // compute

        for (arma::uword block{}; block < n_blocks; ++block) {
            for (uint _{}; _ < rep_per_block; ++_) {
                arma::vec position(3, arma::fill::zeros);
                for (uint step{}; step < n_steps; ++step) {
                    const double theta = rnd.uniform<double>(0, M_PI),
                                 phi = rnd.uniform<double>(0, 2 * M_PI);
                    position(0) += lattice_constant * std::sin(theta) * std::cos(phi);
                    position(1) += lattice_constant * std::sin(theta) * std::sin(phi);
                    position(2) += lattice_constant * std::cos(theta);
                    A(block, step) += std::pow(position(0), 2) + std::pow(position(1), 2) + std::pow(position(2), 2);
                }
            }
            A.row(block) = arma::sqrt(A.row(block) / rep_per_block);
            A2.row(block) = arma::pow(A.row(block), 2);
        }

        // extract values and error

        arma::mat result(n_steps, 2);
        result.col(0) = arma::sum(A).t() / n_blocks;
        result.col(1) = arma::sqrt(((arma::sum(A2).t() / n_blocks) - arma::pow(result.col(0), 2)) / n_blocks);

        // save data

        file.open("data/02.2-continuum.csv");
        file << "# Computed using i=0..." << n_steps << " steps, " << n_blocks << " blocks and " << rep_per_block << " repetitions per block" << std::endl;
        file << "value,value err" << std::endl;
        file << "0,0" << std::endl;
        result.save(file, arma::file_type::csv_ascii);
        file.close();
    }

    /* */

    std::cout << "---\nEND\n---\n " << std::endl;
    return 0;
}
