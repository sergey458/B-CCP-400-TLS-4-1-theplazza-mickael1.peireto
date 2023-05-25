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
#include <sys/types.h>
#include <unistd.h>
#include <errno.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <mqueue.h>
#include <mutex>
#include "encapsulation.hpp"
#include "pizza.hpp"


class kitchen_stock {
    public:
        kitchen_stock(int max_stock);
        ~kitchen_stock() = default;
        std::string get_stock();
        void refill();
        bool get_dough();
        bool get_tomato();
        bool get_gruyere();
        bool get_ham();
        bool get_mushrooms();
        bool get_steak();
        bool get_eggplant();
        bool get_goat_cheese();
        bool get_chief_love();
        int get_maxStock(void);
    private:
        int stock_dough;
        int stock_tomato;
        int stock_gruyere;
        int stock_ham;
        int stock_mushrooms;
        int stock_steak;
        int stock_eggplant;
        int stock_goat_cheese;
        int stock_chief_love;
        MyMutex mutex_stock;

        int max_stock;
};

typedef struct cook_s {
    int pizza;
    std::thread thread;
} cook_t;

//Do an enum with Type_A, Type_B, Type_C and Type_D
enum Pizza_Status
{
    NOT_COOKED,
    COOKING,
    COOKED,
    SERVED
};

class kitchen {
    public:
        kitchen(int id, int cook_time, int nb_cook, int refill_time);
        void receive_message();
        void handle_message();
        void send_message();
        void send_status();
        void create_cook();
        void run();
        void add_pizza_to_order_to_pizza_v(std::string strPizzaT);
        ~kitchen() = default;
    protected:
    private:
        //Kitchen
        int id;
        int cook_time;
        int nb_cook;
        int refill_time;

        int working_cooks = 0;
        std::string debug;

        //Cooks
        // std::vector<cook_t *> cooks_threads;

        kitchen_stock stock;

        std::vector<std::pair<Pizza, Pizza_Status>> pizza_v;

        //Communication
            //Bool has to close
        bool has_to_close = false;

            //Message received from the receiver
        std::string R_message_;
            //Message to send to the receiver
        std::string K_message_;
            //R_TO_K = receiver to kitchen
        char R_TO_K[9];
            //K_TO_R = kitchen to receiver
        char K_TO_R[9];

        //Mutex
        MyMutex mutex_kitchen;
};



#endif /* !KITCHEN_HPP_ */
