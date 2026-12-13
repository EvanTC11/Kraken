#pragma once

#include <vector>
#include <memory>

#include "Layer.h"
#include "Window.h"

namespace Kraken
{
    struct ApplicationInfo
    {
        WindowInfo WinInfo;
        uint32_t TargetFPS;
    };

    class Application
    {
    public:
        explicit Application(const ApplicationInfo& info);
        virtual ~Application() = default;

        template<std::derived_from<Layer> T>
        void PushLayer() { m_Layers.push_back(std::make_unique<T>()); }


        void Run();

        static Application& Get();
        static Window& GetWindow() { return Get().m_Window; }
    private:
        void RaiseEvent(Event &e);
    private:
        ApplicationInfo m_Info;
        Window m_Window;
        std::vector<std::unique_ptr<Layer>> m_Layers;
        bool m_Running;
    };
}
