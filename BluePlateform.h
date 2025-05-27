#ifndef BLUEPLATEFORM_H
#define BLUEPLATEFORM_H
#include "Plateform.h"

class BluePlateform:public Plateform{
    public:
        BluePlateform(int x, int y);
        void draw(SDL_Renderer *renderer) override;
        void update() override;
        ~BluePlateform();
    private:
        int speed = 5;
};
#endif