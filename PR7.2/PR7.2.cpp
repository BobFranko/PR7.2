// Lab_7_2_2.cpp
// Чебанов Олег
// Лабораторна робота № 7.2
// Опрацювання багатовимірних масивів рекурсивними способами.
// Варіант 16

#include <iostream>
#include <iomanip>
#include <time.h>

using namespace std;

void CreateRow(int** a, const int rowNo, const int n, const int Low,
    const int High, int colNo)
{
    a[rowNo][colNo] = Low + rand() % (High - Low + 1);
    if (colNo < n - 1)
        CreateRow(a, rowNo, n, Low, High, colNo + 1);
}

void CreateRows(int** a, const int k, const int n, const int Low,
    const int High, int rowNo)
{
    CreateRow(a, rowNo, n, Low, High, 0);
    if (rowNo < k - 1)
        CreateRows(a, k, n, Low, High, rowNo + 1);
}

void PrintRow(int** a, const int rowNo, const int n, int colNo)
{
    cout << setw(4) << a[rowNo][colNo];
    if (colNo < n - 1)
        PrintRow(a, rowNo, n, colNo + 1);
    else
        cout << endl;
}

void PrintRows(int** a, const int k, const int n, int rowNo)
{
    PrintRow(a, rowNo, n, 0);
    if (rowNo < k - 1)
        PrintRows(a, k, n, rowNo + 1);
    else
        cout << endl;
}

// пошук номерів рядків максимального та мінімального елементів стовпця colNo
void SearchMaxMinInColumn(int** a, const int k, const int colNo, int i,
    int& maxRow, int& minRow)
{
    if (a[i][colNo] > a[maxRow][colNo])
        maxRow = i;
    if (a[i][colNo] < a[minRow][colNo])
        minRow = i;

    if (i < k - 1)
        SearchMaxMinInColumn(a, k, colNo, i + 1, maxRow, minRow);
}

// обмін місцями двох елементів
void Swap(int& x, int& y)
{
    int tmp = x;
    x = y;
    y = tmp;
}

// обмін місцями максимального та мінімального елементів кожного
// непарного стовпця (1-го, 3-го, 5-го, ... – індекси 0, 2, 4, ...)
void ChangeMaxMinInOddColumns(int** a, const int k, const int n, int colNo)
{
    int maxRow = 0;
    int minRow = 0;
    SearchMaxMinInColumn(a, k, colNo, 0, maxRow, minRow);
    Swap(a[maxRow][colNo], a[minRow][colNo]);

    if (colNo + 2 < n)
        ChangeMaxMinInOddColumns(a, k, n, colNo + 2);
}

int main()
{
    srand((unsigned)time(NULL));

    int k, n;
    cout << "k = "; cin >> k;
    cout << "n = "; cin >> n;
    cout << endl;

    int** a = new int* [k];
    for (int i = 0; i < k; i++)
        a[i] = new int[n];

    int Low = -9, High = 9;
    CreateRows(a, k, n, Low, High, 0);

    PrintRows(a, k, n, 0);

    ChangeMaxMinInOddColumns(a, k, n, 0);

    PrintRows(a, k, n, 0);

    for (int i = 0; i < k; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}