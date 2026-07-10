#include <QDebug>
#include <QFile>
#include "state.h"

int State::getV(int row, int col) {
    if (row < 0 || col < 0 || row >= n || col >= n) {
        return -1;
    }
    return board[row][col];
}

int State::applySteps() {
    for (int i = 0; i < steps.size(); i++) {
        swap(getStepRow(i), getStepCol(i));
    }
    return point;
}

void State::readFromFile(QString fileName) {
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Failed to open file";
        return;
    }
    QTextStream in(&file);
    QString firstLine = in.readLine();
    QStringList headerParts = firstLine.split(' ');
    if (headerParts.size() == 2) {
        n = headerParts[0].toInt();
        left = headerParts[1].toInt();
    }

    board.resize(n);
    for (int i = 0; i < n; i++) {
        board[i].resize(n);
    }

    for (int i = n - 1; i >= 0; i--) {
        QString boardLine = in.readLine();
        QStringList values = boardLine.split(" ");
        for (int j = 0; j < n; j++) {
            board[i][j] = values[j].toInt();
        }
    }

    steps.resize(left);
    for (int i = 0; i < left; i++) {
        QString stepLine = in.readLine();
        QStringList coords = stepLine.split(" ");
        steps[i].first = coords[0].toInt();
        steps[i].second = coords[1].toInt();
    }
}

void State::eliminate() {
    toEliminate.assign(n, QVector<bool>(n, false));

    // 检测横向三消
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n - 2; j++) {
            if (board[i][j] != 0 && board[i][j] == board[i][j + 1] && board[i][j + 1] == board[i][j + 2]) {
                toEliminate[i][j] = true;
                toEliminate[i][j + 1] = true;
                toEliminate[i][j + 2] = true;
            }
        }
    }

    // 检测纵向三消
    for (int i = 0; i < n - 2; i++) {
        for (int j = 0; j < n; j++) {
            if (board[i][j] != 0 && board[i][j] == board[i + 1][j] && board[i + 1][j] == board[i + 2][j]) {
                toEliminate[i][j] = true;
                toEliminate[i + 1][j] = true;
                toEliminate[i + 2][j] = true;
            }
        }
    }

    // 计分：对每个连通分量计分
    QVector<QVector<bool>> visited(n, QVector<bool>(n, false));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (toEliminate[i][j] && !visited[i][j]) {
                point += 3 + (countConnected(i, j, visited) - 3) * 2;
            }
        }
    }

    // 执行消除
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (toEliminate[i][j]) {
                board[i][j] = 0;
            }
        }
    }
}

void State::swap(int row, int col) {
    if (col < n - 1) {
        int temp = board[row][col];
        board[row][col] = board[row][col + 1];
        board[row][col + 1] = temp;
    }
    eliminate();

    bool settled = false;
    while (!settled) {
        settled = true;
        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) {
                if (r < n - 1 && board[r][c] == 0 && board[r + 1][c] != 0) {
                    board[r][c] = board[r + 1][c];
                    board[r + 1][c] = 0;
                    settled = false;
                }
            }
        }
        if (!settled) {
            eliminate();
        }
    }
}

int State::getStepRow(int stepIndex) {
    return steps[stepIndex].first;
}

int State::getStepCol(int stepIndex) {
    return steps[stepIndex].second;
}

int State::countConnected(int row, int col, QVector<QVector<bool>>& visited) {
    if (row < 0 || col < 0 || row >= n || col >= n) {
        return 0;
    }
    if (board[row][col] == 0 || visited[row][col]) {
        return 0;
    }

    visited[row][col] = true;
    int count = toEliminate[row][col] ? 1 : 0;

    // 四方向DFS搜索相同值的连通块
    if (row + 1 < n && board[row + 1][col] == board[row][col]) {
        count += countConnected(row + 1, col, visited);
    }
    if (col + 1 < n && board[row][col + 1] == board[row][col]) {
        count += countConnected(row, col + 1, visited);
    }
    if (row - 1 >= 0 && board[row - 1][col] == board[row][col]) {
        count += countConnected(row - 1, col, visited);
    }
    if (col - 1 >= 0 && board[row][col - 1] == board[row][col]) {
        count += countConnected(row, col - 1, visited);
    }
    return count;
}

void State::clear() {
    n = 0;
    left = 0;
    point = 0;
    step = 0;
    steps.clear();
    board.clear();
}
