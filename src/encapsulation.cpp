/*
** EPITECH PROJECT, 2023
** concurent
** File description:
** encapsulation
*/

#include "encapsulation.hpp"

void MyConditionVariable::wait(std::unique_lock<std::mutex> &lock)
{
    cv.wait(lock);
}

void MyConditionVariable::notify_one()
{
    cv.notify_one();
}

void MyConditionVariable::notify_all()
{
    cv.notify_all();
}

void MyMutex::lock()
{
    mtx.lock();
}

void MyMutex::unlock()
{
    mtx.unlock();
}

bool MyMutex::try_lock()
{
    return mtx.try_lock();
}

void MyThreads::join()
{
    thread.join();
}

void MyThreads::detach()
{
    thread.detach();
}

pid_t MyProcesses::fork()
{
    return fork();
}