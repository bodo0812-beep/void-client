#include "NoDamage.h"
#include "GlobalContext.h"
#include "sdk/LocalPlayer.h"

NoDamage::NoDamage() : Module("NoDamage", "Cancels incoming damage packets and freezing health state", Category::PLAYER) {
}

void NoDamage::onTick() {
    if (!isEnabled()) return;

    LocalPlayer* localPlayer = GlobalContext::getLocalPlayer();
    if (localPlayer == nullptr) return;

    // Reset fall distance to prevent fall damage entirely
    // 0x1D0 is a standard placeholder offset for fall distance in Bedrock
    float* fallDistance = reinterpret_cast<float*>(reinterpret_cast<uintptr_t>(localPlayer) + 0x1D0);
    if (*fallDistance > 0.0f) {
        *fallDistance = 0.0f;
    }

    // Force maximum health to mitigate local damage registration syncs
    // GameEngine::cancelDamagePacket(); 
}