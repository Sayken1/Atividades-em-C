/*29. Texto para Número
Leia dois números como texto (%s), converta-os com atoi e mostre a soma e o valor absoluto da soma
(abs).
Entrada exemplo: -45 12
Saída exemplo:
 Soma: -33
 Absoluto: 33*/
 
#include <stdio.h>
#include <stdlib.h>

#define TAM_TEXTO 30

int main(void)
{
    char texto1[TAM_TEXTO], texto2[TAM_TEXTO];
    int numero1, numero2, soma;

    printf("Digite dois numeros: ");
    scanf("%29s %29s", texto1, texto2);

    numero1 = atoi(texto1);
    numero2 = atoi(texto2);
    soma = numero1 + numero2;

    printf("Soma: %d\n", soma);
    printf("Absoluto: %d\n", abs(soma));
    return 0;
}
