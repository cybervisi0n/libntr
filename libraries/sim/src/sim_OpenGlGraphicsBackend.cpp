#include "simulator/sim_OpenGlGraphicsBackend.hpp"

#include <filesystem>

#include "simulator/sim.h"
#include "simulator/sim_opengl.h"
#include "screenquads.hpp"
#include "simulator/config/sim_config.h"
#include "simulator/sim_IGraphicsBackend.hpp"
#include "simulator/sim_g3_GlobalState.hpp"
#include "simulator/sim_g3_OpenGlTexture.hpp"

static const char * SimpleVertexShader =
#include "shaders/simple_vertex.glsl"
;

static const char * CursorFragmentShader =
#include "shaders/simple_fragment.glsl"
;

static const char * G3VertexShader =
#include "shaders/g3_vertex.glsl"
;

static const char * G3FragmentShader = 
#include "shaders/g3_fragment.glsl"
;

static const char * G3PostProcessFragmentShader = 
#include "shaders/g3_post_process_fragment.glsl"
;

static const char * G2VertexShader = 
#include "shaders/g2_vertex.glsl"
;

static const char * G2FragmentShader =
#include "shaders/g2_fragment.glsl"
;

#ifdef SDK_BUILD_WIN64
static constexpr auto Separator = "\\";
#else
static constexpr auto Separator = "/";
#endif


namespace stdfs = std::filesystem;

namespace SIM {


struct SimpleVertex {
  float coords[3];
  float texCoords[2];
};

static constexpr int BgTextureUnits[] = {0, 1, 2, 3};
static constexpr int ObjTextureUnits[] = {4, 5, 6, 7, 8};
static constexpr int ObjWindowTextureUnit = 9;

static constexpr auto CursorSizePixels = 5;

static bool CheckShaderPath(const std::string& shaderPackPath, const std::string& shaderName) {
  return 
    stdfs::exists(shaderPackPath + Separator + shaderName + "_vertex.glsl") &&
    stdfs::exists(shaderPackPath + Separator + shaderName + "_fragment.glsl");
}

static void GenerateTexture(unsigned int& id, int width, int height) {
  glGenTextures(1, &id);           
  glActiveTexture(GL_TEXTURE0);     
  glBindTexture(GL_TEXTURE_2D, id);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);   
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);   
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);        
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);        
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA,
               GL_UNSIGNED_BYTE, NULL);
}

static void CompileShaderCommon(int id, const char * source) {
    glShaderSource(id, 1, &source, NULL);
    glCompileShader(id);

    int status;
    glGetShaderiv(id, GL_COMPILE_STATUS, &status);
    if(status != GL_TRUE) {
        int logSize;
        glGetShaderiv(id, GL_INFO_LOG_LENGTH, &logSize);
        GLchar * errorBuf = new GLchar[logSize];
        glGetShaderInfoLog(id, logSize, &logSize, (GLchar *)errorBuf);
        std::string errorMessageString = "Error compiling shader:\n" + std::string((char*)errorBuf);
        printf("Error compiling shader:\n%s\n", errorMessageString.c_str());
        delete[] errorBuf;
    }
}

static void CompileVertexShader(int& id, const char * source) {
    id = glCreateShader(GL_VERTEX_SHADER);
    CompileShaderCommon(id, source);
}

static void CompileFragmentShader(int& id, const char * source) {
    id = glCreateShader(GL_FRAGMENT_SHADER);
    CompileShaderCommon(id, source);
}

static void LinkShader(int id, int vertex, int fragment) {
    glAttachShader(id, vertex);
    glAttachShader(id, fragment);
    glLinkProgram(id);
    glValidateProgram(id);
    glUseProgram(id);
}

