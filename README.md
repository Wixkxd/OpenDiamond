# OpenDiamond

OpenDiamond is an open-source WUPS plugin for Minecraft: Wii U Edition.

This repository contains only the local game and user-interface functionality. The following proprietary or hosted-service features have been removed:

- license activation and per-user product settings;
- vendor server and crash-report uploads;
- account/profile integration;
- forum, friend-service, and public-game integration.

Minecraft's own gameplay networking remains available because it is part of the game functionality, not an OpenDiamond hosted service.

## Branding

The application, storage identifiers, build targets, and output artifacts use the `OpenDiamond` name. The default accent and logo are neutral gray.

## Build

Install a current devkitPro Wii U environment with WUT and WiiUPluginSystem. Set `DEVKITPRO` and `DEVKITPPC`, then build the plugin:

```powershell
cmake -S wups -B build/wups -G Ninja -DCMAKE_TOOLCHAIN_FILE="$env:DEVKITPRO/cmake/WiiU.cmake"
cmake --build build/wups
```

The repository also provides a reproducible Docker build:

```powershell
docker build -t opendiamond-builder .
docker run --rm -v "${PWD}:/project" -w /project opendiamond-builder make -C wups -j2
```

The plugin output is `wups/OpenDiamond.wps`.

The repository does not include a private SDK, embedded credentials, or a bundled devkitPro installation.

## License

OpenDiamond is distributed under the GNU General Public License, version 3 or later. See [LICENSE](LICENSE).

Third-party code under `libs/` and vendored source directories retains its original license. Review those license files before redistribution. You are responsible for ensuring you have the right to use any game binaries, symbols, or platform SDK components required by your local build.

See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) for the current redistribution review inventory.
