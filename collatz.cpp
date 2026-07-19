#include "collatz.h"
#include <chrono>
Collatz::Collatz(unsigned long long VtC, unsigned int threadCount, QObject *parent): QThread(parent)
    , steps(0)
    , value(0)
    , FailedValue(0)
    , fail(false)
    , counter(0)
    , ValueToCalc(VtC)
    , threads(threadCount)
{}

void Collatz::cancel()
{
    canceled.store(true);
    fail.store(true);
}
void Collatz::Collatz_calc()
{
    while (true)
    {
        if (fail.load(std::memory_order_relaxed))
        {
            return;
        }
        unsigned long long idx = counter.fetch_add(1, std::memory_order_relaxed);
        if (idx >= ValueToCalc)
        {
            return;
        }
        unsigned long long vv = idx + 1;
        int steps_counter = 0;
        bool overflowed = false;

        while (vv != 1)
        {
            if (vv & 1)
            {
                if (vv > (ULLONG_MAX - 1) / 3)
                {
                    overflowed = true;
                    break;
                }
                vv = (vv * 3 + 1);
                steps_counter++;
            }
            else
            {
                vv >>= 1;
                steps_counter++;
            }
        }
        if (overflowed)
        {
            bool expected = false;
            if (fail.compare_exchange_strong(expected, true, std::memory_order_relaxed))
            {
                std::lock_guard<std::mutex> lock(m);
                FailedValue = idx + 1;
            }
            return;
        }
        int current_steps = steps.load(std::memory_order_relaxed);

        while (steps_counter > current_steps)
        {
            if (steps.compare_exchange_weak(current_steps, steps_counter, std::memory_order_relaxed))
            {
                std::lock_guard<std::mutex> lock(m);
                value = idx + 1;
                break;
            }
        }
    }

}

void Collatz::run()
{
    auto StartTime = std::chrono::system_clock::now();


    std::vector<std::thread*> TrArr;
    for (size_t i = 0; i < threads; ++i)
    {
        TrArr.push_back(new std::thread(&Collatz::Collatz_calc, this));
    }

    for (size_t i = 0; i < TrArr.size(); ++i)
    {
        TrArr[i]->join();
    }

    auto EndTime = std::chrono::system_clock::now();

    for (size_t i = 0; i < TrArr.size(); ++i)
    {
        delete TrArr[i];
    }


    int duration =std::chrono::duration_cast<::std::chrono::milliseconds>(EndTime - StartTime).count();
    if (canceled.load())
    {
        emit Stop();
    }
    if(fail.load())
    {
        emit Fail();
    }
    else
    {
        emit Success(value, steps.load(), duration);
    }
}