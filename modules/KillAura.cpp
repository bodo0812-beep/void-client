#include "KillAura.h"
#include "GlobalContext.h"
#include "sdk/Entity.h"
#include <vector>
#include <cmath>

KillAura::KillAura() : Module("KillAura", "Automatically attacks players and/or mobs around you", Category::COMBAT) {
}

void KillAura::onTick() {
    if (!isEnabled()) return;

    LocalPlayer* localPlayer = GlobalContext::getLocalPlayer();
    if (localPlayer == nullptr) return;

    Vector3 myPos = localPlayer->getPosition();

    // Entity list placeholder (Will be populated via Level class later)
    std::vector<Entity*> entityList; 

    for (Entity* entity : entityList) {
        if (entity == nullptr || entity == (Entity*)localPlayer) continue;

        // 1. Filter checks based on settings
        bool isTargetPlayer = entity->isPlayer();

        if (isTargetPlayer && !hitPlayers) continue; // Skip if it's a player and hitPlayers is false
        if (!isTargetPlayer && !hitMobs) continue;    // Skip if it's a mob and hitMobs is false

        // 2. Distance check (Range Check)
        Vector3 enemyPos = entity->getPosition();
        float distance = std::sqrt(std::pow(enemyPos.x - myPos.x, 2) + 
                                   std::pow(enemyPos.y - myPos.y, 2) + 
                                   std::pow(enemyPos.z - myPos.z, 2));

        if (distance <= 4.5f) { // Default reach range of 4.5 blocks
            // Trigger attack function and send transaction packet to server
            // Game::AttackEntity(localPlayer, entity);
            break; // Target single entity per tick for anti-cheat bypass
        }
    }
}