#pragma once
#include <vector>
#include <string>
#include "Module.h"

class ModuleManager {
public:
    static std::vector<Module*> moduleList;

    static void init();
    static void shutdown();
    
    static Module* getModuleByName(const std::string& name);

    // Template function to easily get a module by its class
    template<typename T>
    static T* getModule() {
        for (Module* mod : moduleList) {
            T* result = dynamic_cast<T*>(mod);
            if (result != nullptr) {
                return result;
            }
        }
        return nullptr;
    }

    // Event hooks
    static void onTick();
    static void onRender();
    static void onKeyUpdate(int key, bool isDown);
};