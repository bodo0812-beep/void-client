#pragma once
#include "Module.h"

class AutoCrystal : public Module {
public:
    float targetRange = 6.0f;
    float crystalRange = 5.0f;

    AutoCrystal();
    virtual void onTick() override;
};