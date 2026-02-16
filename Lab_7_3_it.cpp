// Lab_7_3_it.cpp : 
//

#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

void Create(double** a, const int rowCount, const int colCount, const double Low, const double High);
void Input(double** a, const int rowCount, const int colCount);
void Print(double** a, const int rowCount, const int colCount);
void SwapRows(double** a, const int row1, const int row2, const int colCount);
int FindNonZeroPivot(double** a, const int rowCount, const int colCount, const int k);
void Part1_TransformToUpperTriangular(double** a, const int rowCount, const int colCount);
double CalcRowAverage(double** a, const int row, const int colCount);
int Part2_CountRows(double** a, const int rowCount, const int colCount, const double threshold);

int main()
{
    int rowCount, colCount;
    double threshold;

    cout << "rowCount = "; cin >> rowCount;
    cout << "colCount = "; cin >> colCount;

    double** a = new double* [rowCount];
    for (int i = 0; i < rowCount; i++)
        a[i] = new double[colCount];

    Input(a, rowCount, colCount);
    Print(a, rowCount, colCount);

    Part1_TransformToUpperTriangular(a, rowCount, colCount);

    cout << "Matrix after transformation to upper triangular form:" << endl;
    Print(a, rowCount, colCount);

    cout << "threshold = "; cin >> threshold;

    int count = Part2_CountRows(a, rowCount, colCount, threshold);
    cout << "Number of rows with average < " << threshold << ": " << count << endl;
    cout << endl;

    for (int i = 0; i < rowCount; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}

void Create(double** a, const int rowCount, const int colCount, const double Low, const double High)
{
    for (int i = 0; i < rowCount; i++)
        for (int j = 0; j < colCount; j++)
            a[i][j] = Low + (rand() / (double)RAND_MAX) * (High - Low);
}

void Input(double** a, const int rowCount, const int colCount)
{
    for (int i = 0; i < rowCount; i++)
    {
        for (int j = 0; j < colCount; j++)
        {
            cout << "a[" << i << "][" << j << "] = ";
            cin >> a[i][j];
        }
        cout << endl;
    }
}

void Print(double** a, const int rowCount, const int colCount)
{
    cout << endl;
    for (int i = 0; i < rowCount; i++)
    {
        for (int j = 0; j < colCount; j++)
            cout << setw(10) << fixed << setprecision(4) << a[i][j];
        cout << endl;
    }
    cout << endl;
}

void SwapRows(double** a, const int row1, const int row2, const int colCount)
{
    for (int j = 0; j < colCount; j++)
    {
        double temp = a[row1][j];
        a[row1][j] = a[row2][j];
        a[row2][j] = temp;
    }
}

int FindNonZeroPivot(double** a, const int rowCount, const int colCount, const int k)
{
    const double epsilon = 1e-10;
    for (int i = k; i < rowCount; i++)
        if (fabs(a[i][k]) > epsilon)
            return i;
    return -1;
}

void Part1_TransformToUpperTriangular(double** a, const int rowCount, const int colCount)
{
    const double epsilon = 1e-10;

    for (int k = 0; k < rowCount && k < colCount; k++)
    {
        int pivotRow = FindNonZeroPivot(a, rowCount, colCount, k);

        if (pivotRow == -1)
            continue;

        if (pivotRow != k)
            SwapRows(a, k, pivotRow, colCount);

        double divisor = a[k][k];
        if (fabs(divisor) > epsilon)
        {
            for (int j = 0; j < colCount; j++)
                a[k][j] /= divisor;
        }

        for (int i = k + 1; i < rowCount; i++)
        {
            double factor = a[i][k];
            for (int j = 0; j < colCount; j++)
                a[i][j] -= factor * a[k][j];
        }
    }
}

double CalcRowAverage(double** a, const int row, const int colCount)
{
    double sum = 0.0;
    for (int j = 0; j < colCount; j++)
        sum += a[row][j];
    return sum / colCount;
}

int Part2_CountRows(double** a, const int rowCount, const int colCount, const double threshold)
{
    int count = 0;
    for (int i = 0; i < rowCount; i++)
    {
        double average = CalcRowAverage(a, i, colCount);
        if (average < threshold)
            count++;
    }
    return count;
}