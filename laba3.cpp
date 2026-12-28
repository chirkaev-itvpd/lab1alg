#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

#define MAX_V 10

// Функция вывода матрицы смежности на экран
void print_matrix(int matrix[MAX_V][MAX_V], int n, const char* title) {
    printf("\n--- %s ---\n", title);
    printf("   ");
    for (int i = 0; i < n; i++) printf("%2d ", i + 1);
    printf("\n");
    for (int i = 0; i < n; i++) {
        printf("%2d ", i + 1);
        for (int j = 0; j < n; j++) {
            printf("%2d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// Генерация случайного неориентированного графа
void generate_graph(int matrix[MAX_V][MAX_V], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            matrix[i][j] = 0;
        }
    }
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            int edge = (rand() % 100 < 40) ? 1 : 0; // Вероятность ребра 40%
            matrix[i][j] = edge;
            matrix[j][i] = edge;
        }
    }
}

/* =========================================================
   УНАРНЫЕ ОПЕРАЦИИ
   ========================================================= */

   // а) Отождествление вершин u и v (индексы с 0)
void merge_vertices(int src[MAX_V][MAX_V], int dst[MAX_V][MAX_V], int n, int u, int v, int* new_n) {
    if (u == v || u < 0 || v < 0 || u >= n || v >= n) {
        printf("Ошибка: неверные номера вершин.\n");
        *new_n = n;
        return;
    }
    int min_idx = (u < v) ? u : v;
    int max_idx = (u > v) ? u : v;

    *new_n = n - 1;
    int mapping[MAX_V];
    int idx = 0;

    // Строим отображение старых индексов в новые
    for (int i = 0; i < n; i++) {
        if (i == max_idx) {
            mapping[i] = min_idx; // max сливается с min
        }
        else if (i == min_idx) {
            mapping[i] = min_idx;
        }
        else {
            mapping[i] = idx++;
            if (i < max_idx) mapping[i] = (i < min_idx) ? i : i - 1;
            else mapping[i] = i - 1;
        }
    }
    // Корректировка mapping для min_idx
    mapping[min_idx] = min_idx;

    for (int i = 0; i < *new_n; i++)
        for (int j = 0; j < *new_n; j++)
            dst[i][j] = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (src[i][j] == 1 && i != max_idx && j != max_idx) {
                int ni = mapping[i];
                int nj = mapping[j];
                if (ni != nj) {
                    dst[ni][nj] = 1;
                }
            }
        }
    }
    // Добавляем ребра от новой объединенной вершины
    for (int i = 0; i < n; i++) {
        if (src[min_idx][i] == 1 || src[max_idx][i] == 1) {
            if (i != min_idx && i != max_idx) {
                int ni = mapping[i];
                dst[min_idx][ni] = 1;
                dst[ni][min_idx] = 1;
            }
        }
    }
}

// б) Стягивание ребра (отождествление смежных вершин)
void contract_edge(int src[MAX_V][MAX_V], int dst[MAX_V][MAX_V], int n, int u, int v, int* new_n) {
    if (src[u][v] != 1) {
        printf("Ошибка: вершины %d и %d не смежны (нет ребра).\n", u + 1, v + 1);
        *new_n = n;
        return;
    }
    merge_vertices(src, dst, n, u, v, new_n);
}

// в) Расщепление вершины (v_del - какую расщепляем, v_new - с какой соединяем)
void split_vertex(int src[MAX_V][MAX_V], int dst[MAX_V][MAX_V], int n, int v_del, int v_new, int* new_n) {
    if (v_del == v_new || v_del < 0 || v_new < 0 || v_del >= n || v_new >= n) {
        printf("Ошибка: неверные номера вершин.\n");
        *new_n = n;
        return;
    }

    *new_n = n + 1;
    for (int i = 0; i < *new_n; i++)
        for (int j = 0; j < *new_n; j++)
            dst[i][j] = 0;

    // Копируем старые связи
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            dst[i][j] = src[i][j];
        }
    }

    // Новая вершина (индекс n) забирает часть связей у v_del
    // Для простоты: все связи v_del с вершинами > v_del переходят к новой
    for (int i = 0; i < n; i++) {
        if (src[v_del][i] == 1) {
            dst[v_del][i] = 0;
            dst[i][v_del] = 0;
            dst[n][i] = 1;
            dst[i][n] = 1;
        }
    }

    // Соединяем новую вершину с v_new (как требует операция расщепления)
    // (В классическом определении новая вершина соединяется с v_new)
    // У нас v_new уже есть, просто добавляем ребро
    dst[v_del][v_new] = 1;
    dst[v_new][v_del] = 1;
    dst[n][v_new] = 1;
    dst[v_new][n] = 1;
}

