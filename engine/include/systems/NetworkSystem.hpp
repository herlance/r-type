#pragma once

#include "../engine/System.hpp"
#include "../engine/Registry.hpp"
#include "../components/NetworkComponent.hpp"

class NetworkSystem : public System {
public:
    void update(float deltaTime, Registry& registry) override;
};
