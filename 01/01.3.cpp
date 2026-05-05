/**
 * @file 01.3.cpp
 * @author Paolo Galli (paolo.galli6@studenti.unimi.it)
 * @brief Exercise 01.3
 * @date A.A. 2022/2023
 */

#define EXERCISE_N "exercise 01.3"

#include <armadillo>
#include <cmath>
#include <fstream>

#include "random.hpp"

int main() {
    std::cout << "\n---\nNumerical Simulation Laboratory: " << EXERCISE_N << "\n---" << std::endl;

    // random number generator
    Random rnd{50};

    // other global vars
    std::ofstream file{};

    /* */

    const uint n_throws = 1e5,
               n_blocks = 1e2,
               block_size = n_throws / n_blocks;

    arma::vec A(n_blocks, arma::fill::zeros), A2(n_blocks);

    const double L = 1, d = 2;

    std::cout << "  => Computing values using " << n_throws << " throws and " << n_blocks << " blocks" << std::endl;

    // compute
    for (arma::uword i{}; i < n_blocks; ++i) {
        for (uint j{}; j < block_size; ++j) {
            // center of mass
            const double pos = rnd.uniform<double>(0, d);
            // angle
            double theta = -1;
            while (theta < 0) {
                const double x = rnd.uniform<double>(-1, 1),
                             y = rnd.uniform(),
                             sum = std::pow(x, 2) + std::pow(y, 2);
                if (sum < 1) theta = std::acos(x / (std::sqrt(sum)));
            }
            // height
            const double h = L / 2 * std::sin(theta);
            // check and add
            A(i) += ((pos - h) <= 0 || (pos + h) >= d);
        }
        A(i) = (2 * L * block_size / (A(i) * d));
        A2(i) = std::pow(A(i), 2);
    }

    // extract values and error
    const auto range = arma::regspace(1, n_blocks);
    arma::mat result(n_blocks, 2);
    result.col(0) = arma::cumsum(A) / range;
    result.col(1) = arma::sqrt(((arma::cumsum(A2) / range) - arma::pow(result.col(0), 2)) / range);

    // save data
    file.open("data/01.3-pi.csv");
    file << "# Computed values using " << n_throws << " throws and " << n_blocks << " blocks" << std::endl;
    file << "pi,pi err" << std::endl;
    result.save(file, arma::file_type::csv_ascii);
    file.close();

    /* */

    std::cout << "---\nEND\n---\n " << std::endl;
    return 0;
}
