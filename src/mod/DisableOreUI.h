#pragma once

#include <string>
#include <unordered_map>

#include "ll/api/mod/NativeMod.h"

namespace disable_ore_ui {

struct Config {
    int                                   version    = 1;
    bool                                  disableAll = true;
    std::unordered_map<std::string, bool> features{};
};

class DisableOreUI {
public:
    static DisableOreUI& getInstance();

    DisableOreUI() : mSelf(*ll::mod::NativeMod::current()) {}

    [[nodiscard]] ll::mod::NativeMod& getSelf() const { return mSelf; }
    [[nodiscard]] Config&             getConfig() {
        ensureConfigLoaded();
        return mConfig;
    }

    bool load();
    bool enable();
    bool disable();

    void ensureConfigLoaded();
    void saveConfig() const;

private:
    ll::mod::NativeMod& mSelf;
    Config              mConfig{};
    bool                mConfigLoaded = false;
};

} // namespace disable_ore_ui
