#pragma once
#include <random>
#include "core/graph.hpp"
#include "core/solution.hpp"

// Resultado do guloso randomizado
struct RandomizedResult {
    Solution best;        // melhor solução encontrada
    double average = 0;   // média de ramificações nas iterações
};

// Chama o construtivo `iterations` vezes com o `alpha` dado e guarda a melhor solução.
RandomizedResult randomized_greedy(const Graph& g, double alpha, int iterations,
                                   std::mt19937& rng);