OpenGlGraphicsBackend::OpenGlGraphicsBackend() {
  // Initialize OpenGL objects

  const auto * simConfig = SIM_GetConfigPtr();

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
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, SIM_NDS_SCREEN_WIDTH,
                 SIM_NDS_SCREEN_HEIGHT * 2, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
  }

  GenerateTexture(mDummyScreenTexture, SIM_NDS_SCREEN_WIDTH,
                  SIM_NDS_SCREEN_HEIGHT * 2);
  GenerateTexture(mObjWindowTexture, SIM_NDS_SCREEN_WIDTH,
                  SIM_NDS_SCREEN_HEIGHT * 2);

  // Post process framebuffer and texture
  glGenFramebuffers(1, &mG3PostProcessFrameBuffer);
  glBindFramebuffer(GL_FRAMEBUFFER, mG3PostProcessFrameBuffer);
  glGenTextures(1, &mG3PostProcessRenderTexture);
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, mG3PostProcessRenderTexture);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
  glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D,
                         mG3PostProcessRenderTexture, 0);

  glGenFramebuffers(1, &mG3PostProcessDepthFrameBuffer);
  glBindFramebuffer(GL_FRAMEBUFFER, mG3PostProcessDepthFrameBuffer);
  glGenTextures(1, &mG3PostProcessDepthTexture);
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, mG3PostProcessDepthTexture);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_MODE, GL_NONE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_BASE_LEVEL, 0);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
  glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D,
                         mG3PostProcessRenderTexture, 0);
  glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D,
                         mG3PostProcessDepthTexture, 0);

  // 3D Framebuffer render texture
  glGenFramebuffers(1, &mG3FrameBuffer);
  glBindFramebuffer(GL_FRAMEBUFFER, mG3FrameBuffer);
  glGenTextures(1, &mG3RenderTexture);
  glGenTextures(1, &mG3AttrTexture);
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, mG3RenderTexture);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
  glBindTexture(GL_TEXTURE_2D, mG3AttrTexture);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
  glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D,
                         mG3RenderTexture, 0);
  glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D,
                         mG3AttrTexture, 0);
  glGenRenderbuffers(1, &mG3RenderBuffer);
  glBindRenderbuffer(GL_RENDERBUFFER, mG3RenderBuffer);
  SetInternalResolution(simConfig->internalResolutionScale);
  glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT,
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
  CompileVertexShader(mG3VertexShader, G3VertexShader);
  CompileFragmentShader(mG3FragmentShader, G3FragmentShader);
  LinkShader(mG3ShaderProgram, mG3VertexShader, mG3FragmentShader);

  // Setup G3 Post-Processing Shader Program
  mG3PostProcessShaderProgram = glCreateProgram();
  CompileVertexShader(mG3PostProcessVertexShader, SimpleVertexShader);
  CompileFragmentShader(mG3PostProcessFragmentShader, G3PostProcessFragmentShader);
  LinkShader(mG3PostProcessShaderProgram, mG3PostProcessVertexShader, mG3PostProcessFragmentShader);
  GLint texUnitLoc = glGetUniformLocation(mG3PostProcessShaderProgram, "u_colorTexture");
  glProgramUniform1i(mG3PostProcessShaderProgram, texUnitLoc, 0);
  texUnitLoc = glGetUniformLocation(mG3PostProcessShaderProgram, "u_depthTexture");
  glProgramUniform1i(mG3PostProcessShaderProgram, texUnitLoc, 1);



  // Setup G2 Shader Program
  mG2ShaderProgram = glCreateProgram();
  CompileVertexShader(mG2VertexShader, G2VertexShader);
  CompileFragmentShader(mG2FragmentShader, G2FragmentShader);
  LinkShader(mG2ShaderProgram, mG2VertexShader, mG2FragmentShader);

  texUnitLoc = glGetUniformLocation(mG2ShaderProgram, "myTexture");
  glProgramUniform1i(mG2ShaderProgram, texUnitLoc, 0);

  // Set up the texture units in the shader
  glUniform1iv(glGetUniformLocation(mG2ShaderProgram, "bgTexture"), 4,
               BgTextureUnits);
  glUniform1iv(glGetUniformLocation(mG2ShaderProgram, "objTexture"), 5,
               ObjTextureUnits);
  // Setup 3D engine stuff
  glGenVertexArrays(1, &mG3VertexArray);
  glBindVertexArray(mG3VertexArray);

  glGenBuffers(1, &mG3VertexBuffer);

  glBindBuffer(GL_ARRAY_BUFFER, mG3VertexBuffer);

  glEnableVertexAttribArray(0);
  glEnableVertexAttribArray(1);
  glEnableVertexAttribArray(2);
  glEnableVertexAttribArray(3);

  // v_position
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(G3::RenderVertex), (void*)offsetof(G3::RenderVertex, x));

  // v_normal
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(G3::RenderVertex), (void*)offsetof(G3::RenderVertex, normalX));

  // v_texCoord
  glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(G3::RenderVertex), (void*)offsetof(G3::RenderVertex, s));

  // v_color
  glVertexAttribPointer(3, 4, GL_FLOAT, GL_FALSE, sizeof(G3::RenderVertex), (void*)offsetof(G3::RenderVertex, r));

  glBindVertexArray(0);
  glDisableVertexAttribArray(0);
  glDisableVertexAttribArray(1);
  glDisableVertexAttribArray(2);
  glDisableVertexAttribArray(3);

  // G3 Post Process Vertex Array/Buffer
  glGenVertexArrays(1, &mG3PostProcessVertexArray);
  glBindVertexArray(mG3PostProcessVertexArray);

  glGenBuffers(1, &mG3PostProcessVertexBuffer);

  glBindBuffer(GL_ARRAY_BUFFER, mG3PostProcessVertexBuffer);

  glEnableVertexAttribArray(0);
  glEnableVertexAttribArray(1);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(SimpleVertex), (void*)0);
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(SimpleVertex), (void*)(3 * sizeof(float)));

  glBindVertexArray(0);
  glDisableVertexAttribArray(0);
  glDisableVertexAttribArray(1);

  glGenVertexArrays(1, &mG2VertexArray);
  glBindVertexArray(mG2VertexArray);
  glGenBuffers(1, &mG2VertexBuffer);

  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  mCurrentG3ShaderProgram = mG3ShaderProgram;
  mCurrentG3PostProcessShaderProgram = mG3PostProcessShaderProgram;
}

