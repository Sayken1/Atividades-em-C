/*31. Sua Biblioteca de Testes
Crie testes.h e testes.c com as funções void verifica_int(int obtido, int esperado, char *descricao) e
int resumo(). Teste a própria biblioteca (testa_testes.c).
Saída exemplo:
[OK] 2 + 2
[OK] 10 / 3
[OK] 10 % 3
3 testes, 0 falhas*/
#include "testes.h"

int main(void)
{
    verifica_int(2 + 2, 4, "2 + 2");
    verifica_int(10 / 3, 3, "10 / 3");
    verifica_int(10 % 3, 1, "10 % 3");

    return resumo();
}
