/*
** EPITECH PROJECT, 2023
** B-CCP-400-TLS-4-1-theplazza-mickael1.peireto
** File description:
** receiver
*/

#include "receiver.hpp"
#include <semaphore.h>

std::thread receiver::receiveThread(sem_t &command_dispatcher)
{
    std::thread receiver_thread([&]() {
        while (true) {
            std::cout << "receiver thread" << std::endl;
            sem_wait(&command_dispatcher);
        }
    });
    return (receiver_thread);
}

receiver::~receiver()
{
}