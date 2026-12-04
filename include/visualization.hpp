#pragma once
#include <ostream>
#include <string>
#include <utility>
#include <vector>

using Edge = std::pair<int, int>;

// Escreve as arestas da árvore, uma por linha ("u v"), no formato do CS Academy
void print_csacademy(const std::vector<Edge>& tree, std::ostream& out);

// Salva no arquivo indicado; retorna false se não conseguir abrir
bool save_csacademy(const std::vector<Edge>& tree, const std::string& path);

// Lista os vértices de ramificação (grau > 2 na árvore), para conferência
std::vector<int> branch_vertices(const std::vector<Edge>& tree, int n_vertices);