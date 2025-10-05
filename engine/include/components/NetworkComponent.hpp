/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** NetworkComponent.hpp
*/

#pragma once
#include "../engine/Component.hpp"

struct NetworkComponent : public Component {
    int networkId;
    bool isLocal;

    NetworkComponent(int networkId, bool isLocal) : networkId(networkId), isLocal(isLocal) {}
};
