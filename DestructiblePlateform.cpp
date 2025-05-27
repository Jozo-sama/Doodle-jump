#include "DestructiblePlateform.h"

DestructiblePlateform::DestructiblePlateform(int x, int y):Plateform(x,y,8){
    srcRect = {0,200,60,18};
    dstRect.w = 60;
}

void DestructiblePlateform::draw(SDL_Renderer *renderer){
    if(canDraw){
        if(canAnimate && iteration < 5){
            srcRect.y = tabAnimation[iteration];
            SDL_RenderCopy(renderer,texture,&srcRect,&dstRect);
        }
        else{
            SDL_RenderCopy(renderer,texture,&srcRect,&dstRect);
        }
    }
}

void DestructiblePlateform::update(){//on veut connaitre l'etat de la plateforme
    if(canAnimate){
        actuelTimer = SDL_GetTicks();
        if(actuelTimer - afterTimer > 60){
            iteration++;
            afterTimer = actuelTimer;
        }
    }
    if(iteration > 15){//c'est pour qu'il y ait un petit temps d'attente
        canDraw = false;
    }
}
void DestructiblePlateform::canDestruct(){
    canAnimate = true;
}

bool DestructiblePlateform::drawMode(){
    return canDraw;
}

DestructiblePlateform::~DestructiblePlateform(){
    SDL_DestroyTexture(texture);
}