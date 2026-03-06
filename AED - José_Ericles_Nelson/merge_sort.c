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

void merge(char* v[], int inicio, int meio, int fim) {
    int n1 = meio - inicio + 1;
    int n2 = fim - meio;

    char** L = malloc(n1 * sizeof(char*));
    char** R = malloc(n2 * sizeof(char*));

    for (int i=0; i<n1; i++) L[i] = v[inicio+i];
    for (int j=0; j<n2; j++) R[j] = v[meio+1+j];

    int i=0, j=0, k=inicio;

    while (i<n1 && j<n2) {
        if (strcmp(L[i], R[j]) <= 0)
            v[k++] = L[i++];
        else
            v[k++] = R[j++];
    }

    while (i<n1) v[k++] = L[i++];
    while (j<n2) v[k++] = R[j++];

    free(L);
    free(R);
}

void merge_sort(char* v[], int inicio, int fim) {
    if (inicio < fim) {
        int meio = (inicio + fim) / 2;
        merge_sort(v, inicio, meio);
        merge_sort(v, meio+1, fim);
        merge(v, inicio, meio, fim);
    }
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

    clock_t ini = clock();
    merge_sort(nomes, 0, n-1);
    clock_t fim = clock();

    printf("%d strings ordenadas em %.2f segundos\n",
        n, (double)(fim-ini)/CLOCKS_PER_SEC);
}
