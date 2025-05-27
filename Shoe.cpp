#include "Shoe.h"
Shoe::Shoe(int x, int y){
    dstRect.x = x + 31 - dstRect.w/2;
    dstRect.y = y - dstRect.h;
}
void Shoe::loadTexture(SDL_Renderer *renderer){
    texture = IMG_LoadTexture(renderer,"Graphics/default.png");
}

void Shoe::draw(SDL_Renderer *renderer){
    if(!collide){
        SDL_RenderCopy(renderer,texture,&srcRect,&dstRect);
    }
}

void Shoe::moveY(int dy){
    dstRect.y += dy;
}

void Shoe::setCollide(){
    collide = true;
}

SDL_Rect* Shoe::getRect(){
    return &dstRect;
}

Shoe::~Shoe(){
    SDL_DestroyTexture(texture);
}