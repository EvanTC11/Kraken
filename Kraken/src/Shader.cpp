
//
// Created by root on 07/07/24.
//

#include "Shader.h"

#include <glm/gtc/type_ptr.hpp>

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <sstream>
#include <filesystem>
#include <print>

namespace Kraken
{
    Shader::Shader(const std::filesystem::path& shaderPath)
    {
        Parse(shaderPath);
        Create();
    }

    Shader::~Shader()
    {
        if (m_Id)
        {
            Unbind();
            glDeleteProgram(m_Id);
        }
    }

    void Shader::SetUniformMat4f(const char* name, const glm::mat4& matrix) const
    {
        auto it = m_UniformLocations.find(name);
        if (it == m_UniformLocations.end())
            it = m_UniformLocations.emplace(name, glGetUniformLocation(m_Id, name)).first;
        if (it->second == -1)
        {
            throw std::runtime_error(std::format("Uniform '{}' not found in shader program: {}", name, m_Id));
        }

        glUniformMatrix4fv(it->second, 1, GL_FALSE, glm::value_ptr(matrix));
    }

    void Shader::SetUniform4f(const char* name, const glm::vec4& value) const
    {
        auto it = m_UniformLocations.find(name);
        if (it == m_UniformLocations.end())
            it = m_UniformLocations.emplace(name, glGetUniformLocation(m_Id, name)).first;
        if (it->second == -1)
        {
            throw std::runtime_error(std::format("Uniform '{}' not found in shader program: {}", name, m_Id));
        }

        glUniform4fv(it->second, 1, glm::value_ptr(value));
    }

    void Shader::Bind() const
    {
        glUseProgram(m_Id);
    }

    void Shader::Unbind()
    {
        glUseProgram(0);
    }

    uint32_t Shader::Compile(uint32_t type, const char* src)
    {
        uint32_t id = glCreateShader(type);

        glShaderSource(id, 1, &src, nullptr);
        glCompileShader(id);

        int res;
        glGetShaderiv(id, GL_COMPILE_STATUS, &res);
        if (res == false)
        {
            int len;
            glGetShaderiv(id, GL_INFO_LOG_LENGTH, &len);

            std::string message(static_cast<size_t>(len), '\0');
            glGetShaderInfoLog(id, len, nullptr, message.data());
            std::cerr << "Shader compilation failed ("
                      << (type == GL_VERTEX_SHADER ? "vertex" : "fragment")
                      << "):\n" << message << std::endl;

            glDeleteShader(id);
            return 0;
        }

        return id;
    }

    void Shader::Parse(const std::filesystem::path& path)
    {
        if (!exists(path)) {
            throw std::runtime_error(std::format("Invalid path: {}", path.string()));
        }

        std::ifstream stream(path);
        if (!stream)
            throw std::runtime_error(std::format("Failed to open shader file: {}", path.string()));

        enum class ShaderType
        {
            NONE = -1,
            VERTEX,
            FRAGMENT,
        };

        std::string line;
        std::stringstream ss[2];
        ShaderType type = ShaderType::NONE;
        while (getline(stream, line))
        {
            if (line.find("#shader") != std::string::npos)
            {
                if (line.find("vertex") != std::string::npos)
                {
                    type = ShaderType::VERTEX;
                }

                else if (line.find("fragment") != std::string::npos)
                {
                    type = ShaderType::FRAGMENT;
                }
            }

            else
            {
                if (type == ShaderType::NONE)
                    continue;
                ss[(int)type] << line << "\n";
            }
        }

        m_Src = { ss[0].str(), ss[1].str() };
    }

    void Shader::Create()
    {
        m_Id = glCreateProgram();

        uint32_t vs = Compile(GL_VERTEX_SHADER, m_Src.VertexSource.c_str());
        uint32_t fs = Compile(GL_FRAGMENT_SHADER, m_Src.FragmentSource.c_str());

        if (!vs || !fs)
        {
            if (vs) glDeleteShader(vs);
            if (fs) glDeleteShader(fs);
            glDeleteProgram(m_Id);
            m_Id = 0;
            throw std::runtime_error("Shader compilation failed; see compiler log above");
        }

        glAttachShader(m_Id, vs);
        glAttachShader(m_Id, fs);

        glLinkProgram(m_Id);
        GLint linked = GL_FALSE;
        glGetProgramiv(m_Id, GL_LINK_STATUS, &linked);
        if (linked != GL_TRUE)
        {
            GLint len = 0;
            glGetProgramiv(m_Id, GL_INFO_LOG_LENGTH, &len);
            std::string message(static_cast<size_t>(len), '\0');
            if (len > 0) glGetProgramInfoLog(m_Id, len, nullptr, message.data());
            std::cerr << "Shader program link failed:\n" << message << std::endl;
            glDeleteShader(vs);
            glDeleteShader(fs);
            glDeleteProgram(m_Id);
            m_Id = 0;
            throw std::runtime_error("Shader program link failed; see linker log above");
        }
        glValidateProgram(m_Id);

        glDeleteShader(vs);
        glDeleteShader(fs);
    }
}
