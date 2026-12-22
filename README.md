<div align="center">

# 🌳 graph-grasp

**Greedy, randomized and reactive heuristics for spanning trees with as few branch vertices as possible, written in C++17.**

<a href="README.md"><img src="https://img.shields.io/badge/Read%20in-English-1F6FEB?style=for-the-badge" alt="Read in English"></a>
<a href="README.pt-BR.md"><img src="https://img.shields.io/badge/Ler%20em-Portugu%C3%AAs-2DA44E?style=for-the-badge" alt="Ler em Português"></a>

<br/><br/>

<img src="https://img.shields.io/badge/C%2B%2B17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" alt="C++17">
<img src="https://img.shields.io/badge/GNU%20Make-A42E2B?style=for-the-badge&logo=gnu&logoColor=white" alt="GNU Make">
<img src="https://img.shields.io/badge/Linux%20%2F%20WSL-FCC624?style=for-the-badge&logo=linux&logoColor=black" alt="Linux / WSL">

</div>

---

## 📖 About

Given a connected graph, a **spanning tree** links all of its vertices without forming cycles. A vertex with degree greater than 2 in that tree is a **branch vertex**. **graph-grasp** looks for the spanning tree with the **fewest branch vertices**.

This matters in optical networks, for example: every point where the signal splits needs special, expensive equipment, so fewer branches mean a cheaper network.

The problem is **NP-hard**, so instead of guaranteeing the optimum, graph-grasp finds good solutions in a fraction of a second.

## ✨ Highlights

- 🎯 **Three methods**: greedy, randomized greedy and reactive greedy.
- 🎚️ **Self-tuning**: the reactive method learns which `alpha` values work best while it runs.
- ✅ **Independent verifier**: every final solution is checked before being printed.
- 🔁 **Reproducible**: set a seed and get the same solution again.
- 📊 **CSV export**: each run can be appended to a file for later analysis.
- 🎨 **Easy to visualize**: prints the tree ready to paste into the CS Academy graph editor.
- 📦 **No dependencies**: only the C++ standard library.

## 🔍 Example

Two spanning trees of the same graph. Dotted lines are edges left out of the tree, and the branch vertex is in red:

```mermaid
flowchart LR
    subgraph good["✅ 0 branch vertices"]
        a1((1)) --- a2((2)) --- a3((3)) --- a4((4)) --- a5((5))
        a2 -.- a4
    end
    subgraph bad["❌ 1 branch vertex"]
        b1((1)) --- b2((2)) --- b3((3))
        b2 --- b4((4)) --- b5((5))
        b3 -.- b4
    end
    style b2 fill:#e5484d,color:#fff
```

## 🧠 How it works

The tree grows one edge at a time, always connecting a vertex inside the tree to one outside it:

```mermaid
flowchart TD
    A["🌱 Start at the vertex with the lowest degree"] --> B["List the edges leaving the tree"]
    B --> C["Sort them by cost"]
    C --> D["🎲 Draw one of the best candidates<br/>(<code>alpha</code> sets how many)"]
    D --> E["Add the edge to the tree"]
    E --> F{"All vertices<br/>connected?"}
    F -- No --> B
    F -- Yes --> G["🌳 Count the branch vertices"]
```

The **cost** of an edge is a large penalty if it creates a new branch vertex, plus the number of neighbors the new vertex still has outside the tree.

| Method | What it does |
|--------|--------------|
| `greedy` | Always takes the cheapest edge. Deterministic |
| `randomized` | Draws from the best candidates and keeps the best of several trees. `alpha` = 0 is purely greedy, 1 is fully random |
| ⭐ `reactive` | Uses several `alpha` values and, after each block of iterations, favors the ones giving better results |

> 💡 These methods follow the construction phase of **GRASP** (*Greedy Randomized Adaptive Search Procedure*), with no local search step.

## 📊 Results

Branch vertices on benchmark instances from the literature (lower is better):

