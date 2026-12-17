#include <chrono>
#include <iostream>
#include <thread>
#include <vector>
#include "struct_grille.hpp"
#include "struct_position.hpp"
#include "struct_serpent.hpp"
#include <ctime>
#include <cstdlib>


#include <terminal_ctrl.hpp>

Position spawn_food(Grille grille, Serpent snake,std::vector<Position> lmur){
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
    if (food.x == snake.body[0].x && food.y == snake.body[0].y){
        grandi(snake);
        food=spawn_food(grille,snake,lmur);
        return food;
    }
    return food;///warning
}

bool victoire(Serpent &snake, Grille grille,std::vector<Position> lmur,std::string diff){
    int nbr=(grille.width -2)*(grille.height -2)-1;
    if (diff=="medium" || diff=="difficile"){
        nbr=nbr-lmur.size();
    }
    if(nbr==snake.score +3){
        return true;
    }
    else{
        return false;
    }
}

int param(int p){
    if(p==0){
        std::cout<<"veux tu passer les controles en ZQSD ? (ils doivent etre remis à chaque partie)" << std::endl;
        std::string controle="";
        while (controle!= "oui" && controle!="non"){
            std::cin >> controle ;
            if (controle=="oui"){
                p=1;
                std::cout<<"pense à verifier que la touche maj n'est pas activé !" << std::endl;
            }
            if (controle!= "oui" && controle!="non"){
                std::cout << "tu ne m'as pas correctement répondu (tu dois ecrire soit oui soit non)" << std::endl;
            }
        }
    }
    else{
        std::cout<<"veux tu passer les controles en fleches ? (ils doivent etre remis à chaque partie)" << std::endl;
        std::string controle="";
        while (controle!= "oui" && controle!="non"){
            std::cin >> controle ;
            if (controle=="oui"){
                p=0;
            }
            if (controle!= "oui" && controle!="non"){
                std::cout << "tu ne m'as pas correctement répondu (tu dois ecrire soit oui soit non)" << std::endl;
            }
        }
    }
    return p;
}

