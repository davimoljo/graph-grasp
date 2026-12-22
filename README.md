<div align="center">

# graph-grasp

**Spanning trees with as few branch vertices as possible, in C++17**

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?style=flat-square&logo=cplusplus&logoColor=white)
![Build](https://img.shields.io/badge/build-make-555555?style=flat-square)
![Platform](https://img.shields.io/badge/platform-Linux%20%7C%20Windows-555555?style=flat-square)

[![Leia em Português](https://img.shields.io/badge/Leia_em_Portugu%C3%AAs-009739?style=for-the-badge)](README.pt-BR.md)

</div>

## About

Given a connected graph, a spanning tree links all of its vertices without forming cycles. A vertex with degree greater than 2 in that tree is a **branch vertex**. The goal of this project is to find a spanning tree with the **minimum number of branch vertices**.

This matters in optical networks, for example: every point where the signal splits needs special, expensive equipment, so fewer branches mean a cheaper network.

The problem is NP-hard, so graph-grasp looks for good solutions quickly with greedy and randomized heuristics instead of guaranteeing the optimum.

### Example

Two spanning trees of the same graph (`instances/testes/t1_armadilha.txt`). Dotted lines are edges left out of the tree:

```mermaid
graph LR
    subgraph good["0 branch vertices"]
        a1((1)) --- a2((2)) --- a3((3)) --- a4((4)) --- a5((5))
        a2 -.- a4
    end
    subgraph bad["1 branch vertex"]
        b1((1)) --- b2((2)) --- b3((3))
        b2 --- b4((4)) --- b5((5))
        b3 -.- b4
    end
    style b2 fill:#e5484d,color:#fff
```

## How it works

The tree grows one edge at a time, always connecting a vertex inside the tree to one outside it. Each candidate edge gets a cost: a large penalty if it creates a new branch vertex, plus the number of neighbors the new vertex still has outside the tree.

| Method | What it does |
| --- | --- |
| `greedy` | Always takes the cheapest edge. Deterministic. |
| `randomized` | Draws from the best candidates. `alpha` sets how many: 0 is purely greedy, 1 is fully random. Keeps the best of several runs. |
| `reactive` | Uses several `alpha` values and, after each block of iterations, favors the ones giving better results. |

These methods follow the construction phase of **GRASP** (*Greedy Randomized Adaptive Search Procedure*), with no local search step. Every solution goes through an independent verifier before being printed.

## Results

Number of branch vertices on some of the benchmark instances (lower is better). The reactive column is the best of 10 runs with 300 iterations each; the time is the average per run.

| Vertices | Edges | Greedy | Reactive | Literature heuristic | Optimum | Reactive time |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 60 | 107 | 5 | 4 | 5 | 3 | 0.008 s |
| 100 | 114 | 28 | 26 | 27 | 26 | 0.010 s |
| 200 | 222 | 59 | 54 | 54 | 51 | 0.036 s |
| 300 | 326 | 89 | 85 | 85 | 81 | 0.068 s |
| 400 | 429 | 123 | 117 | 118 | 112 | 0.113 s |
| 500 | 534 | 151 | 148 | 145 | 141 | 0.162 s |

Across the 16 instances tested, the reactive method matched or beat the literature heuristic in 10. All the data is in [`results/`](results).

## Getting started

### Requirements

- **Linux / WSL:** G++ with C++17 support and GNU Make. On Debian or Ubuntu: `sudo apt install build-essential`
- **Windows:** MinGW-w64 (G++ and `mingw32-make`), with its `bin/` folder in the `PATH`

### Build

```bash
git clone https://github.com/davimoljo/graph-grasp.git
cd graph-grasp
make
```

On Windows with MinGW-w64, use `mingw32-make` instead of `make`. The executable is created at `bin/graph-grasp` (`bin\graph-grasp.exe` on Windows).

To run the integration tests:

```bash
make test
```

### Run

```bash
# Greedy
./bin/graph-grasp -i instances/testes/t1_armadilha.txt -m greedy

# Randomized: alpha 0.3, 30 iterations
./bin/graph-grasp -i instances/testes/t5_triangulo_pendentes.txt -m randomized -a 0.3 -n 30

# Reactive: three alphas, blocks of 30, 300 iterations
./bin/graph-grasp -i instances/testes/t3_estrela_dupla.txt -m reactive --alphas 0.05,0.1,0.2 -b 30 -n 300
```

On Windows, replace `./bin/graph-grasp` with `.\bin\graph-grasp.exe`. The program's messages are in Portuguese.

### Options

| Option | Description | Default |
| --- | --- | --- |
| `-i, --input` | Instance file | required |
| `-m, --method` | `greedy`, `randomized` or `reactive` | `reactive` |
| `-a, --alpha` | `alpha` for `randomized`, from 0 to 1 | `0.1` |
| `--alphas` | List of `alpha` values for `reactive` | `0.05,0.1,0.2` |
| `-b, --block-size` | Block size for `reactive` | `30` |
| `-n, --iterations` | Number of iterations | `30` randomized, `300` reactive |
| `-s, --seed` | Random seed, to reproduce a run | current time |
| `-o, --output` | Appends the run's data to a CSV file | |
| `--tree` | Saves the tree to a file in CS Academy format | |
| `--print-tree` | Prints the tree in CS Academy format | |
| `-v, --version` | Shows the version | |
| `-h, --help` | Shows the help | |

To see a tree drawn, paste the `--print-tree` edges into the [CS Academy Graph Editor](https://csacademy.com/app/graph_editor/).

### Your own instances

The first line has the number of vertices and edges; each of the others has one edge. The third value on each line is ignored. The graph must be connected.

```text
5 5
1 2 1
2 3 1
2 4 1
3 4 1
4 5 1
```

## Experiments

The scripts need Bash (Linux, WSL or Git Bash) and the project already built. Each one **overwrites** its CSV file:

```bash
./scripts/calibrar_alpha.sh      # alpha calibration -> results/calibracao.csv
./scripts/rodar_experimentos.sh  # full experiments  -> results/experimentos.csv
```

## Project structure

```text
graph-grasp/
├── include/          # Headers, organized like src/
├── src/
│   ├── core/         # Graph, solution and verifier
│   ├── algorithms/   # Greedy, randomized and reactive
│   ├── io/           # Instance reading, CSV and CS Academy output
│   └── main.cpp      # Command line
├── tests/            # Integration tests
├── instances/
│   ├── testes/       # Small instances with known optimum
│   └── literatura/   # Benchmark instances
├── scripts/          # Calibration and experiments
├── results/          # CSV files
└── Makefile
```

## Authors

- [Davi Moljo Domingues](https://github.com/davimoljo)
