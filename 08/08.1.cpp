/**
 * @file 08.1.cpp
 * @author Paolo Galli (paolo.galli6@studenti.unimi.it)
 * @brief Exercise 08.1
 * @date A.A. 2022/2023
 */

#define EXERCISE_N "exercise 08.1"

#include <armadillo>
#include <array>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <string>

#include "enumerate.hpp"
#include "random.hpp"

class PSI {
   public:
    double get_sigma() const { return _sigma; };
    double get_mu() const { return _mu; };

    void set_sigma(const double sigma) { _sigma = sigma; };
    void set_mu(const double mu) { _mu = mu; };

    double compute_value(const double position) const {
        return std::exp(-std::pow(position - _mu, 2) / (2 * std::pow(_sigma, 2))) +
               std::exp(-std::pow(position + _mu, 2) / (2 * std::pow(_sigma, 2)));
    };

    double compute_square_modulus(const double position) const {
        return std::pow(compute_value(position), 2);
    };

    double compute_second_derivative(const double position) const {
        return std::exp(-std::pow(position - _mu, 2) / (2 * std::pow(_sigma, 2))) * (std::pow(position - _mu, 2) / std::pow(_sigma, 4) - 1 / std::pow(_sigma, 2)) +
               std::exp(-std::pow(position + _mu, 2) / (2 * std::pow(_sigma, 2))) * (std::pow(position + _mu, 2) / std::pow(_sigma, 4) - 1 / std::pow(_sigma, 2));
    };

   private:
    double _position = 0,
           _sigma = 1,
           _mu = 0;
};

class Hamiltonian {
   public:
    Hamiltonian(PSI& psi) : _psi(psi) {}

    double compute(const double position) const {
        const double kinetic = -0.5 * _psi.compute_second_derivative(position) / _psi.compute_value(position),
                     potential = std::pow(position, 4) - 2.5 * std::pow(position, 2);
        return kinetic + potential;
    };

   private:
    const PSI& _psi;
};

int main() {
    std::cout << "\n---\nNumerical Simulation Laboratory: " << EXERCISE_N << "\n---" << std::endl;

    // random number generator
    Random rnd{42};

    // other global vars
    std::ofstream file{};

    /* */

    PSI psi{};
    Hamiltonian hamiltonian{psi};

    const uint n_throws = 1e6,
               n_blocks = 1e3,
               block_size = n_throws / n_blocks;

    const double position_multiplier = 4.3;

    const double sigma_values[] = {0.4, 0.8, 1.2},
                 mu_values[] = {0, 0.7, 1.4};

    uint iteration{};
    std::cout << "  => Computing values for different parameters using " << n_throws << " throws and " << n_blocks << " blocks" << std::endl;
    for (auto sigma : sigma_values) {
        for (auto mu : mu_values) {
            std::cout << "     => [" << iteration + 1 << "/" << std::size(sigma_values) * std::size(mu_values) << "] Computing values for sigma = " << sigma << ", mu = " << mu << std::endl;

            psi.set_sigma(sigma);
            psi.set_mu(mu);

            double position = 0;
            arma::vec H(n_blocks, arma::fill::zeros),
                H2(n_blocks);

            file.open("data/08.1-positions-" + std::to_string(iteration) + ".csv");
            file << "# Parameters: sigma = " << sigma << ", mu = " << mu << std::endl;
            file << "position" << std::endl;
            for (arma::uword block{}; block < n_blocks; ++block) {
                if (block % (n_blocks / 100) == 0) {
                    std::cout << "        => Progression: " << std::ceil(((double)block + 1) / n_blocks * 100) << "%\r" << std::flush;
                }
                uint attempted{}, accepted{};
                for (uint _{}; _ < block_size; ++_) {
                    ++attempted;
                    // propose a new position
                    double position_new = position + position_multiplier * (rnd.uniform() - 0.5);
                    // check if we accept the new position
                    double acceptance = std::min(1., psi.compute_square_modulus(position_new) / psi.compute_square_modulus(position));
                    if (acceptance == 1 || rnd.uniform() < acceptance) {
                        ++accepted;
                        position = position_new;
                    }
                    file << position << std::endl;
                    H(block) += hamiltonian.compute(position);
                }
                H(block) /= block_size;
                H2(block) = std::pow(H(block), 2);
            }
            file.close();
            std::cout << "\33[2K\r" << "\33[1F\r" << "\33[2K\r" << std::flush;

            const auto range = arma::regspace(1, n_blocks);
            arma::mat result(n_blocks, 2);
            result.col(0) = arma::cumsum(H) / range;
            result.col(1) = arma::sqrt(((arma::cumsum(H2) / range) - arma::pow(result.col(0), 2)) / range);

            file.open("data/08.1-hamiltonian-" + std::to_string(iteration) + ".csv");
            file << "# Computed using " << n_throws << " throws and " << n_blocks << " blocks" << std::endl;
            file << "# Parameters: sigma = " << sigma << ", mu = " << mu << std::endl;
            file << "hamiltonian,hamiltonian err" << std::endl;
            result.save(file, arma::file_type::csv_ascii);
            file.close();

            ++iteration;
        }
    }

    /* */

    std::cout << "---\nEND\n---\n " << std::endl;
    return 0;
}
