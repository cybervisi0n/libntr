#include "simulator/sim_OpenGlGraphicsBackend.hpp"

#include "simulator/sim.h"
#include "simulator/sim_opengl.h"
#include "screenquads.hpp"
#include "simulator/config/sim_config.h"
#include "simulator/sim_shaders.hpp"

namespace SIM {

static constexpr int BgTextureUnits[] = {0, 1, 2, 3};
static constexpr int ObjTextureUnits[] = {4, 5, 6, 7, 8};
static constexpr int ObjWindowTextureUnit = 9;

static void GenerateTexture(unsigned int& id, int width, int height) {
  #ifndef SDK_BUILD_ORBIS
  glGenTextures(1, &id);           
  glActiveTexture(GL_TEXTURE0);     
  glBindTexture(GL_TEXTURE_2D, id);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);   
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);   
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);        
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);        
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA,
               GL_UNSIGNED_BYTE, NULL);
  #endif
}

static void CompileShaderCommon(int id, const char * source) {
    #ifndef SDK_BUILD_ORBIS
    glShaderSource(id, 1, &source, NULL);
    glCompileShader(id);
    #endif
}

static void CompileVertexShader(int& id, const char * source) {
    #ifndef SDK_BUILD_ORBIS
    id = glCreateShader(GL_VERTEX_SHADER);
    CompileShaderCommon(id, source);
    #endif
}

static void CompileFragmentShader(int& id, const char * source) {
    #ifndef SDK_BUILD_ORBIS
    id = glCreateShader(GL_FRAGMENT_SHADER);
    CompileShaderCommon(id, source);
    #endif
}

static void LinkShader(int id, int vertex, int fragment) {
    #ifndef SDK_BUILD_ORBIS
    glAttachShader(id, vertex);
    glAttachShader(id, fragment);
    glLinkProgram(id);
    glValidateProgram(id);
    glUseProgram(id);
    #endif
}

OpenGlGraphicsBackend::OpenGlGraphicsBackend() {
  // Initialize OpenGL objects

  const auto * simConfig = SIM_GetConfigPtr();

  #ifndef SDK_BUILD_ORBIS
  glGenTextures(4, mBgTextures);
  glActiveTexture(GL_TEXTURE0);

  for (int i = 0; i < 4; i++) {
    glActiveTexture(GL_TEXTURE0 + BgTextureUnits[i]);
    glBindTexture(GL_TEXTURE_2D, mBgTextures[i]);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, SIM_NDS_SCREEN_WIDTH,
                 SIM_NDS_SCREEN_HEIGHT * 2, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
  }

  glGenTextures(5, mObjTextures);
  glActiveTexture(GL_TEXTURE0);

  for (int i = 0; i < 5; i++) {
    glActiveTexture(GL_TEXTURE0 + ObjTextureUnits[i]);
    glBindTexture(GL_TEXTURE_2D, mObjTextures[i]);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, SIM_NDS_SCREEN_WIDTH,
                 SIM_NDS_SCREEN_HEIGHT * 2, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
  }

  GenerateTexture(mDummyScreenTexture, SIM_NDS_SCREEN_WIDTH,
                  SIM_NDS_SCREEN_HEIGHT * 2);
  GenerateTexture(mObjWindowTexture, SIM_NDS_SCREEN_WIDTH,
                  SIM_NDS_SCREEN_HEIGHT * 2);

  // 3D Framebuffer render texture
  glGenFramebuffers(1, &mG3FrameBuffer);
  glBindFramebuffer(GL_FRAMEBUFFER, mG3FrameBuffer);
  glGenTextures(1, &mG3RenderTexture);
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, mG3RenderTexture);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D,
                         mG3RenderTexture, 0);
  glGenRenderbuffers(1, &mG3RenderBuffer);
  glBindRenderbuffer(GL_RENDERBUFFER, mG3RenderBuffer);
  SIM_SetInternalResolution(simConfig->internalResolutionScale);
  glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT,
                            GL_RENDERBUFFER, mG3RenderBuffer);

  // Unbind all that stuff
  glBindFramebuffer(GL_FRAMEBUFFER, 0);
  glBindRenderbuffer(GL_RENDERBUFFER, 0);

  glGenFramebuffers(1, &mG2FrameBuffer);
  glBindFramebuffer(GL_FRAMEBUFFER, 0);

  // Setup G3 Shader Program
  mG3ShaderProgram = glCreateProgram();
  CompileVertexShader(mG3VertexShader, SIM::G3VertexShader);
  CompileFragmentShader(mG3FragmentShader, SIM::G3FragmentShader);
  LinkShader(mG3ShaderProgram, mG3VertexShader, mG3FragmentShader);

  // Setup G2 Shader Program
  mG2ShaderProgram = glCreateProgram();
  CompileVertexShader(mG2VertexShader, SIM::G2VertexShader);
  CompileFragmentShader(mG2FragmentShader, SIM::G2FragmentShader);
  LinkShader(mG2ShaderProgram, mG2VertexShader, mG2FragmentShader);

  GLint texUnitLoc = glGetUniformLocation(mG2ShaderProgram, "myTexture");
  glProgramUniform1i(mG2ShaderProgram, texUnitLoc, 0);

  // Set up the texture units in the shader
  glUniform1iv(glGetUniformLocation(mG2ShaderProgram, "bgTexture"), 4,
               BgTextureUnits);
  glUniform1iv(glGetUniformLocation(mG2ShaderProgram, "objTexture"), 5,
               ObjTextureUnits);

  glGenVertexArrays(1, &mG2VertexArray);
  glBindVertexArray(mG2VertexArray);
  glGenBuffers(1, &mG2VertexBuffer);

  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  #endif
}

