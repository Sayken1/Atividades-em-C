/*13. Frase Completa
Leia uma frase com espaços usando fgets, remova o '\n' do final e mostre a frase entre colchetes e o
tamanho dela.
Entrada exemplo: Eu gosto de C
Saída exemplo:
Frase: [Eu gosto de C]
Tamanho: 13*/

#include <stdio.h>
#include <string.h>

int main(){
    char frase[200];

    printf("Digite uma frase: ");
    fgets(frase, sizeof(frase), stdin);

    frase[strcspn(frase, "\n")] = '\0';

    printf("Frase: [%s]\n", frase);
    printf("Tamanho: %zu", strlen(frase));
}