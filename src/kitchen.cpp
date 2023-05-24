/*
** EPITECH PROJECT, 2023
** concurent
** File description:
** kitchen
*/

#include "kitchen.hpp"
#include <semaphore.h>

kitchen::kitchen(int id, int cook_time, int nb_cook, int refill_time): stock(id)
{
    this->id = id;
    this->cook_time = cook_time;
    this->nb_cook = nb_cook;
    this->refill_time = refill_time;

    debug = "debug";

    //Communication
    this->id = id;
    if (this->id > 9999) {
        std::cout << "Kitchen id is too big" << std::endl;
        exit(84);
    }
    sprintf(R_TO_K, "/RTOK%d", this->id);
    sprintf(K_TO_R, "/KTOR%d", this->id);
}

void kitchen::receive_message()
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
void kitchen::handle_message()
{
    std::cout << "Quoi" << std::endl;
    std::cout << this->debug << std::endl;
    std::string nbCooks = std::to_string(this->nb_cook);
    std::cout << "koubeh" << std::endl;
    int nbIngredients = 0;
    std::string strNbIngredients = "";

    if (stock.get_dough() == true)
        nbIngredients += 1;
    if (stock.get_tomato() == true)
        nbIngredients += 1;
    if (stock.get_gruyere() == true)
        nbIngredients += 1;
    if (stock.get_ham() == true)
        nbIngredients += 1;
    if (stock.get_mushrooms() == true)
        nbIngredients += 1;
    if (stock.get_steak() == true)
        nbIngredients += 1;
    if (stock.get_eggplant() == true)
        nbIngredients += 1;
    if (stock.get_goat_cheese() == true)
        nbIngredients += 1;
    if (stock.get_chief_love() == true)
        nbIngredients += 1;
    strNbIngredients = std::to_string(nbIngredients);

    if (this->R_message_ == "status")
        this->K_message_ += "Kitchen n°" + std::to_string(this->id) + ": [Number of Chiefs: " + nbCooks + ", " + "Stock: " + strNbIngredients + "/" + std::to_string(stock.get_maxStock()) + "]";
}

void kitchen::send_message()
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

void kitchen::run()
{
    // for (int i = 0; i < cooks; i++) {
    //     cook_t *cook = new cook_t;
    //     cook->pizza = 0;
    //     cooks_threads.push_back(cook);
    // }
    // for (int i = 0; i < cooks; i++) {
    //     cooks_threads[i]->thread = std::thread([&]() {
    //         while (true) { 
    //             // wait pizza to be cook // sem_wait(pizza);
    //         }
    //     });
    // }

    std::cout << "Kitchen " << id_ << " is running" << std::endl;
	std::thread receive_thread(&kitchen::receive_message, this);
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

kitchen_stock::kitchen_stock(int max_stock)
{
    this->max_stock = max_stock;

    this->refill();
}

void kitchen_stock::refill()
{
    this->mutex_stock.lock();
    this->stock_dough = this->max_stock;
    this->stock_tomato = this->max_stock;
    this->stock_gruyere = this->max_stock;
    this->stock_ham = this->max_stock;
    this->stock_mushrooms = this->max_stock;
    this->stock_steak = this->max_stock;
    this->stock_eggplant = this->max_stock;
    this->stock_goat_cheese = this->max_stock;
    this->stock_chief_love = this->max_stock;
    this->mutex_stock.unlock();
}

bool kitchen_stock::get_dough()
{
    this->mutex_stock.lock();
    if (this->stock_dough > 0) {
        this->stock_dough--;
        this->mutex_stock.unlock();
        return true;
    }
    this->mutex_stock.unlock();
    return false;
}

bool kitchen_stock::get_tomato()
{
    this->mutex_stock.lock();
    if (this->stock_tomato > 0) {
        this->stock_tomato--;
        this->mutex_stock.unlock();
        return true;
    }
    this->mutex_stock.unlock();
    return false;
}

bool kitchen_stock::get_gruyere()
{
    this->mutex_stock.lock();
    if (this->stock_gruyere > 0) {
        this->stock_gruyere--;
        this->mutex_stock.unlock();
        return true;
    }
    this->mutex_stock.unlock();
    return false;
}

bool kitchen_stock::get_ham()
{
    this->mutex_stock.lock();
    if (this->stock_ham > 0) {
        this->stock_ham--;
        this->mutex_stock.unlock();
        return true;
    }
    this->mutex_stock.unlock();
    return false;
}

bool kitchen_stock::get_mushrooms()
{
    this->mutex_stock.lock();
    if (this->stock_mushrooms > 0) {
        this->stock_mushrooms--;
        this->mutex_stock.unlock();
        return true;
    }
    this->mutex_stock.unlock();
    return false;
}

bool kitchen_stock::get_steak()
{
    this->mutex_stock.lock();
    if (this->stock_steak > 0) {
        this->stock_steak--;
        this->mutex_stock.unlock();
        return true;
    }
    this->mutex_stock.unlock();
    return false;
}

bool kitchen_stock::get_eggplant()
{
    this->mutex_stock.lock();
    if (this->stock_eggplant > 0) {
        this->stock_eggplant--;
        this->mutex_stock.unlock();
        return true;
    }
    this->mutex_stock.unlock();
    return false;
}

bool kitchen_stock::get_goat_cheese()
{
    this->mutex_stock.lock();
    if (this->stock_goat_cheese > 0) {
        this->stock_goat_cheese--;
        this->mutex_stock.unlock();
        return true;
    }
    this->mutex_stock.unlock();
    return false;
}

bool kitchen_stock::get_chief_love()
{
    this->mutex_stock.lock();
    if (this->stock_chief_love > 0) {
        this->stock_chief_love--;
        this->mutex_stock.unlock();
        return true;
    }
    this->mutex_stock.unlock();
    return false;
}

int kitchen_stock::get_maxStock(void)
{
    return this->max_stock;
}
