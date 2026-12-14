# Trabalho 01 — Polinômios Esparsos

Implementação de Tipo Abstrato de Dados (TAD) em **C** para representação e manipulação de polinômios esparsos na disciplina **SCC0223 — Estruturas de Dados I (ICMC/USP)**.

## Estrutura e Implementação

* **Estrutura principal:** Lista dinâmica, simplesmente encadeada e ordenada por grau decrescente (grau e coeficiente em `long long`, suportando graus até $10^{18}$, sem termos nulos ou graus repetidos).
* **Tabela de identificadores:** Vetor de 512 posições em `main.c` associando nomes (até 32 caracteres) aos polinômios.
* `polinomio.h` / `polinomio.c` — Interface e implementação do TAD `POLINOMIO` (`DEF`, `SOMA`, `PROD`, `ADD`, `ESCALA`, `COEF`, `REMOVE`, `REMOVEMENOR`, `GRAU`, `IMPRIME`, `IMPRIMEINV`, `LIBERA`).
* `main.c` — Leitura dos comandos e gerenciamento da tabela de nomes.
* `gerador.c` — Programa auxiliar que gera entradas de teste com semente fixa.
* `Makefile` — Compila os programas com `gcc -std=c11 -Wall -Wextra -O2`.
* `relatorio.pdf` — Projeto, análise de complexidade, medições experimentais e casos de teste.

## Como Compilar e Executar

Na pasta do trabalho, compile com:

```bash
make
```

O Makefile gera os executáveis ./polinomios e ./gerador. Para executar o programa principal:
```bash
./polinomios
```

Para gerar uma entrada de teste com o gerador e executar:
```bash
./gerador > entrada.txt
./polinomios < entrada.txt
```
Consulte o relatorio.pdf para detalhes sobre os comandos, limites e análises.
