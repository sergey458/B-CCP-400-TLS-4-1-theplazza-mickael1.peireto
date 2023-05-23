/*
** EPITECH PROJECT, 2023
** class Pizza
** File description:
** class Pizza
*/
#include "Pizza.hpp"

Pizza::Pizza(PizzaType _pizzaType, PizzaSize _pizzaSize)
{
    this->pizzaType = _pizzaType;
    this->pizzaSize = _pizzaSize;
    this->seconds_to_prepare1 = 0;
    this->nb_Ingredients = 0;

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

        this->seconds_to_prepare1 = 2;
        this->nb_Ingredients = 5;
    }
    if (this->pizzaType == 2) {
        this->dough = 1;
        this->tomato = 1;
        this->gruyere = 1;

        this->seconds_to_prepare1 = 1;
        this->nb_Ingredients = 3;
    }
    if (this->pizzaType == 4) {
        this->dough = 1;
        this->tomato = 1;
        this->gruyere = 1;
        this->steak = 1;

        this->seconds_to_prepare1 = 2;
        this->nb_Ingredients = 4;
    }
    if (this->pizzaType == 8) {
        this->dough = 1;
        this->tomato = 1;
        this->eggplant = 1;
        this->goat_cheese = 1;
        this->chief_love = 1;

        this->seconds_to_prepare1 = 4;
        this->nb_Ingredients = 5;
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



void Pizza::set_dough(int _dough)
{
    if (_dough == 0)
        this->nb_Ingredients--;
    this->dough = _dough;
}

void Pizza::set_tomato(int _tomato)
{
    if (_tomato == 0)
        this->nb_Ingredients--;
    this->tomato = _tomato;
}

void Pizza::set_gruyere(int _gruyere)
{
    if (_gruyere == 0)
        this->nb_Ingredients--;
    this->gruyere = _gruyere;
}

void Pizza::set_ham(int _ham)
{
    if (_ham == 0)
        this->nb_Ingredients--;
    this->ham = _ham;
}

void Pizza::set_mushrooms(int _mushrooms)
{
    if (_mushrooms == 0)
        this->nb_Ingredients--;
    this->mushrooms = _mushrooms;
}

void Pizza::set_steak(int _steak)
{
    if (_steak == 0)
        this->nb_Ingredients--;
    this->steak = _steak;
}

void Pizza::set_eggplant(int _eggplant)
{
    if (_eggplant == 0)
        this->nb_Ingredients--;
    this->eggplant = _eggplant;
}

void Pizza::set_goat_cheese(int _goat_cheese)
{
    if (_goat_cheese == 0)
        this->nb_Ingredients--;
    this->goat_cheese = _goat_cheese;
}



int Pizza::get_dough(void)
{
    return this->dough;
}

int Pizza::get_tomato(void)
{
    return this->tomato;
}

int Pizza::get_gruyere(void)
{
    return this->gruyere;
}

int Pizza::get_ham(void)
{
    return this->ham;
}

int Pizza::get_mushrooms(void)
{
    return this->mushrooms;
}

int Pizza::get_steak(void)
{
    return this->steak;
}

int Pizza::get_eggplant(void)
{
    return this->eggplant;
}

int Pizza::get_goat_cheese(void)
{
    return this->goat_cheese;
}

int Pizza::get_nb_Ingredients(void)
{
    return this->nb_Ingredients;
}

void Pizza::set_nb_Ingredients(int _nb_Ingerdients)
{
    this->nb_Ingredients = _nb_Ingerdients;
}
