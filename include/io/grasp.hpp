#pragma once
#include <cstdint>
#include <string>
#include <vector>

inline constexpr const char* GRAPH_GRASP_VERSION = "0.1.0";

struct GraspConfig {
    std::string input_path;
    std::string output_path;
    std::string tree_output_path;
    std::string method = "reactive";   // greedy | randomized | reactive
    double alpha = 0.2;
    std::vector<double> alphas = {0.1, 0.2, 0.3, 0.4, 0.5};
    int max_iterations = -1;           // -1 = padrão do método (30 ou 300)
    int block_size = 30;
    uint64_t seed = 0;
    bool has_seed = false;
    bool print_tree = false;
};

void print_usage(const std::string& program_name);
