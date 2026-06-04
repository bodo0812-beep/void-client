#pragma once
#include "Module.h"

class KillAura : public Module {
public:
    // Module settings and toggles
    bool hitPlayers = true;
    bool hitMobs = false; // Your requested feature to toggle mob attacking

    KillAura();
    virtual void onTick() override;
};