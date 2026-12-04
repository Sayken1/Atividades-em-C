# Bibliotecas Padrão, Memória Dinâmica e Testes em C

Até agora você trabalhou só com `<stdio.h>` e escreveu na mão funções como `tamanho()`, `copia()`, `iguais()` e `eh_maiuscula()`. Isso não foi perda de tempo: agora que você sabe **como** elas funcionam por dentro, vai conhecer as versões prontas que o C já traz, aprender a pedir memória ao sistema enquanto o programa roda, gerar números aleatórios, medir tempo — e, principalmente, **testar** o seu código e guardar tudo numa biblioteca sua.

| Parte | Biblioteca | Assunto |
|---|---|---|
| 1 | `<stdlib.h>` | Alocação dinâmica: `malloc`, `calloc`, `realloc`, `free` |
| 2 | `<string.h>` | Funções prontas para strings |
| 3 | `<ctype.h>` | Classificar e converter caracteres |
| 4 | `<stdlib.h>` + `<time.h>` | Números aleatórios |
| 5 | `<time.h>` | Tempo, data e hora |
| 6 | `<stdlib.h>` | Extras: `abs`, `atoi` |
| 7 | `<assert.h>` + sua biblioteca | Testes |
| 8 | — | Organizando tudo na sua biblioteca `util` |

Compile sempre com os avisos ligados — eles pegam muitos erros de memória antes de o programa rodar:

```bash
gcc -Wall -Wextra programa.c -o programa
```

---

## Parte 1 — Alocação Dinâmica de Memória

### 1.1 O problema

Até agora, todo vetor tinha tamanho fixo, escolhido **antes** de o programa rodar:

```c
int notas[50];   // e se a turma tiver 51 alunos? E se tiver 3, para que 50?
```

Com **alocação dinâmica**, o programa pede ao sistema exatamente a quantidade de memória de que precisa, **durante a execução** — por exemplo, depois de perguntar ao usuário quantos alunos existem.

### 1.2 `malloc` e `free`

```c
#include <stdio.h>
#include <stdlib.h>

int main() {
    int n;
    scanf("%d", &n);

    int *v = malloc(n * sizeof(int));   // pede espaço para n inteiros
    if (v == NULL) {                    // o sistema pode negar!
        printf("Memoria insuficiente\n");
        return 1;
    }

    int soma = 0;
    for (int i = 0; i < n; i++) {
        scanf("%d", &v[i]);             // usa como um vetor normal
        soma += v[i];
    }
    printf("Soma: %d\n", soma);

    free(v);                            // devolve a memoria
    return 0;
}
```

```
Entrada: 4
         10 20 30 40
Saída:   Soma: 100
```

| Parte | O que faz |
|---|---|
| `malloc(bytes)` | Reserva `bytes` de memória e devolve o **endereço** do começo (ou `NULL` se não conseguir) |
| `n * sizeof(int)` | "`n` vezes o tamanho de um `int`" — nunca escreva o número de bytes na mão |
| `int *v = ...` | O endereço vai para um ponteiro, que depois é usado como vetor (`v[i]`) |
| `free(v)` | Devolve a memória ao sistema |

> 💡 Lembra da Parte 1 do material de ponteiros? O nome de um vetor é um endereço. É por isso que um ponteiro devolvido pelo `malloc` funciona igualzinho a um vetor.

### 1.3 A regra de ouro: todo `malloc` tem o seu `free`

A memória do `malloc` **não é liberada sozinha** quando a função termina (diferente das variáveis comuns). Se você esquece o `free`, a memória fica presa até o programa acabar — isso se chama **vazamento de memória** (*memory leak*). Num programa que roda por horas, vazamentos vão consumindo a memória do computador.

### 1.4 `calloc`: memória já zerada

```c
int *contagem = calloc(26, sizeof(int));   // 26 inteiros, todos valendo 0
```

