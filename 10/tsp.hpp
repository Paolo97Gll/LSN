#pragma once

#ifndef _TSP_HPP_
#define _TSP_HPP_

#include <algorithm>
#include <armadillo>
#include <cmath>
#include <memory>
#include <set>
#include <vector>

#include "random.hpp"

/*----------------------------------------------------------------------------*/

/**
 * @brief Class representing the type of initialization for the TSP population.
 * It defines two possible types of initialization:
 * - `CIRCLE_BORDER`: cities are initialized on the border of a circle with a unit radius,
 *   centered at the origin of the coordinate system
 * - `INSIDE_SQUARE`: cities are initialized randomly inside a unit square, with the lower-left
 *   corner at the origin of the coordinate system and the upper-right corner at (1,1)
 */
enum class InitType {
    CIRCLE_BORDER,
    INSIDE_SQUARE
};

/**
 * @brief Class representing the type of metric used to evaluate the TSP solutions. It defines two possible types of metrics:
 * - `CARTESIAN_MANHATTAN`: the Manhattan distance (L1) in a cartesian coordinate system
 * - `CARTESIAN_EUCLIDEAN`: the Euclidean distance (L2) in a cartesian coordinate system
 * - `SPHERICAL`: the spherical distance in a spherical coordinate system
 */
enum class Metric {
    CARTESIAN_MANHATTAN,
    CARTESIAN_EUCLIDEAN,
    SPHERICAL
};

/*----------------------------------------------------------------------------*/

/**
 * @brief Class representing a city in the TSP problem. The city is defined by a unique ID and its
 * coordinates in a 2D space. The class provides methods to calculate distances to other cities
 * using both Manhattan and Euclidean metrics.
 */
class TSP_City {
   public:
    /**
     * @brief The number of dimensions for the city coordinates (fixed to 2 for this problem).
     */
    static constexpr unsigned int dimensions = 2;

    /**
     * @brief Default constructor, which initializes the city with a default ID and coordinates (zero).
     */
    TSP_City() : _coordinates(dimensions, arma::fill::zeros) {}

    /**
     * @brief Constructor that initializes the city with a given ID and coordinates.
     *
     * @param id unique identifier for the city
     * @param coordinates array of coordinates for the city (size must be equal to `dimensions`)
     */
    TSP_City(const unsigned int id, const arma::vec& coordinates) : _id(id), _coordinates(dimensions) {
        if (coordinates.n_elem != dimensions) throw std::invalid_argument("Coordinates size must be equal to the number of dimensions");
        _coordinates = coordinates;
    }

    /**
     * @brief Constructor that initializes the city with a given ID and coordinates.
     *
     * @param id unique identifier for the city
     * @param name name of the city
     * @param coordinates array of coordinates for the city (size must be equal to `dimensions`)
     */
    TSP_City(const unsigned int id, std::string name, const arma::vec& coordinates) : TSP_City(id, coordinates) {
        _name = name;
    }

    /**
     * @brief Get the ID of the city.
     */
    unsigned int get_id() const { return _id; }

    /**
     * @brief Get the coordinates of the city.
     */
    arma::vec get_coordinates() const { return _coordinates; }

    /**
     * @brief Calculate the Manhattan distance (L1) between this city and another city,
     * supposing a cartesian coordinate system (x, y).
     *
     * @param other the other city to calculate the distance to
     */
    double cartesian_manhattan_distance(const TSP_City& other) const {
        if (other._coordinates.n_elem != dimensions) throw std::invalid_argument("Coordinates size must be equal to the number of dimensions");
        return arma::norm(_coordinates - other._coordinates, 1);
    }

    /**
     * @brief Calculate the Euclidean distance (L2) between this city and another city,
     * supposing a cartesian coordinate system (x, y).
     *
     * @param other the other city to calculate the distance to
     */
    double cartesian_euclidean_distance(const TSP_City& other) const {
        if (other._coordinates.n_elem != dimensions) throw std::invalid_argument("Coordinates size must be equal to the number of dimensions");
        return arma::norm(_coordinates - other._coordinates, 2);
    }

