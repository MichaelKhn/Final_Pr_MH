#include <QThread>
#include <atomic>
#include <mutex>
#include <vector>
#include <thread>
#ifndef COLLATZ_H
#define COLLATZ_H


class Collatz : public QThread
{
    Q_OBJECT

public:
    Collatz(unsigned long long ValueToCalc, QObject *parent=nullptr);
    ~Collatz()=default;

signals:

    void Success(unsigned long long value, int steps, int durationMs);
    void Fail();

protected:

    void run() override;

private:
    std::atomic_int steps = 0;
    unsigned long long value = 0;
    unsigned long long FailedValue = 0;
    std:: mutex m;

    std::atomic<bool> fail = false;

    std::atomic<unsigned long long> counter = 0;
    size_t ValueToCalc = 0;

    void Collatz_calc();
};
#endif  //COLLATZ_H
