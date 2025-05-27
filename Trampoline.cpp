#include "Trampoline.h"
Trampoline::Trampoline(int x, int y){
    dstRect.x = x + 31 - dstRect.w/2;
    dstRect.y = y - dstRect.h;
}
void Trampoline::loadTexture(SDL_Renderer *renderer){
    texture = IMG_LoadTexture(renderer,"Graphics/default.png");
}

void Trampoline::draw(SDL_Renderer *renderer){
    if(!collide){
        srcRect.y = tabAnimation2[1];
        srcRect.x = tabAnimation[1];
        srcRect.h = tabAnimation3[1];
        dstRect.h = tabAnimation3[1];
        SDL_RenderCopy(renderer,texture,&srcRect,&dstRect);
    }
    else{
        srcRect.y = tabAnimation2[iteration];
        srcRect.x = tabAnimation[iteration];
        srcRect.h = tabAnimation3[iteration];
        dstRect.h = tabAnimation3[iteration];
        SDL_RenderCopy(renderer,texture,&srcRect,&dstRect);
    }
    
}

void Trampoline::update(){
    actuelTimer = SDL_GetTicks();
    if(actuelTimer - afterTimer >= 60){
        if(collide && iteration < 3){
            iteration++;
        }
        afterTimer = actuelTimer;
    }
}

void Trampoline::moveY(int dy){
    dstRect.y += dy;
}

void Trampoline::setCollide(){
    collide = true;
    iteration = 0;
}

SDL_Rect* Trampoline::getRect(){
    return &dstRect;
}

Trampoline::~Trampoline(){
    SDL_DestroyTexture(texture);
}