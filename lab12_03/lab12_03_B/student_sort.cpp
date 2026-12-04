// ==================== student_sort.cpp ====================
// student_sort.cpp — реалізація фізичного, індексного впорядкування та бінарного пошуку без завантаження файлу в масив
#define _CRT_SECURE_NO_WARNINGS
#include "student_sort.h"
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

// Допоміжні функції прямого доступу для цілочисельного індексного файлу
static int fReadInt(fstream& idx, int i)
{
    int pos = 0;
    idx.seekg((streamoff)i * (streamoff)sizeof(int), ios::beg);
    idx.read((char*)&pos, sizeof(int));
    return pos;
}

static void fWriteInt(fstream& idx, int i, int pos)
{
    idx.seekp((streamoff)i * (streamoff)sizeof(int), ios::beg);
    idx.write((char*)&pos, sizeof(int));
}

static void fChangeInt(fstream& idx, int i, int j)
{
    int a = fReadInt(idx, i);
    int b = fReadInt(idx, j);
    fWriteInt(idx, i, b);
    fWriteInt(idx, j, a);
}

// Допоміжна функція виведення одного рядка таблиці
static void PrintTableHeader()
{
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
}

static void PrintStudentRow(int rowNum, const Student& s)
{
    cout << "| " << setw(2) << right << rowNum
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
    ofstream fout(fname, ios::binary);
    if (!fout.is_open())
    {
        cerr << "Помилка при відкритті файлу "" << fname << "" для запису." << endl;
        return;
    }

    int n = ReadIntInRange("Введіть кількість студентів (1..100): ", 1, 100);
    cout << endl;

    for (int i = 0; i < n; i++)
    {
        Student s{};
        cout << "Студент № " << i + 1 << ":" << endl;

        cin.ignore(10000, '\n');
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

        fout.write((char*)&s, sizeof(Student));
        cout << endl;
    }

    fout.close();
}

void PrintBIN(const char* fname)
{
    ifstream fin(fname, ios::binary);
    if (!fin.is_open())
    {
        cerr << "Помилка при відкритті файлу "" << fname << "" для читання." << endl;
        return;
    }

    PrintTableHeader();
    Student s{};
    int idx = 0;
    while (fin.read((char*)&s, sizeof(Student)))
    {
        idx++;
        PrintStudentRow(idx, s);
    }
    cout << "=======================================================================================================================" << endl << endl;
    fin.close();
}

int GetRecordCount(fstream& f)
{
    f.clear();
    f.seekg(0, ios::end);
    streamoff bytes = f.tellg();
    f.seekg(0, ios::beg);
    return (int)(bytes / (streamoff)sizeof(Student));
}

Student fRead(fstream& f, int i)
{
    Student s{};
    f.clear();
    f.seekg((streamoff)i * (streamoff)sizeof(Student), ios::beg);
    f.read((char*)&s, sizeof(Student));
    return s;
}

void fWrite(fstream& f, int i, const Student& s)
{
    f.clear();
    f.seekp((streamoff)i * (streamoff)sizeof(Student), ios::beg);
    f.write((char*)&s, sizeof(Student));
}

void fChange(fstream& f, int i, int j)
{
    Student a = fRead(f, i);
    Student b = fRead(f, j);
    fWrite(f, i, b);
    fWrite(f, j, a);
}

int CompareStudents(const Student& a, const Student& b)
{
    // 1. За значенням оцінки з фізики (за зростанням)
    if (a.fizyka != b.fizyka)
        return (a.fizyka < b.fizyka) ? -1 : 1;

    // 2. За номером курсу (за зростанням)
    if (a.kurs != b.kurs)
        return (a.kurs < b.kurs) ? -1 : 1;

    // 3. За прізвищем за спаданням (у зворотному до алфавітного порядку)
    int cmp = strcmp(a.prizv, b.prizv);
    if (cmp != 0)
        return -cmp;

    return 0;
}

bool SortBIN(const char* fname)
{
    fstream f(fname, ios::binary | ios::in | ios::out);
    if (!f.is_open())
        return false;

    int n = GetRecordCount(f);
    for (int i0 = 1; i0 < n; i0++)
    {
        for (int i1 = 0; i1 < n - i0; i1++)
        {
            Student a = fRead(f, i1);
            Student b = fRead(f, i1 + 1);
            if (CompareStudents(a, b) > 0)
                fChange(f, i1, i1 + 1);
        }
    }

    f.close();
    return true;
}

bool IndexSortBIN(const char* fname, const char* iname)
{
    fstream f(fname, ios::binary | ios::in);
    if (!f.is_open())
        return false;

    int n = GetRecordCount(f);

    // Створюємо індексний файл і записуємо початкові номери записів 0..n-1
    {
        ofstream idxOut(iname, ios::binary);
        if (!idxOut.is_open())
        {
            f.close();
            return false;
        }
        for (int i = 0; i < n; i++)
            idxOut.write((char*)&i, sizeof(int));
    }

    // Впорядковуємо індекси безпосередньо в індексному файлі
    fstream idx(iname, ios::binary | ios::in | ios::out);
    if (!idx.is_open())
    {
        f.close();
        return false;
    }

    for (int i0 = 1; i0 < n; i0++)
    {
        for (int i1 = 0; i1 < n - i0; i1++)
        {
            int posA = fReadInt(idx, i1);
            int posB = fReadInt(idx, i1 + 1);
            Student a = fRead(f, posA);
            Student b = fRead(f, posB);
            if (CompareStudents(a, b) > 0)
                fChangeInt(idx, i1, i1 + 1);
        }
    }

    idx.close();
    f.close();
    return true;
}

void PrintIndexSortedBIN(const char* fname, const char* iname)
{
    fstream f(fname, ios::binary | ios::in);
    ifstream idx(iname, ios::binary);
    if (!f.is_open() || !idx.is_open())
    {
        cerr << "Помилка відкриття файлу даних або індексного файлу." << endl;
        return;
    }

    PrintTableHeader();
    int pos = 0;
    int rowNum = 0;
    while (idx.read((char*)&pos, sizeof(int)))
    {
        rowNum++;
        Student s = fRead(f, pos);
        PrintStudentRow(rowNum, s);
    }
    cout << "=======================================================================================================================" << endl << endl;

    idx.close();
    f.close();
}

int BinSearchBIN(const char* fname, const char* prizv, int kurs, int fizyka)
{
    fstream f(fname, ios::binary | ios::in);
    if (!f.is_open())
        return -1;

    int n = GetRecordCount(f);
    if (n <= 0)
    {
        f.close();
        return -1;
    }

    Student target{};
    strncpy(target.prizv, prizv, sizeof(target.prizv) - 1);
    target.kurs = kurs;
    target.fizyka = fizyka;

    int left = 0;
    int right = n - 1;
    while (left <= right)
    {
        int mid = left + (right - left) / 2;
        Student midStudent = fRead(f, mid);

        int cmp = CompareStudents(midStudent, target);
        if (cmp == 0)
        {
            f.close();
            return mid; // знайдено позицію запису у файлі
        }
        if (cmp < 0)
            left = mid + 1;
        else
            right = mid - 1;
    }

    f.close();
    return -1;
}
