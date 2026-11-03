/*22. Lendo um Número
O arquivo numero.txt contém um número inteiro. Leia-o e mostre o dobro.
Arquivo numero.txt:
21
Saída exemplo:
Dobro: 42*/


#include <stdio.h>

int numero;

int main(){
FILE *arq = fopen("./arq/numero22.txt", "r");

    if(arq == NULL){
        arq = fopen("./arq/numero22.txt", "w");
        if(arq == NULL){
            return 1;
        }
    }
    
    fprintf(arq,"Digite um numero:\n");
    fscanf(arq, "%d", &numero);
    fclose(arq);

    printf("Dobro: %d", numero * 2);
}