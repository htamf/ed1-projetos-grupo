### `trabalho-03-retrospectiva/README.md`

```markdown
# Trabalho 03 — Retrospectiva Musical

Implementação em **C** de um sistema de retrospectiva musical com consultas de ranking e histórico de audições na disciplina **SCC0223 — Estruturas de Dados I (ICMC/USP)**.

## Estrutura e Implementação

* **Estruturas combinadas:**
  * Lista cruzada (matriz esparsa) duplamente encadeada por usuário e por música para contagens positivas de audições.
  * Árvore AVL enriquecida com o tamanho da subárvore para manter o ranking ordenado por `(total decrescente, id da música crescente)` e responder consultas de posição, `k`-ésima e faixa.
  * Dois vetores de ponteiros (`MAX_TAM = 100000`, posições `1..MAX_TAM`) para acesso direto a linhas de usuários e nós da AVL.
* `retrospectiva.h` / `retrospectiva.c` — Interface e implementação do TAD `RETROSPECTIVA` (`OUVE`, `QUANTAS`, `POSICAO`, `KESIMA`, `FAVORITA`, `ESQUECE`, `IMPULSO`, `RETIRA`, `FAIXA`).
* `main.h` / `main.c` — Leitura dos comandos e execução das operações.
* `gerador.c` — Gera entradas com `n` comandos `OUVE`, `n` comandos da rajada escolhida e `FIM`, usando `srand(2026)`.
* `Makefile` — Compila os executáveis `main` e `gerador` com `gcc -std=c11 -Wall -Wextra -O2`.
* `relatorio.pdf` — Projeto, tabelas de complexidade, medições de escalabilidade e casos de teste.

## Como Compilar e Executar

Na pasta do trabalho, compile com:

```bash
make
```

Isso gera os executáveis ./main e ./gerador. Para executar o programa principal:
```bash
./main
```

O gerador lê o nome da rajada e o valor de n pela entrada padrão:
```bash
echo "POSICAO 50000" | ./gerador > entrada.txt
```
Consulte o relatorio.pdf para detalhes sobre os comandos, medições e casos de teste.
./main < entrada.txt

Consulte o relatorio.pdf para detalhes sobre os comandos, medições e casos de teste.
