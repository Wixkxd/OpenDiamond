# AGENTS.md

## Project Overview
- **Project Name**: OpenDiamond
- **Abbreviation**: OpenD
- **Purpose**: WUPS plugin for Minecraft WiiU Edition (primarily aimed at extending Minecraft WiiU Edition functionality)

## Development Rules
- Do not commit `OpenDiamondConfig.h`
- When committing, add change details to `AGENTS-README.md` (no need to read, just add changes)
- The only supported build target is the WUPS plugin under `wups`.

## Debugging And Analysis
- WUPS runtime addresses in crash logs must be translated with the logged plugin text base, not by blindly subtracting `0x80000000`.
  - The plugin now logs `Start Section: textAddress[...]` from `wups/src/wups_main.cpp`.
  - Translate runtime address to ELF address as: `elf_addr = runtime_addr - logged_textAddress + 0x02000000`.
  - Then use `powerpc-eabi-addr2line -e wups/OpenDiamond.elf -f -C <elf_addr>`.
- Ghidra agent pipeline is available under `tools/ghidra_agent`.
  - Default Ghidra path: `C:\Users\katop\Documents\ghidra_10.1.4_PUBLIC`
  - Decompile example: `powershell -ExecutionPolicy Bypass -File tools\ghidra_agent\Invoke-GhidraAgent.ps1 -Mode Decompile -Address 0x031B2B54 -NoImport`
  - Do not run multiple Ghidra headless processes against the same project in parallel because the project lock will fail.

## Library System

### mcHeader Library
- **Overview**: Library for handling hardcoded functions of Minecraft WiiU Edition
- **Features**: Many functions similar to Minecraft Java Edition
- **Important Notes**: 
  - Many functions exist with unknown usage, arguments, and return values due to lack of analysis
  - Many functions in the project remain unused
  - For first-time use of functions/classes, existing usage locations or definitions must be checked, or user confirmation is required for usage methods
- **Definition Location**: `src/libs/mc`

### mstd Library
- **Overview**: Special library that mimics std library, exclusively for this environment, used in mcHeader-related code
- **Definition Location**: `src/libs/mc/internal/std`
- **Usage Policy**:
  - Basically avoid usage and should always convert to use std library
  - Especially mstd string-related functions are unstable, so always use `src/utils/strUtils.h` to convert to std strings
  - Do not handle wstring, always convert to std::string for handling
  - Avoid calling mcHeader helpers that create or traverse `mstd::wstring` in always-running hooks or render paths. Prefer stable IDs, pointers, or cached std::string values.

### mc_boost Library
- **Definition Location**: `src/libs/mc/internal/boost`
- **Implementation Content**: Only shared_ptr is implemented
- **Features**: 
  - mc_boost::shared_ptr is a special shared_ptr used in mcHeader
  - shared_ptr obtained from mcHeader is basically mc_boost::shared_ptr
  - When using shared_ptr outside of mcHeader, use std library's shared_ptr instead of boost

## Rendering System

### Used Libraries
1. **GHUI**: ImGui fork (with some custom features)
   - Definition Location: `src/opend/ui/ghui`
2. **OpenGL**: Built into Minecraft WiiU Edition
   - Managed by mcHeader, used by calling Minecraft WiiU Edition's internal functions
   - Definition Location: `src/libs/mc/rendering`

## Resource Management

### String Resources
- **Storage Location**: `res/Languages` folder
- **Language Files**:
  - English: `res/Languages/english.lng`
  - Japanese: `res/Languages/japanese.lng`
- **Usage Method**: Use MessageTable from `src/opend/ui/string/EOpenDMessageTable.h`
- **Important Notes**:
  - MessageTable and .lng file strings are not necessarily on the same line numbers (mostly misaligned)
  - When adding MessageTable, retrieve surrounding strings and verify if they match the MessageTable constant name
  - If uncertain, request user confirmation
- **String Retrieval Method**:
  ```cpp
  char *text = opend->getOpenDMsgTable()[OPEN_D_MESSAGE_OPEN_DIAMOND];
  ```
  - Use `OpenD::getOpenDMsgTable()` (returns OpenDMessageTable class)
  - OpenDMessageTable definition: `src/opend/ui/string/OpenDMessageTable.h`

