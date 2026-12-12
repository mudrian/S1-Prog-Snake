#include "struct_serpent.hpp"


Serpent creer_serpent(std::string rep,Grille grille){
    Serpent snake;
    snake.direction=dir::Droite;
    snake.score=0;
    Position tete;
    tete.x=grille.width/2;
    tete.y=grille.height/2;
    Position corps1;
    corps1.x=grille.width/2;
    corps1.y=grille.height/2 -1;
    Position corps2;
    corps2.x=grille.width/2;
    corps2.y=grille.height/2 -2;
    snake.body={tete,corps1,corps2};
    return snake;
}

///void direction(int val){

///}

void avance(Serpent &snake ){
    snake.body.pop_back();
    Position pose;
    if (snake.direction==dir::Droite){
        pose.x=snake.body[0].x+1;
        pose.y=snake.body[0].y;
    }
    if (snake.direction==dir::Gauche){
        pose.x=snake.body[0].x-1;
        pose.y=snake.body[0].y;
    }
    if (snake.direction==dir::Haut){
        pose.x=snake.body[0].x;
        pose.y=snake.body[0].y+1;
    }
    if (snake.direction==dir::Bas){
        pose.x=snake.body[0].x;
        pose.y=snake.body[0].y-1;
    }
    snake.body.insert(snake.body.begin(),pose);
}

void grandi(Serpent &snake ){
    Position pose;
    if (snake.direction==dir::Droite){
        pose.x=snake.body[0].x+1;
        pose.y=snake.body[0].y;
    }
    if (snake.direction==dir::Gauche){
        pose.x=snake.body[0].x-1;
        pose.y=snake.body[0].y;
    }
    if (snake.direction==dir::Haut){
        pose.x=snake.body[0].x;
        pose.y=snake.body[0].y+1;
    }
    if (snake.direction==dir::Bas){
        pose.x=snake.body[0].x;
        pose.y=snake.body[0].y-1;
    }
    snake.body.insert(snake.body.begin(),pose);
    snake.score+=1;
}

bool pose_serpent(Serpent &snake, Position pose){
    int pres=0;
    for (int i=1; i<snake.body.size();i++){
        if (pose.x==snake.body[i].x && pose.y== snake.body[i].y){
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

bool mort(Serpent &snake, Grille grille){
    if (snake.body[0].x<grille.width && snake.body[0].x>0){
        if (snake.body[0].y<grille.height && snake.body[0].y>0){
            return pose_serpent(snake, snake.body[0]);
        }
    }
    return true;
}

