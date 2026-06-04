#include <Windows.h>
#include <iostream>
#include "modules/ModuleManager.h"
#include "utils/Hooks.h"

// دالة تهيئة الـ Client وتغيير اسم النافذة
void InitializeClient() {
    // 1. تهيئة الـ Managers
    ModuleManager::Get().Initialize();
    Hooks::Init();

    // 2. تغيير اسم النافذة إلى "Void"
    HWND gameWindow = GetActiveWindow();
    if (gameWindow) {
        SetWindowTextA(gameWindow, "Void Client");
    }

    std::cout << "[Client] Void Client Injected Successfully!" << std::endl;
}

// دالة التشغيل الأساسية (Entry Point)
DWORD WINAPI MainThread(LPVOID lpParameter) {
    InitializeClient();

    // حلقة البقاء (ليظل الهاك يعمل في الخلفية)
    while (true) {
        if (GetAsyncKeyState(VK_END) & 1) break; // اضغط END للخروج وإغلاق الهاك
        ModuleManager::Get().OnUpdate();
        Sleep(10);
    }

    // تنظيف الموارد قبل الخروج (لمنع الـ Crash)
    FreeLibraryAndExitThread((HMODULE)lpParameter, 0);
    return 0;
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
    switch (ul_reason_for_call) {
    case DLL_PROCESS_ATTACH:
        // تشغيل الهاك في خيط منفصل
        CreateThread(0, 0, (LPTHREAD_START_ROUTINE)MainThread, hModule, 0, 0);
        break;
    case DLL_PROCESS_DETACH:
        // تنظيف الـ Hooks عند إغلاق اللعبة
        Hooks::Shutdown();
        break;
    }
    return TRUE;
}