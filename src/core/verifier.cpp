#include "core/verifier.hpp"
#include <algorithm>
#include <queue>
#include <vector>

bool verify_solution(const Graph& g, const Solution& s) {
    const int n = g.num_vertices();

    // 1. Uma árvore com n vértices tem n - 1 arestas
    if (n == 0) return s.edges.empty() && s.branches == 0;
    if ((int)s.edges.size() != n - 1) return false;

    // 2. Toda aresta da solução existe no grafo
    std::vector<std::vector<int>> tree(n + 1);
    for (const auto& [u, v] : s.edges) {
        if (u < 0 || u > n || v < 0 || v > n || u == v) return false;
        const auto& viz = g.neighbors(u);
        if (std::find(viz.begin(), viz.end(), v) == viz.end()) return false;
        tree[u].push_back(v);
        tree[v].push_back(u);
    }

    // 3. É conexa: uma BFS a partir de um vértice alcança os n
    //    (com n - 1 arestas e conexa, é uma árvore)
    if (n > 1) {
        std::vector<bool> visited(n + 1, false);
        std::queue<int> q;
        int start = s.edges[0].first;
        int reached = 1;
        q.push(start);
        visited[start] = true;

        while (!q.empty()) {
            int x = q.front();
            q.pop();
            for (int w : tree[x]) {
                if (!visited[w]) {
                    visited[w] = true;
                    reached++;
                    q.push(w);
                }
            }
        }
        if (reached != n) return false;
    }

    // 4. Recalcula e confere o nº de ramificações (grau > 2 na árvore)
    int branches = 0;
    for (int v = 0; v <= n; v++) {
        if (tree[v].size() > 2) branches++;
    }
    return branches == s.branches;
}
