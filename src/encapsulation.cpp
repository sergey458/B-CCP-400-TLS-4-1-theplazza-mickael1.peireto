/*
** EPITECH PROJECT, 2023
** concurent
** File description:
** encapsulation
*/

#include "encapsulation.hpp"

void MyConditionVariable::my_wait(std::unique_lock<std::mutex> &lock)
{
    cv.wait(lock);
}

void MyConditionVariable::my_notify_one()
{
    cv.notify_one();
}

void MyConditionVariable::my_notify_all()
{
    cv.notify_all();
}

void MyMutex::my_lock()
{
    mtx.lock();
}

void MyMutex::my_unlock()
{
    mtx.unlock();
}

bool MyMutex::my_try_lock()
{
    return mtx.try_lock();
}

void MyThreads::my_join()
{
    thread.join();
}

void MyThreads::my_detach()
{
    thread.detach();
}

pid_t MyProcesses::my_fork()
{
    return fork();
}