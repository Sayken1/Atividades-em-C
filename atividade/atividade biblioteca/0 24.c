/*24. Mesma Semente, Mesma Sequência
Chame srand(42) e guarde 5 sorteios num vetor a. Chame srand(42) de novo e guarde mais 5 sorteios
em b. Compare os dois vetores.
Saída exemplo:
 As duas sequencias sao iguais*/
 
#include <stdio.h>
#include <stdlib.h>

#define QTD_SORTEIOS 5
#define SEMENTE      42
#define VALOR_MAXIMO 100

void gerar_sequencia(int vetor[], int tamanho, unsigned int semente)
{
    srand(semente);
    for (int i = 0; i < tamanho; i++) {
        vetor[i] = rand() % VALOR_MAXIMO + 1;
    }
}

int sequencias_iguais(const int a[], const int b[], int tamanho)
{
    for (int i = 0; i < tamanho; i++) {
        if (a[i] != b[i]) {
            return 0;
        }
    }
    return 1;
}

int main(void)
{
    int a[QTD_SORTEIOS];
    int b[QTD_SORTEIOS];

    gerar_sequencia(a, QTD_SORTEIOS, SEMENTE);
    gerar_sequencia(b, QTD_SORTEIOS, SEMENTE);

    if (sequencias_iguais(a, b, QTD_SORTEIOS)) {
        printf("As duas sequencias sao iguais\n");
    } else {
        printf("As duas sequencias sao diferentes\n");
    }
    return 0;
}
