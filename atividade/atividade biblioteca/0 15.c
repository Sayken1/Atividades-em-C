/*15. Contando Dígitos
Leia uma palavra e conte quantos dígitos ela tem, usando isdigit.
Entrada exemplo: abc123x45
Saída exemplo:
Digitos: 5*/

#include <stdio.h>
#include <ctype.h>

int main(){
    char palavra[100];
    int digitos = 0;

    printf("Digite uma palavra: ");
    scanf("%99s", palavra);

    for(int i = 0; palavra[i] != '\0'; i++){
        if(isdigit((unsigned char)palavra[i])){
            digitos++;
        }
    }

    printf("Digitos: %d", digitos);
} 