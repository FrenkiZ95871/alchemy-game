#pragma once
#include <string>

struct Ingredient {
    std::string name;
    int count;

    Ingredient(const std::string& n, int c) : name(n), count(c) {}
};
