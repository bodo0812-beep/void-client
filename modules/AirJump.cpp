#include "AirJump.h"

AirJump::AirJump() : Module("AirJump", "Allows you to jump infinitely in mid-air", Category::MOVEMENT) {
}

void AirJump::onTick() {
    if (!isEnabled()) return;

    // Placeholder: Will be replaced with the actual LocalPlayer pointer from ClientInstance
    LocalPlayer* localPlayer = nullptr; 

    if (localPlayer != nullptr) {
        // Constantly tell the game engine that we are standing on a solid block
        localPlayer->setOnGround(true);
    }
}