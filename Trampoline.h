#ifndef TRAMPOLINE_H
#define TRAMPOLINE_H
#include <SDL.h>
#include <SDL_image.h>

class Trampoline{
public:
    Trampoline(int x, int y);
    void loadTexture(SDL_Renderer *renderer);
    void draw(SDL_Renderer *renderer);
    void moveY(int dy);
    void update();
    void setCollide();
    SDL_Rect* getRect();
    ~Trampoline();
private:
    SDL_Rect srcRect = {0, 0, 40, 15};
    SDL_Rect dstRect = {0, 0, 40, 15};
    SDL_Texture *texture = nullptr;
    bool collide = false;
    int iteration = 0;
    int tabAnimation[3] = {472,185,145};//ca c'est pour le x
    int tabAnimation2[3] = {52,96,94};//ca pour la y
    int tabAnimation3[3] = {15, 15, 18};//ca pour le height
    int actuelTimer = 0, afterTimer = 0;
};
#endif