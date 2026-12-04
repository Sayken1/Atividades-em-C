/*14. Grito
Leia uma palavra e mostre-a toda em maiúsculas, usando toupper.
Entrada exemplo: socorro
Saída exemplo:
SOCORRO*/

#include <stdio.h>
#include <ctype.h>

int main(){
    char palavra[100];

    printf("Digite uma palavra: ");
    scanf("%99s", palavra);

    for(int i = 0; palavra[i] != '\0'; i++){
        palavra[i] = toupper((unsigned char)palavra[i]);
    }

    printf("%s", palavra);
}