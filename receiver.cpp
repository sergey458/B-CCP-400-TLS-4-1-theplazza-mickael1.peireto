/*
** EPITECH PROJECT, 2023
** B-CCP-400-TLS-4-1-theplazza-mickael1.peireto
** File description:
** receiver
*/

#include "receiver.hpp"
#include "fakekitchen.hpp"
#include <csignal>
#include <cstdlib>
#include <sched.h>
#include <semaphore.h>
#include <unistd.h>

std::thread receiver::receiveThread(sem_t &command_dispatcher)
{
    std::thread receiver_thread([&]() {
        pid_t pid;
        while (true) {
            std::cout << "receiver thread" << std::endl;
            sem_wait(&command_dispatcher);
            pid = fork();
            if (pid == 0) {
                std::cout << "i am the child" << std::endl;
                FakeKitchen fk(this->current_id); //Create the kitchen
                fk.run(); //Run the kitchen
                kill(getpid(), SIGKILL); //The child process kill itself ? 
            } else {
                std::cout << "i am the parent" << std::endl;}

        }
    });
    return (receiver_thread);
}

receiver::~receiver()
{
}
