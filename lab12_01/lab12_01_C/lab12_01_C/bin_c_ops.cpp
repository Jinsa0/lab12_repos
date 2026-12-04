// ==================== bin_c_ops.cpp ====================
// bin_c_ops.cpp — реалізація функцій опрацювання бінарного файлу засобами мови C (FILE*)
#define _CRT_SECURE_NO_WARNINGS
#include "bin_c_ops.h"
#include <cstdio>
#include <iostream>

using namespace std;

// Допоміжна функція безпечного введення цілого числа з контролем помилок
static int ReadInt(const char* prompt)
{
    int value;
    while (true)
    {
        cout << prompt;
        if (cin >> value)
            return value;

        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка введення! Введіть коректне ціле число." << endl;
    }
}

void CreateBIN(const char* fname)
{
    FILE* f = fopen(fname, "wb"); // відкриваємо бінарний файл для запису
    if (f == NULL)
    {
        cerr << "Помилка при відкритті файлу "" << fname << "" для запису." << endl;
        return;
    }

    int n;
    while (true)
    {
        n = ReadInt("Введіть кількість елементів файлу (N > 0): ");
        if (n > 0)
            break;
        cout << "Кількість елементів має бути додатною!" << endl;
    }

    for (int i = 0; i < n; i++)
    {
        int x;
        cout << "Елемент [" << i << "]: ";
        while (!(cin >> x))
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Помилка! Введіть ціле число для елемента [" << i << "]: ";
        }
        fwrite(&x, sizeof(int), 1, f); // покомпонентний запис у бінарний файл
    }

    fclose(f);
    cout << endl;
}

void PrintBIN(const char* fname)
{
    FILE* f = fopen(fname, "rb"); // відкриваємо бінарний файл для читання
    if (f == NULL)
    {
        cerr << "Помилка при відкритті файлу "" << fname << "" для читання." << endl;
        return;
    }

    cout << "Вміст файлу "" << fname << "":" << endl;
    int x;
    int count = 0;
    while (fread(&x, sizeof(int), 1, f) == 1) // зчитуємо по одному цілому числу
    {
        cout << x << " ";
        count++;
    }
    if (count == 0)
        cout << "(файл порожній)";
    cout << endl << endl;

    fclose(f);
}

bool FindMaxOddMinEven(const char* fname, int& maxOdd, bool& hasOdd, int& minEven, bool& hasEven)
{
    hasOdd = false;
    hasEven = false;
    maxOdd = 0;
    minEven = 0;

    FILE* f = fopen(fname, "rb"); // відкриваємо вхідний бінарний файл
    if (f == NULL)
        return false;

    int x;
    while (fread(&x, sizeof(int), 1, f) == 1) // послідовне сканування без завантаження в масив
    {
        if (x % 2 != 0) // перевірка на непарність (працює також для від'ємних чисел)
        {
            if (!hasOdd || x > maxOdd)
            {
                maxOdd = x;
                hasOdd = true;
            }
        }
        else // парне число
        {
            if (!hasEven || x < minEven)
            {
                minEven = x;
                hasEven = true;
            }
        }
    }

    fclose(f);
    return true;
}

bool ProcessBIN(const char* fname, const char* gname)
{
    int maxOdd = 0;
    int minEven = 0;
    bool hasOdd = false;
    bool hasEven = false;

    if (!FindMaxOddMinEven(fname, maxOdd, hasOdd, minEven, hasEven))
        return false;

    FILE* g = fopen(gname, "wb"); // відкриваємо результуючий бінарний файл для запису
    if (g == NULL)
        return false;

    // Записуємо знайдені компоненти у результуючий файл
    if (hasOdd)
        fwrite(&maxOdd, sizeof(int), 1, g);
    if (hasEven)
        fwrite(&minEven, sizeof(int), 1, g);

    fclose(g);
    return true;
}
