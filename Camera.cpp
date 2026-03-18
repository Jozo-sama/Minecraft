#include "Camera.h"

Camera :: Camera(){
    //par défaut on va initialiser quelques valeurs
    position = {0.0f, 0.0f, 0.0f};
    forward = {0.0f, 0.0f, 1.0f};
    up = {0.0f, 1.0f, 0.0f};
    right = {1.0f, 0.0f, 0.0f};

    //
    mouseX = 0;//on va par défaut initialiser la valeur de l'abscisse de l'écran à la moitié de celle
    mouseY = 0;//et le y à la moitié de la hauteur de la fenêtre

    //on initialise aussi par défaut la valeur de l'angle
    angleX = 0.0f;
    angleY = 0.0f;
}

void Camera :: setPosition(float x, float y, float z){
    position.x = x;
    position.y = y;
    position.z = z;
}

glm::mat4 Camera :: getView(){//retourne la matrice de view
    Quaternion horizontalQuaternion(glm::radians(angleX),up);//la rotation horizontal se fait suivant l'axe Y
    Quaternion verticalQuaternion(glm::radians(-angleY),right);//et la rotation vertical se fait suivant l'axe X
    //view = glm::translate(glm::mat4(1.0f), -position) * glm::rotate(glm::mat4(1.0f), glm::radians(angleY), glm::vec3(0.0f, 1.0f, 0.0f)) * glm::rotate(glm::mat4(1.0f), glm::radians(angleX), glm::vec3(1.0f, 0.0f, 0.0f));//on recalcule la matrice de vu
    view = glm::translate(glm::mat4(1.0f), -position) * verticalQuaternion.getRotationMatrice() * horizontalQuaternion.getRotationMatrice();
    return view;//et on retourne cette matrice
}

void Camera :: moveX(float x){
    position.x += x;
}

void Camera :: moveY(float y){
    position.y += y;
}

void Camera :: moveZ(float z){
    position.z += z;
}

void Camera :: rotateX(float angle){
    angleX += angle;
}

void Camera :: rotateY(float angle){
    angleY += angle;
}

void Camera :: mouseMove(int x, int y){
    float deltaX = x - mouseX;
    float deltaY = y - mouseY;//on commence par calculer les écarts entre les anciennes et les nouvelles positions de la souris

    mouseX = x;//on stocke le nouvel abscisse
    mouseY = y;//même chose pour l'ordonnées

    //il faut inverse car un deltax entraine une rotation suivant l'axe Y et vis versa
    angleX += deltaX / 5;//on divise l'écart par une valeur genre un facteur d'échelle comme cela il faut inverser
    angleY += deltaY / 5;//même principe pour l'écart en Y
}

void Camera :: setupMousePosition(int x, int y){
    mouseX = x;
    mouseY = y;
}