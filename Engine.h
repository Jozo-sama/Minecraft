#ifndef ENGINE_H
#define ENGINE_H
#include "Object.h"
#include "Camera.h"
#include "Constantes.h"

    class Engine{
        public:
            Engine(SDL_Renderer* renderer);//le constructeur de la classe
            void drawObject(SDL_Renderer *renderer, Object& object, Camera& camera);//pour dessiner les objets 3D du moteur
            void clearScreenWithColor(Uint8 r, Uint8 g, Uint8 b, Uint8 a);//peint la fenêtre avec une couleur unie
            void clearScreenWithBackgroundImage(SDL_Renderer* renderer, SDL_Surface* backgroundImageSurface, SDL_Rect backgroundImageRect);//peint le framebuffer avec l'image en arrière plan
            Uint32 sample_texture(SDL_Surface* surface, float u, float v);//permet de recupérer l'uint32 qui correspond à la couleur d'un pixel situé à la position u et v dans la surface
            glm::vec4 intersectPlan(glm::vec3 n, glm::vec3 p ,glm::vec3 u, glm::vec3 insideVertice, float &t);//retourne un vec4 qui est le point d'intersection entre un plan et un droite
            void clippingFunction(std::vector<Triangle>& clippedTriangle, glm::vec3 normal, glm::vec3 plan_point, Triangle triangle);//assure la fonction de clipping du moteur
            void drawTexturedTriangle(SDL_Renderer *renderer, SDL_Surface* surface, glm::ivec4 v1, glm::ivec4 v2, glm::ivec4 v3,glm::vec3 u1, glm::vec3 u2, glm::vec3 u3);//fonction qui réalise la rastérisation en dessinant les triangles du jeu
            ~Engine();
        private:
            glm::mat4 projectionMatrix = glm::mat4(0.0f);//la matrice de projection mat[colonne][ligne]
        
            SDL_Texture* screenTexture; // La texture qui servira d'écran
            Uint32* frameBuffer;        // Le tableau de pixels (RAM)
            float* dephBuffer;         // Pour gérer la profondeur (Z-Buffer)

            SDL_PixelFormat* pixelFormat = nullptr;//on en a besoin pour créer les uint32 et créer les pixels
            std::vector <glm::vec3> clippingPlanNormales;//ce vector va contenir 6 vec3 qui vont contenir les informations necessaires à la formation des équations de plans
            std::vector <glm::vec3> clippingPlanPoints;//les points qui font partis des plans de coupure          
    };

#endif