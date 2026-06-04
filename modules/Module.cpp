#include "Module.h"

Module::Module(std::string name, std::string description, Category category) {
    this->name = name;
    this->description = description;
    this->category = category;
    this->enabled = false;
}

std::string Module::getName() {
    return this->name;
}

std::string Module::getDescription() {
    return this->description;
}

Category Module::getCategory() {
    return this->category;
}

bool Module::isEnabled() {
    return this->enabled;
}

void Module::setEnabled(bool toggled) {
    this->enabled = toggled;
    if (this->enabled) {
        this->onEnable();
    } else {
        this->onDisable();
    }
}

void Module::toggle() {
    this->setEnabled(!this->enabled);
}

void Module::onEnable() {
    // Override in child classes
}

void Module::onDisable() {
    // Override in child classes
}

void Module::onTick() {
    // Override in child classes
}