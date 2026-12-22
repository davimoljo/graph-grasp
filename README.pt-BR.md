<div align="center">

# 🌳 graph-grasp

**Heurísticas gulosa, randomizada e reativa para árvores geradoras com o mínimo de ramificações, escritas em C++17.**

<a href="README.md"><img src="https://img.shields.io/badge/Read%20in-English-1F6FEB?style=for-the-badge" alt="Read in English"></a>
<a href="README.pt-BR.md"><img src="https://img.shields.io/badge/Ler%20em-Portugu%C3%AAs-2DA44E?style=for-the-badge" alt="Ler em Português"></a>

<br/><br/>

<img src="https://img.shields.io/badge/C%2B%2B17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" alt="C++17">
<img src="https://img.shields.io/badge/GNU%20Make-A42E2B?style=for-the-badge&logo=gnu&logoColor=white" alt="GNU Make">
<img src="https://img.shields.io/badge/Linux%20%2F%20WSL-FCC624?style=for-the-badge&logo=linux&logoColor=black" alt="Linux / WSL">

</div>

---

## 📖 Sobre

Dado um grafo conexo, uma **árvore geradora** liga todos os seus vértices sem formar ciclos. Um vértice com grau maior que 2 nessa árvore é um **vértice de ramificação**. O **graph-grasp** busca a árvore geradora com o **menor número de ramificações**.

Isso é útil em redes ópticas, por exemplo: cada ponto em que o sinal se divide exige um equipamento especial e caro, então menos ramificações significam uma rede mais barata.

O problema é **NP-difícil**. Por isso, em vez de garantir o ótimo, o graph-grasp encontra boas soluções em uma fração de segundo.

## ✨ Destaques

- 🎯 **Três métodos**: guloso, guloso randomizado e guloso reativo.
- 🎚️ **Ajuste automático**: o reativo aprende, durante a execução, quais valores de `alpha` funcionam melhor.
- ✅ **Verificador independente**: toda solução final é conferida antes de ser impressa.
- 🔁 **Reprodutível**: defina uma semente e obtenha a mesma solução de novo.
- 📊 **Exportação em CSV**: cada execução pode ser acrescentada a um arquivo para análise.
- 🎨 **Fácil de visualizar**: imprime a árvore pronta para colar no editor de grafos do CS Academy.
- 📦 **Sem dependências**: só a biblioteca padrão do C++.

## 🔍 Exemplo

Duas árvores geradoras do mesmo grafo. As linhas pontilhadas são arestas que ficaram fora da árvore, e o vértice de ramificação está em vermelho:

```mermaid
flowchart LR
    subgraph boa["✅ 0 ramificações"]
        a1((1)) --- a2((2)) --- a3((3)) --- a4((4)) --- a5((5))
        a2 -.- a4
    end
    subgraph ruim["❌ 1 ramificação"]
        b1((1)) --- b2((2)) --- b3((3))
        b2 --- b4((4)) --- b5((5))
        b3 -.- b4
    end
    style b2 fill:#e5484d,color:#fff
```

## 🧠 Como funciona

A árvore cresce uma aresta por vez, sempre ligando um vértice de dentro da árvore a um de fora:

```mermaid
flowchart TD
    A["🌱 Começa no vértice de menor grau"] --> B["Lista as arestas que saem da árvore"]
    B --> C["Ordena por custo"]
    C --> D["🎲 Sorteia um dos melhores candidatos<br/>(o <code>alpha</code> define quantos)"]
    D --> E["Adiciona a aresta à árvore"]
    E --> F{"Todos os vértices<br/>conectados?"}
    F -- Não --> B
    F -- Sim --> G["🌳 Conta as ramificações"]
```

O **custo** de uma aresta é uma penalidade alta se ela criar uma nova ramificação, mais o número de vizinhos que o novo vértice ainda tem fora da árvore.

| Método | O que faz |
|--------|-----------|
| `greedy` | Sempre escolhe a aresta de menor custo. É determinístico |
| `randomized` | Sorteia entre os melhores candidatos e guarda a melhor de várias árvores. `alpha` = 0 é puramente guloso, 1 é totalmente aleatório |
| ⭐ `reactive` | Usa vários valores de `alpha` e, a cada bloco de iterações, favorece os que dão melhores resultados |

> 💡 Os métodos seguem a fase construtiva do **GRASP** (*Greedy Randomized Adaptive Search Procedure*), sem etapa de busca local.

## 📊 Resultados

Ramificações em instâncias da literatura (quanto menor, melhor):

