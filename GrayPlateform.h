#ifndef GRAYPLATEFORM_H
#define GRAYPLATEFORM_H
#include "Plateform.h"

class GrayPlateform:public Plateform{
    public:
        GrayPlateform(int x, int y);
        void draw(SDL_Renderer *renderer) override;
        void update() override;
        void moveMinAndMax(int dy);//pour deplacer la ligne maximale et minimale que la plateforme ne doit pas depasser
        ~GrayPlateform();
    private:
        int speed = 2;
        int stop = 0;
        int max = 0, min = 0;
};
#endif