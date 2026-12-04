/*30. Primeiros Asserts
Crie a função int cubo(int x) e teste-a na main com assert para os valores 2, -3 e 0. Se todos
passarem, mostre a mensagem.
Saída exemplo:
 Todos os testes passaram*/
 
#include <stdio.h>
#include <assert.h>

int cubo(int x)
{
    return x * x * x;
}

int main(void)
{
    assert(cubo(2)  ==   8);
    assert(cubo(-3) == -27);
    assert(cubo(0)  ==   0);

    printf("Todos os testes passaram\n");
    return 0;
}
