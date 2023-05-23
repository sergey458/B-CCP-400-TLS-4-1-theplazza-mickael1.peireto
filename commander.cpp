/*
** EPITECH PROJECT, 2023
** concurent
** File description:
** commander
*/

#include <vector>
#include "commander.hpp"
#include  <semaphore.h>
#include <cctype>
#include <algorithm>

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


std::string toLowerCase(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return result;
}

bool commander::isValid(std::string command) {
    std::vector<std::string> v = split(command, " ");
    if (v.size() % 3 != 0)
        return false;
    MyCommand c;
    for (int i = 0; i < v.size(); i += 3) {
        if (toLowerCase(v[i]) != "margerita" && toLowerCase(v[i]) != "regina" && toLowerCase(v[i]) != "americana" && toLowerCase(v[i]) != "fantasia")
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
