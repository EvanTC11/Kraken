//
// Created by root on 07/07/24.
//

#pragma once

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

        Shader& operator=(const Shader& other) = delete;

        const uint32_t GetId() const
        { return m_Id; }

        void SetUniformMat4f(const char *name, const glm::mat4 &matrix) const;

        void Bind() const;

        void Unbind() const;

    private:
        uint32_t Compile(uint32_t type, const char *src);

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
