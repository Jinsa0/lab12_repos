#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include <cstdio>
#include "../lab12_01_C++/bin_cpp_ops.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:
        // 1. Пошук максимальної непарної та мінімальної парної серед додатних і від'ємних чисел
        TEST_METHOD(TestFindMaxOddMinEvenMixed)
        {
            const char* fname = "test_cpp_mixed.dat";
            int data[] = { -7, -4, 3, 10, -2, 9, 0 };
            {
                ofstream fout(fname, ios::binary);
                Assert::IsTrue(fout.is_open());
                fout.write((char*)data, sizeof(data));
            }

            int maxOdd = 0, minEven = 0;
            bool hasOdd = false, hasEven = false;
            bool ok = FindMaxOddMinEven(fname, maxOdd, hasOdd, minEven, hasEven);
            remove(fname);

            Assert::IsTrue(ok);
            Assert::IsTrue(hasOdd);
            Assert::IsTrue(hasEven);
            Assert::AreEqual(9, maxOdd);
            Assert::AreEqual(-4, minEven);
        }

        // 2. Файл містить лише непарні числа
        TEST_METHOD(TestFindMaxOddOnlyOdd)
        {
            const char* fname = "test_cpp_odd.dat";
            int data[] = { -15, -3, 1, 7 };
            {
                ofstream fout(fname, ios::binary);
                Assert::IsTrue(fout.is_open());
                fout.write((char*)data, sizeof(data));
            }

            int maxOdd = 0, minEven = 0;
            bool hasOdd = false, hasEven = false;
            bool ok = FindMaxOddMinEven(fname, maxOdd, hasOdd, minEven, hasEven);
            remove(fname);

            Assert::IsTrue(ok);
            Assert::IsTrue(hasOdd);
            Assert::IsFalse(hasEven);
            Assert::AreEqual(7, maxOdd);
        }

        // 3. Файл містить лише парні числа
        TEST_METHOD(TestFindMinEvenOnlyEven)
        {
            const char* fname = "test_cpp_even.dat";
            int data[] = { 8, 2, -10, 4 };
            {
                ofstream fout(fname, ios::binary);
                Assert::IsTrue(fout.is_open());
                fout.write((char*)data, sizeof(data));
            }

            int maxOdd = 0, minEven = 0;
            bool hasOdd = false, hasEven = false;
            bool ok = FindMaxOddMinEven(fname, maxOdd, hasOdd, minEven, hasEven);
            remove(fname);

            Assert::IsTrue(ok);
            Assert::IsFalse(hasOdd);
            Assert::IsTrue(hasEven);
            Assert::AreEqual(-10, minEven);
        }

        // 4. Перевірка запису результатів функцією ProcessBIN та обробки неіснуючого файлу
        TEST_METHOD(TestProcessBinAndMissingFile)
        {
            const char* fname = "test_cpp_src.dat";
            const char* gname = "test_cpp_dst.dat";
            int data[] = { 12, -5, 17, 4, -8 };
            {
                ofstream fout(fname, ios::binary);
                Assert::IsTrue(fout.is_open());
                fout.write((char*)data, sizeof(data));
            }

            bool ok = ProcessBIN(fname, gname);
            Assert::IsTrue(ok);

            int res[2] = { 0, 0 };
            int readCount = 0;
            {
                ifstream gin(gname, ios::binary);
                Assert::IsTrue(gin.is_open());
                while (readCount < 2 && gin.read((char*)&res[readCount], sizeof(int)))
                    readCount++;
            }

            remove(fname);
            remove(gname);

            Assert::AreEqual(2, readCount);
            Assert::AreEqual(17, res[0]);
            Assert::AreEqual(-8, res[1]);

            Assert::IsFalse(ProcessBIN("no_such_file_12345.dat", gname));
        }
    };
}
