// ==================== lab12_03_B.cpp ====================
// Кіц Роман Романович
// Лабораторна робота № 12.3 B
// Впорядкування та бінарний пошук у бінарному файлі
// Варіант 12

#include <iostream>
#include <Windows.h>
#include "student_sort.h"

using namespace std;

// Допоміжна функція безпечного введення цілого числа у діапазоні
static int ReadMenuOrInt(const char* prompt, int minVal, int maxVal)
{
    int value;
    while (true)
    {
        cout << prompt;
        if (cin >> value && value >= minVal && value <= maxVal)
            return value;

        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка! Введіть число від " << minVal << " до " << maxVal << "." << endl;
    }
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    char fname[100]; // ім'я основного бінарного файлу
    char iname[100]; // ім'я індексного бінарного файлу

    cout << "Введіть ім'я основного бінарного файлу: ";
    cin >> fname;
    cout << "Введіть ім'я індексного бінарного файлу: ";
    cin >> iname;
    cout << endl;

    int menuItem;
    do
    {
        cout << "================ МЕНЮ ================" << endl;
        cout << "1 - Сформувати бінарний файл" << endl;
        cout << "2 - Переглянути бінарний файл" << endl;
        cout << "3 - Фізичне впорядкування файлу" << endl;
        cout << "4 - Індексне впорядкування та перегляд" << endl;
        cout << "5 - Бінарний пошук студента" << endl;
        cout << "0 - Вихід" << endl;
        cout << "======================================" << endl;

        menuItem = ReadMenuOrInt("Оберіть пункт меню: ", 0, 5);
        cout << endl;

        switch (menuItem)
        {
        case 1:
            CreateBIN(fname);
            break;
        case 2:
            PrintBIN(fname);
            break;
        case 3:
            if (SortBIN(fname))
            {
                cout << "Файл фізично впорядковано!" << endl << endl;
                PrintBIN(fname);
            }
            else
                cerr << "Не вдалося відкрити файл "" << fname << ""." << endl << endl;
            break;
        case 4:
            if (IndexSortBIN(fname, iname))
            {
                cout << "Індексний файл "" << iname << "" побудовано!" << endl << endl;
                PrintIndexSortedBIN(fname, iname);
            }
            else
                cerr << "Не вдалося побудувати індексний файл." << endl << endl;
            break;
        case 5:
        {
            char prizv[64];
            cin.ignore(10000, '\n');
            cout << "Введіть прізвище студента: ";
            cin.getline(prizv, sizeof(prizv));
            int kurs = ReadMenuOrInt("Введіть курс (1..6): ", 1, 6);
            int fizyka = ReadMenuOrInt("Введіть оцінку з фізики (1..5): ", 1, 5);

            int pos = BinSearchBIN(fname, prizv, kurs, fizyka);
            if (pos >= 0)
                cout << "Студент "" << prizv << "" навчається на " << kurs
                     << " курсі та має оцінку " << fizyka
                     << " з фізики (позиція у файлі: " << pos + 1 << ")." << endl << endl;
            else
                cout << "Такого студента у впорядкованому файлі не знайдено "
                     << "(переконайтеся, що файл фізично впорядковано)." << endl << endl;
            break;
        }
        case 0:
            cout << "Завершення роботи." << endl;
            break;
        }
    } while (menuItem != 0);

    return 0;
}