### Image Resources
- **Storage Location**: `res/Icons` (interface images)
- **Definition Files**:
  - TextureId definition: `src/opend/ui/texture/EOpenDTextureId.h`
  - Path definition: `src/opend/ui/texture/EOpenDTexturePath.cpp`
- **Usage Method**:
  - Use `OpenD::getTextureList()` (returns OpenDTextureList class)
  - OpenDTextureList definition: `src/opend/ui/texture/OpenDTextureList.h`
- **Limitations**: Only usable with GHUI (cannot be used directly with OpenGL)

### Image Usage with OpenGL

#### File Loading
- Library: `src/opend/ui/minecraft/MCFileReader.h`
- Use `loadFileAsync` function (pass file path, success callback, error callback)
- Asynchronous loading possible without blocking main thread

#### Image Object Creation
- Pass binary data to `Image::create()` or `BufferedImage::Ctor()` for generation
- Image splitting: Use `getSubimage()` method to extract partial images

#### Rendering Process
1. Generate texture ID with `GlStateManager::genTexture()`
2. Create GPU texture with `Textures::loadTexture()`
3. Build vertex buffer with BufferBuilder:
   - Start rendering with `BufferBuilder::begin()`
   - Set vertex coordinates and texture coordinates with `BufferBuilder::vertexUV()`
   - Complete rendering with `BufferBuilder::end()`
4. Bind texture with `Textures::bind()`
5. In 3D space, set position, rotation, and scale with coordinate transformation functions

#### Resource Management
- Release image objects: `BufferedImage::Dtor`
- Delete GPU textures: `Textures::releaseTexture()`
- To prevent memory leaks, properly execute generation and release in pairs

## Hook System

### Related Files
- `src/opend/ui/minecraft/MCHookEvent.cpp`
- `src/opend/ui/minecraft/MCHookEvent.h`
- `src/opend/ui/minecraft/MCHookEventMacro.h`
- `src/opend/ui/MCHookEvents.hpp`

### Important Rules
- **Absolutely only modify `MCHookEvents.hpp`**
- Learn Hook methods by studying code in `MCHookEvents.hpp` and `MCHookEventMacro.h`
- Record learning content in `AGENTS.md`
- Always inherit `MCHookEvent` class when using Hooks
- Hook callbacks must defensively validate every pointer/shared_ptr argument before dereferencing. Some hooks are called during partially initialized or shutdown states.
- For `SoundEvent` comparisons in hooks, prefer comparing against known `SoundEvent*` instances such as `SoundEvent::getEntity_bobber_throw()` instead of converting `soundEvent->name` through `mstd::wstring`.

## Module System

### Module Definition
- **Storage Location**: Inside specific category folders in `src/opend/ui/minecraft/module`
- **Naming Convention**: `MC{Module Name}` format (e.g., `MCExample`)
- **Sample**: `src/opend/ui/minecraft/module/MCExample.h`

### Module Functions
- `IsEnable()`: Enable/disable flag for specific Module
- `IsActive()`: Enable/disable toggle flag for specific Module
- `ModuleConfigMenu()`: UI displayed in ConfigMenu, defines Config saving
- `SyncConfig()`: Config synchronization process (basically executed only once at startup)

### Player/Camera Modules
- `Minecraft::setCameraEntity()` only replaces `Minecraft::cameraEntity` (`Minecraft + 0xC0/0xC4`). When changing the local player's camera target, also update the local player state with `Player::SetCamera(...)`.
- Do not keep mcHeader `mc_boost::shared_ptr<Entity>` to world/player entities longer than necessary. Reacquire targets each tick/config draw and restore the camera to the local player when disabling.
- Do not rely on `Player::m_isAlive` for remote-player availability; network-synced players may not update it as expected. Check null, local-player identity, and level compatibility instead.
- Avoid `Player::getDisplayName()` in frequently refreshed UI for camera/player modules because it allocates/converts `mstd::wstring`. Use UID or another stable non-wstring identifier unless the user explicitly needs names.

### Module Registration Procedure
1. Add Include to `src/opend/ui/minecraft/MCModules.h`
2. Add constructor execution to `src/opend/ui/OpenDModules.hpp`
   - Two types exist: paid plan and free plan
   - When adding new ones, basically restrict to `OPEND_EDITION_DEV` only
