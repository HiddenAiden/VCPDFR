# Development

## Current prototype

The `feat/core-framework` branch contains:

- a game-independent C++17 state machine for duty and callouts;
- unit tests that run without GTA VI;
- a native ViceHook `.asi` prototype with a **VCPDFR** page in ViceMenu;
- go on/off duty, a timer-based prototype dispatch offer, accept and complete actions.

The current callout uses a placeholder position near the player. It does **not** yet spawn a scene, create a police vehicle, control a siren, set a waypoint, pursue anybody or make an arrest. Those features require separate verification of the relevant natives on the target build.

## Target and compatibility

The first integration target is the community-supported Xbox Series build **1.0.2.1**, running through Vodka Continued with ViceHook. Vodka Continued is the runtime; ViceHook is the script hook, `.asi` loader and SDK. VISE is a separate compatible loader/framework and is not required by this prototype.

This is not an official Rockstar PC SDK. Native names have different confidence levels: a wrapper existing in `natives.h` does not prove that its name or behaviour has been verified in game.

References:

- [Vodka Continued](https://git.gtahub.st/ClemEsBot1/vodka-continued)
- [ViceHook plugin template](https://github.com/0x000NULL/vicehook-plugin-template)
- [ViceHook plugin documentation](https://github.com/0x000NULL/vicehook/blob/v0.29.2/docs/PLUGINS.md)
- [GTA VI modding tool chain](https://kerosene.gg/research/guides/tools/)
- [VISE](https://github.com/letilav0/VISE)

## Build the core tests

No game files or ViceHook SDK are needed:

```sh
cmake -S . -B build-core -DVCPDFR_BUILD_PLUGIN=OFF -DVCPDFR_BUILD_TESTS=ON
cmake --build build-core
ctest --test-dir build-core --output-on-failure
```

## Build the in-game plugin

Requirements: Windows x64, Visual Studio 2022 with the C++ workload, CMake 3.21+, and the `SDK/` folder from a ViceHook release.

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 `-D VICEHOOK_SDK="C:/path/to/ViceHook/SDK"
cmake --build build --config Release
```

The output is `build/Release/VCPDFR.asi`. Copy that file into the same mods folder as `ViceHook.dll`. Do not redistribute `ViceHook.dll` or its SDK with VCPDFR. See the ViceHook template for installation and reload instructions.

## Next implementation steps

1. Validate the prototype with the simulator and in game; record the exact ViceHook and game builds.
2. Verify position, blip/waypoint, vehicle spawning, siren and ped-task natives individually.
3. Replace the placeholder dispatch position with data-driven Leonida locations.
4. Add a game adapter interface so scene logic remains testable without the game.
5. Only then implement traffic stops, pursuits and arrests.
