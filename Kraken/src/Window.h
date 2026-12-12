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

        void RegisterEntity(const Entity &entity) { m_Entities.push_back(entity); }

        void RenderEntities();

        [[nodiscard]] const std::vector<Entity> &GetEntities() const { return m_Entities; }

        std::vector<Entity> &GetEntities() { return m_Entities; }

        [[nodiscard]] GLFWwindow *GetGLFWWindow() const { return m_Window; }

        static void BeginFrame();

        void EndFrame() const;

        [[nodiscard]] bool IsRunning() const { return !glfwWindowShouldClose(m_Window); }

    private:
        void RaiseEvent(Event& e) const { if (m_EventCallback) { m_EventCallback(e); } }

    private:
        std::vector<Entity> m_Entities;

        std::function<void(Event &e)> m_EventCallback;
        GLFWwindow* m_Window;
        bool m_Destroyed;
    };
}