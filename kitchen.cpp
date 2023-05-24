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
        cook_t *cook = new cook_t;
        cook->pizza = 0;
        cooks_threads.push_back(cook);
    }
    for (int i = 0; i < cooks; i++) {
        cooks_threads[i]->thread = std::thread([&]() {
            while (true) { 
                // wait pizza to be cook // sem_wait(pizza);
            }
        });
    }
}
