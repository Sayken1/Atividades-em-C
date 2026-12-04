/*10. Onde Está a Letra?
Leia uma palavra e depois uma letra (leia a letra como uma string de um caractere e use a posição [0]).
Use strchr para mostrar a posição da primeira ocorrência, ou avise se não encontrar.
Entrada exemplo: programacao g
Saída exemplo:
Primeira ocorrencia na posicao 3
💡 Se p é o ponteiro devolvido pelo strchr, a posição é p - palavra*/


#include <stdio.h>
#include <string.h>

int main(){
    char palavra[100];
    char letra[2];

    printf("Digite uma palavra: ");
    scanf("%99s", palavra);

    printf("Digite uma letra: ");
    scanf("%1s", letra);
/*preciso de ajudar para entender*/
    char *posicao = strchr(palavra, letra[0]);

    if(posicao != NULL){
        printf("Primeira ocorrencia na posicao %d", (int)(posicao - palavra));
    }
    else{
        printf("Letra nao encontrada");
    }
}