#include <Application.h>

#include "CubeLayer.h"

constexpr int WIDTH = 800;
constexpr int HEIGHT = 600;

int main()
{
    const Kraken::ApplicationInfo spec = {
        .WinInfo = Kraken::WindowInfo {
            .Title = "Cube Simulation",
            .Width = WIDTH,
            .Height = HEIGHT,
            .VSync = false,
        },

        .TargetFPS = 144,
    };

    Kraken::Application game(spec);
    game.PushLayer<Sandbox::CubeLayer>();
    game.Run();
}
