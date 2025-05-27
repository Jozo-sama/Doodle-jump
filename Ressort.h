#ifndef RESSORT_H
#define RESSORT_H
#include <SDL.h>
#include <SDL_image.h>

class Ressort
{
public:
    Ressort(int x, int y);
    void loadTexture(SDL_Renderer *renderer);
    void draw(SDL_Renderer *renderer);
    void moveY(int dy);
    void update();
    void setCollide();
    SDL_Rect* getRect();
    ~Ressort();
private:
    SDL_Rect srcRect = {400, 92, 20, 17};
    SDL_Rect dstRect = {0, 0, 20, 17};
    SDL_Texture *texture = nullptr;
    bool collide = false;
};
#endif