| Função | Parâmetros | Conteúdo inicial |
|---|---|---|
| `malloc(n * sizeof(T))` | total de bytes | lixo (valores aleatórios) |
| `calloc(n, sizeof(T))` | quantidade, tamanho de cada | tudo **zerado** |

Use `calloc` quando o vetor for um **contador** ou **acumulador** que precisa começar em 0.

### 1.5 `realloc`: mudando o tamanho

`realloc` aumenta (ou diminui) um bloco já alocado, **mantendo** os valores que estavam lá:

```c
#include <stdio.h>
#include <stdlib.h>

int main() {
    int *v = malloc(3 * sizeof(int));
    if (v == NULL) return 1;
    v[0] = 10; v[1] = 20; v[2] = 30;

    int *novo = realloc(v, 5 * sizeof(int));   // agora com espaco para 5
    if (novo == NULL) {
        free(v);                               // se falhar, v continua valendo
        return 1;
    }
    v = novo;
    v[3] = 40; v[4] = 50;

    for (int i = 0; i < 5; i++) {
        printf("%d ", v[i]);
    }
    printf("\n");
    free(v);
    return 0;
}
```

```
10 20 30 40 50
```

> ⚠️ Repare no ponteiro auxiliar `novo`. Se você escrever `v = realloc(v, ...)` e o `realloc` falhar, ele devolve `NULL` e você **perde** o endereço do bloco antigo (que continua alocado) — um vazamento.

### 1.6 Vetor que cresce

Juntando `realloc` com um contador, dá para ler "quantos valores o usuário quiser":

```c
int *v = NULL;   // realloc(NULL, ...) funciona igual a malloc
int n = 0, x;

while (scanf("%d", &x) == 1 && x != -1) {
    int *novo = realloc(v, (n + 1) * sizeof(int));
    if (novo == NULL) { free(v); return 1; }
    v = novo;
    v[n] = x;
    n++;
}
// ... usa v[0] ate v[n-1] ...
free(v);
```

### 1.7 Alocação em funções

Como a memória do `malloc` sobrevive ao fim da função, uma função pode **criar** um vetor e devolvê-lo:

```c
int *cria_vetor(int n) {
    int *v = malloc(n * sizeof(int));
    return v;            // quem chamou fica responsavel pelo free
}
```

Isso **não** funciona com vetores comuns: um `int v[10]` declarado dentro da função deixa de existir quando ela termina.

### 1.8 Erros comuns com memória dinâmica

| Erro | Exemplo | Consequência |
|---|---|---|
| Esquecer o `free` | `malloc` sem `free` | Vazamento de memória |
| Não testar `NULL` | `int *v = malloc(...); v[0] = 1;` | Se faltou memória, o programa cai |
| Usar depois de liberar | `free(v); printf("%d", v[0]);` | Comportamento imprevisível |
| Liberar duas vezes | `free(v); free(v);` | O programa pode cair |
| Errar o tamanho | `malloc(n)` em vez de `malloc(n * sizeof(int))` | Reserva bytes de menos e escreve fora do bloco |
| Sair do bloco | `v[n] = 0;` num bloco de `n` posições | Mesmo erro de sair do vetor, só que mais difícil de perceber |

> 💡 No Linux existe o programa **valgrind**, que roda o seu programa e avisa se há vazamentos ou acessos inválidos: `valgrind ./programa`. Se no final aparecer `All heap blocks were freed`, está tudo liberado.

---

## Parte 2 — `<string.h>`: Strings Prontas

### 2.1 Você já fez isso na mão

| Você escreveu | Versão pronta | O que faz |
|---|---|---|
| `tamanho(s)` | `strlen(s)` | Quantidade de caracteres (sem o `'\0'`) |
| `copia(destino, origem)` | `strcpy(destino, origem)` | Copia `origem` para `destino` |
| `iguais(a, b)` | `strcmp(a, b) == 0` | Compara duas strings |
| `junta(...)` no fim de outra | `strcat(destino, origem)` | Acrescenta `origem` no fim de `destino` |
| buscar um caractere | `strchr(s, c)` | Primeira ocorrência de `c` |
| buscar um trecho | `strstr(s, trecho)` | Primeira ocorrência de `trecho` |

