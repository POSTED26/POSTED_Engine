#pragma once
#include "../Math/Vec3.h"

struct RendererSettings
{
	// rendering
	bool wireframe = false;
	Vec3 objectColor = Vec3(0.9352f, 0.8490f, 0.0017f);
	float ambientStrength = 0.1f;
	float specularStrength = 0.5f;
	int shinyPower = 256;

	// lighting
	bool lightingEnabled = true;
	bool lightMotion = true;
	Vec3 lightPos = Vec3(2.0f, 2.0f, 0.0f);
};