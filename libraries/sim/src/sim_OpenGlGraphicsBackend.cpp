#include "simulator/sim_OpenGlGraphicsBackend.hpp"

#include "simulator/sim.h"
#include "simulator/sim_opengl.h"
#include "screenquads.hpp"
#include "simulator/config/sim_config.h"
#include "simulator/sim_shaders.hpp"
#include "simulator/sim_g3_GlobalState.hpp"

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
  SetInternalResolution(simConfig->internalResolutionScale);
  glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT,
                            GL_RENDERBUFFER, mG3RenderBuffer);

  // Check FBO status
  int fboStatus = glCheckFramebufferStatus(GL_FRAMEBUFFER);
  if (fboStatus != GL_FRAMEBUFFER_COMPLETE) {
    printf("Framebuffer error: %d\n", fboStatus);
  }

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

void OpenGlGraphicsBackend::Init3DRenderer() {
  SIM::G3::GetGlobalState().InitGlRenderer();
  SIM::G3::GetGlobalState().GetGlRenderer()->SetShaderProgramId(mG3ShaderProgram);
}

void OpenGlGraphicsBackend::Activate2D() {
  #ifndef SDK_BUILD_ORBIS
  glBindFramebuffer(GL_FRAMEBUFFER, 0);
  glBindRenderbuffer(GL_RENDERBUFFER, 0);
  glUseProgram(mG2ShaderProgram);

  glDisable(GL_DEPTH_TEST);
  glDisable(GL_CULL_FACE);
  #endif
}

void OpenGlGraphicsBackend::Activate3D() {
  #ifndef SDK_BUILD_ORBIS
  glBindFramebuffer(GL_FRAMEBUFFER, mG3FrameBuffer);
  glBindRenderbuffer(GL_RENDERBUFFER, mG3RenderBuffer);

  // Setup 3D Viewport
  if (s_reg_GX_POWCNT >> 15) {
    glViewport(0, SIM_NDS_SCREEN_HEIGHT * mInternalResolution,
               SIM_NDS_SCREEN_WIDTH * mInternalResolution,
               SIM_NDS_SCREEN_HEIGHT * mInternalResolution);
  } else {
    glViewport(0, 0,
               SIM_NDS_SCREEN_WIDTH * mInternalResolution,
               SIM_NDS_SCREEN_HEIGHT * mInternalResolution);
  }

  // Activate 3D shader
  glUseProgram(mG3ShaderProgram);

  glEnable(GL_DEPTH_TEST);
  glEnable(GL_CULL_FACE);

  glCullFace(GL_FRONT);
  glFrontFace(GL_CW);
  #endif
}

void OpenGlGraphicsBackend::Set2DLayerOrder(const u8 * bgEnabled, const int * bgOrder, const int * bgPriorities) {
  #ifndef SDK_BUILD_ORBIS
  glUniform1iv(glGetUniformLocation(mG2ShaderProgram, "bgOrder"), 4, bgOrder);
  glUniform1iv(glGetUniformLocation(mG2ShaderProgram, "bgPriorities"), 4,
               bgPriorities);
  #endif

  for(int i=0; i < 4; i++) {
    mBgEnabled[i] = (bgEnabled[i] != 0);
  }
}

void OpenGlGraphicsBackend::Set2DBlend(u16 bldcnt, u16 bldalpha, u16 bldy) {
  #ifndef SDK_BUILD_ORBIS
  glProgramUniform1i(mG2ShaderProgram,
                     glGetUniformLocation(mG2ShaderProgram, "bldcnt"), bldcnt);
  glProgramUniform1i(mG2ShaderProgram,
                     glGetUniformLocation(mG2ShaderProgram, "bldalpha"),
                     bldalpha);
  glProgramUniform1i(mG2ShaderProgram,
                     glGetUniformLocation(mG2ShaderProgram, "bldy"), bldy);
  #endif
}

void OpenGlGraphicsBackend::SetBackdropColor(u8 r, u8 g, u8 b) {
  #ifndef SDK_BUILD_ORBIS
  glProgramUniform4f(mG2ShaderProgram,
                     glGetUniformLocation(mG2ShaderProgram, "backdropColor"),
                     (float)r / 255.0f, (float)g / 255.0f,
                     (float)b / 255.0f, 1.0f);
  #endif
}
void OpenGlGraphicsBackend::SetMasterBright(float masterBrightFactor, int masterBrightMode) {
  #ifndef SDK_BUILD_ORBIS
  glProgramUniform1f(
      mG2ShaderProgram,
      glGetUniformLocation(mG2ShaderProgram, "inMasterBrightFactor"),
      masterBrightFactor);
  glProgramUniform1i(
      mG2ShaderProgram,
      glGetUniformLocation(mG2ShaderProgram, "inMasterBrightMode"),
      masterBrightMode);
  #endif
}

