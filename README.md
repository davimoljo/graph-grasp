# graph-grasp

Implementação em C++ da meta-heurística **GRASP** (*Greedy Randomized Adaptive Search Procedure*) aplicada ao problema da **Árvore Geradora com Mínimo de Vértices de Ramificação**.

---

## Estrutura de Pastas

```text
graph-grasp/
├── src/         # Código-fonte (.cpp)
├── include/     # Arquivos de cabeçalho (.hpp)
├── tests/       # Testes de integração (.cpp)
├── instances/   # Instâncias de entrada para testes e experimentos
├── results/     # Arquivos de saída e logs de execução
├── docs/        # Documentação do projeto, relatórios e especificações
├── Makefile     # Script de compilação (Linux e Windows)
└── README.md    # Documentação principal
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

### Estado atual (teste inicial)

No momento, o ponto de entrada em `src/main.cpp` realiza a leitura interativa de um arquivo de instância e carrega o grafo:

**Linux:**
```bash
./bin/graph-grasp
```

**Windows:**
```cmd
.\bin\graph-grasp.exe
```

### Interface CLI planejada

Quando a leitura de instâncias e o algoritmo GRASP forem implementados, a execução seguirá o formato:

```bash
./bin/graph-grasp -i <instancia> [OPCOES]
```

| Opção                | Descrição                                                      |
| -------------------- | -------------------------------------------------------------- |
| `-i, --input`        | Caminho para o arquivo de instância *(obrigatório)*            |
| `-o, --output`       | Caminho para salvar os resultados (CSV)                        |
| `-m, --method`       | Algoritmo: `greedy`, `randomized` ou `reactive`                |
| `-a, --alpha`        | Parâmetro $\alpha$ do randomizado `[0.0, 1.0]` *(padrão: `0.2`)* |
| `--alphas`           | Lista de $\alpha$s do reativo (ex.: `0.1,0.2,0.3,0.4,0.5`)     |
| `-b, --block-size`   | Tamanho do bloco do reativo *(30 a 50, padrão: `30`)*          |
| `-n, --iterations`   | Número máximo de iterações *(padrão: `100`)*                   |
| `-s, --seed`         | Semente para geração aleatória *(padrão: data/hora atual)*     |
| `-v, --version`      | Exibe a versão do programa                                     |
| `-h, --help`         | Exibe a mensagem de ajuda                                      |
