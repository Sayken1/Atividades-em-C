/*24. Somando um Arquivo
Leia todos os números inteiros do arquivo numeros.txt (quantos houver) e mostre a soma.
Arquivo numeros.txt:
5
10
15
20
Saída exemplo:
Soma: 50
💡 while (fscanf(arq, "%d", &x) == 1) repete enquanto conseguir ler um número*/


#include <stdio.h>

int main() {
    int numero;
    int soma = 0;

    // 1. Abre para escrita/anexar o novo número digitado
    FILE *arq = fopen("./arq/numeros24.txt", "a");
    if(arq == NULL){
        // Se não existir, tenta criar com "w"
        arq = fopen("./arq/numeros24.txt", "w");
        if(arq == NULL){
            return 1;
        }
    }

    printf("Digite um numero:\n");
    scanf("%d", &numero);
    fprintf(arq, "%d ", numero); // Adiciona o número no final
    fclose(arq); // Fecha o arquivo após escrever

    // 2. Abre novamente o arquivo APENAS para leitura ("r")
    arq = fopen("./arq/numeros24.txt", "r");
    if (arq == NULL) {
        return 1;
    }

    // 3. Lê todos os números do arquivo e acumula a soma
    while(fscanf(arq, "%d", &numero) == 1){
        soma = soma + numero;
    }

    fclose(arq); // Fecha o arquivo após terminar a leitura

    printf("Soma: %d\n", soma);
}