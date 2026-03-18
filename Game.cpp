#include "Game.h"

void Game:: init(){

    SDL_Init(SDL_INIT_VIDEO);
    
    window = SDL_CreateWindow("My 3D Engine", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, SDL_WINDOW_SHOWN);
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    icon = IMG_Load("Graphics/icon.jpg");
    SDL_SetWindowIcon(window,icon);

    //on crée les curseurs pour le jeu
    cursorArrow = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_ARROW);//curseur de type flèche
    cursorHand = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_HAND);//curseur de type main
    
    BackgroundImageSurface = IMG_Load("Graphics/skybox.png");
    
    myEngine = new Engine(renderer);
    camera.setPosition(0.0f, 0.0f, -10.0f);//on place notre camera à cette position
    
    //on va créer plusieurs cubes on garder les y à la même position et modifier les x et j
    for(int x = -2 ; x < 0; x+=2){
        for(int z = 8; z < 10; z+=2){
            voxels.push_back(new Voxel());
            glm::vec3 position {x, -8, z};
            voxels.back()->loadObjFile("Assets/Grass_block.obj");//on charge maintenant l'obj
            voxels.back()->loadSurface("Assets/grass_block.png");//c'est maintenant qu'il faut chargr les textures
            voxels.back()->setPosition(position);//on place le block à la bonne position
        }
    }

    //les textures pour les voxels
    voxelTextures.insert({"grass_block","Assets/grass_block.png"});
    voxelTextures.insert({"dirt_block","Assets/dirt_block.png"});
    voxelTextures.insert({"brick_block","Assets/brick_block.png"});
    voxelTextures.insert({"stone_block","Assets/stone_block.png"});
    
    hand.loadObjFile("Assets/arm.obj");
    hand.loadAllMeshTextures();
    //castle.loadObjFile("Assets/untitled.obj");
    //castle.loadAllMeshTextures();
    glm::vec3 position {0, 2, 8};
    hand.setPosition(position);

}

void Game:: render(){
    myEngine->clearScreenWithBackgroundImage(renderer, BackgroundImageSurface, BackgroundImageRect);
    //myEngine->clearScreenWithColor(0, 0, 0, 0);
    for(Voxel* voxel : voxels){
        myEngine->drawObject(renderer, *voxel, camera);
    }
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 0);
    SDL_Rect rect = {WIDTH/2 - 4, HEIGHT/2 - 4, 8, 8};
    SDL_RenderFillRect(renderer, &rect);
    //myEngine->drawObject(renderer, hand, camera);
    //myEngine->drawObject(renderer, castle, camera);
    SDL_RenderPresent(renderer);
}

void Game::handleEvents(){
    while(SDL_PollEvent(&event)){
        switch(event.type){
            case SDL_KEYDOWN:
                switch(event.key.keysym.sym){
                    case SDLK_SPACE:
                        createNewVoxel("grass_block");
                        break;
                    case SDLK_UP:
                        camera.moveY(-1);
                        break;
                    case SDLK_DOWN:
                        camera.moveY(1);
                        break;
                    case SDLK_RIGHT:
                        camera.moveX(1);
                        break;
                    case SDLK_LEFT:
                        camera.moveX(-1);
                        break;
                    case SDLK_z:
                        camera.moveZ(1);
                        break;
                    case SDLK_s:
                        camera.moveZ(-1);
                        break;
                    case SDLK_p:
                        deleteVoxel();
                        break;
                }
                break;
            case SDL_MOUSEMOTION:
                if(lockedMouse)
                    camera.mouseMove(event.motion.x, event.motion.y);//on appel la méthode chargé de mettre à jour la valeur de l'angle de rotation
                break;
            case SDL_MOUSEBUTTONDOWN:
                lockedMouse = true;
                camera.setupMousePosition(event.motion.x, event.motion.y);
                SDL_SetCursor(cursorHand);//on verouille la souris et elle prend la forme de la main
                break;
            case SDL_MOUSEBUTTONUP:
                lockedMouse = false;
                SDL_SetCursor(cursorArrow);//on remet le curseur de base la flèche
                break;
            case SDL_QUIT:
                running = false;
                break;
        }
    }
}

void Game:: update(){
    while(running){
        actuelTimer = SDL_GetTicks();
        if(actuelTimer-afterGraphicTimer >= FPS){
            render();
            afterGraphicTimer = actuelTimer;
        } 
        handleEvents();  
    }
}

void Game:: clean(){
    delete myEngine;//tout objet créé avec new doit être détruit avec delete
    for(Voxel* voxel : voxels){
        delete(voxel);
    }
    SDL_FreeCursor(cursorHand);//libère la mémoire allouée pour la manipulation du curseur
    SDL_FreeCursor(cursorArrow);//libère la mémoire allouée pour la manipulation du curseur
    SDL_FreeSurface(BackgroundImageSurface);
    SDL_DestroyWindow(window);
    SDL_DestroyRenderer(renderer);
    SDL_FreeSurface(icon);
    SDL_Quit();
}

