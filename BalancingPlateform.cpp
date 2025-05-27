#include "BalancingPlateform.h"

BalancingPlateform::BalancingPlateform(int x, int y):Plateform(x,y,7){
    srcRect = {0,182,68,18};
}

void BalancingPlateform::draw(SDL_Renderer *renderer){
    SDL_RenderCopy(renderer,texture,&srcRect,&dstRect);
}
void BalancingPlateform::slide(){
    //on va diviser la fenetre en 2 ceux inferieur à 50 et ceux superieur à 50
    if(dstRect.x < 200){
        xImpulsion = 12;
        acceleration = -0.4;        
    }
    else{
        xImpulsion = -12;
        acceleration = 0.4;
    }
    xvelocity = xImpulsion; 
    canAccelaration = true;
}

void BalancingPlateform::update(){//on veut connaitre l'etat de la plateforme
    if(canAccelaration){
        dstRect.x += xvelocity;
        xvelocity += acceleration;
    }
    if(xvelocity >= 0 && xImpulsion == -12){
        canAccelaration = false;
    }
    else if(xvelocity <= 0 && xImpulsion == 12){
        canAccelaration = false;
    }

    if(!canAccelaration){//cette pour faire vibrer la plateforme
        actualTimer = SDL_GetTicks();
        if(actualTimer - afterTimer > 220){
            dstRect.x += dx;
            if(dx > 0)
                dx = -2;
            else 
                dx = 2;
            afterTimer = actualTimer;
        }
    }
}

BalancingPlateform::~BalancingPlateform(){
    SDL_DestroyTexture(texture);
}