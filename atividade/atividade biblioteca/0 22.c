/*22. Cara ou Coroa
Simule 100 lançamentos de uma moeda (0 = cara, 1 = coroa) e mostre quantas vezes deu cada lado.
Saída exemplo:
 Cara: 52
 Coroa: 48*/
 
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define QTD_LANCAMENTOS 100
#define CARA 0
#define COROA 1

int lancar_moeda(void)
{
    return rand() % 2;
}

int main(void)
{
    int cara = 0;
    int coroa = 0;

    srand((unsigned int)time(NULL));

    for (int i = 0; i < QTD_LANCAMENTOS; i++) {
        if (lancar_moeda() == CARA) {
            cara++;
        } else {
            coroa++;
        }
    }

    printf("Cara: %d\n", cara);
    printf("Coroa: %d\n", coroa);
    return 0;
}
