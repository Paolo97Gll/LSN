/**
 * @file 03.1.cpp
 * @author Paolo Galli (paolo.galli6@studenti.unimi.it)
 * @brief Exercise 03.1
 * @date A.A. 2022/2023
 */

#define EXERCISE_N "exercise 03.1"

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
    const uint param_t_0 = 0;
    const double param_s_0 = 100,
                 param_t = 1,
                 param_k = 100,
                 param_r = 0.1,
                 param_sigma = 0.25;

    /* 03.1.1 */

    std::cout << "03.1.1" << std::endl;

    {
        const uint n_throws = 1e5,
                   n_blocks = 1e2,
                   block_size = n_throws / n_blocks;

        arma::vec A_call(n_blocks, arma::fill::zeros),
            A2_call(n_blocks),
            A_put(n_blocks, arma::fill::zeros),
            A2_put(n_blocks);

        std::cout << "  => Computing values using " << n_throws << " throws and " << n_blocks << " blocks" << std::endl;

        // compute
        for (arma::uword block{}; block < n_blocks; ++block) {
            for (uint _{}; _ < block_size; ++_) {
                const double S_T = param_s_0 * std::exp((param_r - 0.5 * std::pow(param_sigma, 2)) * param_t + param_sigma * rnd.gauss(0, 1) * sqrt(param_t));
                A_call(block) += std::exp(-param_r * param_t) * std::max(0., S_T - param_k);
                A_put(block) += std::exp(-param_r * param_t) * std::max(0., param_k - S_T);
            }

            A_call(block) /= block_size;
            A2_call(block) = std::pow(A_call(block), 2);

            A_put(block) /= block_size;
            A2_put(block) = std::pow(A_put(block), 2);
        }

        // extract values and error

        const auto range = arma::regspace(1, n_blocks);

        arma::mat result_call(n_blocks, 2);
        result_call.col(0) = arma::cumsum(A_call) / range;
        result_call.col(1) = arma::sqrt(((arma::cumsum(A2_call) / range) - arma::pow(result_call.col(0), 2)) / range);

        arma::mat result_put(n_blocks, 2);
        result_put.col(0) = arma::cumsum(A_put) / range;
        result_put.col(1) = arma::sqrt(((arma::cumsum(A2_put) / range) - arma::pow(result_put.col(0), 2)) / range);

        // save data

        file.open("data/03.1.1-call.csv");
        file << "# Computed using " << n_throws << " throws and " << n_blocks << " blocks" << std::endl;
        file << "value,value err" << std::endl;
        result_call.save(file, arma::file_type::csv_ascii);
        file.close();

        file.open("data/03.1.1-put.csv");
        file << "# Computed using " << n_throws << " throws and " << n_blocks << " blocks" << std::endl;
        file << "value,value err" << std::endl;
        result_put.save(file, arma::file_type::csv_ascii);
        file.close();
    }

    /* 03.1.2 */

    std::cout << "03.1.2" << std::endl;

    {
        const uint time_steps = 1e2;
        const double delta_t = param_t / time_steps;

        const uint n_throws = 1e5,
                   n_blocks = 1e2,
                   block_size = n_throws / n_blocks;

        arma::vec A_call(n_blocks, arma::fill::zeros),
            A2_call(n_blocks),
            A_put(n_blocks, arma::fill::zeros),
            A2_put(n_blocks);

        std::cout << "  => Computing values using " << n_throws << " throws and " << n_blocks << " blocks" << std::endl;

        // compute
        for (arma::uword block{}; block < n_blocks; ++block) {
            for (uint _{}; _ < block_size; ++_) {
                double S_i = param_s_0;
                for (uint _ = param_t_0; _ < time_steps; ++_) {
                    S_i = S_i * std::exp((param_r - 0.5 * std::pow(param_sigma, 2)) * delta_t + param_sigma * rnd.gauss(0, 1) * std::sqrt(delta_t));
                }
                A_call(block) += std::exp(-param_r * param_t) * std::max(0., S_i - param_k);
                A_put(block) += std::exp(-param_r * param_t) * std::max(0., param_k - S_i);
            }

            A_call(block) /= block_size;
            A2_call(block) = std::pow(A_call(block), 2);

            A_put(block) /= block_size;
            A2_put(block) = std::pow(A_put(block), 2);
        }

        // extract values and error

        const auto range = arma::regspace(1, n_blocks);

        arma::mat result_call(n_blocks, 2);
        result_call.col(0) = arma::cumsum(A_call) / range;
        result_call.col(1) = arma::sqrt(((arma::cumsum(A2_call) / range) - arma::pow(result_call.col(0), 2)) / range);

        arma::mat result_put(n_blocks, 2);
        result_put.col(0) = arma::cumsum(A_put) / range;
        result_put.col(1) = arma::sqrt(((arma::cumsum(A2_put) / range) - arma::pow(result_put.col(0), 2)) / range);

        // save data

        file.open("data/03.1.2-call.csv");
        file << "# Computed using " << n_throws << " throws and " << n_blocks << " blocks" << std::endl;
        file << "value,value err" << std::endl;
        result_call.save(file, arma::file_type::csv_ascii);
        file.close();

        file.open("data/03.1.2-put.csv");
        file << "# Computed using " << n_throws << " throws and " << n_blocks << " blocks" << std::endl;
        file << "value,value err" << std::endl;
        result_put.save(file, arma::file_type::csv_ascii);
        file.close();
    }

    /* */

    std::cout << "---\nEND\n---\n " << std::endl;
    return 0;
}
