#pragma once

#include "../engine/System.hpp"
#include "../components/NetworkComponent.hpp"

class NetworkSystem : public System {
public:
    void update(float deltaTime, std::vector<Entity*>& entities) override;
};