void OpenGlGraphicsBackend::Set2DParameters(int topScreen, u32 dispcnt, u16 winout, u8 bg0as3d) {
  #ifndef SDK_BUILD_ORBIS
  glProgramUniform1i(mG2ShaderProgram,
                     glGetUniformLocation(mG2ShaderProgram, "topScreen"),
                     topScreen);
  glProgramUniform1i(mG2ShaderProgram,
                     glGetUniformLocation(mG2ShaderProgram, "dispcnt"),
                     dispcnt);
  glProgramUniform1i(mG2ShaderProgram,
                     glGetUniformLocation(mG2ShaderProgram, "winout"), winout);
  glProgramUniform1i(mG2ShaderProgram,
                     glGetUniformLocation(mG2ShaderProgram, "bg0as3d"),
                     bg0as3d);

  mBg0As3d = bg0as3d;
  #endif
}

void OpenGlGraphicsBackend::SetBGTextures(
  const u8 * bg0Data,
  const u8 * bg1Data,
  const u8 * bg2Data,
  const u8 * bg3Data
) {
  const u8 * bgDataArray[] = {bg0Data, bg1Data, bg2Data, bg3Data};

  for(int i=0; i < 4; i++) {
    glActiveTexture(GL_TEXTURE0 + BgTextureUnits[i]);
    if(mBgEnabled[i]) {
      glBindTexture(GL_TEXTURE_2D, mBgTextures[i]);

      glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, SIM_NDS_SCREEN_WIDTH,
                      SIM_NDS_SCREEN_HEIGHT * 2, GL_RGBA, GL_UNSIGNED_BYTE,
                      (void *)bgDataArray[i]);
    } else {
      glBindTexture(GL_TEXTURE_2D, mDummyScreenTexture);
    }
  }
}

void OpenGlGraphicsBackend::SetOBJTextures(
  const u8 * obj0Data,
  const u8 * obj1Data,
  const u8 * obj2Data,
  const u8 * obj3Data,
  const u8 * obj4Data
) {
  const u8 * objDataArray[] = {obj0Data, obj1Data, obj2Data, obj3Data, obj4Data};
  // NOTE: in sim_main, this only went through 0-3, keeping it the same for now but it might be incorrect
  for(int i=0; i < 4; i++) {
    glActiveTexture(GL_TEXTURE0 + ObjTextureUnits[i]);
    glBindTexture(GL_TEXTURE_2D, mObjTextures[i]);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, SIM_NDS_SCREEN_WIDTH,
                    SIM_NDS_SCREEN_HEIGHT * 2, GL_RGBA, GL_UNSIGNED_BYTE,
                    (void *)objDataArray[i]);
  }
}

void OpenGlGraphicsBackend::SetOBJWindowTexture(const u8 * objWindowData) {
  #ifndef SDK_BUILD_ORBIS
  glActiveTexture(GL_TEXTURE0 + ObjWindowTextureUnit);
  glBindTexture(GL_TEXTURE_2D, mObjWindowTexture);
  glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, SIM_NDS_SCREEN_WIDTH,
                  SIM_NDS_SCREEN_HEIGHT * 2, GL_RGBA, GL_UNSIGNED_BYTE,
                  (void *)objWindowData);
  glProgramUniform1i(
      mG2ShaderProgram,
      glGetUniformLocation(mG2ShaderProgram, "objWindowTexture"),
      ObjWindowTextureUnit);
  #endif
}

void OpenGlGraphicsBackend::SetViewport(int x, int y, int width, int height) {
  #ifndef SDK_BUILD_ORBIS
  glViewport(x, y, width, height);
  #endif
}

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

  glActiveTexture(GL_TEXTURE0 + BgTextureUnits[0]);
  if(mBgEnabled[0]) {
    if(mBg0As3d) {
      glBindTexture(GL_TEXTURE_2D, mG3RenderTexture);
    } else {
      glBindTexture(GL_TEXTURE_2D, mBgTextures[0]);
    }
  } else {
    glBindTexture(GL_TEXTURE_2D, mDummyScreenTexture);
  }

  for(int i=1; i < 4; i++) {
    if(!mBgEnabled[i]) {
      glActiveTexture(GL_TEXTURE0 + BgTextureUnits[i]);
      glBindTexture(GL_TEXTURE_2D, mDummyScreenTexture);
    }
  }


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

