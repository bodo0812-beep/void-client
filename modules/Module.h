#pragma once
#include <string>

class Module {
private:
    std::string name;
    bool enabled;
    int keybind;

public:
    Module(const std::string& modName, int bind = 0) : name(modName), enabled(false), keybind(bind) {}
    virtual ~Module() {}

    void Toggle() {
        enabled = !enabled;
        if (enabled) OnEnable();
        else OnDisable();
    }

    bool IsEnabled() const { return enabled; }
    std::string GetName() const { return name; }
    int GetKeybind() const { return keybind; }
    void SetKeybind(int bind) { keybind = bind; }

    virtual void OnEnable() {}
    virtual void OnDisable() {}
    virtual void OnUpdate() {}
};