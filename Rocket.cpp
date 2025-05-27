#include "Rocket.h"
Rocket::Rocket(int x, int y){
    dstRect.x = x + 31 - dstRect.w/2;
    dstRect.y = y - dstRect.h;
}
void Rocket::loadTexture(SDL_Renderer *renderer){
    texture = IMG_LoadTexture(renderer,"Graphics/default.png");
}

void Rocket::draw(SDL_Renderer *renderer){
    if(!collide){
        SDL_RenderCopy(renderer,texture,&srcRect,&dstRect);
    }
}

void Rocket::moveY(int dy){
    dstRect.y += dy;
}

void Rocket::setCollide(){
    collide = true;
}

SDL_Rect* Rocket::getRect(){
    return &dstRect;
}

Rocket::~Rocket(){
    SDL_DestroyTexture(texture);
}