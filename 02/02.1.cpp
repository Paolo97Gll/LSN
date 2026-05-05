/**
 * @file 02.1.cpp
 * @author Paolo Galli (paolo.galli6@studenti.unimi.it)
 * @brief Exercise 02.1
 * @date A.A. 2022/2023
 */

#define EXERCISE_N "exercise 02.1"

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

    /* */

    const uint n_throws = 1e5,
               n_blocks = 1e2,
               block_size = n_throws / n_blocks;

    arma::vec A_unif(n_blocks, arma::fill::zeros),
        A2_unif(n_blocks),
        A_impsampl(n_blocks, arma::fill::zeros),
        A2_impsampl(n_blocks);

    std::cout << "  => Computing values using " << n_throws << " throws and " << n_blocks << " blocks" << std::endl;

    // compute
    for (arma::uword block{}; block < n_blocks; ++block) {
        for (uint _{}; _ < block_size; ++_) {
            double rnd_value = rnd.uniform();
            // uniform
            A_unif(block) += M_PI_2 * std::cos(M_PI_2 * rnd_value);
            // importance sampling
            rnd_value = 1 - std::sqrt(1 - rnd_value);                                             // transform x using the new distribution y = 1 - sqrt(1-x)
            A_impsampl(block) += (M_PI * std::cos(M_PI_2 * rnd_value)) / (-4 * (rnd_value - 1));  // use the new function
        }

        A_unif(block) /= block_size;
        A2_unif(block) = std::pow(A_unif(block), 2);

        A_impsampl(block) /= block_size;
        A2_impsampl(block) = std::pow(A_impsampl(block), 2);
    }

    // extract values and error

    const auto range = arma::regspace(1, n_blocks);

    arma::mat result_unif(n_blocks, 2);
    result_unif.col(0) = arma::cumsum(A_unif) / range;
    result_unif.col(1) = arma::sqrt(((arma::cumsum(A2_unif) / range) - arma::pow(result_unif.col(0), 2)) / range);

    arma::mat result_impsampl(n_blocks, 2);
    result_impsampl.col(0) = arma::cumsum(A_impsampl) / range;
    result_impsampl.col(1) = arma::sqrt(((arma::cumsum(A2_impsampl) / range) - arma::pow(result_impsampl.col(0), 2)) / range);

    // save data

    file.open("data/02.1-uniform.csv");
    file << "# Computed using " << n_throws << " throws and " << n_blocks << " blocks, uniform distribution" << std::endl;
    file << "I,I err" << std::endl;
    result_unif.save(file, arma::file_type::csv_ascii);
    file.close();

    file.open("data/02.1-impsampl.csv");
    file << "# Computed using " << n_throws << " throws and " << n_blocks << " blocks, distribution obtained using importance sampling" << std::endl;
    file << "I,I err" << std::endl;
    result_impsampl.save(file, arma::file_type::csv_ascii);
    file.close();

    /* */

    std::cout << "---\nEND\n---\n " << std::endl;
    return 0;
}
