#ifndef PLATEFORM_H
#define PLATEFORM_H
#include <SDL.h>
#include <SDL_image.h>
#include <iostream>

class Plateform{
    public:
        Plateform(int x, int y, int type);//le constructeur de la classe
        void loadTexture(SDL_Renderer *renderer);//methode chargé de charger les textures
        void moveY(int dy);//deplacement vcerticale des plateformes
        void setRect(int x, int y);//changer les valeurs des abscisses et des ordonees
        int getPlateformType();//retourne le type de plateforme
        virtual void draw(SDL_Renderer *renderer);
        virtual void update();
        SDL_Rect* getRect();//methode qui retourne le pointeur vers un rect
        virtual ~Plateform();//le deconstructeur de la classe
    protected:
        SDL_Rect srcRect;//le rect de destination a utiliser pour selectionner la bonne image
        SDL_Rect dstRect = {0,0,62,18};//le rect pour la plateforme
        SDL_Texture *texture = nullptr;//la texture de la plateforme    
        int plateformType = 0;//par defaut il s'agit de la plateforme verte
};

#endif