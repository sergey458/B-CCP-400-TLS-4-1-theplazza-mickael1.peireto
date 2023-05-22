/*
** EPITECH PROJECT, 2023
** B-CCP-400-TLS-4-1-theplazza-mickael1.peireto
** File description:
** communicator
*/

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

communicator::communicator(int id)
{
    id_ = id;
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

    mq_R_TO_K = mq_open(this->R_TO_K, O_CREAT | O_RDONLY, 0644, &attr);
    mq_K_TO_R = mq_open(this->K_TO_R, O_RDONLY);
}

communicator::~communicator()
{
    mq_unlink(this->R_TO_K);
    mq_unlink(this->K_TO_R);
}

std::string communicator::receive()
{
    char buffer[1024 + 1];
    int returned;

    returned = mq_receive(mq_K_TO_R, buffer, 1025, NULL);
    if (returned != -1) {
        std::cout << "[DEBUG] Kitchen n°" << id_ << " received: " << buffer << std::endl;
        this->R_message_ = buffer;
        return this->R_message_;
    } else {
        return "";
    }
}

void communicator::send(std::string message)
{
    mq_send(mq_R_TO_K, message.c_str(), 1024, 0);
}
