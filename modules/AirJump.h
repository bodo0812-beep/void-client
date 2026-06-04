#pragma once
#include "Module.h"
#include "sdk/LocalPlayer.h"

class AirJump : public Module {
public:
    AirJump();
    virtual void onTick() override;
};