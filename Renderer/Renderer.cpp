#include "Renderer.h"
#include "../engine/Log.h"

#include <glad/gl.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>





bool Renderer::Initialize()
{
	Log::Info("Initializing Renderer");
	if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress))
	{
		Log::Error("Failed to init GLAD");
		return false;
	}

	Log::Info("GLAD initialized successfully");

    const GLubyte* version = glGetString(GL_VERSION);

    Log::Info(
        "OpenGL Version: " +
        std::string(reinterpret_cast<const char*>(version))
    );

    // global config
    glEnable(GL_DEPTH_TEST);


    // Init shader Library. Complies all shaders and loads to a map
    if (!shaderLibrary.Initialize())
    {
        Log::Error("Failed to initialize Shader Library");
        return false;
    }
	
    // layout creation
    layout.AddFloat(3); // pos
    layout.AddFloat(3); // color
    layout.AddFloat(3);
    //layout.AddFloat(2); // texture coords
    
    // materials
    material.Initialize(settings.objectColor, settings.objectColor, Vec3(0.5f), settings.shinyPower);

    Vec3 pLPos[4] = { settings.lightPos, settings.lightPos2, settings.lightPos3, settings.lightPos4 };

    for (int i = 0; i < settings.numOfPointLights; i++)
    {
        pointLights[i].Initialize(settings.lightAmbient,
                                    settings.lightDiffuse,
                                    settings.lightSpecular,
                                    pLPos[i]);
    }

    //pLight.Initialize(settings.lightAmbient, settings.lightDiffuse, settings.lightSpecular, settings.lightPos);
    //pLight2.Initialize(settings.lightAmbient, settings.lightDiffuse, settings.lightSpecular, settings.lightPos2);
    //pLight3.Initialize(settings.lightAmbient, settings.lightDiffuse, settings.lightSpecular, settings.lightPos3);
    //pLight4.Initialize(settings.lightAmbient, settings.lightDiffuse, settings.lightSpecular, settings.lightPos4);
    dLight.Initialize(settings.dLightDir, settings.lightAmbient, settings.lightDiffuse, settings.lightSpecular);
    sLight.Initialize(settings.sLightPos, settings.sLightDir, settings.lightAmbient, settings.lightDiffuse,
                        settings.lightSpecular, settings.sLightCutOff, settings.sLightCutOffOuter);



    /*
	float vertices[] = {
		 0.5f,  0.5f, 0.0f,  // top right
		 0.5f, -0.5f, 0.0f,  // bottom right
		-0.5f, -0.5f, 0.0f,  // bottom left
		-0.5f,  0.5f, 0.0f   // top left 
	};*/
    float vertices[] = {
        // pos              // color          // normals          // texture coords
         0.5f,  0.5f, -0.5f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, -1.0f, /* 1.0f, 1.0f,*/   //f top right
         0.5f, -0.5f, -0.5f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, -1.0f, /* 1.0f, 0.0f, */  //f bottom right
        -0.5f, -0.5f, -0.5f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, -1.0f, /* 0.0f, 0.0f, */  //f bottom left
        -0.5f,  0.5f, -0.5f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, -1.0f, /* 0.0f, 1.0f,*/   //f top left 
 
        0.5f,  0.5f,  0.5f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f,/* 1.0f, 1.0f,*/   //r top right
        0.5f, -0.5f,  0.5f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, /*1.0f, 0.0f, */  //r bot right
        0.5f, -0.5f, -0.5f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f,/* 0.0f, 0.0f,*/   //r bot left
        0.5f,  0.5f, -0.5f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, /*0.0f, 1.0f, */  //r top right

        -0.5f,  0.5f,  0.5f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, /*1.0f, 1.0f,*/  //back top right
        -0.5f, -0.5f,  0.5f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, /* 1.0f, 0.0f,*/  //back bot right
        0.5f, -0.5f,  0.5f, 1.0f, 1.0f, 1.0f,  0.0f, 0.0f, 1.0f, /* 0.0f, 0.0f, */  //back bot left
        0.5f,  0.5f,  0.5f, 1.0f, 1.0f, 1.0f,  0.0f, 0.0f, 1.0f,/* 0.0f, 1.0f,*/   //back top left

        -0.5f,  0.5f, -0.5f, 1.0f, 1.0f, 1.0f, -1.0f, 0.0f, 0.0f, /* 1.0f, 1.0f,*/  //l top right
        -0.5f, -0.5f, -0.5f, 1.0f, 1.0f, 1.0f, -1.0f, 0.0f, 0.0f, /* 1.0f, 0.0f,*/  //l bot right
        -0.5f, -0.5f,  0.5f, 1.0f, 1.0f, 1.0f, -1.0f, 0.0f, 0.0f, /* 0.0f, 0.0f,*/
        -0.5f,  0.5f,  0.5f, 1.0f, 1.0f, 1.0f, -1.0f, 0.0f, 0.0f, /*0.0f, 1.0f,*/

        0.5f,  0.5f,  0.5f, 1.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, /* 1.0f, 1.0f,*/
        0.5f,  0.5f, -0.5f, 1.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, /* 1.0f, 0.0f,*/
        -0.5f,  0.5f, -0.5f, 1.0f, 1.0f, 1.0f,0.0f, 1.0f, 0.0f, /* 0.0f, 0.0f,*/
        -0.5f,  0.5f,  0.5f, 1.0f, 1.0f, 1.0f,0.0f, 1.0f, 0.0f, /* 0.0f, 1.0f,*/

        0.5f, -0.5f, -0.5f, 1.0f, 1.0f, 1.0f, 0.0f, -1.0f, 0.0f,/* 1.0f, 1.0f,*/
        0.5f, -0.5f,  0.5f, 1.0f, 1.0f, 1.0f, 0.0f, -1.0f, 0.0f,/* 1.0f, 0.0f,*/
        -0.5f, -0.5f,  0.5f, 1.0f, 1.0f, 1.0f, 0.0f,-1.0f, 0.0f,/* 0.0f, 0.0f,*/
        -0.5f, -0.5f, -0.5f, 1.0f, 1.0f, 1.0f, 0.0f,-1.0f, 0.0f/* 0.0f, 1.0f,*/


    };
    /*
    float vertices[] = {
        0.0f, 0.5f, 0.0f,
       -0.5f, -0.5f, 0.0f,
        0.5f, -0.5f, 0.0f
    };*/
	unsigned int indices[] = {  // note that we start from 0!
		0, 1, 3,  //f first Triangle
		1, 2, 3,   //f second Triangle
        4, 5, 7,
        5, 6, 7,
        8, 9, 11,
        9, 10, 11,
        12, 13, 15,
        13, 14, 15,
        16, 17, 19,
        17, 18, 19,
        20, 21, 23,
        21, 22, 23
	};

    // Mesh setup
    //mesh.Initialize(vertices, sizeof(vertices), indices, sizeof(indices), layout);

    //mesh.LoadObjFile("Resources/Meshs/hornet.obj");

    if (!mdl_hornet.LoadObjFile("Resources/Meshs/sponza.obj"))
    {
        Log::Error("Failed to load hornet model!");
    }
    Log::Info("Hornet mesh count: " + std::to_string(mdl_hornet.meshes.size()));


    light.Initialize(vertices, sizeof(vertices), indices, sizeof(indices), layout);

    // vao, vbo, ebo creation

    //vertexBuffer.Initialize(vertices, sizeof(vertices));
    //indexBuffer.Initialize(indices, sizeof(indices));

    // createed vbo and ebo and unbound
    // create and bind vao then attach and re-bind vbo and ebo
    // dont unbind before you unbind vao
	
    //vao.Initialize();
    //vao.AddVertexBuffer(vertexBuffer, layout);
    //vao.SetIndexBuffer(indexBuffer);

    // texture


    texture.Initilize();
    texture.Load("Resources/Textures/container.jpg");

    // uniforms
    Vec3 lightColor = Vec3(1.0f, 1.0f, 1.0f);
    shaderLibrary.Get("basic")->Bind();
    shaderLibrary.Get("basic")->setInt("texture1", 0);
    shaderLibrary.Get("basic")->setVec3("lightColor", lightColor);
    

    shaderLibrary.Get("light")->Bind();
    shaderLibrary.Get("light")->setVec3("lightColor", lightColor);

	return true;
}

