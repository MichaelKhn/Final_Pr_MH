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
    Collatz(unsigned long long ValueToCalc, unsigned int threadCount, QObject *parent=nullptr);
    ~Collatz()=default;
    void cancel();

signals:

    void Success(unsigned long long value, int steps, int durationMs);
    void Fail();
    void Stop();

protected:

    void run() override;

private:
    alignas(64)std::atomic_int steps = 0;
    unsigned long long value = 0;
    unsigned long long FailedValue = 0;
    std:: mutex m;

    alignas(64)std::atomic<bool> fail = false;
    alignas(64)std::atomic<bool> canceled = false;

    alignas(64)std::atomic<unsigned long long> counter = 0;
    size_t ValueToCalc = 0;
    unsigned int threads = 1;

    void Collatz_calc();
};
#endif  //COLLATZ_H
