/*32. Comparando Textos
Acrescente ao testes a função void verifica_str(char *obtido, char *esperado, char *descricao), que
compara com strcmp. Teste-a no testa_testes.c.
Testes mínimos: strcpy(s, "abc") -> "abc"; strcat de "bom" com "dia" -> "bomdia"; string vazia -> ""*/

#include <string.h>
#include "testes.h"

#define TAM_TEXTO 50

int main(void)
{
    char s[TAM_TEXTO];
    char vazia[TAM_TEXTO] = "";

    strcpy(s, "abc");
    verifica_str(s, "abc", "resultado de strcpy(s, \"abc\")");

    strcpy(s, "bom");
    strcat(s, "dia");
    verifica_str(s, "bomdia", "resultado de strcat de bom com dia");

    verifica_str(vazia, "", "string vazia");

    return resumo();
}
