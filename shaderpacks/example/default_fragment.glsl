#version 420 core

uniform sampler2D u_texture;
uniform int u_useTexture;
uniform int u_polygonMode;

// PolygonAttr
uniform int u_polygonId;
uniform int u_fogEnable;
uniform int u_opaqueOnly;

// Inputs from vertex shader
smooth in vec2 vtxTexCoord;
smooth in vec4 vtxColor;
smooth in vec4 vtxCoords;

// Final output
out vec4 o_color;
out vec4 o_attr;

void main()
{
    if( u_useTexture == 1 ) {
        if(u_polygonMode == 0) {
            // Swap texture color channels
            o_color.g = texture(u_texture, vtxTexCoord).r * vtxColor.r;
            o_color.r = texture(u_texture, vtxTexCoord).g * vtxColor.g;
            o_color.b = texture(u_texture, vtxTexCoord).b * vtxColor.b;
            o_color.a = texture(u_texture, vtxTexCoord).a * vtxColor.a;
        } else {
            o_color = texture(u_texture, vtxTexCoord);
        }
        if( texture(u_texture, vtxTexCoord).a < 0.05) {
            discard;
        }
    } else {
        o_color = vtxColor;
    }

    if((u_opaqueOnly == 1) && (o_color.a < 1.0)) {
        discard;
    }

    o_attr = vec4(float(u_polygonId) / 63.0, float(u_fogEnable), 0.0, 1.0);
}
