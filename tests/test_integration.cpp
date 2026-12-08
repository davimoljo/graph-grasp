// Testes de integração: guloso e guloso randomizado nas instâncias pequenas.
// Rodar com:  make test
//
// Toda solução gerada precisa:
//   1. ser uma árvore geradora válida;
//   2. ter o nº de ramificações informado correto;
//   3. nunca ser melhor que o ótimo conhecido (isso seria bug).

#include <algorithm>
#include <climits>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "algorithms/constructive.hpp"
#include "algorithms/greedy.hpp"
#include "algorithms/randomized_greedy.hpp"
#include "algorithms/reactive_greedy.hpp"
#include "core/verifier.hpp"

// Lê a instância: 1ª linha "n m", depois "u v peso" (o peso é ignorado)
Graph load_instance(const std::string& path) {
    std::ifstream file(path);
    int n, m;
    file >> n >> m;
    file.ignore(INT_MAX, '\n');
    Graph g(n, m);
    int u, v;
    while (file >> u >> v) {
        g.add_edge(u, v);
        file.ignore(INT_MAX, '\n');
    }
    return g;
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
        Solution greedy_sol = greedy(g);
        total++;
        if (!verify_solution(g, greedy_sol) || greedy_sol.branches < t.optimum) failures++;
        int best = greedy_sol.branches;

        // Guloso randomizado: 3 alphas x 10 sementes x 30 iterações, todas verificadas
        for (double alpha : alphas)
            for (int seed = 1; seed <= 10; seed++) {
                std::mt19937 r(seed);
                for (int it = 0; it < 30; it++) {
                    Solution s = construct_solution(g, alpha, r);
                    total++;
                    if (!verify_solution(g, s) || s.branches < t.optimum) failures++;
                    best = std::min(best, s.branches);
                }
            }

        // Guloso randomizado reativo: 5 alphas, 300 iterações, bloco 30
        std::mt19937 r_react(42);
        ReactiveResult react = reactive_greedy(g, {0.1, 0.2, 0.3, 0.4, 0.5}, 300, 30, r_react);
        total++;
        if (!verify_solution(g, react.best) || react.best.branches < t.optimum) failures++;

        std::cout << t.file << "  guloso = " << greedy_sol.branches
                  << "  melhor randomizado = " << best
                  << "  reativo = " << react.best.branches
                  << " (alpha=" << react.best_alpha << ")"
                  << "  ótimo = " << t.optimum << "\n";
    }

    std::cout << "\n" << total - failures << "/" << total << " soluções aprovadas\n";
    return failures == 0 ? 0 : 1;
}