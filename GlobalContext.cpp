#include "GlobalContext.h"

// Define and initialize the static member to prevent linker errors
ClientInstance* GlobalContext::clientInstance = nullptr;

void GlobalContext::setClientInstance(ClientInstance* ci) {
    clientInstance = ci;
}

ClientInstance* GlobalContext::getClientInstance() {
    return clientInstance;
}

LocalPlayer* GlobalContext::getLocalPlayer() {
    if (clientInstance == nullptr) return nullptr;
    return clientInstance->getLocalPlayer();
}