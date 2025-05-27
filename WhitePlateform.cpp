#include "WhitePlateform.h"

WhitePlateform::WhitePlateform(int x, int y):Plateform(x,y,2){
    srcRect = {0,54,68,18};
}

void WhitePlateform::draw(SDL_Renderer *renderer){
    if(canDraw)
        SDL_RenderCopy(renderer,texture,&srcRect,&dstRect);
}
void WhitePlateform::changeCanDraw(){
    canDraw = false;//on change l'etat de la plateforme
}

bool WhitePlateform::drawMode(){//on veut connaitre l'etat de la plateforme
    return canDraw;
}

WhitePlateform::~WhitePlateform(){
    SDL_DestroyTexture(texture);
}