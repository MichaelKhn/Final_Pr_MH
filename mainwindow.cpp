#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->spinBox->setRange(1, 1000000000);

    maxThreads = std::thread::hardware_concurrency();
    if(maxThreads ==0)
    {
        maxThreads =1;
    }

    ui->threadSlider->setRange(1, maxThreads);
    ui->threadSlider->setValue(maxThreads);

    ui->threadLabel->setText(QString("Потоків: %1").arg(maxThreads));
    connect(ui->threadSlider, &QSlider::valueChanged, this, &MainWindow::on_threadSlider_valueChange);
}

MainWindow::~MainWindow() {
    if (m_worker) {
        m_worker->wait();
    }
    delete ui;
}

void MainWindow::on_threadSlider_valueChange(int value)
{
    ui->threadLabel->setText(QString("Потоків: %1").arg(value));
}

void MainWindow::on_startButton_clicked() {

    ui->startButton->setEnabled(false);
    ui->stopButton->setEnabled(true);
    ui->threadSlider->setEnabled(false);
    ui->label->setText("Обчислення");

    unsigned long long valueToCalc = ui->spinBox->value();
    unsigned int threadsUse = ui->threadSlider->value();


    m_worker = new Collatz(valueToCalc, threadsUse, this);


    connect(m_worker, &Collatz::Success, this, &MainWindow::handleSuccess);
    connect(m_worker, &Collatz::Fail, this, &MainWindow::handleError);
    connect(m_worker, &Collatz::Stop, this, &MainWindow::handleStoped);


    connect(m_worker, &Collatz::finished, m_worker, &QObject::deleteLater);


    m_worker->start();
}

void MainWindow::on_stopButton_clicked() {
    if (m_worker && m_worker->isRunning()) {
        ui->label->setText("Зупиняємо потоки...");
        ui->stopButton->setEnabled(false); // Запобігаємо повторному кліку стопу
        m_worker->cancel(); // Посилаємо сигнал атомікам зупинитися
    }
}

void MainWindow::handleSuccess(unsigned long long value, int steps, int durationMs) {
    ui->label->setText(QString("Число: %1\nКроків: %2\nЧас: %3 мс").arg(value).arg(steps).arg(durationMs));

    // Повертаємо інтерфейс у стартовий стан
    ui->startButton->setEnabled(true);
    ui->stopButton->setEnabled(false);
    ui->threadSlider->setEnabled(true);
}

void MainWindow::handleError() {
    ui->label->setText("Помилка обчислень (Переповнення типу)!");

    ui->startButton->setEnabled(true);
    ui->stopButton->setEnabled(false);
    ui->threadSlider->setEnabled(true);
}

void MainWindow::handleStoped() {
    ui->label->setText("Розрахунок скасовано користувачем.");

    ui->startButton->setEnabled(true);
    ui->stopButton->setEnabled(false);
    ui->threadSlider->setEnabled(true);
}




