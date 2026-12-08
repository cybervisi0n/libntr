#include "simulator/sim_g3_OpenGlTexture.hpp"

#include "simulator/sim_opengl.h"

namespace SIM::G3 {

OpenGlTexture::OpenGlTexture() {
  #ifndef SDK_BUILD_ORBIS
  glGenTextures(1, &mGlTextureId);               
  #endif
}

OpenGlTexture::~OpenGlTexture() {
    #ifndef SDK_BUILD_ORBIS
    glDeleteTextures(1, &mGlTextureId);
    #endif
}

void OpenGlTexture::SetData(u32 width, u32 height, u8 * data) {
  glActiveTexture(GL_TEXTURE0);                                                
  glBindTexture(GL_TEXTURE_2D, mGlTextureId);                                           
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);           
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);           
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);                
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);                
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA,        
               GL_UNSIGNED_BYTE, data);
  mWidth = width;
  mHeight = height;
}

unsigned int OpenGlTexture::GetWidth() const {
    return mWidth;
}

unsigned int OpenGlTexture::GetHeight() const {
    return mHeight;
}

unsigned int OpenGlTexture::GetId() const {
    return mGlTextureId;
}

void OpenGlTexture::Activate() const {
    #ifndef SDK_BUILD_ORBIS
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, mGlTextureId);
    #endif
}

}