// Based on DMET502 Lab 5 shader.h by Nermin Ezzy
#ifndef SHADER_H
#define SHADER_H

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <string>

// Shader = el program elly beyeshta3'al 3al GPU (vertex shader + fragment shader).
// program wa7ed bas byersem KOL el objects.
class Shader
{
public:
    unsigned int ID;

    // Constructor: ya5od nas el 2 shaders men main.cpp, y-compile kol wa7ed,
    // w yerbothom fe program wa7ed w ysayev raqamo fe ID.
    Shader(const char* vertexCode, const char* fragmentCode)
    {
        unsigned int vertex = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertex, 1, &vertexCode, NULL);
        glCompileShader(vertex);

        unsigned int fragment = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragment, 1, &fragmentCode, NULL);
        glCompileShader(fragment);

        ID = glCreateProgram();
        glAttachShader(ID, vertex);
        glAttachShader(ID, fragment);
        glLinkProgram(ID);

        glDeleteShader(vertex);
        glDeleteShader(fragment);
    }

    // use: y2ol lel GPU "esta5dem el program da fel rasm elly gay". main.cpp beynadeeh 2abl el Draw.
    void use() const { glUseProgram(ID); }

    // set...: yeb3at 2eema men C++ le variable fel shader bel esm bta3o (uniform).
    // masalan setMat4("model", model) = ab3at makan/7agm el object lel vertex shader.
    void setInt  (const std::string& name, int value) const              { glUniform1i(glGetUniformLocation(ID, name.c_str()), value); }
    void setFloat(const std::string& name, float value) const            { glUniform1f(glGetUniformLocation(ID, name.c_str()), value); }
    void setVec3 (const std::string& name, const glm::vec3& value) const { glUniform3fv(glGetUniformLocation(ID, name.c_str()), 1, &value[0]); }
    void setMat4 (const std::string& name, const glm::mat4& mat) const   { glUniformMatrix4fv(glGetUniformLocation(ID, name.c_str()), 1, GL_FALSE, &mat[0][0]); }
};
#endif
