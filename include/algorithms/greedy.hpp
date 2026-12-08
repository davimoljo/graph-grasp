#pragma once
#include "core/graph.hpp"
#include "core/solution.hpp"

// Constrói uma árvore geradora de forma puramente gulosa e determinística.
Solution deterministic_greedy(const Graph& g);

// Alias compatível para o algoritmo guloso puro.
Solution greedy(const Graph& g);
