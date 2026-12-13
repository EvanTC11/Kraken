#include "Application.h"

#include <ranges>
#include <thread>
#include <assert.h>

namespace Kraken
{
    static Application* s_Application = nullptr;

    Application::Application(const ApplicationInfo& info) : m_Info(info), m_Running(false), m_Window(info.WinInfo) {
        s_Application = this;

        m_Window.SetEventCallback([this](Event& e) { RaiseEvent(e); });
    }

    void Application::Run() {
        m_Running = true;
        auto now = glfwGetTime();
        while (m_Running && m_Window.IsRunning()) {
            const auto last = now;
            now = glfwGetTime();
            const double dt = now - last;
            const auto frameStart = glfwGetTime();

            Window::BeginFrame();
            for (auto& layer : m_Layers) {
                layer->Update(dt);
            }

            for (auto& layer : m_Layers) {
                layer->Render();
            }

            for (auto& layer : m_Layers) {
                if (auto& queue = layer->GetTransitionQueue(); !queue.empty()) {
                    auto next = std::move(queue.front());
                    layer = std::move(next);
                }
            }

            m_Window.EndFrame();

            if (const auto elapsed = glfwGetTime() - frameStart; elapsed < (1000 / m_Info.TargetFPS)) {
                std::this_thread::sleep_for(std::chrono::milliseconds(1000 / m_Info.TargetFPS));
            }
        }
    }

    Application &Application::Get() {
        assert(s_Application);
        return *s_Application;
    }

    void Application::RaiseEvent(Event &e) {
        for (auto& layer : std::views::reverse(m_Layers)) {
            layer->OnEvent(e);

            if (e.Handled)
                break;
        }
    }
}
