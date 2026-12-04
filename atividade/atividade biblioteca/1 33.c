/*33. Começando o util: aleatorio
Crie int aleatorio(int min, int max), que sorteia um número entre min e max, incluindo os dois.
No testa_util.c, chame srand(42) no começo da main.
Testes mínimos: 1000 sorteios entre 1 e 6 ficam no intervalo (1); 1000 sorteios entre -5 e 5 ficam
no intervalo (1); aleatorio(7, 7) devolve 7.*/
#include <stdlib.h>
#include "testes.h"

#define QTD_SORTEIOS 1000

int aleatorio(int min, int max)
{
    return rand() % (max - min + 1) + min;
}

int todos_no_intervalo(int min, int max)
{
    for (int i = 0; i < QTD_SORTEIOS; i++) {
        int x = aleatorio(min, max);

        if (x < min || x > max) {
            return 0;
        }
    }
    return 1;
}

int main(void)
{
    srand(42);

    verifica_int(todos_no_intervalo(1, 6), 1, "1000 sorteios entre 1 e 6");
    verifica_int(todos_no_intervalo(-5, 5), 1, "1000 sorteios entre -5 e 5");
    verifica_int(aleatorio(7, 7), 7, "aleatorio(7, 7)");

    return resumo();
}
