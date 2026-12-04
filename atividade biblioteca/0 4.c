/*4. Média de Notas Dinâmica
Leia n, aloque um vetor de n notas float e mostre a média.
Entrada exemplo: n=3 → 7 8 9.5
Saída exemplo:
Media: 8.166667*/


#include <stdio.h>
#include <stdlib.h>

int main(){
    int n;
    float soma = 0;

    printf("Digite a quantidade de notas: ");
    scanf("%d", &n);

    if(n <= 0){
        printf("Quantidade invalida");
        return 1;
    }

    float *notas = malloc(n * sizeof(float));

    if(notas == NULL){
        printf("Memoria insuficiente");
        return 1;
    }

    for(int i = 0; i < n; i++){
        printf("Digite a %d nota: ", i + 1);
        scanf("%f", &notas[i]);

        soma = soma + notas[i];
    }

    printf("Media: %.2f", soma / n);

    free(notas);
}