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
#include "kitchen.hpp"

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

int help(int ac, char **av)
{
    if (ac != 2)
        return 84;
    std::string arg2 = av[1]; 
    if (arg2 != "-h")
        return 84;
    std::cout << "USAGE" << std::endl;
    std::cout << "\t./plazza multiplier nbCooks milliSeconds" << std::endl;
    std::cout << std::endl;
    std::cout << "DESCRIPTION" << std::endl;
    std::cout << "\tmultiplier\tfor the cooking time of the pizzas" << std::endl;
    std::cout << "\tnbCooks\t\tnumber of cooks per kitchen" << std::endl;
    std::cout << "\tmilliSeconds\ttime needed to refill kitchen's stock of ingredients" << std::endl;
    std::cout << std::endl;
    std::cout << "COMMANDS" << std::endl;
    std::cout << "\tS := TYPE SIZE NUMBER [; TYPE SIZE NUMBER ]" << std::endl;
    std::cout << "\tTYPE := [a..zA..Z ]+" << std::endl;
    std::cout << "\tSIZE := S|M|L|XL|XXL" << std::endl;
    std::cout << "\tNUMBER := x[1..9][0..9]" << std::endl;
    std::cout << "\tstatus\tstatus of kitchen's cooks and stocks" << std::endl;
    std::cout << "\texit\texit program" << std::endl;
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
    if (help(ac, av) == 0)
        return 0;
    if (checkargs(ac, av) == 84)
        return (84);
    int cooks = atoi(av[1]);
    int time = atoi(av[2]);
    int stock = atoi(av[3]);

    commander *cmd = new commander(cooks, time, stock);
    // receiver *rcv = new receiver(cmd, cooks, stock);

    sem_t command_dispatcher;
    sem_init(&command_dispatcher, 0, 0);

    std::thread cmd_thread = cmd->commandThread(command_dispatcher);
    // std::thread rcv_thread = rcv->receiveThread(command_dispatcher);

    //kitchen_stock kitchenStock(stock);
    //std::thread myThread([&]() {
    //    kitchenStock.refill();
    //});

    // rcv_thread.join();
    cmd_thread.join();
    sem_destroy(&command_dispatcher);

    delete(cmd);
    // delete(rcv);
    return (0);
}
