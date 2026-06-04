#pragma once
#include "LocalPlayer.h"
#include <Windows.h>

class ClientInstance {
public:
    // This is the pointer that holds the local player data
    // We update this every tick so it never points to invalid memory
    static inline LocalPlayer* localPlayer = nullptr;

    // The function that bridges the game memory to our framework
    static void UpdateLocalPlayer() {
        // Accessing the game instance
        // Note: The offset 0x1234 (example) must be replaced with the correct 
        // pointer to the game's instance in version 1.21.2
        uintptr_t gameInstance = *reinterpret_cast<uintptr_t*>(GetModuleHandleA("Minecraft.Windows.exe") + 0x3891234);
        
        if (gameInstance != 0) {
            // Path to LocalPlayer: Instance -> LocalPlayer
            localPlayer = *reinterpret_cast<LocalPlayer**>(gameInstance + 0x108);
        }
    }

    static LocalPlayer* GetLocalPlayer() {
        return localPlayer;
    }
};