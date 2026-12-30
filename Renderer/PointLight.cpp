#include "PointLight.h"

void PointLight::Initialize(Vec3 ambient, Vec3 diffuse, Vec3 specular, Vec3 position)
{
	this->ambient = ambient;
	this->diffuse = diffuse;
	this->specular = specular;
	this->position = position;
	constant = 1.0f;
	linear = 0.09f;
	quadratic = 0.032f;
}
