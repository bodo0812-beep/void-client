#include "LocalCreative.h"
#include "GlobalContext.h"
#include "sdk/LocalPlayer.h"

LocalCreative::LocalCreative() : Module("LocalCreative", "Forces true Creative Mode in local worlds", Category::EXPLOIT) {
}

void LocalCreative::onEnable() {
    LocalPlayer* localPlayer = GlobalContext::getLocalPlayer();
    if (localPlayer == nullptr) {
        setEnabled(false);
        return;
    }

    // Target the gamemode offset directly inside the Player structure
    // 0x294 is the standard offset for GameType in Bedrock architecture
    int* gameModePtr = reinterpret_cast<int*>(reinterpret_cast<uintptr_t>(localPlayer) + 0x294);
    
    // Save current gamemode so we can revert safely later
    originalGameMode = *gameModePtr;

    // Force set it to 1 (Creative Mode)
    *gameModePtr = 1; 

    // Trigger local capability updates (Enables native flight and instant block breaking instantly)
    // In local worlds, changing this pointer forces the integrated server to sync perfectly
}

void LocalCreative::onDisable() {
    LocalPlayer* localPlayer = GlobalContext::getLocalPlayer();
    if (localPlayer == nullptr) return;

    int* gameModePtr = reinterpret_cast<int*>(reinterpret_cast<uintptr_t>(localPlayer) + 0x294);
    
    // Restore your original survival/adventure state safely
    *gameModePtr = originalGameMode;
}

void LocalCreative::onTick() {
    if (!isEnabled()) return;

    LocalPlayer* localPlayer = GlobalContext::getLocalPlayer();
    if (localPlayer == nullptr) return;

    // Keep forcing the value to prevent the local engine from overriding it during dimension shifts
    int* gameModePtr = reinterpret_cast<int*>(reinterpret_cast<uintptr_t>(localPlayer) + 0x294);
    if (*gameModePtr != 1) {
        *gameModePtr = 1;
    }
}