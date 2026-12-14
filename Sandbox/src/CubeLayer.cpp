#include "CubeLayer.h"
#include "Application.h"

#include <random>

constexpr float FOV_RADIANS = 1.04719755f;
constexpr float MOVE_SPEED = 200.0f;
constexpr float CUBE_ROTATION_SPEED = 1.0f;

namespace Sandbox {
    CubeLayer::CubeLayer() : m_Camera(FOV_RADIANS, static_cast<float>(Kraken::Application::GetWindow().GetWidth()) / Kraken::Application::GetWindow().GetHeight(), 0.1f, 2000.0f, {static_cast<float>(Kraken::Application::GetWindow().GetWidth()) / 2.0f, static_cast<float>(Kraken::Application::GetWindow().GetHeight()) / 2.0f, 500.0f}) {
        std::random_device rd;
        auto gen = std::mt19937(rd());
        auto randomVel = std::uniform_int_distribution<>(-5, 5);

        m_Cubes.reserve(NUM_CUBES);
        for (int i = 0; i < NUM_CUBES; ++i) {
            m_Cubes.emplace_back(
                SANDBOX_CUBE_PATH,
                SANDBOX_STATIC_SHADER_PATH,
                glm::vec3(randomVel(gen), randomVel(gen), 0.0f));
        }
    }

    CubeLayer::~CubeLayer() = default;

    void CubeLayer::Update(float dt) {
        m_Dt = dt;

        for (auto& cube : m_Cubes) {
            glm::vec3 cubePos = cube.Handle.GetPosition() + cube.Vel;
            const glm::vec3& cameraPos = m_Camera.GetPosition();

            const glm::vec3 cubeCenter = cube.Handle.GetCentre();

            constexpr float cubeExtentXZ = 50.0f;
            constexpr float cubeExtentY = 50.0f;
            
            auto worldCenter = cubePos + cubeCenter;
            const auto depth = cameraPos.z - worldCenter.z; // camera looks down -Z
            const float halfHeight = depth * std::tan(FOV_RADIANS * 0.5f);
            const float halfWidth = halfHeight * m_Camera.GetAspectRatio();

            const float minX = cameraPos.x - halfWidth + cubeExtentXZ;
            const float maxX = cameraPos.x + halfWidth - cubeExtentXZ;
            const float minY = cameraPos.y - halfHeight + cubeExtentY;
            const float maxY = cameraPos.y + halfHeight - cubeExtentY;


            if (worldCenter.x < minX) {
                worldCenter.x = minX;
                cube.Vel.x = glm::abs(cube.Vel.x);
            } else if (worldCenter.x > maxX) {
                worldCenter.x = maxX;
                cube.Vel.x = -glm::abs(cube.Vel.x);
            }

            if (worldCenter.y < minY) {
                worldCenter.y = minY;
                cube.Vel.y = glm::abs(cube.Vel.y);
            } else if (worldCenter.y > maxY) {
                worldCenter.y = maxY;
                cube.Vel.y = -glm::abs(cube.Vel.y);
            }

            for (auto& a : m_Cubes) {
                for (auto& b : m_Cubes) {
                    const auto centerA = a.Handle.GetPosition() + a.Handle.GetCentre();
                    const auto centerB = b.Handle.GetPosition() + b.Handle.GetCentre();

                    const float overlapX = 100.0f - std::abs(centerB.x - centerA.x);
                    const float overlapY = 100.0f - std::abs(centerB.y - centerA.y);

                    if (overlapX <= 0.0f || overlapY <= 0.0f)
                        continue;

                    glm::vec3 normal(0.0f);
                    float penetration;
                    if (overlapX < overlapY) {
                        normal.x = centerB.x >= centerA.x ? 1.0f : -1.0f;
                        penetration = overlapX;
                    } else {
                        normal.y = centerB.y >= centerA.y ? 1.0f : -1.0f;
                        penetration = overlapY;
                    }

                    a.Handle.SetPosition(a.Handle.GetPosition() - normal * (penetration * 0.5f));
                    b.Handle.SetPosition(b.Handle.GetPosition() + normal * (penetration * 0.5f));

                    const float speedTowardContact = glm::dot(b.Vel - a.Vel, normal);
                    if (speedTowardContact < 0.0f) {
                        constexpr float restitution = 0.8f;
                        const float impulse = -(1.0f + restitution) * speedTowardContact * 0.5f;
                        a.Vel -= impulse * normal;
                        b.Vel += impulse * normal;
                    }
                }
            }

            cube.Handle.SetPosition(worldCenter - cubeCenter);
        }
    }

    void CubeLayer::Render() {
        for (auto& cube : m_Cubes) {
            cube.Handle.SetRotationY(cube.Handle.GetRotationY() + CUBE_ROTATION_SPEED * m_Dt);

            cube.Handle.GetShader().Bind();
            cube.Handle.GetShader().SetUniformMat4f("u_ViewProjectionMatrix", m_Camera.GetViewProjectionMatrix());
            cube.Handle.GetShader().SetUniform4f("u_LightPosition", m_LightPosition);
            cube.Handle.Render();
        }
    }

    void CubeLayer::Reset() {
        const auto width = Kraken::Application::GetWindow().GetWidth();
        const auto height = Kraken::Application::GetWindow().GetHeight();

        m_Camera = Kraken::PerspectiveCamera(FOV_RADIANS, static_cast<float>(width) / height, 0.1f, 2000.0f,{static_cast<float>(width) / 2.0f, static_cast<float>(height) / 2.0f, 500.0f});
    }

    void CubeLayer::OnEvent(Event& e) {
        EventDispatcher dispatcher(e);
        dispatcher.Dispatch<WindowResizedEvent>([this](WindowResizedEvent& e) {return OnWindowResizedEvent(e);} );
    }

    bool CubeLayer::OnWindowResizedEvent(WindowResizedEvent& e) {
        if (e.GetHeight() > 0)
            m_Camera.SetAspectRatio(static_cast<float>(e.GetWidth()) / static_cast<float>(e.GetHeight()));
        return true;
    }
}