#pragma once

#include "Event.h"

namespace Kraken
{
    class Layer
    {
    public:
        Layer() = default;
        virtual ~Layer() = default;

        std::vector<std::unique_ptr<Layer>>& GetTransitionQueue() { return m_TransitionQueue; }

        virtual void Update(float dt) = 0;
        virtual void Render() = 0;
        virtual void Reset() = 0;

        virtual void OnEvent(Event& e) = 0;

        template<std::derived_from<Layer> T, typename... Args>
        void TransitionTo(Args&&... args) {
            QueueTransition(std::make_unique<T>(std::forward<Args>(args)...));
        }

    private:
        void QueueTransition(std::unique_ptr<Layer> dest);
    protected:
        std::vector<std::unique_ptr<Layer>> m_TransitionQueue;
    };
}
