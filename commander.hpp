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
#include <thread>

class commander {
    public:
        commander();
        std::string getCommand();
        bool isValid(std::string command);
        ~commander();
    protected:
    private:
        std::string command;
        //std::map<std::string, int, int> mymap;
};

#endif /* !COMMANDER_HPP_ */
