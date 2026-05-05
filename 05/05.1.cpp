/**
 * @file 05.1.cpp
 * @author Paolo Galli (paolo.galli6@studenti.unimi.it)
 * @brief Exercise 05.1
 * @date A.A. 2022/2023
 */

#define EXERCISE_N "exercise 05.1"

#include <armadillo>
#include <array>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <string>

#include "enumerate.hpp"
#include "random.hpp"

/**
 * @brief Get r (spherical coordinates) from cartesian coordinates
 * @param pos position in cartesian coordinates
 */
double r_from_xyz(const arma::vec pos) {
    return std::sqrt(std::pow(pos(0), 2) + std::pow(pos(1), 2) + std::pow(pos(2), 2));
}

/**
from the ground state wave function (psi_100)
 * @param pos position in cartesian coordinates
 */
double probability_100(const arma::vec pos) {
    return M_1_PI * std::exp(-2 * r_from_xyz(pos));
}

/**
 * @brief Get the p(x) from one of the three 2p excited state (psi_210)
 * @param pos position in cartesian coordinates
 */
double probability_210(const arma::vec pos) {
    return std::pow(pos.at(2), 2) / 32 * M_1_PI * std::exp(-r_from_xyz(pos));
}

int main() {
    std::cout << "\n---\nNumerical Simulation Laboratory: " << EXERCISE_N << "\n---" << std::endl;

    // random number generator
    Random rnd{42};

    // other global vars
    std::ofstream file{};
    const uint n_throws = 1e7,
               n_blocks = 1e3,
               block_size = n_throws / n_blocks,
               equilibration_steps = 300;
    const double max_ground = 1.3,
                 max_2p = 3;
    const std::array<arma::vec, 8> start_positions{{arma::vec{0.5, 0.5, 0.5},
                                                    arma::vec{0.8, 0.8, 0.8},
                                                    arma::vec{1.2, 1.2, 1.2},
                                                    arma::vec{1.8, 1.8, 1.8},
                                                    arma::vec{3, 3, 3},
                                                    arma::vec{8, 8, 8},
                                                    arma::vec{12, 12, 12},
                                                    arma::vec{20, 20, 20}}};  // sphercal simmetry

    /* 05.1.0 */

    std::cout << "05.1.0: compute data for choose correct equilibration" << std::endl;

    {
        const uint n_graph_per_start_position = 25,
                   n_steps = 500;

        // equilibration ground state

        {
            std::cout << "  => Computing ground state" << std::endl;

            if (!std::filesystem::exists("data/5.1-100-equilibrate"))
                std::filesystem::create_directory("data/5.1-100-equilibrate");

            for (auto [pos_idx, start_position] : enumerate(start_positions)) {
                std::cout << "     => Start position " << pos_idx + 1 << " of " << start_positions.size() << std::endl;
                if (!std::filesystem::exists("data/5.1-100-equilibrate/" + std::to_string(pos_idx)))
                    std::filesystem::create_directory("data/5.1-100-equilibrate/" + std::to_string(pos_idx));
                for (uint graph{}; graph < n_graph_per_start_position; ++graph) {
                    std::cerr << "\r        Config " << graph + 1 << " of " << n_graph_per_start_position << std::flush;
                    std::ofstream file{"data/5.1-100-equilibrate/" + std::to_string(pos_idx) + "/" + std::to_string(graph) + ".csv"};
                    file << "step,r" << std::endl;
                    arma::vec position(start_position);
                    file << 0 << "," << r_from_xyz(position) << std::endl;
                    for (uint step{}; step < n_steps; ++step) {
                        const arma::vec new_position{rnd.uniform<double>(position(0) - max_ground, position(0) + max_ground),
                                                     rnd.uniform<double>(position(1) - max_ground, position(1) + max_ground),
                                                     rnd.uniform<double>(position(2) - max_ground, position(2) + max_ground)};
                        if (rnd.uniform() <= std::min(1., probability_100(new_position) / probability_100(position)))
                            position = new_position;
                        file << step + 1 << "," << r_from_xyz(position) << std::endl;
                    }
                }
                std::cout << std::endl;
            }
        }

        // equilibration 2p state

        {
            std::cout << "  => Computing 2p state" << std::endl;

            if (!std::filesystem::exists("data/5.1-210-equilibrate"))
                std::filesystem::create_directory("data/5.1-210-equilibrate");

            for (auto [pos_idx, start_position] : enumerate(start_positions)) {
                std::cout << "     => Start position " << pos_idx + 1 << " of " << start_positions.size() << std::endl;
                if (!std::filesystem::exists("data/5.1-210-equilibrate/" + std::to_string(pos_idx)))
                    std::filesystem::create_directory("data/5.1-210-equilibrate/" + std::to_string(pos_idx));
                for (uint graph{}; graph < n_graph_per_start_position; ++graph) {
                    std::cerr << "\r        Config " << graph + 1 << " of " << n_graph_per_start_position << std::flush;
                    std::ofstream file{"data/5.1-210-equilibrate/" + std::to_string(pos_idx) + "/" + std::to_string(graph) + ".csv"};
                    file << "step,r" << std::endl;
                    arma::vec position(start_position);
                    file << 0 << "," << r_from_xyz(position) << std::endl;
                    for (uint step{}; step < n_steps; ++step) {
                        const arma::vec new_position{rnd.uniform<double>(position(0) - max_2p, position(0) + max_2p),
                                                     rnd.uniform<double>(position(1) - max_2p, position(1) + max_2p),
                                                     rnd.uniform<double>(position(2) - max_2p, position(2) + max_2p)};
                        if (rnd.uniform() <= std::min(1., probability_210(new_position) / probability_210(position)))
                            position = new_position;
                        file << step + 1 << "," << r_from_xyz(position) << std::endl;
                    }
                }
                std::cout << std::endl;
            }
        }
    }

    /* 05.1.1 */

    std::cout << "05.1.1: ground state" << std::endl;

    {
        arma::vec A(n_blocks, arma::fill::zeros),
            A2(n_blocks),
            rej(n_blocks, arma::fill::zeros);

        std::cout << "  => Computing values using " << n_throws << " throws and " << n_blocks << " blocks" << std::endl;

        // equilibration

        arma::vec start_position(start_positions[2]);
        for (uint _{}; _ < equilibration_steps; ++_) {
            const arma::vec new_position{rnd.uniform<double>(start_position(0) - max_ground, start_position(0) + max_ground),
                                         rnd.uniform<double>(start_position(1) - max_ground, start_position(1) + max_ground),
                                         rnd.uniform<double>(start_position(2) - max_ground, start_position(2) + max_ground)};
            if (rnd.uniform() <= std::min(1., probability_100(new_position) / probability_100(start_position)))
                start_position = new_position;
        }

        // compute

        file.open("data/05.1-100-pos.csv");
        file << "step,x,y,z" << std::endl;
        for (arma::uword block{}; block < n_blocks; ++block) {
            arma::vec position(start_position);
            for (uint step{}; step < block_size; ++step) {
                const arma::vec new_position{rnd.uniform<double>(position(0) - max_ground, position(0) + max_ground),
                                             rnd.uniform<double>(position(1) - max_ground, position(1) + max_ground),
                                             rnd.uniform<double>(position(2) - max_ground, position(2) + max_ground)};
                if (rnd.uniform() <= std::min(1., probability_100(new_position) / probability_100(position)))
                    position = new_position;
                else
                    ++rej(block);
                A(block) += r_from_xyz(position);
                if (step % 100 == 0)
                    file << step + 1 << "," << position.at(0) << "," << position.at(1) << "," << position.at(2) << std::endl;
            }
            A(block) /= block_size;
            A2(block) = std::pow(A(block), 2);
        }
        file.close();

        std::cout << "     Rejected: " << arma::mean(rej) / block_size * 100 << "%" << std::endl;

        // extract values and error
        const auto range = arma::regspace(1, n_blocks);
        arma::mat result(n_blocks, 2);
        result.col(0) = arma::cumsum(A) / range;
        result.col(1) = arma::sqrt(((arma::cumsum(A2) / range) - arma::pow(result.col(0), 2)) / range);

        // save data

        file.open("data/05.1-100.csv");
        file << "# Computed using " << n_throws << " throws and " << n_blocks << " blocks" << std::endl;
        file << "r,r err" << std::endl;
        result.save(file, arma::file_type::csv_ascii);
        file.close();
    }

    /* 05.1.2 */

    std::cout << "05.1.2: 2p state" << std::endl;

    {
        arma::vec A(n_blocks, arma::fill::zeros),
            A2(n_blocks),
            rej(n_blocks, arma::fill::zeros);

        std::cout << "  => Computing values using " << n_throws << " throws and " << n_blocks << " blocks" << std::endl;

        // equilibration

        arma::vec start_position(start_positions[2]);
        for (uint _{}; _ < equilibration_steps; ++_) {
            const arma::vec new_position{rnd.uniform<double>(start_position(0) - max_2p, start_position(0) + max_2p),
                                         rnd.uniform<double>(start_position(1) - max_2p, start_position(1) + max_2p),
                                         rnd.uniform<double>(start_position(2) - max_2p, start_position(2) + max_2p)};
            if (rnd.uniform() <= std::min(1., probability_210(new_position) / probability_210(start_position)))
                start_position = new_position;
        }

        // compute

        file.open("data/05.1-210-pos.csv");
        file << "step,x,y,z" << std::endl;
        for (arma::uword block{}; block < n_blocks; ++block) {
            arma::vec position(start_position);
            for (uint step{}; step < block_size; ++step) {
                const arma::vec new_position{rnd.uniform<double>(position(0) - max_2p, position(0) + max_2p),
                                             rnd.uniform<double>(position(1) - max_2p, position(1) + max_2p),
                                             rnd.uniform<double>(position(2) - max_2p, position(2) + max_2p)};
                if (rnd.uniform() <= std::min(1., probability_210(new_position) / probability_210(position)))
                    position = new_position;
                else
                    ++rej(block);
                A(block) += r_from_xyz(position);
                if (step % 100 == 0)
                    file << step + 1 << "," << position.at(0) << "," << position.at(1) << "," << position.at(2) << std::endl;
            }
            A(block) /= block_size;
            A2(block) = std::pow(A(block), 2);
        }
        file.close();

        std::cout << "     Rejected: " << arma::mean(rej) / block_size * 100 << "%" << std::endl;

        // extract values and error
        const auto range = arma::regspace(1, n_blocks);
        arma::mat result(n_blocks, 2);
        result.col(0) = arma::cumsum(A) / range;
        result.col(1) = arma::sqrt(((arma::cumsum(A2) / range) - arma::pow(result.col(0), 2)) / range);

        // save data

        file.open("data/05.1-210.csv");
        file << "# Computed using " << n_throws << " throws and " << n_blocks << " blocks" << std::endl;
        file << "r,r err" << std::endl;
        result.save(file, arma::file_type::csv_ascii);
        file.close();
    }

    /* 05.1.3 */

    std::cout << "05.1.3: ground state (multivariate normal transition probability)" << std::endl;

    {
        arma::vec A(n_blocks, arma::fill::zeros),
            A2(n_blocks),
            rej(n_blocks, arma::fill::zeros);

        std::cout << "  => Computing values using " << n_throws << " throws and " << n_blocks << " blocks" << std::endl;

        // equilibration

        arma::vec start_position(start_positions[2]);
        for (uint _{}; _ < equilibration_steps; ++_) {
            const arma::vec new_position{rnd.gauss(start_position(0), max_ground - 0.5),
                                         rnd.gauss(start_position(1), max_ground - 0.5),
                                         rnd.gauss(start_position(2), max_ground - 0.5)};
            if (rnd.uniform() <= std::min(1., probability_100(new_position) / probability_100(start_position)))
                start_position = new_position;
        }

        // compute

        file.open("data/05.1-100-mv-pos.csv");
        file << "step,x,y,z" << std::endl;
        for (arma::uword block{}; block < n_blocks; ++block) {
            arma::vec position(start_position);
            for (uint step{}; step < block_size; ++step) {
                const arma::vec new_position{rnd.gauss(position(0), max_ground - 0.5),
                                             rnd.gauss(position(1), max_ground - 0.5),
                                             rnd.gauss(position(2), max_ground - 0.5)};
                if (rnd.uniform() <= std::min(1., probability_100(new_position) / probability_100(position)))
                    position = new_position;
                else
                    ++rej(block);
                A(block) += r_from_xyz(position);
                if (step % 100 == 0)
                    file << step + 1 << "," << position.at(0) << "," << position.at(1) << "," << position.at(2) << std::endl;
            }
            A(block) /= block_size;
            A2(block) = std::pow(A(block), 2);
        }
        file.close();

        std::cout << "     Rejected: " << arma::mean(rej) / block_size * 100 << "%" << std::endl;

        // extract values and error
        const auto range = arma::regspace(1, n_blocks);
        arma::mat result(n_blocks, 2);
        result.col(0) = arma::cumsum(A) / range;
        result.col(1) = arma::sqrt(((arma::cumsum(A2) / range) - arma::pow(result.col(0), 2)) / range);

        // save data

        file.open("data/05.1-100-mv.csv");
        file << "# Computed using " << n_throws << " throws and " << n_blocks << " blocks" << std::endl;
        file << "r,r err" << std::endl;
        result.save(file, arma::file_type::csv_ascii);
        file.close();
    }

    /* 05.1.4 */

    std::cout << "05.1.4: 2p state (multivariate normal transition probability)" << std::endl;

    {
        arma::vec A(n_blocks, arma::fill::zeros),
            A2(n_blocks),
            rej(n_blocks, arma::fill::zeros);

        std::cout << "  => Computing values using " << n_throws << " throws and " << n_blocks << " blocks" << std::endl;

        // equilibration

        arma::vec start_position(start_positions[2]);
        for (uint _{}; _ < equilibration_steps; ++_) {
            const arma::vec new_position{rnd.gauss(start_position(0), max_2p - 1),
                                         rnd.gauss(start_position(1), max_2p - 1),
                                         rnd.gauss(start_position(2), max_2p - 1)};
            if (rnd.uniform() <= std::min(1., probability_210(new_position) / probability_210(start_position)))
                start_position = new_position;
        }

        // compute

        file.open("data/05.1-210-mv-pos.csv");
        file << "step,x,y,z" << std::endl;
        for (arma::uword block{}; block < n_blocks; ++block) {
            arma::vec position(start_position);
            for (uint step{}; step < block_size; ++step) {
                const arma::vec new_position{rnd.gauss(position(0), max_2p - 1),
                                             rnd.gauss(position(1), max_2p - 1),
                                             rnd.gauss(position(2), max_2p - 1)};
                if (rnd.uniform() <= std::min(1., probability_210(new_position) / probability_210(position)))
                    position = new_position;
                else
                    ++rej(block);
                A(block) += r_from_xyz(position);
                if (step % 100 == 0)
                    file << step + 1 << "," << position.at(0) << "," << position.at(1) << "," << position.at(2) << std::endl;
            }
            A(block) /= block_size;
            A2(block) = std::pow(A(block), 2);
        }
        file.close();

        std::cout << "     Rejected: " << arma::mean(rej) / block_size * 100 << "%" << std::endl;

        // extract values and error
        const auto range = arma::regspace(1, n_blocks);
        arma::mat result(n_blocks, 2);
        result.col(0) = arma::cumsum(A) / range;
        result.col(1) = arma::sqrt(((arma::cumsum(A2) / range) - arma::pow(result.col(0), 2)) / range);

        // save data

        file.open("data/05.1-210-mv.csv");
        file << "# Computed using " << n_throws << " throws and " << n_blocks << " blocks" << std::endl;
        file << "r,r err" << std::endl;
        result.save(file, arma::file_type::csv_ascii);
        file.close();
    }

    /* */

    std::cout << "---\nEND\n---\n " << std::endl;
    return 0;
}