### 2.2 `strlen`, `strcpy`, `strcat`

```c
#include <stdio.h>
#include <string.h>

int main() {
    char nome[30] = "Ana";
    char completo[60];

    strcpy(completo, nome);        // completo = "Ana"
    strcat(completo, " ");         // completo = "Ana "
    strcat(completo, "Souza");     // completo = "Ana Souza"

    printf("%s tem %d caracteres\n", completo, (int) strlen(completo));
    return 0;
}
```

```
Ana Souza tem 9 caracteres
```

> ⚠️ `strcpy` e `strcat` **não conferem** se o destino tem espaço. Copiar uma string de 100 letras para um `char destino[10]` escreve fora do vetor. **Você** é responsável por garantir o espaço.

`strncpy(destino, origem, n)` copia **no máximo** `n` caracteres. Ele não coloca o `'\0'` sozinho quando a origem é maior que `n`, então complete na mão:

```c
char inicio[4];
strncpy(inicio, "Programa", 3);
inicio[3] = '\0';                  // inicio = "Pro"
```

### 2.3 `strcmp`: comparando

`strcmp(a, b)` devolve um número:

| Resultado | Significa |
|---|---|
| `0` | `a` e `b` são **iguais** |
| negativo (`< 0`) | `a` vem **antes** de `b` na ordem do dicionário |
| positivo (`> 0`) | `a` vem **depois** de `b` |

```c
if (strcmp(senha, "1234") == 0) {
    printf("Acesso liberado\n");
}
```

> ⚠️ A ordem é a da tabela de caracteres: todas as maiúsculas vêm **antes** das minúsculas (`"Zebra"` vem antes de `"abacaxi"`). Para comparar sem diferenciar maiúsculas, converta antes com a `ctype.h` (Parte 3).

### 2.4 `strchr` e `strstr`: procurando

Os dois devolvem um **ponteiro** para onde encontraram, ou `NULL` se não encontraram. Para saber a posição, use a subtração de ponteiros:

```c
#include <stdio.h>
#include <string.h>

int main() {
    char texto[] = "programacao";

    char *p = strchr(texto, 'g');
    if (p != NULL) {
        printf("'g' na posicao %d\n", (int) (p - texto));
    }

    if (strstr(texto, "grama") != NULL) {
        printf("Contem \"grama\"\n");
    }
    return 0;
}
```

```
'g' na posicao 3
Contem "grama"
```

### 2.5 Lendo frases com espaços: `fgets` no teclado

O `scanf("%s")` para no primeiro espaço. Para ler uma frase inteira, use `fgets` com `stdin` (o "arquivo" do teclado):

```c
char frase[100];
fgets(frase, 100, stdin);

int n = strlen(frase);
if (n > 0 && frase[n - 1] == '\n') {   // o fgets guarda o Enter
    frase[n - 1] = '\0';               // remove
}
```

> ⚠️ Se você usou `scanf("%d", ...)` antes, o Enter que sobrou no teclado faz o `fgets` seguinte ler uma linha **vazia**. Uma solução é usar `getchar();` logo depois do `scanf` para consumir esse Enter.

### 2.6 String alocada dinamicamente

Juntando as Partes 1 e 2: alocar **exatamente** o espaço de uma string.

```c
char buffer[100];
scanf("%s", buffer);

char *copia = malloc(strlen(buffer) + 1);   // + 1 para o '\0'!
if (copia != NULL) {
    strcpy(copia, buffer);
    printf("%s\n", copia);
    free(copia);
}
```

Esquecer o `+ 1` é um dos erros mais comuns em C: a string cabe, mas o `'\0'` é escrito fora do bloco.

