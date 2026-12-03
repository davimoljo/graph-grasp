# graph-grasp

Implementação em C da meta-heurística **GRASP** (*Greedy Randomized Adaptive Search Procedure*) aplicada a problemas em grafos.

---

## Estrutura de Pastas

```text
graph-grasp/
├── src/         # Código-fonte (.c)
├── include/     # Arquivos de cabeçalho (.h)
├── instances/   # Instâncias de entrada para testes e experimentos
├── results/     # Arquivos de saída e logs de execução
├── docs/        # Documentação do projeto, relatórios e especificações
├── Makefile     # Script de compilação (Linux e Windows)
└── README.md    # Documentação principal
```

---

## Pré-requisitos

### Linux
- **GCC** (com suporte a C11)
- **GNU Make**

Em distribuições baseadas em Debian/Ubuntu:
```bash
sudo apt update && sudo apt install build-essential
```

### Windows
- **GCC** (MinGW-w64 ou MSYS2) e `mingw32-make` (ou `make` via MSYS2 / Git Bash / WSL)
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
| `make help`    | Lista os alvos disponíveis                     |

---

## Execução

### Estado atual (teste inicial)

No momento, o ponto de entrada em `src/main.c` apenas imprime uma mensagem de verificação no terminal:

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
| `-o, --output`       | Caminho para salvar os resultados                              |
| `-a, --alpha`        | Parâmetro $\alpha$ do GRASP `[0.0, 1.0]` *(padrão: `0.2`)*     |
| `-n, --iterations`   | Número máximo de iterações *(padrão: `100`)*                   |
| `-s, --seed`         | Semente para geração aleatória *(padrão: tempo atual)*         |
| `-v, --version`      | Exibe a versão do programa                                     |
| `-h, --help`         | Exibe a mensagem de ajuda                                      |
