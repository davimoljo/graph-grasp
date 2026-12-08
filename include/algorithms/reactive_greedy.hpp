#pragma once
#include <random>
#include <vector>
#include "core/graph.hpp"
#include "core/solution.hpp"

// Resultado do guloso randomizado reativo
struct ReactiveResult {
    Solution best;              // melhor solução encontrada
    double best_alpha = 0.0;    // alpha que gerou a melhor solução
    double average = 0.0;       // média de ramificações nas iterações
};

// Executa o guloso randomizado reativo atualizando as probabilidades dos `alphas`
// a cada `block_size` iterações.
ReactiveResult reactive_greedy(const Graph& g, const std::vector<double>& alphas,
                               int iterations, int block_size, std::mt19937& rng);
