/**
 * @file 08.2.cpp
 * @author Paolo Galli (paolo.galli6@studenti.unimi.it)
 * @brief Exercise 08.2
 * @date A.A. 2022/2023
 */

#define EXERCISE_N "exercise 08.2"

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
    psi.set_sigma(0.5);
    psi.set_mu(1);
    Hamiltonian hamiltonian{psi};

    const uint n_throws = 1e6,
               n_blocks = 1e3,
               block_size = n_throws / n_blocks,
               equilibraton_steps = 1e3;

    const double temperature_multiplier = 0.995,
                 position_multiplier = 6,
                 sigma_multiplier = 0.5,
                 mu_multiplier = 0.5,
                 parameter_error = 0.01;

    double position = 0,
           temperature = 2,
           sigma_best, sigma_old,
           mu_best, mu_old,
           H_best, H_best_err, H_old, H_new, H_err;

    // initialize the old values
    sigma_old = psi.get_sigma();
    mu_old = psi.get_mu();

    // compute initial energy
    H_old = 0;
    std::cout << "  => Computing initial energy" << std::endl;
    for (uint step{}; step < equilibraton_steps; ++step) {
        if (step % (equilibraton_steps / 100) == 0) {
            std::cout << "     => Progression: " << std::ceil(((double)step + 1) / equilibraton_steps * 100) << "%\r" << std::flush;
        }
        // propose a new position
        double position_new = position + position_multiplier * (rnd.uniform() - 0.5);
        // check if we accept the new position
        double acceptance = std::min(1., psi.compute_square_modulus(position_new) / psi.compute_square_modulus(position));
        if (acceptance == 1 || rnd.uniform() < acceptance) {
            position = position_new;
        }
        H_old += hamiltonian.compute(position);
    }
    std::cout << "\33[2K\r" << "\33[1F\r" << "\33[2K\r" << std::flush;
    H_old /= equilibraton_steps;
    H_best = H_old;
    H_best_err = 0;
    sigma_best = psi.get_sigma();
    mu_best = psi.get_mu();

    // simulation loop
    std::cout << "  => Starting simulation loop using " << n_throws << " throws and " << n_blocks << " blocks" << std::endl;
    file.open("data/08.2-results.csv");
    file << "beta,sigma,mu,H,H_err" << std::endl;
    double beta = 1. / temperature;
    uint iteration{};
    while (sigma_multiplier / (2 * beta) > parameter_error && mu_multiplier / (2 * beta) > parameter_error) {
        ++iteration;
        std::cout << "     => [" << iteration << "] Beta: " << beta << ", extraction range: sigma = " << sigma_multiplier / (2 * beta) << ", mu = " << mu_multiplier / (2 * beta) << std::endl;
        // propose new parameters for the trial wave function
        psi.set_sigma(sigma_old + sigma_multiplier * (rnd.uniform() - 0.5) / beta);
        psi.set_mu(mu_old + mu_multiplier * (rnd.uniform() - 0.5) / beta);
        std::cout << "        New proposed parameters: sigma = " << psi.get_sigma() << ", mu = " << psi.get_mu() << "\r" << std::endl;
        // compute the new energy with the new parameters
        arma::vec H(n_blocks, arma::fill::zeros),
            H2(n_blocks);
        std::cout << "        Computing energy" << std::endl;
        for (arma::uword block{}; block < n_blocks; ++block) {
            if (block % (n_blocks / 100) == 0) {
                std::cout << "        => Progression: " << std::ceil(((double)block + 1) / n_blocks * 100) << "%\r" << std::flush;
            }
            for (uint _{}; _ < block_size; ++_) {
                // propose a new position
                double position_new = position + position_multiplier * (rnd.uniform() - 0.5);
                // check if we accept the new position
                double acceptance = std::min(1., psi.compute_square_modulus(position_new) / psi.compute_square_modulus(position));
                if (acceptance == 1 || rnd.uniform() < acceptance) {
                    position = position_new;
                }
                H(block) += hamiltonian.compute(position);
            }
            H(block) /= block_size;
            H2(block) = std::pow(H(block), 2);
        }
        std::cout << "\33[2K\r" << std::flush;
        H_new = arma::sum(H) / n_blocks;
        H_err = std::sqrt((arma::sum(H2) / n_blocks - std::pow(H_new, 2)) / n_blocks);
        // check if we accept the new parameters for the trial wave function
        double acceptance = std::min(1., std::exp(-beta * (H_new - H_old)));
        if (acceptance == 1 || rnd.uniform() < acceptance) {
            sigma_old = psi.get_sigma();
            mu_old = psi.get_mu();
            H_old = H_new;
        } else {
            psi.set_sigma(sigma_old);
            psi.set_mu(mu_old);
        }
        file << beta << "," << psi.get_sigma() << "," << psi.get_mu() << "," << H_old << "," << H_err << std::endl;
        // update best parameters
        if (H_old < H_best) {
            H_best = H_old;
            H_best_err = H_err;
            sigma_best = psi.get_sigma();
            mu_best = psi.get_mu();
        }
        // update temperature
        temperature *= temperature_multiplier;
        beta = 1. / temperature;
        std::cout << "\33[2K\r" << "\33[1F\r" << "\33[2K\r" << "\33[1F\r" << "\33[2K\r" << "\33[1F\r" << "\33[2K\r" << std::flush;
    }
    file.close();
    std::cout << "     => Best parameters found: sigma = " << sigma_best << ", mu = " << mu_best << ", H = " << H_best << " ± " << H_best_err << std::endl;

    // compute the energy with the best parameters
    std::cout << "  => Computing energy with best parameters using " << n_throws << " throws and " << n_blocks << " blocks" << std::endl;
    psi.set_sigma(sigma_best);
    psi.set_mu(mu_best);
    arma::vec H(n_blocks, arma::fill::zeros),
        H2(n_blocks);
    file.open("data/08.2-best-positions.csv");
    file << "# Parameters: sigma = " << sigma_best << ", mu = " << mu_best << std::endl;
    file << "position" << std::endl;
    for (arma::uword block{}; block < n_blocks; ++block) {
        if (block % (n_blocks / 100) == 0) {
            std::cout << "        => Progression: " << std::ceil(((double)block + 1) / n_blocks * 100) << "%\r" << std::flush;
        }
        for (uint _{}; _ < block_size; ++_) {
            // propose a new position
            double position_new = position + position_multiplier * (rnd.uniform() - 0.5);
            // check if we accept the new position
            double acceptance = std::min(1., psi.compute_square_modulus(position_new) / psi.compute_square_modulus(position));
            if (acceptance == 1 || rnd.uniform() < acceptance) {
                position = position_new;
            }
            file << position << std::endl;
            H(block) += hamiltonian.compute(position);
        }
        H(block) /= block_size;
        H2(block) = std::pow(H(block), 2);
    }
    std::cout << "\33[2K\r" << std::flush;
    file.close();
    const auto range = arma::regspace(1, n_blocks);
    arma::mat result(n_blocks, 2);
    result.col(0) = arma::cumsum(H) / range;
    result.col(1) = arma::sqrt(((arma::cumsum(H2) / range) - arma::pow(result.col(0), 2)) / range);
    file.open("data/08.2-best.csv");
    file << "# Computed using " << n_throws << " throws and " << n_blocks << " blocks" << std::endl;
    file << "# Best parameters: sigma = " << sigma_best << ", mu = " << mu_best << std::endl;
    file << "hamiltonian,hamiltonian err" << std::endl;
    result.save(file, arma::file_type::csv_ascii);
    file.close();

    /* */

    std::cout << "---\nEND\n---\n " << std::endl;
    return 0;
}
