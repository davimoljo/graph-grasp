#include "constructive.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

// Candidato: aresta (u, v) com u na árvore e v fora dela
struct Candidate {
    int u, v;
    int cost;
};

// Critério guloso: o candidato de menor custo vem primeiro na LC
static bool by_cost(const Candidate& a, const Candidate& b) {
    return a.cost < b.cost;
}

// Coloca o vértice x na árvore e avisa os vizinhos de que x não está mais "fora"
static void add_to_tree(const Graph& g, int x, std::vector<bool>& in_tree,
                        std::vector<int>& outside) {
    in_tree[x] = true;
    for (int w : g.neighbors(x)) outside[w]--;
}

Solution construct_solution(const Graph& g, double alpha, std::mt19937& rng) {
    const int n = g.num_vertices();
    const int size = n + 1;   // índices de 0 a n: serve para instâncias que começam em 0 ou em 1

    std::vector<bool> in_tree(size, false);   // o vértice já está na árvore?
    std::vector<int> tree_degree(size, 0);    // grau de cada vértice NA ÁRVORE
    std::vector<int> outside(size, 0);        // vizinhos de cada vértice ainda fora da árvore

    // Preparação: grau máximo (para o W) e raiz (vértice de menor grau)
    int max_degree = 0, root = -1;
    for (int v = 0; v < size; v++) {
        int degree = (int)g.neighbors(v).size();
        outside[v] = degree;
        max_degree = std::max(max_degree, degree);
        if (degree > 0 && (root == -1 || degree < (int)g.neighbors(root).size()))
            root = v;   // grau 0 = índice que não é vértice da instância
    }
    const int W = max_degree + 1;   // ramificar sempre custa mais que qualquer desempate

    Solution sol;
    if (n <= 1) return sol;
    add_to_tree(g, root, in_tree, outside);

    std::vector<Candidate> lc;
    while ((int)sol.edges.size() < n - 1) {

        // 1. montar a LC (lista de candidatos)
        // Candidato = aresta (u, v) com u já na árvore e v ainda fora.
        lc.clear();
        for (int u = 0; u < size; u++) {
            if (!in_tree[u]) continue;              // u precisa estar na árvore

            for (int v : g.neighbors(u)) {
                if (in_tree[v]) continue;           // v precisa estar fora da árvore

                // Custo do candidato = penalidade por ramificar + vizinhos fora
                //  - branch_penalty: se u já tem grau 2, ligar v faz u virar ramificação
                //  - outside_neighbors: prefere v com poucos vizinhos ainda fora da árvore
                int branch_penalty  = (tree_degree[u] == 2) ? W : 0;
                int outside_neighbors = outside[v];
                int cost     = branch_penalty + outside_neighbors;

                lc.push_back({u, v, cost});
            }
        }
        if (lc.empty()) throw std::runtime_error("Grafo desconexo");

        // 2. ordenar a LC pelo critério guloso (menor custo primeiro)
        // stable_sort mantém a ordem original nos empates,
        // então o guloso (alpha = 0) sempre dá o mesmo resultado.
        std::stable_sort(lc.begin(), lc.end(), by_cost);

        // 3. montar a LRC e sortear (fórmula da aula)
        //   k = max{1, ceil(alpha * |LC|)}
        //   LRC = os k primeiros candidatos da LC ordenada
        //   alpha = 0 -> k = 1 -> pega sempre o melhor (guloso)
        //   alpha = 1 -> k = |LC| -> qualquer candidato (aleatório)
        int k = std::max(1, (int)std::ceil(alpha * lc.size()));

        std::uniform_int_distribution<int> sorteio(0, k - 1);   // posição de 0 a k-1
        Candidate chosen = lc[sorteio(rng)];

        // 4. Adiciona a aresta escolhida à árvore
        sol.edges.push_back({chosen.u, chosen.v});
        tree_degree[chosen.u]++;
        tree_degree[chosen.v]++;
        add_to_tree(g, chosen.v, in_tree, outside);
    }

    // 5. Conta as ramificações (grau > 2 na árvore)
    for (int v = 0; v < size; v++)
        if (tree_degree[v] > 2) sol.branches++;
    return sol;
}

RandomizedResult randomized_greedy(const Graph& g, double alpha, int iterations,
                                   std::mt19937& rng) {
    RandomizedResult result;
    long long sum = 0;
    for (int it = 0; it < iterations; it++) {
        Solution s = construct_solution(g, alpha, rng);
        sum += s.branches;
        if (it == 0 || s.branches < result.best.branches)   // menos ramificações = melhor
            result.best = s;
    }
    result.average = (double)sum / iterations;
    return result;
}