OpenGlGraphicsBackend::~OpenGlGraphicsBackend() {
    
}

const char * OpenGlGraphicsBackend::GetName() {
  return "OpenGL";
}

void OpenGlGraphicsBackend::SwapBuffers() {
  SDL_GL_SwapWindow(SIM_GetSDLWindow());
}

void OpenGlGraphicsBackend::Clear(u8 r, u8 g, u8 b, u8 a) {
  glClearColor((float)r / 255.0f, (float)g / 255.0f, (float)b / 255.0f, (float)a / 255.0f);
  glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);
}

void OpenGlGraphicsBackend::SetDepthWriteEnabled(bool enabled) {
  glDepthMask(enabled ? GL_TRUE : GL_FALSE);
}

void OpenGlGraphicsBackend::InitTouchCursor() {
  glGenVertexArrays(1, &mTouchCursorVertexArray);
  glBindVertexArray(mTouchCursorVertexArray);

  glGenBuffers(1, &mTouchCursorVertexBuffer);

  glBindBuffer(GL_ARRAY_BUFFER, mTouchCursorVertexBuffer);

  glEnableVertexAttribArray(0);
  glEnableVertexAttribArray(1);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(SimpleVertex), (void*)0);
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(SimpleVertex), (void*)(3 * sizeof(float)));

  glBindVertexArray(0);
  glDisableVertexAttribArray(0);
  glDisableVertexAttribArray(1);

  mTouchCursorShaderProgram = glCreateProgram();
  CompileVertexShader(mTouchCursorVertexShader, SimpleVertexShader);
  CompileFragmentShader(mTouchCursorFragmentShader, CursorFragmentShader);
  LinkShader(mTouchCursorShaderProgram, mTouchCursorVertexShader, mTouchCursorFragmentShader);
}

void OpenGlGraphicsBackend::DrawTouchCursor(int x, int y) {
    SimpleVertex cursorVerts[6];
    auto sdlWindow = SIM_GetSDLWindow();
    int windowWidth = 0;
    int windowHeight = 0;

    SDL_GetWindowSizeInPixels(sdlWindow, &windowWidth, &windowHeight);

    float cursorDeltaX = ((float)CursorSizePixels / windowWidth);
    float cursorDeltaY = ((float)CursorSizePixels / windowHeight);

    float cursorCenterX = (((float)x / windowWidth) * 2.0f) - 1.0f;
    float cursorCenterY = -((((float)y / windowHeight) * 2.0f) - 1.0f);

    cursorVerts[0] = {
        cursorCenterX - cursorDeltaX,
        cursorCenterY - cursorDeltaY,
        1.0f,
        0.0f,
        0.0f,
    };
    cursorVerts[1] = {
        cursorCenterX - cursorDeltaX,
        cursorCenterY + cursorDeltaY,
        1.0f,
        0.0f,
        0.5f,
    };
    cursorVerts[2] = {
        cursorCenterX + cursorDeltaX,
        cursorCenterY - cursorDeltaY,
        1.0f,
        1.0f,
        0.0f,
    };
    cursorVerts[3] = {
        cursorCenterX + cursorDeltaX,
        cursorCenterY - cursorDeltaY,
        1.0f,
        1.0f,
        0.0f,
    };
    cursorVerts[4] = {
        cursorCenterX + cursorDeltaX,
        cursorCenterY + cursorDeltaY,
        1.0f,
        1.0f,
        0.5f,
    };
    cursorVerts[5] = {
        cursorCenterX - cursorDeltaX,
        cursorCenterY + cursorDeltaY,
        1.0f,
        0.0f,
        0.5f,
    };

    glUseProgram(mTouchCursorShaderProgram);
    glBindVertexArray(mTouchCursorVertexArray);
    glBindBuffer(GL_ARRAY_BUFFER, mTouchCursorVertexBuffer);

    glBufferData(GL_ARRAY_BUFFER, sizeof(SimpleVertex) * 6, cursorVerts, GL_STATIC_DRAW);

    glDrawArrays(GL_TRIANGLES, 0, 6);
}

