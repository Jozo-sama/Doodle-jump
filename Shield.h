#ifndef SHIELD_H
#define SHIELD_H
#include <SDL.h>
#include <SDL_image.h>

class Shield
{
public:
    Shield(int x, int y);
    void loadTexture(SDL_Renderer *renderer);
    void draw(SDL_Renderer *renderer);
    void moveY(int dy);
    void setCollide();
    SDL_Rect* getRect();
    ~Shield();
private:
    SDL_Rect srcRect = {232, 304, 37, 35};
    SDL_Rect dstRect = {0, 0, 37, 35};
    SDL_Texture *texture = nullptr;
    bool collide = false;
};
#endif