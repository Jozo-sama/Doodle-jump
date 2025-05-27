#ifndef GAME_H
    #define GAME_H
    #include <SDL.h>
    #include <SDL_image.h>
    #include <SDL_mixer.h>
    #include <SDL_ttf.h>
    #include <string>
    #include <iostream>
    #include <random>
    #include <fstream>
    #include <vector>
    #include <cstdlib>
    #include <ctime>
    #include "Doodle.h"
    #include "Plateform.h"
    #include <unordered_map>
    #include <memory>
    #include "GreenPlateform.h"
    #include "BluePlateform.h"
    #include "WhitePlateform.h"
    #include "CassablePlateform.h"
    #include "GrayPlateform.h"
    #include "MovePlateform.h"
    #include "BalancingPlateform.h"
    #include "DestructiblePlateform.h"
    #include "Ressort.h"
    #include "Trampoline.h"
    #include "Shield.h"
    #include "Rocket.h"
    #include "Hat.h"
    #include "Shoe.h"

    class Game{

        public:
            void init();//initialise le jeu
            void render();//se charge d'afficher les images
            void update();//se charge de la mise à jour
            void handleEvents();//gestion des évènements
            void manageCollision();//pour la gestion des collisions dans le jeu
            void slidePlateform();//cette fonction a pour but de faire glisser les plateformes vers le bas
            void clean();//libère les ressources
            void createPlateform();//pour créer une plateforme
            int foundMin();//trouver la plus petite des hauteurs
        private:
            SDL_Window *window = nullptr;//pointeur vers la fenetre du jeu
            SDL_Renderer *renderer = nullptr;//pointeur vers le rendu de la fenetre
            int WIDTH = 400 , HEIGHT= 620; //largeur et hauteur de la fenetre
            int  actuelTimer = 0, afterGraphicTimer = 0,fps = 30;//variables utilisés pour le timer du jeu
            bool running = true;//le boleen utilise pour maintenir la boucle du jeu
            SDL_Surface *icon = nullptr;//pointeur vers la surface qui contiendra l'icone
            SDL_Event event;//variable pour la gestion des evènemenys
            TTF_Font *font;//police
            std::unordered_map <int, bool> pressed;//sera utilisé pour la fluidité du mouvement, je peux t'assurer que ça marche

            Doodle doodle = Doodle();
            std::vector <std::unique_ptr<Plateform>> plateforms;
            std::unique_ptr<Ressort> ressort;
            std::unique_ptr<Trampoline> trampoline;
            std::unique_ptr<Shield> shield;
            std::unique_ptr<Rocket> rocket;
            std::unique_ptr<Hat> hat;
            std::unique_ptr<Shoe> shoe;
            int spaceBetweenPlateform = 30;//la distance entre les plateformes
            int plateformXminimalValue = 0, plateformYmaximalValue = WIDTH - 62;
            int slideLine = HEIGHT/3;//c'est une ligne limite au dela de laquelle on glisse les plateformes
            float slideVelocity = 5;//vitesse de coulissage des plateformes
            int min = 560;//il s'agit d'une variable qui contient la plus petite hauteurs d'une plateforme

            SDL_Rect backgroundRect = {0, 0, 400, 620};//backdround avec la taille de la fenetre du jeu
            SDL_Texture *backgroundTexture = nullptr;//la texture de l'arrière plan du jeu

            int score = 0;//le score du jeu
            int maxSpaceBetweenPlateform = 80;
            int lastScoreStep = 0;
            bool canCreateNewPlateform = false;//on va utiliser un bool pour ne pas avoir de problèmes avec la suppresion d'une plateforme
            
            int dx = 0, dy = 0;//varible pour le deplacement des plateformes deplacables
    };

#endif
