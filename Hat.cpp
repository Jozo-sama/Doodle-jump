#include "Hat.h"
Hat::Hat(int x, int y){
    dstRect.x = x + 31 - dstRect.w/2;
    dstRect.y = y - dstRect.h;
}
void Hat::loadTexture(SDL_Renderer *renderer){
    texture = IMG_LoadTexture(renderer,"Graphics/default.png");
}

void Hat::draw(SDL_Renderer *renderer){
    if(!collide){
        SDL_RenderCopy(renderer,texture,&srcRect,&dstRect);
    }
}

void Hat::moveY(int dy){
    dstRect.y += dy;
}

void Hat::setCollide(){
    collide = true;
}

SDL_Rect* Hat::getRect(){
    return &dstRect;
}

Hat::~Hat(){
    SDL_DestroyTexture(texture);
}