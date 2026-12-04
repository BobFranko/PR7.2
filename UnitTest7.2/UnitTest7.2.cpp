#include "pch.h"
#include "CppUnitTest.h"
#include "../PR7.2/PR7.2.cpp" 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestLab722
{
    static int** MakeMatrix(const int* values, const int k, const int n)
    {
        int** m = new int* [k];
        for (int i = 0; i < k; i++)
        {
            m[i] = new int[n];
            for (int j = 0; j < n; j++)
                m[i][j] = values[i * n + j];
        }
        return m;
    }

    static void FreeMatrix(int** m, const int k)
    {
        for (int i = 0; i < k; i++)
            delete[] m[i];
        delete[] m;
    }

    TEST_CLASS(UnitTestLab722)
    {
    public:

        // SearchMaxMinInColumn повертає номери рядків max і min у стовпчику
        TEST_METHOD(TestSearchMaxMinInColumn)
        {
            const int src[] = { 5, 1,
                                9, 2,
                                3, 3,
                                7, 4 };
            int** m = MakeMatrix(src, 4, 2);

            int maxRow = 0, minRow = 0;
            SearchMaxMinInColumn(m, 4, 0, 0, maxRow, minRow);

            Assert::AreEqual(1, maxRow);   // 9
            Assert::AreEqual(2, minRow);   // 3

            FreeMatrix(m, 4);
        }

        // ChangeMaxMinInOddColumns міняє max і min лише в 1-му і 3-му стовпцях
        TEST_METHOD(TestChangeMaxMinInOddColumns)
        {
            const int src[] = { 5, 1, 2,
                                9, 2, 8,
                                3, 3, 1,
                                7, 4, 6 };
            const int expected[] = { 5, 1, 2,
                                     3, 2, 1,
                                     9, 3, 8,
                                     7, 4, 6 };
            int** m = MakeMatrix(src, 4, 3);

            ChangeMaxMinInOddColumns(m, 4, 3, 0);

            for (int i = 0; i < 4; i++)
                for (int j = 0; j < 3; j++)
                    Assert::AreEqual(expected[i * 3 + j], m[i][j]);

            FreeMatrix(m, 4);
        }
    };
}