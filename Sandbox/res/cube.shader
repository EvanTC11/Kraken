#shader vertex
#version 330 core

layout(location = 0) in vec3 aPos;
layout(location = 2) in vec2 aUv;

uniform mat4 u_ViewProjectionMatrix;
uniform mat4 u_ModelMatrix;

out vec2 TexCoord;

void main()
{
    TexCoord = aUv;
    gl_Position = u_ViewProjectionMatrix * u_ModelMatrix * vec4(aPos, 1.0);
}

#shader fragment
#version 330 core

out vec4 FragColor;
in vec2 TexCoord;
uniform sampler2D u_Texture;

void main()
{
    FragColor = texture(u_Texture, TexCoord);
}