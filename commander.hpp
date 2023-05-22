/*
** EPITECH PROJECT, 2023
** concurent
** File description:
** commander
*/

#ifndef COMMANDER_HPP_
#define COMMANDER_HPP_

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <thread>
#include <mutex>
#include <semaphore.h>
#include "communicator.hpp"

struct MyCommand {
    int nbr;
    std::string size;
    std::string type;
};


class commander {
    public:
        commander();
        std::thread commandThread(sem_t &command_dispatcher);
        bool isValid(std::string command);
        void create_kitchen();
        ~commander();
    protected:
    private:
        int current_kitchen_id = 0;
        std::vector<MyCommand> commands;
        std::vector<communicator> communicators;
};



#endif /* !COMMANDER_HPP_ */
