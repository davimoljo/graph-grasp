#include "constructive.hpp"
#include <algorithm>
#include <climits>
#include <stdexcept>

// Candidato: aresta (u, v) com u na árvore e v fora dela
struct Candidate {
    int u, v;
    int cost;
};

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

    std::vector<Candidate> lc, lrc;
    while ((int)sol.edges.size() < n - 1) {
        // 1. LC: todas as arestas que saem da árvore, com o custo de cada uma
        //    custo = W se u virar ramificação (grau 2 -> 3) + vizinhos de v ainda fora
        lc.clear();
        int c_min = INT_MAX, c_max = INT_MIN;
        for (int u = 0; u < size; u++) {
            if (!in_tree[u]) continue;
            for (int v : g.neighbors(u)) {
                if (in_tree[v]) continue;
                int cost = (tree_degree[u] == 2 ? W : 0) + outside[v];
                lc.push_back({u, v, cost});
                c_min = std::min(c_min, cost);
                c_max = std::max(c_max, cost);
            }
        }
        if (lc.empty()) throw std::runtime_error("Grafo desconexo: não há árvore geradora");

        // 2. LRC: candidatos com custo <= c_min + alpha * (c_max - c_min)
        double limit = c_min + alpha * (c_max - c_min);
        lrc.clear();
        for (const Candidate& c : lc)
            if (c.cost <= limit) lrc.push_back(c);

        // 3. Escolha: o guloso pega o primeiro; o randomizado sorteia um da LRC
        Candidate chosen = lrc[0];
        if (alpha > 0) {
            std::uniform_int_distribution<int> pick(0, (int)lrc.size() - 1);
            chosen = lrc[pick(rng)];
        }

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