void OpenGlGraphicsBackend::Activate2D() {
  glDisable(GL_DEPTH_TEST);
  glDisable(GL_CULL_FACE);
  GLenum fbAssign = GL_COLOR_ATTACHMENT0;
  glDrawBuffers(1, &fbAssign);
  DrawG3PostProcess();
  glBindFramebuffer(GL_FRAMEBUFFER, 0);
  glBindRenderbuffer(GL_RENDERBUFFER, 0);
  
  glUseProgram(mG2ShaderProgram);
}

void OpenGlGraphicsBackend::Activate3D() {
  glBindFramebuffer(GL_FRAMEBUFFER, mG3FrameBuffer);
  glBindRenderbuffer(GL_RENDERBUFFER, mG3RenderBuffer);

  GLenum fbAssign[2] = {GL_COLOR_ATTACHMENT0, GL_COLOR_ATTACHMENT1};
  glDrawBuffers(2, fbAssign);


  glViewport(0, 0,
             SIM_NDS_SCREEN_WIDTH * mInternalResolution,
             SIM_NDS_SCREEN_HEIGHT * mInternalResolution);



  // Activate 3D shader
  #if !defined(SDK_BUILD_PROSPERO)
  // Check if shader pack path changed or shader pack shader changed
  auto shaderPackMan = G3::GetGlobalState().GetShaderPackManager();
  if(mShaderPackDirty || shaderPackMan->GetCurrentShaderPackPath() != mCurrentG3ShaderPackPath) {
    if(mCustomG3ShaderProgram != 0 || mCustomG3PostProcessShaderProgram != 0) {
      glDeleteProgram(mCustomG3ShaderProgram);
      mCustomG3ShaderProgram = 0;
      glDeleteProgram(mCustomG3PostProcessShaderProgram);
      mCustomG3PostProcessShaderProgram = 0;

      glDeleteShader(mCustomG3VertexShader);
      mCustomG3VertexShader = 0;
      glDeleteShader(mCustomG3FragmentShader);
      mCustomG3FragmentShader = 0;
      glDeleteShader(mCustomG3PostProcessVertexShader);
      mCustomG3PostProcessVertexShader = 0;
      glDeleteShader(mCustomG3PostProcessFragmentShader);
      mCustomG3PostProcessFragmentShader = 0;
    }


    mCurrentG3ShaderPackPath = shaderPackMan->GetCurrentShaderPackPath();
    mCurrentG3PostProcessShaderName = mCurrentG3ShaderName;

    if(!CheckShaderPath(mCurrentG3ShaderPackPath, mCurrentG3ShaderName)) {
      // try to look for a default shader
      if(CheckShaderPath(mCurrentG3ShaderPackPath, "default")) {
        mCurrentG3ShaderName = "default";
      } else {
        mCurrentG3ShaderName = "";
      }
    }

    if(!mCurrentG3ShaderName.empty()) {
      // load shaders from file and compile them
      std::string vertexSrcPath = mCurrentG3ShaderPackPath + Separator + mCurrentG3ShaderName + "_vertex.glsl";
      std::string fragmentSrcPath = mCurrentG3ShaderPackPath + Separator + mCurrentG3ShaderName + "_fragment.glsl";
      FILE * vertexSrcFile = fopen(vertexSrcPath.c_str(), "r");
      fseek(vertexSrcFile, 0, SEEK_END);
      int size = ftell(vertexSrcFile);
      fseek(vertexSrcFile, 0, SEEK_SET);
      char * buf = new char[size + 1];
      memset(buf, 0, size);
      fread(buf, 1, size, vertexSrcFile);
      buf[size] = 0;
      fclose(vertexSrcFile);
      CompileVertexShader(mCustomG3VertexShader, buf);
      delete[] buf;

      FILE * fragmentSrcFile = fopen(fragmentSrcPath.c_str(), "r");
      fseek(fragmentSrcFile, 0, SEEK_END);
      size = ftell(fragmentSrcFile);
      fseek(fragmentSrcFile, 0, SEEK_SET);
      buf = new char[size + 1];
      memset(buf, 0, size);
      fread(buf, 1, size, fragmentSrcFile);
      buf[size] = 0;
      fclose(fragmentSrcFile);
      CompileFragmentShader(mCustomG3FragmentShader, buf);
      delete[] buf;

      mCustomG3ShaderProgram = glCreateProgram();
      LinkShader(mCustomG3ShaderProgram, mCustomG3VertexShader, mCustomG3FragmentShader);
      mCurrentG3ShaderProgram = mCustomG3ShaderProgram;
    } else {
      mCurrentG3ShaderProgram = mG3ShaderProgram;
    }

    // Check post-process shaders
    
    if(!CheckShaderPath(mCurrentG3ShaderPackPath, mCurrentG3PostProcessShaderName + "_post_process")) {
      // try to look for a default shader
      if(CheckShaderPath(mCurrentG3ShaderPackPath, "default_post_process")) {
        mCurrentG3PostProcessShaderName = "default";
      } else {
        mCurrentG3PostProcessShaderName = "";
      }
    }

    if(!mCurrentG3PostProcessShaderName.empty()) {
      // load shaders from file and compile them
      std::string vertexSrcPath = mCurrentG3ShaderPackPath + Separator + mCurrentG3PostProcessShaderName + "_post_process_vertex.glsl";
      std::string fragmentSrcPath = mCurrentG3ShaderPackPath + Separator + mCurrentG3PostProcessShaderName + "_post_process_fragment.glsl";
      FILE * vertexSrcFile = fopen(vertexSrcPath.c_str(), "r");
      fseek(vertexSrcFile, 0, SEEK_END);
      int size = ftell(vertexSrcFile);
      fseek(vertexSrcFile, 0, SEEK_SET);
      char * buf = new char[size + 1];
      memset(buf, 0, size);
      fread(buf, 1, size, vertexSrcFile);
      buf[size] = 0;
      fclose(vertexSrcFile);
      CompileVertexShader(mCustomG3PostProcessVertexShader, buf);
      delete[] buf;

      FILE * fragmentSrcFile = fopen(fragmentSrcPath.c_str(), "r");
      fseek(fragmentSrcFile, 0, SEEK_END);
      size = ftell(fragmentSrcFile);
      fseek(fragmentSrcFile, 0, SEEK_SET);
      buf = new char[size + 1];
      memset(buf, 0, size);
      fread(buf, 1, size, fragmentSrcFile);
      buf[size] = 0;
      fclose(fragmentSrcFile);
      CompileFragmentShader(mCustomG3PostProcessFragmentShader, buf);
      delete[] buf;
      
      mCustomG3PostProcessShaderProgram = glCreateProgram();
      LinkShader(mCustomG3PostProcessShaderProgram, mCustomG3PostProcessVertexShader, mCustomG3PostProcessFragmentShader);
      mCurrentG3PostProcessShaderProgram = mCustomG3PostProcessShaderProgram;
      GLint texUnitLoc = glGetUniformLocation(mCustomG3PostProcessShaderProgram, "u_colorTexture");
      glProgramUniform1i(mCustomG3PostProcessShaderProgram, texUnitLoc, 0);
      texUnitLoc = glGetUniformLocation(mCustomG3PostProcessShaderProgram, "u_depthTexture");
      glProgramUniform1i(mCustomG3PostProcessShaderProgram, texUnitLoc, 1);
      mCurrentG3PostProcessShaderProgram = mCustomG3PostProcessShaderProgram;
    } else {
      mCurrentG3PostProcessShaderProgram = mG3PostProcessShaderProgram;
    }
  }
  #endif

  glUseProgram(mCurrentG3ShaderProgram);

  glEnable(GL_DEPTH_TEST);
  glEnable(GL_CULL_FACE);

  glCullFace(GL_FRONT);
  glFrontFace(GL_CW);
}

