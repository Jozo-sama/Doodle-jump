#include "Monster.h"

Monster::Monster(){

}

void Monster::loadTexture(SDL_Renderer *renderer){
    texture = IMG_LoadTexture(renderer, "Graphics/default.png");//on charge la texture des monstres
}

void Monster::update(){

}

void Monster::draw(SDL_Renderer *renderer){
    
}

Monster::~Monster(){
    SDL_DestroyTexture(texture);
}