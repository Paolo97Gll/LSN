/**
 * @file 01.1.cpp
 * @author Paolo Galli (paolo.galli6@studenti.unimi.it)
 * @brief Exercise 01.1
 * @date A.A. 2022/2023
 */

#define EXERCISE_N "exercise 01.1"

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

    /* 01.1.1, 01.1.2 */

    std::cout << "01.1.1, 01.1.2" << std::endl;

    {
        const uint n_throws = 1e5,
                   n_blocks = 1e2,
                   block_size = n_throws / n_blocks;

        arma::vec A_mean(n_blocks, arma::fill::zeros),
            A2_mean(n_blocks),
            A_std(n_blocks, arma::fill::zeros),
            A2_std(n_blocks);

        std::cout << "  => Computing values using " << n_throws << " throws and " << n_blocks << " blocks" << std::endl;

        // compute
        for (arma::uword block{}; block < n_blocks; ++block) {
            for (uint _{}; _ < block_size; ++_) {
                const double rnd_value = rnd.uniform();
                A_mean(block) += rnd_value;
                A_std(block) += std::pow(rnd_value - 0.5, 2);
            }

            A_mean(block) /= block_size;
            A2_mean(block) = std::pow(A_mean(block), 2);

            A_std(block) /= block_size;
            A2_std(block) = std::pow(A_std(block), 2);
        }

        // extract values and error

        const auto range = arma::regspace(1, n_blocks);

        arma::mat result_mean(n_blocks, 2);
        result_mean.col(0) = arma::cumsum(A_mean) / range;
        result_mean.col(1) = arma::sqrt(((arma::cumsum(A2_mean) / range) - arma::pow(result_mean.col(0), 2)) / range);

        arma::mat result_std(n_blocks, 2);
        result_std.col(0) = arma::cumsum(A_std) / range;
        result_std.col(1) = arma::sqrt(((arma::cumsum(A2_std) / range) - arma::pow(result_std.col(0), 2)) / range);

        // save data

        file.open("data/01.1-mean.csv");
        file << "# Computed using " << n_throws << " throws and " << n_blocks << " blocks" << std::endl;
        file << "mean,mean err" << std::endl;
        result_mean.save(file, arma::file_type::csv_ascii);
        file.close();

        file.open("data/01.1-std.csv");
        file << "# Computed using " << n_throws << " throws and " << n_blocks << " blocks" << std::endl;
        file << "std,std err" << std::endl;
        result_std.save(file, arma::file_type::csv_ascii);
        file.close();
    }

    /* 01.1.3 */

    std::cout << "01.1.3" << std::endl;

    {
        const uint n_repetitions = 1e2,
                   n_throws_per_repetition = 1e4,
                   interval_number = 1e2,
                   n_throws_per_interval = n_throws_per_repetition / interval_number;

        arma::vec A(n_repetitions),
            A2(n_repetitions);

        std::cout << "  => Computing values using " << n_repetitions << " repetitions, with " << n_throws_per_repetition << " throws per repetition and " << interval_number << " intervals" << std::endl;

        // compute
        for (arma::uword repetition{}; repetition < n_repetitions; ++repetition) {
            arma::vec numbers(interval_number, arma::fill::zeros);
            for (uint _{}; _ < n_throws_per_repetition; ++_) ++numbers(rnd.uniform<int>(0, interval_number));
            A(repetition) = arma::accu(numbers.for_each(
                [](arma::mat::elem_type& val) {
                    val = std::pow(val - n_throws_per_interval, 2) / n_throws_per_interval;
                }));
            A2(repetition) = std::pow(A(repetition), 2);
        }

        // extract values and error
        const auto range = arma::regspace(1, n_repetitions);
        arma::mat result(n_repetitions, 3);
        result.col(0) = A;
        result.col(1) = arma::cumsum(A) / range;
        result.col(2) = arma::sqrt(((arma::cumsum(A2) / range) - arma::pow(result.col(1), 2)) / range);

        // save data
        file.open("data/01.1-chi2.csv");
        file << "# Computed using " << n_repetitions << " repetitions, with " << n_throws_per_repetition << " throws per repetition and " << interval_number << " intervals" << std::endl;
        file << "chi2,chi2_cum,chi2_cum err" << std::endl;
        result.save(file, arma::file_type::csv_ascii);
        file.close();
    }

    /* */

    std::cout << "---\nEND\n---\n " << std::endl;
    return 0;
}
