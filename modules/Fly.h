#pragma once
#include "Module.h"
#include "sdk/LocalPlayer.h"

class Fly : public Module {
public:
    Fly();
    virtual void onTick() override;
};