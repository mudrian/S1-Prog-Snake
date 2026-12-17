#include "struct_grille.hpp"




Grille creer_grille(std::string rep)
{
    Grille grille;
    if (rep=="petite"){
        grille.width=6;
        grille.height=10;
    }
    else if (rep=="moyenne"){
        grille.width=10;
        grille.height=20;
    }
    else {
        grille.width=10;
        grille.height=30;
    }
    
    return grille;
}

std::vector<Position> murs_internes(std::string diff){
    //fonction permettant d'initialiser les murs si la grille est de taille moyenne et que le niveau de difficulté le demande
    std::vector<Position> lmur={};
    if (diff=="facile"){
        return lmur;
    }
    if(diff=="medium" || "difficile"){
        for (int i=3;i<16;i=i+4){
            for (int j=3;j<7;j=j+3){
                Position mur;
                mur.y=i;
                mur.x=j;
                lmur.push_back(mur);
                mur.y=i+1;
                lmur.push_back(mur);
            }
        }
        if(diff=="difficile"){
            for(int i=0;i<9;i=i+4){
                Position mur;
                mur.y=1;
                mur.x=i;
                lmur.push_back(mur);
                mur.x=i+1;
                lmur.push_back(mur);
            }
            for(int i=0;i<9;i=i+4){
                Position mur;
                mur.y=6;
                mur.x=i;
                lmur.push_back(mur);
                mur.x=i+1;
                lmur.push_back(mur);
            }
            for(int i=0;i<9;i=i+4){
                Position mur;
                mur.y=13;
                mur.x=i;
                lmur.push_back(mur);
                mur.x=i+1;
                lmur.push_back(mur);
            }
            for(int i=0;i<9;i=i+4){
                Position mur;
                mur.y=18;
                mur.x=i;
                lmur.push_back(mur);
                mur.x=i+1;
                lmur.push_back(mur);
            }
        }
    }
    return lmur;
}

bool pose_mur(Position pose,std::vector<Position>lmur){
    //fonction renvoyant si la coordonnée de pose est un emplacement de mur interne
    int pres=0;
    for (int i=0;i<lmur.size();i++){
        if (pose.x==lmur[i].x && pose.y== lmur[i].y){
            pres=1;
        }
    }
    if (pres==0){
        return false;
    }
    else{
        return true;
    }
}