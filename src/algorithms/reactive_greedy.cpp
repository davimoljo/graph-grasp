#include "algorithms/reactive_greedy.hpp"
#include "algorithms/constructive.hpp"
#include <cmath>
#include <numeric>
#include <stdexcept>

ReactiveResult reactive_greedy(const Graph& g, const std::vector<double>& alphas,
                               int iterations, int block_size, std::mt19937& rng) {
    if (alphas.empty()) {
        throw std::invalid_argument("A lista de alphas nao pode ser vazia");
    }
    if (iterations <= 0) {
        throw std::invalid_argument("O numero de iteracoes deve ser positivo");
    }
    if (block_size <= 0) {
        throw std::invalid_argument("O tamanho do bloco deve ser positivo");
    }

    const int k = static_cast<int>(alphas.size());
    std::vector<double> probs(k, 1.0 / k);
    std::vector<double> sum_cost(k, 0.0);
    std::vector<int> count(k, 0);

    ReactiveResult result;
    long long total_sum = 0;

    // Expoente delta > 1 acentua a diferenca de qualidade entre os alphas
    constexpr double delta = 10.0;

    for (int it = 1; it <= iterations; it++) {
        std::discrete_distribution<int> dist(probs.begin(), probs.end());
        int idx = dist(rng);

        Solution s = construct_solution(g, alphas[idx], rng);
        sum_cost[idx] += s.branches;
        count[idx]++;
        total_sum += s.branches;

        if (it == 1 || s.branches < result.best.branches) {
            result.best = s;
            result.best_alpha = alphas[idx];
        }

        if (it % block_size == 0) {
            double avg_global = static_cast<double>(total_sum) / it;
            std::vector<double> q(k, 0.0);
            double sum_q = 0.0;

            for (int i = 0; i < k; i++) {
                double avg_i = (count[i] > 0)
                    ? (sum_cost[i] / static_cast<double>(count[i]))
                    : avg_global;

                // +1 evita divisao por zero quando best.branches == 0
                double ratio = static_cast<double>(result.best.branches + 1) / (avg_i + 1.0);
                q[i] = std::pow(ratio, delta);
                sum_q += q[i];
            }

            if (sum_q > 0.0) {
                for (int i = 0; i < k; i++) {
                    probs[i] = q[i] / sum_q;
                }
            } else {
                std::fill(probs.begin(), probs.end(), 1.0 / k);
            }
        }
    }

    result.average = static_cast<double>(total_sum) / iterations;
    return result;
}
