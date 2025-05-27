#ifndef HAT_H
#define HAT_H
#include <SDL.h>
#include <SDL_image.h>

class Hat
{
public:
    Hat(int x, int y);
    void loadTexture(SDL_Renderer *renderer);
    void draw(SDL_Renderer *renderer);
    void moveY(int dy);
    void setCollide();
    SDL_Rect* getRect();
    ~Hat();
private:
    SDL_Rect srcRect = {328, 235, 34, 18};
    SDL_Rect dstRect = {0, 0, 34, 18};
    SDL_Texture *texture = nullptr;
    bool collide = false;
};
#endif