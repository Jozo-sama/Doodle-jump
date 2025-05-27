#include "Game.h"

void Game:: init(){

    SDL_Init(SDL_INIT_VIDEO);//initialisation de la SDL
    
    window = SDL_CreateWindow("Doodle jump", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, SDL_WINDOW_SHOWN);//creation de la fenetre du jeu
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);//creation du rendu pour pouvoir afficher les images
    TTF_Init();//initalisation de SDLttf pour pouvoir afficher les textes

    icon = IMG_Load("Graphics/icon.png");//chargement de l'icone de la fenetre
    SDL_SetWindowIcon(window,icon);//affichage de l'icone de la fenetre

    //creation de la première plateforme
    plateforms.push_back(std::make_unique<GreenPlateform>(200,560));//on veut que la premiere plateform soit juste sous le doodle
    plateforms.back()->loadTexture(renderer);
    //chargement des textures
    doodle.loadTexture(renderer);//chargement des textures du doodle
    backgroundTexture = IMG_LoadTexture(renderer,"Graphics/background/background.png");//on cahrge la texture de l'arrière plan du jeu
    std::srand(std::time(0)); //initialise le rand pour pouvoir plus tard generer des nombres aleatoires
    while(foundMin() >= 0){//tant que la dernière plateforme n'est pas en dessous de 0 on continue de créer les plateformes
        createPlateform();//on creer de nouvelles plateformes
    }
    for(int i = 0; i < plateforms.size(); i++){
        plateforms[i]->loadTexture(renderer);
    }
    //ressort = std::make_unique<Ressort>(plateforms.back()->getRect()->x,plateforms.back()->getRect()->y);
    //ressort->loadTexture(renderer);
    //trampoline = std::make_unique<Trampoline>(plateforms.back()->getRect()->x,plateforms.back()->getRect()->y);
    //trampoline->loadTexture(renderer);
    //shield = std::make_unique<Shield>(plateforms.back()->getRect()->x,plateforms.back()->getRect()->y);
    //shield->loadTexture(renderer);
    //rocket = std::make_unique<Rocket>(plateforms.back()->getRect()->x,plateforms.back()->getRect()->y);
    //rocket->loadTexture(renderer);
    //hat = std::make_unique<Hat>(plateforms.back()->getRect()->x,plateforms.back()->getRect()->y);
    //hat->loadTexture(renderer);
    shoe = std::make_unique<Shoe>(plateforms.back()->getRect()->x,plateforms.back()->getRect()->y);
    shoe->loadTexture(renderer);

}

void Game::createPlateform(){
    int type = 0;//type plateforme a creer

    int x = rand() % (plateformYmaximalValue - plateformXminimalValue + 1) + plateformXminimalValue;//on generer l'abscise de la  plateform de facon aleatoire
    int y = foundMin() - spaceBetweenPlateform;//on soustrait l'espace entre les plateformes à la plateforme precedente
    switch(type){
        case 0:
            plateforms.push_back(std::make_unique<GreenPlateform>(x,y));
            plateforms.back()->loadTexture(renderer);
            break;
        case 1:
            plateforms.push_back(std::make_unique<BluePlateform>(x,y));
            plateforms.back()->loadTexture(renderer);
            break;
        case 2:
            plateforms.push_back(std::make_unique<WhitePlateform>(x,y));
            plateforms.back()->loadTexture(renderer);
            break;
        case 3:
            plateforms.push_back(std::make_unique<CassablePlateform>(x,y,false));
            plateforms.back()->loadTexture(renderer);
            break;
        case 4:
            plateforms.push_back(std::make_unique<CassablePlateform>(x,y,true));
            plateforms.back()->loadTexture(renderer);
            break;
        case 5://ici il faut trouver une solution
            plateforms.push_back(std::make_unique<GrayPlateform>(x,y));
            plateforms.back()->loadTexture(renderer);
            break;   
        case 6://les plateformes deplacables par le joueur
            plateforms.push_back(std::make_unique<MovePlateform>(x,y));
            plateforms.back()->loadTexture(renderer);
            break; 
        case 7://les plateformes qui balancent
            plateforms.push_back(std::make_unique<BalancingPlateform>(x,y));
            plateforms.back()->loadTexture(renderer);
            break; 
        case 8://les plateformes qui s'autodetruisent
            plateforms.push_back(std::make_unique<DestructiblePlateform>(x,y));
            plateforms.back()->loadTexture(renderer);
            break;
    }
}

int Game::foundMin(){
    int min = plateforms[0]->getRect()->y;//on initialise avec le premier element de la liste ou d'un tableau
    for(int i = 0; i < plateforms.size(); i++){//on verifie si dans les green plateforme que se trouve les plus petites plateformes
        if(plateforms[i]->getRect()->y < min){
            min = plateforms[i]->getRect()->y;
        }
    }
    return min;
}

