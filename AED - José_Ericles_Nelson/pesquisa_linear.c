#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STR 50

char** criar_array_nomes(int n) {
    char** arr = malloc(n * sizeof(char*));
    for (int i=0; i<n; i++)
        arr[i] = malloc(MAX_STR);
    return arr;
}

int pesquisa_sequencial(char* v[], int n, char* alvo) {
    for (int i=0; i<n; i++)
        if (strcmp(v[i], alvo) == 0)
            return i;
    return -1;
}

int main() {
    FILE* fp = fopen("words1000000.txt", "rt");
    if (!fp) return 1;

    int n;
    char aux[MAX_STR];
    n = atoi(fgets(aux, MAX_STR, fp));

    char** nomes = criar_array_nomes(n);

    for (int i=0; i<n; i++) {
        fgets(nomes[i], MAX_STR, fp);
        if (nomes[i][strlen(nomes[i])-1] < ' ')
            nomes[i][strlen(nomes[i])-1] = '\0';
    }

    char alvo[MAX_STR];
    printf("Digite a palavra que deseja pesquisar: ");
    scanf("%s", alvo);

    clock_t ini = clock();
    int pos = pesquisa_sequencial(nomes, n, alvo);
    clock_t fim = clock();

    if (pos >= 0)
        printf("Encontrado na posicao %d\n", pos);
    else
        printf("Nao encontrado.\n");

    printf("Tempo: %.6f segundos\n",
        (double)(fim-ini)/CLOCKS_PER_SEC);
}
