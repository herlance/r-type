#pragma once

#include "../engine/System.hpp"
#include "../engine/Registry.hpp"
#include "../components/PositionComponent.hpp"
#include "../components/VelocityComponent.hpp"

class PhysicsSystem : public System {
public:
    void update(float deltaTime, Registry& registry) override;
};
