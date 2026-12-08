# graph-grasp

Implementação em C++ da meta-heurística **GRASP** (*Greedy Randomized Adaptive Search Procedure*) aplicada ao problema da **Árvore Geradora com Mínimo de Vértices de Ramificação**.

---

## Estrutura de Pastas

```text
graph-grasp/
├── include/              # Cabeçalhos (.hpp), na mesma divisão do src/
├── src/
│   ├── core/             # Grafo, solução e verificador independente
│   ├── algorithms/       # Guloso, construtivo (LRC), randomizado e reativo
│   ├── io/               # Leitura de instâncias, CSV e saída CS Academy
│   └── main.cpp          # Linha de comando
├── tests/                # Testes de integração (make test)
├── instances/
│   ├── testes/           # Instâncias pequenas com ótimo calculado à mão (OTIMOS.md)
│   └── literatura/       # Instâncias de Carrabs et al. (2013) e planilha de referência
├── scripts/              # Calibração do alpha e bateria de experimentos
├── results/              # CSVs de calibração, experimentos e referências
├── docs/                 # Relatório
├── Makefile              # Compilação (Linux e Windows)
├── como_executar.txt     # Como executar cada algoritmo (exigido na especificação)
└── README.md
```

---

## Pré-requisitos

### Linux
- **G++** (com suporte a C++17)
- **GNU Make**

Em distribuições baseadas em Debian/Ubuntu:
```bash
sudo apt update && sudo apt install build-essential
```

### Windows
- **G++** (MinGW-w64 ou MSYS2) e `mingw32-make` (ou `make` via MSYS2 / Git Bash / WSL)
- Diretório `bin/` do MinGW-w64 adicionado ao `PATH` do sistema

---

## Compilação

Na raiz do repositório, execute:

**Linux / MSYS2 / WSL:**
```bash
make
```

**Windows (`cmd` / PowerShell com MinGW-w64):**
```cmd
mingw32-make
```

O executável será gerado em:
- **Linux:** `./bin/graph-grasp`
- **Windows:** `.\bin\graph-grasp.exe`

### Alvos disponíveis no `Makefile`

| Comando        | Descrição                                      |
| -------------- | ---------------------------------------------- |
| `make`         | Compila o projeto em modo release              |
| `make debug`   | Compila com símbolos de depuração (`-g -O0`)   |
| `make clean`   | Remove os diretórios `build/` e `bin/`         |
| `make rebuild` | Executa `clean` seguido de `all`               |
| `make test`    | Compila e executa os testes de integração      |
| `make help`    | Lista os alvos disponíveis                     |

---

## Execução

```bash
./bin/graph-grasp -i <instancia> -m <greedy|randomized|reactive> [OPCOES]
```

Exemplos:

```bash
./bin/graph-grasp -i instances/testes/t1_armadilha.txt -m greedy
./bin/graph-grasp -i instances/testes/t5_triangulo_pendentes.txt -m randomized -a 0.3 -n 30
./bin/graph-grasp -i instances/testes/t3_estrela_dupla.txt -m reactive --alphas 0.05,0.1,0.2 -b 30 -n 300
```

| Opção                | Descrição                                                          |
| -------------------- | ------------------------------------------------------------------ |
| `-i, --input`        | Caminho para o arquivo de instância *(obrigatório)*                |
| `-m, --method`       | `greedy`, `randomized` ou `reactive` *(padrão: `reactive`)*        |
| `-a, --alpha`        | $lpha$ do randomizado, em `[0.0, 1.0]` *(padrão: `0.1`)*         |
| `--alphas`           | Lista de $lpha$s do reativo *(padrão: `0.05,0.1,0.2`)*           |
| `-b, --block-size`   | Tamanho do bloco do reativo *(padrão: `30`)*                       |
| `-n, --iterations`   | Número de iterações *(padrão: `30` randomizado, `300` reativo)*    |
| `-s, --seed`         | Semente *(padrão: data/hora atual; é impressa na saída)*           |
| `-o, --output`       | Acrescenta uma linha com os dados da execução em um CSV            |
| `--tree`             | Salva a árvore no formato do CS Academy                            |
| `--print-tree`       | Imprime a árvore no formato do CS Academy                          |
| `-v, --version`      | Exibe a versão do programa                                         |
| `-h, --help`         | Exibe a mensagem de ajuda                                          |

Toda solução passa pelo verificador independente (`src/core/verifier.cpp`) antes de ser impressa.

### Experimentos

```bash
./scripts/calibrar_alpha.sh      # calibra o alpha (results/calibracao.csv)
./scripts/rodar_experimentos.sh  # bateria completa (results/experimentos.csv)
```

Os valores de referência da literatura (Carrabs et al., 2013) das instâncias usadas estão em `results/referencias.csv`.
Veja também `como_executar.txt`.
