#ifndef ROCKET_H
#define ROCKET_H
#include <SDL.h>
#include <SDL_image.h>

class Rocket
{
public:
    Rocket(int x, int y);
    void loadTexture(SDL_Renderer *renderer);
    void draw(SDL_Renderer *renderer);
    void moveY(int dy);
    void setCollide();
    SDL_Rect* getRect();
    ~Rocket();
private:
    SDL_Rect srcRect = {196, 265, 28, 36};
    SDL_Rect dstRect = {0, 0, 28, 36};
    SDL_Texture *texture = nullptr;
    bool collide = false;
};
#endif