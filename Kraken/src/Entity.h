#pragma once

#include "Shader.h"

#include <assimp/mesh.h>
#include <assimp/scene.h>

#include <glm/glm.hpp>
#include <vector>
#include <optional>
#include <filesystem>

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

    struct Texture2D
    {
        GLuint Val;
        uint32_t Width, Height;

        explicit Texture2D(const std::filesystem::path& path);
    };

    struct EntityData
    {
        std::vector<Vertex> Vertices;
        std::vector<uint32_t> Indices;

        explicit EntityData(const std::filesystem::path& path);
        EntityData(const std::vector<Vertex>& v, const std::vector<uint32_t>& i) : Vertices(v), Indices(i) {}

        void ProcessMesh(const aiMesh *mesh);
        void ProcessNode(const aiScene *scene, aiNode *node);
    };

    static void ProcessNode(const aiScene *scene, aiNode *node);

    class Entity
    {
    public:
        Entity() = default;

        Entity(EntityData data, const std::filesystem::path& shaderPath, const std::optional<std::filesystem::path>& textPath = {});
        static Entity FromObj(const std::filesystem::path& path, const std::filesystem::path& shaderPath, const std::optional<std::filesystem::path>& textPath = {});

        virtual ~Entity();

        void Bind() const;

        static void Unbind();

        // void SetShader(const Shader &shader)
        // { m_Shader = shader; }

        const Shader &GetShader() const
        { return m_Shader; }

        [[nodiscard]] size_t GetIndexCount() const { return m_Data.Indices.size(); }

        void SetRotationY(float radians) { m_RotationY = radians; }
        [[nodiscard]] float GetRotationY() const { return m_RotationY; }

        void SetPosition(const glm::vec3 pos) { m_Position = pos; UpdateModelMatrix(); }
        const glm::vec3& GetPosition() const { return m_Position; }

        [[nodiscard]] const glm::vec3& GetCentre() const { return m_ModelCenter; }
        // [[nodiscard]] const glm::mat4& GetModelMatrix() const { return m_ModelMatrix; }

        virtual void Render();
    private:
        void BufferData();
        void UpdateModelMatrix();
    private:
        EntityData m_Data;

        uint32_t m_Vao, m_Vbo, m_Ibo;
        Shader m_Shader;
        std::optional<Texture2D> m_Texture; // Texture requires

        glm::vec3 m_Position { 0.0f };
        glm::vec3 m_ModelCenter { 0.0f };
        glm::mat4 m_ModelMatrix { 0.0f };
        float m_RotationY = 0.0f;
    };
}
