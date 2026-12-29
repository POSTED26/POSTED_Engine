#pragma once

#include "../Math/Vec3.h"

class DirectionalLight
{
private:

public:
	Vec3 direction;
	Vec3 ambient;
	Vec3 diffuse;
	Vec3 specular;

	void Initialize(Vec3 direction, Vec3 ambient, Vec3 diffuse, Vec3 specular);
};