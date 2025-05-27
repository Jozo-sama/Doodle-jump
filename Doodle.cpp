#include "Doodle.h"

Doodle::Doodle(){

}

void Doodle::loadTexture(SDL_Renderer *renderer){
    rightTexture = IMG_LoadTexture(renderer, "Graphics/body/right.png");
    leftTexture = IMG_LoadTexture(renderer, "Graphics/body/left.png");
    shootTexture = IMG_LoadTexture(renderer, "Graphics/body/shoot.png");
    rightJumpTexture = IMG_LoadTexture(renderer, "Graphics/body/right_jump.png");
    leftJumpTexture = IMG_LoadTexture(renderer, "Graphics/body/left_jump.png");
    shootJumpTexture = IMG_LoadTexture(renderer, "Graphics/body/shoot_jump.png");
    rocketTexture = IMG_LoadTexture(renderer, "Graphics/jetpack.png");
    hatTexture = IMG_LoadTexture(renderer, "Graphics/hat.png");
    shoeTexture = IMG_LoadTexture(renderer,"Graphics/shoe.png");
    shieldTexture = IMG_LoadTexture(renderer,"Graphics/shield.png");
}

void Doodle::draw(SDL_Renderer *renderer){
    if(Yvelocity <= -8){//quand le doodle remonte, et -8 pour avoir une belle transition de saut quand les pieds du doodle s'étire
        switch (direction)
        {
        case 'R':
            SDL_RenderCopy(renderer,rightJumpTexture,NULL,&rect);
            break;
        case 'L':
            SDL_RenderCopy(renderer,leftJumpTexture,NULL,&rect);
            break;
        case 'U':
            SDL_RenderCopy(renderer,shootJumpTexture,NULL,&rect);
            break;
        }
    }
    else{
        switch (direction)
        {
        case 'R':
            SDL_RenderCopy(renderer,rightTexture,NULL,&rect);
            break;
        case 'L':
            SDL_RenderCopy(renderer,leftTexture,NULL,&rect);
            break;
        case 'U':
            SDL_RenderCopy(renderer,shootTexture,NULL,&rect);
            break;
        }
    }
    if(rocketIsActivated){//on affiche la fusée si le joueur la prise
        rocketDstRect.x = rect.x + rect.w/2 + 5;//pour bien placer la fusée derrière le dos du doodle
        rocketDstRect.y = rect.y + 20;//pour bien placer la fusée derrière le dos du doodle
        SDL_RenderCopy(renderer,rocketTexture,&rocketSrcRect,&rocketDstRect);
        direction = 'L';//je ne peux pas dessiner la fusée à gauche ou a droite du doodle je vais donc prendre uniquement le cas ou la fusée est à droite
    }
    if(hatIsActivated){
        hatDstRect.x = rect.x + rect.w/2 -hatDstRect.w/2;//bien placé le chapeau au dessus du doodle
        hatDstRect.y = rect.y - 5;//bien placé le chapeau au dessus du dooddle
        SDL_RenderCopy(renderer,hatTexture,&hatSrcRect,&hatDstRect);
    }
    if(shoeIsActivated){
        
        if(direction == 'L'){
            shoeDstRect.x = rect.x + 15;
        }
        else if(direction == 'R'){
            shoeDstRect.x = rect.x + 17;
        }
        shoeDstRect.y = rect.y + rect.h -5;
        SDL_RenderCopy(renderer,shoeTexture,&shoeSrcRect,&shoeDstRect);
    }
    if(shieldIsActivated){
        shiedDstRect.x = rect.x;
        shiedDstRect.y = rect.y;
        SDL_RenderCopy(renderer,shieldTexture,NULL,&shiedDstRect);
    }
}

