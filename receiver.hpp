/*
** EPITECH PROJECT, 2023
** concurent
** File description:
** receiver
*/

#ifndef RECEIVER_HPP_
#define RECEIVER_HPP_

#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <mutex>

class receiver {
    public:
        receiver();
        void receiveThread();
        ~receiver();
    protected:
    private:
};


#endif /* !RECEIVER_HPP_ */
