/*
** EPITECH PROJECT, 2023
** B-CCP-400-TLS-4-1-theplazza-mickael1.peireto
** File description:
** communicator
*/

#ifndef COMMUNICATOR_HPP_
#define COMMUNICATOR_HPP_

#include <mqueue.h>
#include <string.h>
#include <iostream>
#include <sys/types.h>
#include <unistd.h>
#include <errno.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <mqueue.h>
#include <string.h>
#include <iostream>

class communicator {
    public:
        communicator(int id, int cooks);
        ~communicator() = default;
        void send(std::string message);
        std::string receive();
        int get_id();
        bool get_is_open();
        int get_free_cooks();
    protected:
    private:
        mqd_t mq_R_TO_K;
        mqd_t mq_K_TO_R;

        bool is_open;

        //Kitchen id
        int id_;

        int free_cooks_;

        //Message received from the linked kitchen
        std::string R_message_;
        //Message to send to the linked kitchen
        std::string K_message_;

        //R_TO_K = receiver to kitchen
        char R_TO_K[9];
        //K_TO_R = kitchen to receiver
        char K_TO_R[9];
};

#endif /* !COMMUNICATOR_HPP_ */
