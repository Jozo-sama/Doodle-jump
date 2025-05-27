#ifndef MOVEPLATEFORM_H
#define MOVEPLATEFORM_H
#include "Plateform.h"

class MovePlateform:public Plateform{
    public:
        MovePlateform(int x, int y);
        void draw(SDL_Renderer *renderer) override;
        void update() override;
        bool getMoveable();
        bool getOnMove();
        bool getStopMove();
        void changeMoveable();
        void changeOnMove();
        void changeStopMove();
        void moveX(int dx);
        ~MovePlateform();
    private:
        bool moveable = true;
        bool onMove = false;
        bool stopMove = false;
};
#endif