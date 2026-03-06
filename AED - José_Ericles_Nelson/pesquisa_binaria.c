#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STR 50

// -----------------------------------------------------
// Função para criar um array de strings
// -----------------------------------------------------
char** criar_array_nomes(int n) {
    char** arr = malloc(n * sizeof(char*));
    if (!arr) return NULL;

    for (int i = 0; i < n; i++) {
        arr[i] = malloc(MAX_STR);
        if (!arr[i]) return NULL;
    }
    return arr;
}

// -----------------------------------------------------
// Função de comparação para qsort
// -----------------------------------------------------
int comparar_strings(const void* a, const void* b) {
    const char* s1 = *(const char**)a;
    const char* s2 = *(const char**)b;
    return strcmp(s1, s2);
}

// -----------------------------------------------------
// Pesquisa binária
// -----------------------------------------------------
int pesquisa_binaria(char* v[], int n, char* alvo) {
    int left = 0, right = n - 1;

    while (left <= right) {
        int mid = (left + right) / 2;
        int cmp = strcmp(v[mid], alvo);

        if (cmp == 0) return mid;
        else if (cmp < 0) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

// -----------------------------------------------------
// PROGRAMA PRINCIPAL
// -----------------------------------------------------
int main() {
    FILE* fp = fopen("words1000000.txt", "rt");
    if (!fp) {
        printf("Erro ao abrir arquivo.\n");
        return 1;
    }

    int n;
    char aux[MAX_STR];
    fgets(aux, MAX_STR, fp);
    n = atoi(aux);

    char** nomes = criar_array_nomes(n);
    if (!nomes) {
        printf("Erro a criar memoria.\n");
        return 1;
    }

    // LER PALAVRAS DO ARQUIVO
    for (int i = 0; i < n; i++) {
        fgets(nomes[i], MAX_STR, fp);
        nomes[i][strcspn(nomes[i], "\r\n")] = '\0'; // remover \n
    }
    fclose(fp);

    // ORDENAR SEMPRE ANTES DA PESQUISA
    qsort(nomes, n, sizeof(char*), comparar_strings);

    // MOSTRAR LISTA ORDENADA (se quiser retirar, pode!)
    printf("\n--- LISTA ORDENADA ---\n");
    for (int i = 0; i < n; i++) {
        printf("%5d -> %s\n", i, nomes[i]);
    }

    char alvo[MAX_STR];
    printf("\nDigite a palavra que deseja pesquisar: ");
    scanf("%s", alvo);

    clock_t ini = clock();
    int pos = pesquisa_binaria(nomes, n, alvo);
    clock_t fim = clock();

    if (pos >= 0)
        printf("\nEncontrado na posicao %d\n", pos);
    else
        printf("\nNao encontrado.\n");

    printf("Tempo: %.6f segundos\n",
           (double)(fim - ini) / CLOCKS_PER_SEC);

    return 0;
}