#include "pch.h"
#include "CppUnitTest.h"
#define _CRT_SECURE_NO_WARNINGS
#include <fstream>
#include <cstdio>
#include <cstring>
#include "../lab12_03_B/student_sort.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:
        // Допоміжний метод створення запису студента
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

        // 1. Перевірка фізичного сортування за трьома ключами (фізика зрост., курс зрост., прізвище спад.)
        TEST_METHOD(TestPhysicalSortBIN)
        {
            const char* fname = "test_12_03_sort.dat";
            {
                ofstream fout(fname, ios::binary);
                Assert::IsTrue(fout.is_open());
                Student arr[] = {
                    MakeStudent("Авраменко", 2, KN, 4, 5, 5),
                    MakeStudent("Яковенко", 2, INF, 4, 4, 4),
                    MakeStudent("Бойко", 1, ME, 4, 3, 4),
                    MakeStudent("Дмитренко", 3, FI, 3, 5, 5),
                    MakeStudent("Петренко", 1, TN, 5, 4, 4)
                };
                fout.write((char*)arr, sizeof(arr));
            }

            Assert::IsTrue(SortBIN(fname));

            fstream f(fname, ios::binary | ios::in);
            Assert::IsTrue(f.is_open());
            Assert::AreEqual(5, GetRecordCount(f));
            Assert::AreEqual("Дмитренко", fRead(f, 0).prizv); // фізика = 3
            Assert::AreEqual("Бойко", fRead(f, 1).prizv);     // фізика = 4, курс = 1
            Assert::AreEqual("Яковенко", fRead(f, 2).prizv);  // фізика = 4, курс = 2, прізвище спадання
            Assert::AreEqual("Авраменко", fRead(f, 3).prizv); // фізика = 4, курс = 2, прізвище спадання
            Assert::AreEqual("Петренко", fRead(f, 4).prizv);  // фізика = 5
            f.close();
            remove(fname);
        }

        // 2. Перевірка індексного сортування без зміни вихідного файлу
        TEST_METHOD(TestIndexSortBIN)
        {
            const char* fname = "test_12_03_idx_src.dat";
            const char* iname = "test_12_03_idx.dat";
            {
                ofstream fout(fname, ios::binary);
                Assert::IsTrue(fout.is_open());
                Student arr[] = {
                    MakeStudent("Авраменко", 2, KN, 5, 5, 5),
                    MakeStudent("Яковенко", 1, INF, 4, 4, 4),
                    MakeStudent("Бойко", 1, ME, 4, 3, 4)
                };
                fout.write((char*)arr, sizeof(arr));
            }

            Assert::IsTrue(IndexSortBIN(fname, iname));

            // Перевіряємо, що вихідний файл не змінився
            fstream f(fname, ios::binary | ios::in);
            Assert::AreEqual("Авраменко", fRead(f, 0).prizv);

            // Перевіряємо порядок індексів: 1 (Яковенко: 4,1), 2 (Бойко: 4,1), 0 (Авраменко: 5,2)
            ifstream idx(iname, ios::binary);
            int p0 = -1, p1 = -1, p2 = -1;
            idx.read((char*)&p0, sizeof(int));
            idx.read((char*)&p1, sizeof(int));
            idx.read((char*)&p2, sizeof(int));

            idx.close();
            f.close();
            remove(fname);
            remove(iname);

            Assert::AreEqual(1, p0);
            Assert::AreEqual(2, p1);
            Assert::AreEqual(0, p2);
        }

        // 3. Перевірка бінарного пошуку наявного та відсутнього студента
        TEST_METHOD(TestBinSearchBIN)
        {
            const char* fname = "test_12_03_search.dat";
            {
                ofstream fout(fname, ios::binary);
                Assert::IsTrue(fout.is_open());
                Student arr[] = {
                    MakeStudent("Авраменко", 2, KN, 4, 5, 5),
                    MakeStudent("Яковенко", 2, INF, 4, 4, 4),
                    MakeStudent("Бойко", 1, ME, 4, 3, 4),
                    MakeStudent("Дмитренко", 3, FI, 3, 5, 5),
                    MakeStudent("Петренко", 1, TN, 5, 4, 4)
                };
                fout.write((char*)arr, sizeof(arr));
            }

            Assert::IsTrue(SortBIN(fname));

            int posFirst = BinSearchBIN(fname, "Дмитренко", 3, 3);
            int posMid = BinSearchBIN(fname, "Яковенко", 2, 4);
            int posLast = BinSearchBIN(fname, "Петренко", 1, 5);
            int posMiss = BinSearchBIN(fname, "Мельник", 2, 4);
            remove(fname);

            Assert::AreEqual(0, posFirst);
            Assert::AreEqual(2, posMid);
            Assert::AreEqual(4, posLast);
            Assert::AreEqual(-1, posMiss);
        }

        // 4. Перевірка поведінки функцій при відсутньому файлі
        TEST_METHOD(TestMissingFileHandling)
        {
            Assert::IsFalse(SortBIN("missing_12_03.dat"));
            Assert::IsFalse(IndexSortBIN("missing_12_03.dat", "missing_idx.dat"));
            Assert::AreEqual(-1, BinSearchBIN("missing_12_03.dat", "Іваненко", 1, 5));
        }
    };
}
