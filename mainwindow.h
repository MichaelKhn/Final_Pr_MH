#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QMainWindow>
#include "collatz.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_startButton_clicked();
    void on_stopButton_clicked();
    void on_threadSlider_valueChange(int value);

    void handleSuccess(unsigned long long value, int steps, int durationMs);
    void handleError();
    void handleStoped();

private:
    Ui::MainWindow *ui;
    Collatz *m_worker = nullptr;
    unsigned int maxThreads = 1;
};
#endif // MAINWINDOW_H