---

## Parte 3 — `<ctype.h>`: Caracteres

### 3.1 Perguntas sobre um caractere

Todas recebem um caractere e devolvem **verdadeiro (diferente de 0)** ou **falso (0)**:

| Função | Verdadeiro quando o caractere é... | Você fez na mão |
|---|---|---|
| `isalpha(c)` | letra (`a`–`z`, `A`–`Z`) | — |
| `isdigit(c)` | dígito (`0`–`9`) | — |
| `isalnum(c)` | letra **ou** dígito | — |
| `isspace(c)` | espaço, `\n`, `\t` | — |
| `isupper(c)` | letra maiúscula | `eh_maiuscula(c)` |
| `islower(c)` | letra minúscula | — |
| `ispunct(c)` | pontuação (`.`, `,`, `!`, `?`…) | — |

### 3.2 Convertendo

| Função | Faz | Você fez na mão |
|---|---|---|
| `toupper(c)` | devolve a maiúscula (ou o próprio `c`, se não for letra minúscula) | `c - 'a' + 'A'` |
| `tolower(c)` | devolve a minúscula | — |

Repare: elas **devolvem** o novo caractere, não alteram a variável. É preciso guardar o resultado:

```c
s[i] = toupper(s[i]);
```

### 3.3 Exemplo: senha forte

```c
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int senha_forte(char *s) {
    int maiuscula = 0, minuscula = 0, digito = 0;
    for (int i = 0; s[i] != '\0'; i++) {
        if (isupper(s[i])) maiuscula = 1;
        if (islower(s[i])) minuscula = 1;
        if (isdigit(s[i])) digito = 1;
    }
    return strlen(s) >= 8 && maiuscula && minuscula && digito;
}

int main() {
    char senha[50];
    scanf("%s", senha);
    if (senha_forte(senha)) {
        printf("Senha forte\n");
    } else {
        printf("Senha fraca\n");
    }
    return 0;
}
```

```
Entrada: Prog2026x   →   Senha forte
Entrada: senha123    →   Senha fraca
```

> ⚠️ As funções da `ctype.h` trabalham só com os caracteres simples da tabela ASCII. Letras acentuadas (`á`, `ç`, `ã`) **não** são reconhecidas como letras. Nos exercícios, use textos sem acento.

---

## Parte 4 — Números Aleatórios

### 4.1 `rand` e `srand`

```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));        // UMA vez, no comeco do programa

    for (int i = 0; i < 5; i++) {
        int dado = rand() % 6 + 1;   // 1 a 6
        printf("%d ", dado);
    }
    printf("\n");
    return 0;
}
```

```
4 1 6 6 2      (muda a cada execução)
```

| Parte | O que faz |
|---|---|
| `rand()` | Devolve um inteiro "aleatório" entre 0 e `RAND_MAX` (um número grande) |
| `rand() % 6` | O resto da divisão por 6: um número de 0 a 5 |
| `+ 1` | Desloca para 1 a 6 |
| `srand(semente)` | Define o **ponto de partida** da sequência |
| `time(NULL)` | O horário atual em segundos — muda a cada execução |

### 4.2 Por que precisa da semente?

O `rand` não é aleatório de verdade: ele calcula cada número a partir do anterior, começando de uma **semente**. Mesma semente → mesma sequência. Sem `srand`, a semente é sempre a mesma, e o seu "dado" sai igual toda vez que o programa roda.

Isso tem um lado bom: para **testar** um programa com números aleatórios, use uma semente fixa (`srand(42)`), e a sequência fica repetível.

> ⚠️ Chame `srand` **uma vez só**, no começo da `main`. Chamar `srand(time(NULL))` dentro de um laço reinicia a sequência a cada volta, e como o `time` só muda de segundo em segundo, você recebe o **mesmo número** várias vezes.

### 4.3 Número entre `min` e `max`

