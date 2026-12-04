/*5. String na Medida Certa
Leia uma palavra num char buffer[100]. Depois aloque exatamente o espaço necessário para ela, copie
com strcpy e mostre a cópia e quantos bytes foram alocados.
Entrada exemplo: computador
Saída exemplo:
Copia: computador
Bytes alocados: 11
💡 Não esqueça o espaço do '\0'*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(){
    char buffer[100];

    printf("Digite uma palavra: ");
    scanf("%99s", buffer);

    char *copia = malloc((strlen(buffer) + 1) * sizeof(char));

    if(copia == NULL){
        printf("Memoria insuficiente");
        return 1;
    }

    strcpy(copia, buffer);

    printf("Copia: %s\n", copia);
    printf("Bytes alocados: %d", (int)strlen(copia) + 1);

    free(copia);
}
