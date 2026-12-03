================================================================================
graph-grasp
================================================================================

Implementacao em C da meta-heuristica GRASP (Greedy Randomized Adaptive Search
Procedure) aplicada a problemas em grafos.

--------------------------------------------------------------------------------
1. ESTRUTURA DE PASTAS
--------------------------------------------------------------------------------

  /src         Codigo-fonte (.c)
  /include     Arquivos de cabecalho (.h)
  /instances   Instancias de entrada para testes e experimentos
  /results     Arquivos de saida e logs de execucao
  /docs        Documentacao do projeto, relatorios e especificacoes

--------------------------------------------------------------------------------
2. PRE-REQUISITOS (LINUX E WINDOWS)
--------------------------------------------------------------------------------

  Linux:
  - GCC (suporte a C11)
  - GNU Make

  Em distribuicoes baseadas em Debian/Ubuntu:
    sudo apt update && sudo apt install build-essential

  Windows:
  - GCC (MinGW-w64 / MSYS2) e mingw32-make (ou make via MSYS2/Git Bash/WSL)
  - Adicione o diretorio bin/ do MinGW-w64 ao PATH do sistema

--------------------------------------------------------------------------------
3. COMPILACAO
--------------------------------------------------------------------------------

Na raiz do repositorio, execute:

  Linux / MSYS2 / WSL:
    make

  Windows (cmd / PowerShell com MinGW-w64):
    mingw32-make

O executavel sera gerado em:

  Linux:   ./bin/graph-grasp
  Windows: .\bin\graph-grasp.exe

Outros alvos uteis do Makefile:

  make debug     Compila com simbolos de depuracao (-g -O0)
  make clean     Remove diretorios build/ e bin/
  make rebuild   Executa clean seguido de all
  make help      Lista os alvos disponiveis

--------------------------------------------------------------------------------
4. EXECUCAO VIA CLI
--------------------------------------------------------------------------------

Exibir ajuda e opcoes disponiveis:

  ./bin/graph-grasp --help

Sintaxe geral:

  ./bin/graph-grasp -i <instancia> [OPCOES]

Opcoes:

  -i, --input <arquivo>       Caminho para o arquivo de instancia (obrigatorio)
  -o, --output <arquivo>      Caminho para salvar os resultados
  -a, --alpha <valor>         Parametro alpha do GRASP [0.0, 1.0] (padrao: 0.2)
  -n, --iterations <num>      Numero maximo de iteracoes (padrao: 100)
  -s, --seed <num>            Semente para geracao aleatoria (padrao: tempo atual)
  -v, --version               Exibe a versao do programa
  -h, --help                  Exibe a mensagem de ajuda

Exemplos:

  ./bin/graph-grasp -i instances/exemplo.txt
  ./bin/graph-grasp -i instances/exemplo.txt -o results/saida.txt -a 0.3 -n 500 -s 42