```c
int aleatorio(int min, int max) {
    return rand() % (max - min + 1) + min;
}
```

`aleatorio(10, 20)` devolve um número de 10 a 20, incluindo os dois.

### 4.4 Embaralhando um vetor

O jeito clássico de embaralhar (algoritmo de **Fisher-Yates**): do último elemento para o primeiro, troque cada posição com uma posição sorteada entre 0 e ela mesma.

```c
void embaralha(int *v, int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);   // posicao sorteada entre 0 e i
        int temp = v[i];
        v[i] = v[j];
        v[j] = temp;
    }
}
```

---

## Parte 5 — `<time.h>`: Tempo, Data e Hora

### 5.1 Segundos e diferenças

| Função | Devolve |
|---|---|
| `time(NULL)` | Segundos desde 01/01/1970 (tipo `time_t`) |
| `difftime(fim, inicio)` | Diferença em segundos entre dois `time_t` (tipo `double`) |

```c
time_t inicio = time(NULL);
printf("Digite seu nome: ");
scanf("%s", nome);
time_t fim = time(NULL);
printf("Voce levou %.0f segundos\n", difftime(fim, inicio));
```

### 5.2 Medindo o tempo do processador: `clock`

`time` mede em segundos inteiros — grosseiro demais para medir um trecho de código. Para isso, use `clock()`, que conta o tempo de processador gasto pelo programa:

```c
#include <stdio.h>
#include <time.h>

int main() {
    clock_t inicio = clock();

    long long soma = 0;
    for (long long i = 0; i < 100000000; i++) {
        soma += i;
    }

    clock_t fim = clock();
    double segundos = (double) (fim - inicio) / CLOCKS_PER_SEC;
    printf("Soma: %lld\n", soma);
    printf("Tempo: %f segundos\n", segundos);
    return 0;
}
```

```
Soma: 4999999950000000
Tempo: 0.187000 segundos      (depende do computador)
```

> 💡 `long long` é um inteiro maior que o `int` (que só vai até uns 2 bilhões). Ele usa `%lld` no `printf`.

### 5.3 Data e hora formatadas

```c
#include <stdio.h>
#include <time.h>

int main() {
    time_t agora = time(NULL);
    struct tm *t = localtime(&agora);      // separa em dia, mes, hora...

    char texto[50];
    strftime(texto, 50, "%d/%m/%Y %H:%M", t);
    printf("Agora: %s\n", texto);

    printf("Ano: %d\n", t->tm_year + 1900);   // tm_year conta a partir de 1900
    return 0;
}
```

```
Agora: 23/10/2026 18:51
Ano: 2026
```

| Código no `strftime` | Significa | Exemplo |
|---|---|---|
| `%d` | dia (2 dígitos) | `23` |
| `%m` | mês (2 dígitos) | `10` |
| `%Y` | ano (4 dígitos) | `2026` |
| `%H` | hora (00–23) | `18` |
| `%M` | minutos | `51` |
| `%S` | segundos | `07` |

`localtime` devolve um ponteiro para uma `struct tm` — por isso o acesso é com `->` (lembra da Parte 2 do material de structs?). Os campos mais úteis: `tm_mday` (dia), `tm_mon` (mês **de 0 a 11**), `tm_year` (anos desde 1900), `tm_hour`, `tm_min`, `tm_sec`.

---

## Parte 6 — Extras da `<stdlib.h>`

| Função | Faz | Exemplo |
|---|---|---|
| `abs(x)` | Valor absoluto de um `int` | `abs(-7)` → `7` |
| `atoi(s)` | Converte texto em `int` | `atoi("123")` → `123` |
| `atof(s)` | Converte texto em `double` | `atof("3.5")` → `3.5` |

```c
char texto[20] = "-45";
int n = atoi(texto);
printf("%d %d\n", n, abs(n));   // -45 45
```

