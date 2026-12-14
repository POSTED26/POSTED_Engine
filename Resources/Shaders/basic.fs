#version 460 core


struct Material
{
   vec3 ambient;
   vec3 diffuse;
   vec3 specular;
   float shininess;
};

struct PointLight
{
   vec3 ambient;
   vec3 diffuse;
   vec3 specular;
   vec3 position;
};

//in vec3 ourColor;
//in vec2 TexCoord;
in vec3 normal;
//in vec3 lightPos;
in vec3 fragPos;

out vec4 FragColor;

uniform sampler2D texture1;
uniform vec3 lightColor;
uniform vec3 objectColor;
uniform vec3 lightPos;
uniform vec3 viewPos;
uniform bool isLighting;
uniform float ambientStrength;
uniform float specularStrength;
uniform int shininess;
uniform Material material;
uniform PointLight pLight;

void main()
{
   if(isLighting)
   {
   //float ambientStrength = 0.1;
   vec3 ambient = pLight.ambient * material.ambient;

   // diffuse
   vec3 norm = normalize(normal);
   vec3 lightDir = normalize(pLight.position - fragPos);
   float diff = max(dot(norm, lightDir), 0.0f);
   vec3 diffuse = pLight.diffuse * (diff * material.diffuse);

   //float specStrength = 0.5f;
   vec3 viewDir = normalize(viewPos - fragPos);
   vec3 relectDir = reflect(-lightDir, norm);
   float spec = pow(max(dot(viewDir, relectDir), 0.0), material.shininess);
   vec3 specular = pLight.specular * (spec * material.specular);

   vec3 result = (ambient + diffuse + specular);
   //FragColor = texture(texture1, TexCoord);
   FragColor = vec4(result, 1.0f); //vec4(1.0f, 0.5f, 0.2f, 1.0f);
   }
   else
   {
      FragColor = vec4(material.ambient, 1.0f);
   }
}