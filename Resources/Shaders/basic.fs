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
   float constant;
   float linear;
   float quadratic;
};

struct DirectionLight
{
   vec3 direction;
   vec3 ambient;
   vec3 diffuse;
   vec3 specular;
};

struct SpotLight
{
   vec3 position;
   vec3 direction;
   vec3 ambient;
   vec3 diffuse;
   vec3 specular;
   float cutOff;
   float cutOffOuter;
   float constant;
   float linear;
   float quadratic;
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
uniform DirectionLight dLight;
uniform SpotLight sLight;
uniform int lightType;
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
      vec3 lightDir;
      if(lightType == 0)
      {
         lightDir = normalize(-dLight.direction);
      }
      else if(lightType == 1)
      {
         lightDir = normalize(pLight.position - fragPos);
      }
      else
      {
         lightDir = normalize(sLight.position - fragPos);
      }
      float diff = max(dot(norm, lightDir), 0.0f);

      vec3 ambient;
      vec3 diffuse;
      vec3 specular;

      if (material.hasDiffuseMap)
      {
         vec3 texColor = texture(material.diffuseMap, TexCoord).rgb;
         if(lightType == 0)
         {
            ambient = dLight.ambient * texColor;
            diffuse = dLight.diffuse * (diff * texColor);
         }
         else if(lightType == 1)
         {
            ambient = pLight.ambient * texColor;
            diffuse = pLight.diffuse * (diff * texColor);
         }
         else
         {
            ambient = sLight.ambient * texColor;
            diffuse = sLight.diffuse * (diff * texColor);
         }
         
      }
      else
      {
         if(lightType == 0)
         {
            ambient = dLight.ambient * material.ambient;
            diffuse = dLight.diffuse * (diff * material.diffuse);
         }
         else if(lightType == 1)
         {
            ambient = pLight.ambient * material.ambient;
            diffuse = pLight.diffuse * (diff * material.diffuse);
         }
         else
         {
            ambient = sLight.ambient * material.ambient;
            diffuse = sLight.diffuse * (diff * material.diffuse);
         }
         
      }

      vec3 viewDir = normalize(viewPos - fragPos);
      vec3 reflectDir = reflect(-lightDir, norm);
      float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
      if(lightType == 0)
         specular = dLight.specular * (spec * material.specular);
      else if(lightType ==1)
      {
         specular = pLight.specular * (spec * material.specular);
         float distance = length(pLight.position - fragPos);
         float atten = 1.0 / (pLight.constant + pLight.linear * distance + pLight.quadratic * (distance * distance));
         ambient *= atten;
         diffuse *= atten;
         specular *= atten;
      }
      else
      {
         specular = sLight.specular * (spec * material.specular);
         // SpotLight
         float theta = dot(lightDir, normalize(-sLight.direction));
         float epsilon = (sLight.cutOff - sLight.cutOffOuter);
         float intensity = clamp((theta - sLight.cutOffOuter) / epsilon, 0.0, 1.0);
         diffuse *= intensity;
         specular *= intensity;
         float distance = length(sLight.position - fragPos);
         float atten = 1.0 / (sLight.constant + sLight.linear * distance + sLight.quadratic * (distance * distance));
         ambient *= atten;
         diffuse *= atten;
         specular *= atten;
      }
      vec3 result = (ambient + diffuse + specular);
      FragColor = vec4(result, 1.0f);
   }
   else
   {
      if(lightType == 0)
         FragColor = vec4(dLight.ambient, 1.0);
      FragColor = vec4(material.ambient, 1.0f);
   }
}