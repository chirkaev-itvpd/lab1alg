#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <locale.h> // Добавлено для работы с локалью
#include <windows.h> // Добавлено для смены кодировки консоли

/* =========================================================
   ЗАДАНИЕ 1: Умножение матриц (Оценка сложности O(n^3))
   ========================================================= */
void task1() {
    printf("--- ЗАДАНИЕ 1: Умножение матриц ---\n");
    int n = 400; // Размер матрицы

    int** a = (int**)malloc(n * sizeof(int*));
    int** b = (int**)malloc(n * sizeof(int*));
    int** c = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++) {
        a[i] = (int*)malloc(n * sizeof(int));
        b[i] = (int*)malloc(n * sizeof(int));
        c[i] = (int*)malloc(n * sizeof(int));
    }

    srand((unsigned)time(NULL));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            a[i][j] = rand() % 100 + 1;
            b[i][j] = rand() % 100 + 1;
        }
    }

    clock_t start = clock();

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int elem_c = 0;
            for (int r = 0; r < n; r++) {
                elem_c += a[i][r] * b[r][j];
            }
            c[i][j] = elem_c;
        }
    }

    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Размер матрицы: %dx%d\n", n, n);
    printf("Время перемножения: %.4f секунд\n", time_spent);
    printf("Теоретическая сложность: O(n^3)\n\n");

    for (int i = 0; i < n; i++) {
        free(a[i]); free(b[i]); free(c[i]);
    }
    free(a); free(b); free(c);
}

/* =========================================================
   ЗАДАНИЕ 2: Сортировки
   ========================================================= */

   // Сортировка Шелла
void shell(int* items, int count) {
    int i, j, gap, k;
    int x, a[5] = { 9, 5, 3, 2, 1 };
    for (k = 0; k < 5; k++) {
        gap = a[k];
        for (i = gap; i < count; ++i) {
            x = items[i];
            for (j = i - gap; (j >= 0) && (x < items[j]); j -= gap)
                items[j + gap] = items[j];
            items[j + gap] = x;
        }
    }
}

// Быстрая сортировка (без переполнения стека)
void qs(int* items, int left, int right) {
    int i, j, x, y;
    while (left < right) {
        i = left;
        j = right;
        x = items[(left + right) / 2];
        do {
            while ((items[i] < x) && (i < right)) i++;
            while ((x < items[j]) && (j > left))  j--;
            if (i <= j) {
                y = items[i];
                items[i] = items[j];
                items[j] = y;
                i++;
                j--;
            }
        } while (i <= j);

        if (j - left < right - i) {
            if (left < j) qs(items, left, j);
            left = i;
        }
        else {
            if (i < right) qs(items, i, right);
            right = j;
        }
    }
}

int cmp_int(const void* p, const void* q) {
    int a = *(const int*)p, b = *(const int*)q;
    return (a > b) - (a < b);
}

void gen_random(int* arr, int n) { for (int i = 0; i < n; i++) arr[i] = rand(); }
void gen_ascending(int* arr, int n) { for (int i = 0; i < n; i++) arr[i] = i; }
void gen_descending(int* arr, int n) { for (int i = 0; i < n; i++) arr[i] = n - i; }
void gen_half(int* arr, int n) {
    int half = n / 2;
    for (int i = 0; i < half; i++) arr[i] = i;
    for (int i = half; i < n; i++) arr[i] = n - i;
}

void task2() {
    printf("--- ЗАДАНИЕ 2: Оценка алгоритмов сортировки ---\n");
    int sizes[] = { 1000, 5000, 10000, 50000, 100000 };
    int nsizes = sizeof(sizes) / sizeof(sizes[0]);

    srand((unsigned)time(NULL));

    // Немного увеличил ширину колонок для русских слов
    printf("%-8s %-15s %10s %12s %12s\n", "Размер", "Тип массива", "Шелл", "Quick(qs)", "qsort");
    printf("--------------------------------------------------------------------\n");

    for (int s = 0; s < nsizes; s++) {
        int n = sizes[s];
        int* base = (int*)malloc(n * sizeof(int));
        int* copy = (int*)malloc(n * sizeof(int));

        struct { const char* name; void (*gen)(int*, int); } sets[] = {
            {"Случайный",  gen_random},
            {"Возрастающий", gen_ascending},
            {"Убывающий", gen_descending},
            {"Половина",   gen_half}
        };

        for (int k = 0; k < 4; k++) {
            sets[k].gen(base, n);

            memcpy(copy, base, n * sizeof(int));
            clock_t t0 = clock();
            shell(copy, n);
            clock_t t1 = clock();
            double t_shell = (double)(t1 - t0) / CLOCKS_PER_SEC;

            memcpy(copy, base, n * sizeof(int));
            t0 = clock();
            qs(copy, 0, n - 1);
            t1 = clock();
            double t_qs = (double)(t1 - t0) / CLOCKS_PER_SEC;

            memcpy(copy, base, n * sizeof(int));
            t0 = clock();
            qsort(copy, n, sizeof(int), cmp_int);
            t1 = clock();
            double t_qsort = (double)(t1 - t0) / CLOCKS_PER_SEC;

            printf("%-8d %-15s %10.5f %12.5f %12.5f\n", n, sets[k].name, t_shell, t_qs, t_qsort);
        }
        free(base);
        free(copy);
        printf("\n");
    }
}

int main() {
    // Включаем поддержку русского языка в консоли
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");

    setvbuf(stdout, NULL, _IONBF, 0);

    task1();
    task2();

    printf("Работа программы завершена.\n");

    system("pause");

    return 0;
}