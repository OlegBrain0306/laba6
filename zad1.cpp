#include <iostream>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <string>

using namespace std;

// Вывод числовой матрицы M x N
void printMatrix(int** matrix, int M, int N) {
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            cout << setw(5) << matrix[i][j];
        }
        cout << endl;
    }
}

// Создание динамической числовой матрицы
int** createMatrix(int M, int N) {
    int** matrix = new int*[M];

    for (int i = 0; i < M; i++) {
        matrix[i] = new int[N];
    }

    return matrix;
}

// Удаление динамической числовой матрицы
void deleteMatrix(int** matrix, int M) {
    for (int i = 0; i < M; i++) {
        delete[] matrix[i];
    }

    delete[] matrix;
}

// Пункт 1
void task1() {
    int M, N;

    cout << "Введите M и N (M > 5, N > 5): ";
    cin >> M >> N;

    if (M <= 5 || N <= 5) {
        cout << "Ошибка: M и N должны быть больше 5" << endl;
        return;
    }

    int** matrix = createMatrix(M, N);

    // Заполнение случайными числами от -50 до 50
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            matrix[i][j] = rand() % 101 - 50;
        }
    }

    cout << "\nИсходная матрица:" << endl;
    printMatrix(matrix, M, N);

    int bestRow = 0;
    int bestStart = 0;
    int bestLength = 1;

    // Ищем самую длинную строго возрастающую последовательность
    for (int i = 0; i < M; i++) {
        int currentStart = 0;
        int currentLength = 1;

        for (int j = 1; j < N; j++) {
            if (matrix[i][j] > matrix[i][j - 1]) {
                currentLength++;
            } else {
                currentStart = j;
                currentLength = 1;
            }

            if (currentLength > bestLength) {
                bestLength = currentLength;
                bestStart = currentStart;
                bestRow = i;
            }
        }
    }

    // Создаём одномерный динамический массив
    int* result = new int[bestLength];

    for (int i = 0; i < bestLength; i++) {
        result[i] = matrix[bestRow][bestStart + i];
    }

    cout << "\nСтрока с самой длинной возрастающей последовательностью: " << bestRow + 1 << endl;
    cout << "Длина последовательности: " << bestLength << endl;

    cout << "Одномерный динамический массив: ";
    for (int i = 0; i < bestLength; i++) {
        cout << result[i] << " ";
    }
    cout << endl;

    delete[] result;
    deleteMatrix(matrix, M);
}

// Пункт 2
void task2() {
    int M;

    cout << "Введите M (M > 5): ";
    cin >> M;

    if (M <= 5) {
        cout << "Ошибка: M должно быть больше 5" << endl;
        return;
    }

    int** matrix = createMatrix(M, M);

    // Заполнение случайными числами от 100 до 200
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < M; j++) {
            matrix[i][j] = rand() % 101 + 100;
        }
    }

    cout << "\nИсходная матрица:" << endl;
    printMatrix(matrix, M, M);

    int sumEvenColumns = 0;
    int countEvenColumns = 0;

    int sumOddRows = 0;
    int countOddRows = 0;

    // Среднее арифметическое элементов чётных столбцов
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < M; j++) {
            if ((j+1) % 2 == 0) {
                sumEvenColumns += matrix[i][j];
                countEvenColumns++;
            }
        }
    }

    // Среднее арифметическое элементов нечётных строк
    for (int i = 0; i < M; i++) {
        if ((i + 1) % 2 != 0) {
            for (int j = 0; j < M; j++) {
                sumOddRows += matrix[i][j];
                countOddRows++;
            }
        }
    }

    double averageEvenColumns = (double)sumEvenColumns / countEvenColumns;
    double averageOddRows = (double)sumOddRows / countOddRows;

    cout << "\nСреднее арифметическое элементов чётных столбцов: " << averageEvenColumns << endl;
    cout << "Среднее арифметическое элементов нечётных строк: " << averageOddRows << endl;

    int* diagonal = new int[M];

    // Копируем главную диагональ в массив
    for (int i = 0; i < M; i++) {
        diagonal[i] = matrix[i][i];
    }

    // Сортировка диагонали пузырьком
    if (averageEvenColumns > averageOddRows) {
        // По убыванию
        for (int i = 0; i < M - 1; i++) {
            for (int j = 0; j < M - 1 - i; j++) {
                if (diagonal[j] < diagonal[j + 1]) {
                    int temp = diagonal[j];
                    diagonal[j] = diagonal[j + 1];
                    diagonal[j + 1] = temp;
                }
            }
        }

        cout << "\nСреднее чётных столбцов больше среднего нечётных строк." << endl;
        cout << "Главная диагональ отсортирована по убыванию." << endl;
    } else {
        // По возрастанию
        for (int i = 0; i < M - 1; i++) {
            for (int j = 0; j < M - 1 - i; j++) {
                if (diagonal[j] > diagonal[j + 1]) {
                    int temp = diagonal[j];
                    diagonal[j] = diagonal[j + 1];
                    diagonal[j + 1] = temp;
                }
            }
        }

        cout << "\nСреднее чётных столбцов меньше или равно среднему нечётных строк." << endl;
        cout << "Главная диагональ отсортирована по возрастанию." << endl;
    }

    // Записываем отсортированную диагональ обратно
    for (int i = 0; i < M; i++) {
        matrix[i][i] = diagonal[i];
    }

    cout << "\nМатрица после изменения:" << endl;
    printMatrix(matrix, M, M);

    delete[] diagonal;
    deleteMatrix(matrix, M);
}

