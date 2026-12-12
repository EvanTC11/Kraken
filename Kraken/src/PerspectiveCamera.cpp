#include "PerspectiveCamera.h"

#include <glm/ext/scalar_constants.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <stdexcept>

namespace Kraken
{
    PerspectiveCamera::PerspectiveCamera(const float fovRadians, const float aspectRatio,
                                         const float nearPlane, const float farPlane,
                                         const glm::vec3& position)
        : m_Near(nearPlane),
          m_Far(farPlane),
          m_Fov(fovRadians),
          m_AspectRatio(aspectRatio),
          m_Position(position)
    {
        if (m_Fov <= 0.0f || m_Fov >= glm::pi<float>() ||
            m_AspectRatio <= 0.0f || m_Near <= 0.0f || m_Far <= m_Near)
        {
            throw std::invalid_argument("Invalid perspective camera projection parameters");
        }

        RecalculateProjectionMatrix();
        RecalculateViewMatrix();
        RecalculateViewProjectionMatrix();
    }

    void PerspectiveCamera::SetPosition(const glm::vec3& position)
    {
        m_Position = position;
        RecalculateViewMatrix();
        RecalculateViewProjectionMatrix();
    }

    void PerspectiveCamera::SetAspectRatio(const float aspectRatio)
    {
        if (aspectRatio <= 0.0f)
            throw std::invalid_argument("Perspective camera aspect ratio must be positive");

        m_AspectRatio = aspectRatio;
        RecalculateProjectionMatrix();
        RecalculateViewProjectionMatrix();
    }

    void PerspectiveCamera::MoveForward(const float distance)
    {
        SetPosition(m_Position + m_Forward * distance);
    }

    void PerspectiveCamera::Rotate(float yawDelta, float pitchDelta)
    {
        m_Yaw += yawDelta;
        m_Pitch = glm::clamp(m_Pitch + pitchDelta,
                             glm::radians(-89.0f), glm::radians(89.0f));

        m_Forward = glm::normalize(glm::vec3(
            glm::cos(m_Yaw) * glm::cos(m_Pitch),
            glm::sin(m_Pitch),
            glm::sin(m_Yaw) * glm::cos(m_Pitch)));

        RecalculateViewMatrix();
        RecalculateViewProjectionMatrix();
    }
    void PerspectiveCamera::RecalculateViewMatrix()
    {
        m_ViewMatrix = glm::lookAt(m_Position, m_Position + m_Forward, m_Up);
    }

    void PerspectiveCamera::RecalculateProjectionMatrix()
    {
        m_ProjectionMatrix = glm::perspective(m_Fov, m_AspectRatio, m_Near, m_Far);
    }

    void PerspectiveCamera::RecalculateViewProjectionMatrix()
    {
        m_ViewProjectionMatrix = m_ProjectionMatrix * m_ViewMatrix;
    }
}
