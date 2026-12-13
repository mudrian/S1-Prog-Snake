#include <chrono>
#include <iostream>
#include <thread>
#include "struct_grille.hpp"
#include "struct_position.hpp"
#include "struct_serpent.hpp"
#include <random>


#include <terminal_ctrl.hpp>

Position spawn_food(Grille grille, Serpent snake){
    Position pose;
    pose.x= snake.body[0].x;
    pose.y=snake.body[0].y;
    while(pose_serpent(snake,pose,0)==false){
        std::random_device rdx;
        std::uniform_int_distribution<int> coox(1,grille.width);
        pose.x=coox(rdx);
        std::random_device rdy;
        std::uniform_int_distribution<int> cooy(1,grille.height);
        pose.y=cooy(rdy);
    }
    return pose;
}

Position a_mange(Position food,Serpent snake,Grille grille){
    if (food.x == snake.body[0].x && food.y == snake.body[0].y){
        grandi(snake);
        food=spawn_food(grille,snake);
        return food;
    }
    return food;///warning
}

int main() {
    // Active le mode "raw" du terminal sous Linux et MacOS pour lire les touches sans appuyer sur Entrée. Sous Windows, ne fait rien car _getch() lit déjà les touches directement
    // Ce mode raw est automatiquement désactivé à la fin du programme
    terminal_ctrl::RawModeGuard raw_mode {};
    terminal_ctrl::save_default_attributes();

    // Cache le curseur pour éviter les clignotements pendant le redessin.
    terminal_ctrl::set_cursor_visibility(false);

    bool running {true};

    std::cout<<"tu veux une grille petite moyenne ou grande ?" << std::endl;
    std::string rep="";
    while (rep!= "petite" && rep!="moyenne" && rep!="grande"){
        std::cin >> rep ;
        if (rep!= "petite" && rep!="moyenne" && rep!="grande"){
            std::cout << "tu ne m'as pas correctement répondu (tu dois ecrire soit petite soit moyenne soit grande)" << std::endl;
        }
    }

    Grille plateau = creer_grille(rep);
    Serpent snake = creer_serpent(rep,plateau);
    Position food= spawn_food(plateau,snake);

    while (running) {
        // Efface l'écran et replace le curseur en haut à gauche
        terminal_ctrl::clear_screen();
        terminal_ctrl::set_cursor_position(1, 1);

        std::cout << "Snake template\n";
        std::cout << "Appuyez sur Echap pour quitter\n";

        // Vide toutes les touches en attente sans bloquer la boucle de jeu
        while (std::optional<terminal_ctrl::KeyCode> const key { terminal_ctrl::get_key_non_blocking() }) {
            if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE) {
                running = false;
            }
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

        avance(snake );
        new_impossible(snake);
        food=a_mange(food,snake,plateau);
        if(mort(snake,plateau)){
            std::cout<<"perdu ! Votre score est de "<< snake.score << std::endl;
            running =false;
        }

        // Simule une frame avec une pause: ajustez la durée pour changer la vitesse du jeu
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }

    terminal_ctrl::restore_default_attributes();
    // Restaure le curseur et efface l'écran avant de quitter
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();
}