#pragma once
#include <vector>
#include "iostream"

struct Grille
{
    int width;
    int height;
};

Grille creer_grille(std::string rep);