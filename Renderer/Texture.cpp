#include "Texture.h"

#include "../engine/Log.h"

#include <glad/gl.h>

#define STB_IMAGE_IMPLEMENTATION
#include "../external/STB_IMAGE/stb_image.h"

bool Texture::Load(const char* imgPath)
{
	stbi_set_flip_vertically_on_load(true);
	data = stbi_load(imgPath, &width, &height, &nrChannels, 0);
	if (data)
	{
		GLenum format = GL_RGB;
		if (nrChannels == 1)
			format = GL_RED;
		else if (nrChannels == 3)
			format = GL_RGB;
		else if (nrChannels == 4)
			format = GL_RGBA;

		Bind(); // Ensure this texture is bound before uploading
		glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);

		stbi_image_free(data);
		return true;
	}
	else
	{
		Log::Error("Failed to load texture");
		return false;
	}
	//stbi_image_free(data);
}

void Texture::Initilize()
{
	glGenTextures(1, &texture);
	Bind();
	// set the texture wrapping parameters
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);	// set texture wrapping to GL_REPEAT (default wrapping method)
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	// set texture filtering parameters
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
}

void Texture::Bind() const
{
	glBindTexture(GL_TEXTURE_2D, texture);
}

void Texture::Activate(unsigned int texNum) const // maybe pass in which texture you need like 0 for TEXTURE0, 1 for TEXTURE1
{

	// TODO: each tecure would utilize GL_TEXUTRE0 at this point, having more than one at a time doesnt work yet.
	glActiveTexture(GL_TEXTURE0 + texNum);
	Bind();
}

void Texture::Shutdown()
{
	if (texture != 0)
	{
		glDeleteTextures(1, &texture);
		texture = 0;
	}
}
