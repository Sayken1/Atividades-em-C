/*7. Tamanho com strlen
Leia uma palavra e mostre o tamanho dela usando strlen.
Entrada exemplo: computador
Saída exemplo:
Tamanho: 10*/


#include <stdio.h>
#include <string.h>

int main(){
    char palavra[100];

    printf("Digite uma palavra: ");
    scanf("%99s", palavra);

    printf("Tamanho: %d", (int)strlen(palavra));
}