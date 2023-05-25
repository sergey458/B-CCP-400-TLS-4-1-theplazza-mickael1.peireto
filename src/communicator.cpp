/*
** EPITECH PROJECT, 2023
** B-CCP-400-TLS-4-1-theplazza-mickael1.peireto
** File description:
** communicator
*/

#include <cmath>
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
#include "communicator.hpp"

communicator::communicator(int id, int cooks)
{
    this->id_ = id;
    if (this->id_ > 9999) {
        std::cout << "Kitchen id is too big" << std::endl;
        exit(84); //We should throw an exception
    }
    sprintf(R_TO_K, "/RTOK%d", this->id_);
    sprintf(K_TO_R, "/KTOR%d", this->id_);

    mq_attr attr;
	attr.mq_flags = 0;
	attr.mq_maxmsg = 10;
	attr.mq_msgsize = 1024;
	attr.mq_curmsgs = 0;

    this->mq_R_TO_K = mq_open(this->R_TO_K, O_CREAT | O_WRONLY, 0644, &attr);
    this->mq_K_TO_R = mq_open(this->K_TO_R, O_RDONLY);
    this->is_open = true;
    this->free_cooks_ = cooks;
}

bool communicator::get_is_open()
{
    return this->is_open;
}

int communicator::get_free_cooks()
{
    if (this->free_cooks_ < 0) {
        this->free_cooks_ = 0;
    }
    return this->free_cooks_;
}

std::string communicator::receive()
{
    char buffer[1024 + 1];
    int returned;

    returned = mq_receive(mq_K_TO_R, buffer, 1024, NULL);
    if (returned != -1) {
        // std::cout << "{Communicator}[DEBUG] Kitchen n°" << id_ << " received: " << buffer << std::endl;
        this->R_message_ = buffer;
        if (this->R_message_ == "exit") {
            this->is_open = false;
        }
        return this->R_message_;
    } else {
        return "";
    }
}

int communicator::get_id()
{
    return this->id_;
}

void communicator::send(std::string message)
{
    // std::cout << "{Communicator}[DEBUG] Kitchen n°" << id_ << " sent: " << message << std::endl;
    if (message == "exit") {
        this->is_open = false;
    } else if (message != "status") {
        // std::cout << "Current free cooks: " << this->free_cooks_ << std::endl;
        this->free_cooks_--;
    }
    mq_send(mq_R_TO_K, message.c_str(), 1024, 0);
}
