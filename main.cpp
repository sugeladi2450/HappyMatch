#include <QApplication>
#include <QDebug>
#include "mainwindow.h"
#include "test.h"

static const char *TEST_INPUTS[] = {
    SOURCE_DIR "/input/input1.txt",
    SOURCE_DIR "/input/input2.txt",
    SOURCE_DIR "/input/input3.txt",
    SOURCE_DIR "/input/input4.txt",
    SOURCE_DIR "/input/input5.txt"
};

static const char *TEST_OUTPUTS[] = {
    SOURCE_DIR "/input/output1.txt",
    SOURCE_DIR "/input/output2.txt",
    SOURCE_DIR "/input/output3.txt",
    SOURCE_DIR "/input/output4.txt",
    SOURCE_DIR "/input/output5.txt"
};

static const int TEST_COUNT = sizeof(TEST_INPUTS) / sizeof(TEST_INPUTS[0]);

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);

    int passed = 0;
    for (int i = 0; i < TEST_COUNT; i++) {
        Test test;
        if (test.testFromFile(TEST_INPUTS[i], TEST_OUTPUTS[i]) == 0) {
            passed++;
        }
    }
    qDebug() << "=== Test results:" << passed << "/" << TEST_COUNT << "passed ===";

    MainWindow w;
    w.show();
    return a.exec();
}