void OpenGlGraphicsBackend::Set2DLayerOrder(const u8 * bgEnabled, const int * bgOrder, const int * bgPriorities) {
  glUniform1iv(glGetUniformLocation(mG2ShaderProgram, "bgOrder"), 4, bgOrder);
  glUniform1iv(glGetUniformLocation(mG2ShaderProgram, "bgPriorities"), 4,
               bgPriorities);

  for(int i=0; i < 4; i++) {
    mBgEnabled[i] = (bgEnabled[i] != 0);
  }
}

void OpenGlGraphicsBackend::Set2DBlend(u16 bldcnt, u16 bldalpha, u16 bldy) {
  glProgramUniform1i(mG2ShaderProgram,
                     glGetUniformLocation(mG2ShaderProgram, "bldcnt"), bldcnt);
  glProgramUniform1i(mG2ShaderProgram,
                     glGetUniformLocation(mG2ShaderProgram, "bldalpha"),
                     bldalpha);
  glProgramUniform1i(mG2ShaderProgram,
                     glGetUniformLocation(mG2ShaderProgram, "bldy"), bldy);
}

void OpenGlGraphicsBackend::SetBackdropColor(u8 r, u8 g, u8 b) {
  glProgramUniform4f(mG2ShaderProgram,
                     glGetUniformLocation(mG2ShaderProgram, "backdropColor"),
                     (float)r / 255.0f, (float)g / 255.0f,
                     (float)b / 255.0f, 1.0f);
}

