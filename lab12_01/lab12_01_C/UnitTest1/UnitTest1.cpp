#include "pch.h"
#include "CppUnitTest.h"
#define _CRT_SECURE_NO_WARNINGS
#include <cstdio>
#include "../lab12_01_C/bin_c_ops.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:
        // 1. Пошук максимальної непарної та мінімальної парної серед додатних і від'ємних чисел
        TEST_METHOD(TestFindMaxOddMinEvenMixed)
        {
            const char* fname = "test_c_mixed.dat";
            int data[] = { -7, -4, 3, 10, -2, 9, 0 };
            FILE* f = fopen(fname, "wb");
            Assert::IsNotNull(f);
            fwrite(data, sizeof(int), 7, f);
            fclose(f);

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
            const char* fname = "test_c_odd.dat";
            int data[] = { -15, -3, 1, 7 };
            FILE* f = fopen(fname, "wb");
            Assert::IsNotNull(f);
            fwrite(data, sizeof(int), 4, f);
            fclose(f);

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
            const char* fname = "test_c_even.dat";
            int data[] = { 8, 2, -10, 4 };
            FILE* f = fopen(fname, "wb");
            Assert::IsNotNull(f);
            fwrite(data, sizeof(int), 4, f);
            fclose(f);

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
            const char* fname = "test_c_src.dat";
            const char* gname = "test_c_dst.dat";
            int data[] = { 12, -5, 17, 4, -8 };
            FILE* f = fopen(fname, "wb");
            Assert::IsNotNull(f);
            fwrite(data, sizeof(int), 5, f);
            fclose(f);

            bool ok = ProcessBIN(fname, gname);
            Assert::IsTrue(ok);

            FILE* g = fopen(gname, "rb");
            Assert::IsNotNull(g);
            int res[2] = { 0, 0 };
            size_t cnt = fread(res, sizeof(int), 2, g);
            fclose(g);

            remove(fname);
            remove(gname);

            Assert::AreEqual((size_t)2, cnt);
            Assert::AreEqual(17, res[0]);
            Assert::AreEqual(-8, res[1]);

            Assert::IsFalse(ProcessBIN("no_such_file_12345.dat", gname));
        }
    };
}
