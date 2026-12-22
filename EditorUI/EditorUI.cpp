
#include "EditorUI.h"

#include "../engine/Log.h"

#include "../external/IMGUI/imgui.h"
#include "../external/IMGUI/backends/imgui_impl_glfw.h"
#include "../external/IMGUI/backends/imgui_impl_opengl3.h"


void EditorUI::Initialize(GLFWwindow* window)
{
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();

	ImGui::StyleColorsDark();

	ImGui_ImplGlfw_InitForOpenGL(window, true);
	ImGui_ImplOpenGL3_Init("#version 460");

    Log::Info("Initializing EditorUI");
}

void EditorUI::Render(RendererSettings& settings)
{
    ImGui::Begin("POSTED Engine");

    ImGui::Text("Performance data:");
    ImGui::Text("60.0");

    ImGui::Text("Rendering settings");
    ImGui::Checkbox("Wireframe", &settings.wireframe);
    ImGui::Checkbox("Override Material", &settings.overrideMaterial);
    ImGui::Checkbox("Lighting", &settings.lightingEnabled);
    ImGui::SliderFloat("Ambient", &settings.ambientStrength, 0.0f, 1.0f);
    ImGui::SliderFloat("Specular", &settings.specularStrength, 0.0f, 1.0f);
    ImGui::SliderInt("Shininess", &settings.shinyPower, 0, 2048);

    ImGui::ColorEdit3("ObjectColor", &settings.objectColor.x);
    
    // LIGHTING
    ImGui::Text("Lighting settings");
    ImGui::Checkbox("Light motion", &settings.lightMotion);
    ImGui::SliderFloat3("Light Position", &settings.lightPos.x, -20.0f, 20.0f);
    ImGui::SliderFloat3("Light Ambient", &settings.lightAmbient.x, 0.0f, 1.0f);
    ImGui::SliderFloat3("Light Diffuse", &settings.lightDiffuse.x, 0.0f, 1.0f);
    ImGui::SliderFloat3("Light Specular", &settings.lightSpecular.x, 0.0f, 1.0f);

    ImGui::Checkbox("Diffuse map", &settings.diffuseMap);
    ImGui::Checkbox("Normal map", &settings.normalMap);


    ImGui::End();
}

void EditorUI::BeginFrame()
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();

    ImGui::NewFrame();
}

void EditorUI::EndFrame()
{
    ImGui::Render();

    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void EditorUI::Shutdown()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();

    ImGui::DestroyContext();
    Log::Info("Shutting down EditorUI");
}
