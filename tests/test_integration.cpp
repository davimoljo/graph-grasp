// Testes de integração: guloso e guloso randomizado nas instâncias pequenas.
// Rodar com:  make test
//
// Toda solução gerada precisa:
//   1. ser uma árvore geradora válida;
//   2. ter o nº de ramificações informado correto;
//   3. nunca ser melhor que o ótimo conhecido (isso seria bug).
//
// OBS: `is_valid` é uma checagem simples só para os testes.
// Quando o verificador oficial do grupo estiver na main, troque pela função dele.

#include <algorithm>
#include <climits>
#include <fstream>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

#include "constructive.hpp"

// Lê a instância: 1ª linha "n m", depois "u v peso" (o peso é ignorado)
Graph load_instance(const std::string& path) {
    std::ifstream file(path);
    int n, m;
    file >> n >> m;
    Graph g(n, m);
    int u, v;
    while (file >> u >> v) {
        g.add_edge(u, v);
        file.ignore(INT_MAX, '\n');
    }
    return g;
}

bool is_valid(const Graph& g, const Solution& s) {
    const int n = g.num_vertices();

    // 1. Uma árvore com n vértices tem n - 1 arestas
    if ((int)s.edges.size() != n - 1) return false;

    // 2. Toda aresta da solução existe no grafo
    std::vector<std::vector<int>> tree(n + 1);
    for (auto [u, v] : s.edges) {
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
        int start = s.edges[0].first, reached = 1;
        q.push(start);
        visited[start] = true;
        while (!q.empty()) {
            int x = q.front();
            q.pop();
            for (int w : tree[x])
                if (!visited[w]) { visited[w] = true; reached++; q.push(w); }
        }
        if (reached != n) return false;
    }

    // 4. O nº de ramificações informado está certo
    int branches = 0;
    for (int v = 0; v <= n; v++)
        if (tree[v].size() > 2) branches++;
    return branches == s.branches;
}

int main() {
    struct Test { std::string file; int optimum; };
    std::vector<Test> tests = {
        {"instances/testes/t1_armadilha.txt", 0},
        {"instances/testes/t2_estrela.txt", 1},
        {"instances/testes/t3_estrela_dupla.txt", 2},
        {"instances/testes/t4_ciclo.txt", 0},
        {"instances/testes/t5_triangulo_pendentes.txt", 1},
    };
    std::vector<double> alphas = {0.1, 0.3, 0.5};
    int total = 0, failures = 0;

    for (const Test& t : tests) {
        Graph g = load_instance(t.file);

        // Guloso (alpha = 0)
        std::mt19937 rng(0);
        Solution greedy = construct_solution(g, 0.0, rng);
        total++;
        if (!is_valid(g, greedy) || greedy.branches < t.optimum) failures++;
        int best = greedy.branches;

        // Guloso randomizado: 3 alphas x 10 sementes x 30 iterações, todas verificadas
        for (double alpha : alphas)
            for (int seed = 1; seed <= 10; seed++) {
                std::mt19937 r(seed);
                for (int it = 0; it < 30; it++) {
                    Solution s = construct_solution(g, alpha, r);
                    total++;
                    if (!is_valid(g, s) || s.branches < t.optimum) failures++;
                    best = std::min(best, s.branches);
                }
            }

        std::cout << t.file << "  guloso = " << greedy.branches
                  << "  melhor randomizado = " << best
                  << "  ótimo = " << t.optimum << "\n";
    }

    std::cout << "\n" << total - failures << "/" << total << " soluções aprovadas\n";
    return failures == 0 ? 0 : 1;
}