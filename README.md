# NameTag Mod (LeviLamina client mod)

Changes how nametags are displayed in Minecraft Bedrock (Windows) by hooking the
client's nametag text lookup. It is a **native LeviLamina mod** (a C++ DLL),
not a `.mcaddon` behavior/resource pack, so it is built with xmake.

> Status: written against the public LeviLamina mod template, but **not compiled
> or tested** (no Windows/clang-cl/LeviLamina SDK available when it was written).
> Expect to fix small API mismatches on your first build.

## Config

`config.json` is created in the mod's config folder on first launch:

```json
{
  "version": 1,
  "enabled": true,
  "format": "§b[Hero] §r{name}",
  "playersOnly": true
}
```

- `{name}` is replaced with the original nametag.
- Use `§` color codes (`§a` green, `§l` bold, `§r` reset, ...).
- `playersOnly: false` also restyles named mobs.

## Build

Requirements: Windows, [xmake](https://xmake.io), Visual Studio 2022 or LLVM clang-cl, git.

1. In `xmake.lua`, pin `add_requires("levilamina ...")` to the LeviLamina **client**
   version of your LeviLauncher instance (for example `26.60.13`).
2. Run:

```
xmake repo -u
xmake f -y -p windows -a x64 -m release --target_type=client
xmake
```

The packed mod ends up in `bin/nametag-mod/` (and a zip if the modpacker rule produces one).

## Install

- Create a **LeviLamina client** instance in LeviLauncher matching your build version.
- Open that instance's mod management, then the LeviLamina section, and import the mod
  (LeviLauncher imports `.mcmod` or zip packages; otherwise copy the folder
  `bin/nametag-mod/` into the instance's `mods/` folder).

## If it does not compile

The hook targets `Actor::getNameTag()`. If your SDK version has no such symbol or
a different signature:

1. Open `mc/world/actor/Actor.h` from the generated LeviLamina headers and search for
   `NameTag`.
2. Change the hook target and return type accordingly. Players may also expose
   their display name through `Player::getName()`.
3. `Actor::isPlayer()` may be named differently; `hasCategory(ActorCategory::Player)`
   is the usual alternative.

Questions go to the LeviLamina Discord or issue tracker.

## Notes

- Client-only: it changes how *you* see nametags. Other players do not see it.
- Mods that draw their own labels are not affected.
- Re-check compatibility after every Minecraft or LeviLamina update.
