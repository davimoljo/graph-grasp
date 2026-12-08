#!/bin/bash
# Bateria de experimentos
# Roda os três algoritmos em uma instância de cada tamanho e grava tudo em um CSV.
# Como usar (na raiz do repositório): ./scripts/rodar_experimentos.sh

# 1. Configuração
PASTA="instances/literatura/MBV_Instances"
SAIDA="results/experimentos.csv"

# Só até 500 vértices: é até onde a planilha de referência (Detailed_Results_upto_500.xlsx)
# tem o valor UB para calcular os desvios.
TAMANHOS="20 40 60 80 100 120 140 160 180 200 250 300 350 400 450 500"
ALPHAS="0.05 0.1 0.2"                  # escolhidos na calibração
SEMENTES="1 2 3 4 5 6 7 8 9 10"        # 10 execuções

rm -f "$SAIDA"   # começa com o CSV vazio

# 2. Execuções
for n in $TAMANHOS; do
    # primeira instância com n vértices (procura nas duas subpastas)
    inst=$(ls $PASTA/*/Spd_RF2_${n}_*.txt 2>/dev/null | head -1)
    if [ -z "$inst" ]; then continue; fi   # tamanho não encontrado: pula
    echo "Rodando $(basename $inst)"

    for semente in $SEMENTES; do
        # a) Guloso: é determinístico (o valor não muda), mas roda 10 vezes
        #    para ter o tempo médio das 10 execuções
        ./bin/graph-grasp -i "$inst" -m greedy -o "$SAIDA" > /dev/null

        # b) Randomizado: cada alpha, 30 iterações
        for alpha in $ALPHAS; do
            ./bin/graph-grasp -i "$inst" -m randomized -a "$alpha" -n 30 -s "$semente" -o "$SAIDA" > /dev/null
        done

        # c) Reativo: os 3 alphas juntos, 300 iterações, bloco de 30
        ./bin/graph-grasp -i "$inst" -m reactive --alphas 0.05,0.1,0.2 -n 300 -b 30 -s "$semente" -o "$SAIDA" > /dev/null
    done
done

echo
echo "Pronto! Resultados em $SAIDA ($(($(wc -l < "$SAIDA") - 1)) execuções)"