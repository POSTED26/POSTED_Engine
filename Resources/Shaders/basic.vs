#version 460 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTexCoord;
layout (location = 2) in vec3 aNorm;

//out vec3 ourColor; // out our color
//out vec2 TexCoord;
out vec3 normal;
out vec3 fragPos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform mat4 normalMat;


void main()
{
       gl_Position = projection * view * model * vec4(aPos, 1.0);
       normal = mat3(transpose(inverse(model))) * aNorm;
       fragPos = vec3(model * vec4(aPos, 1.0));
       //ourColor = aColor;
       //TexCoord = vec2(aTexCoord.x, aTexCoord.y);
};