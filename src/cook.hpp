/*
** EPITECH PROJECT, 2023
** B-CCP-400-TLS-4-1-theplazza-mickael1.peireto
** File description:
** cook
*/

#ifndef COOK_HPP_
#define COOK_HPP_
#include "kitchen.hpp"
#include "pizza.hpp"
#include "encapsulation.hpp"
#include <mutex>

class Cook {
    public:
        Cook(kitchen_stock &stock, std::vector<std::pair<Pizza, Pizza_Status>> &Pizza, MyMutex &Pizza_mutex, int &working_cooks);
        void get_pizza(void);
        void run(void);
        void cook_pizza_1(void);
        void cook_pizza_2(void);
        Pizza *pizza_1;
        bool pizza_1_c;
        int pizza_1_index;
        Pizza *pizza_2;
        bool pizza_2_c;
        int pizza_2_index;

        int *working_cooks;
        ~Cook() = default;

    protected:
    private:
        kitchen_stock *stock_s;
        std::vector<std::pair<Pizza, Pizza_Status>> *Pizza_v;
        MyMutex *Pizza_m;

};

#endif /* !COOK_HPP_ */
