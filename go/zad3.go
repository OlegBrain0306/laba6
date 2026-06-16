package main

import (
	"fmt"
	"math"
)

const SIZE = 4
const EPS = 0.001

// Вывод исходной системы
func printSystem(A [SIZE][SIZE]float64, b [SIZE]float64) {
	fmt.Println("Исходная система линейных уравнений:")

	for i := 0; i < SIZE; i++ {
		for j := 0; j < SIZE; j++ {
			fmt.Printf("%9.3f * x%d", A[i][j], j+1)

			if j < SIZE-1 {
				fmt.Print(" + ")
			}
		}

		fmt.Printf(" = %.3f\n", b[i])
	}
}

// Вывод матрицы
func printMatrix(matrix [SIZE][SIZE]float64, name string) {
	fmt.Println("Матрица", name+":")

	for i := 0; i < SIZE; i++ {
		for j := 0; j < SIZE; j++ {
			fmt.Printf("%12.6f", matrix[i][j])
		}
		fmt.Println()
	}
}

// Вывод вектора
func printVector(vector [SIZE]float64, name string) {
	fmt.Println(name + ":")

	for i := 0; i < SIZE; i++ {
		fmt.Printf("%s%d = %.6f\n", name, i+1, vector[i])
	}
}

// LU-разложение A = L * U
func luDecomposition(A [SIZE][SIZE]float64) ([SIZE][SIZE]float64, [SIZE][SIZE]float64) {
	var L [SIZE][SIZE]float64
	var U [SIZE][SIZE]float64

	for i := 0; i < SIZE; i++ {
		// Вычисляем верхнюю треугольную матрицу U
		for j := i; j < SIZE; j++ {
			sum := 0.0

			for k := 0; k < i; k++ {
				sum += L[i][k] * U[k][j]
			}

			U[i][j] = A[i][j] - sum
		}

		// Вычисляем нижнюю треугольную матрицу L
		for j := i; j < SIZE; j++ {
			if i == j {
				L[i][i] = 1
			} else {
				sum := 0.0

				for k := 0; k < i; k++ {
					sum += L[j][k] * U[k][i]
				}

				L[j][i] = (A[j][i] - sum) / U[i][i]
			}
		}
	}

	return L, U
}

// Решение Ly = b
func forwardSubstitution(L [SIZE][SIZE]float64, b [SIZE]float64) [SIZE]float64 {
	var y [SIZE]float64

	for i := 0; i < SIZE; i++ {
		sum := 0.0

		for j := 0; j < i; j++ {
			sum += L[i][j] * y[j]
		}

		y[i] = b[i] - sum
	}

	return y
}

// Решение Ux = y
func backwardSubstitution(U [SIZE][SIZE]float64, y [SIZE]float64) [SIZE]float64 {
	var x [SIZE]float64

	for i := SIZE - 1; i >= 0; i-- {
		sum := 0.0

		for j := i + 1; j < SIZE; j++ {
			sum += U[i][j] * x[j]
		}

		x[i] = (y[i] - sum) / U[i][i]
	}

	return x
}

// Вывод решения
func printSolution(x [SIZE]float64, methodName string) {
	fmt.Println(methodName + ":")

	for i := 0; i < SIZE; i++ {
		fmt.Printf("x%d = %.6f\n", i+1, x[i])
	}
}

// Метод Зейделя
func seidelMethod(A [SIZE][SIZE]float64, b [SIZE]float64) [SIZE]float64 {
	var x [SIZE]float64
	var oldX [SIZE]float64

	iteration := 0
	error := 0.0

	fmt.Println()
	fmt.Println("Решение методом Зейделя:")
	fmt.Printf("%5s%12s%12s%12s%12s%12s\n", "N", "x1", "x2", "x3", "x4", "eps")

	for {
		for i := 0; i < SIZE; i++ {
			oldX[i] = x[i]
		}

		for i := 0; i < SIZE; i++ {
			sum := 0.0

			for j := 0; j < SIZE; j++ {
				if j != i {
					sum += A[i][j] * x[j]
				}
			}

			x[i] = (b[i] - sum) / A[i][i]
		}

		error = math.Abs(x[0] - oldX[0])

		for i := 1; i < SIZE; i++ {
			currentError := math.Abs(x[i] - oldX[i])

			if currentError > error {
				error = currentError
			}
		}

		iteration++

		fmt.Printf("%5d%12.6f%12.6f%12.6f%12.6f%12.6f\n",
			iteration, x[0], x[1], x[2], x[3], error)

		if error <= EPS {
			break
		}
	}

	return x
}

func main() {
	M := -1.13
	N := 0.14
	P := 0.87

	A := [SIZE][SIZE]float64{
		{M, -0.04, 0.21, -1.16},
		{0.25, -1.23, N, -0.09},
		{-0.21, N, 0.80, -0.13},
		{0.15, -1.31, 0.06, P},
	}

	b := [SIZE]float64{
		-1.24,
		P,
		2.56,
		M,
	}

	fmt.Println("Лабораторная работа 6")
	fmt.Println("Задание 3")
	fmt.Println("Вариант 7")
	fmt.Printf("M = %.2f, N = %.2f, P = %.2f\n", M, N, P)
	fmt.Println("Прямой метод: LU-разложение")
	fmt.Println("Приближённый метод: метод Зейделя")
	fmt.Printf("Точность: %.3f\n", EPS)
	fmt.Println()

	printSystem(A, b)

	fmt.Println()
	printMatrix(A, "A")

	fmt.Println()
	printVector(b, "b")

	// Прямой метод: LU-разложение
	L, U := luDecomposition(A)

	fmt.Println()
	printMatrix(L, "L")

	fmt.Println()
	printMatrix(U, "U")

	y := forwardSubstitution(L, b)
	xLU := backwardSubstitution(U, y)

	fmt.Println()
	printVector(y, "y")

	fmt.Println()
	printSolution(xLU, "Решение системы методом LU-разложения")

	// Приближённый метод: метод Зейделя
	xSeidel := seidelMethod(A, b)

	fmt.Println()
	printSolution(xSeidel, "Решение системы методом Зейделя")

	fmt.Println()
	fmt.Println("Итог:")
	fmt.Println("Система решена прямым методом LU-разложения и приближённым методом Зейделя.")
	fmt.Printf("Точность приближённого метода: %.3f\n", EPS)
}
