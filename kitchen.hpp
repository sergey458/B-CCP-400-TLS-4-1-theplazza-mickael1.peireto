/*
** EPITECH PROJECT, 2023
** concurent
** File description:
** kitchen
*/

#ifndef KITCHEN_HPP_
#define KITCHEN_HPP_

#include <iostream>
#include <string>
#include <vector>
#include <thread>

class kitchen {
    public:
        kitchen(int id, int cooks, int stock);
        ~kitchen();
    protected:
    private:
        int id;
        int cooks;
        int stock;
        std::vector<std::thread> cooks_threads;
};

#endif /* !KITCHEN_HPP_ */
