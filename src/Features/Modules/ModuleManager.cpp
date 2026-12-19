#include "ModuleManager.hpp"
#include <Features/FeatureManager.hpp>
#include "Visual/Interface.hpp"
#include "Visual/ClickGui.hpp"
#include "Visual/Arraylist.hpp"
#include "Visual/Notifications.hpp"
#include "Visual/Watermark.hpp"
#include <algorithm>

class PlaceholderAura : public ModuleBase<PlaceholderAura> {
public:
    PlaceholderAura() : ModuleBase("Aura", "Combat module placeholder", ModuleCategory::Combat, 0, false) {
        mNames = {{Lowercase,"aura"},{LowercaseSpaced,"aura"},{Normal,"Aura"},{NormalSpaced,"Aura"}};
    }
};
class PlaceholderReach : public ModuleBase<PlaceholderReach> {
public:
    PlaceholderReach() : ModuleBase("Reach", "Combat module placeholder", ModuleCategory::Combat, 0, false) {
        mNames = {{Lowercase,"reach"},{LowercaseSpaced,"reach"},{Normal,"Reach"},{NormalSpaced,"Reach"}};
    }
};
class PlaceholderFly : public ModuleBase<PlaceholderFly> {
public:
    PlaceholderFly() : ModuleBase("Fly", "Movement module placeholder", ModuleCategory::Movement, 0, false) {
        mNames = {{Lowercase,"fly"},{LowercaseSpaced,"fly"},{Normal,"Fly"},{NormalSpaced,"Fly"}};
    }
};
class PlaceholderSpeed : public ModuleBase<PlaceholderSpeed> {
public:
    PlaceholderSpeed() : ModuleBase("Speed", "Movement module placeholder", ModuleCategory::Movement, 0, false) {
        mNames = {{Lowercase,"speed"},{LowercaseSpaced,"speed"},{Normal,"Speed"},{NormalSpaced,"Speed"}};
    }
};
class PlaceholderStealer : public ModuleBase<PlaceholderStealer> {
public:
    PlaceholderStealer() : ModuleBase("ChestStealer", "Player module placeholder", ModuleCategory::Player, 0, false) {
        mNames = {{Lowercase,"cheststealer"},{LowercaseSpaced,"chest stealer"},{Normal,"ChestStealer"},{NormalSpaced,"Chest Stealer"}};
    }
};
class PlaceholderSpammer : public ModuleBase<PlaceholderSpammer> {
public:
    PlaceholderSpammer() : ModuleBase("Spammer", "Misc module placeholder", ModuleCategory::Misc, 0, false) {
        mNames = {{Lowercase,"spammer"},{LowercaseSpaced,"spammer"},{Normal,"Spammer"},{NormalSpaced,"Spammer"}};
    }
};

void ModuleManager::init() {
    registerModule(std::make_shared<Interface>());
    registerModule(std::make_shared<ClickGui>());
    registerModule(std::make_shared<Arraylist>());
    registerModule(std::make_shared<Notifications>());
    registerModule(std::make_shared<Watermark>());
    registerModule(std::make_shared<PlaceholderAura>());
    registerModule(std::make_shared<PlaceholderReach>());
    registerModule(std::make_shared<PlaceholderFly>());
    registerModule(std::make_shared<PlaceholderSpeed>());
    registerModule(std::make_shared<PlaceholderStealer>());
    registerModule(std::make_shared<PlaceholderSpammer>());
    for (auto& m : mModules) {
        if (m->mName == "Interface" || m->mName == "ClickGui" || m->mName == "Arraylist" || m->mName == "Notifications" || m->mName == "Watermark") {
            m->mWantedState = true;
            m->mEnabled = true;
            m->onEnable();
        }
    }
}

void ModuleManager::shutdown() { mModules.clear(); }
void ModuleManager::registerModule(const std::shared_ptr<Module>& module) { mModules.push_back(module); }
std::vector<std::shared_ptr<Module>>& ModuleManager::getModules() { return mModules; }
Module* ModuleManager::getModule(const std::string& name) const {
    for (auto& m : mModules) if (m->mName == name) return m.get();
    return nullptr;
}
void ModuleManager::removeModule(const std::string& name) {
    mModules.erase(std::remove_if(mModules.begin(), mModules.end(),
        [&](auto& m){ return m->mName == name; }), mModules.end());
}
std::vector<std::shared_ptr<Module>>& ModuleManager::getModulesInCategory(int catId) {
    static std::vector<std::shared_ptr<Module>> out;
    out.clear();
    for (auto& m : mModules) if ((int)m->mCategory == catId) out.push_back(m);
    return out;
}
std::unordered_map<std::string, std::shared_ptr<Module>> ModuleManager::getModuleCategoryMap() {
    std::unordered_map<std::string, std::shared_ptr<Module>> map;
    for (auto& m : mModules) map[m->mName] = m;
    return map;
}
void ModuleManager::onClientTick() {
    for (auto& m : mModules) {
        if (m && m->mWantedState != m->mEnabled) {
            m->mEnabled = m->mWantedState;
            if (m->mEnabled) m->onEnable(); else m->onDisable();
        }
    }
}
nlohmann::json ModuleManager::serialize() const { return nlohmann::json::object(); }
nlohmann::json ModuleManager::serializeModule(Module* module) { return module ? module->serialize() : nlohmann::json::object(); }
void ModuleManager::deserialize(const nlohmann::json&, bool) {}
ClickGui* ModuleManager::clickGui() { return getModule<ClickGui>(); }
Interface* ModuleManager::interface() { return getModule<Interface>(); }
