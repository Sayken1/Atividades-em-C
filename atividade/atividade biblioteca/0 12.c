/*12. Abreviação
Leia o nome de um dia da semana e mostre a abreviação com as 3 primeiras letras, usando strncpy.
Entrada exemplo: Segunda
Saída exemplo:
Seg*/

#include <stdio.h>
#include <string.h>

int main(){
    char dia[50];
    char abreviacao[4];

    printf("Digite o dia da semana: ");
    scanf("%49s", dia);

    strncpy(abreviacao, dia, 3);
    abreviacao[3] = '\0';

    printf("%s", abreviacao);
}