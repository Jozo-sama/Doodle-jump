#include "CassablePlateform.h"

CassablePlateform::CassablePlateform(int x, int y, bool move):Plateform(x,y,3){
    srcRect = {0,72,62,18};
    canMoveX = move;
}

void CassablePlateform::draw(SDL_Renderer *renderer){
    if(!canMoveY){
        SDL_RenderCopy(renderer,texture,&srcRect,&dstRect);
    }
    else if(canMoveY && iteration < 4){//ici on va dessiner l'animation
        srcRect.y = tabAnimation[iteration];
        srcRect.h = tabAnimation2[iteration];
        srcRect.w = tabAnimation3[iteration];
        dstRect.h = tabAnimation2[iteration];
        dstRect.w = tabAnimation3[iteration];
        SDL_RenderCopy(renderer,texture,&srcRect,&dstRect);
        actuelTimer = SDL_GetTicks();
        if(actuelTimer - afterTimer > 60){
            iteration++;
            afterTimer = actuelTimer;
        }
    }
    else{//ici plus besoin de se compliquer la vie quand on a la bonne image finale à afficher
        SDL_RenderCopy(renderer,texture,&srcRect,&dstRect);
    }    
}
void CassablePlateform::beginAnimation(){
    canMoveY = true;//on change l'etat de la plateforme
}

void CassablePlateform::update(){//on veut connaitre l'etat de la plateforme
    if(canMoveY){
        dstRect.y += yVelocity;//on deplace vers le bas
    }
    if(!canMoveY && canMoveX){
        dstRect.x += xVelocity;
    }
    if(dstRect.x > 400-dstRect.w){
        xVelocity = -5;
    }
    else if(dstRect.x < 0){
        xVelocity = 5;
    }
}

CassablePlateform::~CassablePlateform(){
    SDL_DestroyTexture(texture);
}