#version 460 core


struct Material
{
   vec3 ambient;
   vec3 diffuse;
   vec3 specular;
   float shininess;
   bool hasDiffuseMap;
   sampler2D diffuseMap;
   bool hasNormalMap;
   sampler2D normalMap;
};

struct PointLight
{
   vec3 ambient;
   vec3 diffuse;
   vec3 specular;
   vec3 position;
};

//in vec3 ourColor;
in vec2 TexCoord;
in vec3 normal;
//in vec3 lightPos;
in vec3 fragPos;
in mat3 tbn;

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
      vec3 norm = normalize(normal);
      if(material.hasNormalMap)
      {
         vec3 normMap = texture(material.normalMap, TexCoord).rgb;
         normMap = normMap * 2.0 - 1.0; // 0-1 -> -1-1
         //normMap.y = -normMap.y;
         norm = normalize(tbn * normMap);
      }
      vec3 lightDir = normalize(pLight.position - fragPos);
      float diff = max(dot(norm, lightDir), 0.0f);

      vec3 ambient;
      vec3 diffuse;

      if (material.hasDiffuseMap)
      {
         vec3 texColor = texture(material.diffuseMap, TexCoord).rgb;
         ambient = pLight.ambient * texColor;
         diffuse = pLight.diffuse * (diff * texColor);
      }
      else
      {
         ambient = pLight.ambient * material.ambient;
         diffuse = pLight.diffuse * (diff * material.diffuse);
      }

      vec3 viewDir = normalize(viewPos - fragPos);
      vec3 reflectDir = reflect(-lightDir, norm);
      float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
      vec3 specular = pLight.specular * (spec * material.specular);

      vec3 result = (ambient + diffuse + specular);
      FragColor = vec4(result, 1.0f);
   }
   else
   {
      FragColor = vec4(material.ambient, 1.0f);
   }
}