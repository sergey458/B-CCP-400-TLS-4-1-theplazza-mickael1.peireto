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
#include "kitchen.hpp"

struct MyCommand {
    int nbr;
    std::string size;
    std::string type;
};


class commander {
    public:
        commander(int, int , int);
        std::thread commandThread(sem_t &command_dispatcher);
        bool isValid(std::string command);
            //Create a new kitchen
        void create_kitchen(int, int, int);
            //Get the status of each kitchen
        void get_status();
            //Send the message to each kitchen
        void message_to_all(std::string message);
            //Send the message to one kitchen (specified by id)
        void message_to_one(std::string message, int id);
            //Fetch the message from each kitchen and display it (for debug)
        void receive_from_all();
        int open_kitchen();
        int get_free_cook();
        std::vector<std::string> split_command(std::string command);
        std::vector<std::string> split_commands(void);
        void handle_command(std::vector<std::string> commands);
        void send_to_free_cook(std::string command);

        ~commander();
    protected:
    private:
        int current_kitchen_id = 0;
        std::thread commander_thread;
        std::vector<MyCommand> commands;
        std::vector<std::unique_ptr<communicator>> communicators;

        int cook_time;
        int nb_cook;
        int refill_time;
};



#endif /* !COMMANDER_HPP_ */
