// ==================== bin_cpp_ops.h ====================
// bin_cpp_ops.h — оголошення функцій роботи з бінарним файлом цілих чисел у стилі C++ (fstream)
#pragma once

// Формування бінарного файлу цілих чисел з клавіатури
void CreateBIN(const char* fname);

// Виведення вмісту бінарного файлу цілих чисел на екран
void PrintBIN(const char* fname);

// Пошук максимальної непарної та мінімальної парної компонент у бінарному файлі
bool FindMaxOddMinEven(const char* fname, int& maxOdd, bool& hasOdd, int& minEven, bool& hasEven);

// Запис максимальної непарної та мінімальної парної компонент в інший бінарний файл
bool ProcessBIN(const char* fname, const char* gname);
