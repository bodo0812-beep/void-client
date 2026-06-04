#include "Hooks.h"
#include "../sdk/ClientInstance.h"
#include "../modules/ModuleManager.h"
#include "../utils/MemoryUtils.h"
#include <minhook/MinHook.h>
#include <iostream>

// مؤشرات الدوال الأصلية (Original Function Pointers)
Hooks::PlayerTick Hooks::oPlayerTick = nullptr;

bool Hooks::Initialize() {
    if (MH_Initialize() != MH_OK) return false;

    // 1. البحث عن عنوان دالة التحديث (PlayerTick) عبر النمط البرمجي (Signature Scanning)
    // هذا الجزء يضمن استقرار الهاك حتى لو تغيرت الـ Offsets في التحديثات
    uintptr_t tickAddr = MemoryUtils::FindPattern("48 8B C4 55 57 41 56 48 8D A8 ? ? ? ? 48 81 EC");

    if (tickAddr == 0) {
        std::cout << "[Hooks] Error: Could not find PlayerTick signature." << std::endl;
        return false;
    }

    // 2. إنشاء الـ Hook (ربط دالتنا بدالة اللعبة الأصلية)
    if (MH_CreateHook((LPVOID)tickAddr, &hkPlayerTick, reinterpret_cast<LPVOID*>(&oPlayerTick)) != MH_OK) {
        return false;
    }

    // 3. تفعيل الـ Hook
    if (MH_EnableHook((LPVOID)tickAddr) != MH_OK) {
        return false;
    }

    std::cout << "[Hooks] Successfully hooked PlayerTick at: 0x" << std::hex << tickAddr << std::endl;
    return true;
}

void __fastcall Hooks::hkPlayerTick(void* player) {
    // A. تحديث مؤشر اللاعب المحلي في كل Tick
    // هذا الجزء حيوي جداً لتجنب الكراش (Crash)
    ClientInstance::localPlayer = reinterpret_cast<LocalPlayer*>(player);

    // B. تشغيل منطق الموديولات المفعّلة
    // نقوم بتمرير التحكم للمدير ليقوم بتحديث كل موديول على حدة
    ModuleManager::Get().OnUpdate();

    // C. تنفيذ الدالة الأصلية للعبة
    // إذا لم نقم بهذا، ستتوقف اللعبة عن الاستجابة (Freeze)
    if (oPlayerTick) {
        oPlayerTick(player);
    }
}

void Hooks::Uninitialize() {
    // تنظيف النظام عند إغلاق الهاك أو الضغط على END
    MH_DisableHook(MH_ALL_HOOKS);
    MH_RemoveHook(MH_ALL_HOOKS);
    MH_Uninitialize();
    std::cout << "[Hooks] Hooking system uninitialized." << std::endl;
}