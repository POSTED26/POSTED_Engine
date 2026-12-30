#version 460 core


#define MAX_POINT_LIGHTS 4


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
uniform PointLight pLight2;
uniform PointLight pLight3;
uniform PointLight pLight4;
uniform DirectionLight dLight;
uniform SpotLight sLight;
uniform int lightType;
uniform bool isDirLightEnabled;
uniform bool isPointLightEnabled;
uniform bool isSpotLightEnabled;
uniform PointLight pointLights[MAX_POINT_LIGHTS];
uniform int numPointLights;






vec3 CalcPointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir)
{
   vec3 lightDir = normalize(light.position - fragPos);
   float diff = max(dot(normal, lightDir), 0.0);
    // specular shading
   vec3 ambient;
   vec3 diffuse;
   vec3 specular;
   if(material.hasDiffuseMap)
   {
     vec4 texColor = texture(material.diffuseMap, TexCoord).rgba;
     if(texColor.a < 0.5)
         discard;
     ambient = light.ambient * texColor.rgb;
     diffuse = light.diffuse * (diff * texColor.rgb);
   }
   else
   {
     ambient = light.ambient * material.ambient;
     diffuse = light.diffuse * (diff * material.diffuse);
   }

    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    // attenuation
    float distance = length(light.position - fragPos);
    float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));    
    // combine results
    //vec3 ambient = light.ambient * vec3(texture(material.diffuse, TexCoord));
    //vec3 diffuse = light.diffuse * diff * vec3(texture(material.diffuse, TexCoord));
    specular = light.specular * (spec * material.specular);
    ambient *= attenuation;
    diffuse *= attenuation;
    specular *= attenuation;
    return (ambient + diffuse + specular);
}

vec3 CalcDirLight(DirectionLight light, vec3 normal, vec3 viewDir)
{
   vec3 lightDir = normalize(-light.direction);
    // diffuse shading
    float diff = max(dot(normal, lightDir), 0.0);
    // specular shading
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    if(material.hasDiffuseMap)
    {
      vec4 texColor = texture(material.diffuseMap, TexCoord).rgba;
      if(texColor.a < 0.5)
          discard;
      ambient = light.ambient * texColor.rgb;
      diffuse = light.diffuse * (diff * texColor.rgb);
    }
    else
    {
      ambient = light.ambient * material.ambient;
      diffuse = light.diffuse * (diff * material.diffuse);
    }
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    // combine results
    //vec3 ambient = light.ambient * vec3(texture(material.diffuse, TexCoord));
    //vec3 diffuse = light.diffuse * diff * vec3(texture(material.diffuse, TexCoord));
    specular = light.specular * (spec * material.specular);
    return (ambient + diffuse + specular);
}
vec3 CalcSpotLight(SpotLight light, vec3 normal, vec3 fragPos, vec3 viewDir)
{
    vec3 lightDir = normalize(light.position - fragPos);
    // diffuse shading
    float diff = max(dot(normal, lightDir), 0.0);
    // specular shading
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    if(material.hasDiffuseMap)
    {
      vec4 texColor = texture(material.diffuseMap, TexCoord).rgba;
      if(texColor.a < 0.5)
          discard;
      ambient = light.ambient * texColor.rgb;
      diffuse = light.diffuse * (diff * texColor.rgb);
    }
    else
    {
      ambient = light.ambient * material.ambient;
      diffuse = light.diffuse * (diff * material.diffuse);
    }

    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    // attenuation
    float distance = length(light.position - fragPos);
    float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));    
    // spotlight intensity
    float theta = dot(lightDir, normalize(-light.direction)); 
    float epsilon = light.cutOff - light.cutOffOuter;
    float intensity = clamp((theta - light.cutOffOuter) / epsilon, 0.0, 1.0);
    // combine results
    //vec3 ambient = light.ambient * vec3(texture(material.diffuse, TexCoord));
    //vec3 diffuse = light.diffuse * diff * vec3(texture(material.diffuse, TexCoord));
    specular = light.specular * (spec * material.specular);
    ambient *= attenuation * intensity;
    diffuse *= attenuation * intensity;
    specular *= attenuation * intensity;
    return (ambient + diffuse + specular);
}