void OpenGlGraphicsBackend::SetMasterBright(float masterBrightFactor, int masterBrightMode) {
  glProgramUniform1f(
      mG2ShaderProgram,
      glGetUniformLocation(mG2ShaderProgram, "inMasterBrightFactor"),
      masterBrightFactor);
  glProgramUniform1i(
      mG2ShaderProgram,
      glGetUniformLocation(mG2ShaderProgram, "inMasterBrightMode"),
      masterBrightMode);
}

void OpenGlGraphicsBackend::Set2DParameters(int topScreen, u32 dispcnt, u16 winout, u8 bg0as3d) {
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
  glActiveTexture(GL_TEXTURE0 + ObjWindowTextureUnit);
  glBindTexture(GL_TEXTURE_2D, mObjWindowTexture);
  glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, SIM_NDS_SCREEN_WIDTH,
                  SIM_NDS_SCREEN_HEIGHT * 2, GL_RGBA, GL_UNSIGNED_BYTE,
                  (void *)objWindowData);
  glProgramUniform1i(
      mG2ShaderProgram,
      glGetUniformLocation(mG2ShaderProgram, "objWindowTexture"),
      ObjWindowTextureUnit);
}

void OpenGlGraphicsBackend::SetViewport(int x, int y, int width, int height) {
  glViewport(x, y, width, height);
}

