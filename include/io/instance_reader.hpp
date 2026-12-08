#pragma once
#include <string>
#include "core/graph.hpp"

// Lê uma instância no formato de Carrabs et al.:
//   1ª linha: "<n> <m> <valor ignorado>"
//   demais:   "<u> <v> <valor ignorado>"   (uma aresta por linha)
// Lança std::runtime_error se o arquivo não abrir ou o cabeçalho for inválido.
Graph load_graph(const std::string& path);
