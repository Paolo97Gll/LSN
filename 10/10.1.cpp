/**
 * @file 10.1.cpp
 * @author Paolo Galli (paolo.galli6@studenti.unimi.it)
 * @brief Exercise 10.1
 * @date A.A. 2022/2023
 */

#define EXERCISE_N "exercise 10.1"

#include <mpi.h>

#include <fstream>
#include <iostream>
#include <string>

#include "random.hpp"
#include "tsp.hpp"

int main(int argc, char* argv[]) {
    MPI_Init(&argc, &argv);

    int mpi_size, mpi_rank;
    const int mpi_root_rank = 0;
    MPI_Comm_size(MPI_COMM_WORLD, &mpi_size);
    MPI_Comm_rank(MPI_COMM_WORLD, &mpi_rank);

    if (mpi_root_rank == mpi_rank) {
        std::cout << "\n---\nNumerical Simulation Laboratory: " << EXERCISE_N << "\n---" << std::endl;
        std::cout << "Running with " << mpi_size << " processes" << std::endl;
    }

    std::ofstream file;

    const unsigned int n_cities = 34,
                       n_migration_gens = 10;
    const std::vector<unsigned int> n_chromosomes_list{50, 200, 1000},
        n_generations_list{1000, 700, 500};
    const std::map<const std::string, const InitType> init_list = {{"Circle_Border", InitType::CIRCLE_BORDER}, {"Inside_Square", InitType::INSIDE_SQUARE}};
    const std::map<const std::string, const Metric> metric_list = {{"Cartesian_Manhattan", Metric::CARTESIAN_MANHATTAN}, {"Cartesian_Euclidean", Metric::CARTESIAN_EUCLIDEAN}};

    if (n_chromosomes_list.size() != n_generations_list.size()) {
        if (mpi_root_rank == mpi_rank) std::cerr << "Error: the size of n_chromosomes_list and n_generations_list must be the same!" << std::endl;
        return 1;
    }

    for (unsigned int i{}; i < n_chromosomes_list.size(); ++i) {
        const unsigned int n_chromosomes = n_chromosomes_list[i];
        const unsigned int n_generations = n_generations_list[i];
        for (const auto& init_pair : init_list) {
            for (const auto& metric_pair : metric_list) {
                const auto& [init_name, init_type] = init_pair;
                const auto& [metric_name, metric] = metric_pair;
                const std::string base_filename = "10.1-" + std::to_string(n_chromosomes) + "-" + std::to_string(n_cities) + "-" + std::to_string(n_generations) + "-" + init_name + "-" + metric_name;

                // run the genetic algorithm
                if (mpi_root_rank == mpi_rank) std::cout << "  => Running a genetic algorithm with " << n_chromosomes << " chromosomes, " << n_cities << " cities and " << n_generations << " generations using " << init_name << " initialization and " << metric_name << " metric" << std::endl;
                Random rnd{42};  // same seed for all processes to ensure the same initial population
                TSP_GA tsp{rnd, n_chromosomes, n_cities, init_type};
                rnd.reload(42 + mpi_rank + 1);  // different seed for each process to ensure different random mutations
                file.open("data/" + base_filename + "-" + std::to_string(mpi_rank) + ".csv");
                file << "generation,best_length,first_half_avg_length" << std::endl;
                unsigned int exchange_counter{};
                for (unsigned int generation{}; generation < n_generations + 1; ++generation) {
                    // exchange best solutions between processes every n_migration_gens generations
                    if (0 == (generation + 1) % n_migration_gens) {
                        for (int _{}; _ < mpi_size / 2; ++_) {
                            ++exchange_counter;
                            int rank_1, rank_2;
                            if (mpi_root_rank == mpi_rank) {
                                rank_1 = rnd.uniform<int>(0, mpi_size);
                                do {
                                    rank_2 = rnd.uniform<int>(0, mpi_size);
                                } while (rank_2 == rank_1);
                            }
                            MPI_Bcast(&rank_1, 1, MPI_INT, mpi_root_rank, MPI_COMM_WORLD);
                            MPI_Bcast(&rank_2, 1, MPI_INT, mpi_root_rank, MPI_COMM_WORLD);
                            if (mpi_rank == rank_1 || mpi_rank == rank_2) {
                                const TSP_GA::Chromosome& chromosome_to_send = tsp.access_population().front();
                                const unsigned int chromosome_size = chromosome_to_send.size();
                                std::vector<unsigned int> id_list_local(chromosome_size);
                                for (unsigned int i{}; i < chromosome_size; ++i) id_list_local[i] = chromosome_to_send.at(i).get_id();
                                std::vector<unsigned int> id_list_remote(chromosome_size);
                                MPI_Send(id_list_local.data(), chromosome_size, MPI_UNSIGNED, mpi_rank == rank_1 ? rank_2 : rank_1, 0, MPI_COMM_WORLD);
                                MPI_Recv(id_list_remote.data(), chromosome_size, MPI_UNSIGNED, mpi_rank == rank_1 ? rank_2 : rank_1, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
                                tsp.change_best_chromosome(id_list_remote);
                            }
                        }
                    }
                    // reproduce the population and evaluate the fitness of the chromosomes
                    if (generation > 0) tsp.reproduce();
                    const auto [current_best, current_avg] = tsp.evaluate(metric);
                    file << generation << "," << current_best << "," << current_avg << std::endl;
                    if (mpi_root_rank == mpi_rank) std::cout << "     => Generation " << generation << "/" << n_generations << ": exchanges = " << exchange_counter << "\r" << std::flush;
                }
                if (mpi_root_rank == mpi_rank) std::cout << "\33[2K\r" << "\33[1F\r" << std::endl;
                file.close();

                // save local best solution
                file.open("data/" + base_filename + "-" + std::to_string(mpi_rank) + "-best.csv");
                file << "# best solution length: " << tsp.get_chromosome_length(metric, 0) << std::endl;
                file << "id,x,y" << std::endl;
                file << tsp.access_start_city().get_id() << "," << tsp.access_start_city().get_coordinates().at(0) << "," << tsp.access_start_city().get_coordinates().at(1) << std::endl;
                for (const auto& city : tsp.access_population().front()) file << city.get_id() << "," << city.get_coordinates().at(0) << "," << city.get_coordinates().at(1) << std::endl;
                file << tsp.access_start_city().get_id() << "," << tsp.access_start_city().get_coordinates().at(0) << "," << tsp.access_start_city().get_coordinates().at(1) << std::endl;
                file.close();

                // save global best solution
                const TSP_GA::Chromosome& chromosome_to_send = tsp.access_population().front();
                const unsigned int chromosome_size = chromosome_to_send.size();
                std::vector<unsigned int> id_list_local(chromosome_size);
                for (unsigned int i{}; i < chromosome_size; ++i) id_list_local[i] = chromosome_to_send.at(i).get_id();
                std::vector<unsigned int> id_list_remote;
                if (mpi_rank == mpi_root_rank) id_list_remote.resize(mpi_size * chromosome_size);
                MPI_Gather(id_list_local.data(), chromosome_size, MPI_UNSIGNED, mpi_rank == mpi_root_rank ? id_list_remote.data() : nullptr, chromosome_size, MPI_UNSIGNED, mpi_root_rank, MPI_COMM_WORLD);
                if (mpi_root_rank == mpi_rank) {
                    TSP_GA::Chromosome best_solution(n_cities - 1);
                    double best_solution_length = std::numeric_limits<double>::max();
                    for (int i{}; i < mpi_size; ++i) {
                        const TSP_GA::Chromosome chromosome = tsp.generate_chromosome_from_id_list(std::vector<unsigned int>(id_list_remote.begin() + i * chromosome_size, id_list_remote.begin() + (i + 1) * chromosome_size));
                        const double chromosome_length = tsp.get_chromosome_length(metric, chromosome);
                        if (chromosome_length < best_solution_length) {
                            best_solution = std::move(chromosome);
                            best_solution_length = chromosome_length;
                        }
                    }
                    std::cout << "     => Best solution: ";
                    file.open("data/" + base_filename + "-globalbest.csv");
                    file << "# best solution length: " << best_solution_length << std::endl;
                    file << "id,x,y" << std::endl;
                    file << tsp.access_start_city().get_id() << "," << tsp.access_start_city().get_coordinates().at(0) << "," << tsp.access_start_city().get_coordinates().at(1) << std::endl;
                    for (const auto& city : best_solution) {
                        std::cout << city.get_id() << " ";
                        file << city.get_id() << "," << city.get_coordinates().at(0) << "," << city.get_coordinates().at(1) << std::endl;
                    }
                    file << tsp.access_start_city().get_id() << "," << tsp.access_start_city().get_coordinates().at(0) << "," << tsp.access_start_city().get_coordinates().at(1) << std::endl;
                    file.close();
                    std::cout << std::endl;
                    std::cout << "        Best solution length: " << best_solution_length << std::endl;
                }
            }
        }
    }

    MPI_Finalize();

    return 0;
}
