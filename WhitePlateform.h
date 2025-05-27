#ifndef WHITEPLATEFORM_H
#define WHITEPLATEFORM_H
#include "Plateform.h"

class WhitePlateform:public Plateform{
    public:
        WhitePlateform(int x, int y);
        void draw(SDL_Renderer *renderer) override;
        void changeCanDraw();//changer l'etat de canDraw
        bool drawMode();//pour retourner l'etat de dessein de la plateforme blanche
        ~WhitePlateform();
    private:
        bool canDraw = true;
};
#endif