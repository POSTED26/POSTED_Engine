#include "SpotLight.h"

void SpotLight::Initialize(Vec3 pos, Vec3 dir, Vec3 ambient, Vec3 diffuse, Vec3 specular, float cutOff, float cutOffOuter)
{
	position = pos;
	direction = dir;
	this->ambient = ambient;
	this->diffuse = diffuse;
	this->specular = specular;
	this->cutOff = cutOff;
	this->cutOffOuter = cutOffOuter;
	constant = 1.0f;
	linear = 0.09f;
	quadratic = 0.032f;
}
