#include "Entity.h"

#include <filesystem>
#include <assimp/Importer.hpp>
#include <assimp/DefaultLogger.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>
#include <glm/gtc/matrix_transform.hpp>
#include <limits>
#include <utility>

#include "stb_image.h"

namespace Kraken
{
    Texture2D::Texture2D(const std::filesystem::path &path) {
                if (!std::filesystem::exists(path)) {
            throw std::runtime_error(std::format("Path: {} doesn't exist", path.string()));
        }

        stbi_set_flip_vertically_on_load(true);

        int width, height, channels;
        uint8_t* data = stbi_load(path.string().c_str(), &width, &height, &channels, 0);
        if (!data)
            throw std::runtime_error(std::format("Failed to load texture: {}, for reason: {}", path.string(), stbi_failure_reason()));

        GLenum format = 0;
        GLint internalFormat = 0;
        switch (channels) {
            case 1: {
                format = GL_RED;
                internalFormat = GL_RGB8;
                break;
            }

            case 2: {
                format = GL_RG;
                internalFormat = GL_RGB8;
                break;
            }

            case 3: {
                format = GL_RGB;
                internalFormat = GL_RGB8;
                break;
            }

            case 4: {
                format = GL_RGBA;
                internalFormat = GL_RGB8;
                break;
            }

            default:
                stbi_image_free(data);
                throw std::runtime_error(std::format("Invalid channel count ({}) in texture at path: {}", channels, path.string()));
        }

        GLuint texture = 0;
        glGenTextures(1, &texture);
        glBindTexture(GL_TEXTURE_2D, texture);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 4);

        glGenerateMipmap(GL_TEXTURE_2D);
        stbi_image_free(data);

        Val = texture;
        Width = static_cast<uint32_t>(width);
        Height = static_cast<uint32_t>(height);
    }

    EntityData::EntityData(const std::filesystem::path &path) {
        if (!std::filesystem::exists(path)) {
            throw std::runtime_error(std::format("Invalid mesh path: {}", path.string()));
        }

        Assimp::Importer importer;
        Assimp::DefaultLogger::create("ENTITY DEBUGGER", Assimp::Logger::VERBOSE, aiDefaultLogStream_STDOUT);

        const aiScene *scene = importer.ReadFile(path.string().c_str(), aiProcess_Triangulate);
        if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
        {
            throw std::runtime_error(std::format("Failed to load model: {}", importer.GetErrorString()));
        }

        ProcessNode(scene, scene->mRootNode);
        Assimp::DefaultLogger::kill();
    }

    void EntityData::ProcessMesh(const aiMesh *mesh)
    {
        for (uint32_t i = 0; i < mesh->mNumVertices; i++)
        {
            glm::vec3 position = {};
            position.x = mesh->mVertices[i].x;
            position.y = mesh->mVertices[i].y;
            position.z = mesh->mVertices[i].z;

            glm::vec3 normal = {};
            normal.x = mesh->mNormals[i].x;
            normal.y = mesh->mNormals[i].y;
            normal.z = mesh->mNormals[i].z;

            glm::vec2 uv(0.0f, 0.0f);
            if (mesh->mTextureCoords[0])
            {
                uv.x = mesh->mTextureCoords[0][i].x;
                uv.y = mesh->mTextureCoords[0][i].y;
            }

            Vertices.emplace_back(position, normal, uv);
        }

        for (uint32_t i = 0; i < mesh->mNumFaces; i++)
        {
            const aiFace face = mesh->mFaces[i];
            for (size_t j = 0; j < face.mNumIndices; j++)
            {
                Indices.push_back(face.mIndices[j]);
            }
        }
    }

    void EntityData::ProcessNode(const aiScene *scene, aiNode *node)
    {
        for (uint32_t i = 0; i < node->mNumMeshes; i++)
        {
            const aiMesh *mesh = scene->mMeshes[node->mMeshes[i]];
            ProcessMesh(mesh);
        }

        for (uint32_t i = 0; i < node->mNumChildren; i++)
        {
            ProcessNode(scene, node->mChildren[i]);
        }
    }

    Entity::Entity(EntityData data, const std::filesystem::path& shaderPath, const std::optional<std::filesystem::path>& textPath)
            : m_Data(std::move(data)), m_Vao(0), m_Vbo(0), m_Ibo(0), m_Shader(shaderPath), m_Texture(textPath)
    {
        BufferData();
    }

    Entity Entity::FromObj(const std::filesystem::path &path, const std::filesystem::path &shaderPath,
        const std::optional<std::filesystem::path> &textPath) {
        Entity ret(EntityData(path), shaderPath, textPath);
        ret.BufferData();

        return ret;
    }

    Entity::~Entity()
    {
        if (m_Texture.has_value()) {
            glDeleteTextures(1, &m_Texture.value().Val);
        }

        glDeleteVertexArrays(1, &m_Vao);
        glDeleteBuffers(1, &m_Vbo);
        glDeleteBuffers(1, &m_Ibo);
    }

    void Entity::Bind() const
    {
        glBindVertexArray(m_Vao);
        glBindBuffer(GL_ARRAY_BUFFER, m_Vbo);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_Ibo);
    }

    void Entity::Unbind()
    {
        glBindVertexArray(0);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    }

    void Entity::Render()
    {
        m_Shader.Bind();
        if (m_Texture.has_value()) {
            m_Shader.SetUniform1i("u_Texture", 0);
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, m_Texture.value().Val);
        }

        UpdateModelMatrix();
        m_Shader.SetUniformMat4f("u_ModelMatrix", m_ModelMatrix);

        Bind();
        glDrawElements(GL_TRIANGLES, static_cast<int>(m_Data.Indices.size()), GL_UNSIGNED_INT, nullptr);

        if (m_Texture.has_value()) {
            glBindTexture(GL_TEXTURE_2D, 0);
        }
    }

    void Entity::BufferData()
    {
        if (!m_Data.Vertices.empty())
        {
            glm::vec3 minBounds(std::numeric_limits<float>::max());
            glm::vec3 maxBounds(std::numeric_limits<float>::lowest());
            for (const auto& vertex : m_Data.Vertices)
            {
                minBounds = glm::min(minBounds, vertex.Position);
                maxBounds = glm::max(maxBounds, vertex.Position);
            }
            m_ModelCenter = (minBounds + maxBounds) * 0.5f;
        }

        glGenVertexArrays(1, &m_Vao);
        glBindVertexArray(m_Vao);

        glGenBuffers(1, &m_Vbo);
        glBindBuffer(GL_ARRAY_BUFFER, m_Vbo);
        glBufferData(GL_ARRAY_BUFFER, m_Data.Vertices.size() * sizeof(Vertex), m_Data.Vertices.data(), GL_STATIC_DRAW);

        // Position
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void *>(offsetof(Vertex, Position)));

        // Normal
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void *>(offsetof(Vertex, Normal)));

        // UV
        glEnableVertexAttribArray(2);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void *>(offsetof(Vertex, Uv)));

        glGenBuffers(1, &m_Ibo);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_Ibo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, m_Data.Indices.size() * sizeof(uint32_t), m_Data.Indices.data(), GL_STATIC_DRAW);
    }
    void Entity::UpdateModelMatrix()
    {
        m_ModelMatrix =
            glm::translate(glm::mat4(1.0f), m_Position) *
            glm::translate(glm::mat4(1.0f), m_ModelCenter) *
            glm::rotate(glm::mat4(1.0f), m_RotationY, glm::vec3(0.0f, 1.0f, 0.0f)) *
            glm::translate(glm::mat4(1.0f), -m_ModelCenter);
    }
}
