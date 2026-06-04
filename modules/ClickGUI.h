#pragma once
#include "Module.h"

class ClickGUI : public Module {
public:
    ClickGUI();
    void onEnable() override;
    void onDisable() override;
    void onRender() override;
};