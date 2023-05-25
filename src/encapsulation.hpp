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
#include <unistd.h>
#include <cstdlib>

class MyMutex {
    public:
        void my_lock();
        void my_unlock();
        bool my_try_lock();
    protected:
    private:
        std::mutex mtx;
};

class MyThreads {
    public:
        void my_join();
        void my_detach();
    protected:
    private:
        std::thread thread;
};

class MyProcesses {
    public:
        pid_t my_fork();
};

class MyConditionVariable {
    public:
        void my_wait(std::unique_lock<std::mutex> &lock);
        void my_notify_one();
        void my_notify_all();
    protected:
    private:
        std::condition_variable cv;
        std::mutex mtx;
};

#endif /* !ENCAPSULATION_HPP_ */
