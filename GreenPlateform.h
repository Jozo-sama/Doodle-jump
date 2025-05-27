#ifndef GREENPLATEFORM_H
#define GREENPLATEFORM_H
#include "Plateform.h"

class GreenPlateform:public Plateform{
    public:
        GreenPlateform(int x, int y);
        void draw(SDL_Renderer *renderer) override;
        ~GreenPlateform();
};
#endif