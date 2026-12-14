#include "Material.h"

void Material::Initialize(Vec3 ambient, Vec3 diffuse, Vec3 specular, float shininess)
{
	this->ambient = ambient;
	this->diffuse = diffuse;
	this->specular = specular;
	this->shininess = shininess;
}
