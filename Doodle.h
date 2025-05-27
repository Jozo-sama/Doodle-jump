#ifndef DOODLE_H
#define DOODLE_H
#include <SDL.h>
#include <SDL_image.h>
#include <string>
#include <iostream>

class Doodle{
    public:
        Doodle();//le constructeur de la classe
        void loadTexture(SDL_Renderer *renderer);//methode chargé de charger les textures
        void draw(SDL_Renderer *renderer);//méthode charge du rendu du doodle
        void update();//methode de mise à jour des mouvements du doodle
        void jump();//cette methode sera charge d'amorcer le saut du doodle
        SDL_Rect* getRect();//methode qui retourne le pointeur vers un rect
        void moveRectX(int dx);//pour déplacer le doodle
        float getYvelocity();//retourne la vitesse de deplacement vertical du doodle
        void shoot();//fonction de tire du doodle
        void recoveryDirection();//pour pouvoir revenir à la direction de depart du doodles
        void activateItem(std::string item);//fonction pour activer un item
        void jump2(std::string type);
        void jump3();//saut ressort and trampoline
        ~Doodle();//le deconstructeur
    private:
        SDL_Rect rect = {200,560,62,60};//le rect pour le doodle
        SDL_Texture *rightTexture = nullptr;//la texture du doodle
        SDL_Texture *leftTexture = nullptr;//la texture du doodle
        SDL_Texture *shootTexture = nullptr;//la texture du doodle
        SDL_Texture *rightJumpTexture = nullptr;//la texture du doodle
        SDL_Texture *leftJumpTexture = nullptr;//la texture du doodle
        SDL_Texture *shootJumpTexture = nullptr;//la texture du doodle
        float Yvelocity = 0.5;//la variable velocity utilisé pour le déplacement vertical du doodle
        float Xvelocity = 10;//la variable velocity utilisé pour le déplacement horizontal du doodle
        float gravity = 0.5;//pour simuler les sauts realistes
        float impulsion = -12;//pour simuler les sauts realistes
        char direction = 'R';//pour precisez quelle image du jeu afficher
        char pastDirection = 'R';//on stocke la direction precedent du doodle

        int actualTimer = 0, afterTimer = 0;//pour la gestion des animations des items

        bool rocketIsActivated = false;
        SDL_Rect rocketSrcRect = {0, 0, 32, 64};
        SDL_Rect rocketDstRect = {0, 0, 32, 64};
        SDL_Texture *rocketTexture = nullptr;
        int rocketAnimation = 0;
        int rocketTimer = 1200;
        float rocketImpulsion = -30;

        bool hatIsActivated = true;
        SDL_Rect hatSrcRect = {0, 0, 32, 32};
        SDL_Rect hatDstRect = {0, 0, 32, 32};
        SDL_Texture *hatTexture = nullptr;
        int hatAnimation = 1;
        float hatImpulsion = -100;

        bool shoeIsActivated = false;
        SDL_Rect shoeSrcRect = {0, 0, 30, 24};
        SDL_Rect shoeDstRect = {0, 0, 30, 24};
        int shoeAnimation = 0;
        SDL_Texture *shoeTexture = nullptr;
        float ShoeImpulsion = -20;
        int shoeUseTimer = 120000;

        bool shieldIsActivated = false;
        SDL_Rect shiedDstRect = {0, 0, 70, 70};
        SDL_Texture *shieldTexture = nullptr;
        int shieldUseTimer = 12000;

};

#endif
