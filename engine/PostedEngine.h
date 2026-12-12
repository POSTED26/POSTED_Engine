#pragma once
#include "../Window/window.h"
#include "../Renderer/Renderer.h"
#include "../Renderer/Camera.h"
#include "../EditorUI/EditorUI.h"

class PostedEngine
{
private:
	Window window;
	Renderer renderer;
	Camera camera;
	EditorUI editorUI;
public:
	PostedEngine();
	bool Initialize();
	void Run();
	void Shutdown();
	void ProcessInput(float deltaTime);
};