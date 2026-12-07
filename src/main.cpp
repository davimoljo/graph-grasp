#include "../include/graph.hpp"
#include "../include/greedy.hpp"

#include <filesystem>
#include <iostream>
#include <fstream>
#include <string>
#include <climits>

namespace fs = std::filesystem;

namespace colors {
    const std::string RESET = "\033[0m";
    const std::string BLUE = "\033[1;34m";
    const std::string GREEN = "\033[0;32m"; 
    const std::string YELLOW = "\033[0;33m"; 
}

int main() {
    fs::path path = "../instances/";

    if(!fs::exists(path)) {
        std::cerr << "Arquivo não encontrado" << std::endl;
        return 1;
    }

    std::cout << colors::YELLOW << "Conteúdos do diretório de instâncias:" << colors::RESET << std::endl << std::endl;
    for(const auto& entry : fs::directory_iterator(path)) {
        if(entry.is_directory())
            std::cout << colors::GREEN;
        else if(entry.is_regular_file())
            std::cout << colors::BLUE;
        std::cout << entry.path().filename().string() << colors::RESET << std::endl;
    }
    std::cout << std::endl;

    std::string input;
    std::cout << colors::YELLOW << "Insira o nome do arquivo de instâncias que vai utilizar: ";
    std::cout << std::endl << "> " << colors::RESET;
    std::getline(std::cin, input);

    path = path / input;

    if(!fs::exists(path)) {
        std::cerr << "Arquivo não encontrado" << std::endl;
        return 1;
    }

    std::ifstream file(path);
    if(!file.is_open()) {
        std::cerr << "Não foi possível abrir o arquivo" << std::endl;
        return 2;
    }

    int n_vertices, n_edges;
    file >> n_vertices >> n_edges;
    Graph g(n_vertices, n_edges);

    int v, u; 
    // A instância vem com 3 valores por linha, mas só os dois primeiros são utilizados
    while(file >> v >> u) {
        std::cout << v << " " << v << std::endl;
        file.ignore(INT_MAX, '\n');
        g.add_edge(v, u);
    }

    std::cout << colors::YELLOW << "Leitura de arquivos encerrada" << colors::RESET << std::endl;

    Solution solution = deterministic_greedy(g);

    std::cout << colors::YELLOW << "Árvore geradora gulosa:" << colors::RESET << std::endl;
    for(const Edge& edge : solution.edges)
        std::cout << edge.first << " " << edge.second << std::endl;

    std::cout << colors::GREEN << "Ramificações: " << solution.branches
              << colors::RESET << std::endl;

    return 0;
}
