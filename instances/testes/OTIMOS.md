# Instâncias de teste — ótimos calculados à mão

Problema: árvore geradora com mínimo de vértices de ramificação (grau > 2 na árvore).

| Instância | n | m | Ótimo | Justificativa | O que testa |
|---|---|---|---|---|---|
| t1_armadilha | 5 | 5 | 0 | O caminho 1-2-3-4-5 é hamiltoniano. | Se o critério evita a aresta 2-4 (um Prim sem critério pode gerar 1 ramificação). |
| t2_estrela | 5 | 4 | 1 | O grafo já é uma árvore; o centro (1) tem grau 4. | Ramificação obrigatória. |
| t3_estrela_dupla | 6 | 5 | 2 | O grafo já é uma árvore; os vértices 1 e 2 têm grau 3. | Mais de uma ramificação obrigatória. |
| t4_ciclo | 6 | 6 | 0 | Removendo qualquer aresta do ciclo, sobra um caminho hamiltoniano. | Grafo com ciclo em que todas as escolhas são boas. |
| t5_triangulo_pendentes | 6 | 6 | 1 | 4, 5 e 6 só se ligam ao 1, então o 1 tem grau ≥ 3 em qualquer árvore geradora; a árvore {4-1, 5-1, 6-1, 1-2, 2-3} tem apenas o 1 como ramificação. | Grafo com ciclo e ramificação obrigatória. |