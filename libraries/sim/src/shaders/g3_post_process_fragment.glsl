R""(
#version 420 core

smooth in vec2 fragTexCoord;
smooth in vec4 coords;
out vec4 color;

uniform sampler2D u_colorTexture;
uniform sampler2D u_depthTexture;
uniform sampler2D u_attrTexture;

uniform int u_useFog;
uniform int u_backPlaneFog;
uniform vec4 u_fogColor;
uniform float u_fogDepthBoundary[32];
uniform float u_fogDensity[32];

void main()
{
    float depth = (texture(u_depthTexture, fragTexCoord).r * 2.0) - 1.0;
    color = texture(u_colorTexture, fragTexCoord);
    vec4 attr = texture(u_attrTexture, fragTexCoord);

    int useFog = 0;

    if(u_backPlaneFog == 1 && color.a < 0.1f) {
        useFog = 1;
    } else if(attr.g > 0.0) {
        useFog = 1;
    }

    useFog = useFog & u_useFog;

    if(useFog == 1) {
        float fogFactor = 0.0;
        if(depth < u_fogDepthBoundary[0]) {
            
            fogFactor = u_fogDensity[0];
        } else {
            int foundIdx = 31;
            for(int i=1; i<32; i++) {
                if(depth < u_fogDepthBoundary[i]) {
                    foundIdx = i;
                    break;
                }
            }
            if(foundIdx == 31) {
                fogFactor = u_fogDensity[foundIdx];
            } else {
                float interpolationFactor = (u_fogDepthBoundary[foundIdx-1] - depth) / (u_fogDepthBoundary[foundIdx] - u_fogDepthBoundary[foundIdx-1]);
                fogFactor = (u_fogDensity[foundIdx - 1] * (interpolationFactor)) + (u_fogDensity[foundIdx] * (1.0-interpolationFactor));
            }
        }
        color = mix(color, u_fogColor, fogFactor);
    }
}
)""