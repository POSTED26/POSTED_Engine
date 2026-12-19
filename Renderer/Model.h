#pragma once

#include <vector>

#include "Mesh.h"
#include "Material.h"


class Model
{
public:
	
	std::vector<Mesh> meshes;
	std::vector<Material> materials;

	bool LoadObjFile(const char* modelPath);
	void Shutdown();


};