    /**
     * @brief Calculate the spherical distance between this city and another city,
     * supposing a spherical coordinate system (lat, lon).
     *
     * @param other the other city to calculate the distance to
     */
    double spherical_distance(const TSP_City& other) const {
        if (other._coordinates.n_elem != dimensions) throw std::invalid_argument("Coordinates size must be equal to the number of dimensions");
        return std::acos(std::sin(_coordinates.at(0)) * std::sin(other._coordinates.at(0)) +
                         std::cos(_coordinates.at(0)) * std::cos(other._coordinates.at(0)) * std::cos(std::abs(other._coordinates.at(1) - _coordinates.at(1))));
    }

    /**
     * @brief Equality operator to compare two cities based on their unique IDs and coordinates.
     *
     * @param other the other city to compare with
     */
    bool operator==(const TSP_City& other) const {
        if (other._coordinates.n_elem != dimensions) throw std::invalid_argument("Coordinates size must be equal to the number of dimensions");
        return _id == other._id && arma::all(_coordinates == other._coordinates);
    }

   private:
    /**
     * @brief Unique identifier for the city, used to distinguish it from other cities.
     * It is expected to be a non-negative integer and should be unique across all cities
     * in the problem instance.
     */
    unsigned int _id{};

    /**
     * @brief Name of the city, used for descriptive purposes.
     */
    std::string _name{};

    /**
     * @brief Coordinates of the city in a 2D space. The size of the array is defined by the `dimensions`
     * constant. * Each element of the array represents the coordinate value along a specific dimension.
     * The coordinates are expected to be real numbers and can be used to calculate distances between cities.
     */
    arma::vec _coordinates;
};

/*----------------------------------------------------------------------------*/

/**
 * @brief Class representing a genetic algorithm for solving the Traveling Salesman Problem (TSP).
 * The class manages a population of candidate solutions (chromosomes), where each chromosome represents
 * a possible tour of the cities. The algorithm includes methods for initializing the population, evaluating
 * the fitness of the chromosomes based on a specified metric, selecting parents for reproduction, performing
 * crossover and mutation operations to generate new offspring, and validating the chromosomes to ensure they
 * represent valid tours. The class also defines an exception type for handling invalid chromosomes during
 * validation.
 */
class TSP_GA {
   public:
    /**
     * @brief Type definition for a chromosome in the TSP problem. A chromosome is represented as a vector of
     * `TSP_City` objects, which defines the order of cities in the tour. The first and last cities in the
     * chromosome are the same, and will not be included inside this type to optimize storage and computation.
     */
    typedef std::vector<TSP_City> Chromosome;

    /**
     * @brief Type definition for a population of chromosomes in the TSP problem. The population is represented
     * as a vector of `Chromosome` objects, where each chromosome represents a candidate solution (tour)
     * for the TSP problem.
     */
    typedef std::vector<Chromosome> Population;

    /**
     * @brief Exception class for handling invalid chromosomes during validation. This exception is thrown when
     * a chromosome is found to be invalid, i.e. if it contains duplicate cities or if it includes the start city
     * in the tour.
     */
    class TSP_AbortException : public std::runtime_error {
        using std::runtime_error::runtime_error;
    };

    /**
     * @brief Constructor for the TSP_GA class.
     *
     * @param rnd reference to a `Random` object used for generating random numbers in the algorithm
     * @param n_chromosomes number of chromosomes in the population
     * @param n_cities number of cities in the TSP problem
     * @param init_type type of initialization for the population (see `InitType` enum)
     */
    TSP_GA(Random& rnd, const unsigned int n_chromosomes, const int n_cities, const InitType init_type) : _rnd(rnd),
                                                                                                          _n_chromosomes(n_chromosomes),
                                                                                                          _n_cities(n_cities),
                                                                                                          _population(n_chromosomes),
                                                                                                          _ordered_chromosome(n_cities - 1) {
        switch (init_type) {
            case InitType::CIRCLE_BORDER:
                _init_on_circle_border();
                break;
            case InitType::INSIDE_SQUARE:
                _init_inside_square();
                break;
            default:
                throw std::runtime_error("Invalid initialization type!");
        }
        _validate_chromosome(_ordered_chromosome);
        _init_population();
    }

