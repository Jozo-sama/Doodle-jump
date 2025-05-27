#include "Ressort.h"
Ressort::Ressort(int x, int y){
    dstRect.x = x + 31 - dstRect.w/2;
    dstRect.y = y - dstRect.h;
}
void Ressort::loadTexture(SDL_Renderer *renderer){
    texture = IMG_LoadTexture(renderer,"Graphics/default.png");
}

void Ressort::draw(SDL_Renderer *renderer){
    if(!collide){
        srcRect.y = 92;
        srcRect.h = 18;
        dstRect.h = 18;
        SDL_RenderCopy(renderer,texture,&srcRect,&dstRect);
    }
    else{
        srcRect.y = 112;
        srcRect.h = 34;
        dstRect.h = 34;
        SDL_RenderCopy(renderer,texture,&srcRect,&dstRect);
    }
}

void Ressort::update(){

}

void Ressort::moveY(int dy){
    dstRect.y += dy;
}

void Ressort::setCollide(){
    collide = true;
    dstRect.y -= 2;
}

SDL_Rect* Ressort::getRect(){
    return &dstRect;
}

Ressort::~Ressort(){
    SDL_DestroyTexture(texture);
}
