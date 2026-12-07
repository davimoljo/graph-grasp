#pragma once
#include "graph.hpp"
#include "solution.hpp"

// Constrói uma árvore geradora de forma puramente gulosa e determinística
Solution deterministic_greedy(const Graph& g);