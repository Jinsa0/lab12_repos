// ==================== lab12_01_C++.cpp ====================
// Кіц Роман Романович
// Лабораторна робота № 12.1 C++
// Бінарні файли (файлові потоки C++)
// Варіант 12

#include <iostream>
#include <Windows.h>
#include "bin_cpp_ops.h"

using namespace std;

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    char fname[100]; // ім'я вхідного бінарного файлу
    char gname[100]; // ім'я результуючого бінарного файлу

    cout << "Введіть ім'я вхідного бінарного файлу: ";
    cin >> fname;

    CreateBIN(fname);
    PrintBIN(fname);

    cout << "Введіть ім'я результуючого бінарного файлу: ";
    cin >> gname;

    if (!ProcessBIN(fname, gname))
    {
        cerr << "Помилка опрацювання файлів!" << endl;
        return 1;
    }

    PrintBIN(gname);

    return 0;
}
