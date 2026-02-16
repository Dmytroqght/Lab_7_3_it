#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_7_3_it.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

void Part1_TransformToUpperTriangular(double** a, const int rowCount, const int colCount);
int Part2_CountRows(double** a, const int rowCount, const int colCount, const double threshold);
double CalcRowAverage(double** a, const int row, const int colCount);

namespace Lab7_3_Test
{
    TEST_CLASS(MatrixTests)
    {
    public:

        double** CreateMatrix(int rows, int cols)
        {
            double** a = new double* [rows];
            for (int i = 0; i < rows; i++)
                a[i] = new double[cols];
            return a;
        }

        void DeleteMatrix(double** a, int rows)
        {
            for (int i = 0; i < rows; i++)
                delete[] a[i];
            delete[] a;
        }

        TEST_METHOD(Test_RowAverage)
        {
            int rows = 1, cols = 4;
            double** a = CreateMatrix(rows, cols);

            a[0][0] = 2;
            a[0][1] = 4;
            a[0][2] = 6;
            a[0][3] = 8;

            double avg = CalcRowAverage(a, 0, cols);

            Assert::AreEqual(5.0, avg, 0.0001);

            DeleteMatrix(a, rows);
        }

        TEST_METHOD(Test_CountRowsBelowThreshold)
        {
            int rows = 2, cols = 2;
            double** a = CreateMatrix(rows, cols);

            a[0][0] = 1; a[0][1] = 1;  // avg = 1
            a[1][0] = 5; a[1][1] = 5;  // avg = 5

            int count = Part2_CountRows(a, rows, cols, 3.0);

            Assert::AreEqual(1, count);

            DeleteMatrix(a, rows);
        }

        TEST_METHOD(Test_UpperTriangular)
        {
            int rows = 2, cols = 2;
            double** a = CreateMatrix(rows, cols);

            a[0][0] = 2; a[0][1] = 1;
            a[1][0] = 4; a[1][1] = 3;

            Part1_TransformToUpperTriangular(a, rows, cols);

            Assert::AreEqual(1.0, a[0][0], 0.0001);
            Assert::AreEqual(0.0, a[1][0], 0.0001);

            DeleteMatrix(a, rows);
        }
    };
}
