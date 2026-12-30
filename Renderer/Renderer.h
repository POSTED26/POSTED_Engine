#pragma once
#include "ShaderLibrary.h"
#include "VertexLayout.h"
#include "VertexBuffer.h"
#include "IndexBuffer.h"
#include "VertexArray.h"
#include "Texture.h"
#include "Camera.h"
#include "Mesh.h"
#include "RendererSettings.h"
#include "Material.h"
#include "PointLight.h"
#include "Model.h"
#include "DirectionalLight.h"
#include "SpotLight.h"

#include <array>

class Renderer
{
private:
	VertexLayout layout;
	VertexBuffer vertexBuffer;
	IndexBuffer indexBuffer;
	VertexArray vao;
    ShaderLibrary shaderLibrary;
	Texture	texture;
	Mesh mesh;
	Model mdl_hornet;
	Mesh light;
	RendererSettings settings;
	Material material;
	std::array<PointLight, 4> pointLights;
	PointLight pLight;
	PointLight pLight2;
	PointLight pLight3;
	PointLight pLight4;
	DirectionalLight dLight;
	SpotLight sLight;
    unsigned int VAO, EBO;
public:
	bool Initialize();
	void Shutdown();
	void Render(const Camera& camera);
	RendererSettings& GetSettings();

};
