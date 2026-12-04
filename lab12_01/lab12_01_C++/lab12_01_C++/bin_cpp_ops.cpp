// ==================== bin_cpp_ops.cpp ====================
// bin_cpp_ops.cpp — реалізація функцій опрацювання бінарного файлу засобами C++ (ifstream/ofstream)
#include "bin_cpp_ops.h"
#include <fstream>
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
    ofstream fout(fname, ios::binary); // відкриваємо бінарний потік виведення
    if (!fout.is_open())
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
        fout.write((char*)&x, sizeof(x)); // запис компоненти у бінарний потік
    }

    fout.close();
    cout << endl;
}

void PrintBIN(const char* fname)
{
    ifstream fin(fname, ios::binary); // відкриваємо бінарний потік введення
    if (!fin.is_open())
    {
        cerr << "Помилка при відкритті файлу "" << fname << "" для читання." << endl;
        return;
    }

    cout << "Вміст файлу "" << fname << "":" << endl;
    int x;
    int count = 0;
    while (fin.read((char*)&x, sizeof(x))) // покомпонентне зчитування з файлу
    {
        cout << x << " ";
        count++;
    }
    if (count == 0)
        cout << "(файл порожній)";
    cout << endl << endl;

    fin.close();
}

bool FindMaxOddMinEven(const char* fname, int& maxOdd, bool& hasOdd, int& minEven, bool& hasEven)
{
    hasOdd = false;
    hasEven = false;
    maxOdd = 0;
    minEven = 0;

    ifstream fin(fname, ios::binary); // відкриваємо бінарний файл для зчитування
    if (!fin.is_open())
        return false;

    int x;
    while (fin.read((char*)&x, sizeof(x))) // послідовний перегляд без копіювання в масив
    {
        if (x % 2 != 0) // непарна компонента
        {
            if (!hasOdd || x > maxOdd)
            {
                maxOdd = x;
                hasOdd = true;
            }
        }
        else // парна компонента
        {
            if (!hasEven || x < minEven)
            {
                minEven = x;
                hasEven = true;
            }
        }
    }

    fin.close();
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

    ofstream gout(gname, ios::binary); // відкриваємо результуючий бінарний файл
    if (!gout.is_open())
        return false;

    if (hasOdd)
        gout.write((char*)&maxOdd, sizeof(maxOdd));
    if (hasEven)
        gout.write((char*)&minEven, sizeof(minEven));

    gout.close();
    return true;
}
