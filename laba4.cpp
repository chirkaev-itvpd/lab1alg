#define _CRT_SECURE_NO_WARNINGS // Для работы scanf в Visual Studio
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <windows.h>

// Структура узла дерева
struct Node {
    int data;
    struct Node* left;
    struct Node* right;
};

struct Node* root = NULL;

/* =========================================================
   БАЗОВЫЕ ФУНКЦИИ ДЕРЕВА
   ========================================================= */

   // 1. Создание дерева (Задание 3*: исключаем дубликаты)
struct Node* CreateTree(struct Node* r, int data) {
    if (r == NULL) {
        r = (struct Node*)malloc(sizeof(struct Node));
        if (r == NULL) {
            printf("Ошибка выделения памяти\n");
            exit(0);
        }
        r->left = NULL;
        r->right = NULL;
        r->data = data;
        return r;
    }

    // Задание 3*: Если элемент уже есть, не добавляем его
    if (data == r->data) {
        printf("Элемент %d уже существует в дереве. Пропуск.\n", data);
        return r;
    }

    if (data < r->data)
        r->left = CreateTree(r->left, data);
    else
        r->right = CreateTree(r->right, data);

    return r;
}

// Вывод дерева на экран (повернуто на 90 градусов)
void print_tree(struct Node* r, int l) {
    if (r == NULL) return;

    print_tree(r->right, l + 1);
    for (int i = 0; i < l; i++) {
        printf("    "); // Отступы для красоты
    }
    printf("%d\n", r->data);
    print_tree(r->left, l + 1);
}

/* =========================================================
   ЗАДАНИЯ 1 и 2: ПОИСК И ПОДСЧЕТ ВХОЖДЕНИЙ
   ========================================================= */

   // Задание 1: Алгоритм поиска значения
struct Node* find_node(struct Node* r, int val) {
    if (r == NULL) return NULL; // Не нашли
    if (r->data == val) return r; // Нашли

    if (val < r->data) return find_node(r->left, val);
    else return find_node(r->right, val);
}

// Задание 2: Подсчет числа вхождений (работает, даже если дубликаты разрешены)
int count_occurrences(struct Node* r, int val) {
    if (r == NULL) return 0;

    int count = 0;
    if (r->data == val) count++;

    // Так как дерево бинарное поисковое, мы можем оптимизировать поиск
    if (val < r->data)
        count += count_occurrences(r->left, val);
    else if (val > r->data)
        count += count_occurrences(r->right, val);
    else {
        // Если нашли совпадение, в теории (если дубликаты разрешены) они могут быть и слева и справа
        count += count_occurrences(r->left, val);
        count += count_occurrences(r->right, val);
    }
    return count;
}

/* =========================================================
   ГЛАВНОЕ МЕНЮ
   ========================================================= */
int main() {
    // Настройка кодировки для русского языка
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");

    int choice, val;

    do {
        printf("\n=== МЕНЮ (Бинарное дерево поиска) ===\n");
        printf("1. Добавить элемент в дерево\n");
        printf("2. Вывести дерево на экран\n");
        printf("3. Найти элемент (Задание 1)\n");
        printf("4. Подсчитать вхождения элемента (Задание 2)\n");
        printf("5. Очистить дерево и выйти\n");
        printf("Действие: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Введите число для добавления: ");
            scanf("%d", &val);
            root = CreateTree(root, val);
            break;

        case 2:
            if (root == NULL) {
                printf("Дерево пусто!\n");
            }
            else {
                printf("\n--- Дерево (повернуто на 90 градусов) ---\n");
                print_tree(root, 0);
                printf("------------------------------------------\n");
            }
            break;

        case 3:
            printf("Введите искомое число: ");
            scanf("%d", &val);
            if (find_node(root, val) != NULL)
                printf("Элемент %d НАЙДЕН в дереве.\n", val);
            else
                printf("Элемент %d НЕ НАЙДЕН.\n", val);
            break;

        case 4:

            printf("Введите число для подсчета вхождений: ");
            scanf("%d", &val);
            int cnt = count_occurrences(root, val);
            printf("Элемент %d встречается %d раз(а).\n", val, cnt);
            break;

        case 5:
            printf("Выход из программы...\n");
            break;

        default:
            printf("Неверный ввод, попробуйте снова.\n");
        }
    } while (choice != 5);

    system("pause");
    return 0;
}