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
	PointLight pLight;
	DirectionalLight dLight;
	SpotLight sLight;
    unsigned int VAO, EBO;
public:
	bool Initialize();
	void Shutdown();
	void Render(const Camera& camera);
	RendererSettings& GetSettings();

};
