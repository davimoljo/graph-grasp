#pragma once
#include <ostream>
#include <string>
#include <vector>
#include "core/solution.hpp"   // define Edge

// Escreve as arestas da árvore, uma por linha ("u v"), no formato do CS Academy
void print_csacademy(const std::vector<Edge>& tree, std::ostream& out);

// Salva no arquivo indicado; retorna false se não conseguir abrir
bool save_csacademy(const std::vector<Edge>& tree, const std::string& path);

// Lista os vértices de ramificação (grau > 2 na árvore), para conferência
std::vector<int> branch_vertices(const std::vector<Edge>& tree, int n_vertices);