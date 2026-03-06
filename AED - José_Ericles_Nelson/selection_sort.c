#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STR 50

void swap_string(char** a, char** b) {
    char* tmp = *a;
    *a = *b;
    *b = tmp;
}

void selection_sort_string(char* v[], int n) {
    for (int i=0; i<n-1; i++) {
        int min = i;
        for (int j=i+1; j<n; j++)
            if (strcmp(v[j], v[min]) < 0)
                min = j;
        swap_string(&v[i], &v[min]);
    }
}

char** criar_array_nomes(int n) {
    char** arr = malloc(n * sizeof(char*));
    for (int i=0; i<n; i++)
        arr[i] = malloc(MAX_STR);
    return arr;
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
    selection_sort_string(nomes, n);
    clock_t fim = clock();

    printf("%d strings ordenadas em %.2f segundos\n",
        n, (double)(fim-ini)/CLOCKS_PER_SEC);
}
