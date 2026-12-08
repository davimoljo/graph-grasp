#include "algorithms/greedy.hpp"
#include <algorithm>
#include <limits>
#include <stdexcept>
#include <vector>

static void add_to_tree(const Graph& g, int x, std::vector<bool>& in_tree,
                        std::vector<int>& outside) {
    in_tree[x] = true;
    for (int w : g.neighbors(x)) outside[w]--;
}

Solution deterministic_greedy(const Graph& g) {
    const int n = g.num_vertices();
    const int size = n + 1;   // suporta instâncias indexadas em 0 ou em 1

    std::vector<bool> in_tree(size, false);   // vértice já está na árvore?
    std::vector<int> tree_degree(size, 0);    // grau de cada vértice na árvore T
    std::vector<int> outside(size, 0);        // vizinhos ainda fora da árvore

    int max_degree = 0, root = -1;
    for (int v = 0; v < size; v++) {
        int degree = static_cast<int>(g.neighbors(v).size());
        outside[v] = degree;
        max_degree = std::max(max_degree, degree);
        if (degree > 0 && (root == -1 || degree < static_cast<int>(g.neighbors(root).size())))
            root = v;
    }

    Solution sol;
    if (n <= 1) return sol;
    if (root == -1) throw std::runtime_error("Grafo desconexo");

    const int W = max_degree + 1;   // penalidade dominante para evitar novas ramificações
    add_to_tree(g, root, in_tree, outside);

    while (static_cast<int>(sol.edges.size()) < n - 1) {
        int best_u = -1, best_v = -1;
        int best_cost = std::numeric_limits<int>::max();

        // Avalia todas as arestas da fronteira (u na árvore, v fora da árvore)
        for (int u = 0; u < size; u++) {
            if (!in_tree[u]) continue;

            for (int v : g.neighbors(u)) {
                if (in_tree[v]) continue;

                int branch_penalty = (tree_degree[u] == 2) ? W : 0;
                int cost = branch_penalty + outside[v];

                // Estritamente menor (<) garante desempate determinístico pela ordem de varredura
                if (cost < best_cost) {
                    best_cost = cost;
                    best_u = u;
                    best_v = v;
                }
            }
        }

        if (best_u == -1) throw std::runtime_error("Grafo desconexo");

        sol.edges.push_back({best_u, best_v});
        tree_degree[best_u]++;
        tree_degree[best_v]++;
        add_to_tree(g, best_v, in_tree, outside);
    }

    for (int v = 0; v < size; v++) {
        if (tree_degree[v] > 2) sol.branches++;
    }

    return sol;
}

Solution greedy(const Graph& g) {
    return deterministic_greedy(g);
}
