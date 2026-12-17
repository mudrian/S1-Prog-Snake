## Indication pour lancer le programme:
Normalement le programme devrait pouvoir se lancer normalement (appuyer sur le bouton play dans la barre). Néanmoins si vous obtenez l'erreur "error LNK1168" essayez de redémarrer votre ordinateur (l'erreur est restée tout le long de ma programmation et c'est le seul moyen que nous avons trouvé pour la régler (même si je dois donc redémarrer mon pc régulièrement)). Il est possible que je sois le seul à qui ça le fait mais dans le doute je préfère vous le dire.

## Organisation de mon code:
J'ai essayé de garder mon main assez propre et petit et ai donc réalisé plusieurs fichiers regroupant des éléments de même domaine à côté:
-struct_position est comme son nom l'indique le struct pour les positions. Il ne contient rien d'autre.
-struct_grille est lui le struct pour la grille. Il contient également une fonction permettant la construction de la grille de jeu (dépendant de la taille demandée), une fonction créant les murs internes (dépendant de la difficulté choisie), et une dernière vérifiant si la position passée en paramètre est la coordonnée d'un de nos murs internes.
-struct_serpent est le struct pour notre personnage. Il contient également les fonctions concernant son déplacement (avancer et changement de direction), son grandissement, et sa condition de mort.
-parametre_et_victoire lui contient la vérification de la condition de victoire ainsi que les différentes questions posées au joueur avant et après la partie afin de modifier les paramètres du jeu (taille de la grille, vitesse du serpent,...).
-pomme enfin contient les fonctions liées à la nourriture que le serpent cherche à manger (on y retrouve donc une fonction pour faire apparaître de manière aléatoire la pomme et une fonction vérifiant si le serpent mange la pomme).

Cette structure me permet également de retrouver plus facilement différents codes puisque chacun est en lien avec un aspect spécifique du jeu et rangé à un endroit au nom adapté.

## Fonctionnalités Bonus
J'ai réalisé en fonctionnalités supplémentaires:
-Des niveaux de difficulté (rajoutés uniquement sur la grille en format moyen): si une grille de taille moyenne est demandée, le programme va alors proposer 3 niveaux de difficulté, le facile (qui ne possède pas de murs internes), le médium (qui possède quelques murs internes) et enfin le difficile (qui possède beaucoup de murs internes). Il n'y a pas de cul-de-sac dans la grille et le serpent peut toujours faire demi-tour.
-Différents choix de vitesse dont une évolutive (celle-ci augmente au fur et à mesure que l'on mange des pommes). Ceci est lié à la question vitesse et vient donc changer la donnée en paramètre de std::chrono::milliseconds()
-Un choix de touches pour jouer (les flèches ou bien zqsd): lors des questions de début (pour les différents paramètres de la partie) le joueur peut également écrire "parametre" ce qui lui permettra de changer ses touches (flèches) pour zqsd s'il le souhaite. Néanmoins si le joueur change ses touches et relance une partie à la fin, il devra de nouveau rechanger les paramètres. Également les touches zqsd ne fonctionnent que si la touche maj est désactivée (zqsd et ZQSD étant considérées comme des touches différentes).

## Bilan de mon travail (mes problèmes et solutions trouvées)
J'ai trouvé ce travail intéressant même si difficile au départ.
J'ai eu beaucoup de mal au départ à trouver un moyen pour réaliser ce qui était demandé mais l'aiguillage du sujet m'a permis de passer outre et j'ai tout au long du projet réussi à un peu plus améliorer ce type de réflexion et de compréhension du problème.
J'ai aussi eu beaucoup de mal à cause de problèmes pas tant liés à mon code plutôt qu'à mon ordinateur en lui-même. Entre l'erreur citée plus haut et le souci avec git, cela m'a parfois coupé dans mes sessions de travail (surtout le fait de devoir redémarrer de manière aléatoire mon pc car l'erreur revient et je ne peux plus tester mes changements).
Enfin j'ai aussi eu d'autres problèmes plus "ludiques" que j'ai résolus (notamment un qui me faisait constamment apparaître la pomme au niveau de la queue du serpent et lorsque j'essayais de la manger, celle-ci était poussée par la tête) ou encore adaptés (c'est le cas de mon grille.width et grille.heigth qui plutôt que de donner la largeur et la hauteur respectivement, me donne la hauteur et la largeur (j'ai donc juste adapté mon code à cela car en essayant d'inverser le tout ça me donnait de plus en plus d'erreurs)).
Au final j'ai beaucoup appris durant la réalisation de ce projet.