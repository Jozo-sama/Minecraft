#ifndef GAME_H
#define GAME_H
#include <SDL.h>
#include <SDL_image.h>
#include "Constantes.h"
#include "Engine.h"
#include "Voxel.h"
#include "Camera.h"
#include <math.h>
#include <unordered_map>

    class Game{

        public:
            void init();
            void render();
            void update();
            void handleEvents();
            void clean();

            bool rayCast(int &index, glm::vec3 &norm);//algorithme qui trouve le point d'intersection entre un rayon et un cube
            bool pointInTriangle(glm::vec3 P,glm::vec3 A,glm::vec3 B,glm::vec3 C);//méthode permettant de vérifier qu'un point est dans un triangle
            void createNewVoxel(std::string blockTexture);//permet de créer un voxel avec la texture en question
            void deleteVoxel();//permet de supprimer un voxel qu'on vient de créer
        private:
            SDL_Window *window = nullptr;
            SDL_Renderer *renderer = nullptr;
            int  actuelTimer = 0, afterGraphicTimer = 0;
            bool running = true;
            SDL_Surface *icon = nullptr;
            SDL_Event event;
            SDL_Cursor *cursorHand = nullptr;
            SDL_Cursor *cursorArrow = nullptr;

            Engine *myEngine = nullptr;//mon moteur 3D
            Camera camera;//la camera du jeu
            SDL_Surface* BackgroundImageSurface = nullptr;//pointeur de type SDL_Surface pour l'image en arrière plan du jeu
            SDL_Rect BackgroundImageRect = {0, 0, WIDTH, HEIGHT};//le SDL_Rect pour l'image en arrière plan

            Object hand;
            Object castle;
            std::vector<Voxel*> voxels;//on crée notre vecteur de pointeur de voxel
            std::unordered_map<std::string, std::string> voxelTextures;
            float cubeSize = 2;

            //les quaternions pour la rotation de la caméra avec 
            int mouseX, mouseY;
            bool lockedMouse = false;
    };
#endif
