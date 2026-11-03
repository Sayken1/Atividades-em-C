/* QUESTÃO 34 — MMC pelo MDC
Crie a função int mdc(int a, int b) (Algoritmo de Euclides) e a função int mmc(int a, int b), que usa a mdc. Mostre os dois resultados. MDC: 6 MMC: 36 b                      a     b   b    a % b.

FOCO DA QUESTÃO:
- O algoritmo de Euclides repete o resto até zerar; o último divisor não nulo é o MDC.
*/

#include <stdio.h>

int mdc(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

int mmc(int a, int b) {
    return (a * b) / mdc(a,b);
}

int main(){
    int a, b;
    printf("Digite dois números inteiros:\n");
    scanf("%d %d", &a,&b);

    int resultado_mdc = mdc(a,b);
    int resultado_mmc = mmc(a,b);

    printf("MDC: %d\n", resultado_mdc);
    printf("MMC: %d\n", resultado_mmc);
}
