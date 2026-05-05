/**
 * @file 09.1.cpp
 * @author Paolo Galli (paolo.galli6@studenti.unimi.it)
 * @brief Exercise 09.1
 * @date A.A. 2022/2023
 */

#define EXERCISE_N "exercise 09.1"

#include <fstream>
#include <iostream>
#include <string>

#include "random.hpp"
#include "tsp.hpp"

int main(int argc, char const* argv[]) {
    std::cout << "\n---\nNumerical Simulation Laboratory: " << EXERCISE_N << "\n---" << std::endl;

    std::ofstream file;

    const unsigned int n_cities = 34;
    const std::vector<unsigned int> n_chromosomes_list{50, 200, 1000},
        n_generations_list{1000, 700, 500};
    const std::map<const std::string, const InitType> init_list = {{"Circle_Border", InitType::CIRCLE_BORDER}, {"Inside_Square", InitType::INSIDE_SQUARE}};
    const std::map<const std::string, const Metric> metric_list = {{"Manhattan", Metric::MANHATTAN}, {"Euclidean", Metric::EUCLIDEAN}};

    if (n_chromosomes_list.size() != n_generations_list.size()) {
        std::cerr << "Error: the size of n_chromosomes_list and n_generations_list must be the same!" << std::endl;
        return 1;
    }

    for (unsigned int i{}; i < n_chromosomes_list.size(); ++i) {
        const unsigned int n_chromosomes = n_chromosomes_list[i];
        const unsigned int n_generations = n_generations_list[i];
        for (const auto& init_pair : init_list) {
            for (const auto& metric_pair : metric_list) {
                const auto& [init_name, init_type] = init_pair;
                const auto& [metric_name, metric] = metric_pair;

                // run the genetic algorithm
                std::cout << "  => Running a genetic algorithm with " << n_chromosomes << " chromosomes, " << n_cities << " cities and " << n_generations << " generations using " << init_name << " initialization and " << metric_name << " metric" << std::endl;
                std::string base_filename = "09.1-" + std::to_string(n_chromosomes) + "-" + std::to_string(n_cities) + "-" + std::to_string(n_generations) + "-" + init_name + "-" + metric_name;
                Random rnd{42};
                TSP_GA tsp{rnd, n_chromosomes, n_cities, init_type};
                file.open("data/" + base_filename + ".csv");
                file << "generation,best_length,first_half_avg_length" << std::endl;
                for (unsigned int generation{}; generation < n_generations + 1; ++generation) {
                    if (generation > 0) tsp.reproduce();
                    const auto [current_best, current_avg] = tsp.evaluate(metric);
                    file << generation << "," << current_best << "," << current_avg << std::endl;
                    std::cout << "     => Generation " << generation << "/" << n_generations << ": best length = " << current_best << ", first half average length = " << current_avg << "\r" << std::flush;
                }
                std::cout << "\33[2K\r" << "\33[1F\r" << std::endl;
                file.close();

                // save best solution
                std::cout << "     => Best solution: ";
                file.open("data/" + base_filename + "-best.csv");
                file << "# best solution length: " << tsp.get_chromosome_length(metric, 0) << std::endl;
                file << "id,x,y" << std::endl;
                file << tsp.access_start_city().get_id() << "," << tsp.access_start_city().get_coordinates().at(0) << "," << tsp.access_start_city().get_coordinates().at(1) << std::endl;
                for (const auto& city : tsp.access_population().front()) {
                    std::cout << city.get_id() << " ";
                    file << city.get_id() << "," << city.get_coordinates().at(0) << "," << city.get_coordinates().at(1) << std::endl;
                }
                file << tsp.access_start_city().get_id() << "," << tsp.access_start_city().get_coordinates().at(0) << "," << tsp.access_start_city().get_coordinates().at(1) << std::endl;
                file.close();
                std::cout << std::endl;
                std::cout << "        Best solution length: " << tsp.get_chromosome_length(metric, 0) << std::endl;
            }
        }
    }

    return 0;
}
