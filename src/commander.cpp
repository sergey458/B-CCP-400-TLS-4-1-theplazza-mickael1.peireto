/*
** EPITECH PROJECT, 2023
** concurent
** File description:
** commander
*/

#include <cstdlib>
#include <memory>
#include <sched.h>
#include <vector>
#include "commander.hpp"
#include "communicator.hpp"
#include "kitchen.hpp"
#include  <semaphore.h>
#include <cctype>
#include "encapsulation.hpp"
#include <algorithm>

commander::~commander()
{
}

commander::commander(int cook_time, int nb_cook, int refill_time)
{
    this->cook_time = cook_time;
    this->nb_cook = nb_cook;
    this->refill_time = refill_time;
}

std::vector<std::string> split(std::string s, std::string delimiter) {
    size_t pos_start = 0, pos_end, delim_len = delimiter.length();
    std::string token;
    std::vector<std::string> res;

    while ((pos_end = s.find(delimiter, pos_start)) != std::string::npos) {
        token = s.substr (pos_start, pos_end - pos_start);
        pos_start = pos_end + delim_len;
        res.push_back (token);
    }

    res.push_back (s.substr (pos_start));
    return res;
}


std::string toLowerCase(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return result;
}

bool commander::isValid(std::string command) {
    std::vector<std::string> v = split(command, " ");
    if (v.size() % 3 != 0) {
        std::cout << "Error: wrong number of arguments" << std::endl;
        return false;
    }
    if (!command.empty()) {
        if (command[command.size() - 1] == ';') {
            std::cout << "Error: your command must not end by ';'";
        }
    }
    MyCommand c;
    commands.clear();
    for (int i = 0; i < v.size(); i += 3) {
        if (toLowerCase(v[i]) != "margarita" && toLowerCase(v[i]) != "regina" && toLowerCase(v[i]) != "americana" && toLowerCase(v[i]) != "fantasia") {
            std::cout << "Error: 1st argument should be a pizza (Margarita, Regina, Americana, Fantasia)" << std::endl;
            return false;
        }
        c.type = v[i];
        if (v[i + 1] != "S" && v[i + 1] != "M" & v[i + 1] != "L" && v[i + 1] != "XL" && v[i + 1] != "XXL") {
            std::cout << "Error: 2nd argument should be a size (S, M, L, XL, XXL)" << std::endl;
            return false;
        }
        c.size = v[i + 1];
        if (v[i + 2][0] != 'x') {
            std::cout << "Error: you must use 'x' before put a number of pizza" << std::endl;
            return false;
        }
        if (isdigit(v[i + 2][1]) == false) {
            std::cout << "Error: 3rd argument should be a digit or number" << std::endl;
            return false;
        }
        if (v[i + 2].size() == 2) {
            if (v[i + 2][1] - '0' == 0) {
                std::cout << "Error: you can't order 0 pizza" << std::endl;
                return false;
            }
            c.nbr = v[i + 2][1] - '0';
            commands.push_back(c);
            return true;
        }
        if (v[i + 2].size() > 2) {
            if (v[i + 2][2] == ';' && v[i + 2].size() == 3) {
                c.nbr = v[i + 2][1] - '0';
                commands.push_back(c);
                continue;
            }
            if (isdigit(v[i + 2][2]) == false) {
                std::cout << "Error: 3rd argument should be a digit or number" << std::endl;
                return false;
            }
        }
        if  ((v[i + 2][1] - '0') * 10 + (v[i + 2][2] - '0') == 0) {
            std::cout << "Error: you cant order 0 pizza";
            return false;
        }
        c.nbr = (v[i + 2][1] - '0') * 10 + (v[i + 2][2] - '0');
        if (v[i + 2].size() == 4) {
            if (v[i + 2][3] == ';') {
                commands.push_back(c);
                continue;
            } else {
                std::cout << "Error: the number of pizza to order is beetween 1 and 100" << std::endl;
                return false;
            }
        }
        if (v[i + 2].size() > 4) {
            std::cout << "Error: to many arguments" << std::endl;
            return false;
        }
    }
    commands.push_back(c);
    return true;
}

int commander::open_kitchen()
{

    int open_kitchen = 0;

    for (int i = 0; i < this->communicators.size(); i++) {
        if (this->communicators[i]->get_is_open()) {
            open_kitchen++;
        }
    }
    return open_kitchen;
}

