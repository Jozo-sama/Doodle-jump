#include "GrayPlateform.h"

GrayPlateform::GrayPlateform(int x, int y):Plateform(x,y,5){
    srcRect = {0,36,62,18};
    int nbr = rand()% 100;
    if(nbr < 50){
        speed = -2;
    }
    else{
        speed = 2;
    }
    min = dstRect.y - 60;
    max = dstRect.y + 60;
}

void GrayPlateform::draw(SDL_Renderer *renderer){
    SDL_RenderCopy(renderer,texture,&srcRect,&dstRect);
}

void GrayPlateform::update(){
    dstRect.y += speed;
    if(dstRect.y < min){
        speed = 2;
    }
    else if(dstRect.y > max){
        speed = -2;
    }
    
}
void GrayPlateform::moveMinAndMax(int dy){
    min += dy;
    max += dy;
}

GrayPlateform::~GrayPlateform(){
    SDL_DestroyTexture(texture);
}