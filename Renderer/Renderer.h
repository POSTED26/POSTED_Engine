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
	Mesh light;
	RendererSettings settings;
	Material material;
	PointLight pLight;
    unsigned int VAO, EBO;
public:
	bool Initialize();
	void Shutdown();
	void Render(const Camera& camera);
	RendererSettings& GetSettings();

};
