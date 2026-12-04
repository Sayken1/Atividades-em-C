/*27. Cronometrando
Use clock() para medir quanto tempo leva para somar os números de 1 a 100.000.000 (use long long).
Mostre a soma e o tempo com 2 casas decimais.
Saída exemplo:
 Soma: 5000000050000000
 Tempo: 0.21 segundos*/
 
#include <stdio.h>
#include <time.h>

#define LIMITE 100000000LL

long long somar_ate(long long limite)
{
    long long soma = 0;

    for (long long i = 1; i <= limite; i++) {
        soma += i;
    }
    return soma;
}

int main(void)
{
    clock_t inicio = clock();
    long long soma = somar_ate(LIMITE);
    clock_t fim = clock();

    double tempo = (double)(fim - inicio) / CLOCKS_PER_SEC;

    printf("Soma: %lld\n", soma);
    printf("Tempo: %.2f segundos\n", tempo);
    return 0;
}
