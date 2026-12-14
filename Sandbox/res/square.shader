#shader vertex
#version 410 core

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aUv;

uniform mat4 u_ViewProjectionMatrix;
uniform mat4 u_ModelMatrix;

out vec2 TexCoord;
out vec3 Normal;
out vec3 WorldPosition;

void main()
{
    TexCoord = aUv;
    vec4 worldPosition = u_ModelMatrix * vec4(aPos, 1.0);
    WorldPosition = worldPosition.xyz;
    Normal = mat3(transpose(inverse(u_ModelMatrix))) * aNormal;
    gl_Position = u_ViewProjectionMatrix * worldPosition;
}

#shader fragment
#version 410 core

out vec4 FragColor;

in vec2 TexCoord;
in vec3 Normal;
in vec3 WorldPosition;
uniform vec4 u_LightPosition;

void main()
{
    vec3 baseColor = vec3(TexCoord, 1.0 - TexCoord.x);
    vec3 lightDir = normalize(u_LightPosition.xyz - WorldPosition);

    float diffuse = max(dot(normalize(Normal), lightDir), 0.0);
    float ambient = 0.2;

    FragColor = vec4(baseColor * (ambient + diffuse), 1.0);
}