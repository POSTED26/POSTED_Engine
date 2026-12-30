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
	bool diffuseMap = true;
	bool normalMap = true;


	// Camera
	Vec3 cameraPos = Vec3(-3.0f, 0.0f, 0.0f);


	// lighting
	bool lightingEnabled = true;
	bool lightMotion = false;
	Vec3 lightPos = Vec3(2.0f, 2.0f, 0.0f);
	Vec3 lightPos2 = Vec3(3.0f, 2.0f, 0.0f);
	Vec3 lightPos3 = Vec3(4.0f, 2.0f, 0.0f);
	Vec3 lightPos4 = Vec3(5.0f, 2.0f, 0.0f);
	Vec3 lightAmbient = Vec3(0.1f);
	Vec3 lightDiffuse = Vec3(0.5f);
	Vec3 lightSpecular = Vec3(1.0f);
	Vec3 dLightDir = Vec3(0.0f, -1.0f, 0.0f);
	Vec3 sLightPos = Vec3(1.0f, 2.0f, 0.0f);
	Vec3 sLightDir = Vec3(0.0f, -1.0f, 0.0f);
	float sLightCutOff = 13.2f;
	float sLightCutOffOuter = 19.6f;
	int lightType = 0;
	bool spotLightEnabled = false;
	bool pointLightEnabled = true;
	bool dirLightEnabled = true;
	int numOfPointLights = 1;
};