#include "algorithms/greedy.hpp"
#include "algorithms/randomized_greedy.hpp"
#include "algorithms/reactive_greedy.hpp"
#include "core/graph.hpp"
#include "core/verifier.hpp"
#include "io/csvexporter.hpp"
#include "io/grasp.hpp"
#include "io/visualization.hpp"

#include <chrono>
#include <climits>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

void print_usage(const std::string& program_name) {
    std::cout
        << "Uso: " << program_name << " -i <instancia> [OPCOES]\n\n"
        << "Opcoes:\n"
        << "  -i, --input <arquivo>       Caminho para o arquivo de instancia (obrigatorio)\n"
        << "  -o, --output <arquivo.csv>  Caminho para salvar os resultados em CSV\n"
        << "  -m, --method <algoritmo>    greedy | randomized | reactive (padrao: reactive)\n"
        << "  -a, --alpha <valor>         Alpha do randomized [0.0, 1.0] (padrao: 0.1)\n"
        << "      --alphas <a1,a2,...>    Lista de alphas do reactive (padrao: 0.05,0.1,0.2)\n"
        << "  -b, --block-size <n>        Tamanho do bloco do reactive (padrao: 30)\n"
        << "  -n, --iterations <n>        Numero de iteracoes (padrao: 30 randomized, 300 reactive)\n"
        << "  -s, --seed <n>              Semente para geracao aleatoria (padrao: data/hora atual)\n"
        << "      --tree <arquivo>        Salva a arvore solucao no formato CS Academy\n"
        << "      --print-tree            Imprime as arestas da arvore no formato CS Academy\n"
        << "  -v, --version               Exibe a versao do programa\n"
        << "  -h, --help                  Exibe esta mensagem de ajuda\n";
}

namespace {

std::vector<double> parse_alphas(const std::string& text) {
    std::vector<double> values;
    std::stringstream ss(text);
    std::string item;
    while (std::getline(ss, item, ',')) {
        if (item.empty()) continue;
        double val = std::stod(item);
        if (val < 0.0 || val > 1.0) {
            throw std::invalid_argument("Cada alpha deve estar entre 0.0 e 1.0");
        }
        values.push_back(val);
    }
    if (values.empty()) {
        throw std::invalid_argument("A lista de alphas nao pode ser vazia");
    }
    return values;
}

bool parse_args(int argc, char* argv[], GraspConfig& cfg, bool& should_exit) {
    should_exit = false;
    auto next_arg = [&](int& i, const std::string& flag) -> std::string {
        if (i + 1 >= argc) {
            throw std::invalid_argument("Falta valor para a opcao " + flag);
        }
        return argv[++i];
    };

    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        if (arg == "-h" || arg == "--help") {
            print_usage(argv[0]);
            should_exit = true;
            return true;
        } else if (arg == "-v" || arg == "--version") {
            std::cout << "graph-grasp v" << GRAPH_GRASP_VERSION << "\n";
            should_exit = true;
            return true;
        } else if (arg == "-i" || arg == "--input") {
            cfg.input_path = next_arg(i, arg);
        } else if (arg == "-o" || arg == "--output") {
            cfg.output_path = next_arg(i, arg);
        } else if (arg == "-m" || arg == "--method") {
            cfg.method = next_arg(i, arg);
        } else if (arg == "-a" || arg == "--alpha") {
            cfg.alpha = std::stod(next_arg(i, arg));
            if (cfg.alpha < 0.0 || cfg.alpha > 1.0) {
                throw std::invalid_argument("Alpha deve estar entre 0.0 e 1.0");
            }
        } else if (arg == "--alphas") {
            cfg.alphas = parse_alphas(next_arg(i, arg));
        } else if (arg == "-b" || arg == "--block-size") {
            cfg.block_size = std::stoi(next_arg(i, arg));
        } else if (arg == "-n" || arg == "--iterations") {
            cfg.max_iterations = std::stoi(next_arg(i, arg));
        } else if (arg == "-s" || arg == "--seed") {
            cfg.seed = std::stoull(next_arg(i, arg));
            cfg.has_seed = true;
        } else if (arg == "--tree") {
            cfg.tree_output_path = next_arg(i, arg);
        } else if (arg == "--print-tree") {
            cfg.print_tree = true;
        } else {
            throw std::invalid_argument("Opcao desconhecida: " + arg);
        }
    }

    if (cfg.input_path.empty()) {
        throw std::invalid_argument("Informe o arquivo de instancia com -i <instancia>");
    }
    if (cfg.method != "greedy" && cfg.method != "randomized" && cfg.method != "reactive") {
        throw std::invalid_argument("Metodo invalido: " + cfg.method +
                                    " (use greedy, randomized ou reactive)");
    }
    if (cfg.max_iterations == -1) {
        cfg.max_iterations = (cfg.method == "reactive") ? 300 : 30;
    }
    if (cfg.max_iterations <= 0) {
        throw std::invalid_argument("O numero de iteracoes deve ser positivo");
    }
    return true;
}

