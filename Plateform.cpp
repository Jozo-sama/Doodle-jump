#include "Plateform.h"

Plateform::Plateform(int x, int y, int type){
    dstRect.x = x;
    dstRect.y = y;
    plateformType = type;
}

void Plateform::loadTexture(SDL_Renderer *renderer){
    texture = IMG_LoadTexture(renderer,"Graphics/default.png");
}

SDL_Rect* Plateform::getRect(){
    return &dstRect;
}

void Plateform::moveY(int dy){
    dstRect.y += dy;
}

void Plateform::setRect(int x, int y){
    dstRect.x = x;
    dstRect.y = y;
}

int Plateform::getPlateformType(){
    return plateformType;
}

void Plateform::draw(SDL_Renderer *renderer){

}

void Plateform::update(){
    
}

Plateform::~Plateform(){
    
}