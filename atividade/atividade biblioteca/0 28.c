/*28. Tempo de Reação
Mostre Digite qualquer palavra:, guarde time(NULL) antes e depois de ler a palavra e mostre, com
difftime, quantos segundos a pessoa levou.
Saída exemplo:
 Digite qualquer palavra: oi
 Voce levou 3 segundos*/
 
#include <stdio.h>
#include <time.h>

#define TAM_PALAVRA 100

int main(void)
{
    char palavra[TAM_PALAVRA];
    time_t inicio, fim;

    printf("Digite qualquer palavra: ");

    inicio = time(NULL);
    scanf("%99s", palavra);
    fim = time(NULL);

    printf("Voce levou %.0f segundos\n", difftime(fim, inicio));
    return 0;
}
