#pragma once
#include "Module.h"

class Nuker : public Module {
public:
    int radius = 4; // Break radius around the player

    Nuker();
    virtual void onTick() override;
};