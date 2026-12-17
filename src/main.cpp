#include <chrono>
#include <iostream>
#include <thread>
#include <vector>
#include "struct_grille.hpp"
#include "struct_position.hpp"
#include "struct_serpent.hpp"
#include "pomme.hpp"
#include "parametre_et_victoire.hpp"
#include <ctime>
#include <cstdlib>



#include <terminal_ctrl.hpp>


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

    // Appele des fonctions pour avoir les differents parametres
    std::string rep=taille(p);
    std::string diff=difficulte(p,rep);
    std::string vit=vitesse(p);

    int v=0;
    if(vit=="tortue"){
        v=750;
    }
    if(vit=="serpent" || vit=="evolutive"){
        v=500;
    }
    if(vit=="lievre"){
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

        //construction de la grille affichée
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
            //condition pour avoir soit les fleches soit les touches zqsd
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
            if(p==1){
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

        //boucle d'action du jeu
        food=a_mange(food,snake,plateau,lmur);
        if(last_food.x==food.x && last_food.y==food.y){
            avance(snake );
        }
        else{
            last_food=food;
            if(vit=="evolutive"){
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

    //Message de fin
    if(win==1){
        std::cout<<"Bravo ! Vous avez gagne la partie ! Votre score est de "<< snake.score << std::endl;
    }
    else{
        std::cout<<"perdu ! Votre score est de "<< snake.score << std::endl;
    }

    if (rejoue()){
        main();
    }
}