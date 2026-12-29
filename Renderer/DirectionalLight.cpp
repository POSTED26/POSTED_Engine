#include "DirectionalLight.h"

void DirectionalLight::Initialize(Vec3 direction, Vec3 ambient, Vec3 diffuse, Vec3 specular)
{
	this->direction = direction;
	this->ambient = ambient;
	this->diffuse = diffuse;
	this->specular = specular;
}
