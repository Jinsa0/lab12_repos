#include "pch.h"
#include "CppUnitTest.h"
#define _CRT_SECURE_NO_WARNINGS
#include <fstream>
#include <cstdio>
#include <cstring>
#include "../lab12_02_B/student_bin.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:
        // Допоміжний метод створення тестового студента
        static Student MakeStudent(const char* prizv, int kurs, Speciality spec,
            int fiz, int mat, int third)
        {
            Student s{};
            strncpy(s.prizv, prizv, sizeof(s.prizv) - 1);
            s.kurs = kurs;
            s.spec = spec;
            s.fizyka = fiz;
            s.matematyka = mat;
            if (spec == KN)
                s.programuvannia = third;
            else if (spec == INF)
                s.chyselni_metody = third;
            else
                s.pedagogika = third;
            return s;
        }

        // 1. Перевірка підрахунку оцінок «5», «4», «3» з фізики у бінарному файлі
        TEST_METHOD(TestCountPhysicsGrades)
        {
            const char* fname = "test_12_02_grades.dat";
            {
                ofstream fout(fname, ios::binary);
                Assert::IsTrue(fout.is_open());
                Student arr[] = {
                    MakeStudent("Іваненко", 1, KN, 5, 5, 5),
                    MakeStudent("Петренко", 2, INF, 4, 3, 4),
                    MakeStudent("Сидоренко", 1, ME, 3, 4, 4),
                    MakeStudent("Коваленко", 3, FI, 5, 4, 5),
                    MakeStudent("Шевченко", 2, TN, 2, 3, 4)
                };
                fout.write((char*)arr, sizeof(arr));
            }

            int c5 = -1, c4 = -1, c3 = -1;
            bool ok = CountPhysicsGrades(fname, c5, c4, c3);
            remove(fname);

            Assert::IsTrue(ok);
            Assert::AreEqual(2, c5);
            Assert::AreEqual(1, c4);
            Assert::AreEqual(1, c3);
        }

        // 2. Перевірка підрахунку студентів з оцінками «4» або «5» з фізики та математики
        TEST_METHOD(TestCountPhysMath45)
        {
            const char* fname = "test_12_02_pm45.dat";
            {
                ofstream fout(fname, ios::binary);
                Assert::IsTrue(fout.is_open());
                Student arr[] = {
                    MakeStudent("Авраменко", 1, KN, 5, 5, 5),  // підходить
                    MakeStudent("Бондар", 2, INF, 4, 4, 3),    // підходить
                    MakeStudent("Григоренко", 1, ME, 5, 3, 5), // ні (математика 3)
                    MakeStudent("Дмитренко", 3, FI, 3, 5, 4),  // ні (фізика 3)
                    MakeStudent("Зінченко", 2, TN, 4, 5, 4)    // підходить
                };
                fout.write((char*)arr, sizeof(arr));
            }

            int res = CountPhysMath45(fname);
            remove(fname);

            Assert::AreEqual(3, res);
        }

        // 3. Перевірка на порожньому бінарному файлі
        TEST_METHOD(TestEmptyBinaryFile)
        {
            const char* fname = "test_12_02_empty.dat";
            {
                ofstream fout(fname, ios::binary);
                Assert::IsTrue(fout.is_open());
            }

            int c5 = -1, c4 = -1, c3 = -1;
            bool ok = CountPhysicsGrades(fname, c5, c4, c3);
            int pm = CountPhysMath45(fname);
            remove(fname);

            Assert::IsTrue(ok);
            Assert::AreEqual(0, c5);
            Assert::AreEqual(0, c4);
            Assert::AreEqual(0, c3);
            Assert::AreEqual(0, pm);
        }

        // 4. Перевірка обробки відсутнього файлу
        TEST_METHOD(TestMissingBinaryFile)
        {
            int c5 = 0, c4 = 0, c3 = 0;
            Assert::IsFalse(CountPhysicsGrades("non_existent_12_02.dat", c5, c4, c3));
            Assert::AreEqual(-1, CountPhysMath45("non_existent_12_02.dat"));
        }
    };
}