std::thread commander::commandThread(sem_t &command_dispatcher)
{
    std::thread commander_thread([&]() {
        while (true) {
            std::string command = "";
            getline(std::cin, command);
            if (command == "status") {
                this->message_to_all("status");
                continue;
            }
            if (command == "exit") {
                this->message_to_all("close");
                break;
            }
            if(this->isValid(command) == false) {
                continue;
            } else {
                // sem_post(&command_dispatcher);
                this->handle_command(this->split_commands());
                
            }
        }
    });

    return commander_thread;
}

//@brief return the number of kitchen with a free cook
int commander::get_free_cook()
{
    int free_cook = 0;

    for (int i = 0; i < this->communicators.size(); i++) {
        if (this->communicators[i]->get_is_open()) {
            if (this->communicators[i]->get_free_cooks() != 0) {
                free_cook++;
            }
        }
    }
    return free_cook;
}

void commander::send_to_free_cook(std::string command)
{
    for (int i = 0; i < this->communicators.size(); i++) {
        if (this->communicators[i]->get_is_open()) {
            if (this->communicators[i]->get_free_cooks() != 0) {
                this->message_to_one(command, i + 1);
                return;
            }
        }
    }
}

void commander::handle_command(std::vector<std::string> commands)
{
    for (int i = 0; i < commands.size(); i++) {
        if (this->open_kitchen() == 0) {
            std::cout << "No kitchen open, creating one" << std::endl;
            this->create_kitchen(this->cook_time, this->nb_cook, this->refill_time);
            this->message_to_one(commands[i], this->current_kitchen_id);
        } else if (this->get_free_cook() != 0) {
            std::cout << "Sending command to a free cook" << std::endl;
            this->send_to_free_cook(commands[i]);
        } else {
            std::cout << "No free cook, creating a new kitchen" << std::endl;
            this->create_kitchen(this->cook_time, this->nb_cook, this->refill_time);
            this->message_to_one(commands[i], this->current_kitchen_id);
        }
    }
}

std::vector<std::string> commander::split_commands(void)
{
    std::vector<std::string> res;

    // for (int i = 0; i < this->commands.size(); i++) {
    //     std::cout << "Commande : " << this->commands[i].type << " " << this->commands[i].size << " " << this->commands[i].nbr << std::endl;
    // }

    for (int i = 0; i < this->commands.size(); i++) {
        for (int j = 0; j < this->commands[i].nbr; j++) {
            std::string tmp = this->commands[i].type + " " + this->commands[i].size;
            res.push_back(tmp);
        }
    }
    //DEBUG Display res
    // for (int i = 0; i < res.size(); i++) {
    //     std::cout << "DEBUG: res " << res[i] << std::endl;
    // }
    return res;
}

std::unique_ptr<communicator> init_communicator(int id, int nb_cook)
{
    std::unique_ptr<communicator> comm = std::make_unique<communicator>(id, nb_cook);
    return comm;
}

void commander::message_to_all(std::string message)
{
    for (int i = 0; i < this->communicators.size(); i++) {
        this->communicators[i]->send(message);
    }
    if (message == "status") {
        this->receive_from_all();
    }
}

void commander::message_to_one(std::string message, int id)
{
    for (int i = 0; i < this->communicators.size(); i++) {
        if (this->communicators[i]->get_id() == id) {
            std::cout << "Sending to kitchen n°" << id << " : " << message << "\n" << std::endl;
            this->communicators[i]->send(message);
        }
    }
}

void commander::receive_from_all()
{
    for (int i = 0; i < this->communicators.size(); i++) {
        std::cout << "Kitchen n°" << this->communicators[i]->get_id() << " received: " << this->communicators[i]->receive() << std::endl;
    }
}

void commander::create_kitchen(int cook_time, int nb_cook, int refill_time)
{
    this->current_kitchen_id += 1;
    std::cout << "Creating kitchen n°" << this->current_kitchen_id << std::endl;
    MyProcesses process;
    pid_t pid = process.my_fork();
    if (pid == 0) {
        kitchen kitchen_n(this->current_kitchen_id, cook_time, nb_cook, refill_time);
        kitchen_n.run();    
        exit(0);
    } else {
        this->communicators.push_back(init_communicator(this->current_kitchen_id, this->nb_cook));
    }
}
