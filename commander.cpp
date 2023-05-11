/*
** EPITECH PROJECT, 2023
** concurent
** File description:
** commander
*/

#include <iostream>
#include <sstream>
#include <vector>
#include "commander.hpp"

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

bool containsOnlyLetters(const std::string& str) {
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
    for (int i = 0; i < v.size(); i += 3) {
        if (containsOnlyLetters(v[i]) == false)
            return false;
        if (v[i + 1] != "S" && v[i + 1] != "M" & v[i + 1] != "L" && v[i + 1] != "XL" && v[i + 1] != "XXL")
            return false;
        if (v[i + 2][0] != 'x')
            return false;
        if (isdigit(v[i + 2][1]) == false)
            return false;
        if (v[i + 2].size() > 2) {
            if (isdigit(v[i + 2][2]) == false)
                return false;
        }
        if (v[i + 2].size() > 4)
            return false;
    }
}

std::string commander::getCommand()
{
    getline(std::cin, command);
    this->isValid(command);
}

commander::commander()
{
}
