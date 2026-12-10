#include "struct_grille.hpp"



Grille creer_grille(std::string rep)
{
    Grille grille;
    if (rep=="petite"){
        grille.width=15;
        grille.height=15;
    }
    else if (rep=="moyenne"){
        grille.width=20;
        grille.height=20;
    }
    else {
        grille.width=25;
        grille.height=25;
    }
    
    return grille;
}