#include "Speed.h"

Speed::Speed() : Module("Speed", "Increases player movement speed", Category::MOVEMENT) {
}

void Speed::onTick() {
    if (!isEnabled()) return;

    // Placeholder: Needs real LocalPlayer pointer from ClientInstance later
    LocalPlayer* localPlayer = nullptr; 
    
    if (localPlayer != nullptr) {
        Vector3 vel = localPlayer->getVelocity();
        
        // Multiply horizontal velocity to move faster (X and Z axes)
        vel.x *= 1.3f;
        vel.z *= 1.3f;
        
        localPlayer->setVelocity(vel);
    }
}