/*18. Nome de Usuário
Um nome de usuário é válido se tiver de 3 a 12 caracteres, começar com uma letra (isalpha) e só tiver
letras e dígitos (isalnum). Leia um nome e diga se é válido.
Entrada exemplo: mat_23
Saída exemplo:
 Usuario invalido*/
 
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define TAM_USUARIO  50
#define TAM_MINIMO    3
#define TAM_MAXIMO   12

int usuario_valido(const char *usuario)
{
    int tamanho = (int)strlen(usuario);

    if (tamanho < TAM_MINIMO || tamanho > TAM_MAXIMO) {
        return 0;
    }

    if (!isalpha((unsigned char)usuario[0])) {
        return 0;
    }

    for (int i = 0; usuario[i] != '\0'; i++) {
        if (!isalnum((unsigned char)usuario[i])) {
            return 0;
        }
    }
    return 1;
}

int main(void)
{
    char usuario[TAM_USUARIO];

    printf("Digite um nome de usuario: ");
    scanf("%49s", usuario);

    if (usuario_valido(usuario)) {
        printf("Usuario valido\n");
    } else {
        printf("Usuario invalido\n");
    }
    return 0;
}
