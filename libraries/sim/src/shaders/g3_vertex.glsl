R""(
#version 420 core

layout (location = 0) in vec3 v_position;
layout (location = 1) in vec3 v_normal;
layout (location = 2) in vec2 v_texCoord;
layout (location = 3) in vec4 v_color;

smooth out vec2 vtxTexCoord;
smooth out vec4 vtxColor;
smooth out vec4 vtxCoords;

void main()
{
    gl_Position = vec4(v_position.x, v_position.y, v_position.z, 1.0);
    vtxCoords = vec4(v_position.x, v_position.y, v_position.z, 1.0);
    vtxTexCoord = vec2(v_texCoord.x, v_texCoord.y);
    vtxColor = v_color;
}
)""
