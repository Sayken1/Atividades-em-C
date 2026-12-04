/*9. Nome Completo
Leia um nome e um sobrenome (uma palavra cada). Monte o nome completo com strcpy e strcat,
separando com um espaço, e mostre também quantos caracteres ele tem.
Entrada exemplo: Ana Souza
Saída exemplo:
Nome completo: Ana Souza (9 caracteres)*/


#include <stdio.h>
#include <string.h>

int main(){
    char nome[50];
    char sobrenome[50];
    char completo[101];

    printf("Digite o nome: ");
    scanf("%49s", nome);

    printf("Digite o sobrenome: ");
    scanf("%49s", sobrenome);

    strcpy(completo, nome);
    strcat(completo, " ");
    strcat(completo, sobrenome);
//coloquei o -1 para nao contar o espaço entre nome e sobrenome.
    printf("Nome completo: %s (%d caracteres)", completo, (int)strlen(completo) -1);
}