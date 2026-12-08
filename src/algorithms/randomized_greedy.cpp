#include "algorithms/randomized_greedy.hpp"
#include "algorithms/constructive.hpp"

RandomizedResult randomized_greedy(const Graph& g, double alpha, int iterations,
                                   std::mt19937& rng) {
    RandomizedResult result;
    long long sum = 0;
    for (int it = 0; it < iterations; it++) {
        Solution s = construct_solution(g, alpha, rng);
        sum += s.branches;
        if (it == 0 || s.branches < result.best.branches)   // menos ramificações = melhor
            result.best = s;
    }
    result.average = (double)sum / iterations;
    return result;
}
