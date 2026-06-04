#pragma once
#include "Module.h"
#include "sdk/LocalPlayer.h"

class Speed : public Module {
public:
    Speed();
    virtual void onTick() override;
};