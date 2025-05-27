#include "Shield.h"
Shield::Shield(int x, int y){
    dstRect.x = x + 31 - dstRect.w/2;
    dstRect.y = y - dstRect.h;
}
void Shield::loadTexture(SDL_Renderer *renderer){
    texture = IMG_LoadTexture(renderer,"Graphics/default.png");
}

void Shield::draw(SDL_Renderer *renderer){
    if(!collide){
        SDL_RenderCopy(renderer,texture,&srcRect,&dstRect);
    }
}

void Shield::moveY(int dy){
    dstRect.y += dy;
}

void Shield::setCollide(){
    collide = true;
}

SDL_Rect* Shield::getRect(){
    return &dstRect;
}

Shield::~Shield(){
    SDL_DestroyTexture(texture);
}