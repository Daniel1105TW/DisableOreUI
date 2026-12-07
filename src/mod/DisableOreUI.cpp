#include "mod/DisableOreUI.h"

#include <array>
#include <cstdint>
#include <functional>
#include <string>
#include <unordered_map>

#include "ll/api/Config.h"
#include "ll/api/memory/Hook.h"
#include "ll/api/memory/Signature.h"
#include "ll/api/mod/RegisterHelper.h"

#include "mc/client/gui/OreUIScreenConfiguration.h"
#include "mc/client/gui/ScreenTechStackSelector.h"
#include "mc/client/gui/TechStack.h"

namespace disable_ore_ui {

namespace {

using namespace ll::literals;

constexpr std::array kOreUISignatures{
    // 26.60 Windows x64
    "55 41 57 41 56 41 55 41 54 56 57 53 48 81 EC ? ? ? ? 48 8D AC 24 ? ? ? ? 48 C7 85 ? ? ? ? ? ? ? ? 44 88 8D ? ? ? ? 45 89 C6"_sig,
    // Fallback
    "55 41 57 41 56 41 55 41 54 56 57 53 48 81 EC ? ? ? ? 48 8D AC 24 ? ? ? ? 48 C7 85 ? ? ? ? ? ? ? ? 44 88 8D ? ? ? ? 44 88 85 ? ? ? ? 48 89 D7"_sig,
};

uintptr_t resolveOreUIInit() {
    for (auto const& sig : kOreUISignatures) {
        if (void* addr = sig.resolve(true)) {
            return reinterpret_cast<uintptr_t>(addr);
        }
    }
    return 0;
}

bool isOreUIAllowedForScreen(std::string const& screenName) {
    auto& mod    = DisableOreUI::getInstance();
    auto& config = mod.getConfig();

    auto [it, inserted] = config.features.try_emplace(screenName, false);
    if (inserted) {
        mod.saveConfig();
    }

    return config.disableAll ? false : it->second;
}

void patchConfigurations(ui::ScreenTechStackSelector& selector) {
    auto& mod    = DisableOreUI::getInstance();
    auto& config = mod.getConfig();
    bool  dirty  = false;

    for (auto& [name, entry] : *selector.mConfigurations) {
        auto [it, inserted] = config.features.try_emplace(name, false);
        if (inserted) {
            dirty = true;
        }
        bool enabled        = config.disableAll ? false : it->second;
        *entry.mIsSelected  = [enabled]() { return enabled; };
        *entry.mIsSupported = [enabled]() { return enabled; };
    }

    if (dirty) {
        mod.saveConfig();
    }
}

LL_AUTO_STATIC_HOOK(
    OreUIInitHook,
    ll::memory::HookPriority::Normal,
    resolveOreUIInit(),
    void,
    ui::ScreenTechStackSelector& selector,
    void*                        a2,
    void*                        a3,
    void*                        a4,
    void*                        a5,
    void*                        a6
) {
    origin(selector, a2, a3, a4, a5, a6);
    patchConfigurations(selector);
    DisableOreUI::getInstance().getSelf().getLogger().info(
        "Patched {} OreUI screen configurations.",
        selector.mConfigurations->size()
    );
}

LL_AUTO_TYPE_INSTANCE_HOOK(
    GetTechStackHook,
    ll::memory::HookPriority::Normal,
    ui::ScreenTechStackSelector,
    &ui::ScreenTechStackSelector::getTechStackForScreen,
    ui::TechStack,
    std::string const& screenName
) {
    if (!isOreUIAllowedForScreen(screenName)) {
        return ui::TechStack::JsonUI;
    }
    return origin(screenName);
}

} // namespace

DisableOreUI& DisableOreUI::getInstance() {
    static DisableOreUI instance;
    return instance;
}

void DisableOreUI::ensureConfigLoaded() {
    if (mConfigLoaded) {
        return;
    }
    mConfigLoaded   = true;
    auto configPath = getSelf().getConfigDir() / "config.json";
    if (!ll::config::loadConfig(mConfig, configPath)) {
        getSelf().getLogger().warn("Failed to load config, using defaults.");
        saveConfig();
    }
}

bool DisableOreUI::load() {
    ensureConfigLoaded();
    return true;
}

bool DisableOreUI::enable() {
    getSelf().getLogger().info("DisableOreUI enabled (disableAll={}).", mConfig.disableAll);
    return true;
}

bool DisableOreUI::disable() { return true; }

void DisableOreUI::saveConfig() const {
    auto configPath = getSelf().getConfigDir() / "config.json";
    if (!ll::config::saveConfig(mConfig, configPath)) {
        getSelf().getLogger().error("Failed to save config to {}", configPath.string());
    }
}

} // namespace disable_ore_ui

LL_REGISTER_MOD(disable_ore_ui::DisableOreUI, disable_ore_ui::DisableOreUI::getInstance());
