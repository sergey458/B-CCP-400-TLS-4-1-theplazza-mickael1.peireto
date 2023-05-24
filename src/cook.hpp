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

class Cook {
    public:
        Cook(kitchen_stock *stock);
        ~Cook();
        // @brief: Check if the cook can cook the pizza 
        // @brief (if he has already two pizza to cook or not)
        // @param: Pizza *pizza
        // @return: true if he can cook the pizza, false otherwise
        bool can_cook(Pizza *pizza);
        kitchen_stock *stock;
        Pizza *pizza_1;
        Pizza *pizza_2;

    protected:
    private:
};

#endif /* !COOK_HPP_ */
