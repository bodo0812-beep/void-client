#include "ClickGUI.h"
#include "../sdk/ClientInstance.h"
#include "../modules/ModuleManager.h"
#include "../GlobalContext.h"
#include <imgui.h>

// ربط الموديل بالاسم، الوصف، التصنيف، وزر INSERT
ClickGUI::ClickGUI() : Module("ClickGUI", "Main Menu", Category::CLIENT, VK_INSERT) {}

void ClickGUI::onEnable() {
    auto instance = GlobalContext::getInstance();
    if (instance) instance->setMouseEnabled(true);
}

void ClickGUI::onDisable() {
    auto instance = GlobalContext::getInstance();
    if (instance) instance->setMouseEnabled(false);
}

void ClickGUI::onRender() {
    if (!isEnabled()) return;

    ImGui::Begin("Client Menu", nullptr, ImGuiWindowFlags_AlwaysAutoResize);

    // حلقة تمر على كل الموديلات لإنشاء الأزرار تلقائياً
    for (auto& mod : ModuleManager::Get().GetModules()) {
        bool enabled = mod->IsEnabled();
        if (ImGui::Checkbox(mod->GetName().c_str(), &enabled)) {
            mod->Toggle();
        }
    }

    ImGui::End();
}