#pragma once
#include <random>
#include "graph.hpp"
#include "solution.hpp"

// Constrói uma árvore geradora. Com alpha = 0, é o guloso puro.
Solution construct_solution(const Graph& g, double alpha, std::mt19937& rng);

// Resultado do guloso randomizado
struct RandomizedResult {
    Solution best;        // melhor solução encontrada
    double average = 0;   // média de ramificações nas iterações
};

// Chama o construtivo `iterations` vezes e guarda a melhor solução
RandomizedResult randomized_greedy(const Graph& g, double alpha, int iterations,
                                   std::mt19937& rng);