R""(
#version 420 core

uniform sampler2D u_texture;
uniform int u_useTexture;
uniform int u_polygonMode;

// Inputs from vertex shader
smooth in vec2 vtxTexCoord;
smooth in vec4 vtxColor;
smooth in vec4 vtxCoords;

// Final output color
out vec4 color;

void main()
{
    if( u_useTexture == 1 ) {
        if(u_polygonMode == 0) {
            color.r = texture(u_texture, vtxTexCoord).r * vtxColor.r;
            color.g = texture(u_texture, vtxTexCoord).g * vtxColor.g;
            color.b = texture(u_texture, vtxTexCoord).b * vtxColor.b;
            color.a = texture(u_texture, vtxTexCoord).a * vtxColor.a;
        } else {
            color = texture(u_texture, vtxTexCoord);
        }
        if( texture(u_texture, vtxTexCoord).a < 0.05) {
            discard;
        }
    } else {
        color = vtxColor;
    }
}
)""