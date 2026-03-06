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

void swap(char** a, char** b) {
    char* tmp = *a;
    *a = *b;
    *b = tmp;
}

int partition(char* v[], int low, int high) {
    char* pivot = v[high];
    int i = low - 1;

    for (int j=low; j<high; j++) {
        if (strcmp(v[j], pivot) < 0) {
            i++;
            swap(&v[i], &v[j]);
        }
    }
    swap(&v[i+1], &v[high]);
    return i + 1;
}

void quick_sort(char* v[], int low, int high) {
    if (low < high) {
        int pi = partition(v, low, high);
        quick_sort(v, low, pi - 1);
        quick_sort(v, pi + 1, high);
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
    quick_sort(nomes, 0, n-1);
    clock_t fim = clock();

    printf("%d strings ordenadas em %.2f segundos\n",
        n, (double)(fim-ini)/CLOCKS_PER_SEC);
}
