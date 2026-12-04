/*16. Raio-X da Frase
Leia uma frase com fgets e conte as letras (isalpha), os espaços (só o caractere ' ') e os dígitos
(isdigit).
Entrada exemplo: Ola mundo 2026
Saída exemplo:
 Letras: 8
 Espacos: 2
 Digitos: 4*/
 
#include <stdio.h>
#include <ctype.h>

#define TAM_FRASE 200

void analisar_frase(const char *frase, int *letras, int *espacos, int *digitos)
{
    *letras  = 0;
    *espacos = 0;
    *digitos = 0;

    for (int i = 0; frase[i] != '\0'; i++) {
        if (isalpha((unsigned char)frase[i])) {
            (*letras)++;
        } else if (frase[i] == ' ') {
            (*espacos)++;
        } else if (isdigit((unsigned char)frase[i])) {
            (*digitos)++;
        }
    }
}

int main(void)
{
    char frase[TAM_FRASE];
    int letras, espacos, digitos;

    printf("Digite uma frase: ");
    fgets(frase, sizeof(frase), stdin);

    analisar_frase(frase, &letras, &espacos, &digitos);

    printf("Letras: %d\n", letras);
    printf("Espacos: %d\n", espacos);
    printf("Digitos: %d\n", digitos);
    return 0;
}
