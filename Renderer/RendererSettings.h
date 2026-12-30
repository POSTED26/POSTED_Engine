#pragma once
#include "../Math/Vec3.h"

struct RendererSettings
{
	// rendering
	bool wireframe = false;
	bool overrideMaterial = false;
	Vec3 objectColor = Vec3(0.9352f, 0.8490f, 0.0017f);
	float ambientStrength = 0.1f;
	float specularStrength = 0.5f;
	int shinyPower = 256;
	bool diffuseMap = false;
	bool normalMap = false;

	// lighting
	bool lightingEnabled = true;
	bool lightMotion = true;
	Vec3 lightPos = Vec3(2.0f, 2.0f, 0.0f);
	Vec3 lightAmbient = Vec3(0.1f);
	Vec3 lightDiffuse = Vec3(0.5f);
	Vec3 lightSpecular = Vec3(1.0f);
	Vec3 dLightDir = Vec3(0.0f, -1.0f, 0.0f);
	float sLightCutOff = 15.0f;
	float sLightCutOffOuter = 20.0f;
	int lightType = 0;
};