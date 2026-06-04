#pragma once
#include "Module.h"

class Hitbox : public Module {
public:
    Hitbox();
    virtual void onTick() override;
};