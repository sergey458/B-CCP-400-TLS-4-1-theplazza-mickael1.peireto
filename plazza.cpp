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
    receiver *rcv = new receiver();
    commander *cmd = new commander();

    //Thread for commander with getline
    std::thread cmd_thread = cmd->commandThread();
    //Thread for receiver with getline
    cmd_thread.join();


    return (0);
}
