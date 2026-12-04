/*26. Data e Hora Agora
Mostre a data e a hora atuais no formato dd/mm/aaaa hh:mm:ss, usando localtime e strftime.
Saída exemplo:
 Agora: 23/10/2026 18:51:07*/
 
#include <stdio.h>
#include <time.h>

#define TAM_TEXTO 30

int main(void)
{
    time_t agora = time(NULL);
    struct tm *data = localtime(&agora);
    char texto[TAM_TEXTO];

    if (data == NULL) {
        printf("Nao foi possivel obter a data e hora.\n");
        return 1;
    }

    strftime(texto, sizeof(texto), "%d/%m/%Y %H:%M:%S", data);
    printf("Agora: %s\n", texto);
    return 0;
}
