#pragma once
#include <random>
#include "core/graph.hpp"
#include "core/solution.hpp"

// Constrói uma árvore geradora com LRC por cardinalidade: k = max{1, ceil(alpha * |LC|)}.
// Com alpha = 0.0, k = 1 e comporta-se como guloso puro.
Solution construct_solution(const Graph& g, double alpha, std::mt19937& rng);
