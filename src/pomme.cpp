#include "pomme.hpp"

Position spawn_food(Grille grille, Serpent snake,std::vector<Position> lmur){
    //fonction gérant la génération d'une nourriture sur un espace libre de la grille
    Position pose;
    pose.x=std::rand() %(grille.width-2) +1;
    pose.y=std::rand() %(grille.height-2) +1;
    while(pose_serpent(snake,pose,0) || pose_mur(pose,lmur)){
        pose.x=std::rand() %(grille.width-2) +1;
        pose.y=std::rand() %(grille.height-2) +1;
    }
    return pose;
}

Position a_mange(Position food,Serpent &snake,Grille grille,std::vector<Position> lmur){
    //fonction verifiant si la tete du serpent se situe sur la position du fruit et valide l'action de grandir et faire spawn 
    //un nouveau fruit
    if (food.x == snake.body[0].x && food.y == snake.body[0].y){
        grandi(snake);
        food=spawn_food(grille,snake,lmur);
        return food;
    }
    return food;
}