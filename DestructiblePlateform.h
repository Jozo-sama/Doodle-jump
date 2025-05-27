#ifndef DESTRUCTIBLEPLATEFORM_H
#define DESTRUCTIBLEPLATEFORM_H
#include "Plateform.h"

class DestructiblePlateform:public Plateform{
    public:
        DestructiblePlateform(int x, int y);
        void draw(SDL_Renderer *renderer) override;
        void update() override;
        void canDestruct();
        bool drawMode();
        ~DestructiblePlateform();
    private:
        bool canAnimate = false;
        bool canDraw = true;
        int tabAnimation[5] = {182, 200, 218, 236,254};//contient les différents srcRect.y
        //int tabAnimation3[4] = {62, 60, 60, 60};//ccontient les valeurs de srcrect.w
        int iteration = 0; 
        int actuelTimer = 0, afterTimer = 0;
};
#endif