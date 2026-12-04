/*19. Rolando o Dado
Inicie o sorteio com srand(time(NULL)) e mostre o resultado de um dado de 6 lados.
Saída exemplo:
 Dado: 4*/
 
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LADOS_DO_DADO 6

int rolar_dado(void)
{
    return rand() % LADOS_DO_DADO + 1;
}

int main(void)
{
    srand((unsigned int)time(NULL));

    printf("Dado: %d\n", rolar_dado());
    return 0;
}