    TSP_GA(Random& rnd, const unsigned int n_chromosomes, const std::vector<TSP_City>& input_cities) : _rnd(rnd),
                                                                                                       _n_chromosomes(n_chromosomes),
                                                                                                       _n_cities(input_cities.size()),
                                                                                                       _population(n_chromosomes),
                                                                                                       _ordered_chromosome(input_cities.cbegin() + 1, input_cities.cend()),
                                                                                                       _start_city(input_cities.front()) {
        _validate_chromosome(_ordered_chromosome);
        _init_population();
    }

    /**
     * @brief Evaluate the fitness of the chromosomes in the population based on the specified metric.
     *
     * @param metric the metric to use for evaluating the fitness of the chromosomes (see `Metric` enum)
     * @return std::pair<double, double>: a pair containing the best chromosome length and the average length of the first half of the population
     */
    std::pair<double, double> evaluate(const Metric metric) {
        switch (metric) {
            case Metric::CARTESIAN_MANHATTAN:
                std::sort(_population.begin(), _population.end(),
                          [this](const Chromosome& chromosome_1, const Chromosome& chromosome_2) { return this->_compare_chromosomes(Metric::CARTESIAN_MANHATTAN, chromosome_1, chromosome_2); });
                break;
            case Metric::CARTESIAN_EUCLIDEAN:
                std::sort(_population.begin(), _population.end(),
                          [this](const Chromosome& chromosome_1, const Chromosome& chromosome_2) { return this->_compare_chromosomes(Metric::CARTESIAN_EUCLIDEAN, chromosome_1, chromosome_2); });
                break;
            case Metric::SPHERICAL:
                std::sort(_population.begin(), _population.end(),
                          [this](const Chromosome& chromosome_1, const Chromosome& chromosome_2) { return this->_compare_chromosomes(Metric::SPHERICAL, chromosome_1, chromosome_2); });
                break;
            default:
                throw std::runtime_error("Invalid metric type!");
        }
        const double best_length = _compute_chromosome_length(metric, _population.front()),
                     first_half_avg_length = std::accumulate(_population.cbegin(), _population.cbegin() + _n_chromosomes / 2, 0., [this, metric](const double sum, const Chromosome& chromosome) {
                                                 return sum + this->_compute_chromosome_length(metric, chromosome);
                                             }) /
                                             (_n_chromosomes / 2);
        return {best_length, first_half_avg_length};
    }

    /**
     * @brief Perform the reproduction step of the genetic algorithm, which includes selection, crossover,
     * and mutation operations to generate a new population of chromosomes.
     */
    void reproduce() {
        Population new_population(_n_chromosomes);
        for (unsigned int i{}; i < _n_chromosomes; i += 2) {
            if (_n_chromosomes == i + 1) {
                Chromosome new_chromosome = _select_chromosome();
                _mutate(new_chromosome);
                new_population.at(i) = std::move(new_chromosome);
            } else {
                Chromosome new_chromosome_1, new_chromosome_2;
                _crossover(new_chromosome_1, new_chromosome_2);
                _mutate(new_chromosome_1);
                _mutate(new_chromosome_2);
                new_population.at(i) = std::move(new_chromosome_1);
                new_population.at(i + 1) = std::move(new_chromosome_2);
            }
        }
        _population = std::move(new_population);
    }

    /**
     * @brief Read-only access to the inner population of chromosomes. Note that, for optimization purposes, the
     * first and last cities of the chromosome are not included in the `Chromosome` type, as they are always
     * the same (the start city). The start city can be accessed separately using the `access_start_city()` method.
     */
    const Population& access_population() const { return _population; }

