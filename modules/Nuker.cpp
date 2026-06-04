#include "Nuker.h"
#include "GlobalContext.h"
#include "sdk/LocalPlayer.h"

Nuker::Nuker() : Module("Nuker", "Automatically breaks all blocks around you while walking", Category::WORLD) {
}

void Nuker::onTick() {
    if (!isEnabled()) return;

    LocalPlayer* localPlayer = GlobalContext::getLocalPlayer();
    if (localPlayer == nullptr) return;

    // Check if player is moving to execute the break logic
    Vector3 vel = localPlayer->getVelocity();
    if (vel.x == 0.0f && vel.z == 0.0f) return;

    Vector3 myPos = localPlayer->getPosition();

    // 3D Loop through blocks surrounding the player
    for (int x = -radius; x <= radius; x++) {
        for (int y = -radius; y <= radius; y++) {
            for (int z = -radius; z <= radius; z++) {
                
                Vector3 blockPos(myPos.x + x, myPos.y + y, myPos.z + z);
                
                // Trigger instant destruction packet for non-air blocks
                // if (BlockSource::getBlockType(blockPos) != BlockType::AIR) {
                //     GamePlayerAPI::destroyBlockInstantly(blockPos);
                // }
            }
        }
    }
}