#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

const int SIZE = 4;
const double EPS = 0.001;

// Вывод исходной системы
void printSystem(double A[SIZE][SIZE], double b[SIZE]) {
    cout << "Исходная система линейных уравнений:" << endl;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            cout << setw(8) << A[i][j] << " * x" << j + 1;

            if (j < SIZE - 1) {
                cout << " + ";
            }
        }

        cout << " = " << b[i] << endl;
    }
}

// Вывод матрицы
void printMatrix(double matrix[SIZE][SIZE], string name) {
    cout << "Матрица " << name << ":" << endl;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            cout << setw(12) << matrix[i][j];
        }
        cout << endl;
    }
}

// Вывод вектора
void printVector(double vector[SIZE], string name) {
    cout << name << ":" << endl;

    for (int i = 0; i < SIZE; i++) {
        cout << name << i + 1 << " = " << vector[i] << endl;
    }
}

// Проверка условия диагонального преобладания
void checkDiagonalDominance(double A[SIZE][SIZE]) {
    cout << "\nПроверка условия диагонального преобладания:" << endl;

    bool isDominant = true;

    for (int i = 0; i < SIZE; i++) {
        double diagonal = fabs(A[i][i]);
        double sum = 0;

        for (int j = 0; j < SIZE; j++) {
            if (i != j) {
                sum += fabs(A[i][j]);
            }
        }

        cout << "Строка " << i + 1 << ": |a"
             << i + 1 << i + 1 << "| = " << diagonal
             << ", сумма остальных = " << sum;

        if (diagonal > sum) {
            cout << " — условие выполняется" << endl;
        } else {
            cout << " — условие не выполняется" << endl;
            isDominant = false;
        }
    }

    if (isDominant) {
        cout << "Матрица имеет строгое диагональное преобладание." << endl;
        cout << "Достаточное условие сходимости метода Зейделя выполнено." << endl;
    } else {
        cout << "Строгое диагональное преобладание отсутствует." << endl;
        cout << "Достаточное условие сходимости не выполнено, поэтому сходимость контролируется по eps." << endl;
    }
}

// LU-разложение A = L * U
void luDecomposition(double A[SIZE][SIZE], double L[SIZE][SIZE], double U[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            L[i][j] = 0;
            U[i][j] = 0;
        }
    }

    for (int i = 0; i < SIZE; i++) {
        // Вычисляем верхнюю треугольную матрицу U
        for (int j = i; j < SIZE; j++) {
            double sum = 0;

            for (int k = 0; k < i; k++) {
                sum += L[i][k] * U[k][j];
            }

            U[i][j] = A[i][j] - sum;
        }

        // Вычисляем нижнюю треугольную матрицу L
        for (int j = i; j < SIZE; j++) {
            if (i == j) {
                L[i][i] = 1;
            } else {
                double sum = 0;

                for (int k = 0; k < i; k++) {
                    sum += L[j][k] * U[k][i];
                }

                L[j][i] = (A[j][i] - sum) / U[i][i];
            }
        }
    }
}

// Решение Ly = b
void forwardSubstitution(double L[SIZE][SIZE], double b[SIZE], double y[SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        double sum = 0;

        for (int j = 0; j < i; j++) {
            sum += L[i][j] * y[j];
        }

        y[i] = b[i] - sum;
    }
}

// Решение Ux = y
void backwardSubstitution(double U[SIZE][SIZE], double y[SIZE], double x[SIZE]) {
    for (int i = SIZE - 1; i >= 0; i--) {
        double sum = 0;

        for (int j = i + 1; j < SIZE; j++) {
            sum += U[i][j] * x[j];
        }

        x[i] = (y[i] - sum) / U[i][i];
    }
}

// Вывод решения
void printSolution(double x[SIZE], string methodName) {
    cout << methodName << ":" << endl;

    for (int i = 0; i < SIZE; i++) {
        cout << "x" << i + 1 << " = " << x[i] << endl;
    }
}

// Метод Зейделя
void seidelMethod(double A[SIZE][SIZE], double b[SIZE], double x[SIZE]) {
    double oldX[SIZE];

    for (int i = 0; i < SIZE; i++) {
        x[i] = 0;
    }

    int iteration = 0;
    double error;

    cout << "\nРешение методом Зейделя:" << endl;
    cout << setw(5) << "N"
         << setw(12) << "x1"
         << setw(12) << "x2"
         << setw(12) << "x3"
         << setw(12) << "x4"
         << setw(12) << "eps" << endl;

    do {
        for (int i = 0; i < SIZE; i++) {
            oldX[i] = x[i];
        }

        for (int i = 0; i < SIZE; i++) {
            double sum = 0;

            for (int j = 0; j < SIZE; j++) {
                if (j != i) {
                    sum += A[i][j] * x[j];
                }
            }

            x[i] = (b[i] - sum) / A[i][i];
        }

        error = fabs(x[0] - oldX[0]);

        for (int i = 1; i < SIZE; i++) {
            double currentError = fabs(x[i] - oldX[i]);

            if (currentError > error) {
                error = currentError;
            }
        }

        iteration++;

        cout << setw(5) << iteration
             << setw(12) << x[0]
             << setw(12) << x[1]
             << setw(12) << x[2]
             << setw(12) << x[3]
             << setw(12) << error << endl;

    } while (error > EPS);
}

int main() {
    cout << fixed << setprecision(6);

    double M = -1.13;
    double N = 0.14;
    double P = 0.87;

    double A[SIZE][SIZE] = {
        { M,    -0.04,  0.21, -1.16 },
        { 0.25, -1.23,  N,    -0.09 },
        {-0.21,  N,     0.80, -0.13 },
        { 0.15, -1.31,  0.06,  P    }
    };

    double b[SIZE] = {
        -1.24,
         P,
         2.56,
         M
    };
    cout << "M = " << M << ", N = " << N << ", P = " << P << endl;
    cout << "Прямой метод: LU-разложение" << endl;
    cout << "Приближённый метод: метод Зейделя" << endl;
    cout << "Точность: " << EPS << endl;
    cout << endl;

    printSystem(A, b);

    cout << endl;
    printMatrix(A, "A");

    cout << endl;
    checkDiagonalDominance(A);

    cout << endl;
    printVector(b, "b");

    // Прямой метод: LU-разложение
    double L[SIZE][SIZE];
    double U[SIZE][SIZE];

    luDecomposition(A, L, U);

    cout << endl;
    printMatrix(L, "L");

    cout << endl;
    printMatrix(U, "U");

    double y[SIZE];
    double xLU[SIZE];

    forwardSubstitution(L, b, y);
    backwardSubstitution(U, y, xLU);

    cout << endl;
    printVector(y, "y");

    cout << endl;
    printSolution(xLU, "Решение системы методом LU-разложения");

    // Приближённый метод: метод Зейделя
    double xSeidel[SIZE];

    seidelMethod(A, b, xSeidel);

    cout << endl;
    printSolution(xSeidel, "Решение системы методом Зейделя");

    cout << endl;
    cout << "Итог:" << endl;
    cout << "Система решена прямым методом LU-разложения и приближённым методом Зейделя." << endl;
    cout << "Точность приближённого метода: " << EPS << endl;

    return 0;
}