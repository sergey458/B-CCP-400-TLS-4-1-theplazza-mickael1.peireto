/*
** EPITECH PROJECT, 2023
** concurent
** File description:
** encapsulation
*/

#ifndef ENCAPSULATION_HPP_
#define ENCAPSULATION_HPP_

#include <mutex>
#include <condition_variable>
#include <thread>
#include <cstdlib>

class MyMutex {
    public:
        void lock();
        void unlock();
        bool try_lock();
    protected:
    private:
        std::mutex mtx;
};

class MyThreads {
    public:
        void join();
        void detach();
    protected:
    private:
        std::thread thread;
};

class MyProcesses {
    public:
        pid_t fork();
};

class MyConditionVariable {
    public:
        void wait(std::unique_lock<std::mutex> &lock);
        void notify_one();
        void notify_all();
    protected:
    private:
        std::condition_variable cv;
        std::mutex mtx;
};

#endif /* !ENCAPSULATION_HPP_ */
