#include "mod/NameTagMod.h"

#include "ll/api/Config.h"
#include "ll/api/memory/Hook.h"
#include "ll/api/mod/RegisterHelper.h"

#include "mc/world/actor/Actor.h"

#include <array>
#include <string>

namespace nametag_mod {

NameTagMod& NameTagMod::getInstance() {
    static NameTagMod instance;
    return instance;
}

namespace {

// Actor::getNameTag returns a const reference, so the rewritten text has to
// live somewhere that outlives the call. A small ring buffer avoids one call
// overwriting the result of another call that is still in use.
std::string const& rememberResult(std::string text) {
    constexpr size_t kSlots = 64;
    static thread_local std::array<std::string, kSlots> ring;
    static thread_local size_t                          next = 0;

    auto& slot = ring[next];
    next       = (next + 1) % kSlots;
    slot       = std::move(text);
    return slot;
}

std::string applyFormat(std::string const& format, std::string const& original) {
    constexpr std::string_view kToken = "{name}";

    std::string out = format;
    size_t      pos = 0;
    while ((pos = out.find(kToken, pos)) != std::string::npos) {
        out.replace(pos, kToken.size(), original);
        pos += original.size();
    }
    return out;
}

} // namespace

// Hooks the function the client uses to read an actor's nametag text.
// NOTE: if this signature does not exist in your LeviLamina client SDK
// version, see the README "If it does not compile" section.
LL_TYPE_INSTANCE_HOOK(
    GetNameTagHook,
    ll::memory::HookPriority::Normal,
    Actor,
    &Actor::getNameTag,
    std::string const&
) {
    std::string const& original = origin();

    auto& cfg = NameTagMod::getInstance().getConfig();
    if (!cfg.enabled || original.empty()) {
        return original;
    }
    if (cfg.playersOnly && !this->isPlayer()) {
        return original;
    }
    return rememberResult(applyFormat(cfg.format, original));
}

bool NameTagMod::load() {
    auto& logger = getSelf().getLogger();
    logger.info("Loading NameTag mod");

    auto path = getSelf().getConfigDir() / "config.json";
    if (!ll::config::loadConfig(mConfig, path)) {
        logger.warn("Could not read config, writing defaults to {}", path.string());
        ll::config::saveConfig(mConfig, path);
    }
    return true;
}

bool NameTagMod::enable() {
    GetNameTagHook::hook();
    getSelf().getLogger().info("NameTag mod enabled");
    return true;
}

bool NameTagMod::disable() {
    GetNameTagHook::unhook();
    getSelf().getLogger().info("NameTag mod disabled");
    return true;
}

} // namespace nametag_mod

LL_REGISTER_MOD(nametag_mod::NameTagMod, nametag_mod::NameTagMod::getInstance());
