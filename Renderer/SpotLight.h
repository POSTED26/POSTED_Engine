#pragma once

#include "../Math/Vec3.h"

class SpotLight
{
private:

public:
	Vec3 position;
	Vec3 direction;
	
	Vec3 ambient;
	Vec3 diffuse;
	Vec3 specular;
	
	float cutOff;
	float cutOffOuter;

	float constant;
	float linear;
	float quadratic;

	void Initialize(Vec3 pos, Vec3 dir, Vec3 ambient, Vec3 diffuse, Vec3 specular, float cutOff, float cutOffOuter);


};