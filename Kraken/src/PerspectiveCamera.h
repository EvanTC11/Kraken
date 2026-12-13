#pragma once

#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>
#include <glm/gtc/constants.hpp>

namespace Kraken
{
    class PerspectiveCamera
    {
    public:
        PerspectiveCamera(float fovRadians, float aspectRatio, float nearPlane, float farPlane,
                          const glm::vec3& position);

        void SetPosition(const glm::vec3& position);
        void SetAspectRatio(float aspectRatio);

        [[nodiscard]] const glm::vec3& GetPosition() const { return m_Position; }
        [[nodiscard]] const glm::mat4& GetViewProjectionMatrix() const { return m_ViewProjectionMatrix; }

        [[nodiscard]] float GetAspectRatio() const { return m_AspectRatio; }
        void MoveForward(float distance);
        void Rotate(float yawDelta, float pitchDelta);

    private:
        void RecalculateViewMatrix();
        void RecalculateProjectionMatrix();
        void RecalculateViewProjectionMatrix();

    private:
        float m_Near;
        float m_Far;
        float m_Fov;
        float m_AspectRatio;
        float m_Yaw = -glm::half_pi<float>();
        float m_Pitch = 0.0f;

        glm::vec3 m_Position{0.0f};
        glm::vec3 m_Forward{0.0f, 0.0f, -1.0f};
        glm::vec3 m_Up{0.0f, 1.0f, 0.0f};
        glm::mat4 m_ProjectionMatrix{1.0f};
        glm::mat4 m_ViewMatrix{1.0f};
        glm::mat4 m_ViewProjectionMatrix{1.0f};
    };
}
