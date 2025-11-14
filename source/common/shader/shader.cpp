#include "shader.hpp"

#include <cassert>
#include <iostream>
#include <fstream>
#include <string>

//Forward definition for error checking functions
std::string checkForShaderCompilationErrors(GLuint shader);
std::string checkForLinkingErrors(GLuint program);

bool our::ShaderProgram::attach(const std::string &filename, GLenum type) const {
    // Here, we open the file and read a string from it containing the GLSL code of our shader
    std::ifstream file(filename);
    if(!file){
        std::cerr << "ERROR: Couldn't open shader file: " << filename << std::endl;
        return false;
    }
    std::string sourceString = std::string(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
    const char* sourceCStr = sourceString.c_str();
    file.close();

    GLuint shader = glCreateShader(type);
    if(shader == 0){
        std::cerr << "ERROR: Failed to create shader object for: " << filename << std::endl;
        return false;
    }

    glShaderSource(shader, 1, &sourceCStr, nullptr);
    glCompileShader(shader);

    std::string compileErrors = checkForShaderCompilationErrors(shader);
    if(!compileErrors.empty()){
        std::cerr << "Shader compilation failed for: " << filename << "\n" << compileErrors << std::endl;
        glDeleteShader(shader);
        return false;
    }

    glAttachShader(program, shader);

    // NOTE: Shader deletion is safe after attach
    glDeleteShader(shader);

    return true;
}

bool our::ShaderProgram::link() const {
     if(this->program == 0){
        std::cerr << "ERROR: No GL program object to link." << std::endl;
        return false;
    }

    glLinkProgram(this->program);

    // Check linking errors
    std::string linkErrors = checkForLinkingErrors(this->program);
    if(!linkErrors.empty()){
        std::cerr << "Program linking failed:\n" << linkErrors << std::endl;
        return false;
    }

    // Make sure program is active before setting any default uniforms
    glUseProgram(this->program);

    // Set safe default values to prevent runtime GL errors
    GLint loc;
    if((loc = glGetUniformLocation(program, "translation")) != -1)
        glUniform2f(loc, 0.0f, 0.0f);
    if((loc = glGetUniformLocation(program, "scale")) != -1)
        glUniform2f(loc, 1.0f, 1.0f);
    if((loc = glGetUniformLocation(program, "red")) != -1)
        glUniform4f(loc, 1.0f, 0.0f, 0.0f, 0.0f);
    if((loc = glGetUniformLocation(program, "green")) != -1)
        glUniform4f(loc, 0.0f, 1.0f, 0.0f, 0.0f);
    if((loc = glGetUniformLocation(program, "blue")) != -1)
        glUniform4f(loc, 0.0f, 0.0f, 1.0f, 0.0f);
    if((loc = glGetUniformLocation(program, "size")) != -1)
        glUniform1i(loc, 32); // checkerboard tile size default

    return true;
}

////////////////////////////////////////////////////////////////////
// Function to check for compilation and linking error in shaders //
////////////////////////////////////////////////////////////////////

std::string checkForShaderCompilationErrors(GLuint shader){
    GLint status;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &status);
    if (!status) {
        GLint length;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);
        char *logStr = new char[length];
        glGetShaderInfoLog(shader, length, nullptr, logStr);
        std::string errorLog(logStr);
        delete[] logStr;
        return errorLog;
    }
    return std::string();
}

std::string checkForLinkingErrors(GLuint program){
    GLint status;
    glGetProgramiv(program, GL_LINK_STATUS, &status);
    if (!status) {
        GLint length;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &length);
        char *logStr = new char[length];
        glGetProgramInfoLog(program, length, nullptr, logStr);
        std::string error(logStr);
        delete[] logStr;
        return error;
    }
    return std::string();
}
