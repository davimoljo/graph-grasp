#pragma once
#include <string>
#include <vector>

inline constexpr const char* GRAPH_GRASP_VERSION = "0.1.0";

struct GraspConfig {
    std::string input_path;
    std::string output_path;
    double alpha = 0.2;
    std::vector<double> alphas = {0.1, 0.2, 0.3, 0.4, 0.5};
    int max_iterations = 100;
    int block_size = 30;
    unsigned int seed = 0;
};

void print_usage(const std::string& program_name);
