# OpenDiamond mc library

This directory is the project-local copy of the Minecraft Wii U header library
from `Pink-Diamond_2_3_2/src/libs/mc`.

OpenDiamond builds only from this directory. The Makefiles do not read source
files from `Pink-Diamond_2_3_2` or from an externally supplied `SRCDIR`.

The following Lua integration files are intentionally excluded:

- `mc_lua.cpp`
- `mc_lua.h`
- `mc_lua_common.h`

Lua bindings and the original obfuscation helpers were removed for the
OpenDiamond open-source build.
