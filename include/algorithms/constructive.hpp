#pragma once
#include <random>
#include "core/graph.hpp"
#include "core/solution.hpp"

// Constrói uma árvore geradora usando LRC por valor.
// Com alpha = 0.0, comporta-se como guloso puro.
Solution construct_solution(const Graph& g, double alpha, std::mt19937& rng);
