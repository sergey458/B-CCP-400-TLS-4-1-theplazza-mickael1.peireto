/*
** EPITECH PROJECT, 2023
** class Pizza
** File description:
** class Pizza
*/
#include <string>

#ifndef PIZZA_HPP
#define PIZZA_HPP

enum PizzaType
{
    Regina = 1,
    Margarita = 2,
    Americana = 4,
    Fantasia = 8
};

enum PizzaSize
{
    S = 1,
    M = 2,
    L = 4,
    XL = 8,
    XXL = 16
};

class Pizza {
    private:
        PizzaType pizzaType;
        PizzaSize pizzaSize;
        int seconds_to_prepare1;
        int nb_Ingredients;

        int dough;
        int tomato;
        int gruyere;
        int ham;
        int mushrooms;
        int steak;
        int eggplant;
        int goat_cheese;
        int chief_love;
    public:
        Pizza(PizzaType _pizzatype, PizzaSize _pizzaSize);
        ~Pizza();
        int get_PizzaType(void);
        int get_PizzaSize(void);
        int get_seconds_to_prepare1(void);

        int get_nb_Ingredients(void);
        void set_nb_Ingredients(int _nb_Ingerdients);

        void set_dough(int _dough = 1);
        void set_tomato(int _tomato = 1);
        void set_gruyere(int _gruyere = 1);
        void set_ham(int _ham = 1);
        void set_mushrooms(int _mushrooms = 1);
        void set_steak(int _steak = 1);
        void set_eggplant(int _eggplant = 1);
        void set_goat_cheese(int _goat_cheese = 1);

        int get_dough(void);
        int get_tomato(void);
        int get_gruyere(void);
        int get_ham(void);
        int get_mushrooms(void);
        int get_steak(void);
        int get_eggplant(void);
        int get_goat_cheese(void);
};

#endif
