<div align="center">

# graph-grasp

**Árvores geradoras com o mínimo de ramificações, em C++17**

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?style=flat-square&logo=cplusplus&logoColor=white)
![Compilação](https://img.shields.io/badge/build-make-555555?style=flat-square)
![Plataforma](https://img.shields.io/badge/plataforma-Linux%20%7C%20Windows-555555?style=flat-square)

[![Read in English](https://img.shields.io/badge/Read_in_English-1F6FEB?style=for-the-badge)](README.md)

</div>

## Sobre

Dado um grafo conexo, uma árvore geradora liga todos os seus vértices sem formar ciclos. Um vértice com grau maior que 2 nessa árvore é um **vértice de ramificação**. O objetivo deste projeto é encontrar uma árvore geradora com o **menor número de vértices de ramificação**.

Isso é útil em redes ópticas, por exemplo: cada ponto em que o sinal se divide exige um equipamento especial e caro, então menos ramificações significam uma rede mais barata.

O problema é NP-difícil. Por isso, o graph-grasp busca boas soluções rapidamente com heurísticas gulosas e randomizadas, sem garantir o ótimo.

### Exemplo

Duas árvores geradoras do mesmo grafo (`instances/testes/t1_armadilha.txt`). As linhas pontilhadas são arestas que ficaram fora da árvore:

```mermaid
graph LR
    subgraph boa["0 ramificações"]
        a1((1)) --- a2((2)) --- a3((3)) --- a4((4)) --- a5((5))
        a2 -.- a4
    end
    subgraph ruim["1 ramificação"]
        b1((1)) --- b2((2)) --- b3((3))
        b2 --- b4((4)) --- b5((5))
        b3 -.- b4
    end
    style b2 fill:#e5484d,color:#fff
```

## Como funciona

A árvore cresce uma aresta por vez, sempre ligando um vértice de dentro da árvore a um de fora. Cada aresta candidata recebe um custo: uma penalidade alta se criar uma nova ramificação, mais o número de vizinhos que o novo vértice ainda tem fora da árvore.

| Método | O que faz |
| --- | --- |
| `greedy` | Sempre escolhe a aresta de menor custo. É determinístico. |
| `randomized` | Sorteia entre os melhores candidatos. O `alpha` define quantos: 0 é puramente guloso, 1 é totalmente aleatório. Guarda a melhor de várias execuções. |
| `reactive` | Usa vários valores de `alpha` e, a cada bloco de iterações, favorece os que dão melhores resultados. |

Os métodos seguem a fase construtiva do **GRASP** (*Greedy Randomized Adaptive Search Procedure*), sem etapa de busca local. Toda solução passa por um verificador independente antes de ser impressa.

## Resultados

Número de ramificações em algumas das instâncias da literatura (quanto menor, melhor). A coluna do reativo é a melhor de 10 execuções com 300 iterações cada; o tempo é a média por execução.

| Vértices | Arestas | Guloso | Reativo | Heurística da literatura | Ótimo | Tempo do reativo |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 60 | 107 | 5 | 4 | 5 | 3 | 0,008 s |
| 100 | 114 | 28 | 26 | 27 | 26 | 0,010 s |
| 200 | 222 | 59 | 54 | 54 | 51 | 0,036 s |
| 300 | 326 | 89 | 85 | 85 | 81 | 0,068 s |
| 400 | 429 | 123 | 117 | 118 | 112 | 0,113 s |
| 500 | 534 | 151 | 148 | 145 | 141 | 0,162 s |

Nas 16 instâncias testadas, o reativo igualou ou superou a heurística da literatura em 10. Todos os dados estão em [`results/`](results).

## Como rodar

### Requisitos

- **Linux / WSL:** G++ com suporte a C++17 e GNU Make. No Debian ou Ubuntu: `sudo apt install build-essential`
- **Windows:** MinGW-w64 (G++ e `mingw32-make`), com a pasta `bin/` dele no `PATH`

### Compilação

```bash
git clone https://github.com/davimoljo/graph-grasp.git
cd graph-grasp
make
```

No Windows com MinGW-w64, use `mingw32-make` no lugar de `make`. O executável é gerado em `bin/graph-grasp` (`bin\graph-grasp.exe` no Windows).

Para rodar os testes de integração:

```bash
make test
```

### Execução

```bash
# Guloso
./bin/graph-grasp -i instances/testes/t1_armadilha.txt -m greedy

# Randomizado: alpha 0.3, 30 iterações
./bin/graph-grasp -i instances/testes/t5_triangulo_pendentes.txt -m randomized -a 0.3 -n 30

# Reativo: três alphas, blocos de 30, 300 iterações
./bin/graph-grasp -i instances/testes/t3_estrela_dupla.txt -m reactive --alphas 0.05,0.1,0.2 -b 30 -n 300
```

No Windows, troque `./bin/graph-grasp` por `.\bin\graph-grasp.exe`.

### Opções

| Opção | Descrição | Padrão |
| --- | --- | --- |
| `-i, --input` | Arquivo de instância | obrigatório |
| `-m, --method` | `greedy`, `randomized` ou `reactive` | `reactive` |
| `-a, --alpha` | `alpha` do `randomized`, de 0 a 1 | `0.1` |
| `--alphas` | Lista de valores de `alpha` do `reactive` | `0.05,0.1,0.2` |
| `-b, --block-size` | Tamanho do bloco do `reactive` | `30` |
| `-n, --iterations` | Número de iterações | `30` no randomizado, `300` no reativo |
| `-s, --seed` | Semente, para reproduzir uma execução | data/hora atual |
| `-o, --output` | Acrescenta os dados da execução a um CSV | |
| `--tree` | Salva a árvore em um arquivo no formato do CS Academy | |
| `--print-tree` | Imprime a árvore no formato do CS Academy | |
| `-v, --version` | Mostra a versão | |
| `-h, --help` | Mostra a ajuda | |

Para ver a árvore desenhada, cole as arestas do `--print-tree` no [Graph Editor do CS Academy](https://csacademy.com/app/graph_editor/).

### Suas próprias instâncias

A primeira linha tem o número de vértices e de arestas; cada uma das outras tem uma aresta. O terceiro valor de cada linha é ignorado. O grafo precisa ser conexo.

```text
5 5
1 2 1
2 3 1
2 4 1
3 4 1
4 5 1
```

## Experimentos

Os scripts precisam de Bash (Linux, WSL ou Git Bash) e do projeto já compilado. Cada um **sobrescreve** o seu CSV:

```bash
./scripts/calibrar_alpha.sh      # calibração do alpha -> results/calibracao.csv
./scripts/rodar_experimentos.sh  # bateria completa    -> results/experimentos.csv
```

## Estrutura do projeto

```text
graph-grasp/
├── include/          # Cabeçalhos, na mesma divisão do src/
├── src/
│   ├── core/         # Grafo, solução e verificador
│   ├── algorithms/   # Guloso, randomizado e reativo
│   ├── io/           # Leitura de instâncias, CSV e saída CS Academy
│   └── main.cpp      # Linha de comando
├── tests/            # Testes de integração
├── instances/
│   ├── testes/       # Instâncias pequenas com ótimo conhecido
│   └── literatura/   # Instâncias da literatura
├── scripts/          # Calibração e experimentos
├── results/          # Arquivos CSV
└── Makefile
```

## Autores

- [Davi Moljo Domingues](https://github.com/davimoljo)
