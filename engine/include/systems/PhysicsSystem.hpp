#pragma once

#include "../engine/System.hpp"
#include "../engine/Registry.hpp"

class PhysicsSystem : public System {
public:
    void update(float deltaTime, Registry& registry) override;
};
