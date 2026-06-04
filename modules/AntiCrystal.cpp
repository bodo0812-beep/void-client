#include "AntiCrystal.h"
#include "GlobalContext.h"
#include "sdk/Entity.h"
#include <vector>

AntiCrystal::AntiCrystal() : Module("AntiCrystal", "Instantly destroys nearby enemy crystals or shields feet", Category::COMBAT) {
}

void AntiCrystal::onTick() {
    if (!isEnabled()) return;

    LocalPlayer* localPlayer = GlobalContext::getLocalPlayer();
    if (localPlayer == nullptr) return;

    std::vector<Entity*> entityList; // Global entities tracker

    for (Entity* entity : entityList) {
        if (entity == nullptr) continue;

        // Check if the entity runtime ID matches an End Crystal (ID varies by version)
        if (entity->getEntityTypeId() == 71) { 
            // Send instant attack packet to destroy the crystal safely before the enemy can detonate it
            // Game::attackEntity(entity);
        }
    }
}