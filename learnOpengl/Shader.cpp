#include "Shader.h"

#include <fstream>
#include <sstream>
#include <iostream>

Shader::Shader()
{
    programID = glCreateProgram();
}

Shader::~Shader()
{
}

void Shader::AddShader(ShaderType type, std::string shaderPath)
{ 
    std::string shaderCode;
    std::ifstream shaderFile;

    shaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    try
    {
        // open files
        shaderFile.open(shaderPath);
        std::stringstream shaderStream;
        shaderStream << shaderFile.rdbuf();
        // close file handlers
        shaderFile.close();
        // convert stream into string
        shaderCode = shaderStream.str();
    }
    catch (std::ifstream::failure& e)
    {
        std::cout << "ERROR::SHADER::FILE_NOT_SUCCESSFULLY_READ: "
            << e.what() << std::endl;
    }
    const char* szShaderCode = shaderCode.c_str();
    // 2. compile shaders
    unsigned int shaderID = -1;
    std::string strShaderType;
    switch (type)
    {
    case Shader::VERTEX_SHAER:
        shaderID = glCreateShader(GL_VERTEX_SHADER);
        strShaderType = "VertexShader";
        break;
    case Shader::FRAGMENT_SHADER:
        shaderID = glCreateShader(GL_FRAGMENT_SHADER);
        strShaderType = "FragmentShader";
        break;
    case Shader::GEOMETRY_SHADER:
        shaderID = glCreateShader(GL_GEOMETRY_SHADER);
        strShaderType = "GeometryShader";
        break;
    case Shader::TESSCONTROL_SHADER:
        shaderID = glCreateShader(GL_TESS_CONTROL_SHADER);
        strShaderType = "TessControlShader";
        break;
    case Shader::TESSEVAL_SHADER:
        shaderID = glCreateShader(GL_TESS_EVALUATION_SHADER);
        strShaderType = "TessEvalShader";
        break;
    case Shader::COMPUTE_SHADER:
        shaderID = glCreateShader(GL_COMPUTE_SHADER);
        strShaderType = "ComputeShader";
        break;
    default:
        break;
    }
    glShaderSource(shaderID, 1, &szShaderCode, NULL);
    glCompileShader(shaderID);
    checkCompileErrors(shaderID, strShaderType);
    glAttachShader(programID, shaderID);
    glDeleteShader(shaderID);
}

void Shader::Link()
{
    glLinkProgram(programID);
    checkCompileErrors(programID, "PROGRAM");
}

void Shader::Bind()
{
    glUseProgram(programID);
}


void Shader::setBool(const std::string &name, bool value) const
{
    glUniform1i(glGetUniformLocation(programID, name.c_str()), (int)value);
}

void Shader::setInt(const std::string &name, int value) const
{
    glUniform1i(glGetUniformLocation(programID, name.c_str()), value);
}

void Shader::setFloat(const std::string &name, float value) const
{
    glUniform1f(glGetUniformLocation(programID, name.c_str()), value);
}

void Shader::setVec2(const std::string &name, const glm::vec2 &value) const
{
    glUniform2fv(glGetUniformLocation(programID, name.c_str()), 1, &value[0]);
}

void Shader::setVec2(const std::string &name, float x, float y) const
{
    glUniform2f(glGetUniformLocation(programID, name.c_str()), x, y);
}

void Shader::setVec3(const std::string &name, const glm::vec3 &value) const
{
    glUniform3fv(glGetUniformLocation(programID, name.c_str()), 1, &value[0]);
}

void Shader::setVec3(const std::string &name, float x, float y, float z) const
{
    glUniform3f(glGetUniformLocation(programID, name.c_str()), x, y, z);
}

void Shader::setVec4(const std::string &name, const glm::vec4 &value) const
{
    glUniform4fv(glGetUniformLocation(programID, name.c_str()), 1, &value[0]);
}

void Shader::setVec4(const std::string &name, float x, float y, float z, float w)
{
    glUniform4f(glGetUniformLocation(programID, name.c_str()), x, y, z, w);
}

void Shader::setMat2(const std::string &name, const glm::mat2 &mat) const
{
    glUniformMatrix2fv(glGetUniformLocation(programID, name.c_str()), 1, GL_FALSE, &mat[0][0]);
}

void Shader::setMat3(const std::string &name, const glm::mat3 &mat) const
{
    glUniformMatrix3fv(glGetUniformLocation(programID, name.c_str()), 1, GL_FALSE, &mat[0][0]);
}

void Shader::setMat4(const std::string &name, const glm::mat4 &mat) const
{
    glUniformMatrix4fv(glGetUniformLocation(programID, name.c_str()), 1, GL_FALSE, &mat[0][0]);
}

void Shader::checkCompileErrors(GLuint shader, std::string type)
{
    GLint success;
    GLchar infoLog[1024];
    if(type != "PROGRAM")
    {
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if(!success)
        {
            glGetShaderInfoLog(shader, 1024, NULL, infoLog);
            std::cout << "ERROR::SHADER_COMPILATION_ERROR of type: " << type << "\n" << infoLog << "\n -- --------------------------------------------------- -- " << std::endl;
        }
    }
    else
    {
        glGetProgramiv(shader, GL_LINK_STATUS, &success);
        if(!success)
        {
            glGetProgramInfoLog(shader, 1024, NULL, infoLog);
            std::cout << "ERROR::PROGRAM_LINKING_ERROR of type: " << type << "\n" << infoLog << "\n -- --------------------------------------------------- -- " << std::endl;
        }
    }
}