    /**
     * @brief Read-only access to the start city of the TSP problem.
     */
    const TSP_City& access_start_city() const { return _start_city; }

    /**
     * @brief Compute the length of a chromosome (tour) based on the specified metric.
     *
     * @param metric the metric to use for calculating the length of the chromosome (see `Metric` enum)
     * @param index the index of the chromosome in the population
     */
    double get_chromosome_length(const Metric metric, const unsigned int index) const { return _compute_chromosome_length(metric, _population.at(index)); }

    /**
     * @brief Compute the length of a chromosome (tour) based on the specified metric.
     *
     * @param metric the metric to use for calculating the length of the chromosome (see `Metric` enum)
     * @param chromosome the chromosome for which to compute the length
     */
    double get_chromosome_length(const Metric metric, const Chromosome& chromosome) const { return _compute_chromosome_length(metric, chromosome); }

    /**
     * @brief Generate a chromosome from a list of city IDs. The method takes a vector of city IDs representing
     * the order of cities in the chromosome, and constructs a `Chromosome` object by mapping the city IDs to
     * the corresponding `TSP_City` objects in the reference chromosome.
     *
     * @param chromosome_ids a vector of city IDs representing the order of cities in the chromosome
     */
    Chromosome generate_chromosome_from_id_list(const std::vector<unsigned int>& chromosome_ids) {
        if (chromosome_ids.size() != _n_cities - 1) throw std::invalid_argument("Chromosome size must be equal to the number of cities minus one");
        Chromosome new_chromosome(_n_cities - 1);
        for (unsigned int i{}; i < _n_cities - 1; ++i)
            new_chromosome.at(i) = _ordered_chromosome.at(chromosome_ids.at(i) - 1);
        _validate_chromosome(new_chromosome);
        return new_chromosome;
    }

    /**
     * @brief Change the best chromosome in the population with a new chromosome defined by a vector of city IDs.
     * This method is used to exchange the best solutions between different processes in a parallel implementation
     * of the genetic algorithm.
     *
     * @param new_chromosome_ids a vector of city IDs representing the new chromosome to replace the current best chromosome in the population
     */
    void change_best_chromosome(const std::vector<unsigned int>& new_chromosome_ids) {
        _population.front() = generate_chromosome_from_id_list(new_chromosome_ids);
    }

   private:
    /**
     * @brief Reference to a `Random` object used for generating random numbers in the algorithm.
     *
     */
    Random& _rnd;

    /**
     * @brief Number of chromosomes in the population.
     */
    const unsigned int _n_chromosomes;

    /**
     * @brief Number of cities in the TSP problem.
     */
    const unsigned int _n_cities;

    /**
     * @brief Population of chromosomes representing candidate solutions (tours) for the TSP problem.
     */
    Population _population;

    /**
     * @brief Reference chromosome representing the ordered list of cities (except for the start city).
     */
    Chromosome _ordered_chromosome;

    /**
     * @brief Start city of the TSP problem, common to all chromosomes.
     */
    TSP_City _start_city;

    /**
     * @brief Exponent used in the selection process to bias the selection towards better chromosomes.
     */
    static constexpr double _selection_exponent = 4;

    /**
     * @brief Probability of performing crossover between two selected parents to generate two children.
     */
    static constexpr double _crossover_prob = 0.7;

    /**
     * @brief Probability of performing mutation on a chromosome.
     */
    static constexpr double _mutation_prob = 0.07;

    /* initialization of the population */

    /**
     * @brief Initialize the population of chromosomes based on the specified initialization type. The
     * method first creates a reference chromosome (the first chromosome) based on the initialization type,
     * and then generates random chromosomes by mutating the reference chromosome.
     *
     * @param init_type the type of initialization to use for the population (see `InitType` enum)
     */
    void _init_population() {
        std::sort(_ordered_chromosome.begin(), _ordered_chromosome.end(),
                  [](const TSP_City& city_1, const TSP_City& city_2) { return city_1.get_id() < city_2.get_id(); });
        for (auto& chromosome : _population) _generate_random_chromosome(chromosome);
    }

