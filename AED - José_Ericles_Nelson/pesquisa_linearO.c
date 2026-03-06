#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STR 50

// Função para criar um array de strings
char** criar_array_nomes(int n) {
    char** arr = malloc(n * sizeof(char*));
    if (!arr) return NULL;

    for (int i = 0; i < n; i++) {
        arr[i] = malloc(MAX_STR);
        if (!arr[i]) {
            // Libera alocações anteriores em caso de falha
            for (int j = 0; j < i; j++) free(arr[j]);
            free(arr);
            return NULL;
        }
    }
    return arr;
}

// Função para liberar o array
void liberar_array_nomes(char** arr, int n) {
    if (arr) {
        for (int i = 0; i < n; i++) {
            free(arr[i]);
        }
        free(arr);
    }
}

// Função de swap
void swap(char** a, char** b) {
    char* tmp = *a;
    *a = *b;
    *b = tmp;
}

// Merge de duas subarrays
void merge(char** v, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    // Arrays temporários
    char** L = malloc(n1 * sizeof(char*));
    char** R = malloc(n2 * sizeof(char*));

    for (int i = 0; i < n1; i++)
        L[i] = v[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = v[mid + 1 + j];

    // Merge de volta para v[]
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (strcmp(L[i], R[j]) <= 0) {
            v[k] = L[i];
            i++;
        } else {
            v[k] = R[j];
            j++;
        }
        k++;
    }

    // Copia restantes de L[]
    while (i < n1) {
        v[k] = L[i];
        i++;
        k++;
    }

    // Copia restantes de R[]
    while (j < n2) {
        v[k] = R[j];
        j++;
        k++;
    }

    free(L);
    free(R);
}

// Merge Sort
void merge_sort(char** v, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;

        merge_sort(v, left, mid);
        merge_sort(v, mid + 1, right);

        merge(v, left, mid, right);
    }
}

// Verifica se está ordenado ascendente
int is_ascending(char** arr, int n) {
    for (int i = 1; i < n; i++) {
        if (strcmp(arr[i - 1], arr[i]) > 0) return 0;
    }
    return 1;
}

// Verifica se está ordenado descendente
int is_descending(char** arr, int n) {
    for (int i = 1; i < n; i++) {
        if (strcmp(arr[i - 1], arr[i]) < 0) return 0;
    }
    return 1;
}

// PESQUISA LINEAR OTIMIZADA (assume array ascendente)
int pesquisa_linear(char** v, int n, const char* chave) {
    for (int i = 0; i < n; i++) {
        int cmp = strcmp(v[i], chave);

        if (cmp == 0) return i;  // Achou
        if (cmp > 0)  return -1; // Já passou — não existe
    }
    return -1;
}

// MAIN
int main() {
    const char* filename = "words1000000.txt";
    FILE* fp = fopen(filename, "rt");
    if (!fp) {
        printf("Erro ao abrir o ficheiro %s.\n", filename);
        return 1;
    }

    // Conta o número de linhas (palavras)
    int n = 0;
    char aux[MAX_STR];
    while (fgets(aux, MAX_STR, fp) != NULL) {
        n++;
    }
    rewind(fp);  // Volta ao início

    if (n == 0) {
        printf("Arquivo vazio.\n");
        fclose(fp);
        return 1;
    }

    char** nomes = criar_array_nomes(n);
    if (!nomes) {
        printf("Erro ao alocar memoria.\n");
        fclose(fp);
        return 1;
    }

    // Lê as palavras
    for (int i = 0; i < n; i++) {
        if (fgets(nomes[i], MAX_STR, fp) == NULL) {
            printf("Erro ao ler linha %d.\n", i + 1);
            liberar_array_nomes(nomes, n);
            fclose(fp);
            return 1;
        }
        nomes[i][strcspn(nomes[i], "\r\n")] = '\0';  // Remove \n ou \r\n
    }
    fclose(fp);

    // Verifica ordenação
    int sorted_asc = is_ascending(nomes, n);
    int sorted_desc = is_descending(nomes, n);

    clock_t sort_ini = clock();  // Mede tempo de preparação (se ordenar/inverter)
    if (!sorted_asc && !sorted_desc) {
        // Não ordenado: ordena ascendente com merge sort
        merge_sort(nomes, 0, n - 1);
    } else if (sorted_desc) {
        // Descendente: inverte para ascendente
        for (int i = 0; i < n / 2; i++) {
            swap(&nomes[i], &nomes[n - i - 1]);
        }
    }
    // Se já ascendente, nada a fazer
    clock_t sort_fim = clock();

    // Pesquisar palavra
    char chave[MAX_STR];
    printf("Digite a palavra que deseja pesquisar: ");
    scanf("%s", chave);

    clock_t ini = clock();
    int pos = pesquisa_linear(nomes, n, chave);
    clock_t fim = clock();

    if (pos >= 0)
        printf("Encontrada na posicao %d.\n", pos);
    else
        printf("Nao encontrada.\n");

    printf("Tempo de preparacao (ordenacao/inversao se necessario): %.6f segundos\n",
           (double)(sort_fim - sort_ini) / CLOCKS_PER_SEC);
    printf("Tempo da pesquisa: %.6f segundos\n",
           (double)(fim - ini) / CLOCKS_PER_SEC);

    liberar_array_nomes(nomes, n);
    return 0;
}