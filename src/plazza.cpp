/*
** EPITECH PROJECT, 2023
** concurent
** File description:
** plazza
*/

#include <iostream>
#include "receiver.hpp"
#include <semaphore.h>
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
    // cmd->create_kitchen();
    // bool stop = false;
    // std::string command = "Hello";
    // while (stop == false) {
    //     std::cout << "Enter a command: ";
    //     std::getline(std::cin, command);
    //     if (command == "exit") {
    //         stop = true;
    //     } else {
    //         cmd->message_to_all(command);
    //         cmd->receive_from_all();
    //     }
    // }
    if (checkargs(ac, av) == 84)
        return (84);
    int cooks = atoi(av[1]);
    int time = atoi(av[0]);
    int stock = atoi(av[2]);

    commander *cmd = new commander(cooks, time, stock);
    // receiver *rcv = new receiver(cmd, cooks, stock);

    sem_t command_dispatcher;
    sem_init(&command_dispatcher, 0, 0);

    std::thread cmd_thread = cmd->commandThread(command_dispatcher);
    // std::thread rcv_thread = rcv->receiveThread(command_dispatcher);

    // rcv_thread.join();
    cmd_thread.join();
    sem_destroy(&command_dispatcher);

    delete(cmd);
    // delete(rcv);
    return (0);
}