    /**
     * @brief Initialize the reference chromosome by placing the cities on the border of a circle with a
     * unit radius, centered at the origin of the coordinate system. The cities are placed at random angles
     * on the circle.
     */
    void _init_on_circle_border() {
        for (unsigned int id{}; id < _n_cities; ++id) {
            const double angle = _rnd.uniform<double>(0, 2 * M_PI);
            (id == 0 ? _start_city : _ordered_chromosome.at(id - 1)) = TSP_City{id, {std::cos(angle), std::sin(angle)}};
        }
    }

    /**
     * @brief Initialize the reference chromosome by placing the cities randomly inside a unit square, with the
     * lower-left corner at the origin of the coordinate system and the upper-right corner at (1,1). The cities
     * are placed at random coordinates within the square.
     */
    void _init_inside_square() {
        for (unsigned int id{}; id < _n_cities; ++id)
            (id == 0 ? _start_city : _ordered_chromosome.at(id - 1)) = TSP_City{id, {_rnd.uniform(), _rnd.uniform()}};
    }

    /**
     * @brief Generate a random chromosome by mutating the reference chromosome. The method applies a series of
     * mutation operations to the reference chromosome to create a new chromosome that is different from the
     * reference one. The number of mutation operations applied is equal to the number of cities minus one, to
     * ensure a good level of randomness in the generated chromosome.
     *
     * @param chromosome the random chromosome to generate by mutating the reference chromosome
     */
    void _generate_random_chromosome(Chromosome& chromosome) {
        chromosome = _ordered_chromosome;
        for (unsigned int i{}; i < _n_cities - 1; ++i) _mutate_permutate_single(chromosome);
        _validate_chromosome(chromosome);
    }

    /* chromosome validation */

    /**
     * @brief Validate a chromosome to ensure it represents a valid tour of the cities. The method checks that
     * the chromosome contains all the cities exactly once (except for the start city, which is not included in
     * the chromosome), and that it does not contain the start city. If the chromosome is found to be invalid,
     * the method throws a `TSP_AbortException`.
     *
     * @param chromosome the chromosome to validate
     */
    void _validate_chromosome(const Chromosome& chromosome) const {
        std::set<unsigned int> ids{};
        for (const auto& city : chromosome) ids.insert(city.get_id());
        if (ids.size() != _n_cities - 1) throw TSP_AbortException("Invalid chromosome: duplicate cities found!");
        if (ids.contains(_start_city.get_id())) throw TSP_AbortException("Invalid chromosome: start city found in chromosome!");
    }

    /* evaluation operations */

    /**
     * @brief Compute the length of a chromosome (tour) based on the specified metric.
     *
     * @param metric the metric to use for calculating the length of the chromosome (see `Metric` enum)
     * @param chromosome the chromosome for which to compute the length
     */
    double _compute_chromosome_length(const Metric metric, const Chromosome& chromosome) const {
        double sum{};
        switch (metric) {
            case Metric::CARTESIAN_MANHATTAN:
                sum += _start_city.cartesian_manhattan_distance(chromosome.at(0));
                for (unsigned int i{}; i < _n_cities - 2; ++i) sum += chromosome.at(i).cartesian_manhattan_distance(chromosome.at(i + 1));
                sum += chromosome.at(_n_cities - 2).cartesian_manhattan_distance(_start_city);
                break;
            case Metric::CARTESIAN_EUCLIDEAN:
                sum += _start_city.cartesian_euclidean_distance(chromosome.at(0));
                for (unsigned int i{}; i < _n_cities - 2; ++i) sum += chromosome.at(i).cartesian_euclidean_distance(chromosome.at(i + 1));
                sum += chromosome.at(_n_cities - 2).cartesian_euclidean_distance(_start_city);
                break;
            case Metric::SPHERICAL:
                sum += _start_city.spherical_distance(chromosome.at(0));
                for (unsigned int i{}; i < _n_cities - 2; ++i) sum += chromosome.at(i).spherical_distance(chromosome.at(i + 1));
                sum += chromosome.at(_n_cities - 2).spherical_distance(_start_city);
                break;
            default:
                throw std::runtime_error("Invalid metric type!");
        }
        return sum;
    }

