#include "Quaternion.h"

Quaternion :: Quaternion(float angle, glm::vec3 vecteur){
    this->w = cos(angle / 2);
    this->x = sin(angle / 2) * vecteur.x;
    this->y = sin(angle / 2) * vecteur.y;
    this->z = sin(angle / 2) * vecteur.z;
}

float Quaternion :: norm(){//permet de calculer la norme d'un quaternion
    return sqrt(w*w + x*x + y*y + z*z);
}

void Quaternion :: normalize(){//permet de normaliser la valeur d'un quaternion
    float norme = norm();//on commence par calculer la norm du quaternion
    w /= norme;//ensuite on divise tout par la norme
    x /= norme;
    y /= norme;
    z /= norme;
}

glm::mat4 Quaternion::getRotationMatrice() {
    normalize();

    glm::mat4 rotationMatrice(1.0f);// la matrice de rotation à retourner

    rotationMatrice[0][0] = 1.0f - 2.0f * (y*y + z*z);
    rotationMatrice[0][1] = 2.0f * (x*y + w*z);
    rotationMatrice[0][2] = 2.0f * (x*z - w*y);

    rotationMatrice[1][0] = 2.0f * (x*y - w*z);
    rotationMatrice[1][1] = 1.0f - 2.0f * (x*x + z*z);
    rotationMatrice[1][2] = 2.0f * (y*z + w*x);

    rotationMatrice[2][0] = 2.0f * (x*z + w*y);
    rotationMatrice[2][1] = 2.0f * (y*z - w*x);
    rotationMatrice[2][2] = 1.0f - 2.0f * (x*x + y*y);

    return rotationMatrice;
}