void Game:: render(){
    SDL_RenderCopy(renderer,backgroundTexture,NULL,&backgroundRect);//affiche l'arrière plan
    doodle.draw(renderer);//on affiche le doodle
    for(int i = 0; i < plateforms.size(); i++){
        plateforms[i]->draw(renderer);
    }
    //ressort->draw(renderer);
    //trampoline->draw(renderer);
    //shield->draw(renderer);
    //rocket->draw(renderer);
    //hat->draw(renderer);
    shoe->draw(renderer);
    SDL_SetRenderDrawColor(renderer,255,0,0,255);
    SDL_RenderDrawLine(renderer,0,slideLine,WIDTH,slideLine);
    SDL_RenderPresent(renderer);
}

void Game::handleEvents(){
    while(SDL_PollEvent(&event)){
        switch(event.type){
            case SDL_KEYDOWN://cette technique rend les déplacements du joueur effectivement plus fluide
                pressed[event.key.keysym.sym] = true;//on enregistre dans notre dictionnaire la touche qui a été appuyée et sa valeur
                break;
            case SDL_KEYUP:
                pressed[event.key.keysym.sym] = false;//on enregistre la touche qui a été touche et sa valeur
                break;
            case SDL_MOUSEMOTION:
                for(int i = 0; i < plateforms.size(); i++){
                    MovePlateform* moveplateform = dynamic_cast<MovePlateform*>(plateforms[i].get());
                    if(moveplateform){
                        if(moveplateform->getOnMove() && moveplateform->getMoveable()){
                            //moveplateforms[i].moveX(event.motion.x);
                            //moveplateforms[i].moveY(event.motion.y);
                            moveplateform->getRect()->x = event.motion.x;
                            moveplateform->getRect()->y = event.motion.y;
                        }
                    }
                }
                break;
            case SDL_MOUSEBUTTONDOWN:
                if(event.button.button == SDL_BUTTON_LEFT){
                    for(int i = 0; i < plateforms.size(); i++){
                        MovePlateform* moveplateform = dynamic_cast<MovePlateform*>(plateforms[i].get());
                        if(moveplateform){
                            if(event.button.x > moveplateform->getRect()->x && event.button.x < moveplateform->getRect()->x + moveplateform->getRect()->w && event.button.y > moveplateform->getRect()->y && event.button.y < moveplateform->getRect()->y + moveplateform->getRect()->h && moveplateform->getMoveable()){
                                moveplateform->changeOnMove();
                                std::cout<<"cliquer down\n";
                            }
                        }
                    }
                }
                break;
            case SDL_MOUSEBUTTONUP:
                if(event.button.button == SDL_BUTTON_LEFT){
                    for(int i = 0; i < plateforms.size(); i++){
                        MovePlateform* moveplateform = dynamic_cast<MovePlateform*>(plateforms[i].get());
                        if(moveplateform){
                            if(moveplateform->getOnMove()){
                                moveplateform->changeOnMove();
                                moveplateform->changeMoveable();
                                std::cout<<"cliquer up\n";
                            }
                        }
                    }
                }
                break;
            case SDL_QUIT://lorsque l'utilisateur clique sur la croix, on quitte de le jeu
                running = false;
                break;
        }
    }
}

void Game::manageCollision(){
    for(int i = 0; i < plateforms.size();i++){
        if(SDL_HasIntersection(plateforms[i]->getRect(),doodle.getRect())){//on verifie si il y a eu une collision entre une plateform et le doodle dans ce cas on amorce le saut du doodle
            if(doodle.getYvelocity() >= 0){//on amorce le saut que lorsque le doodle est en train de descendre c'est à dire sa vitesse est positive
                switch (plateforms[i]->getPlateformType())
                {
                case 2:{
                    WhitePlateform* whiteplateform = dynamic_cast<WhitePlateform*>(plateforms[i].get());
                    if(whiteplateform){
                        if(whiteplateform->drawMode()){
                            doodle.jump();
                            doodle.recoveryDirection();
                            whiteplateform->changeCanDraw();
                        }
                    }
                    break;}
                case 3: {
                    CassablePlateform* cassableplateform = dynamic_cast<CassablePlateform*>(plateforms[i].get());
                    if(cassableplateform){
                        cassableplateform->beginAnimation();
                    }
                    break;}
                case 7:{
                    for(int j = 0; j < plateforms.size(); j++){
                        doodle.jump();
                        doodle.recoveryDirection();
                        BalancingPlateform* balancingplateform = dynamic_cast<BalancingPlateform*>(plateforms[j].get());
                        if(balancingplateform){
                            balancingplateform->slide();
                        }
                    }
                    break;}
                case 8:{
                    DestructiblePlateform* destructibleplateform = dynamic_cast<DestructiblePlateform*>(plateforms[i].get());
                    if(destructibleplateform){
                        if(destructibleplateform->drawMode()){
                            doodle.jump();
                            doodle.recoveryDirection();
                            destructibleplateform->canDestruct();
                        }
                    }
                    break;}
                default:
                    doodle.jump();
                    doodle.recoveryDirection();
                    break;
                }
            }
        }
    }
    /*if(SDL_HasIntersection(ressort->getRect(), doodle.getRect())){
        ressort->setCollide();//active le saut ressort
        doodle.jump3();
    }*/
    /*if(SDL_HasIntersection(trampoline->getRect(), doodle.getRect())){
        trampoline->setCollide();//active le saut ressort
        doodle.jump3();
    }*/
    /*if(SDL_HasIntersection(shield->getRect(), doodle.getRect())){
        doodle.activateItem("shield");
        shield->setCollide();
    }*/
    /*if(SDL_HasIntersection(rocket->getRect(), doodle.getRect())){
        doodle.activateItem("rocket");
        doodle.jump2("rocket");
        rocket->setCollide();
    }*/
    /*if(SDL_HasIntersection(hat->getRect(), doodle.getRect())){
        doodle.activateItem("hat");
        doodle.jump2("hat");
        hat->setCollide();
    }*/
    if(SDL_HasIntersection(shoe->getRect(), doodle.getRect())){
        doodle.activateItem("shoe");
        doodle.jump2("shoe");
        shoe->setCollide();
    }
    if(doodle.getRect()->y >=HEIGHT){
        running = false;
    }
}

