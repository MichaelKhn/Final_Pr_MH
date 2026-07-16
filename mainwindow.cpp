#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->spinBox->setRange(1, 1000000000);
}

MainWindow::~MainWindow() {
    if (m_worker) {
        m_worker->wait();
    }
    delete ui;
}

void MainWindow::on_startButton_clicked() {

    ui->startButton->setEnabled(false);
    ui->label->setText("Обчислення");

    unsigned long long valueToCalc = ui->spinBox->value();


    m_worker = new Collatz(valueToCalc, this);


    connect(m_worker, &Collatz::Success, this, &MainWindow::handleSuccess);
    connect(m_worker, &Collatz::Fail, this, &MainWindow::handleError);


    connect(m_worker, &Collatz::finished, m_worker, &QObject::deleteLater);


    m_worker->start();
}

void MainWindow::handleSuccess(unsigned long long value, int steps, int durationMs) {
    ui->label->setText(QString("Число: %1\nКроків: %2\nЧас: %3 мс")
                                 .arg(value)
                                 .arg(steps)
                                 .arg(durationMs));
    ui->startButton->setEnabled(true);
}

void MainWindow::handleError() {
    ui->label->setText("Помилка обчислень (Переповнення типу)!");
    ui->startButton->setEnabled(true);
}




