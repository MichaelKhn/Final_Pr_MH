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
    void handleSuccess(unsigned long long value, int steps, int durationMs);
    void handleError();

private:
    Ui::MainWindow *ui;
    Collatz *m_worker = nullptr;
};
#endif // MAINWINDOW_H
