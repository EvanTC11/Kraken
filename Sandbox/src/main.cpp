#include <Game.h>
#include <Shader.h>
#include <Entity.h>
#include <filesystem>
#include <Window.h>
#include <PerspectiveCamera.h>
#include <glm/gtc/type_ptr.hpp>
#include <print>

constexpr int WIDTH = 800;
constexpr int HEIGHT = 600;

constexpr float MOVE_SPEED = 200.0f;
constexpr float CUBE_ROTATION_SPEED = 1.0f;

class Test final : public Kraken::Game
{
public:
    Test() : m_Window({.Title = "Best Game Ever", .Width = WIDTH, .Height = HEIGHT, .EventCallback = [this](Event& e) { OnEvent(e); } }),
             m_Camera(1.04719755f, static_cast<float>(WIDTH) / HEIGHT, 0.1f, 2000.0f,
                      {static_cast<float>(WIDTH) / 2.0f, static_cast<float>(HEIGHT) / 2.0f, 500.0f}),
             m_Dt(0.0f)
    {
    }

    void Run() override
    {
        const std::vector vertices =
        {
            Kraken::Vertex({static_cast<float>(WIDTH) / 2.0f - 50.0f, static_cast<float>(HEIGHT) / 2.0f - 50.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}),
            Kraken::Vertex({static_cast<float>(WIDTH) / 2.0f + 50.0f, static_cast<float>(HEIGHT) / 2.0f - 50.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 0.0f}),
            Kraken::Vertex({static_cast<float>(WIDTH) / 2.0f + 50.0f, static_cast<float>(HEIGHT) / 2.0f + 50.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f}),
            Kraken::Vertex({static_cast<float>(WIDTH) / 2.0f - 50.0f, static_cast<float>(HEIGHT) / 2.0f + 50.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 1.0f})
        };

        const std::vector<uint32_t> indices =
        {
            0, 1, 2,
            2, 3, 0
        };

        Kraken::Entity squareFromPredefined(vertices, indices, SANDBOX_SHADER_PATH);
        Kraken::Entity squareFromObj(std::filesystem::path(SANDBOX_SQUARE_PATH), SANDBOX_SHADER_PATH);
        Kraken::Entity cube(std::filesystem::path(SANDBOX_CUBE_PATH), SANDBOX_SHADER_PATH);

        // m_Window.RegisterEntity(squareFromPredefined);

        m_Running = true;
        auto last = glfwGetTime();
        while (m_Running && m_Window.IsRunning())
        {
            Kraken::Window::BeginFrame();

            auto now = glfwGetTime();
            m_Dt = now - last;
            last = now;
            cube.SetRotationY(cube.GetRotationY() +
                              static_cast<float>(CUBE_ROTATION_SPEED * m_Dt));

            squareFromPredefined.GetShader().Bind();
            squareFromPredefined.GetShader().SetUniformMat4f("u_ViewProjectionMatrix", m_Camera.GetViewProjectionMatrix());

            squareFromObj.GetShader().Bind();
            squareFromObj.GetShader().SetUniformMat4f("u_ViewProjectionMatrix", m_Camera.GetViewProjectionMatrix());

            cube.GetShader().Bind();
            cube.GetShader().SetUniformMat4f("u_ViewProjectionMatrix", m_Camera.GetViewProjectionMatrix());

            squareFromPredefined.Render();
            squareFromObj.Render();
            cube.Render();

            m_Window.EndFrame();
        }
    }

    void Stop() override
    {
    }

private:
    void OnEvent(Event& e) {
        EventDispatcher dispatcher(e);
        dispatcher.Dispatch<WindowClosedEvent>([this](WindowClosedEvent& e) { return OnWindowClosedEvent(e); });
        dispatcher.Dispatch<WindowResizedEvent>([this](WindowResizedEvent& e) {return OnWindowResizedEvent(e);} );
        dispatcher.Dispatch<KeyboardButtonPressedEvent>([this](KeyboardButtonPressedEvent& e) { return OnKeyboardPressedEvent(e); });
    }

    bool OnWindowClosedEvent(WindowClosedEvent& e) {
        m_Running = false;
        return true;
    }

    bool OnWindowResizedEvent(WindowResizedEvent& e) {
        glViewport(0, 0, e.GetWidth(), e.GetHeight());
        if (e.GetHeight() > 0)
            m_Camera.SetAspectRatio(static_cast<float>(e.GetWidth()) / static_cast<float>(e.GetHeight()));
        return true;
    }

    bool OnKeyboardPressedEvent(KeyboardButtonPressedEvent& e) {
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
        }

        return true;
    }

private:
    Kraken::Window m_Window;
    Kraken::PerspectiveCamera m_Camera;

    bool m_Running = false;
    double m_Dt;
};

int main()
{
    Test test;
    test.Run();
}