/* =========================================================
   БИНАРНЫЕ ОПЕРАЦИИ
   ========================================================= */

   // а) Объединение графов (максимальный размер)
void union_graphs(int g1[MAX_V][MAX_V], int g2[MAX_V][MAX_V], int dst[MAX_V][MAX_V], int n1, int n2) {
    int max_n = (n1 > n2) ? n1 : n2;
    for (int i = 0; i < max_n; i++) {
        for (int j = 0; j < max_n; j++) {
            int val1 = (i < n1 && j < n1) ? g1[i][j] : 0;
            int val2 = (i < n2 && j < n2) ? g2[i][j] : 0;
            dst[i][j] = val1 | val2; // Побитовое ИЛИ
        }
    }
}

// б) Пересечение графов
void intersect_graphs(int g1[MAX_V][MAX_V], int g2[MAX_V][MAX_V], int dst[MAX_V][MAX_V], int n1, int n2) {
    int max_n = (n1 > n2) ? n1 : n2;
    for (int i = 0; i < max_n; i++) {
        for (int j = 0; j < max_n; j++) {
            int val1 = (i < n1 && j < n1) ? g1[i][j] : 0;
            int val2 = (i < n2 && j < n2) ? g2[i][j] : 0;
            dst[i][j] = val1 & val2; // Побитовое И
        }
    }
}

// в) Кольцевая сумма (исключающее ИЛИ)
void ring_sum_graphs(int g1[MAX_V][MAX_V], int g2[MAX_V][MAX_V], int dst[MAX_V][MAX_V], int n1, int n2) {
    int max_n = (n1 > n2) ? n1 : n2;
    for (int i = 0; i < max_n; i++) {
        for (int j = 0; j < max_n; j++) {
            int val1 = (i < n1 && j < n1) ? g1[i][j] : 0;
            int val2 = (i < n2 && j < n2) ? g2[i][j] : 0;
            dst[i][j] = val1 ^ val2; // Побитовое XOR
        }
    }
}


/* =========================================================
   ГЛАВНОЕ МЕНЮ
   ========================================================= */
int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    srand((unsigned)time(NULL));

    int g1[MAX_V][MAX_V], g2[MAX_V][MAX_V], res[MAX_V][MAX_V];
    int n1, n2, n_res;
    int choice, u, v;

    printf("Введите количество вершин для графа G1 (2..%d): ", MAX_V);
    scanf("%d", &n1);
    printf("Введите количество вершин для графа G2 (2..%d): ", MAX_V);
    scanf("%d", &n2);

    generate_graph(g1, n1);
    generate_graph(g2, n2);

    print_matrix(g1, n1, "Матрица смежности G1");
    print_matrix(g2, n2, "Матрица смежности G2");

    do {
        printf("\n=== МЕНЮ ОПЕРАЦИЙ ===\n");
        printf("1. Отождествление вершин (G1)\n");
        printf("2. Стягивание ребра (G1)\n");
        printf("3. Расщепление вершины (G1)\n");
        printf("4. Объединение G1 и G2\n");
        printf("5. Пересечение G1 и G2\n");
        printf("6. Кольцевая сумма G1 и G2\n");
        printf("0. Выход\n");
        printf("Действие: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Введите номера вершин для отождествления (через пробел): ");
            scanf("%d %d", &u, &v);
            merge_vertices(g1, res, n1, u - 1, v - 1, &n_res);
            print_matrix(res, n_res, "Результат отождествления");
            break;
        case 2:
            printf("Введите номера вершин ребра для стягивания (через пробел): ");
            scanf("%d %d", &u, &v);
            contract_edge(g1, res, n1, u - 1, v - 1, &n_res);
            print_matrix(res, n_res, "Результат стягивания");
            break;
        case 3:
            printf("Введите номер вершины для расщепления: ");
            scanf("%d", &u);
            printf("Введите номер вершины, с которой будет соединена новая: ");
            scanf("%d", &v);
            split_vertex(g1, res, n1, u - 1, v - 1, &n_res);
            print_matrix(res, n_res, "Результат расщепления");
            break;
        case 4:
            union_graphs(g1, g2, res, n1, n2);
            print_matrix(res, (n1 > n2 ? n1 : n2), "Объединение G1 и G2");
            break;
        case 5:
            intersect_graphs(g1, g2, res, n1, n2);
            print_matrix(res, (n1 > n2 ? n1 : n2), "Пересечение G1 и G2");
            break;
        case 6:
            ring_sum_graphs(g1, g2, res, n1, n2);
            print_matrix(res, (n1 > n2 ? n1 : n2), "Кольцевая сумма G1 и G2");
            break;
        case 0:
            printf("Выход...\n");
            break;
        default:
            printf("Неверный ввод.\n");
        }
    } while (choice != 0);

    system("pause");
    return 0;
}