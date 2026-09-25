#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cstring>

using namespace std;

// Задание 5
struct Student {
    char famil[20];
    char name[20];
    char facult[20];
    int nomzach;
};

int main() {
    srand(time(0));

    // ЗАДАНИЕ 1
    cout << "TASK 1" << endl;
    int a[10] = {15, 3, 8, 24, 2, 19, 42, 7, 1, 11};
    int min_val = a[0];
    int max_val = a[0];

    for (int i = 1; i < 10; i++) {
        if (a[i] < min_val) min_val = a[i];
        if (a[i] > max_val) max_val = a[i];
    }

    cout << "Array: ";
    for (int i = 0; i < 10; i++) cout << a[i] << " ";
    cout << "\nMax: " << max_val << "\nMin: " << min_val << endl;
    cout << "Difference (max - min): " << max_val - min_val << endl;


    // Задание 2
    cout << "TASK 2" << endl;
    int rand_arr[10];

    for (int i = 0; i < 10; i++) {
        rand_arr[i] = rand() % 100;
    }

    cout << "Random array: ";
    for (int i = 0; i < 10; i++) {
        cout << rand_arr[i] << " ";
    }
    cout << endl;


    // Задание 3
    cout << "TASK 3" << endl;
    int n;
    cout << "Enter dynamic array size: ";
    cin >> n;

    if (n > 0) {
        int* dyn_arr = new int[n];

        cout << "Enter " << n << " array elements:" << endl;
        for (int i = 0; i < n; i++) {
            cout << "dyn_arr[" << i << "] = ";
            cin >> dyn_arr[i];
        }

        cout << "Entered dynamic array: ";
        for (int i = 0; i < n; i++) {
            cout << dyn_arr[i] << " ";
        }
        cout << endl;

        delete[] dyn_arr;
    } else {
        cout << "Error: size must be greater than 0!" << endl;
    }


    // Задание 4
         // Задание 4
    cout << "TASK 4" << endl;
    int n_matrix;
    int m_matrix;
    cout << "Enter matrix size: ";
    cin >> n_matrix >> m_matrix;

    if (n_matrix > 0 && m_matrix > 0) {
        int** matrix = new int*[n_matrix];
        for (int i = 0; i < n_matrix; i++) {
            matrix[i] = new int[m_matrix];
        }

        for (int i = 0; i < n_matrix; i++) {
            for (int j = 0; j < m_matrix; j++) {
                matrix[i][j] = rand() % 100;
            }
        }

        cout << "Matrix:" << endl;
        for (int i = 0; i < n_matrix; i++) {
            for (int j = 0; j < m_matrix; j++) {
                cout << matrix[i][j] << " ";
            }
            cout << endl;
        }

        // Чётные строки (2-я, 4-я, 6-я...) -> индексы 1, 3, 5...
        // Не учитываем элементы главной диагонали (i == j)
        cout << "Row sums (even rows, excluding main diagonal)" << endl;
        for (int i = 1; i < n_matrix; i += 2) {
            int row_sum = 0;
            for (int j = 0; j < m_matrix; j++) {
                if (i == j) continue;  // пропускаем главную диагональ
                row_sum += matrix[i][j];
            }
            cout << "Row " << i + 1 << ": " << row_sum << endl;
        }

        // Нечётные столбцы (1-й, 3-й, 5-й...) -> индексы 0, 2, 4...
        // Не учитываем элементы главной диагонали (i == j)
        cout << "Column sums (odd columns, excluding main diagonal)" << endl;
        for (int j = 0; j < m_matrix; j += 2) {
            int col_sum = 0;
            for (int i = 0; i < n_matrix; i++) {
                if (i == j) continue;  // пропускаем главную диагональ
                col_sum += matrix[i][j];
            }
            cout << "Column " << j + 1 << ": " << col_sum << endl;
        }

        // Освобождение памяти
        for (int i = 0; i < n_matrix; i++) {
            delete[] matrix[i];
        }
        delete[] matrix;
    } else {
        cout << "Error: matrix size must be greater than 0!" << endl;
    }

    // Задание 5
    cout << "TASK 5" << endl;
    int count = 3;
    Student stud[3];

    cout << "Enter data for " << count << " students:" << endl;
    for (int i = 0; i < count; i++) {
        cout << "\nStudent " << i + 1 << ":" << endl;
        cout << "  Last name: "; cin >> stud[i].famil;
        cout << "  First name: "; cin >> stud[i].name;
        cout << "  Faculty: "; cin >> stud[i].facult;
        cout << "  Record book number: "; cin >> stud[i].nomzach;
    }

    // Сортировка студентов по фамилии (пузырьком)
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (strcmp(stud[j].famil, stud[j + 1].famil) > 0) {
                Student temp = stud[j];
                stud[j] = stud[j + 1];
                stud[j + 1] = temp;
            }
        }
    }

    cout << "\nStudents sorted by last name:" << endl;
    for (int i = 0; i < count; i++) {
        cout << i + 1 << ". " << stud[i].famil << " " << stud[i].name
             << " | Faculty: " << stud[i].facult
             << " | Record book: " << stud[i].nomzach << endl;
    }

    char search_famil[20];
    cout << "\nEnter last name to search: ";
    cin >> search_famil;

    bool found = false;
    for (int i = 0; i < count; i++) {
        if (strstr(stud[i].famil, search_famil) != NULL) {
            cout << "\n[Match found]:" << endl;
            cout << "  Student: " << stud[i].famil << " " << stud[i].name << endl;
            cout << "  Faculty: " << stud[i].facult << endl;
            cout << "  Record book number: " << stud[i].nomzach << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "Student with last name \"" << search_famil << "\" not found." << endl;
    }
	system("pause");

    return 0;
}