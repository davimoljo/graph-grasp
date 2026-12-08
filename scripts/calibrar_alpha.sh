#!/bin/bash
# Calibração do alpha
# Roda o guloso randomizado com vários alphas e mostra qual deu menos ramificações.
# Como usar (na raiz do repositório): ./scripts/calibrar_alpha.sh

# 1. Configuração
PASTA="instances/literatura/MBV_Instances/Spd_Inst_Rid_Final2"
SAIDA="results/calibracao.csv"

# Instâncias diferentes das usadas em rodar_experimentos.sh,
# para não escolher o alpha olhando as mesmas instâncias do teste.
INSTANCIAS="Spd_RF2_20_27_219 Spd_RF2_60_71_1011 Spd_RF2_100_174_1979 Spd_RF2_200_222_3819 Spd_RF2_300_326_4219 Spd_RF2_500_534_5019"
ALPHAS="0.01 0.02 0.05 0.1 0.2 0.3"
SEMENTES="1 2 3 4 5"

rm -f "$SAIDA"   # começa com o CSV vazio

# 2. Execuções: cada instância x cada alpha x cada semente
for inst in $INSTANCIAS; do
    echo "Rodando $inst"
    for alpha in $ALPHAS; do
        for semente in $SEMENTES; do
            ./bin/graph-grasp -i "$PASTA/$inst.txt" -m randomized -a "$alpha" -n 30 -s "$semente" -o "$SAIDA" > /dev/null
        done
    done
done

# 3. Resumo: média da melhor solução de cada alpha
#    no CSV, a coluna 4 é o alpha e a coluna 10 é a melhor solução
echo
echo "alpha   media"
awk -F, 'NR > 1 { soma[$4] += $10; qtd[$4]++ }
         END    { for (a in soma) print a, soma[a] / qtd[a] }' "$SAIDA" | sort -n