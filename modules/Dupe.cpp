#include "Dupe.h"
#include "GlobalContext.h"
#include "sdk/LocalPlayer.h"

Dupe::Dupe() : Module("Dupe", "Copies the held item and drops it beneath your feet", Category::EXPLOIT) {
}

void Dupe::onTick() {
    if (!isEnabled()) return;

    LocalPlayer* localPlayer = GlobalContext::getLocalPlayer();
    if (localPlayer == nullptr) return;

    // 1. Get current player position
    Vector3 myPos = localPlayer->getPosition();

    // 2. Calculate the position exactly 1 block underneath the player
    Vector3 dropPos = myPos;
    dropPos.y -= 1.0f; 

    // 3. Conceptual layout for reading the held item and forcing the drop packet
    // ItemStack* heldItem = localPlayer->getCarriedItem();
    
    if (localPlayer != nullptr) {
        // Send a simulated packet to the server telling it that the item was dropped at 'dropPos'
        // ServerNetwork::sendDropPacket(heldItem, dropPos);
    }

    // Auto-disable immediately so the duplication logic runs only once per toggle
    setEnabled(false);
}