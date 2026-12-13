#pragma once

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include "Entity.h"
#include "Event.h"

namespace Kraken
{
    struct WindowInfo
    {
        const char *Title;
        uint32_t Width, Height;
        bool VSync;
        std::function<void(Event& e)> EventCallback;
    };

    class Window
    {
    public:
        explicit Window(const WindowInfo &info);
        ~Window();

        void Destroy();

        [[nodiscard]] GLFWwindow *GetGLFWWindow() const { return m_Window; }

        static void BeginFrame();
        void EndFrame() const;

        [[nodiscard]] bool IsRunning() const { return !glfwWindowShouldClose(m_Window); }

        [[nodiscard]] uint32_t GetWidth() const { return m_Width; }
        [[nodiscard]] uint32_t GetHeight() const { return m_Height; }

        void SetEventCallback(const std::function<void(Event& e)>& fn) { m_EventCallback = fn; }
    protected:
        void SetWidth(const uint32_t w) { m_Width = w; }
        void SetHeight(const uint32_t h) { m_Height = h; }

    private:
        void RaiseEvent(Event& e) const { if (m_EventCallback) { m_EventCallback(e); } }

    private:
        std::function<void(Event &e)> m_EventCallback;

        uint32_t m_Width, m_Height;

        GLFWwindow* m_Window;
        bool m_Destroyed;
    };
}