// ==================== lab12_02_B.cpp ====================
// Кіц Роман Романович
// Лабораторна робота № 12.2 B
// Послідовний пошук у бінарному файлі
// Варіант 12

#include <iostream>
#include <Windows.h>
#include "student_bin.h"

using namespace std;

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    char fname[100]; // ім'я бінарного файлу структур
    cout << "Введіть ім'я бінарного файлу: ";
    cin >> fname;
    cout << endl;

    CreateBIN(fname);
    PrintBIN(fname);

    int c5 = 0, c4 = 0, c3 = 0;
    if (!CountPhysicsGrades(fname, c5, c4, c3))
    {
        cerr << "Помилка відкриття файлу "" << fname << ""!" << endl;
        return 1;
    }

    cout << "Кількість оцінок з фізики:" << endl;
    cout << "  «5»: " << c5 << endl;
    cout << "  «4»: " << c4 << endl;
    cout << "  «3»: " << c3 << endl;

    int goodCount = CountPhysMath45(fname);
    if (goodCount < 0)
    {
        cerr << "Помилка відкриття файлу "" << fname << ""!" << endl;
        return 1;
    }

    cout << "Кількість студентів, які отримали і з фізики, і з математики «4» або «5»: "
         << goodCount << endl;

    return 0;
}
