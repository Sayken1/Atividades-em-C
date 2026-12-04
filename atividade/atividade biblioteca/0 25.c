/*25. Segundos desde 1970
Mostre quantos segundos se passaram desde 01/01/1970 (time(NULL)) e, dividindo por 365 × 24 × 3600,
quantos anos isso dá aproximadamente.
Saída exemplo:
 Segundos: 1792622623
 Anos desde 1970: 56

💡 time_t é um inteiro grande: imprima com %ld.*/

#include <stdio.h>
#include <time.h>

#define SEGUNDOS_POR_ANO (365L * 24 * 3600)

int main(void)
{
    long segundos = (long)time(NULL);
    long anos = segundos / SEGUNDOS_POR_ANO;

    printf("Segundos: %ld\n", segundos);
    printf("Anos desde 1970: %ld\n", anos);
    return 0;
}
