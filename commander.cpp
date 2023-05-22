/*
** EPITECH PROJECT, 2023
** concurent
** File description:
** commander
*/

#include <cstdlib>
#include <sched.h>
#include <vector>
#include "commander.hpp"
#include "communicator.hpp"
#include "fakekitchen.hpp"
#include  <semaphore.h>

commander::~commander()
{
}

commander::commander()
{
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

bool containsOnlyLetters(const std::string str) {
    for (const auto& c : str) {
        if (!isalpha(c)) {
            return false;
        }
    }
    return true;
}

bool commander::isValid(std::string command) {
    std::vector<std::string> v = split(command, " ");
    if (v.size() % 3 != 0)
        return false;
    MyCommand c;
    for (int i = 0; i < v.size(); i += 3) {
        if (containsOnlyLetters(v[i]) == false)
            return false;
        c.type = v[i];
        if (v[i + 1] != "S" && v[i + 1] != "M" & v[i + 1] != "L" && v[i + 1] != "XL" && v[i + 1] != "XXL")
            return false;
        c.size = v[i + 1];
        if (v[i + 2][0] != 'x')
            return false;
        if (isdigit(v[i + 2][1]) == false)
            return false;
        if (v[i + 2].size() == 2) {
            c.nbr = v[i + 2][1] - '0';
        }
        if (v[i + 2].size() > 2) {
            if (v[i + 2][2] == ';' && v[i + 2].size() == 3) {
                c.nbr = v[i + 2][1] - '0';
                commands.push_back(c);
                continue;
            }
            if (isdigit(v[i + 2][2]) == false)
                return false;
        }
        c.nbr = (v[i + 2][1] - '0') * 10 + (v[i + 2][2] - '0');
        if (v[i + 2].size() == 4) {
            if (v[i + 2][3] == ';') {
                commands.push_back(c);
                continue;
            } else {
                return false;
            }
        }
        if (v[i + 2].size() > 4)
            return false;
        
    }
    commands.push_back(c);
    return true;
}

std::thread commander::commandThread(sem_t &command_dispatcher)
{
    std::thread commander_thread([&]() {
        while (true) {
            std::string command = "";
            getline(std::cin, command);
            if(this->isValid(command) == false) {
                std::cout << "Commande invalide" << std::endl;
                continue;
            } else {
                sem_post(&command_dispatcher);
                std::cout << "Commande valide envoie en cuisine" << std::endl;
            }
        }
    });

    return commander_thread;
}

communicator init_communicator(int id)
{

}

void commander::create_kitchen()
{
    this->current_kitchen_id += 1;
    pid_t pid = fork();
    if (pid == 0) {
        auto FakeKitchen(this->current_kitchen_id);
        exit(0);
    } else {
        this->communicators.push_back(init_communicator(this->current_kitchen_id));
    }
}
