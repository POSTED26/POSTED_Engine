#include "Material.h"



void Material::Initialize(Vec3 ambient, Vec3 diffuse, Vec3 specular, float shininess)
{
	this->ambient = ambient;
	this->diffuse = diffuse;
	this->specular = specular;
	this->shininess = shininess;
}

void Material::LoadDiffuseTexture(const std::string& imgPath)
{
	diffuseMap.Initilize();
	if (diffuseMap.Load(imgPath.c_str()))
	{
		hasDiffuseMap = true;
	}
}

void Material::LoadNormalTexture(const std::string& imgPath)
{
	normalMap.Initilize();
	if (normalMap.Load(imgPath.c_str()))
	{
		hasNormalMap = true;
	}
}


void Material::Shutdown()
{
	if (hasDiffuseMap)
	{
		diffuseMap.Shutdown();
		hasDiffuseMap = false;
	}
}
