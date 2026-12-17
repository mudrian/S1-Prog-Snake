#pragma once
#include "struct_grille.hpp"
#include "struct_position.hpp"
#include "struct_serpent.hpp"

bool victoire(Serpent &snake, Grille grille,std::vector<Position> lmur,std::string diff);
int param(int &p);
std::string taille(int &p);
std::string difficulte(int &p,std::string rep);
std::string vitesse(int &p);
bool rejoue();