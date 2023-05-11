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

struct MyCommand {
    int nbr;
    std::string size;
    std::string type;
};

class commander {
    public:
        commander();
        std::string getCommand();
        bool isValid(std::string command);
        ~commander();
    protected:
    private:
        std::vector<MyCommand> commands;
        std::vector<std::pair<int, int>, std::string> vector;
        std::string command;
        //std::map<std::string, int, int> mymap;
};

#endif /* !COMMANDER_HPP_ */