void main()
{

   if(isLighting)
   {
      vec3 norm = normalize(normal);
      vec3 viewDir = normalize(viewPos - fragPos);
      if(material.hasNormalMap)
      {
         vec3 normMap = texture(material.normalMap, TexCoord).rgb;
         normMap = normMap * 2.0 - 1.0; // 0-1 -> -1-1
         //normMap.y = -normMap.y;
         norm = normalize(tbn * normMap);
      }
      vec3 result = vec3(0.0,0.0,0.0); 
      if(isDirLightEnabled)
         result += CalcDirLight(dLight, norm, viewDir);
      if (isPointLightEnabled)
      {
         int count = clamp(numPointLights, 0, MAX_POINT_LIGHTS);
         for(int i = 0; i < count; i++)
         {
            result += CalcPointLight(pointLights[i], norm, fragPos, viewDir);
         }
      }
      if(isSpotLightEnabled)
      {
         result += CalcSpotLight(sLight, norm, fragPos, viewDir);
      }



      //vec3 lightDir;
      //if(lightType == 0)
      //{
      //   lightDir = normalize(-dLight.direction);
      //}
      //else if(lightType == 1)
      //{
      //   lightDir = normalize(pLight.position - fragPos);
      //}
      //else
      //{
      //   lightDir = normalize(sLight.position - fragPos);
      //}
      //float diff = max(dot(norm, lightDir), 0.0f);

      //vec3 ambient;
      //vec3 diffuse;
      //vec3 specular;

      //if (material.hasDiffuseMap)
      //{
      //   vec3 texColor = texture(material.diffuseMap, TexCoord).rgb;
      //   if(lightType == 0)
      //   {
      //      ambient = dLight.ambient * texColor;
      //      diffuse = dLight.diffuse * (diff * texColor);
      //   }
      //   else if(lightType == 1)
      //   {
      //      ambient = pLight.ambient * texColor;
      //      diffuse = pLight.diffuse * (diff * texColor);
      //   }
      //   else
      //   {
      //      ambient = sLight.ambient * texColor;
      //      diffuse = sLight.diffuse * (diff * texColor);
      //   }
      //   
      //}
      //else
      //{
      //   if(lightType == 0)
      //   {
      //      ambient = dLight.ambient * material.ambient;
      //      diffuse = dLight.diffuse * (diff * material.diffuse);
      //   }
      //   else if(lightType == 1)
      //   {
      //      ambient = pLight.ambient * material.ambient;
      //      diffuse = pLight.diffuse * (diff * material.diffuse);
      //   }
      //   else
      //   {
      //      ambient = sLight.ambient * material.ambient;
      //      diffuse = sLight.diffuse * (diff * material.diffuse);
      //   }
      //   
      //}

      
      //vec3 reflectDir = reflect(-lightDir, norm);
      //float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
      //if(lightType == 0)
      //   specular = dLight.specular * (spec * material.specular);
      //else if(lightType ==1)
      //{
      //   specular = pLight.specular * (spec * material.specular);
      //   float distance = length(pLight.position - fragPos);
      //   float atten = 1.0 / (pLight.constant + pLight.linear * distance + pLight.quadratic * (distance * distance));
      //   ambient *= atten;
      //   diffuse *= atten;
      //   specular *= atten;
      //}
      //else
      //{
      //   specular = sLight.specular * (spec * material.specular);
      //   // SpotLight
      //   float theta = dot(lightDir, normalize(-sLight.direction));
      //   float epsilon = (sLight.cutOff - sLight.cutOffOuter);
      //   float intensity = clamp((theta - sLight.cutOffOuter) / epsilon, 0.0, 1.0);
      //   diffuse *= intensity;
      //   specular *= intensity;
      //   float distance = length(sLight.position - fragPos);
      //   float atten = 1.0 / (sLight.constant + sLight.linear * distance + sLight.quadratic * (distance * distance));
      //   ambient *= atten;
      //   diffuse *= atten;
      //   specular *= atten;
      //}
      //vec3 result = (ambient + diffuse + specular);
      FragColor = vec4(result, 1.0f);
   }
   else
   {
      FragColor = vec4(material.ambient, 1.0f);
   }
}