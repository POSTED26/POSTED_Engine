
#include "EditorUI.h"

#include "../engine/Log.h"

#include "../external/IMGUI/imgui.h"
#include "../external/IMGUI/backends/imgui_impl_glfw.h"
#include "../external/IMGUI/backends/imgui_impl_opengl3.h"

#include <string>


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

    ImGui::Separator();

    ImGui::Text("Camera Pos: "); ImGui::SameLine();
    ImGui::Text("%.2f, %.2f, %.2f", settings.cameraPos.x, settings.cameraPos.y, settings.cameraPos.z);


    ImGui::Text("Rendering settings");
    ImGui::Checkbox("Wireframe", &settings.wireframe);
    ImGui::Checkbox("Override Material", &settings.overrideMaterial);
    ImGui::Checkbox("Lighting", &settings.lightingEnabled);
    ImGui::DragFloat("Ambient", &settings.ambientStrength, 0.01f, 0.0f, 1.0f);
    ImGui::DragFloat("Specular", &settings.specularStrength, 0.01f, 0.0f, 1.0f);
    ImGui::SliderInt("Shininess", &settings.shinyPower, 0, 2048);

    ImGui::ColorEdit3("ObjectColor", &settings.objectColor.x);
    
    ImGui::Separator();

    // LIGHTING

    Vec3* positions[4] = {
        &settings.lightPos,
        &settings.lightPos2,
        &settings.lightPos3,
        &settings.lightPos4
    };

    ImGui::Text("Lighting settings");
    ImGui::Checkbox("Light motion", &settings.lightMotion);

    ImGui::Text("Light type");
    ImGui::Checkbox("Point Lights", &settings.pointLightEnabled);
    ImGui::Checkbox("Direction Lights", &settings.dirLightEnabled);
    ImGui::Checkbox("Spot Lights", &settings.spotLightEnabled);
    ImGui::DragInt("Number of Point Lights", &settings.numOfPointLights, 1, 0, 4);
    //ImGui::RadioButton("Directional", &settings.lightType, 0); ImGui::SameLine();
    //ImGui::RadioButton("Point", &settings.lightType, 1); ImGui::SameLine();
    //ImGui::RadioButton("Spot", &settings.lightType, 2);

    if (settings.dirLightEnabled)
    {
        ImGui::DragFloat3("dLight Dir", &settings.dLightDir.x, 0.01f, -10.0f, 10.0f, "%.3f");
    }
    if (settings.pointLightEnabled)
    {
        for (int i = 0; i < settings.numOfPointLights; i++)
        {
            std::string label = "pLight Position " + std::to_string(i + 1);
            ImGui::DragFloat3(label.c_str(), &positions[i]->x, 0.01f, -20.0f, 20.0f);
        }
        //ImGui::DragFloat3("pLight Position", &settings.lightPos.x, 0.01f, -20.0f, 20.0f);
        //ImGui::DragFloat3("pLight Position 2", &settings.lightPos2.x, 0.01f, -20.0f, 20.0f);
        //ImGui::DragFloat3("pLight Position 3", &settings.lightPos3.x, 0.01f, -20.0f, 20.0f);
        //ImGui::DragFloat3("pLight Position 4", &settings.lightPos4.x, 0.01f, -20.0f, 20.0f);
    }
    if(settings.spotLightEnabled)
    {
        ImGui::DragFloat3("Spot Light Position", &settings.sLightPos.x, 0.01f, -20.0f, 20.0f);
        ImGui::DragFloat3("Spot Light Dir", &settings.sLightDir.x, 0.01f, -10.0f, 10.0f, "%.3f");
        ImGui::DragFloat("Cutoff", &settings.sLightCutOff, 0.01f, 1.0f, 90.f);
        ImGui::DragFloat("Cutoff outer", &settings.sLightCutOffOuter, 0.01f, 1.0f, 90.f);
    }
    
    ImGui::DragFloat3("Light Ambient", &settings.lightAmbient.x, 0.01f, 0.0f, 1.0f);
    ImGui::DragFloat3("Light Diffuse", &settings.lightDiffuse.x, 0.01f, 0.0f, 1.0f);
    ImGui::DragFloat3("Light Specular", &settings.lightSpecular.x, 0.01f, 0.0f, 1.0f);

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
