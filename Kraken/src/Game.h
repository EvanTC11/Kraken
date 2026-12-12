#pragma once
#include <cassert>

namespace Kraken
{
    class Game
    {
    public:
        Game() = default;
        virtual ~Game() = default;

        virtual void Run() = 0;
        virtual void Stop() = 0; //{ m_Running = false; };

    protected:
        //bool m_Running;
    };
}
