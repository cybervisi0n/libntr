R""(
#version 420 core

uniform sampler2D u_texture;
uniform int u_useTexture;
uniform int u_polygonMode;
uniform int u_useFog;
uniform vec4 u_fogColor;
uniform float u_fogDepthBoundary[32];
uniform float u_fogDensity[32];

// Inputs from vertex shader
smooth in vec2 vtxTexCoord;
smooth in vec4 vtxColor;
smooth in vec4 vtxCoords;

// Final output color
out vec4 color;

void main()
{
    vec4 shadedColor;
    if( u_useTexture == 1 ) {
        if(u_polygonMode == 0) {
            shadedColor.r = texture(u_texture, vtxTexCoord).r * vtxColor.r;
            shadedColor.g = texture(u_texture, vtxTexCoord).g * vtxColor.g;
            shadedColor.b = texture(u_texture, vtxTexCoord).b * vtxColor.b;
            shadedColor.a = texture(u_texture, vtxTexCoord).a * vtxColor.a;
        } else {
            shadedColor = texture(u_texture, vtxTexCoord);
        }
        if( texture(u_texture, vtxTexCoord).a < 0.05) {
            discard;
        }
    } else {
        shadedColor = vtxColor;
    }
    
    if(u_useFog == 1) {
        float fog_maxdist = 1.0;
        float fog_mindist = 0.5;
        float dist = length(vtxCoords.xyz);
        float fogFactor = 0.0;
        if(vtxCoords.z < u_fogDepthBoundary[0]) {
            
            fogFactor = u_fogDensity[0];
        } else {
            int foundIdx = 31;
            for(int i=1; i<32; i++) {
                if(vtxCoords.z < u_fogDepthBoundary[i]) {
                    foundIdx = i;
                    break;
                }
            }
            if(foundIdx == 31) {
                fogFactor = u_fogDensity[foundIdx];
            } else {
                float interpolationFactor = (u_fogDepthBoundary[foundIdx-1] - vtxCoords.z) / (u_fogDepthBoundary[foundIdx] - u_fogDepthBoundary[foundIdx-1]);
                fogFactor = (u_fogDensity[foundIdx - 1] * (interpolationFactor)) + (u_fogDensity[foundIdx] * (1.0-interpolationFactor));
            }
        }
        color = mix(shadedColor, u_fogColor, fogFactor);
    } else {
     color = shadedColor;
    }
}
)""