void Doodle::update(){//max est la ligne maximale que le doodle ne doit jamais depassé
    Yvelocity += gravity;//on ajoute toujours la gravite à la vitesse
    rect.y += Yvelocity;//on deplace verticalement le doodle
    if(rect.x > 400-rect.w){//c'est pour deplacer le doodle vers l'autre cote de la fenetre
        rect.x = 0;
    }
    else if(rect.x < 0){//c'est pour deplacer le doodle vers le cote droit de la fenetre
        rect.x = 400-rect.w;
    }
    actualTimer = SDL_GetTicks();
    if(actualTimer - afterTimer > 60){//le timer pour la gestion des animations
        if(rocketIsActivated){//le cas ou le doodle a pris la fusée
            rocketSrcRect.x = (rocketAnimation % 4) * rocketSrcRect.w;
            rocketSrcRect.y = (rocketAnimation / 4) * rocketSrcRect.h;
            if(rocketAnimation > 9){//si on depasse cette valeur on arrête de dessiner la fusée
                rocketIsActivated = false;
            }
            rocketAnimation++;//on incrémente cette valeur pour continuer la simulation
            if(rocketAnimation > 5 && Yvelocity < 0){//c'est pour continuer l'animation de la fusée avec les image du milieu tant que le doodle n'est pas en train de tomber
                rocketAnimation = 3;
            }
        }
        if(hatIsActivated){//dans le cas ou on peut afficher et animer le chapeau
            hatSrcRect.x = (hatAnimation % 2) * hatSrcRect.w;
            hatSrcRect.y = (hatAnimation / 2) * hatSrcRect.h;
            if(hatAnimation > 3){//pour boucler l'animation du jeu
                hatAnimation = 1;
            }
            hatAnimation++;
            if(Yvelocity > 0){
                hatIsActivated = false;//on arrête l'animation
            }
        }
        if(shoeIsActivated){
            shoeSrcRect.x = (shoeAnimation % 2) * shoeSrcRect.w;
            shoeSrcRect.y = (shoeAnimation / 2) * shoeSrcRect.h;
            if(shoeAnimation < 4)
                shoeAnimation++;
            shoeUseTimer -= 60;
        }
        if(shieldIsActivated){
            shieldUseTimer -= 60;
        }
        afterTimer = actualTimer;
    }
    if(shoeUseTimer <= 0){
        shoeIsActivated = false;
    }
    if(shieldUseTimer <= 0){
        shieldIsActivated = false;
    }
}

void Doodle::jump(){//on fera appel à cette methode en cas de collision avec une plateform
    //pour le saut, on fera juste
    if(shoeIsActivated){
        Yvelocity = ShoeImpulsion;
        shoeAnimation = 0;
    }
    else{
        Yvelocity = impulsion;
    }
}

void Doodle::jump3(){
    Yvelocity = ShoeImpulsion;//le ressort provoque un saut de type shoe saut
}

SDL_Rect* Doodle::getRect(){
    return &rect;
}

void Doodle::moveRectX(int dx){
    if(dx < 0){
        direction = 'L';//si dx est negatif cela entraine un deplacement vers la gauche
    }
    else{
        direction = 'R';//si dx est positif cela entraine un deplacement vers la droite
    }
    rect.x += dx;
    pastDirection = direction;//on fait pour les directions vers la gauche et la droite
}
float Doodle::getYvelocity(){
    return Yvelocity;
}

void Doodle::shoot(){
    if(direction != 'U')//on ne fait ça que lorsque le doodle n'a pas encore sauté
        pastDirection = direction;//on stocke la direction precedente avant de modifier le prochain
    direction = 'U';//direction vers le haut
}
void Doodle::recoveryDirection(){
    direction = pastDirection;//on revient a la direction d'avant le saut
}

void Doodle::activateItem(std::string item){
    if(item == "rocket"){
        rocketIsActivated = true;
    }
    if(item == "hat"){
        hatIsActivated = true;
    }
    if(item == "shoe"){
        shoeIsActivated = true;
    }
    if(item == "shield"){
        shieldIsActivated = true;
    }
}

void Doodle::jump2(std::string type){
    if(type == "rocket"){
        Yvelocity = rocketImpulsion;
    }
    if(type =="hat"){
        Yvelocity = hatImpulsion;
    }
    if(type =="shoe"){
        Yvelocity = ShoeImpulsion;
    }
}

Doodle::~Doodle(){
    SDL_DestroyTexture(rightTexture);
    SDL_DestroyTexture(leftTexture);
    SDL_DestroyTexture(shootTexture);
    SDL_DestroyTexture(rightJumpTexture);
    SDL_DestroyTexture(leftJumpTexture);
    SDL_DestroyTexture(shootJumpTexture);
    SDL_DestroyTexture(rocketTexture);
    SDL_DestroyTexture(hatTexture);
    SDL_DestroyTexture(shoeTexture);
    SDL_DestroyTexture(shieldTexture);
}