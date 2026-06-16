#include <iostream>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <cmath>

using namespace std;

const int INF = 1000000000;

struct Cell {
    int row;
    int col;
};

// Вывод доски
void printBoard(const vector<vector<int>>& board) {
    for (int i = 0; i < board.size(); i++) {
        for (int j = 0; j < board[i].size(); j++) {
            cout << setw(3) << board[i][j];
        }
        cout << endl;
    }
}

// Проверка: клетка находится на границе доски
bool isBorder(int i, int j, int n, int m) {
    return i == 0 || j == 0 || i == n - 1 || j == m - 1;
}

// Создание целевой рамки
vector<vector<int>> createFrameTarget(int n, int m, int borderValue) {
    vector<vector<int>> target(n, vector<int>(m));

    int insideValue = 1 - borderValue;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (isBorder(i, j, n, m)) {
                target[i][j] = borderValue;
            } else {
                target[i][j] = insideValue;
            }
        }
    }

    return target;
}

// Находим клетки, которые отличаются от целевой доски
vector<Cell> findDifferentCells(const vector<vector<int>>& board,
                                const vector<vector<int>>& target) {
    vector<Cell> different;

    for (int i = 0; i < board.size(); i++) {
        for (int j = 0; j < board[i].size(); j++) {
            if (board[i][j] != target[i][j]) {
                different.push_back({i, j});
            }
        }
    }

    return different;
}

// Манхэттенское расстояние между клетками
int distanceCells(Cell a, Cell b) {
    return abs(a.row - b.row) + abs(a.col - b.col);
}

// Минимальное число ходов для исправления всех отличающихся клеток
int minMovesForDifferences(const vector<Cell>& different) {
    int k = different.size();

    if (k == 0) {
        return 0;
    }

    // Если количество отличающихся клеток нечётное,
    // получить такую цель невозможно
    if (k % 2 != 0) {
        return INF;
    }

    /*
        dp[mask] — минимальное число ходов,
        чтобы исправить клетки, отмеченные в mask.

        Одна операция по сути соединяет две отличающиеся клетки путём.
        Цена соединения двух клеток равна расстоянию между ними,
        потому что монету можно "протащить" по соседним клеткам.
    */

    int totalMasks = 1 << k;
    vector<int> dp(totalMasks, INF);

    dp[0] = 0;

    for (int mask = 0; mask < totalMasks; mask++) {
        if (dp[mask] == INF) {
            continue;
        }

        int first = -1;

        for (int i = 0; i < k; i++) {
            if ((mask & (1 << i)) == 0) {
                first = i;
                break;
            }
        }

        if (first == -1) {
            continue;
        }

        for (int j = first + 1; j < k; j++) {
            if ((mask & (1 << j)) == 0) {
                int newMask = mask | (1 << first) | (1 << j);

                int cost = distanceCells(different[first], different[j]);

                dp[newMask] = min(dp[newMask], dp[mask] + cost);
            }
        }
    }

    return dp[totalMasks - 1];
}

// Решение для одной целевой рамки
int solveForTarget(const vector<vector<int>>& board,
                   const vector<vector<int>>& target,
                   string targetName) {
    vector<Cell> different = findDifferentCells(board, target);

    cout << "\n" << targetName << ":" << endl;
    printBoard(target);

    cout << "Количество отличающихся клеток: " << different.size() << endl;

    if (different.size() % 2 != 0) {
        cout << "Эта рамка недостижима, так как число отличающихся клеток нечётное." << endl;
        return INF;
    }

    int moves = minMovesForDifferences(different);

    cout << "Минимальное количество ходов для этой рамки: " << moves << endl;

    return moves;
}

int main() {
    int n, m;

    cout << "Лабораторная работа 6" << endl;
    cout << "Задание 4" << endl;
    cout << "Вариант 2 - Рамка" << endl;
    cout << endl;

    cout << "Введите количество строк N: ";
    cin >> n;

    cout << "Введите количество столбцов M: ";
    cin >> m;

    if (n <= 0 || m <= 0) {
        cout << "Ошибка: размеры доски должны быть положительными." << endl;
        return 0;
    }

    vector<vector<int>> board(n, vector<int>(m));

    cout << "Введите доску из 0 и 1:" << endl;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> board[i][j];

            if (board[i][j] != 0 && board[i][j] != 1) {
                cout << "Ошибка: элементы доски должны быть только 0 или 1." << endl;
                return 0;
            }
        }
    }

    cout << "\nИсходная доска:" << endl;
    printBoard(board);

    vector<vector<int>> target1 = createFrameTarget(n, m, 1);
    vector<vector<int>> target2 = createFrameTarget(n, m, 0);

    int answer1 = solveForTarget(board, target1, "Целевая рамка 1: края = 1, внутри = 0");
    int answer2 = solveForTarget(board, target2, "Целевая рамка 2: края = 0, внутри = 1");

    int answer = min(answer1, answer2);

    cout << "\nИтоговый результат:" << endl;

    if (answer == INF) {
        cout << "Получить рамку невозможно." << endl;
    } else {
        cout << "Минимальное количество ходов: " << answer << endl;

        if (answer == answer1) {
            cout << "Лучший вариант: края = 1, внутри = 0" << endl;
        } else {
            cout << "Лучший вариант: края = 0, внутри = 1" << endl;
        }
    }

    return 0;
}