//
// Created by happy on 13/12/2026.
//

#include "CubeLayer.h"
#include "Application.h"
#include <random>

constexpr float FOV_RADIANS = 1.04719755f;
constexpr float MOVE_SPEED = 200.0f;
constexpr float CUBE_ROTATION_SPEED = 1.0f;

namespace Sandbox {
    CubeLayer::CubeLayer() : m_Cube(Kraken::Entity::FromObj(SANDBOX_CUBE_PATH, SANDBOX_STATIC_SHADER_PATH)), m_Camera(FOV_RADIANS, static_cast<float>(Kraken::Application::GetWindow().GetWidth()) / Kraken::Application::GetWindow().GetHeight(), 0.1f, 2000.0f, {static_cast<float>(Kraken::Application::GetWindow().GetWidth()) / 2.0f, static_cast<float>(Kraken::Application::GetWindow().GetHeight()) / 2.0f, 500.0f}) {
        std::random_device rd;
        auto gen = std::mt19937(rd());
        auto randomVel = std::uniform_int_distribution<>(-5, 5);

        m_CubeVel = glm::vec3(randomVel(gen), randomVel(gen), 0.0f);
    }

    CubeLayer::~CubeLayer() = default;

    void CubeLayer::Update(float dt) {
        m_Dt = dt;
        m_Camera.SetPosition(glm::vec3(m_Camera.GetPosition() + m_CubeVel));

        const glm::vec3 cubeCenter = m_Cube.GetCentre();

        auto cameraPos = m_Camera.GetPosition() + m_CubeVel * dt;

        constexpr float cubeExtentXZ = 50.0f;
        constexpr float cubeExtentY = 50.0f;

        const float depth = cameraPos.z - (cubeCenter.z + cubeExtentXZ);
        const float halfHeight = depth * std::tan(FOV_RADIANS * 0.5f);
        const float halfWidth = halfHeight * m_Camera.GetAspectRatio();

        const float limitX = halfWidth - cubeExtentXZ;
        const float limitY = halfHeight - cubeExtentY;

        const float minX = cubeCenter.x - limitX;
        const float maxX = cubeCenter.x + limitX;
        const float minY = cubeCenter.y - limitY;
        const float maxY = cubeCenter.y + limitY;

        if (cameraPos.x < minX) {
            cameraPos.x = minX;
            m_CubeVel.x = glm::abs(m_CubeVel.x);
        } else if (cameraPos.x > maxX) {
            cameraPos.x = maxX;
            m_CubeVel.x = -glm::abs(m_CubeVel.x);
        }

        if (cameraPos.y < minY) {
            cameraPos.y = minY;
            m_CubeVel.y = glm::abs(m_CubeVel.y);
        } else if (cameraPos.y > maxY) {
            cameraPos.y = maxY;
            m_CubeVel.y = -glm::abs(m_CubeVel.y);
        }

        m_Camera.SetPosition(cameraPos);
    }

    void CubeLayer::Render() {
        m_Cube.SetRotationY(m_Cube.GetRotationY() + CUBE_ROTATION_SPEED * m_Dt);

        m_Cube.GetShader().Bind();
        m_Cube.GetShader().SetUniformMat4f("u_ViewProjectionMatrix", m_Camera.GetViewProjectionMatrix());
        m_Cube.GetShader().SetUniform4f("u_LightPosition", m_LightPosition);
        m_Cube.Render();
    }

    void CubeLayer::Reset() {
        const auto width = Kraken::Application::GetWindow().GetWidth();
        const auto height = Kraken::Application::GetWindow().GetHeight();

        m_Camera = Kraken::PerspectiveCamera(FOV_RADIANS, static_cast<float>(width) / height, 0.1f, 2000.0f,{static_cast<float>(width) / 2.0f, static_cast<float>(height) / 2.0f, 500.0f});
    }

    void CubeLayer::OnEvent(Event& e) {
        EventDispatcher dispatcher(e);
        dispatcher.Dispatch<WindowResizedEvent>([this](WindowResizedEvent& e) {return OnWindowResizedEvent(e);} );
        dispatcher.Dispatch<KeyboardButtonPressedEvent>([this](KeyboardButtonPressedEvent& e) { return OnKeyboardPressedEvent(e); });
    }

    bool CubeLayer::OnWindowResizedEvent(WindowResizedEvent& e) {
        if (e.GetHeight() > 0)
            m_Camera.SetAspectRatio(static_cast<float>(e.GetWidth()) / static_cast<float>(e.GetHeight()));
        return true;
    }

    bool CubeLayer::OnKeyboardPressedEvent(KeyboardButtonPressedEvent& e) {
        switch (e.GetKeyCode()) {
            case GLFW_KEY_A:
            case GLFW_KEY_LEFT: {
                auto pos = m_Camera.GetPosition();
                pos.x -= static_cast<float>(MOVE_SPEED * m_Dt);
                m_Camera.SetPosition(pos);
                break;
            }

            case GLFW_KEY_D:
            case GLFW_KEY_RIGHT: {
                auto pos = m_Camera.GetPosition();
                pos.x += static_cast<float>(MOVE_SPEED * m_Dt);
                m_Camera.SetPosition(pos);
                break;
            }

            case GLFW_KEY_W: {
                m_Camera.MoveForward(static_cast<float>(MOVE_SPEED * m_Dt));
                break;
            }

            case GLFW_KEY_S: {
                m_Camera.MoveForward(-static_cast<float>(MOVE_SPEED * m_Dt));
                break;
            }

            default:
                break;
        }

        return true;
    }
}