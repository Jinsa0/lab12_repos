// ==================== student_sort.h ====================
// student_sort.h — оголошення переліку, структури Student (Рівень В) та функцій сортування й бінарного пошуку
#pragma once
#include <fstream>

// Перелік спеціальностей студентів
enum Speciality
{
    KN,  // Комп'ютерні науки
    INF, // Інформатика
    ME,  // Математика та економіка
    FI,  // Фізика та інформатика
    TN   // Трудове навчання
};

// Структура даних про студента (Рівень В)
struct Student
{
    char prizv[64];  // прізвище студента
    int kurs;        // курс (1..6)
    Speciality spec; // спеціальність
    int fizyka;      // оцінка з фізики
    int matematyka;  // оцінка з математики
    union            // третя профільна оцінка залежно від спеціальності
    {
        int programuvannia;  // для KN
        int chyselni_metody; // для INF
        int pedagogika;      // для ME, FI, TN
    };
};

// Повернення текстової назви спеціальності
const char* SpecialityToStr(Speciality spec);

// Формування бінарного файлу структур студентів
void CreateBIN(const char* fname);

// Виведення бінарного файлу у вигляді таблиці з 9 стовпців
void PrintBIN(const char* fname);

// Функції прямого доступу до записів у бінарному файлі
int GetRecordCount(std::fstream& f);
Student fRead(std::fstream& f, int i);
void fWrite(std::fstream& f, int i, const Student& s);
void fChange(std::fstream& f, int i, int j);

// Компаратор для Варіанта 12: фізика (зростання), курс (зростання), прізвище (спадання)
int CompareStudents(const Student& a, const Student& b);

// 1. Фізичне впорядкування безпосередньо у бінарному файлі
bool SortBIN(const char* fname);

// 2. Побудова індексного файлу та виведення за індексним файлом
bool IndexSortBIN(const char* fname, const char* iname);
void PrintIndexSortedBIN(const char* fname, const char* iname);

// 3. Бінарний пошук студента у фізично впорядкованому бінарному файлі
int BinSearchBIN(const char* fname, const char* prizv, int kurs, int fizyka);
