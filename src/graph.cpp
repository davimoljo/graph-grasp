#include "../include/graph.hpp"
#include <vector>

Graph::Graph(int v, int e) : n_vertices(v), n_edges(e) {
    adj_list = std::vector<std::vector<int>>(v + 1);
}

void Graph::add_edge(int src, int destiny) {
    adj_list[src].push_back(destiny);
    adj_list[destiny].push_back(src);   // grafo não direcionado: os dois sentidos
}