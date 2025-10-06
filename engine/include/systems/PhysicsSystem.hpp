#pragma once

#include "../engine/System.hpp"
#include "../components/PositionComponent.hpp"
#include "../components/VelocityComponent.hpp"

class PhysicsSystem : public System {
public:
    void update(float deltaTime, std::vector<Entity*>& entities) override;
};
