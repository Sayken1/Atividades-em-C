/*17. Sim ou Não?
Leia uma resposta, converta-a toda para minúsculas com tolower e compare com "sim" usando strcmp.
Assim, SIM, Sim e sIm contam como sim.
Entrada exemplo: SiM
Saída exemplo:
 Resposta: sim*/
 
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define TAM_RESPOSTA 50

void para_minusculas(char *texto)
{
    for (int i = 0; texto[i] != '\0'; i++) {
        texto[i] = (char)tolower((unsigned char)texto[i]);
    }
}

int main(void)
{
    char resposta[TAM_RESPOSTA];

    printf("Digite sua resposta: ");
    scanf("%49s", resposta);

    para_minusculas(resposta);

    if (strcmp(resposta, "sim") == 0) {
        printf("Resposta: sim\n");
    } else {
        printf("Resposta: nao\n");
    }
    return 0;
}
