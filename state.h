#ifndef STATE_H
#define STATE_H

#include <QPair>
#include <QString>
#include <QVector>

class State {
private:
    int n; // 棋盘行列数
    int left; // 剩余步数
    QVector<QVector<int>> board; // 棋盘状态
    QVector<QPair<int, int>> steps; // 剩余移动步骤
    QVector<QVector<bool>> toEliminate;
    int point = 0;
    int step = 0;

public:
    int getV(int row, int col);
    int applySteps();
    void readFromFile(QString fileName);
    int getN() { return n; }
    void eliminate();
    void swap(int row, int col);
    int getStepRow(int stepIndex);
    int getStepCol(int stepIndex);
    int getLeft() { return left; }
    int stepsNum() { return steps.size(); }
    int getPoint() { return point; }
    int getStep() { return step; }
    void incStep() { step++; }
    int countConnected(int row, int col, QVector<QVector<bool>>& visited);
    void clear();
};

#endif // STATE_H
