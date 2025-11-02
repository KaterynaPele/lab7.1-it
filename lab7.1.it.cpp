// Lab_7_1.cpp
// <Пелещишин Катерина>
// Лабораторна робота №7.1 (ітераційний спосіб)
// Пошук заданих елементів та впорядкування рядків матриці
// Варіант: D(9×5), (-31..54), критерій: додатні, крім кратних 5
// Ключі сортування: ↑ (1 стовпець), ↓ (2 стовпець), ↑ (4 стовпець)

#include <iostream>
#include <iomanip>
#include <time.h>
using namespace std;

// --- Оголошення функцій ---
void Create(int** a, const int rowCount, const int colCount, const int Low, const int High);
void Print(int** a, const int rowCount, const int colCount);
void Change(int** a, const int row1, const int row2, const int colCount);
void Sort(int** a, const int rowCount, const int colCount);
void Calc(int** a, const int rowCount, const int colCount, int& S, int& k);

// --- Головна функція ---
int main() {
    srand((unsigned)time(NULL));

    const int Low = -31;
    const int High = 54;
    const int rowCount = 9;
    const int colCount = 5;

    int** D = new int* [rowCount];
    for (int i = 0; i < rowCount; i++)
        D[i] = new int[colCount];

    // 1. Створення та виведення вихідної матриці
    Create(D, rowCount, colCount, Low, High);
    cout << "Initial matrix D:" << endl;
    Print(D, rowCount, colCount);

    // 2. Сортування рядків відповідно до ключів
    Sort(D, rowCount, colCount);
    cout << "Matrix after sorting:" << endl;
    Print(D, rowCount, colCount);

    // 3. Обчислення суми та кількості елементів, які задовольняють критерій
    int S = 0;
    int k = 0;
    Calc(D, rowCount, colCount, S, k);

    cout << "Sum = " << S << endl;
    cout << "Count = " << k << endl;
    cout << "Matrix after replacing the elements that meet the criterion with zeros:" << endl;
    Print(D, rowCount, colCount);

    for (int i = 0; i < rowCount; i++)
        delete[] D[i];
    delete[] D;

    return 0;
}

// --- Функції ---

// Формування матриці випадковими числами у заданому діапазоні
void Create(int** a, const int rowCount, const int colCount, const int Low, const int High) {
    for (int i = 0; i < rowCount; i++)
        for (int j = 0; j < colCount; j++)
            a[i][j] = Low + rand() % (High - Low + 1);
}

// Виведення матриці у вигляді таблиці
void Print(int** a, const int rowCount, const int colCount) {
    cout << fixed;
    for (int i = 0; i < rowCount; i++) {
        for (int j = 0; j < colCount; j++)
            cout << setw(6) << a[i][j];
        cout << endl;
    }
    cout << endl;
}

// Обмін рядків місцями
void Change(int** a, const int row1, const int row2, const int colCount) {
    for (int j = 0; j < colCount; j++) {
        int tmp = a[row1][j];
        a[row1][j] = a[row2][j];
        a[row2][j] = tmp;
    }
}

// Сортування рядків за ключами ↑ ↓ | ↑
void Sort(int** a, const int rowCount, const int colCount) {
    for (int i0 = 0; i0 < rowCount - 1; i0++)
        for (int i1 = 0; i1 < rowCount - i0 - 1; i1++) {
            if (
                (a[i1][0] > a[i1 + 1][0]) || // ↑ 1-й стовпець
                (a[i1][0] == a[i1 + 1][0] && a[i1][1] < a[i1 + 1][1]) || // ↓ 2-й стовпець
                (a[i1][0] == a[i1 + 1][0] && a[i1][1] == a[i1 + 1][1] && a[i1][3] > a[i1 + 1][3]) // ↑ 4-й стовпець
                )
                Change(a, i1, i1 + 1, colCount);
        }
}

// Обчислення суми і кількості елементів, що задовольняють критерій
// (додатні, крім кратних 5), і заміна їх нулями
void Calc(int** a, const int rowCount, const int colCount, int& S, int& k) {
    S = 0;
    k = 0;
    for (int i = 0; i < rowCount; i++)
        for (int j = 0; j < colCount; j++)
            if (a[i][j] > 0 && a[i][j] % 5 != 0) {
                S += a[i][j];
                k++;
                a[i][j] = 0;
            }
}