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
#include "fakekitchen.hpp"

struct MyCommand {
    int nbr;
    std::string size;
    std::string type;
};


class commander {
    public:
        FakeKitchen *FakeKitchen_n;
        commander();
        std::thread commandThread(sem_t &command_dispatcher);
        bool isValid(std::string command);
        void create_kitchen();
        void get_status();
        void message_to_all(std::string message);
        void message_to_one(std::string message, int id);
        void receive_from_all();
        ~commander();
    protected:
    private:
        int current_kitchen_id = 0;
        std::thread commander_thread;
        std::vector<MyCommand> commands;
        std::vector<std::unique_ptr<communicator>> communicators;

};



#endif /* !COMMANDER_HPP_ */
