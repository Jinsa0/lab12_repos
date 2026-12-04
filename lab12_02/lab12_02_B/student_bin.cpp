// ==================== student_bin.cpp ====================
// student_bin.cpp — реалізація функцій формування, табличного виведення та послідовного пошуку у бінарному файлі
#define _CRT_SECURE_NO_WARNINGS
#include "student_bin.h"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <cstring>

using namespace std;

// Допоміжна функція безпечного введення цілого числа у заданому діапазоні
static int ReadIntInRange(const char* prompt, int minVal, int maxVal)
{
    int value;
    while (true)
    {
        cout << prompt;
        if (cin >> value && value >= minVal && value <= maxVal)
            return value;

        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка! Введіть ціле число від " << minVal << " до " << maxVal << "." << endl;
    }
}

const char* SpecialityToStr(Speciality spec)
{
    switch (spec)
    {
    case KN:  return "Комп'ютерні науки";
    case INF: return "Інформатика";
    case ME:  return "Математика та економіка";
    case FI:  return "Фізика та інформатика";
    case TN:  return "Трудове навчання";
    default:  return "Невідомо";
    }
}

void CreateBIN(const char* fname)
{
    ofstream fout(fname, ios::binary); // відкриття бінарного файлу для запису
    if (!fout.is_open())
    {
        cerr << "Помилка при відкритті файлу "" << fname << "" для запису." << endl;
        return;
    }

    int n = ReadIntInRange("Введіть кількість студентів (1..100): ", 1, 100);
    cout << endl;

    for (int i = 0; i < n; i++)
    {
        Student s{}; // нульова ініціалізація структури перед заповненням
        cout << "Студент № " << i + 1 << ":" << endl;

        cin.ignore(10000, '\n'); // очищуємо буфер перед введенням рядка
        cout << "  Прізвище: ";
        cin.getline(s.prizv, sizeof(s.prizv));

        s.kurs = ReadIntInRange("  Курс (1..6): ", 1, 6);
        int specCode = ReadIntInRange(
            "  Спеціальність (0 - КН, 1 - ІНФ, 2 - МЕ, 3 - ФІ, 4 - ТН): ", 0, 4);
        s.spec = (Speciality)specCode;

        s.fizyka = ReadIntInRange("  Оцінка з фізики (1..5): ", 1, 5);
        s.matematyka = ReadIntInRange("  Оцінка з математики (1..5): ", 1, 5);

        switch (s.spec)
        {
        case KN:
            s.programuvannia = ReadIntInRange("  Оцінка з програмування (1..5): ", 1, 5);
            break;
        case INF:
            s.chyselni_metody = ReadIntInRange("  Оцінка з чисельних методів (1..5): ", 1, 5);
            break;
        case ME:
        case FI:
        case TN:
            s.pedagogika = ReadIntInRange("  Оцінка з педагогіки (1..5): ", 1, 5);
            break;
        }

        fout.write((char*)&s, sizeof(Student)); // запис структури у бінарний файл
        cout << endl;
    }

    fout.close();
}

void PrintBIN(const char* fname)
{
    ifstream fin(fname, ios::binary); // відкриття бінарного файлу для читання
    if (!fin.is_open())
    {
        cerr << "Помилка при відкритті файлу "" << fname << "" для читання." << endl;
        return;
    }

    cout << "Таблиця успішності студентів (Рівень В)" << endl;
    cout << "=======================================================================================================================" << endl;
    cout << "| " << setw(2) << right << "№"
         << " | " << setw(15) << left << "Прізвище"
         << " | " << setw(4) << right << "Курс"
         << " | " << setw(24) << left << "Спеціальність"
         << " | " << setw(6) << right << "Фізика"
         << " | " << setw(10) << right << "Математика"
         << " | " << setw(13) << right << "Програмування"
         << " | " << setw(15) << right << "Чисельні методи"
         << " | " << setw(10) << right << "Педагогіка"
         << " |" << endl;
    cout << "=======================================================================================================================" << endl;

    Student s{};
    int idx = 0;
    while (fin.read((char*)&s, sizeof(Student))) // покомпонентне читання записів
    {
        idx++;
        cout << "| " << setw(2) << right << idx
             << " | " << setw(15) << left << s.prizv
             << " | " << setw(4) << right << s.kurs
             << " | " << setw(24) << left << SpecialityToStr(s.spec)
             << " | " << setw(6) << right << s.fizyka
             << " | " << setw(10) << right << s.matematyka;

        switch (s.spec)
        {
        case KN:
            cout << " | " << setw(13) << right << s.programuvannia
                 << " | " << setw(15) << right << "-"
                 << " | " << setw(10) << right << "-" << " |" << endl;
            break;
        case INF:
            cout << " | " << setw(13) << right << "-"
                 << " | " << setw(15) << right << s.chyselni_metody
                 << " | " << setw(10) << right << "-" << " |" << endl;
            break;
        case ME:
        case FI:
        case TN:
            cout << " | " << setw(13) << right << "-"
                 << " | " << setw(15) << right << "-"
                 << " | " << setw(10) << right << s.pedagogika << " |" << endl;
            break;
        }
    }

    cout << "=======================================================================================================================" << endl << endl;
    fin.close();
}

bool CountPhysicsGrades(const char* fname, int& count5, int& count4, int& count3)
{
    count5 = 0;
    count4 = 0;
    count3 = 0;

    ifstream fin(fname, ios::binary);
    if (!fin.is_open())
        return false;

    Student s{};
    while (fin.read((char*)&s, sizeof(Student))) // послідовний пошук у бінарному файлі
    {
        if (s.fizyka == 5)
            count5++;
        else if (s.fizyka == 4)
            count4++;
        else if (s.fizyka == 3)
            count3++;
    }

    fin.close();
    return true;
}

int CountPhysMath45(const char* fname)
{
    ifstream fin(fname, ios::binary);
    if (!fin.is_open())
        return -1;

    int count = 0;
    Student s{};
    while (fin.read((char*)&s, sizeof(Student))) // послідовне сканування без масивів
    {
        if ((s.fizyka == 4 || s.fizyka == 5) && (s.matematyka == 4 || s.matematyka == 5))
            count++;
    }

    fin.close();
    return count;
}
