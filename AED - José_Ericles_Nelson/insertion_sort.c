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

void insertion_sort_string(char* v[], int n) {
    for (int i=1; i<n; i++) {
        char* key = v[i];
        int j = i - 1;

        while (j >= 0 && strcmp(v[j], key) > 0) {
            v[j+1] = v[j];
            j--;
        }
        v[j+1] = key;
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
    insertion_sort_string(nomes, n);
    clock_t fim = clock();

    printf("%d strings ordenadas em %.2f segundos\n",
        n, (double)(fim-ini)/CLOCKS_PER_SEC);
}
