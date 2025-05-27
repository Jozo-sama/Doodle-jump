#include "MovePlateform.h"

MovePlateform::MovePlateform(int x, int y):Plateform(x,y,6){
    srcRect = {400,458,110,44};
    dstRect.w = 90;
    dstRect.h = 44;
    
}

void MovePlateform::draw(SDL_Renderer *renderer){
    if(moveable && !onMove){
        SDL_RenderCopy(renderer,texture,&srcRect,&dstRect);
    }
    else if(moveable && onMove){
        srcRect = {400,300,110,104};
        dstRect.w = 110;
        dstRect.h = 104;
        SDL_RenderCopy(renderer,texture,&srcRect,&dstRect);
    }
    else if(!moveable && !onMove){
        srcRect = {0,0,62,18};
        dstRect.w = 62;
        dstRect.h = 18;
        SDL_RenderCopy(renderer,texture,&srcRect,&dstRect);
    }
    
}

void MovePlateform::update(){
    
    
}

bool MovePlateform::getMoveable(){
    return moveable;
}

bool MovePlateform::getOnMove(){
    return onMove;
}

bool MovePlateform::getStopMove(){
    return stopMove;
}

void MovePlateform::changeMoveable(){
    moveable = false;
}

void MovePlateform::changeOnMove(){
    if(onMove)
        onMove = false;
    else
        onMove = true;
}

void MovePlateform::changeStopMove(){
    stopMove = false;
}

void MovePlateform::moveX(int dx){
    dstRect.x += dx;
}

MovePlateform::~MovePlateform(){
    SDL_DestroyTexture(texture);
    std::cout<<"destruction de moveplateform\n";
}