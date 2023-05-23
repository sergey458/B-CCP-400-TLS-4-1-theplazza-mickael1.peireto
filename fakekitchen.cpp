/*
** EPITECH PROJECT, 2023
** B-CCP-400-TLS-4-1-theplazza-mickael1.peireto
** File description:
** fakekitchen
*/
#include <mqueue.h>
#include <string.h>
#include <iostream>

#include "fakekitchen.hpp"
#include <sys/types.h>
#include <unistd.h>
#include <errno.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <thread>

FakeKitchen::FakeKitchen(int id)
{
    id_ = id;
    if (this->id_ > 9999) {
        std::cout << "Kitchen id is too big" << std::endl;
        exit(84); //We should throw an exception
    }
    sprintf(R_TO_K, "/RTOK%d", this->id_);
    sprintf(K_TO_R, "/KTOR%d", this->id_);
}

FakeKitchen::~FakeKitchen()
{
}

void FakeKitchen::receive_message()
{
	mqd_t mq;
	char buffer[1024 + 1];
	int returned;

	std::cout << "Listening to " <<this->R_TO_K << std::endl;
	mq = mq_open(this->R_TO_K,O_RDONLY);
	if (mq == -1) {
		std::cout << "Kitchen " << id_ << " mq_open failed" << std::endl;
        return;
	}
	std::cout << "Kitchen " << id_ << " is listening" << std::endl;
	while (1) {
		std::cout << "Cringe" << std::endl;
		returned = mq_receive(mq, buffer, 1024, NULL);
		std::cout << "Omegalul" << std::endl;
		if (returned != -1) {
            std::cout << "[DEBUG] Kitchen n°" << id_ << " received: " << buffer << std::endl;
            this->R_message_ = buffer;
            this->handle_message();
		} else { //If an error occured or if the message is empty break the loop
			std::cout << "Kitchen " << id_ << " mq_receive failed" << std::endl;
		}
	}
	mq_close(mq);
	mq_unlink(this->R_TO_K);
}

//Example of message handling
//TODO: Modify this after merging branch
void FakeKitchen::handle_message()
{
    if (this->R_message_ == "Hello") {
        this->K_message_ = "Hello";
    } else if (this->R_message_ == "Bye") {
        this->K_message_ = "Bye";
    } else {
        this->K_message_ = "Unknown message";
    }
}

void FakeKitchen::send_message()
{
	mqd_t mq;
	char buffer[1024 + 1];

	mq_attr attr;
	attr.mq_flags = 0;
	attr.mq_maxmsg = 10;
	attr.mq_msgsize = 1024;
	attr.mq_curmsgs = 0;

	mq = mq_open(K_TO_R, O_CREAT | O_WRONLY, 0644, &attr);
	if (mq == -1) {
		std::cout << "Kitchen " << id_ << " mq_open failed" << std::endl;
        return;
	}
	while (1) {
		mq_send(mq, this->K_message_.c_str(), 1024, 0);
	}
	mq_close(mq);
	mq_unlink(K_TO_R);
}

void FakeKitchen::run()
{
    std::cout << "Kitchen " << id_ << " is running" << std::endl;
	std::thread receive_thread(&FakeKitchen::receive_message, this);
	while (this->has_to_close == false) {
		if (this->K_message_ != "") {
			this->send_message();
		} if (this->R_message_ == "exit") {
			this->has_to_close = true;
		} if (this->R_message_ == "") {
			continue;
		} else {
			std::cout << "Kitchen " << id_ << " received: " << this->R_message_ << std::endl;
			K_message_ = "Hello we received your message";
			this->send_message();
		}
	}
}
