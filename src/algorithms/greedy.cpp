#include "algorithms/greedy.hpp"
#include "algorithms/constructive.hpp"
#include <random>

Solution greedy(const Graph& g) {
    std::mt19937 dummy_rng(0);   // não é usado quando alpha == 0.0
    return construct_solution(g, 0.0, dummy_rng);
}
