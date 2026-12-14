#pragma once

#include "../Math/Vec3.h"

class Material
{
private:
	

public:
	Vec3 ambient;
	Vec3 diffuse;
	Vec3 specular;
	float shininess;

	void Initialize(Vec3 ambient, Vec3 diffuse, Vec3 specular, float shininess);

};