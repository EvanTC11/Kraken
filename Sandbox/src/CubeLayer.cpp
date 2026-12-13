//
// Created by happy on 13/12/2026.
//

#include "CubeLayer.h"

#include "Application.h"

constexpr float FOV_RADIANS = 1.04719755f;
constexpr float MOVE_SPEED = 200.0f;
constexpr float CUBE_ROTATION_SPEED = 1.0f;

namespace Sandbox {
    CubeLayer::CubeLayer() : m_Cube(Kraken::Entity::FromObj(SANDBOX_CUBE_PATH, SANDBOX_STATIC_SHADER_PATH)), m_Camera(FOV_RADIANS, static_cast<float>(Kraken::Application::GetWindow().GetWidth()) / Kraken::Application::GetWindow().GetHeight(), 0.1f, 2000.0f, {static_cast<float>(Kraken::Application::GetWindow().GetWidth()) / 2.0f, static_cast<float>(Kraken::Application::GetWindow().GetHeight()) / 2.0f, 500.0f}) {
        // CubeLayer::Reset();
    }

    CubeLayer::~CubeLayer() {}

    void CubeLayer::Update(float dt) {
        m_Dt = dt;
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
        dispatcher.Dispatch<WindowClosedEvent>([this](WindowClosedEvent& e) { return OnWindowClosedEvent(e); });
        dispatcher.Dispatch<WindowResizedEvent>([this](WindowResizedEvent& e) {return OnWindowResizedEvent(e);} );
        dispatcher.Dispatch<KeyboardButtonPressedEvent>([this](KeyboardButtonPressedEvent& e) { return OnKeyboardPressedEvent(e); });
    }

    bool CubeLayer::OnWindowClosedEvent(WindowClosedEvent& e) {
        return true;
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