int main() {
    std::srand(std::time(nullptr));
    // Active le mode "raw" du terminal sous Linux et MacOS pour lire les touches sans appuyer sur Entrée. Sous Windows, ne fait rien car _getch() lit déjà les touches directement
    // Ce mode raw est automatiquement désactivé à la fin du programme
    terminal_ctrl::RawModeGuard raw_mode {};
    terminal_ctrl::save_default_attributes();

    // Cache le curseur pour éviter les clignotements pendant le redessin.
    terminal_ctrl::set_cursor_visibility(false);
    int p=0;

    bool running {true};

    std::cout<<"tu veux une grille petite moyenne ou grande ?" << std::endl;
    std::string rep="";
    while (rep!= "petite" && rep!="moyenne" && rep!="grande"){
        std::cin >> rep ;
        if (rep=="parametre"){
            p=param(p);
            std::cout<<"tu veux une grille petite moyenne ou grande ?" << std::endl;
            std::cin >> rep ;
        }
        if (rep!= "petite" && rep!="moyenne" && rep!="grande"){
            std::cout << "tu ne m'as pas correctement répondu (tu dois ecrire soit petite soit moyenne soit grande)" << std::endl;
        }
    }

    std::string diff="";
    if (rep=="moyenne"){
        std::cout<<"tu veux une map facile, medium ou difficile ?" << std::endl;
        while (diff!= "facile" && diff!="medium" && diff!="difficile"){
            std::cin >> diff ;
            if (diff=="parametre"){
            p=param(p);
            std::cout<<"tu veux une map facile, medium ou difficile ?" << std::endl;
            std::cin >> diff ;
            }
            if (diff!= "facile" && diff!="moyenne" && diff!="difficile"){
                std::cout << "tu ne m'as pas correctement repondu (tu dois ecrire soit facile soit medium soit difficile)" << std::endl;
            }
        }
    }
    
    std::cout<<"tu veux une vitesse de type tortue serpent lievre ou evolutive ?" << std::endl;
    std::string vitesse="";
    while (vitesse!= "tortue" && vitesse!="serpent" && vitesse!="lievre" && vitesse!="evolutive"){
        std::cin >> vitesse ;
        if (vitesse=="parametre"){
            p=param(p);
            std::cout<<"tu veux une vitesse de type tortue serpent lievre ou evolutive ?" << std::endl;
            std::cin >> vitesse ;
        }
        if (vitesse!= "tortue" && vitesse!="serpent" && vitesse!="lievre" && vitesse!="evolutive"){
            std::cout << "tu ne m'as pas correctement repondu (tu dois ecrire soit tortue soit serpent soit lievre soit evolutive)" << std::endl;
        }
    }

    int v=0;
    if(vitesse=="tortue"){
        v=750;
    }
    if(vitesse=="serpent" || vitesse=="evolutive"){
        v=500;
    }
    if(vitesse=="lievre"){
        v=350;
    }
    

    Grille plateau = creer_grille(rep);
    Serpent snake = creer_serpent(rep,plateau);
    std::vector<Position>lmur=murs_internes(diff);
    Position food= spawn_food(plateau,snake,lmur);
    Position last_food=food;
    

    int win=0;


    while (running) {
        // Efface l'écran et replace le curseur en haut à gauche
        terminal_ctrl::clear_screen();
        terminal_ctrl::set_cursor_position(1, 1);

        
        std::vector<std::string>grille_ecran;

        for (int x=0;x<plateau.width;x++){
            grille_ecran.push_back("");
            for (int y=0;y<plateau.height;y++){
                grille_ecran[x].push_back(' ');
            }
        }

        for(int i=0;i<plateau.width;i++){
            for(int j=0;j<plateau.height;j++){
                if (i==0 || i==plateau.width -1 || j==0 || j==plateau.height -1){
                    grille_ecran[i][j]='#';
                }
                if (i==food.x && j==food.y){
                    grille_ecran[i][j]='@';
                }
                Position coo;
                coo.x=i;
                coo.y=j;
                if(pose_serpent(snake,coo,1)){
                    grille_ecran[i][j]='o';
                }
                if(i==snake.body[0].x && j==snake.body[0].y){
                    grille_ecran[i][j]='O';
                }
                if (rep=="moyenne"){
                    if(pose_mur(coo,lmur)){
                        grille_ecran[i][j]='#';
                    }
                }
            }
        }
        
        std::cout << "Snake template\n";
        std::cout << "Appuyez sur Echap pour quitter\n";

        for(int i=0;i<plateau.width;i++){
            std::cout<< grille_ecran[i] << "\n";
        }
        // Simule une frame avec une pause: ajustez la durée pour changer la vitesse du jeu
        std::this_thread::sleep_for(std::chrono::milliseconds(v));

        // Vide toutes les touches en attente sans bloquer la boucle de jeu
        while (std::optional<terminal_ctrl::KeyCode> const key { terminal_ctrl::get_key_non_blocking() }) {
            if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE) {
                running = false;
            }
            if (p==0){
                if (*key == terminal_ctrl::KeyCode::KEY_UP) {
                    dir temp=dir::Haut;
                    if(possible(temp,snake)){
                        snake.direction = dir::Haut;
                    }
                }
                if (*key == terminal_ctrl::KeyCode::KEY_LEFT) {
                    dir temp=dir::Gauche;
                    if(possible(temp,snake)){
                        snake.direction = dir::Gauche;
                    }
                }
                if (*key == terminal_ctrl::KeyCode::KEY_RIGHT) {
                    dir temp=dir::Droite;
                    if(possible(temp,snake)){
                        snake.direction = dir::Droite;
                    }
                }
                if (*key == terminal_ctrl::KeyCode::KEY_DOWN) {
                    dir temp=dir::Bas;
                    if(possible(temp,snake)){
                        snake.direction = dir::Bas;
                    }
                }
            }
            else{
                if (*key == terminal_ctrl::KeyCode::KEY_z) {
                    dir temp=dir::Haut;
                    if(possible(temp,snake)){
                        snake.direction = dir::Haut;
                    }
                }
                if (*key == terminal_ctrl::KeyCode::KEY_q) {
                    dir temp=dir::Gauche;
                    if(possible(temp,snake)){
                        snake.direction = dir::Gauche;
                    }
                }
                if (*key == terminal_ctrl::KeyCode::KEY_d) {
                    dir temp=dir::Droite;
                    if(possible(temp,snake)){
                        snake.direction = dir::Droite;
                    }
                }
                if (*key == terminal_ctrl::KeyCode::KEY_s) {
                    dir temp=dir::Bas;
                    if(possible(temp,snake)){
                        snake.direction = dir::Bas;
                    }
                }
            }
            
        }

        food=a_mange(food,snake,plateau,lmur);
        if(last_food.x==food.x && last_food.y==food.y){
            avance(snake );
        }
        else{
            last_food=food;
            if(vitesse=="evolutive"){
                v=v-10;
            }
        }
        new_impossible(snake);
        if(mort(snake,plateau,lmur,diff)){
            running =false;
        }
        if(victoire(snake,plateau,lmur,diff)){
            running =false;
            win=1;
        }

    }

    terminal_ctrl::restore_default_attributes();
    // Restaure le curseur et efface l'écran avant de quitter
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();

    if(win==1){
        std::cout<<"Bravo ! Vous avez gagne la partie ! Votre score est de "<< snake.score << std::endl;
    }
    else{
        std::cout<<"perdu ! Votre score est de "<< snake.score << std::endl;
    }

    std::cout<<"voulez vous refaire une partie ?"<<std::endl;
    std::string rejoue="";
    while (rejoue!= "non" && rejoue!="oui"){
        std::cin >> rejoue ;
        if (rejoue!= "non" && rejoue!="oui"){
            std::cout << "tu ne m'as pas correctement repondu (tu dois ecrire soit oui soit non)" << std::endl;
        }
    }
    if (rejoue=="oui"){
        main();
    }

}