Graph load_graph(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("Nao foi possivel abrir a instancia: " + path);
    }

    int n_vertices = 0;
    int n_edges = 0;
    if (!(file >> n_vertices >> n_edges) || n_vertices <= 0) {
        throw std::runtime_error("Cabecalho invalido na instancia: " + path);
    }
    file.ignore(INT_MAX, '\n');   // descarta o resto da linha do cabecalho (ex.: "20 27 0")
    Graph g(n_vertices, n_edges);
    int u = 0;
    int v = 0;
    while (file >> u >> v) {
        file.ignore(INT_MAX, '\n');
        g.add_edge(u, v);
    }
    return g;
}

}   // namespace

int main(int argc, char* argv[]) {
    try {
        GraspConfig cfg;
        bool should_exit = false;
        parse_args(argc, argv, cfg, should_exit);
        if (should_exit) return 0;

        Graph g = load_graph(cfg.input_path);

        // Semente gerada uma unica vez por execucao baseada em data/hora (ou parametro)
        if (!cfg.has_seed) {
            cfg.seed = static_cast<uint64_t>(
                std::chrono::system_clock::now().time_since_epoch().count());
        }
        std::mt19937 rng(static_cast<std::mt19937::result_type>(cfg.seed));

        Solution best;
        RegistroExecucao reg;
        reg.instancia = cfg.input_path;

        auto start = std::chrono::steady_clock::now();

        if (cfg.method == "greedy") {
            best = deterministic_greedy(g);
            reg.algoritmo = "Guloso";
        } else if (cfg.method == "randomized") {
            RandomizedResult res = randomized_greedy(g, cfg.alpha, cfg.max_iterations, rng);
            best = res.best;
            reg.algoritmo = "Guloso_Randomizado";
            reg.alpha = cfg.alpha;
            reg.iteracoes = cfg.max_iterations;
            reg.semente = cfg.seed;
            reg.media_solucoes = res.average;
        } else {
            ReactiveResult res = reactive_greedy(
                g, cfg.alphas, cfg.max_iterations, cfg.block_size, rng);
            best = res.best;
            reg.algoritmo = "GRASP_Reativo";
            reg.melhor_alpha = res.best_alpha;
            reg.iteracoes = cfg.max_iterations;
            reg.tamanho_bloco = cfg.block_size;
            reg.semente = cfg.seed;
            reg.media_solucoes = res.average;
        }

        auto end = std::chrono::steady_clock::now();
        reg.tempo_segundos = std::chrono::duration<double>(end - start).count();
        reg.melhor_solucao = best.branches;

        if (!verify_solution(g, best)) {
            std::cerr << "Erro: solucao reprovada pelo verificador!\n";
            return 2;
        }

        std::cout << "Instancia: " << cfg.input_path << "\n"
                  << "Algoritmo: " << reg.algoritmo << "\n";
        if (cfg.method != "greedy") {
            std::cout << "Semente: " << cfg.seed << "\n"
                      << "Iteracoes: " << cfg.max_iterations << "\n";
        }
        if (reg.alpha.has_value()) {
            std::cout << "Alpha: " << std::fixed << std::setprecision(4) << *reg.alpha << "\n";
        }
        if (reg.melhor_alpha.has_value()) {
            std::cout << "Melhor alpha: " << std::fixed << std::setprecision(4)
                      << *reg.melhor_alpha << "\n"
                      << "Tamanho do bloco: " << cfg.block_size << "\n";
        }
        std::cout << "Melhor solucao (ramificacoes): " << best.branches << "\n";
        if (reg.media_solucoes.has_value()) {
            std::cout << "Media das iteracoes: " << std::fixed << std::setprecision(4)
                      << *reg.media_solucoes << "\n";
        }
        std::cout << "Tempo (s): " << std::fixed << std::setprecision(6)
                  << reg.tempo_segundos << "\n"
                  << "Verificador: OK\n";

        if (!cfg.output_path.empty()) {
            CSVExporter exporter(cfg.output_path);
            exporter.registrar(reg);
            std::cout << "Resultado salvo em: " << cfg.output_path << "\n";
        }

        if (!cfg.tree_output_path.empty()) {
            if (!save_csacademy(best.edges, cfg.tree_output_path)) {
                std::cerr << "Erro ao salvar arvore em: " << cfg.tree_output_path << "\n";
                return 3;
            }
        }

        if (cfg.print_tree) {
            std::cout << "\nArvore (CS Academy):\n";
            print_csacademy(best.edges, std::cout);
        }

        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Erro: " << e.what() << "\n";
        return 1;
    }
}
