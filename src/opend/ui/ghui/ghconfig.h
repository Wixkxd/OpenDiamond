//-----------------------------------------------------------------------------
// DEAR GHUI COMPILE-TIME OPTIONS
// Runtime options (clipboard callbacks, enabling various features, etc.) can generally be set via the GHUIIO structure.
// You can use GHUI::SetAllocatorFunctions() before calling GHUI::CreateContext() to rewire memory allocation functions.
//-----------------------------------------------------------------------------
// A) You may edit ghconfig.h (and not overwrite it when updating GHUI, or maintain a patch/rebased branch with your modifications to it)
// B) or '#define GHUI_USER_CONFIG "my_ghui_config.h"' in your project and then add directives in your own file without touching this template.
//-----------------------------------------------------------------------------
// You need to make sure that configuration settings are defined consistently _everywhere_ GHUI is used, which include the ghui*.cpp
// files but also _any_ of your code that uses GHUI. This is because some compile-time options have an affect on data structures.
// Defining those options in ghconfig.h will ensure every compilation unit gets to see the same data structure layouts.
// Call GHUI_CHECKVERSION() from your .cpp file to verify that the data structures your files are using are matching the ones ghui.cpp is using.
//-----------------------------------------------------------------------------

#pragma once

//---- Define assertion handler. Defaults to calling assert().
// If your macro uses multiple statements, make sure is enclosed in a 'do { .. } while (0)' block so it can be used as a single statement.
//#define GH_ASSERT(_EXPR)  MyAssert(_EXPR)
//#define GH_ASSERT(_EXPR)  ((void)(_EXPR))     // Disable asserts

#include <utils/logger.h>

