/*20. Sorteio no Intervalo
Leia min e max e sorteie um número entre eles (incluindo os dois).
Entrada exemplo: 10 20
Saída exemplo:
 Sorteado: 17*/
 
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void ordenar_intervalo(int *minimo, int *maximo)
{
    if (*minimo > *maximo) {
        int auxiliar = *minimo;
        *minimo = *maximo;
        *maximo = auxiliar;
    }
}

int sortear_entre(int minimo, int maximo)
{
    return minimo + rand() % (maximo - minimo + 1);
}

int main(void)
{
    int minimo, maximo;

    printf("Digite o valor minimo: ");
    scanf("%d", &minimo);
    printf("Digite o valor maximo: ");
    scanf("%d", &maximo);

    ordenar_intervalo(&minimo, &maximo);

    srand((unsigned int)time(NULL));
    printf("Sorteado: %d\n", sortear_entre(minimo, maximo));
    return 0;
}
