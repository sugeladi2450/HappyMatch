#include <QDebug>
#include <QFile>
#include <QTextStream>

#include "test.h"
#include "state.h"

Test::Test() {}

int Test::testFromFile(QString inputFile, QString outputFile) {
    State state;

    QFile file(outputFile);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Failed to open:" << outputFile;
        return -1;
    }

    state.readFromFile(inputFile);
    int point = state.applySteps();

    QTextStream in(&file);
    int ansPoint, n;
    in >> ansPoint >> n;

    if (ansPoint != point) {
        qDebug() << "Point mismatch:" << inputFile << "expected" << ansPoint << "got" << point;
        file.close();
        return -1;
    }

    for (int i = n - 1; i >= 0; i--) {
        for (int j = 0; j < n; j++) {
            int v;
            in >> v;
            if (state.getV(i, j) != v) {
                qDebug() << "Board mismatch:" << inputFile << "at" << i << j;
                file.close();
                return -1;
            }
        }
    }
    return 0;
}
