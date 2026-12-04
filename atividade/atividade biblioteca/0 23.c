/*23. Sorteio de Aluno
Leia 5 nomes para um vetor de strings (char nomes[5][50]) e sorteie um deles.
Entrada exemplo: Ana Bruno Carla Diego Elisa
Saída exemplo:
 Sorteado: Carla

💡 char nomes[5][50] é um vetor de 5 strings de até 49 letras: nomes[i] é a string da posição i.*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define QTD_ALUNOS 5
#define TAM_NOME   50

void ler_nomes(char nomes[][TAM_NOME], int quantidade)
{
    for (int i = 0; i < quantidade; i++) {
        printf("Digite o nome do aluno %d: ", i + 1);
        scanf("%49s", nomes[i]);
    }
}

int main(void)
{
    char nomes[QTD_ALUNOS][TAM_NOME];
    int sorteado;

    ler_nomes(nomes, QTD_ALUNOS);

    srand((unsigned int)time(NULL));
    sorteado = rand() % QTD_ALUNOS;

    printf("Sorteado: %s\n", nomes[sorteado]);
    return 0;
}
