/*
** EPITECH PROJECT, 2023
** concurent
** File description:
** receiver
*/

#ifndef RECEIVER_HPP_
#define RECEIVER_HPP_

#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <mutex>
#include <semaphore.h>
#include "commander.hpp"

class receiver {
    public:
        receiver(commander *cmd, int cooks, int stock): cmd(cmd), cooks(cooks), stock(stock) {};
        std::thread receiveThread(sem_t &command_dispatcher);
        ~receiver();
    protected:
    private:
        int cooks;
        int  stock;
        commander *cmd;
    private:
};


#endif /* !RECEIVER_HPP_ */
