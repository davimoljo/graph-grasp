#include "io/visualization.hpp"
#include <fstream>

void print_csacademy(const std::vector<Edge>& tree, std::ostream& out) {
    for (const auto& [u, v] : tree)
        out << u << " " << v << "\n";
}

bool save_csacademy(const std::vector<Edge>& tree, const std::string& path) {
    std::ofstream file(path);
    if (!file.is_open()) return false;
    print_csacademy(tree, file);
    return true;
}

std::vector<int> branch_vertices(const std::vector<Edge>& tree, int n_vertices) {
    std::vector<int> grau(n_vertices + 1, 0);   // +1 cobre índices de 0 ou de 1
    for (const auto& [u, v] : tree) { grau[u]++; grau[v]++; }

    std::vector<int> ramificacoes;
    for (int i = 0; i <= n_vertices; i++)
        if (grau[i] > 2) ramificacoes.push_back(i);
    return ramificacoes;
}