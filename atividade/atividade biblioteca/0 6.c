/*6. Aumentando o Vetor
Aloque um vetor de 3 inteiros e leia 3 valores. Depois aumente-o com realloc para 5 posições, leia mais 2
valores e imprima os 5.
Entrada exemplo: 1 2 3 e depois 4 5
Saída exemplo:
1 2 3 4 5*/


#include <stdio.h>
#include <stdlib.h>

int main(){
    int *vetor = malloc(3 * sizeof(int));

    if(vetor == NULL){
        printf("Memoria insuficiente");
        return 1;
    }

    for(int i = 0; i < 3; i++){
        printf("Digite o %d numero: ", i + 1);
        scanf("%d", &vetor[i]);
    }

    int *novo = realloc(vetor, 5 * sizeof(int));

    if(novo == NULL){
        free(vetor);
        printf("Memoria insuficiente");
        return 1;
    }

    vetor = novo;

    for(int i = 3; i < 5; i++){
        printf("Digite o %d numero: ", i + 1);
        scanf("%d", &vetor[i]);
    }

    for(int i = 0; i < 5; i++){
        printf("%d ", vetor[i]);
    }

    free(vetor);
}