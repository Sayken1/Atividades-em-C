/*2. Vetor do Tamanho Certo
Leia n, aloque um vetor de n inteiros com malloc, leia os valores e mostre a soma e o maior.
Entrada exemplo: n=4 → 10 20 30 40
Saída exemplo:
Soma: 100
Maior: 40*/


#include <stdio.h>
#include <stdlib.h>

int main(){
    int n;
    int soma = 0;
    int maior;

    printf("Digite a quantidade de numeros: ");
    scanf("%d", &n);

    if(n <= 0){
        printf("Quantidade invalida");
        return 1;
    }

    int *vetor = malloc(n * sizeof(int));

    if(vetor == NULL){
        printf("Memoria insuficiente");
        return 1;
    }

    for(int i = 0; i < n; i++){
        printf("Digite o %d numero: ", i + 1);
        scanf("%d", &vetor[i]);

        soma = soma + vetor[i];

        if(i == 0 || vetor[i] > maior){
            maior = vetor[i];
        }
    }

    printf("Soma: %d\n", soma);
    printf("Maior: %d", maior);

    free(vetor);
}