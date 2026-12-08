#pragma once
#include <utility>
#include <vector>

using Edge = std::pair<int, int>;   // aresta (u, v) da árvore

// Uma árvore geradora e o seu valor (nº de ramificações)
struct Solution {
    std::vector<Edge> edges;   // as n - 1 arestas da árvore
    int branches = 0;          // nº de vértices com grau > 2 na árvore
};