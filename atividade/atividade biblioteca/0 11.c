/*11. Contém o Trecho?
Leia uma palavra e um trecho e use strstr para dizer se a palavra contém o trecho.
Entrada exemplo: programacao grama
Saída exemplo:
programacao contem grama*/

#include <stdio.h>
#include <string.h>

int main(){
    char palavra[100];
    char trecho[100];

    printf("Digite uma palavra: ");
    scanf("%99s", palavra);

    printf("Digite o trecho que deseja procurar: ");
    scanf("%99s", trecho);

    if(strstr(palavra, trecho) != NULL){
        printf("%s contem %s", palavra, trecho);
    }
    else{
        printf("%s nao contem %s", palavra, trecho);
    }
}