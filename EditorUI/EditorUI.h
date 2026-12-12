#pragma once

#include "../Renderer/RendererSettings.h"

#include <glad/gl.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>


class EditorUI
{
private:

public:
	void Initialize(GLFWwindow* window);
	void Render(RendererSettings& settings);

	void BeginFrame();
	void EndFrame();
	void Shutdown();
};