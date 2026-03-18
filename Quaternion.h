#ifndef QUATERNION_H
#define QUATERNION_H
#include "glm/vec3.hpp"//j'ai besoin des vecteurs 3D
#include "glm/mat4x4.hpp"
#include <math.h>//j'aurai également besoin 

    class Quaternion{
        public:
            Quaternion(float angle, glm::vec3 vecteur);//le constructeur de la classe
            float norm();//cette méthode permet de calculer l'amplitude du quaternion
            void normalize();//cette méthode permet de normaliser et de faire en sortes que la valeur |q| = 1
            glm::mat4 getRotationMatrice();//cette méthode retourne la matrice de rotation du quaternion
            private:
                float w, x, y, z; //w = cos(a/2), X = sin(a/2) * x, Y = sin(a/2) * y, Z = sin(a/2) * z
    };
#endif