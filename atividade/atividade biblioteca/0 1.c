/*1. Um Inteiro na Memória Dinâmica
Aloque com malloc espaço para um int, guarde o valor 42 nele, imprima e libere a memória.
Saída exemplo:
Valor: 42*/


#include <stdio.h>
#include <stdlib.h>                         

int main(){
    int *numero;

    numero = malloc(sizeof(int));

    if(numero == NULL){
        printf("Memoria insuficiente");
        return 1;
    }

    *numero = 42;

    printf("Valor: %d", *numero);

    free(numero);   
}