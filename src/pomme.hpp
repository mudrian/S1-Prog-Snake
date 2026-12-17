#pragma once
#include "struct_grille.hpp"
#include "struct_position.hpp"
#include "struct_serpent.hpp"

Position spawn_food(Grille grille, Serpent snake,std::vector<Position> lmur);
Position a_mange(Position food,Serpent &snake,Grille grille,std::vector<Position> lmur);