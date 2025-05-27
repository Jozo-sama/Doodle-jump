#ifndef MONSTER_H
#define MONSTER_H
#include <SDL.h>
#include <SDL_image.h>

class Monster{
    public:
        Monster();//le constructeur de la classe Monster
        void loadTexture(SDL_Renderer *renderer);//on charge la texture des monstres
        void update();//mise a jour de l'etat des monstres
        void draw(SDL_Renderer *renderer);//pour pouvoir dessiner les monstres
        ~Monster();//constrcuteur de la classe Monster
    private:
        SDL_Texture *texture = nullptr;
        SDL_Rect srcRect;//rect de source
        SDL_Rect rect;//rect de fin de jeu
        int monsterType = 0;//pour pouvoir choisir le type de monstres à afficher
};

#endif