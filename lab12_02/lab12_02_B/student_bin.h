// ==================== student_bin.h ====================
// student_bin.h — оголошення переліку, структури Student з об'єднанням (Рівень В) та функцій роботи з бінарним файлом
#pragma once

// Перелік спеціальностей студентів
enum Speciality
{
    KN,  // Комп'ютерні науки
    INF, // Інформатика
    ME,  // Математика та економіка
    FI,  // Фізика та інформатика
    TN   // Трудове навчання
};

// Структура даних про студента (Рівень В, фіксований розмір для бінарного файлу)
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

// Формування бінарного файлу структур студентів з клавіатури
void CreateBIN(const char* fname);

// Виведення вмісту бінарного файлу у вигляді таблиці з 9 стовпців
void PrintBIN(const char* fname);

// Обчислення кількості оцінок «5», «4», «3» з фізики (Варіант 12, запит 1)
bool CountPhysicsGrades(const char* fname, int& count5, int& count4, int& count3);

// Обчислення кількості студентів, які отримали з фізики та математики «4» або «5» (Варіант 12, запит 2)
int CountPhysMath45(const char* fname);
