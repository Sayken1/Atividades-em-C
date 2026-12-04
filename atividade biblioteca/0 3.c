/*3. Contador com calloc
Aloque com calloc um vetor de 5 contadores (todos começam em 0). Leia números de 0 a 4 até o usuário
digitar -1 e conte quantas vezes cada um apareceu.
Entrada exemplo: 1 3 1 0 1 -1
Saída exemplo:
0: 1
1: 3
2: 0
3: 1
4: 0*/


#include <stdio.h>
#include <stdlib.h>

int main(){
    int numero;

    int *contador = calloc(5, sizeof(int));

    if(contador == NULL){
        printf("Memoria insuficiente");
        return 1;
    }

    printf("Digite numeros de 0 a 4 (-1 para parar):\n");

    do{
        scanf("%d", &numero);

        if(numero >= 0 && numero <= 4){
            contador[numero]++;
        }

    }while(numero != -1);

    for(int i = 0; i < 5; i++){
        printf("%d: %d\n", i, contador[i]);
    }

    free(contador);
}
/* tive essa ideia tambem alterando o codigo

#include <stdio.h>
#include <stdlib.h>

int main(){
    int numero;
    int tamanho = 5;

    int *contador = calloc(tamanho, sizeof(int));

    if(contador == NULL){
        printf("Memoria insuficiente");
        return 1;
    }

    printf("Digite numeros positivos (-1 para parar):\n");

    do{
        scanf("%d", &numero);

        if(numero >= 0){
            if(numero >= tamanho){
                int novoTamanho = numero + 1;

                int *novo = realloc(contador, novoTamanho * sizeof(int));

                if(novo == NULL){
                    free(contador);
                    printf("Memoria insuficiente");
                    return 1;
                }

                contador = novo;

                for(int i = tamanho; i < novoTamanho; i++){
                    contador[i] = 0;
                }

                tamanho = novoTamanho;
            }

            contador[numero]++;
        }

    }while(numero != -1);

    for(int i = 0; i < tamanho; i++){
        if(contador[i] > 0){
            printf("%d: %d\n", i, contador[i]);
        }
    }

    free(contador);
}
*/