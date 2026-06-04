#pragma once
#include "Module.h"

class NoDamage : public Module {
public:
    NoDamage();
    virtual void onTick() override;
};