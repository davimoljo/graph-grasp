#pragma once
#include <vector>

class Graph {
private:
    int n_vertices;
    int n_edges;
    std::vector<std::vector<int>> adj_list;

public:
    Graph() = delete;
    Graph(int v, int e);

    void add_edge(int src, int destiny);

    int num_vertices() const { return n_vertices; }
    const std::vector<int>& neighbors(int v) const { return adj_list[v]; }
};