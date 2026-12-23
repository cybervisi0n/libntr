# libntr Shader Packs

Shader packs allow overriding the rendering behavior of the 3D graphics with custom shaders. Shader packs currently consist of the following shader files:
 * default_vertex.glsl
 * default_default_fragment.glsl
 * default_post_process_vertex.glsl
 * default_post_process_fragment.glsl

All shader files shall start with `#version 420 core` as that is the version of GLSL the OpenGL backend targets.

An example shader pack is in the [example](example) folder. This folder can be copied to an app's shaderpacks folder directly.

## default_vertex.glsl
The default shader renders the 3D graphics and samples textures if any are available. 

The vertex shader has the following vertex layout:
```glsl
layout (location = 0) in vec3 v_position;
layout (location = 1) in vec3 v_normal;
layout (location = 2) in vec2 v_texCoord;
layout (location = 3) in vec4 v_color;
```

* v_position: Vertex position coordinates
* v_normal: Vertex normal coordinates, obtained from G3_NORMAL commands
* v_texCoord: Vertex texture coordinates, obtained from G3_TEXCOORD commands
* v_color: The vertex color, obtained from either G3_COLOR or calculated on G3_NORMAL commands


The vertex shader has the following outputs:
```glsl
smooth out vec2 vtxTexCoord;
smooth out vec4 vtxColor;
smooth out vec4 vtxCoords;
```

 * vtxTexCoord: Calculated texture coordinates
 * vtxColor: Calculated vertex color
 * vtxCoords: Calculated vertex coords

In many cases, this vertex shader is just a trivial shader that passes data directly to the fragment shader. Matrix multiplication is currently performed in software.

## default_fragment.glsl
The fragment shader takes the following inputs:
```glsl
smooth in vec2 vtxTexCoord;
smooth in vec4 vtxColor;
smooth in vec4 vtxCoords;
```


The fragment shader has the following outputs:
```glsl
out vec4 o_color;
out vec4 o_attr;
```

 * o_color: Output color
 * o_attr: Output attributes. Red channel is the polygon ID, green channel is the fog enable/disable flag


The fragment shader has the following uniforms
```glsl
uniform sampler2D u_texture;
uniform int u_useTexture;
uniform int u_polygonMode;
uniform int u_polygonId;
uniform int u_fogEnable;
uniform int u_opaqueOnly;
```
 * u_texture: Texture unit for texture sampling
 * u_useTexture: Set to 1 if this draw should sample from a texture
 * u_polygonMode: Which DS polygon mode is currently used. 0 is modulation mode (most common) where the texture and vertex color are blended
 * u_polygonId: Polygon ID (0-63). Should be divided by 63.0 and passed directly to o_attr.r for use in the post process shader
 * u_fogEnable: Polygon fog enable (0-1). Should be passed directly to o_attr.g for use in the post process shader
 * u_opaqueOnly: Only opaque fragments should render when set to 1. When drawing any geometry with transparent/translucent textures or alpha, the renderer makes 2 passes. The first pass is opaque only and depth writing is enabled. The second pass allows translucent pixels but depth writing is disabled.

## default_post_process_vertex.glsl
The post-processing shader runs after all 3D rendering in a frame is done and handles fog

The vertex shader is a trivial vertex shader that passes coordinates and a texture coordinate to the fragment shader. 3D geometry is not meant to be drawn using this shader. It is recommended to just copy the example version.

## default_post_process_fragment.glsl
The fragment shader has the following inputs:
```glsl
smooth in vec2 fragTexCoord;
smooth in vec4 coords;
```
* fragTexCoord: texture coordinates
* coords: position coordinates


The fragment shader has only one output: color


The fragment shader has the following uniforms:
```glsl
uniform sampler2D u_colorTexture;
uniform sampler2D u_depthTexture;
uniform sampler2D u_attrTexture;
uniform int u_useFog;
uniform int u_backPlaneFog;
uniform vec4 u_fogColor;
uniform float u_fogDepthBoundary[32];
uniform float u_fogDensity[32];
```
 * u_colorTexture: Color input texture unit
 * u_depthTexture: Depth input texture unit. Note: Depth from this texture is in the range (0.0,1.0), and needs to be transformed to the range (-1.0,1.0) for the fog to work correctly
 * u_attrTexture: Attribute texture unit. Red channel is polygon ID, green channel is the per-pixel fog enable flag.
 * u_useFog: Master fog enable/disable
 * u_backPlaneFog: Whether or not a back plane pixel has fog when no geometry is present on a pixel
 * u_fogColor: Fog color
 * u_fogDepthBoundary: Fog depth table with depth values in the range (-1.0,1.0)
 * u_fogDensity: Fog density table with density values from (0.0,1.0). Entries correspond to the depth boundary table.