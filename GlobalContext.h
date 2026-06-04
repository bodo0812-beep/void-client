#pragma once
#include "sdk/ClientInstance.h"

class GlobalContext {
private:
    static ClientInstance* clientInstance;

public:
    static void setClientInstance(ClientInstance* ci);
    static ClientInstance* getClientInstance();
    static LocalPlayer* getLocalPlayer();
};