//
// Created by root on 07/07/24.
//

#pragma once

#include <filesystem>
#include <iostream>

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <string>
#include <unordered_map>

namespace Kraken
{
    class Shader
    {
    public:
        Shader(const std::filesystem::path& shaderPath);

        ~Shader();

        // Shader(const Shader& other) : m_Src(other.m_Src) { Create(); }
        // Shader(const Shader& other) = delete;
        Shader& operator=(const Shader& other) = delete;

        [[nodiscard]] uint32_t GetId() const { return m_Id; }

        void SetUniform1i(const std::string& name, int value) const {
            glUniform1i(glGetUniformLocation(m_Id, name.c_str()), value);
        }
        void SetUniform4f(const char* name, const glm::vec4& value) const;
        void SetUniformMat4f(const char *name, const glm::mat4 &matrix) const;

        void Bind() const;

        static void Unbind() ;

    private:
        static uint32_t Compile(uint32_t type, const char *src);

        void Parse(const std::filesystem::path& path);

        void Create();

    private:
        uint32_t m_Id = 0;
        mutable std::unordered_map<std::string, GLint> m_UniformLocations;

        struct ShaderProgramSource
        {
            std::string VertexSource;
            std::string FragmentSource;
        } m_Src;
    };
}
