/****************************************************************
*****************************************************************
    _/    _/  _/_/_/  _/       Numerical Simulation Laboratory
   _/_/  _/ _/       _/       Physics Department
  _/  _/_/    _/    _/       Universita' degli Studi di Milano
 _/    _/       _/ _/       Prof. D.E. Galli
_/    _/  _/_/_/  _/_/_/_/ email: Davide.Galli@unimi.it
*****************************************************************
*****************************************************************/

/*
 * Modified by Paolo Galli
 * A.A. 2022/2023
 */

#ifndef __rnd_random_hpp__
#define __rnd_random_hpp__

/**
 * @brief RNG based on the RANNYU algorithm
 */
class Random {
   public:
    /**
     * @brief Constructor for the `Random` class, which initializes the RNG with a given seed and prime numbers.
     * The seed is an array of 4 integers, while the prime numbers are two integers that are used in the RNG algorithm.
     *
     * @param seed array of 4 integers representing the seed
     * @param p1 first prime number
     * @param p2 second prime number
     */
    Random(const int seed[], const int p1, const int p2);

    /**
     * @brief Constructor for the `Random` class, which initializes the RNG by loading the seed and prime numbers from files.
     * The constructor takes the line number of the prime numbers to use, as well as the paths to the prime numbers file and the seed file.
     *
     * @param primes_line_number chosen prime line number in `primes_file`
     * @param primes_file path to the prime input file
     * @param seed_file path to the seed input file
     */
    Random(const int primes_line_number = 1, const char* primes_file = "../rnd/Primes", const char* seed_file = "../rnd/seed.in");

    /**
     * @brief Save the current seed to a file
     *
     * @param seed_output_file output file name (default: "seed.out")
     */
    void save_seed(const char* seed_output_file = "seed.out") const;

    /**
     * @brief Reload the RNG.
     *
     * @param seed array of 4 integers representing the seed
     * @param p1 first prime number
     * @param p2 second prime number
     */
    void reload(const int seed[], const int p1, const int p2);

    /**
     * @brief Reload the RNG.
     *
     * @param primes_line_number chosen prime line number in `primes_file`
     * @param primes_file path to the prime input file
     * @param seed_file path to the seed input file
     */
    void reload(const int primes_line_number = 1, const char* primes_file = "../rnd/Primes", const char* seed_file = "../rnd/seed.in");

    /**
     * @brief Generate a random number with a uniform distribution in the range [0,1)
     */
    double uniform();

    /**
     * @brief Generate a random number with a uniform distribution in the range [min,max)
     *
     * @param min minimum value (included)
     * @param max maximum value (excluded)
     */
    template <typename T>
    T uniform(const double min, const double max);

    /**
     * @brief Generate a random number with an exponential distribution
     * p(x) = lambda * exp( - lambda * x)
     *
     * @param lambda lambda parameter of the exponential distribution
     */
    double exp(const double lambda);

    /**
     * @brief Generate a random number with a Gaussian distribution
     *
     * @param mean mean value of the Gaussian distribution
     * @param sigma sigma value of the Gaussian distribution
     */
    double gauss(const double mean, const double sigma);

    /**
     * @brief Generate a random number with a Cauchy-Lorentz distribution
     *
     * @param mean mean value of the Cauchy-Lorentz distribution
     * @param gamma gamma (width) value of the Cauchy-Lorentz distribution
     */
    double cauchy_lorentz(const double mean, const double gamma);

   private:
    int _m1,
        _m2,
        _m3,
        _m4,
        _l1,
        _l2,
        _l3,
        _l4,
        _n1,
        _n2,
        _n3,
        _n4;

    /**
     * @brief Setup the RNG
     *
     * @param seed array of 4 integers representing the seed
     * @param p1 first prime number
     * @param p2 second prime number
     */
    void _set_random(const int seed[], const int p1, const int p2);

    /**
     * @brief Setup the RNG
     *
     * @param primes_line_number chosen prime line number (in the file)
     * @param primes_file path to the prime input file
     * @param seed_file path to the seed input file
     */
    void _set_random(const int primes_line_number, const char* primes_file, const char* seed_file);
};

#endif  // __rnd_random_hpp__

/****************************************************************
*****************************************************************
    _/    _/  _/_/_/  _/       Numerical Simulation Laboratory
   _/_/  _/ _/       _/       Physics Department
  _/  _/_/    _/    _/       Universita' degli Studi di Milano
 _/    _/       _/ _/       Prof. D.E. Galli
_/    _/  _/_/_/  _/_/_/_/ email: Davide.Galli@unimi.it
*****************************************************************
*****************************************************************/
