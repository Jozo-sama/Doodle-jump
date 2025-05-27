#ifndef CASSABLEPLATEFORM_H
#define CASSABLEPLATEFORM_H
#include "Plateform.h"

class CassablePlateform:public Plateform{
    public:
        CassablePlateform(int x, int y, bool move);
        void draw(SDL_Renderer *renderer) override;
        void beginAnimation();//changer l'etat de canDraw
        bool moveMode();//pour commencer à bouger la plateforme vers le bas
        void update() override;//deplacement vers le bas et la gauche
        ~CassablePlateform();
    private:
        bool canMoveY = false;
        bool canMoveX = false;
        int xVelocity = 5;
        int yVelocity = 4;
        int tabAnimation[4] = {72, 91, 117, 150};//contient les différents srcRect.y
        int tabAnimation2[4] = {18, 20, 20, 30};//contient les valeurs de srcrect.h
        int tabAnimation3[4] = {62, 61, 60, 60};//ccontient les valeurs de srcrect.w
        int iteration = 0; 
        int actuelTimer = 0, afterTimer = 0;
};
#endif