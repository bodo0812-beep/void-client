#pragma once
#include "Module.h"

class LocalCreative : public Module {
private:
    int originalGameMode = 0;

public:
    LocalCreative();
    virtual void onEnable() override;
    virtual void onDisable() override;
    virtual void onTick() override;
};