    /**
     * @brief Compare two chromosomes based on their lengths calculated using the specified metric. The
     * method returns * `true` if the first chromosome is shorter than the second one, and `false` otherwise.
     *
     * @param metric the metric to use for calculating the lengths of the chromosomes (see `Metric` enum)
     * @param chromosome_1 the first chromosome to compare
     * @param chromosome_2 the second chromosome to compare
     * @return true if the first chromosome is shorter than the second one, and `false` otherwise
     */
    bool _compare_chromosomes(const Metric metric, const Chromosome& chromosome_1, const Chromosome& chromosome_2) const {
        return _compute_chromosome_length(metric, chromosome_1) < _compute_chromosome_length(metric, chromosome_2);
    }

    /* selection operations */

    /**
     * @brief Select a chromosome from the population based on a biased random selection process, which favors
     * better chromosomes (shorter tours).
     */
    const Chromosome& _select_chromosome() const {
        return _population.at(static_cast<unsigned int>(_n_chromosomes * std::pow(_rnd.uniform(), _selection_exponent)));
    }

    /**
     * @brief Like `_select_chromosome()`, but ensures that the selected chromosome is different from the one
     * provided as an argument. This is used to select a second parent for crossover, ensuring that the two
     * parents are not the same chromosome.
     *
     * @param chromosome the chromosome that the selected chromosome must be different from
     */
    const Chromosome& _select_chromosome_different_from(const Chromosome& chromosome) const {
        do {
            const Chromosome& selected_chromosome = _select_chromosome();
            if (selected_chromosome != chromosome) return selected_chromosome;
        } while (true);
    }

    /**
     * @brief Select two chromosomes from the population to be used as parents for crossover. The two selected
     * chromosomes are guaranteed to be different from each other.
     *
     * @return std::pair<const Chromosome&, const Chromosome&>: a pair containing references to the two selected parent chromosomes
     */
    std::pair<const Chromosome&, const Chromosome&> _select_parents() const {
        const Chromosome& parent_1 = _select_chromosome();
        const Chromosome& parent_2 = _select_chromosome_different_from(parent_1);
        return {parent_1, parent_2};
    }

    /* genetic operations */

    /**
     * @brief Perform crossover between two parent chromosomes to produce two children, i.e. two new chromosomes.
     *
     * @param child_1 the first child chromosome to be generated by crossover
     * @param child_2 the second child chromosome to be generated by crossover
     */
    void _crossover(Chromosome& child_1, Chromosome& child_2) const {
        const auto& [parent_1, parent_2] = _select_parents();
        child_1 = parent_1;
        child_2 = parent_2;
        if (_rnd.uniform() < _crossover_prob) {
            const unsigned int crossover_point = _rnd.uniform<unsigned int>(1, _n_cities - 2),
                               subset_size = _n_cities - 2 - crossover_point;
            std::vector<unsigned int> subset_idx_child_1(subset_size), subset_idx_child_2(subset_size);
            for (unsigned int i{}; i < subset_size; ++i) {
                subset_idx_child_1.at(i) = std::distance(parent_2.cbegin(), std::find(parent_2.cbegin(), parent_2.cend(), child_1.at(i + crossover_point)));
                subset_idx_child_2.at(i) = std::distance(parent_1.cbegin(), std::find(parent_1.cbegin(), parent_1.cend(), child_2.at(i + crossover_point)));
            }
            std::sort(subset_idx_child_1.begin(), subset_idx_child_1.end());
            std::sort(subset_idx_child_2.begin(), subset_idx_child_2.end());
            for (unsigned int i{}; i < subset_size; ++i) {
                child_1.at(i + crossover_point) = parent_2.at(subset_idx_child_1.at(i));
                child_2.at(i + crossover_point) = parent_1.at(subset_idx_child_2.at(i));
            }
        }
    }

