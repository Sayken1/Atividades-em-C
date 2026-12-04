/*21. Dez Sorteios
Sorteie 10 números de 1 a 100, mostre-os na mesma linha e depois mostre o maior.
Saída exemplo:
 42 7 88 15 63 91 4 70 33 56
 Maior: 91*/
 
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define QTD_SORTEIOS 10
#define VALOR_MAXIMO 100

int main(void)
{
    int numero;
    int maior = 0;

    srand((unsigned int)time(NULL));

    for (int i = 0; i < QTD_SORTEIOS; i++) {
        numero = rand() % VALOR_MAXIMO + 1;
        printf("%d ", numero);

        if (numero > maior) {
            maior = numero;
        }
    }

    printf("\nMaior: %d\n", maior);
    return 0;
}
