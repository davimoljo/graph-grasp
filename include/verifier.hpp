#pragma once
#include "graph.hpp"
#include "solution.hpp"

// Verificador independente: confere se a solução é uma árvore geradora válida
// do grafo g (n - 1 arestas existentes em g, conexa) e se s.branches bate
// com a contagem recalculada de vértices de grau > 2.
bool verify_solution(const Graph& g, const Solution& s);