> ⚠️ `atoi` não avisa quando o texto não é um número: `atoi("abc")` devolve `0`, e não dá para saber se o texto era `"0"` ou lixo. Quando isso importar, confira antes com `isdigit` (Parte 3).

---

## Parte 7 — Testes

### 7.1 Por que testar?

Testar é escrever um programa que **confere** se as suas funções devolvem o que deveriam. Em vez de rodar e olhar a tela toda vez, você escreve o que espera uma vez só, e o computador confere sempre que você mudar algo.

### 7.2 `assert`

A `<assert.h>` traz o `assert(condicao)`: se a condição for falsa, o programa **para na hora** e mostra qual linha falhou.

```c
#include <stdio.h>
#include <assert.h>

int quadrado(int x) {
    return x * x;
}

int main() {
    assert(quadrado(3) == 9);
    assert(quadrado(0) == 0);
    assert(quadrado(-4) == 16);
    printf("Todos os testes passaram\n");
    return 0;
}
```

Se algum falhar, a saída é parecida com:
```
programa: teste.c:9: main: Assertion `quadrado(-4) == 16' failed.
Aborted
```

O problema do `assert` é que ele **para no primeiro erro**: você não fica sabendo se os outros testes passariam.

### 7.3 Sua própria biblioteca de testes

Uma biblioteca simples que **conta** acertos e falhas e mostra um resumo no final:

**`testes.h`**
```c
#ifndef TESTES_H
#define TESTES_H

void verifica_int(int obtido, int esperado, char *descricao);
void verifica_str(char *obtido, char *esperado, char *descricao);
int resumo();

#endif
```

**`testes.c`**
```c
#include <stdio.h>
#include <string.h>
#include "testes.h"

int total_testes = 0;
int total_falhas = 0;

void verifica_int(int obtido, int esperado, char *descricao) {
    total_testes++;
    if (obtido == esperado) {
        printf("[OK]    %s\n", descricao);
    } else {
        printf("[FALHA] %s (esperado %d, obtido %d)\n", descricao, esperado, obtido);
        total_falhas++;
    }
}

void verifica_str(char *obtido, char *esperado, char *descricao) {
    total_testes++;
    if (strcmp(obtido, esperado) == 0) {
        printf("[OK]    %s\n", descricao);
    } else {
        printf("[FALHA] %s (esperado \"%s\", obtido \"%s\")\n", descricao, esperado, obtido);
        total_falhas++;
    }
}

int resumo() {
    printf("\n%d testes, %d falhas\n", total_testes, total_falhas);
    return total_falhas;
}
```

**Usando:**
```c
#include <stdio.h>
#include <string.h>
#include "testes.h"

int main() {
    verifica_int(strlen("casa"), 4, "strlen de casa");
    verifica_int(strlen(""), 0, "strlen de string vazia");
    verifica_str("abc", "abc", "strings iguais");
    verifica_int(2 + 2, 5, "teste errado de proposito");
    return resumo();
}
```

```bash
gcc -Wall -Wextra teste_exemplo.c testes.c -o teste_exemplo
./teste_exemplo
```

```
[OK]    strlen de casa
[OK]    strlen de string vazia
[OK]    strings iguais
[FALHA] teste errado de proposito (esperado 5, obtido 4)

