#pragma once
#include <Windows.h>

class Hooks {
public:
    static bool Initialize();
    static void Uninitialize();

private:
    // Typedef for LocalPlayer::tick function
    typedef void(__thiscall* PlayerTick)(void* player);
    static inline PlayerTick oPlayerTick = nullptr;

    // Our custom detour function
    static void __fastcall hkPlayerTick(void* player);
};