#include "Layer.h"

namespace Kraken
{
    void Layer::QueueTransition(std::unique_ptr<Layer> dest) {
        m_TransitionQueue.push_back(std::move(dest));
    }
}