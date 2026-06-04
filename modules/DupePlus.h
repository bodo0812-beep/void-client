#pragma once
#include "Module.h"

class DupePlus : public Module {
public:
    DupePlus();
    virtual void onTick() override;
};