void Game :: createNewVoxel(std::string blockTexture){
    int index = 0;
    glm::vec3 normal = {-1.0f, -1.0f, -1.0f};
    if(rayCast(index,normal)){
        voxels.push_back(new Voxel());//on commence d'abord par créer un nouveau voxel qu'on ajoute à notre worlds
        voxels.back()->loadObjFile("Assets/Grass_block.obj");//on charge le fichier obj
        voxels.back()->loadSurface(voxelTextures.at(blockTexture));//et on charge la texture en question
        voxels.back()->setPosition(voxels[index]->getPosition() + normal * cubeSize);//on place le cube au bon endroit en sommant la position du cube ou il y a eu la collision et sa normale our inquider la direction qu'il regarde
    }
}

void Game :: deleteVoxel(){
    int index = 0;
    glm::vec3 normal = {-1.0f, -1.0f, -1.0f};
    if(rayCast(index,normal)){//maintenant que j'ai la position de l'objet je vais le supprimer
       for(int i = voxels.size() - 1; i >= 0; i--){//on parcourt la boucle dans le sens contraire
            if(i == index){
                voxels.erase(voxels.begin() + index);
            }
       }
    }
}

bool Game :: pointInTriangle(glm::vec3 P,glm::vec3 A,glm::vec3 B,glm::vec3 C){
    float w1 = (A.x * (C.y - A.y) + (P.y - A.y) * (C.x - A.x) - P.x * (C.y - A.y)) / ((B.y - A.y) * (C.x - A.x) - (B.x - A.x) * (C.y - A.y));
    float w2 = (P.y - A.y - w1 * (B.y - A.y)) / (C.y - A.y);

    if(w1 >= 0 && w2 >= 0 && (w1 +w2) <= 1){//si cette condition est respectée c'est que le point est dans le triangle 
        return true;
    }
    else{
        return false;
    }
}

bool Game :: rayCast(int &index, glm::vec3 &norm){
    glm::vec3 cameraPosition = {0.0f, 0.0f, 0.0f};//la caméra est toujours dans à l'origine du repère
    glm::vec3 cameraDirection = {0.0f, 0.0f, 1.0f};//le vecteur directeur, la direction vers laquelle regarde la caméra, elle est dirigé vers l'avant
    glm::vec3 intersectVertice = {9999.0f, 9999.0f, 9999.0f};//le point d'intersection entre la ligne et le plan
    glm::vec3 normal = {0.0f, 0.0f, 0.0f};
    int voxelFound = -1;//par défaut cette valeur est négative pour dire qu'on n'a pas trouver de voxel ayant une intersection avec le rayon
    for(int i = 0; i < voxels.size(); i++){
        for(Mesh& mesh : voxels[i]->getMesh()){
            for(Triangle& ter : mesh.getTriangles()){//on va maintenant parcourir chaque triangle de chaque objet
                glm::mat4 view = camera.getView();//on recupère la matrice view appliqué aux objets
                Triangle triangle;//le triangle qui va subir les transformations de la matrice view
                triangle.vertices[0] = view * ter.vertices[0];
                triangle.vertices[1] = view * ter.vertices[1];
                triangle.vertices[2] = view * ter.vertices[2];
                //on va calculer la normale à chaque triangle
                normal = glm::normalize(glm::cross(glm::vec3(triangle.vertices[1] - triangle.vertices[0]), glm::vec3(triangle.vertices[2] - triangle.vertices[0])));//je calcule la normale de chaque
                if(glm::dot(normal, cameraDirection) < 0){//cela permet d'eviter les plans perpendiculaires et les faces arrières des objets
                    float d = - glm::dot(normal, glm::vec3(triangle.vertices[0]));//on détermine d de l'équation du plan ax+by+cz+ d car d = dot(n,p)
	                float t = -(glm::dot(normal,cameraPosition) + d) / (glm::dot(normal, cameraDirection));
                    if( t > 0){//on supprime le cas ou l'intersection a lieu derrière la caméra
                        //on comparer les valeurs de l'ancienne intersect avec la nouvelle pour s'assurer qu'on prend l'intersection la plus proche de la caméra
                        if(cameraPosition.z + t * cameraDirection.z < intersectVertice.z){//si le z est plus petit alors
                            glm::vec3 verticeToCheck = cameraPosition + t * cameraDirection;//un vertice candidat que je vais vérifier si ce point est dans le triangle
                            //vérifions maintenant si le point est situé à l'intérieur du triangle
                            if(pointInTriangle(verticeToCheck, triangle.vertices[0],triangle.vertices[1],triangle.vertices[2])){
                                //le point d'intersection est dans notre triangle alors on a trouvé le voxel en question dans notre vecteur de voxels
                                voxelFound = i;//on garde donc la position de ce voxel pour pouvoir plus tard recupérér sa position réélle
                                intersectVertice = cameraPosition + t * cameraDirection;//j'ai maintenant le point d'intersection
                                index = i;//
                                norm = glm::normalize(glm::cross(glm::vec3(ter.vertices[1] - ter.vertices[0]), glm::vec3(ter.vertices[2] - ter.vertices[0])));//je calcule la normale de chaque
                            }
                        } 
                    }
                }
            }
        }
    }
    //on a maintenant fini et on a peut être trouvé ou non le voxel en question
    if(voxelFound >= 0){//ça veut dire qu'on a trouvé le point
        //std::cout<<"on a trouvé le bloc : "<<voxels[voxelFound]->getPosition().x<<" "<<voxels[voxelFound]->getPosition().y<<" "<<voxels[voxelFound]->getPosition().z<<"\n";
        return true;
    }
    else{
        //std::cout<<"on a pas trouvé ce point\n";
        return false;
    }
}