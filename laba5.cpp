#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

// Максимальное количество вершин для удобства
#define MAX_VERTICES 10

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int n; // Количество вершин
    int adj[MAX_VERTICES][MAX_VERTICES]; // Матрица смежности

    srand((unsigned)time(NULL));

    printf("=== ЛАБОРАТОРНАЯ РАБОТА №5: Характеристики графов ===\n\n");
    printf("Введите количество вершин графа (от 2 до %d): ", MAX_VERTICES);
    scanf("%d", &n);

    if (n < 2 || n > MAX_VERTICES) {
        printf("Некорректное количество вершин. Завершение.\n");
        system("pause");
        return 1;
    }

    /* =========================================================
       ЗАДАНИЕ 1: Матрица смежности
       ========================================================= */

       // 1. Генерация матрицы смежности (вероятность ребра ~ 30%)
    printf("\n--- 1. МАТРИЦА СМЕЖНОСТИ ---\n");
    for (int i = 0; i < n; i++) {
        for (int j = i; j < n; j++) {
            if (i == j) {
                adj[i][j] = 0; // Нет петель
            }
            else {
                // Генерируем 1 с вероятностью 30%, иначе 0
                int edge = (rand() % 100 < 30) ? 1 : 0;
                adj[i][j] = edge;
                adj[j][i] = edge; // Граф неориентированный (симметричный)
            }
        }
    }

    // Вывод матрицы смежности на экран
    printf("   ");
    for (int i = 0; i < n; i++) printf("%2d ", i + 1);
    printf("\n");
    for (int i = 0; i < n; i++) {
        printf("%2d ", i + 1);
        for (int j = 0; j < n; j++) {
            printf("%2d ", adj[i][j]);
        }
        printf("\n");
    }

    // 2. Определение размера графа (количество ребер)
    int edges_count = 0;
    int degrees[MAX_VERTICES] = { 0 }; // Степени вершин

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (adj[i][j] == 1) {
                edges_count++;
                degrees[i]++;
            }
        }
    }
    edges_count /= 2; // Так как каждое ребро посчитано дважды

    printf("\nРазмер графа (количество ребер): %d\n", edges_count);

    // 3. Поиск изолированных, концевых и доминирующих вершин
    printf("\n--- Характеристики вершин (по матрице смежности) ---\n");

    int has_isolated = 0, has_terminal = 0, has_dominant = 0;

    for (int i = 0; i < n; i++) {
        printf("Вершина %d: степень = %d", i + 1, degrees[i]);

        if (degrees[i] == 0) {
            printf(" -> ИЗОЛИРОВАННАЯ");
            has_isolated = 1;
        }
        else if (degrees[i] == 1) {
            printf(" -> КОНЦЕВАЯ");
            has_terminal = 1;
        }
        else if (degrees[i] == n - 1) {
            printf(" -> ДОМИНИРУЮЩАЯ");
            has_dominant = 1;
        }
        printf("\n");
    }

    if (!has_isolated) printf("Изолированных вершин нет.\n");
    if (!has_terminal) printf("Концевых вершин нет.\n");
    if (!has_dominant) printf("Доминирующих вершин нет.\n");


    /* =========================================================
       ЗАДАНИЕ 2*: Матрица инцидентности
       ========================================================= */

    printf("\n\n--- 2*. МАТРИЦА ИНЦИДЕНТНОСТИ ---\n");

    // Для матрицы инцидентности нужно знать, какие именно ребра есть.
    // Создадим список ребер.
    int edge_list_u[100], edge_list_v[100];
    int e_idx = 0;

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (adj[i][j] == 1) {
                edge_list_u[e_idx] = i;
                edge_list_v[e_idx] = j;
                e_idx++;
            }
        }
    }

    // Если ребер нет, матрицу вывести не получится
    if (e_idx == 0) {
        printf("В графе нет ребер, матрица инцидентности пуста.\n");
    }
    else {
        // Вывод шапки матрицы (номера ребер)
        printf("      ");
        for (int e = 0; e < e_idx; e++) {
            printf("e%-2d ", e + 1);
        }
        printf("\n");

        // Вывод самой матрицы инцидентности
        for (int i = 0; i < n; i++) {
            printf("V%-3d ", i + 1);
            for (int e = 0; e < e_idx; e++) {
                if (edge_list_u[e] == i || edge_list_v[e] == i) {
                    printf(" 1  "); // Вершина инцидентна ребру
                }
                else {
                    printf(" 0  ");
                }
            }
            printf("\n");
        }

        // 2. Определение размера графа по матрице инцидентности
        // Размер графа = количество столбцов в матрице инцидентности
        printf("\nРазмер графа (по матрице инцидентности): %d\n", e_idx);

        // 3. Поиск вершин по матрице инцидентности
        printf("\n--- Характеристики вершин (по матрице инцидентности) ---\n");
        for (int i = 0; i < n; i++) {
            int deg = 0;
            for (int e = 0; e < e_idx; e++) {
                if (edge_list_u[e] == i || edge_list_v[e] == i) {
                    deg++; // Считаем единицы в строке
                }
            }

            printf("Вершина %d: степень = %d", i + 1, deg);
            if (deg == 0) printf(" -> ИЗОЛИРОВАННАЯ");
            else if (deg == 1) printf(" -> КОНЦЕВАЯ");
            else if (deg == n - 1) printf(" -> ДОМИНИРУЮЩАЯ");
            printf("\n");
        }
    }

    printf("\n");
    system("pause");
    return 0;
}