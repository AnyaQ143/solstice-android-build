#include "ModuleManager.hpp"
#include <Features/FeatureManager.hpp>
#include "Visual/Interface.hpp"
#include "Visual/ClickGui.hpp"
#include "Visual/Arraylist.hpp"
#include <algorithm>

void ModuleManager::init() {
    registerModule(std::make_shared<Interface>());
    registerModule(std::make_shared<ClickGui>());
    registerModule(std::make_shared<Arraylist>());
    for (auto& m : mModules) {
        m->mWantedState = true;
        m->mEnabled = true;
        m->onEnable();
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
