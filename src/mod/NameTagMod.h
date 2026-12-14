#pragma once

#include "ll/api/mod/NativeMod.h"

namespace nametag_mod {

struct Config {
    int  version = 1;
    bool enabled = true;

    // Placeholders: {name} = original nametag text.
    // Minecraft color codes use the section sign, e.g. "§b" = aqua, "§l" = bold, "§r" = reset.
    std::string format = "§b[Hero] §r{name}";

    // true  = only change nametags of players
    // false = change every actor that has a nametag (named mobs too)
    bool playersOnly = true;
};

class NameTagMod {
public:
    static NameTagMod& getInstance();

    NameTagMod() : mSelf(*ll::mod::NativeMod::current()) {}

    [[nodiscard]] ll::mod::NativeMod& getSelf() const { return mSelf; }

    bool load();
    bool enable();
    bool disable();

    Config& getConfig() { return mConfig; }

private:
    ll::mod::NativeMod& mSelf;
    Config              mConfig;
};

} // namespace nametag_mod
