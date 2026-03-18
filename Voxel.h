#ifndef VOXEL_H
#define VOXEL_H
#include "Object.h"

class Voxel : public Object{
    public:
        bool loadSurface(std::string filename);//charge une texture pour le voxel autre que celle contenu dans le material
    private:

};

#endif