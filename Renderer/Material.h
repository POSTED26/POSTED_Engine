#pragma once

#include "../Math/Vec3.h"
#include "Texture.h"

#include <string>

class Material
{
private:
	

public:
	Vec3 ambient;
	Vec3 diffuse;
	Vec3 specular;
	float shininess;

	Texture diffuseMap;
	bool hasDiffuseMap = false;

	Texture normalMap;
	bool hasNormalMap = false;


	void Initialize(Vec3 ambient, Vec3 diffuse, Vec3 specular, float shininess);
	void LoadDiffuseTexture(const std::string& imgPath);
	void LoadNormalTexture(const std::string& imgPath);
	void Shutdown();

};