void Renderer::Shutdown()
{
	Log::Info("Shutting down Renderer");
    //vao.Shutdown();
    //vertexBuffer.Shutdown();
    //indexBuffer.Shutdown();
   // mesh.Shutdown();
    mdl_hornet.Shutdown();
    shaderLibrary.Shutdown();
}


void Renderer::Render(const Camera& camera)
{
	
	glClearColor(0.1,0.1,0.1,1.0);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Settings
    if (settings.wireframe)
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    else
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);




    // move light
    float xPos = std::cos(glfwGetTime());
    float zPos = std::sin(glfwGetTime());
    Vec3 lightPos = Vec3();
    if (settings.lightMotion)
    {
        lightPos = Vec3(xPos, 0.8f, zPos);
    }
    else
    {
        lightPos = settings.lightPos;
    }
   
    settings.cameraPos = camera.GetPosition();

    // drawing
    
    shaderLibrary.Get("basic")->Bind();

    Mat4 view = camera.GetViewMatrix();  //Mat4::LookAt(Vec3(0.0f, 0.0f, -3.0f), Vec3(0.0f, 0.0f, 0.0f), Vec3(0.0f, 1.0f, 0.0f));
    Mat4 proj = camera.GetProjectionMatrix(); //Mat4::Perspective(45.0f, 800.0f / 600.0f, 0.1f, 100.0f);
    Mat4 model = Mat4();
    model = model * Mat4::Scale(0.01f); //Mat4::RotateY(1.5f);
    /* doesnt work
    Mat4 normalMat = Mat4();
    if (!model.Inverse(normalMat))
        Log::Error("Model is not inverable");
    normalMat = normalMat.Identity();
    */

    

    shaderLibrary.Get("basic")->setMat4("view", view);
    shaderLibrary.Get("basic")->setMat4("projection", proj);
    shaderLibrary.Get("basic")->setMat4("model", model);
    //shaderLibrary.Get("basic")->setMat4("normalMat", normalMat);
    //shaderLibrary.Get("basic")->setVec3("lightPos", lightPos);
    shaderLibrary.Get("basic")->setVec3("viewPos", camera.GetPosition());

    
    material.ambient = settings.objectColor;
    material.diffuse = settings.objectColor;
    material.shininess = settings.shinyPower;

    /*pLight.ambient = settings.lightAmbient;
    pLight.diffuse = settings.lightDiffuse;
    pLight.specular = settings.lightSpecular;
    pLight.position = settings.lightPos;

    pLight2.ambient = settings.lightAmbient;
    pLight2.diffuse = settings.lightDiffuse;
    pLight2.specular = settings.lightSpecular;
    pLight2.position = settings.lightPos2;

    pLight3.ambient = settings.lightAmbient;
    pLight3.diffuse = settings.lightDiffuse;
    pLight3.specular = settings.lightSpecular;
    pLight3.position = settings.lightPos3;

    pLight4.ambient = settings.lightAmbient;
    pLight4.diffuse = settings.lightDiffuse;
    pLight4.specular = settings.lightSpecular;
    pLight4.position = settings.lightPos4;*/

    dLight.direction = settings.dLightDir;
    dLight.ambient = settings.lightAmbient;
    dLight.diffuse = settings.lightDiffuse;
    dLight.specular = settings.lightSpecular;

    sLight.position = settings.sLightPos;
    sLight.direction = settings.sLightDir;
    sLight.ambient = settings.lightAmbient;
    sLight.diffuse = settings.lightDiffuse;
    sLight.specular = settings.lightSpecular;
    sLight.cutOff = settings.sLightCutOff;
    sLight.cutOffOuter = settings.sLightCutOffOuter;

    Vec3 pLPos[4] = { settings.lightPos, settings.lightPos2, settings.lightPos3, settings.lightPos4 };

    if (settings.dirLightEnabled)
    {
        shaderLibrary.Get("basic")->setDirectionLight("dLight", dLight);
    }
    if (settings.pointLightEnabled)
    {
        for (int i = 0; i < settings.numOfPointLights; i++)
        {
            pointLights[i].ambient = settings.lightAmbient;
            pointLights[i].diffuse = settings.lightDiffuse;
            pointLights[i].specular = settings.lightSpecular;
            pointLights[i].position = pLPos[i];

            shaderLibrary.Get("basic")->setPointLight("pointLights[" + std::to_string(i) + "]", pointLights[i]);
        }
    }
    if (settings.spotLightEnabled)
    {
        shaderLibrary.Get("basic")->setSpotLight("sLight", sLight);
    }
    shaderLibrary.Get("basic")->setMaterial("material", material);
    shaderLibrary.Get("basic")->setInt("lightType", settings.lightType);

    //shaderLibrary.Get("basic")->setFloat("ambientStrength", settings.ambientStrength);
    //shaderLibrary.Get("basic")->setFloat("specularStrength", settings.specularStrength);
    //shaderLibrary.Get("basic")->setInt("shininess", settings.shinyPower);
    
    // settings
    shaderLibrary.Get("basic")->setBool("isLighting", settings.lightingEnabled);
    shaderLibrary.Get("basic")->setVec3("objectColor", settings.objectColor);
    shaderLibrary.Get("basic")->setBool("isDirLightEnabled", settings.dirLightEnabled);
    shaderLibrary.Get("basic")->setBool("isPointLightEnabled", settings.pointLightEnabled);
    shaderLibrary.Get("basic")->setBool("isSpotLightEnabled", settings.spotLightEnabled);
    shaderLibrary.Get("basic")->setInt("numPointLights", settings.numOfPointLights);

    // texture
    //texture.Activate(0);

    for (int i = 0; i < mdl_hornet.meshes.size(); i++)
    {
        Mesh& subMesh = mdl_hornet.meshes[i];

        if (settings.overrideMaterial)
        {
            material.ambient = settings.objectColor;
            material.diffuse = settings.objectColor;
            material.shininess = settings.shinyPower;
            shaderLibrary.Get("basic")->setMaterial("material", material);
        }
        else
        {
            Material& mat = mdl_hornet.materials[subMesh.materialIndex];
            shaderLibrary.Get("basic")->setMaterial("material", mat);
            shaderLibrary.Get("basic")->setBool("material.hasDiffuseMap", settings.diffuseMap);
            shaderLibrary.Get("basic")->setBool("material.hasNormalMap", settings.normalMap);
        }

        subMesh.Bind();
        glDrawElements(GL_TRIANGLES, subMesh.GetIndexCount(), GL_UNSIGNED_INT, nullptr);
    }

    //vao.Bind();
    //mesh.Bind();

    //glDrawArrays(GL_TRIANGLES, 0, 3);
   // glDrawElements(GL_TRIANGLES, mesh.GetIndexCount(), GL_UNSIGNED_INT, nullptr);

    // light------------------------------------------------------------
    shaderLibrary.Get("light")->Bind();

    // light model view proj
    
    Mat4 lightModel = Mat4();// *Mat4::Translation(lightPos)* Mat4::Scale(Vec3(0.2f, 0.2f, 0.2f));
    /*
    shaderLibrary.Get("light")->setMat4("view", view);
    shaderLibrary.Get("light")->setMat4("projection", proj);
    shaderLibrary.Get("light")->setMat4("model", lightModel);
    */

    

 
    if (settings.pointLightEnabled)
    {

        for (int i = 0; i < settings.numOfPointLights; i++)
        {
            lightModel = Mat4() * Mat4::Translation(pLPos[i]) * Mat4::Scale(Vec3(0.2f, 0.2f, 0.2f));

            shaderLibrary.Get("light")->setMat4("view", view);
            shaderLibrary.Get("light")->setMat4("projection", proj);
            shaderLibrary.Get("light")->setMat4("model", lightModel);
            light.Bind();
            glDrawElements(GL_TRIANGLES, light.GetIndexCount(), GL_UNSIGNED_INT, nullptr);
        }
    }
    if (settings.spotLightEnabled)
    {
        lightModel = Mat4() * Mat4::Translation(settings.sLightPos) * Mat4::Scale(Vec3(0.2f, 0.2f, 0.2f));

        shaderLibrary.Get("light")->setMat4("view", view);
        shaderLibrary.Get("light")->setMat4("projection", proj);
        shaderLibrary.Get("light")->setMat4("model", lightModel);
        light.Bind();
        glDrawElements(GL_TRIANGLES, light.GetIndexCount(), GL_UNSIGNED_INT, nullptr);
    }

}

RendererSettings& Renderer::GetSettings()
{
    return settings;
}
