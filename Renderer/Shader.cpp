#include "Shader.h"
#include "../engine/Log.h"


#include <fstream>
#include <sstream>
#include <filesystem>

#include <glad/gl.h>
#include <GLFW/glfw3.h>


bool Shader::CheckCompileErrors(unsigned int shader, std::string type)
{
	int success;
	char infoLog[512];
	if (type != "Program")
	{
		glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
		if (!success)
		{
			glGetShaderInfoLog(shader, 512, NULL, infoLog);
			Log::Error(type + " shader compilation failed" + std::string(infoLog));
			return false;
			//std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;

		}
	}
	else
	{
		glGetProgramiv(shader, GL_LINK_STATUS, &success);
		if (!success)
		{
			glGetProgramInfoLog(shader, 512, NULL, infoLog);
			Log::Error(type + " shader linking failed" + std::string(infoLog));
			return false;
			//std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
		}
	}
	return true;
}

bool Shader::Compile(const char* vertexPath, const char* fragPath)
{
	std::string vertexCode;
	std::string fragCode;
	std::ifstream vShaderFile;
	std::ifstream fShaderFile;

	vShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
	fShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);

	
	try
	{
		// Open files
		vShaderFile.open(vertexPath);
		fShaderFile.open(fragPath);
		std::stringstream vShaderStream, fShaderStream;
		// read file buffer contents into stream
		vShaderStream << vShaderFile.rdbuf();
		fShaderStream << fShaderFile.rdbuf();
		// close file handlers
		vShaderFile.close();
		fShaderFile.close();
		// convert stream into string
		vertexCode = vShaderStream.str();
		fragCode = fShaderStream.str();

	}
	catch (std::ifstream::failure& e)
	{
		Log::Error(std::string("Shader file read failed: ") + e.what());
		return false;
	}

	const char* vShaderCode = vertexCode.c_str();
	const char* fShaderCode = fragCode.c_str();

	unsigned vertex, frag;
	// vertex shader
	vertex = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertex, 1, &vShaderCode, NULL);
	glCompileShader(vertex);
	if (!CheckCompileErrors(vertex, "Vertex"))
		return false;

	// frag shader
	frag = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(frag, 1, &fShaderCode, NULL);
	glCompileShader(frag);
	if (!CheckCompileErrors(frag, "Fragment"))
		return false;

	// link shaders
	programID = glCreateProgram();
	glAttachShader(programID, vertex);
	glAttachShader(programID, frag);
	glLinkProgram(programID);
	if (!CheckCompileErrors(programID, "Program"))
		return false;

	// delete shaders
	glDeleteShader(vertex);
	glDeleteShader(frag);


	return true;
}

void Shader::Bind()
{
	if (programID == 0)
	{
		Log::Error("Attempted to bind an invalid shader program");
		return;
	}
	glUseProgram(programID);
}

void Shader::Unbind()
{
}



void Shader::Shutdown()
{
	if (programID != 0)
	{
		glDeleteProgram(programID);
		programID = 0;
	}
}

void Shader::setInt(const std::string& name, int value) const
{
	glUniform1i(glGetUniformLocation(programID, name.c_str()), value);
}

void Shader::setFloat(const std::string& name, float value) const
{
	glUniform1f(glGetUniformLocation(programID, name.c_str()), value);
}

void Shader::setVec2(const std::string& name, const Vec2& value) const
{
	glUniform2fv(glGetUniformLocation(programID, name.c_str()), 1, &value.x);
}

void Shader::setVec2(const std::string& name, float x, float y) const
{
	glUniform2f(glGetUniformLocation(programID, name.c_str()), x, y);
}

void Shader::setVec3(const std::string& name, const Vec3& value) const
{
	glUniform3fv(glGetUniformLocation(programID, name.c_str()), 1, &value.x);
}

void Shader::setVec3(const std::string& name, float x, float y, float z) const
{
	glUniform3f(glGetUniformLocation(programID, name.c_str()), x, y, z);
}

void Shader::setVec4(const std::string& name, const Vec4& value) const
{
	glUniform4fv(glGetUniformLocation(programID, name.c_str()), 1, &value.x);
}

void Shader::setVec4(const std::string& name, float x, float y, float z, float w) const
{
	glUniform4f(glGetUniformLocation(programID, name.c_str()), x, y, z, w);
}

void Shader::setMat4(const std::string& name, const Mat4& mat) const
{
	glUniformMatrix4fv(glGetUniformLocation(programID, name.c_str()), 1, GL_FALSE, mat.ptr());
}

void Shader::setBool(const std::string& name, bool value) const
{
	glUniform1i(glGetUniformLocation(programID, name.c_str()), value);
}

void Shader::setMaterial(const std::string& name, const Material& material) const
{
	setVec3(name + ".ambient", material.ambient);
	setVec3(name + ".diffuse", material.diffuse);
	setVec3(name + ".specular", material.specular);
	setFloat(name + ".shininess", material.shininess);
	setBool(name + ".hasDiffuseMap", material.hasDiffuseMap);
	if (material.hasDiffuseMap)
	{
		material.diffuseMap.Activate(0);
		setInt(name + ".diffuseMap", 0);
	}
	setBool(name + ".hasNormalMap", material.hasNormalMap);
	if (material.hasNormalMap)
	{
		material.normalMap.Activate(1);
		setInt(name + ".normalMap", 1);
	}
}

void Shader::setPointLight(const std::string& name, const PointLight& pLight) const
{
	setVec3(name + ".ambient", pLight.ambient);
	setVec3(name + ".diffuse", pLight.diffuse);
	setVec3(name + ".specular", pLight.specular);
	setVec3(name + ".position", pLight.position);
	setFloat(name + ".constant", pLight.constant);
	setFloat(name + ".linear", pLight.linear);
	setFloat(name + ".quadratic", pLight.quadratic);

}

void Shader::setDirectionLight(const std::string& name, const DirectionalLight& dLight) const
{
	setVec3(name + ".direction", dLight.direction);
	setVec3(name + ".ambient", dLight.ambient);
	setVec3(name + ".diffuse", dLight.diffuse);
	setVec3(name + ".specular", dLight.specular);
	
}

void Shader::setSpotLight(const std::string& name, const SpotLight& sLight) const
{
	setVec3(name + ".position", sLight.position);
	setVec3(name + ".direction", sLight.direction);
	setVec3(name + ".ambient", sLight.ambient);
	setVec3(name + ".diffuse", sLight.diffuse);
	setVec3(name + ".specular", sLight.specular);
	setFloat(name + ".cutOff", std::cos(sLight.cutOff));
	setFloat(name + ".cutOffOuter", std::cos(sLight.cutOffOuter));
	setFloat(name + ".constant", sLight.constant);
	setFloat(name + ".linear", sLight.linear);
	setFloat(name + ".quadratic", sLight.quadratic);
}
