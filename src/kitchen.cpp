/*
** EPITECH PROJECT, 2023
** concurent
** File description:
** kitchen
*/

#include "kitchen.hpp"
#include "encapsulation.hpp"
#include "cook.hpp"
#include "pizza.hpp"
#include <cstdlib>
#include <semaphore.h>
#include <thread>

#include <bits/stdc++.h>

kitchen::kitchen(int id, int cook_time, int nb_cook, int refill_time): stock(id)
{
    this->id = id;
    this->cook_time = cook_time;
    this->nb_cook = nb_cook;
    this->refill_time = refill_time;
    this->working_cooks = 0;

    debug = "debug";

    //Communication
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

	// std::cout << "Listening to " <<this->R_TO_K << std::endl;
	mq = mq_open(this->R_TO_K,O_RDONLY);
	if (mq == -1) {
		std::cout << "[ERROR] Kitchen " << this->id << " mq_open failed" << std::endl;
        return;
	}
	// std::cout << "Kitchen " << id_ << " is listening" << std::endl;
	while (1) {
		returned = mq_receive(mq, buffer, 1024, NULL);
		if (returned != -1) {
            // std::cout << "{Kitchen}[DEBUG] Kitchen n°" << this->id << " received: " << buffer << std::endl;
            this->R_message_ = buffer;
            this->handle_message();
		} else { //If an error occured or if the message is empty break the loop
			std::cout << "[ERROR] Kitchen " << this->id << " mq_receive failed" << std::endl;
		}
	}
	mq_close(mq);
	mq_unlink(this->R_TO_K);
}

void kitchen::create_cook()
{
    Cook cook(this->stock, this->pizza_v, this->mutex_kitchen, this->working_cooks);
    std::thread thread(&Cook::run, &cook);
    this->mutex_kitchen.my_lock();
    this->working_cooks++;
    this->mutex_kitchen.my_unlock();
}

void kitchen::send_status()
{
    std::string strNbIngredients = stock.get_stock();
    this->K_message_ = strNbIngredients;
    this->send_message();
}

void kitchen::handle_message()
{
    // std::cout << this->debug << std::endl;
    // std::string nbCooks = std::to_string(this->nb_cook);

    
    if (this->R_message_ == "status") {
        this->send_status();
    }
    else if (this->R_message_ == "close") {
        this->has_to_close = true;
        exit(0);
    }
    else {
        add_pizza_to_order_to_pizza_v(this->R_message_);
        // if (this->working_cooks < this->nb_cook) {
        //     this->create_cook();
        // }
    }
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
		std::cout << "[ERROR] Kitchen " << this->id << " mq_open failed" << std::endl;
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

	std::thread receive_thread(&kitchen::receive_message, this);
	while (this->has_to_close == false) {
		if (this->K_message_ != "") {
			this->send_message();
		} if (this->R_message_ == "exit") {
			this->has_to_close = true;
		} if (this->R_message_ == "") {
			continue;
		} else {
            ;
			// std::cout << "Kitchen " << id_ << " received: " << this->R_message_ << std::endl;
			// K_message_ = "Hello we received your message";
			// this->send_message();
		}
	}
}

kitchen_stock::kitchen_stock(int max_stock)
{
    this->max_stock = max_stock;

    this->refill();
}

std::string kitchen_stock::get_stock()
{
    std::string strNbIngredients = "Dough: " + std::to_string(this->stock_dough) + ", Tomato: " + std::to_string(this->stock_tomato) + ", Gruyere: " + std::to_string(this->stock_gruyere) + ", Ham: " + std::to_string(this->stock_ham) + ", Mushrooms: " + std::to_string(this->stock_mushrooms) + ", Steak: " + std::to_string(this->stock_steak) + ", Eggplant: " + std::to_string(this->stock_eggplant) + ", Goat cheese: " + std::to_string(this->stock_goat_cheese) + ", Chief love: " + std::to_string(this->stock_chief_love);
    return strNbIngredients;
}

void kitchen_stock::refill()
{
    this->mutex_stock.my_lock();
    this->stock_dough = this->max_stock;
    this->stock_tomato = this->max_stock;
    this->stock_gruyere = this->max_stock;
    this->stock_ham = this->max_stock;
    this->stock_mushrooms = this->max_stock;
    this->stock_steak = this->max_stock;
    this->stock_eggplant = this->max_stock;
    this->stock_goat_cheese = this->max_stock;
    this->stock_chief_love = this->max_stock;
    this->mutex_stock.my_unlock();
}