| Vertices | Edges | Greedy | ⭐ Reactive | Literature heuristic | Optimum | Reactive time |
|---:|---:|---:|---:|---:|---:|---:|
| 60 | 107 | 5 | **4** | 5 | 3 | 0.008 s |
| 100 | 114 | 28 | **26** | 27 | 26 | 0.010 s |
| 200 | 222 | 59 | **54** | **54** | 51 | 0.036 s |
| 300 | 326 | 89 | **85** | **85** | 81 | 0.068 s |
| 400 | 429 | 123 | **117** | 118 | 112 | 0.113 s |
| 500 | 534 | 151 | 148 | **145** | 141 | 0.162 s |

The reactive method matched or beat the literature heuristic in **10 of the 16** instances tested. Its column shows the best of 10 runs with 300 iterations each, and the time is the average per run. In bold, the best heuristic result. All the data is in [`results/`](results).

## 🚀 Getting started

### Prerequisites

- `g++` with C++17 support
- `make`
- Linux, or Windows with **WSL** or **MinGW-w64**

On Debian or Ubuntu: `sudo apt install build-essential`

### Build

```bash
git clone https://github.com/davimoljo/graph-grasp.git
cd graph-grasp
make
make test    # optional: runs the integration tests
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

> 🪟 With MinGW-w64, build with `mingw32-make` and run `.\bin\graph-grasp.exe`.

## 🕹️ Usage

A run on a 100-vertex instance with a fixed seed:

```bash
./bin/graph-grasp -i instances/literatura/MBV_Instances/Spd_Inst_Rid_Final2/Spd_RF2_100_114_1811.txt -m reactive -s 1
```

Output (the program's messages are in Portuguese):

```
Instancia: instances/literatura/MBV_Instances/Spd_Inst_Rid_Final2/Spd_RF2_100_114_1811.txt
Algoritmo: GRASP_Reativo
Semente: 1
Iteracoes: 300
Melhor alpha: 0.1000
Tamanho do bloco: 30
Melhor solucao (ramificacoes): 27
Media das iteracoes: 28.4633
Tempo (s): 0.010260
Verificador: OK
```

### Options

| Option | Description | Default |
|--------|-------------|---------|
| `-i, --input` | Instance file | required |
| `-m, --method` | `greedy`, `randomized` or `reactive` | `reactive` |
| `-a, --alpha` | `alpha` for `randomized`, from 0 to 1 | `0.1` |
| `--alphas` | List of `alpha` values for `reactive` | `0.05,0.1,0.2` |
| `-b, --block-size` | Block size for `reactive` | `30` |
| `-n, --iterations` | Number of iterations | `30` randomized, `300` reactive |
| `-s, --seed` | Random seed | current time |
| `-o, --output` | Appends the run's data to a CSV file | |
| `--tree` | Saves the tree to a file | |
| `--print-tree` | Prints the tree's edges | |
| `-v, --version` | Shows the version | |
| `-h, --help` | Shows the help | |

> 🎨 To see the tree drawn, paste the `--print-tree` edges into the [CS Academy Graph Editor](https://csacademy.com/app/graph_editor/).

### Your own graphs

The first line has the number of vertices and edges, and each of the others has one edge. The third value on each line is ignored. The graph must be connected.

```
5 5 0
1 2 0
2 3 0
2 4 0
3 4 0
4 5 0
```

## 🧪 Experiments

With the project built, in Bash:

```bash
./scripts/calibrar_alpha.sh      # alpha calibration → results/calibracao.csv
./scripts/rodar_experimentos.sh  # full experiments  → results/experimentos.csv
```

> ⚠️ Each script overwrites its CSV file.

## 📁 Project structure

```
graph-grasp/
├── src/
│   ├── algorithms/     ⭐ greedy, randomized and reactive
│   ├── core/           graph and verifier
│   ├── io/             instance reading and tree output
│   └── main.cpp        command line
├── include/            headers, organized like src/
├── tests/              integration tests
├── instances/
│   ├── testes/         small graphs with known optimum
│   └── literatura/     benchmark instances
├── scripts/            calibration and experiments
├── results/            CSV files
└── Makefile
```

## 👤 Author

**Davi Moljo Domingues**: [@davimoljo](https://github.com/davimoljo)

<div align="center">

⭐ If you found this project interesting, consider giving it a star!

</div>
