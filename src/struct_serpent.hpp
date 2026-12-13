#pragma once
#include <vector>
#include "struct_position.hpp"
#include "iostream"
#include "struct_grille.hpp"


enum class dir {
    Haut, 
    Bas, 
    Gauche,
    Droite,
};

struct Serpent
{
    std::vector<Position> body;
    int score;
    dir direction;
};

Serpent creer_serpent(std::string rep,Grille grille);
void avance(Serpent &snake );
void grandi(Serpent &snake );
bool mort(Serpent &snake, Grille grille);
bool pose_serpent(Serpent &snake, Position pose,int i);