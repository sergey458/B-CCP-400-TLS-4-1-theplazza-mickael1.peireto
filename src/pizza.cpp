/*
** EPITECH PROJECT, 2023
** class Pizza
** File description:
** class Pizza
*/
#include <thread>
#include <unistd.h>
#include "pizza.hpp"

std::string Pizza::get_PizzaName(void) {
    std::string str = "";
    if (this->pizzaType == 1)
        str += "Regina";
    if (this->pizzaType == 2)
        str += "Margarita";
    if (this->pizzaType == 4)
        str += "Americana";
    if (this->pizzaType == 8)
        str += "Fantasia";
    if (this->pizzaSize == 1)
        str += " S";
    if (this->pizzaSize == 2)
        str += " M";
    if (this->pizzaSize == 4)
        str += " L";
    if (this->pizzaSize == 8)
        str += " XL";
    if (this->pizzaSize == 16)
        str += " XXL";
    return str;
}

Pizza::Pizza(PizzaType _pizzaType, PizzaSize _pizzaSize, int multiplier)
{
    this->pizzaType = _pizzaType;
    this->pizzaSize = _pizzaSize;
    this->seconds_to_prepare1 = 0;
    this->isPizzaReady = false;

    this->dough = 0;
    this->tomato = 0;
    this->gruyere = 0;
    this->ham = 0;
    this->mushrooms = 0;
    this->steak = 0;
    this->eggplant = 0;
    this->goat_cheese = 0;
    this->chief_love = 0;


    if (this->pizzaType == 1) {
        this->dough = 1;
        this->tomato = 1;
        this->gruyere = 1;
        this->ham = 1;
        this->mushrooms = 1;
        this->seconds_to_prepare1 = 2 * multiplier;
    }
    if (this->pizzaType == 2) {
        this->dough = 1;
        this->tomato = 1;
        this->gruyere = 1;
        this->seconds_to_prepare1 = 1 * multiplier;
    }
    if (this->pizzaType == 4) {
        this->dough = 1;
        this->tomato = 1;
        this->gruyere = 1;
        this->steak = 1;
        this->seconds_to_prepare1 = 2 * multiplier;
    }
    if (this->pizzaType == 8) {
        this->dough = 1;
        this->tomato = 1;
        this->eggplant = 1;
        this->goat_cheese = 1;
        this->chief_love = 1;
        this->seconds_to_prepare1 = 4 * multiplier;
    }
}

Pizza::~Pizza()
{

}

int Pizza::get_PizzaType(void)
{
    return this->pizzaType;
}

int Pizza::get_PizzaSize(void)
{
    return this->pizzaSize;
}

int Pizza::get_seconds_to_prepare1(void)
{
    return this->seconds_to_prepare1;
}

bool Pizza::areAllIngredientsInPizza(void)
{
    if (
        this->dough == 0 && 
        this->tomato == 0 && 
        this->gruyere == 0 && 
        this->ham == 0 && 
        this->mushrooms == 0 && 
        this->steak == 0 && 
        this->eggplant == 0 && 
        this->goat_cheese == 0 && 
        this->chief_love == 0
        //Launch a thread to cook the pizza
    ) {
        std::thread cook(&Pizza::start_cooking, this);
        return true;
    } else
        return false;
}

void Pizza::start_cooking(void)
{
    sleep(seconds_to_prepare1);
    this->isPizzaReady = true;
}

bool Pizza::isPizzaReadyNow(void)
{
    return this->isPizzaReady;
}



bool Pizza::is_dough_needed(void)
{
    if (this->dough == 1)
        return true;
    return false;
}

bool Pizza::is_tomato_needed(void)
{
    if (this->tomato == 1)
        return true;
    return false;
}

bool Pizza::is_gruyere_needed(void)
{
    if (this->gruyere == 1)
        return true;
    return false;
}

bool Pizza::is_ham_needed(void)
{
    if (this->ham == 1)
        return true;
    return false;
}

bool Pizza::is_mushrooms_needed(void)
{
    if (this->mushrooms == 1)
        return true;
    return false;
}

bool Pizza::is_steak_needed(void)
{
    if (this->steak == 1)
        return true;
    return false;
}

bool Pizza::is_eggplant_needed(void)
{
    if (this->eggplant == 1)
        return true;
    return false;
}

bool Pizza::is_goat_cheese_needed(void)
{
    if (this->goat_cheese == 1)
        return true;
    return false;
}

bool Pizza::is_chief_love_needed(void)
{
    if (this->chief_love == 1)
        return true;
    return false;
}


void Pizza::add_doughToPizza(void)
{
    if (this->dough == 1)
        this->dough = 0;
}

void Pizza::add_tomatoToPizza(void)
{
    if (this->tomato == 1)
        this->tomato = 0;
}

void Pizza::add_gruyereToPizza(void)
{
    if (this->gruyere == 1)
        this->gruyere = 0;
}

void Pizza::add_hamToPizza(void)
{
    if (this->ham == 1)
        this->ham = 0;
}

void Pizza::add_mushroomsToPizza(void)
{
    if (this->mushrooms == 1)
        this->mushrooms = 0;
}

void Pizza::add_steakToPizza(void)
{
    if (this->steak == 1)
        this->steak = 0;
}

void Pizza::add_eggplantToPizza(void)
{
    if (this->eggplant == 1)
        this->eggplant = 0;
}

void Pizza::add_goat_cheeseToPizza(void)
{
    if (this->goat_cheese == 1)
        this->goat_cheese = 0;
}

void Pizza::add_chief_loveToPizza(void)
{
    if (this->chief_love == 1)
        this->chief_love = 0;
}
