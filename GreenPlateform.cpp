#include "GreenPlateform.h"

GreenPlateform::GreenPlateform(int x, int y):Plateform(x,y,0){
    srcRect = {0,0,62,18};
}

void GreenPlateform::draw(SDL_Renderer *renderer){
    SDL_RenderCopy(renderer,texture,&srcRect,&dstRect);
}

GreenPlateform::~GreenPlateform(){
    SDL_DestroyTexture(texture);
}