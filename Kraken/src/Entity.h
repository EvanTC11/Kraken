#pragma once

#include "Shader.h"

#include <assimp/mesh.h>
#include <assimp/scene.h>

#include <glm/glm.hpp>
#include <vector>

namespace Kraken
{
    struct Vertex
    {
        glm::vec3 Position;
        glm::vec3 Normal;
        glm::vec2 Uv;

        Vertex(const glm::vec3 &position, const glm::vec3 &normal, const glm::vec2 &uv) : Position(position),
                                                                                          Normal(normal), Uv(uv)
        {}
    };

    class Entity
    {
    public:
        Entity(const std::vector<Vertex> &vertices, const std::vector<uint32_t> &indices, const std::filesystem::path& shaderPath);

        Entity(const std::filesystem::path& path, const std::filesystem::path& shaderPath);

        virtual ~Entity();

        void Bind() const;

        static void Unbind();

        // void SetShader(const Shader &shader)
        // { m_Shader = shader; }

        const Shader &GetShader() const
        { return m_Shader; }

        [[nodiscard]] size_t GetIndexCount() const { return m_Indices.size(); }

        void SetRotationY(float radians) { m_RotationY = radians; }
        [[nodiscard]] float GetRotationY() const { return m_RotationY; }

        virtual void Render();

    private:
        void ProcessMesh(const aiMesh *mesh);

        void ProcessNode(const aiScene *scene, aiNode *node);

        void BufferData();

    private:
        std::vector<Vertex> m_Vertices;
        std::vector<uint32_t> m_Indices;

        uint32_t m_Vao, m_Vbo, m_Ibo;
        Shader m_Shader;
        glm::vec3 m_ModelCenter{0.0f};
        float m_RotationY = 0.0f;
    };
}