// Вывод символьной матрицы
void printCharMatrix(char** matrix, int M, int N) {
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            cout << setw(3) << matrix[i][j];
        }
        cout << endl;
    }
}

// Проверка поиска слова
bool searchWord(char** matrix, bool** used, int M, int N, string word, int index, int row, int col) {
    if (index == word.length()) {
        return true;
    }

    if (row < 0 || row >= M || col < 0 || col >= N) {
        return false;
    }

    if (used[row][col]) {
        return false;
    }

    if (matrix[row][col] != word[index]) {
        return false;
    }

    used[row][col] = true;

    bool found =
        searchWord(matrix, used, M, N, word, index + 1, row - 1, col) ||
        searchWord(matrix, used, M, N, word, index + 1, row + 1, col) ||
        searchWord(matrix, used, M, N, word, index + 1, row, col - 1) ||
        searchWord(matrix, used, M, N, word, index + 1, row, col + 1);

    used[row][col] = false;

    return found;
}

// Пункт 3
void task3() {
    int M, N;
    string word;

    cout << "Введите M и N (5 <= M, N <= 10): ";
    cin >> M >> N;

    if (M < 5 || M > 10 || N < 5 || N > 10) {
        cout << "Ошибка: M и N должны быть от 5 до 10" << endl;
        return;
    }

    char** matrix = new char*[M];

    for (int i = 0; i < M; i++) {
        matrix[i] = new char[N];
    }

    // Заполнение случайными заглавными буквами A-Z
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            matrix[i][j] = 'A' + rand() % 26;
        }
    }

    cout << "\nМатрица букв:" << endl;
    printCharMatrix(matrix, M, N);

    cout << "\nВведите слово заглавными английскими буквами: ";
    cin >> word;

    bool** used = new bool*[M];

    for (int i = 0; i < M; i++) {
        used[i] = new bool[N];

        for (int j = 0; j < N; j++) {
            used[i][j] = false;
        }
    }

    bool found = false;

    // Пробуем начать поиск с каждой клетки
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            if (searchWord(matrix, used, M, N, word, 0, i, j)) {
                found = true;
            }
        }
    }

    if (found) {
        cout << "\nСлово найдено в матрице." << endl;
    } else {
        cout << "\nСлово не найдено в матрице." << endl;
    }

    for (int i = 0; i < M; i++) {
        delete[] used[i];
    }
    delete[] used;

    for (int i = 0; i < M; i++) {
        delete[] matrix[i];
    }
    delete[] matrix;
}

int main() {
    srand(time(0));

    int choice;

    cout << "Лабораторная работа 6" << endl;
    cout << "Задание 1, вариант 8" << endl;
    cout << endl;

    cout << "1 - Самая длинная возрастающая последовательность в строках" << endl;
    cout << "2 - Сортировка главной диагонали по условию" << endl;
    cout << "3 - Поиск слова в матрице букв" << endl;

    cout << "\nВыберите пункт: ";
    cin >> choice;

    switch (choice) {
        case 1:
            task1();
            break;

        case 2:
            task2();
            break;

        case 3:
            task3();
            break;

        default:
            cout << "Неверный выбор!" << endl;
            break;
    }

    return 0;
}