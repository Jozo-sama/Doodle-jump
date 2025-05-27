#ifndef SHOE_H
#define SHOE_H
#include <SDL.h>
#include <SDL_image.h>

class Shoe
{
public:
    Shoe(int x, int y);
    void loadTexture(SDL_Renderer *renderer);
    void draw(SDL_Renderer *renderer);
    void moveY(int dy);
    void setCollide();
    SDL_Rect* getRect();
    ~Shoe();
private:
    SDL_Rect srcRect = {295, 235, 33, 16};
    SDL_Rect dstRect = {0, 0, 33, 16};
    SDL_Texture *texture = nullptr;
    bool collide = false;
};
#endif