#include "Voxel.h"

bool Voxel :: loadSurface(std::string filename){
	bool result = false;
	for(Mesh& mesh : meshes){//on parcourt tous les mesh qui composent l'objet
		result = mesh.loadSurface(filename);//on retourne en même temps le résultat de l'opération
	}
	return result;
}