| Vértices | Arestas | Guloso | ⭐ Reativo | Heurística da literatura | Ótimo | Tempo do reativo |
|---:|---:|---:|---:|---:|---:|---:|
| 60 | 107 | 5 | **4** | 5 | 3 | 0,008 s |
| 100 | 114 | 28 | **26** | 27 | 26 | 0,010 s |
| 200 | 222 | 59 | **54** | **54** | 51 | 0,036 s |
| 300 | 326 | 89 | **85** | **85** | 81 | 0,068 s |
| 400 | 429 | 123 | **117** | 118 | 112 | 0,113 s |
| 500 | 534 | 151 | 148 | **145** | 141 | 0,162 s |

O reativo igualou ou superou a heurística da literatura em **10 das 16** instâncias testadas. A coluna dele mostra a melhor de 10 execuções com 300 iterações cada, e o tempo é a média por execução. Em negrito, o melhor resultado entre as heurísticas. Todos os dados estão em [`results/`](results).

## 🚀 Como começar

### Pré-requisitos

- `g++` com suporte a C++17
- `make`
- Linux, ou Windows com **WSL** ou **MinGW-w64**

No Debian ou Ubuntu: `sudo apt install build-essential`

### Compilar

```bash
git clone https://github.com/davimoljo/graph-grasp.git
cd graph-grasp
make
make test    # opcional: roda os testes de integração
```

### Executar

```bash
# Guloso
./bin/graph-grasp -i instances/testes/t1_armadilha.txt -m greedy

# Randomizado: alpha 0.3, 30 iterações
./bin/graph-grasp -i instances/testes/t5_triangulo_pendentes.txt -m randomized -a 0.3 -n 30

# Reativo: três alphas, blocos de 30, 300 iterações
./bin/graph-grasp -i instances/testes/t3_estrela_dupla.txt -m reactive --alphas 0.05,0.1,0.2 -b 30 -n 300
```

> 🪟 Com MinGW-w64, compile com `mingw32-make` e execute `.\bin\graph-grasp.exe`.

## 🕹️ Uso

Uma execução em uma instância de 100 vértices, com semente fixa:

```bash
./bin/graph-grasp -i instances/literatura/MBV_Instances/Spd_Inst_Rid_Final2/Spd_RF2_100_114_1811.txt -m reactive -s 1
```

Saída:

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

### Opções

| Opção | Descrição | Padrão |
|-------|-----------|--------|
| `-i, --input` | Arquivo de instância | obrigatório |
| `-m, --method` | `greedy`, `randomized` ou `reactive` | `reactive` |
| `-a, --alpha` | `alpha` do `randomized`, de 0 a 1 | `0.1` |
| `--alphas` | Lista de valores de `alpha` do `reactive` | `0.05,0.1,0.2` |
| `-b, --block-size` | Tamanho do bloco do `reactive` | `30` |
| `-n, --iterations` | Número de iterações | `30` no randomizado, `300` no reativo |
| `-s, --seed` | Semente aleatória | data/hora atual |
| `-o, --output` | Acrescenta os dados da execução a um CSV | |
| `--tree` | Salva a árvore em um arquivo | |
| `--print-tree` | Imprime as arestas da árvore | |
| `-v, --version` | Mostra a versão | |
| `-h, --help` | Mostra a ajuda | |

> 🎨 Para ver a árvore desenhada, cole as arestas do `--print-tree` no [Graph Editor do CS Academy](https://csacademy.com/app/graph_editor/).

### Seus próprios grafos

A primeira linha tem o número de vértices e de arestas, e cada uma das outras tem uma aresta. O terceiro valor de cada linha é ignorado. O grafo precisa ser conexo.

```
5 5 0
1 2 0
2 3 0
2 4 0
3 4 0
4 5 0
```

## 🧪 Experimentos

Com o projeto compilado, no Bash:

```bash
./scripts/calibrar_alpha.sh      # calibração do alpha → results/calibracao.csv
./scripts/rodar_experimentos.sh  # bateria completa    → results/experimentos.csv
```

> ⚠️ Cada script sobrescreve o seu arquivo CSV.

## 📁 Estrutura do projeto

```
graph-grasp/
├── src/
│   ├── algorithms/     ⭐ guloso, randomizado e reativo
│   ├── core/           grafo e verificador
│   ├── io/             leitura de instâncias e saída da árvore
│   └── main.cpp        linha de comando
├── include/            cabeçalhos, na mesma divisão do src/
├── tests/              testes de integração
├── instances/
│   ├── testes/         grafos pequenos com ótimo conhecido
│   └── literatura/     instâncias da literatura
├── scripts/            calibração e experimentos
├── results/            arquivos CSV
└── Makefile
```

## 👤 Autor

**Davi Moljo Domingues**: [@davimoljo](https://github.com/davimoljo)

<div align="center">

⭐ Se você achou este projeto interessante, considere deixar uma estrela!

</div>
