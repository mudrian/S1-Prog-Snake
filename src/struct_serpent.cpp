#include "struct_serpent.hpp"


Serpent creer_serpent(std::string rep,Grille grille){
    Serpent snake;
    snake.direction=dir::Droite;
    snake.impossible=dir::Gauche;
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


bool possible(dir direction,Serpent snake){
    //fonction renvoyant si il est possible d'aller dans la direction préssé sur le clavier
    if (direction!=snake.impossible){
        return true;
    }
    else{
        return false;
    }
}

void new_impossible(Serpent &snake){
    //fonction determinant la nouvelle direction impossible à éxécuter
    if (snake.direction==dir::Droite){
        snake.impossible=dir::Gauche;
    }
    else if (snake.direction==dir::Haut){
        snake.impossible=dir::Bas;
    }
    else if (snake.direction==dir::Gauche){
        snake.impossible=dir::Droite;
    }
    else{
        snake.impossible=dir::Haut;
    }
}

void grandi(Serpent &snake ){
    //fonction qui fait avancer le serpent lorsque celui ci mange un fruit
    Position pose;
    if (snake.direction==dir::Droite){
        pose.x=snake.body[0].x;
        pose.y=snake.body[0].y+1;
    }
    if (snake.direction==dir::Gauche){
        pose.x=snake.body[0].x;
        pose.y=snake.body[0].y-1;
    }
    if (snake.direction==dir::Haut){
        pose.x=snake.body[0].x-1;
        pose.y=snake.body[0].y;
    }
    if (snake.direction==dir::Bas){
        pose.x=snake.body[0].x+1;
        pose.y=snake.body[0].y;
    }
    snake.body.insert(snake.body.begin(),pose);
    snake.score+=1;
}

void avance(Serpent &snake ){
    //fonction faisant avancer le serpent lorsque celui ci ne mange pas de fruit
    snake.body.pop_back();
    grandi(snake);
    snake.score-=1;
}


bool pose_serpent(Serpent &snake, Position pose,int i){
    //fonction renvoyant si la coordonnée de pose est un emplacement sur lequel se trouve une partie du corps du serpent
    int pres=0;
    for (;i<snake.body.size();i++){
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

bool mort(Serpent &snake, Grille grille,std::vector<Position> lmur,std::string diff){
    //fonction renvoyant si la tete du serpent c'est heurté à son corps ou un mur
    if (snake.body[0].x<grille.width-1 && snake.body[0].x>0){
        if (snake.body[0].y<grille.height-1 && snake.body[0].y>0){
            if(diff=="medium" || diff=="difficile"){
                if (pose_mur(snake.body[0],lmur)){
                    return true;
                }
            }
            return pose_serpent(snake, snake.body[0],1);
        }
    }
    return true;
}

