/*35. Lendo Linhas
Acrescente void remove_quebra(char *s), que tira o '\n' do final da string (se houver), e
void le_linha(char *s, int tamanho), que lê uma linha do teclado com fgets e usa a remove_quebra.
Testes mínimos (só da remove_quebra): "ola\n" -> "ola"; "ola" -> "ola"; "" -> ""*/
#include <stdio.h>
#include <string.h>
#include "testes.h"

#define TAM_TEXTO 50

void remove_quebra(char *s)
{
    int tamanho = (int)strlen(s);

    if (tamanho > 0 && s[tamanho - 1] == '\n') {
        s[tamanho - 1] = '\0';
    }
}

void le_linha(char *s, int tamanho)
{
    if (fgets(s, tamanho, stdin) == NULL) {
        s[0] = '\0';
        return;
    }
    remove_quebra(s);
}

int main(void)
{
    char s[TAM_TEXTO];

    strcpy(s, "ola\n");
    remove_quebra(s);
    verifica_str(s, "ola", "remove_quebra de \"ola\\n\"");

    strcpy(s, "ola");
    remove_quebra(s);
    verifica_str(s, "ola", "remove_quebra de \"ola\"");

    strcpy(s, "");
    remove_quebra(s);
    verifica_str(s, "", "remove_quebra de string vazia");

    return resumo();
}