void Game::slidePlateform(){
    //deja on verifie que le doodle est au dela de cette limite
    if(doodle.getRect()->y < slideLine && doodle.getYvelocity() < 0){//ici c'est bien et belle inferieur car l'origine de la fenetre c'est le coin superieur gauche de la fenetre
        int deltaY = slideLine - doodle.getRect()->y;
        score += deltaY;//on augmente le score
        // Fixe le doodle à la slideLine
        doodle.getRect()->y = slideLine;    
        for(int i = 0; i < plateforms.size();i++){
            plateforms[i]->moveY(deltaY);//on deplace le rect vers le bas
            GrayPlateform* grayplateform = dynamic_cast<GrayPlateform*>(plateforms[i].get());
            if(grayplateform){
                grayplateform->moveMinAndMax(deltaY);//ça c'est le cas pour la plateforme gris afin d'augmenter la valeur des limites
            }
        }
        //ressort->moveY(deltaY);
        //trampoline->moveY(deltaY);
        //shield->moveY(deltaY);
        //rocket->moveY(deltaY);
        //hat->moveY(deltaY);
        shoe->moveY(deltaY);
    }
    for(int i = plateforms.size() - 1; i > 0;i--){//lorsque la plateform est carrement en bas et quitter la fenetre
        if(plateforms[i]->getRect()->y >= HEIGHT){
            plateforms.erase(plateforms.begin()+i);//on supprimer la plateforme
            createPlateform();//on cree une nouvelle plateforme
        }
    }

}

void Game:: update(){
    while(running){//la boucle du jeu
        actuelTimer = SDL_GetTicks();//on recupere le temps actuel
        if(actuelTimer-afterGraphicTimer >= fps){//le timer du jeu
            render();//on affiche le rendu
            doodle.update();//on met à jour les mouvements verticales du doodle
            for(int i = 0; i < plateforms.size(); i++){
                plateforms[i]->update();//mise a jour des plateformes bleus
            }
            handleEvents();//gestion des appuis clavier
            manageCollision();//managons les collisions
            slidePlateform();//glisse les plateformes
            //  maintenant on va bouger le doodle
            if(pressed[SDLK_RIGHT] == true){
                doodle.moveRectX(10);//on bouge le doodle de 10px vers la droite
            }
            else if(pressed[SDLK_LEFT] == true){
                doodle.moveRectX(-10);//on bouge le doodle de 10px vers la gauche
            }
            if(pressed[SDLK_UP] == true){
                doodle.shoot();//on tire quand on appuie sur la touche directionnelle du haut
            }
            //mise a jour de la distance entre les plateformes
            if(score >= lastScoreStep + 1000){//a chaque fois que le score dépasse de 1000 donc est un multiple de 1000 on augmente la distance entre les plateformes
                spaceBetweenPlateform += 10; //le pas sera donc de 5p dans notre jeu
                if(spaceBetweenPlateform > maxSpaceBetweenPlateform){//il y a quand meme une distance maximale a ne pas depasse enfin de rendre le jeu hyper interessant
                    spaceBetweenPlateform = maxSpaceBetweenPlateform;
                }
                lastScoreStep += 1000;
            }
            afterGraphicTimer = actuelTimer;
        }
        
    }
}

void Game:: clean(){
    SDL_DestroyTexture(backgroundTexture);//on detruit la texture de l'arrière plan
    SDL_DestroyWindow(window);//detruit la fenetre
    SDL_DestroyRenderer(renderer);//detruit le rendu
    SDL_FreeSurface(icon);//detruit la surface
    SDL_Quit();//on quitte la SDL
}