OpenGlGraphicsBackend::~OpenGlGraphicsBackend() {
    
}

void OpenGlGraphicsBackend::Activate2D() {}
void OpenGlGraphicsBackend::Activate3D() {}
void OpenGlGraphicsBackend::Set2DParameters() {}
void OpenGlGraphicsBackend::SetInternalResolution(int internalRes) {
  mInternalResolution = internalRes;

  #ifndef SDK_BUILD_ORBIS
  glBindTexture(GL_TEXTURE_2D, mG3RenderTexture);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8,
               SIM_NDS_SCREEN_WIDTH * mInternalResolution,
               SIM_NDS_SCREEN_HEIGHT * 2 * mInternalResolution,
               0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);

  glBindRenderbuffer(GL_RENDERBUFFER, mG3RenderBuffer);
  glRenderbufferStorage(
      GL_RENDERBUFFER, GL_DEPTH24_STENCIL8,
      SIM_NDS_SCREEN_WIDTH * mInternalResolution,
      SIM_NDS_SCREEN_HEIGHT * 2 * mInternalResolution);
  #endif
}
void OpenGlGraphicsBackend::DrawScreenQuad() {
#ifdef SDK_TRACY_ENABLE
  TracyCZone(ctx, 1);
#endif
#ifndef SDK_BUILD_ORBIS
  glBindVertexArray(mG2VertexArray);
  glBindBuffer(GL_ARRAY_BUFFER, mG2VertexBuffer);
  const auto * simConfig = SIM_GetConfigPtr();
  SIM::G3::RenderVertex *quadArray = SIM::GetScreenQuadArray(simConfig->screenLayout,
                                                     simConfig->swapScreens);
  int arrayCount = SIM::GetScreenQuadVertexCount(simConfig->screenLayout,
                                                simConfig->swapScreens);

  glBufferData(GL_ARRAY_BUFFER, sizeof(SIM::G3::RenderVertex) * arrayCount, quadArray,
               GL_STATIC_DRAW);

  glEnableVertexAttribArray(0);
  glEnableVertexAttribArray(1);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(SIM::G3::RenderVertex),
                        (void *)offsetof(SIM::G3::RenderVertex, x));
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(SIM::G3::RenderVertex),
                        (void *)offsetof(SIM::G3::RenderVertex, s));

  glDrawArrays(GL_TRIANGLES, 0, arrayCount);
#endif
#ifdef SDK_TRACY_ENABLE
  TracyCZoneEnd(ctx);
#endif
}

}

