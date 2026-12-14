R""(
#version 420 core

smooth in vec2 fragTexCoord;
smooth in vec4 coords;
out vec4 color;

uniform sampler2D u_texture;

void main()
{
    color = texture(u_texture, fragTexCoord);
}
)""