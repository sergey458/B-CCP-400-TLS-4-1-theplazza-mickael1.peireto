/*
** EPITECH PROJECT, 2023
** concurent
** File description:
** plazza
*/

#include <iostream>
#include "receiver.hpp"
#include "commander.hpp"

int checkargs(int ac, char **av)
{
    if (ac != 4)
        return (84);
    if (atof(av[1]) < 0)
        return (84);
    if (atoi(av[2]) < 0 || atoi(av[2]) < 0)
        return (84);
    return 0;
}

int main(int ac, char **av)
{
    if (checkargs(ac, av) == 84)
        return (84);
    receiver receiver;
    commander commander;
    std::thread commander_thread([&]() {
        while (true) {
            commander.getCommand();
        }
    });
    std::thread receiver_thread([&]() {
        while (true) {
        }
    });
    return (0);
}
