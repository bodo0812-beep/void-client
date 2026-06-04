#include "Module.h"
#include "../sdk/ClientInstance.h"

class Fly : public Module {
public:
    Fly() : Module("Fly", 'F') {} // التفعيل بحرف F

    void OnUpdate() override {
        auto player = ClientInstance::localPlayer;
        if (player) {
            // تجعل السرعة العمودية صفراً ليطير اللاعب
            player->SetVelocity(Vector3(0, 0, 0));
        }
    }
};