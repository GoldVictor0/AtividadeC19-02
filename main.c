#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    long long comparacoes;
    long long movimentacoes;
    double tempo_ms;
} Metricas;

void gerarVetorPiorCaso(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = n - i;
    }
}

Metricas executarBubbleSort(int arr[], int n) {
    Metricas m = {0, 0, 0};
    clock_t inicio, fim;
    int temp;

    inicio = clock();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            m.comparacoes++;
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                m.movimentacoes++;
            }
        }
    }
    fim = clock();
    m.tempo_ms = (double)(fim - inicio) * 1000.0 / CLOCKS_PER_SEC;
    return m;
}

Metricas executarSelectionSort(int arr[], int n) {
    Metricas m = {0, 0, 0};
    clock_t inicio, fim;
    int minIndex, temp;

    inicio = clock();
    for (int i = 0; i < n - 1; i++) {
        minIndex = i;
        for (int j = i + 1; j < n; j++) {
            m.comparacoes++;
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            temp = arr[minIndex];
            arr[minIndex] = arr[i];
            arr[i] = temp;
            m.movimentacoes++;
        }
    }
    fim = clock();
    m.tempo_ms = (double)(fim - inicio) * 1000.0 / CLOCKS_PER_SEC;
    return m;
}

void testar(int tamanho) {
    int *arr = (int *)malloc(tamanho * sizeof(int));
    Metricas b, s;

    // Teste Bubble
    gerarVetorPiorCaso(arr, tamanho);
    b = executarBubbleSort(arr, tamanho);
    printf("Bubble Sort    | %d\t| %.2f\t| %lld\t| %lld\n", tamanho, b.tempo_ms, b.comparacoes, b.movimentacoes);

    // Teste Selection
    gerarVetorPiorCaso(arr, tamanho);
    s = executarSelectionSort(arr, tamanho);
    printf("Selection Sort | %d\t| %.2f\t| %lld\t| %lld\n", tamanho, s.tempo_ms, s.comparacoes, s.movimentacoes);
    
    printf("---------------------------------------------------------------------------\n");
    free(arr);
}

int main() {
    printf("Algoritmo      | Tamanho\t| Tempo(ms)\t| Comparacoes\t| Movimentacoes\n");
    printf("---------------------------------------------------------------------------\n");
    
    testar(100);
    testar(1000);
    testar(10000);

    return 0;
}