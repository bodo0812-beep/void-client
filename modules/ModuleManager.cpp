#include "ModuleManager.h"
#include <Windows.h>
#include <iostream>

// تأكد من عمل Include لجميع الموديولات التي لديك
#include "ClickGUI.h"
#include "Fly.h"
#include "KillAura.h"
#include "Speed.h"
#include "AirJump.h"
#include "Nuker.h"
#include "Hitbox.h"
#include "AutoCrystal.h"
#include "AntiCrystal.h"
#include "Dupe.h"
#include "DupePlus.h"
#include "LocalCreative.h"
#include "NoDamage.h"

void ModuleManager::Initialize() {
    // تسجيل الموديولات (يجب إضافة كل موديول هنا ليتم التعرف عليه)
    modules.push_back(std::make_shared<ClickGUI>());
    modules.push_back(std::make_shared<Fly>());
    modules.push_back(std::make_shared<KillAura>());
    modules.push_back(std::make_shared<Speed>());
    modules.push_back(std::make_shared<AirJump>());
    modules.push_back(std::make_shared<Nuker>());
    modules.push_back(std::make_shared<Hitbox>());
    modules.push_back(std::make_shared<AutoCrystal>());
    modules.push_back(std::make_shared<AntiCrystal>());
    modules.push_back(std::make_shared<Dupe>());
    modules.push_back(std::make_shared<DupePlus>());
    modules.push_back(std::make_shared<LocalCreative>());
    modules.push_back(std::make_shared<NoDamage>());

    std::cout << "[ModuleManager] تم تحميل الموديولات بنجاح. العدد الإجمالي: " << modules.size() << std::endl;
}

void ModuleManager::OnUpdate() {
    for (const auto& mod : modules) {
        // فحص ضغط الزر الخاص بكل موديول
        // 0x1 تعني أن الضغط حدث في هذه اللحظة تحديداً (لضمان عدم التكرار السريع)
        if (mod->GetKeybind() != 0 && (GetAsyncKeyState(mod->GetKeybind()) & 0x1)) {
            mod->Toggle();
        }

        // تشغيل الموديول إذا كان مفعلاً
        if (mod->IsEnabled()) {
            mod->OnUpdate();
        }
    }
}

// دالة إضافية هامة للرسم
void ModuleManager::OnRender() {
    for (const auto& mod : modules) {
        if (mod->IsEnabled()) {
            mod->onRender();
        }
    }
}

const std::vector<std::shared_ptr<Module>>& ModuleManager::GetModules() const {
    return modules;
}