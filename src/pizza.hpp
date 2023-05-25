/*
** EPITECH PROJECT, 2023
** class Pizza
** File description:
** class Pizza
*/
#include <string>
#include <thread>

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
        bool isPizzaReady;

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
        Pizza(PizzaType _pizzatype, PizzaSize _pizzaSize, int multiplier);
        ~Pizza();
        int get_PizzaType(void);
        int get_PizzaSize(void);
        int get_seconds_to_prepare1(void);
        bool areAllIngredientsInPizza(void);
        void start_cooking(void);
        bool isPizzaReadyNow(void);
        std::string get_PizzaName(void);

        bool is_dough_needed(void);
        bool is_tomato_needed(void);
        bool is_gruyere_needed(void);
        bool is_ham_needed(void);
        bool is_mushrooms_needed(void);
        bool is_steak_needed(void);
        bool is_eggplant_needed(void);
        bool is_goat_cheese_needed(void);
        bool is_chief_love_needed(void);


        void add_doughToPizza(void);
        void add_tomatoToPizza(void);
        void add_gruyereToPizza(void);
        void add_hamToPizza(void);
        void add_mushroomsToPizza(void);
        void add_steakToPizza(void);
        void add_eggplantToPizza(void);
        void add_goat_cheeseToPizza(void);
        void add_chief_loveToPizza(void);
};

#endif