void OpenGlGraphicsBackend::SetInternalResolution(int internalRes) {
  mInternalResolution = internalRes;

  glBindTexture(GL_TEXTURE_2D, mG3RenderTexture);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8,
               SIM_NDS_SCREEN_WIDTH * mInternalResolution,
               SIM_NDS_SCREEN_HEIGHT * mInternalResolution,
               0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);

  glBindTexture(GL_TEXTURE_2D, mG3AttrTexture);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8,
               SIM_NDS_SCREEN_WIDTH * mInternalResolution,
               SIM_NDS_SCREEN_HEIGHT * mInternalResolution,
               0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);

  glBindRenderbuffer(GL_RENDERBUFFER, mG3RenderBuffer);
  glRenderbufferStorage(
      GL_RENDERBUFFER, GL_DEPTH_COMPONENT32,
      SIM_NDS_SCREEN_WIDTH * mInternalResolution,
      SIM_NDS_SCREEN_HEIGHT * mInternalResolution);
  
  glBindTexture(GL_TEXTURE_2D, mG3PostProcessRenderTexture);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8,
               SIM_NDS_SCREEN_WIDTH * mInternalResolution,
               SIM_NDS_SCREEN_HEIGHT * 2 * mInternalResolution,
               0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);

  glBindTexture(GL_TEXTURE_2D, mG3PostProcessDepthTexture);
  glTexImage2D(GL_TEXTURE_2D, 0,  GL_DEPTH_COMPONENT32,
               SIM_NDS_SCREEN_WIDTH * mInternalResolution,
               SIM_NDS_SCREEN_HEIGHT * mInternalResolution,
               0, GL_DEPTH_COMPONENT, GL_UNSIGNED_INT, NULL);
}
void OpenGlGraphicsBackend::DrawScreenQuad() {
#ifdef SDK_TRACY_ENABLE
  TracyCZone(ctx, 1);
#endif
  glActiveTexture(GL_TEXTURE0 + BgTextureUnits[0]);
  if(mBgEnabled[0]) {
    if(mBg0As3d) {
      glBindTexture(GL_TEXTURE_2D, mG3PostProcessRenderTexture);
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
#ifdef SDK_TRACY_ENABLE
  TracyCZoneEnd(ctx);
#endif
}

void OpenGlGraphicsBackend::ProcessG3DrawCall(std::shared_ptr<G3::DrawCall> drawCall) {
    size_t vertsCount = drawCall->GetRenderVertsCount();
    if( vertsCount != 0 )
    {
        glBindVertexArray(mG3VertexArray);
        glBindBuffer(GL_ARRAY_BUFFER, mG3VertexBuffer);

        if(mG3VertexBufferCount >= vertsCount) {
            glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(G3::RenderVertex) * vertsCount, drawCall->GetRenderVerts());
        } else {
            glBufferData(GL_ARRAY_BUFFER, sizeof(G3::RenderVertex) * vertsCount, drawCall->GetRenderVerts(), GL_DYNAMIC_DRAW);
            mG3VertexBufferCount = vertsCount;
        }

        // Opaque-only pass
        glProgramUniform1i(mCurrentG3ShaderProgram, glGetUniformLocation(mCurrentG3ShaderProgram, "u_opaqueOnly") , drawCall->GetOpaqueOnly());

        // Polygon attributes
        glProgramUniform1i(mCurrentG3ShaderProgram, glGetUniformLocation(mCurrentG3ShaderProgram, "u_polygonId") , drawCall->GetPolygonAttr().polygonId);
        glProgramUniform1i(mCurrentG3ShaderProgram, glGetUniformLocation(mCurrentG3ShaderProgram, "u_fogEnable") , drawCall->GetPolygonAttr().fogEnable);

        // Handle texture
        if(drawCall->GetTexture() == nullptr) {
            glProgramUniform1i(mCurrentG3ShaderProgram, glGetUniformLocation(mCurrentG3ShaderProgram, "u_useTexture") , 0);	
        } else {
            drawCall->GetTexture()->Activate();

            auto texImageParam = drawCall->GetTexImageParam();

            if(texImageParam.repeatS) {
                if(texImageParam.flipS)
                {
                    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT);
                } else {
                    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
                }
            } else {
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            }

            if(texImageParam.repeatT) {
                if(texImageParam.flipT)
                {
                    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_MIRRORED_REPEAT);
                } else {
                    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
                }
            } else {
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
            }
            
            GLint texUnitLoc = glGetUniformLocation(mCurrentG3ShaderProgram, "u_texture");
            //set texture 0 in the shader
            glProgramUniform1i(mCurrentG3ShaderProgram, texUnitLoc , 0);

            //Enable texture in the shader
            glProgramUniform1i(mCurrentG3ShaderProgram, glGetUniformLocation(mCurrentG3ShaderProgram, "u_useTexture") , 1);
        }

        GLint polygonModeLoc = glGetUniformLocation(mCurrentG3ShaderProgram, "u_polygonMode");
        glProgramUniform1i(mCurrentG3ShaderProgram, polygonModeLoc , drawCall->GetPolygonAttr().polygonMode);

        glDrawArrays(GL_TRIANGLES, 0, vertsCount);
    }
}

std::shared_ptr<G3::ITexture> OpenGlGraphicsBackend::CreateTexture(u32 width, u32 height, u8 * data) {
    std::shared_ptr<G3::ITexture> texturePtr = std::make_shared<G3::OpenGlTexture>();
    texturePtr->SetData(width, height, data);

    return texturePtr;
}

void OpenGlGraphicsBackend::SetCull(GXCull cull) {
    switch(cull) {
        case GX_CULL_ALL:
            glEnable( GL_CULL_FACE );
            glCullFace(GL_FRONT_AND_BACK);
            break;
        case GX_CULL_FRONT:
            glEnable( GL_CULL_FACE );
            glCullFace(GL_BACK);
            break;
        case GX_CULL_BACK:
            glEnable( GL_CULL_FACE );
            glCullFace(GL_FRONT);
            break;
        default:
        case GX_CULL_NONE:
            glDisable( GL_CULL_FACE );
            break;
    }
}

void OpenGlGraphicsBackend::LoadG3Shader(const char * shaderName) {
  mCurrentG3ShaderName = shaderName;

  mShaderPackDirty = true;
}

