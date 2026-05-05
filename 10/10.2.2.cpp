/**
 * @file 10.2.2.cpp
 * @author Paolo Galli (paolo.galli6@studenti.unimi.it)
 * @brief Exercise 10.2.2
 * @date A.A. 2022/2023
 */

#define EXERCISE_N "exercise 10.2.2"

#include <armadillo>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "random.hpp"
#include "tsp.hpp"

std::vector<TSP_City> read_input_cities(std::string file_name) {
    std::vector<TSP_City> cities;

    std::ifstream file{file_name};
    if (!file.is_open()) {
        std::cerr << "Error: could not open file " << file_name << std::endl;
        return cities;
    }

    std::string line;
    unsigned int city_id{};
    std::string city_name,
        city_description,
        longitude,
        latitude;
    std::getline(file, line);  // remove header line
    while (std::getline(file, line)) {
        std::istringstream iss{line};
        std::getline(iss, city_name, ',');
        std::getline(iss, city_description, ',');
        std::getline(iss, longitude, ',');
        std::getline(iss, latitude, ',');
        cities.emplace_back(city_id, city_name, arma::vec{std::stod(latitude) / 180 * M_PI, std::stod(longitude) / 180 * M_PI});
        ++city_id;
    }
    return cities;
}

int main(int argc, char* argv[]) {
    std::cout << "\n---\nNumerical Simulation Laboratory: " << EXERCISE_N << "\n---" << std::endl;

    if (argc < 2) {
        std::cerr << "Error: missing argument for the processes id!" << std::endl;
        return 1;
    }

    const unsigned int proc_id = std::atof(argv[1]);

    const auto cities = read_input_cities("american_capitals.csv");

    std::ofstream file;

    const std::vector<unsigned int> n_chromosomes_list{50, 200, 1000},
        n_generations_list{1000, 700, 500};
    const std::map<const std::string, const Metric> metric_list = {{"Spherical", Metric::SPHERICAL}};

    if (n_chromosomes_list.size() != n_generations_list.size()) {
        std::cerr << "Error: the size of n_chromosomes_list and n_generations_list must be the same!" << std::endl;
        return 1;
    }

    for (unsigned int i{}; i < n_chromosomes_list.size(); ++i) {
        const unsigned int n_chromosomes = n_chromosomes_list[i];
        const unsigned int n_generations = n_generations_list[i];
        for (const auto& metric_pair : metric_list) {
            const auto& [metric_name, metric] = metric_pair;
            const std::string base_filename = "10.2.2-" + std::to_string(n_chromosomes) + "-" + std::to_string(cities.size()) + "-" + std::to_string(n_generations) + "-" + metric_name;

            // run the genetic algorithm
            std::cout << "  => Running a genetic algorithm with " << n_chromosomes << " chromosomes, " << n_generations << " generations using " << metric_name << " metric" << std::endl;
            Random rnd{42};  // same seed for all processes to ensure the same initial population
            TSP_GA tsp{rnd, n_chromosomes, cities};
            rnd.reload(42 + proc_id + 1);  // different seed for each process to ensure different random mutations
            file.open("data/" + base_filename + "-" + std::to_string(proc_id) + ".csv");
            file << "generation,best_length,first_half_avg_length" << std::endl;
            unsigned int exchange_counter{};
            for (unsigned int generation{}; generation < n_generations + 1; ++generation) {
                // reproduce the population and evaluate the fitness of the chromosomes
                if (generation > 0) tsp.reproduce();
                const auto [current_best, current_avg] = tsp.evaluate(metric);
                file << generation << "," << current_best << "," << current_avg << std::endl;
                std::cout << "     => Generation " << generation << "/" << n_generations << ": exchanges = " << exchange_counter << "\r" << std::flush;
            }
            std::cout << "\33[2K\r" << "\33[1F\r" << std::endl;
            file.close();

            // save best solution
            file.open("data/" + base_filename + "-" + std::to_string(proc_id) + "-best.csv");
            file << "# best solution length: " << tsp.get_chromosome_length(metric, 0) << std::endl;
            file << "id,latitude,longitude" << std::endl;
            file << tsp.access_start_city().get_id() << "," << tsp.access_start_city().get_coordinates().at(0) << "," << tsp.access_start_city().get_coordinates().at(1) << std::endl;
            for (const auto& city : tsp.access_population().front()) file << city.get_id() << "," << city.get_coordinates().at(0) << "," << city.get_coordinates().at(1) << std::endl;
            file << tsp.access_start_city().get_id() << "," << tsp.access_start_city().get_coordinates().at(0) << "," << tsp.access_start_city().get_coordinates().at(1) << std::endl;
            file.close();
        }
    }

    return 0;
}
