#include "io/instance_reader.hpp"
#include <climits>
#include <fstream>
#include <stdexcept>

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
        file.ignore(INT_MAX, '\n');   // descarta o 3º valor da linha
        g.add_edge(u, v);
    }
    return g;
}