void OpenGlGraphicsBackend::DrawG3PostProcess() {
  glDisable(GL_BLEND);
  // Copy depth to texture
  glBindFramebuffer(GL_DRAW_FRAMEBUFFER, mG3PostProcessDepthFrameBuffer);

  glBindFramebuffer(GL_READ_FRAMEBUFFER, mG3FrameBuffer);
  
  glBlitFramebuffer(
    0, 0,
    SIM_NDS_SCREEN_WIDTH * mInternalResolution, SIM_NDS_SCREEN_HEIGHT * mInternalResolution,
    0, 0,
    SIM_NDS_SCREEN_WIDTH * mInternalResolution, SIM_NDS_SCREEN_HEIGHT * mInternalResolution,
    GL_DEPTH_BUFFER_BIT,
    GL_NEAREST
  );

  glBindFramebuffer(GL_FRAMEBUFFER, mG3PostProcessFrameBuffer);
  glBindRenderbuffer(GL_RENDERBUFFER, 0);
  glUseProgram(mCurrentG3PostProcessShaderProgram);

  // Fog uniforms
  auto& g3State = SIM::G3::GetGlobalState();
  GLint useFogLoc = glGetUniformLocation(mCurrentG3PostProcessShaderProgram, "u_useFog");
  glProgramUniform1i(mCurrentG3PostProcessShaderProgram, useFogLoc , (s_reg_G3X_DISP3DCNT >> 7) & 1);

  GLint fogColorLoc = glGetUniformLocation(mCurrentG3PostProcessShaderProgram, "u_fogColor");
  float * fogColor = g3State.GetFogColor();
  glProgramUniform4f(mCurrentG3PostProcessShaderProgram, fogColorLoc, fogColor[0], fogColor[1], fogColor[2], fogColor[3]);
  GLint fogDepthBoundaryLoc = glGetUniformLocation(mCurrentG3PostProcessShaderProgram, "u_fogDepthBoundary");
  glProgramUniform1fv(mCurrentG3PostProcessShaderProgram, fogDepthBoundaryLoc, 32, g3State.GetFogDepthTable());

  GLint fogDensityLoc = glGetUniformLocation(mCurrentG3PostProcessShaderProgram, "u_fogDensity");
  glProgramUniform1fv(mCurrentG3PostProcessShaderProgram, fogDensityLoc, 32, g3State.GetFogDensityTable());

  // Check if the backplane has fog enabled
  u8 backplaneFog = (s_reg_G3X_CLEAR_COLOR >> 15) & 1;
  GLint backplaneFogLoc = glGetUniformLocation(mCurrentG3PostProcessShaderProgram, "u_backPlaneFog");
  glProgramUniform1i(mCurrentG3PostProcessShaderProgram, backplaneFogLoc , backplaneFog);

  glViewport(0, 0,
               SIM_NDS_SCREEN_WIDTH * mInternalResolution,
               SIM_NDS_SCREEN_HEIGHT * 2 * mInternalResolution);

  glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
  glClear(GL_COLOR_BUFFER_BIT);

  // Setup post process Viewport
  if (s_reg_GX_POWCNT >> 15) {
    glViewport(0, SIM_NDS_SCREEN_HEIGHT * mInternalResolution,
               SIM_NDS_SCREEN_WIDTH * mInternalResolution,
               SIM_NDS_SCREEN_HEIGHT * mInternalResolution);
  } else {
    glViewport(0, 0,
               SIM_NDS_SCREEN_WIDTH * mInternalResolution,
               SIM_NDS_SCREEN_HEIGHT * mInternalResolution);
  }

  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, mG3RenderTexture);
  glActiveTexture(GL_TEXTURE1);
  glBindTexture(GL_TEXTURE_2D, mG3PostProcessDepthTexture);
  glActiveTexture(GL_TEXTURE2);
  glBindTexture(GL_TEXTURE_2D, mG3AttrTexture);
  GLint texUnitLoc = glGetUniformLocation(mCurrentG3PostProcessShaderProgram, "u_depthTexture");
  glProgramUniform1i(mCurrentG3PostProcessShaderProgram, texUnitLoc, 1);
  texUnitLoc = glGetUniformLocation(mCurrentG3PostProcessShaderProgram, "u_attrTexture");
  glProgramUniform1i(mCurrentG3PostProcessShaderProgram, texUnitLoc, 2);

  const SimpleVertex FullScreenQuad[] = {
    {-1.0f, -1.0f, 1.0f, 0.0f, 0.0f},
    {-1.0f, 1.0f,  1.0f, 0.0f, 1.0f},
    {1.0f,  -1.0f, 1.0f, 1.0f, 0.0f},
    {1.0f,  -1.0f, 1.0f, 1.0f, 0.0f},
    {1.0f,  1.0f,  1.0f, 1.0f, 1.0f},
    {-1.0f, 1.0f,  1.0f, 0.0f, 1.0f},
  };

  glBindVertexArray(mG3PostProcessVertexArray);
  glBindBuffer(GL_ARRAY_BUFFER, mG3PostProcessVertexBuffer);

  glBufferData(GL_ARRAY_BUFFER, sizeof(SimpleVertex) * 6, FullScreenQuad, GL_STATIC_DRAW);

  glDrawArrays(GL_TRIANGLES, 0, 6);
  glEnable(GL_BLEND);
}

}

