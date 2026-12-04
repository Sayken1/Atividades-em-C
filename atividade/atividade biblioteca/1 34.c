/*34. Criando Vetores
Acrescente int *cria_vetor(int n), que aloca um vetor de n inteiros (ou devolve NULL se n <= 0), e
int soma_vetor(int *v, int n).
Testes mínimos: cria_vetor(5) é diferente de NULL (1); preenchendo com 1, 2, 3, 4, 5, soma_vetor
dá 15; cria_vetor(0) é NULL (1).*/

#include <stdlib.h>
#include "testes.h"

int *cria_vetor(int n)
{
    if (n <= 0) {
        return NULL;
    }
    return malloc(n * sizeof(int));
}

int soma_vetor(int *v, int n)
{
    int soma = 0;

    for (int i = 0; i < n; i++) {
        soma += v[i];
    }
    return soma;
}

int main(void)
{
    int *v = cria_vetor(5);

    verifica_int(v != NULL, 1, "cria_vetor(5) e diferente de NULL");

    if (v != NULL) {
        for (int i = 0; i < 5; i++) {
            v[i] = i + 1;
        }
        verifica_int(soma_vetor(v, 5), 15, "soma_vetor de 1, 2, 3, 4, 5");
        free(v);
    }

    verifica_int(cria_vetor(0) == NULL, 1, "cria_vetor(0) e NULL");

    return resumo();
}