4 testes, 1 falhas
```

O `return resumo();` faz o programa terminar com código **0 se tudo passou** e diferente de 0 se algo falhou — é assim que ferramentas automáticas sabem se os testes passaram.

### 7.4 O que testar

Bons testes cobrem três tipos de caso:

| Tipo | Exemplo para uma função `inverte(s)` |
|---|---|
| **Caso comum** | `"abc"` → `"cba"` |
| **Caso de borda** | `""` (vazia) → `""`; `"a"` → `"a"` |
| **Caso especial** | `"arara"` → `"arara"` (palíndromo) |

### 7.5 Testando o que é aleatório

Não dá para saber qual número o `rand` vai sortear, mas dá para testar **propriedades** que sempre valem:

```c
int dentro = 1;
for (int i = 0; i < 1000; i++) {
    int x = aleatorio(1, 6);
    if (x < 1 || x > 6) {
        dentro = 0;
    }
}
verifica_int(dentro, 1, "1000 sorteios entre 1 e 6");
```

Outras propriedades úteis: depois de embaralhar, o vetor tem a **mesma soma** e os **mesmos elementos**; com a mesma semente, a sequência sai **igual**.

---

## Parte 8 — A sua Biblioteca `util`

Você já sabe criar bibliotecas (material "Criando sua Própria Biblioteca em C"). A ideia agora é juntar numa biblioteca `util` as funções que você vai usar de novo e de novo, **cada uma com seus testes**:

```
meu_projeto/
├── util.h          ← declaracoes
├── util.c          ← implementacoes
├── testes.h        ← sua biblioteca de testes
├── testes.c
├── testa_util.c    ← main que testa o util
└── programa.c      ← main de verdade, que usa o util
```

**`util.h`** (começo)
```c
#ifndef UTIL_H
#define UTIL_H

int aleatorio(int min, int max);
char *duplica(char *s);

#endif
```

**`util.c`** (começo)
```c
#include <stdlib.h>
#include <string.h>
#include "util.h"

int aleatorio(int min, int max) {
    return rand() % (max - min + 1) + min;
}

char *duplica(char *s) {
    char *copia = malloc(strlen(s) + 1);
    if (copia != NULL) {
        strcpy(copia, s);
    }
    return copia;            // quem chamou deve dar free
}
```

**`testa_util.c`**
```c
#include <stdlib.h>
#include "util.h"
#include "testes.h"

int main() {
    srand(42);

    char *c = duplica("teste");
    verifica_str(c, "teste", "duplica copia o texto");
    free(c);

    int dentro = 1;
    for (int i = 0; i < 1000; i++) {
        int x = aleatorio(1, 6);
        if (x < 1 || x > 6) dentro = 0;
    }
    verifica_int(dentro, 1, "aleatorio fica entre 1 e 6");

    return resumo();
}
```

Compilando os testes e o programa — os mesmos `.c` da biblioteca entram nos dois:

```bash
gcc -Wall -Wextra testa_util.c util.c testes.c -o testa_util
gcc -Wall -Wextra programa.c util.c -o programa
```

```
[OK]    duplica copia o texto
[OK]    aleatorio fica entre 1 e 6

2 testes, 0 falhas
```

> 💡 Adquira o hábito: **escreveu uma função nova no `util`, escreveu o teste dela no `testa_util.c`**. Quando você mudar alguma coisa depois, basta rodar `./testa_util` para saber se quebrou algo.

---

## Resumo

| Biblioteca | Funções | Lembrete |
|---|---|---|
| `<stdlib.h>` | `malloc`, `calloc`, `realloc`, `free` | Teste `NULL`; todo `malloc` tem seu `free` |
| `<stdlib.h>` | `rand`, `srand`, `abs`, `atoi`, `atof` | `srand` uma vez só |
| `<string.h>` | `strlen`, `strcpy`, `strncpy`, `strcat`, `strcmp`, `strchr`, `strstr` | Garanta espaço no destino; `+ 1` para o `'\0'` |
| `<ctype.h>` | `isalpha`, `isdigit`, `isalnum`, `isspace`, `isupper`, `islower`, `ispunct`, `toupper`, `tolower` | Não reconhece acentos |
| `<time.h>` | `time`, `difftime`, `clock`, `localtime`, `strftime` | `tm_mon` vai de 0 a 11; `tm_year` desde 1900 |
| `<assert.h>` | `assert` | Para no primeiro erro |
| `testes.h` (sua) | `verifica_int`, `verifica_str`, `resumo` | `return resumo();` no fim da `main` |
