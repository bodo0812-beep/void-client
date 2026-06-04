#pragma once
#include "Vector3.h"

class Entity {
public:
    Vector3 getPosition() {
        return *reinterpret_cast<Vector3*>(reinterpret_cast<uintptr_t>(this) + 0x4C0);
    }

    // Get the runtime entity type ID from memory
    int getEntityTypeId() {
        // 0x160 is a placeholder offset for the entity identifier type
        return *reinterpret_cast<int*>(reinterpret_cast<uintptr_t>(this) + 0x160);
    }

    // Check if the entity is a real player
    bool isPlayer() {
        // 319 is the constant runtime ID for players in Minecraft Bedrock
        return getEntityTypeId() == 319;
    }
};