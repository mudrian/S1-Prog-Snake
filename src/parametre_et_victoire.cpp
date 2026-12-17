#include "parametre_et_victoire.hpp"


bool victoire(Serpent &snake, Grille grille,std::vector<Position> lmur,std::string diff){
    //fonction verifiant la condition de victoire (toute les cases disponible pour le serpent sont occupées par celui-ci )
    //(cela revient à nombre de case dispo == au score+3)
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

int param(int &p){
    //fonction permettant de changer la variable p afin de modifier les touches pour jouer dans le main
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
                std::cout << "tu ne m'as pas correctement repondu (tu dois ecrire soit oui soit non)" << std::endl;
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
                std::cout << "tu ne m'as pas correctement repondu (tu dois ecrire soit oui soit non)" << std::endl;
            }
        }
    }
    return p;
}

std::string taille(int &p){
    // question pour la taille de la grille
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
            std::cout << "tu ne m'as pas correctement repondu (tu dois ecrire soit petite soit moyenne soit grande)" << std::endl;
        }
    }
    return rep;
}

std::string difficulte(int &p,std::string rep){
    //question pour la difficultée de la grille (facile=pas de murs interne, medium= quelques murs, difficile= beaucoup de murs)
    //le choix de la difficultée est uniquement accesible pour la grille medium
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
            if (diff!= "facile" && diff!="medium" && diff!="difficile"){
                std::cout << "tu ne m'as pas correctement repondu (tu dois ecrire soit facile soit medium soit difficile)" << std::endl;
            }
        }
    }
    return diff;
}

std::string vitesse(int &p){
    //question pour déterminer la vitesse du serpent(soit le temps avant de refaire une boucle)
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
    return vitesse;
}

bool rejoue(){
    //question pour relancer ou non une partie une fois la précédente finie
    std::cout<<"voulez vous refaire une partie ?"<<std::endl;
    std::string r="";
    while (r!= "non" && r!="oui"){
        std::cin >> r ;
        if (r!= "non" && r!="oui"){
            std::cout << "tu ne m'as pas correctement repondu (tu dois ecrire soit oui soit non)" << std::endl;
        }
    }
    if (r=="oui"){
        return true;
    }
    else{
        return false;
    }
}