#pragma once



class Texture
{
private:
	int width, height, nrChannels;
	unsigned char* data;
	unsigned int texture;
public:
	bool Load(const char* imgPath);
	void Initilize();
	void Bind() const;
	void Activate(unsigned int texNum) const;
	void Shutdown();

};