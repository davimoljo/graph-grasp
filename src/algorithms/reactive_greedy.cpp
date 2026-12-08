#include "algorithms/reactive_greedy.hpp"
#include "algorithms/constructive.hpp"
#include <stdexcept>

ReactiveResult reactive_greedy(const Graph& g, const std::vector<double>& alphas,
                               int iterations, int block_size, std::mt19937& rng) {
    (void)g;
    (void)alphas;
    (void)iterations;
    (void)block_size;
    (void)rng;
    throw std::logic_error("reactive_greedy ainda nao implementado");
}
