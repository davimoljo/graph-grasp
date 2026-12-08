#pragma once
#include "core/graph.hpp"
#include "core/solution.hpp"

// Executa o algoritmo guloso puro (alpha = 0.0) sobre o grafo g.
Solution greedy(const Graph& g);
