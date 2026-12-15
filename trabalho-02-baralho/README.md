# Trabalho 02 — Baralho

Implementação em **C** de manipulação de baralho com suporte a desfazer operações na disciplina **SCC0223 — Estruturas de Dados I (ICMC/USP)**.

## Estrutura e Implementação

* **Estrutura principal:** Lista dinâmica, duplamente encadeada e circular (com indicador de sentido lógico), combinada a um vetor auxiliar de $n + 1$ posições indexado pelo rótulo da carta para acesso em $O(1)$ ao nó.
* **Histórico:** Vetor circular interno com capacidade para 100 registros (`LIMITE_HISTORICO`) para suportar o comando `DESFAZ`.
* `baralho.h` / `baralho.c` — Interface e implementação do TAD `BARALHO` (`BARALHO`, `CORTA`, `SOBE`, `VIRA`, `VIRATOPO`, `DESFAZ`, `CARTA`, `POSICAO`, `MOSTRA`).
* `main.h` / `main.c` — Leitura dos comandos e chamada das operações do TAD.
* `gerador.c` — Gera rajadas de comandos (`SOBE`, `CARTA`, `POSICAO`, `CORTA`, `DESFAZ`) com semente fixa para `n` cartas.
* `Makefile` — Compila os executáveis `main` e `gerador` com `gcc -std=c11 -Wall -Wextra -O2`.
* `relatorio.pdf` — Modelagem, análise de complexidade, medições de desempenho e casos de teste.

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
echo "SOBE 50000" | ./gerador > entrada.txt
./main < entrada.txt
```
Consulte o relatorio.pdf para mais detalhes sobre as rajadas e os casos de teste
