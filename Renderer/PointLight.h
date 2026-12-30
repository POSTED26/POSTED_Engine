#pragma once

#include "../Math/Vec3.h"

class PointLight
{
private:


public:
	Vec3 ambient;
	Vec3 diffuse;
	Vec3 specular;
	Vec3 position;

	float constant;
	float linear;
	float quadratic;

	void Initialize(Vec3 ambient, Vec3 diffuse, Vec3 specular, Vec3 position);

};