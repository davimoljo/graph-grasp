// Testes de integração: guloso, guloso randomizado e reativo nas instâncias pequenas.
// Rodar com:  make test
//
// Toda solução gerada precisa:
//   1. ser uma árvore geradora válida;
//   2. ter o nº de ramificações informado correto;
//   3. nunca ser melhor que o ótimo conhecido (isso seria bug).
// Além disso, o guloso precisa atingir o ótimo calculado à mão (OTIMOS.md).

#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "algorithms/constructive.hpp"
#include "algorithms/greedy.hpp"
#include "algorithms/randomized_greedy.hpp"
#include "algorithms/reactive_greedy.hpp"
#include "core/verifier.hpp"
#include "io/instance_reader.hpp"   // o mesmo leitor usado pelo programa principal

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
        Graph g(0, 0);
        try {
            g = load_graph(t.file);
        } catch (const std::exception& e) {   // rode o make test na raiz do repositório
            std::cerr << e.what() << "\n";
            return 1;
        }

        // Guloso (alpha = 0): nessas instâncias tem que achar o ótimo
        Solution greedy_sol = greedy(g);
        total++;
        if (!verify_solution(g, greedy_sol) || greedy_sol.branches != t.optimum) failures++;
        int best = greedy_sol.branches;

        // Guloso randomizado (função completa): melhor verificado e média >= melhor
        std::mt19937 r_rand(7);
        RandomizedResult rand_res = randomized_greedy(g, 0.1, 30, r_rand);
        total++;
        if (!verify_solution(g, rand_res.best) || rand_res.best.branches < t.optimum ||
            rand_res.average < rand_res.best.branches) failures++;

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