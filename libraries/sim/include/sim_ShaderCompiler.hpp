#ifndef SIM_SHADER_COMPILER_HPP
#define SIM_SHADER_COMPILER_HPP

#include <cstddef>

#include "simulator/sim_opengl.h"

namespace SIM {

static inline void CompileShaderCommon(int id, const char * source) {
    glShaderSource(id, 1, &source, NULL);                                      \
    glCompileShader(id);
}

static inline void CompileVertexShader(int& id, const char * source) {
    id = glCreateShader(GL_VERTEX_SHADER);
    CompileShaderCommon(id, source);
}

static inline void CompileFragmentShader(int& id, const char * source) {
    id = glCreateShader(GL_FRAGMENT_SHADER);
    CompileShaderCommon(id, source);
}

static inline void LinkShader(int id, int vertex, int fragment) {
    glAttachShader(id, vertex);
    glAttachShader(id, fragment);
    glLinkProgram(id);
    glValidateProgram(id);
    glUseProgram(id);
}

}

#endif