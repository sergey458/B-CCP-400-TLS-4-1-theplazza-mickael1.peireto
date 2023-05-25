/*
** EPITECH PROJECT, 2023
** B-CCP-400-TLS-4-1-theplazza-mickael1.peireto
** File description:
** cook
*/

#include "kitchen.hpp"
#include "pizza.hpp"
#include <cstddef>
#include <mutex>
#include "cook.hpp"

Cook::Cook(kitchen_stock &stock, std::vector<std::pair<Pizza, Pizza_Status>> &pizza_v, MyMutex &pizza_m, int &working_cooks) {
    this->stock_s = &stock;
    this->Pizza_v = &pizza_v;
    this->Pizza_m = &pizza_m;
    this->working_cooks = &working_cooks;
    pizza_1 = NULL;
    pizza_2 = NULL;
    pizza_1_c = false;
    pizza_2_c = false;
    get_pizza();
    get_pizza();
}

void Cook::get_pizza(void)
{
    // this->Pizza_m->my_lock();

    for (int i = 0; i < this->Pizza_v->size(); i++) {
        if (this->Pizza_v->at(i).second == NOT_COOKED) {
            this->Pizza_v->at(i).second = COOKING;
            if (pizza_1 == NULL) {
                pizza_1 = &this->Pizza_v->at(i).first;
                pizza_1_index = i;
                break;
            }
            if (pizza_2 == NULL) {
                pizza_2 = &this->Pizza_v->at(i).first;
                pizza_2_index = i;
                break;
            }
        }
    }
    // this->Pizza_m->my_unlock();
}

void Cook::cook_pizza_1(void)
{
    if (this->pizza_1->is_dough_needed())
        this->stock_s->get_dough();
    if (this->pizza_1->is_eggplant_needed())
        this->stock_s->get_eggplant();
    if (this->pizza_1->is_goat_cheese_needed())
        this->stock_s->get_goat_cheese();
    if (this->pizza_1->is_chief_love_needed())
        this->stock_s->get_chief_love();
    if (this->pizza_1->is_gruyere_needed())
        this->stock_s->get_gruyere();
    if (this->pizza_1->is_ham_needed())
        this->stock_s->get_ham();
    if (this->pizza_1->is_mushrooms_needed())
        this->stock_s->get_mushrooms();
    if (this->pizza_1->is_steak_needed())
        this->stock_s->get_steak();
    if (this->pizza_1->is_tomato_needed())
        this->stock_s->get_tomato();

    if (this->pizza_1->areAllIngredientsInPizza())
        this->pizza_1_c = true;
}

void Cook::cook_pizza_2(void)
{
    if (this->pizza_2->is_dough_needed())
        this->stock_s->get_dough();
    if (this->pizza_2->is_eggplant_needed())
        this->stock_s->get_eggplant();
    if (this->pizza_2->is_goat_cheese_needed())
        this->stock_s->get_goat_cheese();
    if (this->pizza_2->is_chief_love_needed())
        this->stock_s->get_chief_love();
    if (this->pizza_2->is_gruyere_needed())
        this->stock_s->get_gruyere();
    if (this->pizza_2->is_ham_needed())
        this->stock_s->get_ham();
    if (this->pizza_2->is_mushrooms_needed())
        this->stock_s->get_mushrooms();
    if (this->pizza_2->is_steak_needed())
        this->stock_s->get_steak();
    if (this->pizza_2->is_tomato_needed())
        this->stock_s->get_tomato();

    if (this->pizza_2->areAllIngredientsInPizza())
        this->pizza_2_c = true;
}

void Cook::run()
{
    while (this->pizza_1 != NULL && this->pizza_2 != NULL) {
        if (this->pizza_1_c == false)
            this->cook_pizza_1();
        else {
            this->Pizza_m->my_lock();
            std::cout << this->pizza_2->get_PizzaName() << " is cooked" << std::endl;
            this->Pizza_v->at(pizza_1_index).second = COOKED;
            this->pizza_1 = NULL;
            this->Pizza_m->my_unlock();
        }
        if (this->pizza_2_c == false)
            this->cook_pizza_2();
        else {
            this->Pizza_m->my_lock();
            std::cout << this->pizza_2->get_PizzaName() << " is cooked" << std::endl;
            this->Pizza_v->at(pizza_2_index).second = COOKED;
            this->pizza_2 = NULL;
            this->Pizza_m->my_unlock();
        }
    }
    this->Pizza_m->my_lock();
    this->working_cooks--;
    this->Pizza_m->my_unlock();
}
