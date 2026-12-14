#pragma once

#include <Layer.h>
#include <Entity.h>
#include <PerspectiveCamera.h>
#include <glm/vec4.hpp>
#include <vector>
namespace Sandbox
{
    struct Cube
    {
        Kraken::Entity Handle;
        glm::vec3 Vel { 0.0f };

        Cube(const std::filesystem::path& meshPath,
            const std::filesystem::path& shaderPath,
            const glm::vec3& vel)
            : Handle(Kraken::EntityData(meshPath), shaderPath), Vel(vel) {}
    };

    constexpr int NUM_CUBES = 2;

    class CubeLayer : public Kraken::Layer
    {
    public:
        CubeLayer();
        ~CubeLayer() override;

        void Update(float dt) override;
        void Render() override;
        void Reset() override;

        void OnEvent(Event &e) override;
    private:
        bool OnWindowResizedEvent(WindowResizedEvent &e);
    private:
        std::vector<Cube> m_Cubes;
        Kraken::PerspectiveCamera m_Camera;

        glm::vec4 m_LightPosition {300.0f, 400.0f, 300.0f, 1.0f};

        float m_Dt = 1.0f;
    };
}
