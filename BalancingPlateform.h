#ifndef BALANCINGPLATEFORM_H
#define BALANCINGPLATEFORM_H
#include "Plateform.h"

class BalancingPlateform:public Plateform{
    public:
        BalancingPlateform(int x, int y);
        void draw(SDL_Renderer *renderer) override;
        void update() override;
        void slide();
        ~BalancingPlateform();
    private:
        bool canAccelaration = false;
        float xvelocity = 0;//une vitesse de px
        float acceleration = 0.4;
        float xImpulsion = -12;
        int dx = 0;
        int actualTimer = 0, afterTimer = 0;

};
#endif