#include "Hitbox.h"
#include "GlobalContext.h"
#include "sdk/Entity.h"
#include <vector>

Hitbox::Hitbox() : Module("Hitbox", "Expands enemy hitboxes to hit them easily", Category::COMBAT) {
}

void Hitbox::onTick() {
    if (!isEnabled()) return;

    // NOTE: To get all entities, we will later hook the 'Level' or 'EntityList' from the game.
    // This is a placeholder vector to show how the logic loops through enemies.
    std::vector<Entity*> entityList; 

    for (Entity* enemy : entityList) {
        if (enemy != nullptr) {
            // Standard Minecraft hitbox is around 0.6 in width and 1.8 in height.
            // We will expand the width to 3.0f to make them huge targets!
            enemy->setHitboxSize(3.0f, 3.0f);
        }
    }
}