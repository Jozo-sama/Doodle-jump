#include "BluePlateform.h"

BluePlateform::BluePlateform(int x, int y):Plateform(x,y,1){
    srcRect = {0,18,62,18};
    int nbr = rand()% 100;
    if(nbr < 50){
        speed = -5;
    }
    else{
        speed = 5;
    }
}

void BluePlateform::draw(SDL_Renderer *renderer){
    SDL_RenderCopy(renderer,texture,&srcRect,&dstRect);
}

void BluePlateform::update(){
    dstRect.x += speed;
    if(dstRect.x >= 400-dstRect.w){
        speed = -5;
    }
    else if(dstRect.x <= 0){
        speed = 5;
    }
}

BluePlateform::~BluePlateform(){
    SDL_DestroyTexture(texture);
    std::cout<<"destruction bleu\n";
}