bool kitchen_stock::get_dough()
{
    this->mutex_stock.my_lock();
    if (this->stock_dough > 0) {
        this->stock_dough--;
        this->mutex_stock.my_unlock();
        return true;
    }
    this->mutex_stock.my_unlock();
    return false;
}

bool kitchen_stock::get_tomato()
{
    this->mutex_stock.my_lock();
    if (this->stock_tomato > 0) {
        this->stock_tomato--;
        this->mutex_stock.my_unlock();
        return true;
    }
    this->mutex_stock.my_unlock();
    return false;
}

bool kitchen_stock::get_gruyere()
{
    this->mutex_stock.my_lock();
    if (this->stock_gruyere > 0) {
        this->stock_gruyere--;
        this->mutex_stock.my_unlock();
        return true;
    }
    this->mutex_stock.my_unlock();
    return false;
}

bool kitchen_stock::get_ham()
{
    this->mutex_stock.my_lock();
    if (this->stock_ham > 0) {
        this->stock_ham--;
        this->mutex_stock.my_unlock();
        return true;
    }
    this->mutex_stock.my_unlock();
    return false;
}

bool kitchen_stock::get_mushrooms()
{
    this->mutex_stock.my_lock();
    if (this->stock_mushrooms > 0) {
        this->stock_mushrooms--;
        this->mutex_stock.my_unlock();
        return true;
    }
    this->mutex_stock.my_unlock();
    return false;
}

bool kitchen_stock::get_steak()
{
    this->mutex_stock.my_lock();
    if (this->stock_steak > 0) {
        this->stock_steak--;
        this->mutex_stock.my_unlock();
        return true;
    }
    this->mutex_stock.my_unlock();
    return false;
}

bool kitchen_stock::get_eggplant()
{
    this->mutex_stock.my_lock();
    if (this->stock_eggplant > 0) {
        this->stock_eggplant--;
        this->mutex_stock.my_unlock();
        return true;
    }
    this->mutex_stock.my_unlock();
    return false;
}

bool kitchen_stock::get_goat_cheese()
{
    this->mutex_stock.my_lock();
    if (this->stock_goat_cheese > 0) {
        this->stock_goat_cheese--;
        this->mutex_stock.my_unlock();
        return true;
    }
    this->mutex_stock.my_unlock();
    return false;
}

bool kitchen_stock::get_chief_love()
{
    this->mutex_stock.my_lock();
    if (this->stock_chief_love > 0) {
        this->stock_chief_love--;
        this->mutex_stock.my_unlock();
        return true;
    }
    this->mutex_stock.my_unlock();
    return false;
}

int kitchen_stock::get_maxStock(void)
{
    return this->max_stock;
}

void kitchen::add_pizza_to_order_to_pizza_v(std::string strPizzaT)
{
    std::stringstream stst(strPizzaT);  
    std::string word = "";
    std::string strTPizza = "";
    std::string strSPizza = "";
    int i = 0;
    int iTPizza = 0;
    int iSPizza = 0;

    while (stst >> word) {
        if (i == 0)
            strTPizza = word;
        if (i == 1)
            strSPizza = word;
        i += 1;
    }

    PizzaType pizzaT;
    PizzaSize pizzaS;
    Pizza_Status pizzaSt = NOT_COOKED;

    if (strTPizza == "regina")
        PizzaType pizzaT = Regina;
    if (strTPizza == "margarita")
        PizzaType pizzaT = Margarita;
    if (strTPizza == "americana")
        PizzaType pizzaT = Americana;
    if (strTPizza == "fantasia")
        PizzaType pizzaT = Fantasia;

    if (strSPizza == "S")
        PizzaSize pizzaS = S;
    if (strSPizza == "M")
        PizzaSize pizzaS = M;
    if (strSPizza == "L")
        PizzaSize pizzaS = L;
    if (strSPizza == "XL")
        PizzaSize pizzaS = XL;
    if (strSPizza == "XXL")
        PizzaSize pizzaS = XXL;

    this->pizza_v.emplace_back(Pizza(pizzaT, pizzaS, cook_time), pizzaSt);
}
