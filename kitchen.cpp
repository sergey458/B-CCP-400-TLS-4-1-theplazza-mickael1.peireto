/*
** EPITECH PROJECT, 2023
** concurent
** File description:
** kitchen
*/

#include "kitchen.hpp"
#include <semaphore.h>

kitchen::kitchen(int id, int cooks, int stock): id(id), cooks(cooks), stock(stock)
{
    for (int i = 0; i < cooks; i++) {
        cooks_threads.push_back(std::thread([&]() {
            while (true) {
            }
        }));
    }
}
