#pragma once
#include "Module.h"

class AntiCrystal : public Module {
public:
    AntiCrystal();
    virtual void onTick() override;
};