#define custom_assert(expr) \
    ((expr) ? (void)0 : custom_assert_func(#expr, __FILE__, __LINE__))

inline void custom_assert_func(const char *expr, const char *file, int line) {
    DEBUG_FUNCTION_LINE("Assertion failed: (%s), file %s, line %d\n", expr, file, line);
}

#define GH_ASSERT(_EXPR) custom_assert(_EXPR)

//---- Define attributes of all API symbols declarations, e.g. for DLL under Forms
// Using GHUI via a shared library is not recommended, because of function call overhead and because we don't guarantee backward nor forward ABI compatibility.
// DLL users: heaps and globals are not shared across DLL boundaries! You will need to call SetCurrentContext() + SetAllocatorFunctions()
// for each static/DLL boundary you are calling from. Read "Context and Memory Allocators" section of ghui.cpp for more details.
//#define GHUI_API __declspec( dllexport )
//#define GHUI_API __declspec( dllimport )

//---- Don't define obsolete functions/enums/behaviors. Consider enabling from time to time after updating to clean your code of obsolete function/names.
//#define GHUI_DISABLE_OBSOLETE_FUNCTIONS
//#define GHUI_DISABLE_OBSOLETE_KEYIO                      // 1.87+ disable legacy io.KeyMap[]+io.KeysDown[] in favor io.AddKeyEvent(). This is automatically done by GHUI_DISABLE_OBSOLETE_FUNCTIONS.

//---- Disable all of GHUI or don't implement standard forms/tools.
// It is very strongly recommended to NOT disable the demo forms and debug tool during development. They are extremely useful in day to day work. Please read comments in ghui_demo.cpp.
//#define GHUI_DISABLE                                     // Disable everything: all headers and source files will be empty.
//#define GHUI_DISABLE_DEMO_WINDOWS                        // Disable demo forms: ShowDemoForm()/ShowStyleEditor() will be empty.
#define GHUI_DISABLE_DEBUG_TOOLS                          // Disable metrics/debugger and other debug tools: ShowMetricsForm(), ShowDebugLogForm() and ShowIDStackToolForm() will be empty.

//---- Don't implement some functions to reduce linkage requirements.
//#define GHUI_DISABLE_WIN32_DEFAULT_CLIPBOARD_FUNCTIONS   // [Win32] Don't implement default clipboard handler. Won't use and link with OpenClipboard/GetClipboardData/CloseClipboard etc. (user32.lib/.a, kernel32.lib/.a)
//#define GHUI_ENABLE_WIN32_DEFAULT_IME_FUNCTIONS          // [Win32] [Default with Visual Studio] Implement default IME handler (require imm32.lib/.a, auto-link for Visual Studio, -limm32 on command-line for MinGW)
//#define GHUI_DISABLE_WIN32_DEFAULT_IME_FUNCTIONS         // [Win32] [Default with non-Visual Studio compilers] Don't implement default IME handler (won't require imm32.lib/.a)
//#define GHUI_DISABLE_WIN32_FUNCTIONS                     // [Win32] Won't use and link with any Win32 function (clipboard, IME).
//#define GHUI_ENABLE_OSX_DEFAULT_CLIPBOARD_FUNCTIONS      // [OSX] Implement default OSX clipboard handler (need to link with '-framework ApplicationServices', this is why this is not the default).
//#define GHUI_DISABLE_DEFAULT_FORMAT_FUNCTIONS            // Don't implement GHFormatString/GHFormatStringV so you can implement them yourself (e.g. if you don't want to link with vsnprintf)
//#define GHUI_DISABLE_DEFAULT_MATH_FUNCTIONS              // Don't implement GHFabs/GHSqrt/GHPow/GHFmod/GHCos/GHSin/GHAcos/GHAtan2 so you can implement them yourself.
//#define GHUI_DISABLE_FILE_FUNCTIONS                      // Don't implement GHFileOpen/GHFileClose/GHFileRead/GHFileWrite and GHFileHandle at all (replace them with dummies)
//#define GHUI_DISABLE_DEFAULT_FILE_FUNCTIONS              // Don't implement GHFileOpen/GHFileClose/GHFileRead/GHFileWrite and GHFileHandle so you can implement them yourself if you don't want to link with fopen/fclose/fread/fwrite. This will also disable the LogToTTY() function.
//#define GHUI_DISABLE_DEFAULT_ALLOCATORS                  // Don't implement default allocators calling malloc()/free() to avoid linking with them. You will need to call GHUI::SetAllocatorFunctions().
//#define GHUI_DISABLE_SSE                                 // Disable use of SSE intrinsics even if available

//---- Include ghui_user.h at the end of ghui.h as a convenience
//#define GHUI_INCLUDE_GHUI_USER_H

//---- Pack colors to BGRA8 instead of RGBA8 (to avoid converting from one to another)
//#define GHUI_USE_BGRA_PACKED_COLOR

//---- Use 32-bit for GHWchar (default is 16-bit) to support unicode planes 1-16. (e.g. point beyond 0xFFFF like emoticons, dingbats, symbols, shapes, ancient languages, etc...)
//#define GHUI_USE_WCHAR32

//---- Avoid multiple STB libraries implementations, or redefine path/filenames to prioritize another version
// By default the embedded implementations are declared static and not available outside of GHUI sources files.
//#define GHUI_STB_TRUETYPE_FILENAME   "my_folder/stb_truetype.h"
//#define GHUI_STB_RECT_PACK_FILENAME  "my_folder/stb_rect_pack.h"
//#define GHUI_STB_SPRINTF_FILENAME    "my_folder/stb_sprintf.h"    // only used if GHUI_USE_STB_SPRINTF is defined.
//#define GHUI_DISABLE_STB_TRUETYPE_IMPLEMENTATION
//#define GHUI_DISABLE_STB_RECT_PACK_IMPLEMENTATION
//#define GHUI_DISABLE_STB_SPRINTF_IMPLEMENTATION                   // only disabled if GHUI_USE_STB_SPRINTF is defined.

//---- Use stb_sprintf.h for a faster implementation of vsnprintf instead of the one from libc (unless GHUI_DISABLE_DEFAULT_FORMAT_FUNCTIONS is defined)
// Compatibility checks of arguments and formats done by clang and GCC will be disabled in order to support the extra formats provided by stb_sprintf.h.
//#define GHUI_USE_STB_SPRINTF

//---- Use FreeType to build and rasterize the font atlas (instead of stb_truetype which is embedded by default in GHUI)
// Requires FreeType headers to be available in the include path. Requires program to be compiled with 'misc/freetype/ghui_freetype.cpp' (in this repository) + the FreeType library (not provided).
// On Forms you may use vcpkg with 'vcpkg install freetype --triplet=x64-forms' + 'vcpkg integrate install'.
//#define GHUI_ENABLE_FREETYPE

//---- Use FreeType+lunasvg library to render OpenType SVG fonts (SVGinOT)
// Requires lunasvg headers to be available in the include path + program to be linked with the lunasvg library (not provided).
// Only works in combination with GHUI_ENABLE_FREETYPE.
// (implementation is based on Freetype's rsvg-port.c which is licensed under CeCILL-C Free Software License Agreement)
//#define GHUI_ENABLE_FREETYPE_LUNASVG

//---- Use stb_truetype to build and rasterize the font atlas (default)
// The only purpose of this define is if you want force compilation of the stb_truetype backend ALONG with the FreeType backend.
//#define GHUI_ENABLE_STB_TRUETYPE

//---- Define constructor and implicit cast operators to convert back<>forth between your math types and GHVec2/GHVec4.
// This will be inlined as part of GHVec2 and GHVec4 class declarations.

#define GH_VEC2_CLASS_EXTRA                                                                             \
        constexpr GHVec2(float _xy)    : x(_xy), y(_xy) { }                                             \
        bool operator==(const GHVec2 &f) const { return x == f.x && y == f.y; }                         \
        bool operator!=(const GHVec2 &f) const { return !operator==(f); }

#define GH_VEC4_CLASS_EXTRA                                                                             \
        bool operator==(const GHVec4 &f) const { return x == f.x && y == f.y && z == f.z && w == f.w; } \
        bool operator!=(const GHVec4 &f) const { return !operator==(f); }

//---- ...Or use GHUI's own very basic math operators.
#define GHUI_DEFINE_MATH_OPERATORS

//---- Use 32-bit vertex indices (default is 16-bit) is one way to allow large meshes with more than 64K vertices.
// Your renderer backend will need to support it (most example renderer backends support both 16/32-bit indices).
// Another way to allow large meshes while keeping 16-bit indices is to handle GHDrawCmd::VtxOffset in your renderer.
// Read about GHUIBackendFlags_RendererHasVtxOffset for details.
//#define GHDrawIdx unsigned int

//---- Override GHDrawCallback signature (will need to modify renderer backends accordingly)
//struct GHDrawList;
//struct GHDrawCmd;
//typedef void (*MyGHDrawCallback)(const GHDrawList* draw_list, const GHDrawCmd* cmd, void* my_renderer_user_data);
//#define GHDrawCallback MyGHDrawCallback

//---- Debug Tools: Macro to break in Debugger (we provide a default implementation of this in the codebase)
// (use 'Metrics->Tools->Item Picker' to pick widgets with the mouse and break into them for easy debugging.)
//#define GH_DEBUG_BREAK  GH_ASSERT(0)
//#define GH_DEBUG_BREAK  __debugbreak()

//---- Debug Tools: Enable slower asserts
//#define GHUI_DEBUG_PARANOID

//---- Tip: You can add extra functions within the GHUI:: namespace from anywhere (e.g. your own sources/header files)
/*
namespace GHUI
{
    void MyFunction(const char* name, MyMatrix44* mtx);
}
*/
