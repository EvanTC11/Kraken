#pragma once

#include <Layer.h>
#include <Entity.h>
#include <PerspectiveCamera.h>
#include <glm/vec4.hpp>

namespace Sandbox
{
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
        bool OnWindowClosedEvent(WindowClosedEvent &e);
        bool OnWindowResizedEvent(WindowResizedEvent &e);
        bool OnKeyboardPressedEvent(KeyboardButtonPressedEvent &e);

    private:
        Kraken::Entity m_Cube;
        Kraken::PerspectiveCamera m_Camera;
        glm::vec4 m_LightPosition{300.0f, 400.0f, 300.0f, 1.0f};

        float m_Dt = 1.0f;
    };
}