    /**
     * @brief Perform mutation on a chromosome by applying a series of mutation operations with a certain probability.
     * The method applies the following mutation operations:
     * - `mutate_permutate_single`: randomly swap two cities in the chromosome
     * - `mutate_permutate_group`: randomly select two groups of consecutive cities and swap them
     * - `mutate_invert_group`: randomly select a group of consecutive cities and invert their order
     * - `mutate_shift_all`: randomly select a shift value and rotate the entire chromosome by that value
     * Each mutation operation is applied with a probability defined by the `_mutation_prob` constant. The method ensures
     * that the resulting chromosome is still valid after mutation.
     *
     * @param chromosome the chromosome to be mutated
     */
    void _mutate(Chromosome& chromosome) {
        if (_rnd.uniform() < _mutation_prob) _mutate_permutate_single(chromosome);
        if (_rnd.uniform() < _mutation_prob) _mutate_permutate_group(chromosome);
        if (_rnd.uniform() < _mutation_prob) _mutate_invert_group(chromosome);
        if (_rnd.uniform() < _mutation_prob) _mutate_shift_all(chromosome);
        _validate_chromosome(chromosome);
    }

    /**
     * @brief Apply a single permutation mutation to the given chromosome with a certain probability.
     * This mutation randomly selects two cities in the chromosome and swaps their positions.
     *
     * @param chromosome the chromosome to be mutated
     */
    void _mutate_permutate_single(Chromosome& chromosome) {
        std::swap(chromosome.at(_rnd.uniform<unsigned int>(0, chromosome.size())), chromosome.at(_rnd.uniform<unsigned int>(0, chromosome.size())));
    }

    /**
     * @brief Apply a group permutation mutation to the given chromosome with a certain probability.
     * This mutation randomly selects two groups of cities in the chromosome and swaps their positions.
     *
     * @param chromosome the chromosome to be mutated
     */
    void _mutate_permutate_group(Chromosome& chromosome) {
        const unsigned int group_size = _rnd.uniform<unsigned int>(1, chromosome.size() / 2),
                           idx_1 = _rnd.uniform<unsigned int>(0, chromosome.size() - 2 * group_size + 1),
                           idx_2 = _rnd.uniform<unsigned int>(idx_1 + group_size, chromosome.size() - group_size + 1);
        for (unsigned int i{}; i < group_size; ++i) std::swap(chromosome.at(idx_1 + i), chromosome.at(idx_2 + i));
    }

    /**
     * @brief Apply an inversion mutation to the given chromosome with a certain probability.
     * This mutation randomly selects a group of cities in the chromosome and reverses their order.
     *
     * @param chromosome the chromosome to be mutated
     */
    void _mutate_invert_group(Chromosome& chromosome) {
        const unsigned int group_size = _rnd.uniform<unsigned int>(1, chromosome.size() + 1),
                           idx = _rnd.uniform<unsigned int>(0, chromosome.size() - group_size + 1);
        std::reverse(chromosome.begin() + idx, chromosome.begin() + idx + group_size);
    }

    /**
     * @brief Apply a shift mutation to the given chromosome with a certain probability.
     * This mutation shifts the positions of all cities in the chromosome by a random amount.
     *
     * @param chromosome the chromosome to be mutated
     */
    void _mutate_shift_all(Chromosome& chromosome) {
        const unsigned int shift = _rnd.uniform<unsigned int>(1, chromosome.size());
        std::rotate(chromosome.begin(), chromosome.begin() + shift, chromosome.end());
    }
};

/*----------------------------------------------------------------------------*/

#endif /* _TSP_HPP_ */
