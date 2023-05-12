/*
** EPITECH PROJECT, 2023
** B-CCP-400-TLS-4-1-theplazza-mickael1.peireto
** File description:
** receiver
*/

#include "receiver.hpp"

void receiver::receiveThread()
{
    std::thread receiver_thread([&]() {
        while (true) {
            std::cout << "receiver thread" << std::endl;
        }
    });
}

receiver::receiver()
{
}

receiver::~receiver()
{
}