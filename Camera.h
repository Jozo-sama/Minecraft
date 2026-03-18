#ifndef CAMERA_H
#define CAMERA_H
#include "glm/vec3.hpp"
#include "glm/mat4x4.hpp"
#include "glm/glm.hpp"
#include <glm/gtc/matrix_transform.hpp>
#include "Quaternion.h"
#include "Constantes.h"

    class Camera{
        public:
            Camera();//constructeur de la classe
            void setPosition(float x, float y, float z);//permet de placer la matrice de la caméra à une position bien précise
            glm::mat4 getView();//cette fonction va retourner la matrice de view à appliquer à notre monde
            void moveX(float x);//cette fonction permet de déplacer la caméra suivant x
            void moveY(float y);//permet de déplacer la caméra suivant Y
            void moveZ(float z);//permet de déplacer la caméra suivant z
            void rotateX(float angle);//faire tourner la caméra suivant x
            void rotateY(float angle);//faire tourner la caméra selon Y
            void mouseMove(int x, int y);
            void setupMousePosition(int x, int y);
        private:
            glm::vec3 position;//la position de la caméra
            glm::vec3 forward;//la direction vers laquelle regarde la caméra vers l'avant
            glm::vec3 up;//vers le haut
            glm::vec3 right;//la droite
            glm::mat4 cameraMatrice;//la matrice de la caméra
            glm::mat4 view;
            float angleX;//pour angle de rotation suivant x
            float angleY;//pour l'angle de rotation suivant y
            int mouseX, mouseY;//ces variables contiennent la position actuelle de la souris
    };

#endif