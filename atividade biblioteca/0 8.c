/*8. Qual Vem Primeiro?
Leia duas palavras e use strcmp para dizer se são iguais ou qual vem antes na ordem do dicionário.
Entrada exemplo: laranja banana
Saída exemplo:
banana vem antes de laranja*/


#include <stdio.h>
#include <string.h>

int main(){
    char palavra1[100];
    char palavra2[100];

    printf("Digite duas palavras: \n");
    scanf("%99s %99s", palavra1, palavra2);

    if(strcmp(palavra1, palavra2) == 0){
        printf("As palavras sao iguais");
    }
    else if(strcmp(palavra1, palavra2) < 0){
        printf("%s vem antes de %s", palavra1, palavra2);
    }
    else{
        printf("%s vem antes de %s", palavra2, palavra1);
    }
}