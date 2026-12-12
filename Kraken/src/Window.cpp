#include "Window.h"
#include <iostream>

namespace Kraken
{
    Window::Window(const WindowInfo &info) : m_Destroyed(false), m_EventCallback(info.EventCallback)
    {
        if (!glfwInit())
        {
            throw std::runtime_error("Failed to initialize GLFW!");
        }

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

        m_Window = glfwCreateWindow(info.Width, info.Height, info.Title, nullptr, nullptr);
        if (!m_Window)
        {
            glfwTerminate();
            throw std::runtime_error("Failed to create GLFW window!");
        }

        if (info.VSync)
            glfwSwapInterval(1);
        else
            glfwSwapInterval(0);

        glfwMakeContextCurrent(m_Window);

        if (const GLenum err = glewInit(); err != GLEW_OK)
        {
            throw std::runtime_error(std::format("Failed to initialize GLEW: {}", reinterpret_cast<const char*>(glewGetErrorString(err))));
        }

        glEnable(GL_DEPTH_TEST);
        glEnable(GL_CULL_FACE);
        glFrontFace(GL_CCW);

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

        int framebufferWidth = 0;
        int framebufferHeight = 0;
        glfwGetFramebufferSize(m_Window, &framebufferWidth, &framebufferHeight);
        glViewport(0, 0, framebufferWidth, framebufferHeight);

        glfwSetWindowUserPointer(m_Window, this);
        glfwSetWindowCloseCallback(m_Window, [](GLFWwindow* win)
        {
            const auto* window = static_cast<Window*>(glfwGetWindowUserPointer(win));

            WindowClosedEvent ev;
            window->RaiseEvent(ev);
        });

        glfwSetWindowSizeCallback(m_Window, [](GLFWwindow* win, int w, int h)
        {
            const auto* window = static_cast<Window*>(glfwGetWindowUserPointer(win));

            WindowResizedEvent ev(w, h);
            window->RaiseEvent(ev);
        });

        glfwSetKeyCallback(m_Window, [](GLFWwindow* win, int key, int scancode, int action, int mods)
        {
           const auto* window = static_cast<Window*>(glfwGetWindowUserPointer(win));

            switch (action) {
                case GLFW_PRESS:
                case GLFW_REPEAT: {
                    KeyboardButtonPressedEvent ev(key);
                    window->RaiseEvent(ev);
                    break;
                }

                case GLFW_RELEASE: {
                    KeyboardButtonReleasedEvent ev(key);
                    window->RaiseEvent(ev);
                    break;
                }
            }
        });

        glfwSetMouseButtonCallback(m_Window, [](GLFWwindow* win, int button, int action, int mods)
        {
            const auto* window = static_cast<Window*>(glfwGetWindowUserPointer(win));

            switch (action) {
                case GLFW_PRESS: {
                    MouseButtonPressedEvent ev(button);
                    window->RaiseEvent(ev);
                    break;
                }

                case GLFW_RELEASE: {
                    MouseButtonReleasedEvent ev(button);
                    window->RaiseEvent(ev);
                    break;
                }
            }
        });

        glfwSetCursorPosCallback(m_Window, [](GLFWwindow* win, double x, double y)
        {
            const auto* window = static_cast<Window*>(glfwGetWindowUserPointer(win));

            MouseMovedEvent ev(x, y);
            window->RaiseEvent(ev);
        });
    }

    void Window::RenderEntities()
    {
        if (m_Entities.empty())
            return;

        for (auto &entity: m_Entities)
        {
            entity.Render();
        }
    }

    void Window::BeginFrame() {
        glfwPollEvents();
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

    void Window::EndFrame() const
    {
        glfwSwapBuffers(m_Window);
    }

    void Window::Destroy()
    {
        glfwDestroyWindow(m_Window);
        glfwTerminate();

        m_Destroyed = true;
    }

    Window::~Window()
    {
        if (!m_Destroyed)
            Destroy();
    }
}
