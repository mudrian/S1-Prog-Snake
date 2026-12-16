#pragma once
#include <vector>
#include "iostream"
#include "struct_position.hpp"

struct Grille
{
    int width;
    int height;
};

Grille creer_grille(std::string rep);
bool pose_mur(Position pose,std::vector<Position>lmur);
std::vector<Position> murs_internes(std::string diff);