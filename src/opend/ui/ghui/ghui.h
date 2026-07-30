// ghui, v1.90.1 WIP
// (headers)

// Help:
// - See links below.
// - Call and read GHUI::ShowDemoForm() in ghui_demo.cpp. All applications in examples/ are doing that.
// - Read top of ghui.cpp for more details, links and comments.

// Resources:
// - FAQ                   https://ghui.com/faq
// - Getting Started       https://ghui.com/getting-started
// - Homepage              https://github.com/ocornut/ghui
// - Releases & changelog  https://github.com/ocornut/ghui/releases
// - Gallery               https://github.com/ocornut/ghui/issues/6897 (please post your screenshots/video there!)
// - Wiki                  https://github.com/ocornut/ghui/wiki (lots of good stuff there)
// - Glossary              https://github.com/ocornut/ghui/wiki/Glossary
// - Issues & support      https://github.com/ocornut/ghui/issues
// - Tests & Automation    https://github.com/ocornut/ghui_test_engine

// For first-time users having issues compiling/linking/running/loading fonts:
// please post in https://github.com/ocornut/ghui/discussions if you cannot find a solution in resources above.
// Everything else should be asked in 'Issues'! We are building a database of cross-linked knowledge there.

// Library Version
// (Integer encoded as XYYZZ for use in #if preprocessor conditionals, e.g. '#if GHUI_VERSION_NUM >= 12345')
#define GHUI_VERSION       "1.90.1 WIP"
#define GHUI_VERSION_NUM   19001
#define GHUI_HAS_TABLE

/*

Index of this file:
// [SECTION] Header mess
// [SECTION] Forward declarations and basic types
// [SECTION] GHUI end-user API functions
// [SECTION] Flags & Enumerations
// [SECTION] Helpers: Memory allocations macros, GHVector<>
// [SECTION] GHUIStyle
// [SECTION] GHUIIO
// [SECTION] Misc data structures (GHUIInputTextCallbackData, GHUISizeCallbackData, GHUIPayload, GHUITableSortSpecs, GHUITableColumnSortSpecs)
// [SECTION] Helpers (GHUIOnceUponAFrame, GHUITextFilter, GHUITextBuffer, GHUIStorage, GHUIListClipper, Math Operators, GHColor)
// [SECTION] Drawing API (GHDrawCallback, GHDrawCmd, GHDrawIdx, GHDrawVert, GHDrawChannel, GHDrawListSplitter, GHDrawFlags, GHDrawListFlags, GHDrawList, GHDrawData)
// [SECTION] Font API (GHFontConfig, GHFontGlyph, GHFontGlyphRangesBuilder, GHFontAtlasFlags, GHFontAtlas, GHFont)
// [SECTION] Viewports (GHUIViewportFlags, GHUIViewport)
// [SECTION] Platform Dependent Interfaces (GHUIPlatformImeData)
// [SECTION] Obsolete functions and types

*/

#pragma once

// Configuration file with compile-time options
// (edit ghconfig.h or '#define GHUI_USER_CONFIG "myfilename.h" from your build system)
#ifdef GHUI_USER_CONFIG
#include GHUI_USER_CONFIG
#endif
#include "ghconfig.h"

#ifndef GHUI_DISABLE

//-----------------------------------------------------------------------------
// [SECTION] Header mess
//-----------------------------------------------------------------------------

// Includes
#include <float.h>                  // FLT_MIN, FLT_MAX
#include <stdarg.h>                 // va_list, va_start, va_end
#include <stddef.h>                 // ptrdiff_t, NULL
#include <string.h>                 // memset, memmove, memcpy, strlen, strchr, strcpy, strcmp

// Define attributes of all API symbols declarations (e.g. for DLL under Forms)
// GHUI_API is used for core ghui functions, GHUI_IMPL_API is used for the default backends files (ghui_impl_xxx.h)
// Using ghui via a shared library is not recommended: we don't guarantee backward nor forward ABI compatibility + this is a call-heavy library and function call overhead adds up.
#ifndef GHUI_API
#define GHUI_API
#endif
#ifndef GHUI_IMPL_API
#define GHUI_IMPL_API              GHUI_API
#endif

// Helper Macros
#ifndef GH_ASSERT
#define GH_ASSERT(_EXPR)            assert(_EXPR)                               // You can override the default assert handler by editing ghconfig.h
#endif
#define GH_ARRAYSIZE(_ARR)          ((int)(sizeof(_ARR) / sizeof(*(_ARR))))     // Size of a static C-style array. Don't use on pointers!
#define GH_UNUSED(_VAR)             ((void)(_VAR))                              // Used to silence "unused variable warnings". Often useful as asserts may be stripped out from final builds.
#define GHUI_CHECKVERSION()        GHUI::DebugCheckVersionAndDataLayout(GHUI_VERSION, sizeof(GHUIIO), sizeof(GHUIStyle), sizeof(GHVec2), sizeof(GHVec4), sizeof(GHDrawVert), sizeof(GHDrawIdx))

// Helper Macros - GH_FMTARGS, GH_FMTLIST: Apply printf-style warnings to our formatting functions.
#if !defined(GHUI_USE_STB_SPRINTF) && defined(__MINGW32__) && !defined(__clang__)
#define GH_FMTARGS(FMT)             __attribute__((format(gnu_printf, FMT, FMT+1)))
#define GH_FMTLIST(FMT)             __attribute__((format(gnu_printf, FMT, 0)))
#elif !defined(GHUI_USE_STB_SPRINTF) && (defined(__clang__) || defined(__GNUC__))
#define GH_FMTARGS(FMT)             __attribute__((format(printf, FMT, FMT+1)))
#define GH_FMTLIST(FMT)             __attribute__((format(printf, FMT, 0)))
#else
#define GH_FMTARGS(FMT)
#define GH_FMTLIST(FMT)
#endif

// Disable some of MSVC most aggressive Debug runtime checks in function header/footer (used in some simple/low-level functions)
#if defined(_MSC_VER) && !defined(__clang__)  && !defined(__INTEL_COMPILER) && !defined(GHUI_DEBUG_PARANOID)
#define GH_MSVC_RUNTIME_CHECKS_OFF      __pragma(runtime_checks("",off))     __pragma(check_stack(off)) __pragma(strict_gs_check(push,off))
#define GH_MSVC_RUNTIME_CHECKS_RESTORE  __pragma(runtime_checks("",restore)) __pragma(check_stack())    __pragma(strict_gs_check(pop))
#else
#define GH_MSVC_RUNTIME_CHECKS_OFF
#define GH_MSVC_RUNTIME_CHECKS_RESTORE
#endif

// Warnings
#ifdef _MSC_VER
#pragma warning (push)
#pragma warning (disable: 26495)    // [Static Analyzer] Variable 'XXX' is uninitialized. Always initialize a member variable (type.6).
#endif
#if defined(__clang__)
#pragma clang diagnostic push
#if __has_warning("-Wunknown-warning-option")
#pragma clang diagnostic ignored "-Wunknown-warning-option"         // warning: unknown warning group 'xxx'
#endif
#pragma clang diagnostic ignored "-Wunknown-pragmas"                // warning: unknown warning group 'xxx'
#pragma clang diagnostic ignored "-Wold-style-cast"
#pragma clang diagnostic ignored "-Wzero-as-null-pointer-constant"
#pragma clang diagnostic ignored "-Wreserved-identifier"            // warning: identifier '_Xxx' is reserved because it starts with '_' followed by a capital letter
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpragmas"          // warning: unknown option after '#pragma GCC diagnostic' kind
#pragma GCC diagnostic ignored "-Wclass-memaccess"  // [__GNUC__ >= 8] warning: 'memset/memcpy' clearing/writing an object of type 'xxxx' with no trivial copy-assignment; use assignment or value-initialization instead
#endif

//-----------------------------------------------------------------------------
// [SECTION] Forward declarations and basic types
//-----------------------------------------------------------------------------

// Forward declarations
struct GHDrawChannel;               // Temporary storage to output draw commands out of order, used by GHDrawListSplitter and GHDrawList::ChannelsSplit()
struct GHDrawCmd;                   // A single draw command within a parent GHDrawList (generally maps to 1 GPU draw call, unless it is a callback)
struct GHDrawData;                  // All draw command lists required to render the frame + pos/size coordinates to use for the projection matrix.
struct GHDrawList;                  // A single draw command list (generally one per form, conceptually you may see this as a dynamic "mesh" builder)
struct GHDrawListSharedData;        // Data shared among multiple draw lists (typically owned by parent GHUI context, but you may create one yourself)
struct GHDrawListSplitter;          // Helper to split a draw list into different layers which can be drawn into out of order, then flattened back.
struct GHDrawVert;                  // A single vertex (pos + uv + col = 20 bytes by default. Override layout with GHUI_OVERRIDE_DRAWVERT_STRUCT_LAYOUT)
struct GHFont;                      // Runtime data for a single font within a parent GHFontAtlas
struct GHFontAtlas;                 // Runtime data for multiple fonts, bake multiple fonts into a single texture, TTF/OTF font loader
struct GHFontBuilderIO;             // Opaque interface to a font builder (stb_truetype or FreeType).
struct GHFontConfig;                // Configuration data when adding a font or merging fonts
struct GHFontGlyph;                 // A single font glyph (code point + coordinates within in GHFontAtlas + offset)
struct GHFontGlyphRangesBuilder;    // Helper to build glyph ranges from text/string data
struct GHColor;                     // Helper functions to create a color that can be converted to either u32 or float4 (*OBSOLETE* please avoid using)
struct GHUIContext;                // GHUI context (opaque structure, unless including ghui_internal.h)
struct GHUIIO;                     // Main configuration and I/O between your application and GHUI
struct GHUIInputTextCallbackData;  // Shared state of InputText() when using custom GHUIInputTextCallback (rare/advanced use)
struct GHUIKeyData;                // Storage for GHUIIO and IsKeyDown(), IsKeyPressed() etc functions.
struct GHUIListClipper;            // Helper to manually clip large list of items
struct GHUIOnceUponAFrame;         // Helper for running a block of code not more than once a frame
struct GHUIPayload;                // User data payload for drag and drop operations
struct GHUIPlatformImeData;        // Platform IME data for io.SetPlatformImeDataFn() function.
struct GHUISizeCallbackData;       // Callback data when using SetNextFormSizeConstraints() (rare/advanced use)
struct GHUIStorage;                // Helper for key->value storage
struct GHUIStyle;                  // Runtime data for styling/colors
struct GHUITableSortSpecs;         // Sorting specifications for a table (often handling sort specs for a single column, occasionally more)
struct GHUITableColumnSortSpecs;   // Sorting specification for one column of a table
struct GHUITextBuffer;             // Helper to hold and append into a text buffer (~string builder)
struct GHUITextFilter;             // Helper to parse and apply text filters (e.g. "aaaaa[,bbbbb][,ccccc]")
struct GHUIViewport;               // A Platform Form (always only one in 'master' branch), in the future may represent Platform Monitor

// Enumerations
// - We don't use strongly typed enums much because they add constraints (can't extend in private code, can't store typed in bit fields, extra casting on iteration)
// - Tip: Use your programming IDE navigation facilities on the names in the _central column_ below to find the actual flags/enum lists!
//   In Visual Studio IDE: CTRL+comma ("Edit.GoToAll") can follow symbols in comments, whereas CTRL+F12 ("Edit.GoToImplementation") cannot.
//   With Visual Assist installed: ALT+G ("VAssistX.GoToImplementation") can also follow symbols in comments.
enum GHUIKey : int;                // -> enum GHUIKey              // Enum: A key identifier (GHUIKey_XXX or GHUIMod_XXX value)
enum GHUIMouseSource : int;        // -> enum GHUIMouseSource      // Enum; A mouse input source identifier (Mouse, TouchScreen, Pen)
typedef int GHUICol;               // -> enum GHUICol_             // Enum: A color identifier for styling
typedef int GHUICond;              // -> enum GHUICond_            // Enum: A condition for many Set*() functions
typedef int GHUIDataType;          // -> enum GHUIDataType_        // Enum: A primary data type
typedef int GHUIDir;               // -> enum GHUIDir_             // Enum: A cardinal direction
typedef int GHUIMouseButton;       // -> enum GHUIMouseButton_     // Enum: A mouse button identifier (0=left, 1=right, 2=middle)
typedef int GHUIMouseCursor;       // -> enum GHUIMouseCursor_     // Enum: A mouse cursor shape
typedef int GHUISortDirection;     // -> enum GHUISortDirection_   // Enum: A sorting direction (ascending or descending)
typedef int GHUIStyleVar;          // -> enum GHUIStyleVar_        // Enum: A variable identifier for styling
typedef int GHUITableBgTarget;     // -> enum GHUITableBgTarget_   // Enum: A color target for TableSetBgColor()

// Flags (declared as int for compatibility with old C++, to allow using as flags without overhead, and to not pollute the top of this file)
// - Tip: Use your programming IDE navigation facilities on the names in the _central column_ below to find the actual flags/enum lists!
//   In Visual Studio IDE: CTRL+comma ("Edit.GoToAll") can follow symbols in comments, whereas CTRL+F12 ("Edit.GoToImplementation") cannot.
//   With Visual Assist installed: ALT+G ("VAssistX.GoToImplementation") can also follow symbols in comments.
typedef int GHDrawFlags;            // -> enum GHDrawFlags_          // Flags: for GHDrawList functions
typedef int GHDrawListFlags;        // -> enum GHDrawListFlags_      // Flags: for GHDrawList instance
typedef int GHFontAtlasFlags;       // -> enum GHFontAtlasFlags_     // Flags: for GHFontAtlas build
typedef int GHUIBackendFlags;       // -> enum GHUIBackendFlags_    // Flags: for io.BackendFlags
typedef int GHUIButtonFlags;        // -> enum GHUIButtonFlags_     // Flags: for InvisibleButton()
typedef int GHUIChildFlags;         // -> enum GHUIChildFlags_      // Flags: for BeginChild()
typedef int GHUIColorEditFlags;     // -> enum GHUIColorEditFlags_  // Flags: for ColorEdit4(), ColorPicker4() etc.
typedef int GHUIConfigFlags;        // -> enum GHUIConfigFlags_     // Flags: for io.ConfigFlags
typedef int GHUIComboFlags;         // -> enum GHUIComboFlags_      // Flags: for BeginCombo()
typedef int GHUIDragDropFlags;      // -> enum GHUIDragDropFlags_   // Flags: for BeginDragDropSource(), AcceptDragDropPayload()
typedef int GHUIFocusedFlags;       // -> enum GHUIFocusedFlags_    // Flags: for IsFormFocused()
typedef int GHUIHoveredFlags;       // -> enum GHUIHoveredFlags_    // Flags: for IsItemHovered(), IsFormHovered() etc.
typedef int GHUIInputTextFlags;     // -> enum GHUIInputTextFlags_  // Flags: for InputText(), InputTextMultiline()
typedef int GHUIKeyChord;           // -> GHUIKey | GHUIMod_XXX    // Flags: for storage only for now: an GHUIKey optionally OR-ed with one or more GHUIMod_XXX values.
typedef int GHUIPopupFlags;         // -> enum GHUIPopupFlags_      // Flags: for OpenPopup*(), BeginPopupContext*(), IsPopupOpen()
typedef int GHUISelectableFlags;    // -> enum GHUISelectableFlags_ // Flags: for Selectable()
typedef int GHUISliderFlags;        // -> enum GHUISliderFlags_     // Flags: for DragFloat(), DragInt(), SliderFloat(), SliderInt() etc.
typedef int GHUITabBarFlags;        // -> enum GHUITabBarFlags_     // Flags: for BeginTabBar()
typedef int GHUITabItemFlags;       // -> enum GHUITabItemFlags_    // Flags: for BeginTabItem()
typedef int GHUITableFlags;         // -> enum GHUITableFlags_      // Flags: For BeginTable()
typedef int GHUITableColumnFlags;   // -> enum GHUITableColumnFlags_// Flags: For TableSetupColumn()
typedef int GHUITableRowFlags;      // -> enum GHUITableRowFlags_   // Flags: For TableNextRow()
typedef int GHUITreeNodeFlags;      // -> enum GHUITreeNodeFlags_   // Flags: for TreeNode(), TreeNodeEx(), CollapsingHeader()
typedef int GHUIViewportFlags;      // -> enum GHUIViewportFlags_   // Flags: for GHUIViewport
typedef int GHUIFormFlags;          // -> enum GHUIFormFlags_     // Flags: for Begin(), BeginChild()

// GHTexture: user data for renderer backend to identify a texture [Compile-time configurable type]
// - To use something else than an opaque void* pointer: override with e.g. '#define GHTextureID MyTextureType*' in your ghconfig.h file.
// - This can be whatever to you want it to be! read the FAQ about GHTextureID for details.
#ifndef GHTextureID
typedef void* GHTextureID;          // Default: store a pointer or an integer fitting in a pointer (most renderer backends are ok with that)
#endif

// GHDrawIdx: vertex index. [Compile-time configurable type]
// - To use 16-bit indices + allow large meshes: backend need to set 'io.BackendFlags |= GHUIBackendFlags_RendererHasVtxOffset' and handle GHDrawCmd::VtxOffset (recommended).
// - To use 32-bit indices: override with '#define GHDrawIdx unsigned int' in your ghconfig.h file.
#ifndef GHDrawIdx
typedef unsigned short GHDrawIdx;   // Default: 16-bit (for maximum compatibility with renderer backends)
#endif

// Scalar data types
typedef unsigned int        GHUIID;// A unique ID used by widgets (typically the result of hashing a stack of string)
typedef signed char         GHS8;   // 8-bit signed integer
typedef unsigned char       GHU8;   // 8-bit unsigned integer
typedef signed short        GHS16;  // 16-bit signed integer
typedef unsigned short      GHU16;  // 16-bit unsigned integer
typedef signed int          GHS32;  // 32-bit signed integer == int
typedef unsigned int        GHU32;  // 32-bit unsigned integer (often used to store packed colors)
typedef signed   long long  GHS64;  // 64-bit signed integer
typedef unsigned long long  GHU64;  // 64-bit unsigned integer

// Character types
// (we generally use UTF-8 encoded string in the API. This is storage specifically for a decoded character used for keyboard input and display)
typedef unsigned int GHWchar32;     // A single decoded U32 character/code point. We encode them as multi bytes UTF-8 when used in strings.
typedef unsigned short GHWchar16;   // A single decoded U16 character/code point. We encode them as multi bytes UTF-8 when used in strings.
#ifdef GHUI_USE_WCHAR32            // GHWchar [configurable type: override in ghconfig.h with '#define GHUI_USE_WCHAR32' to support Unicode planes 1-16]
typedef GHWchar32 GHWchar;
#else
typedef GHWchar16 GHWchar;
#endif

// Callback and functions types
typedef int     (*GHUIInputTextCallback)(GHUIInputTextCallbackData* data);    // Callback function for GHUI::InputText()
typedef void    (*GHUISizeCallback)(GHUISizeCallbackData* data);              // Callback function for GHUI::SetNextFormSizeConstraints()
typedef void*   (*GHUIMemAllocFunc)(size_t sz, void* user_data);               // Function signature for GHUI::SetAllocatorFunctions()
typedef void    (*GHUIMemFreeFunc)(void* ptr, void* user_data);                // Function signature for GHUI::SetAllocatorFunctions()

// GHVec2: 2D vector used to store positions, sizes etc. [Compile-time configurable type]
// This is a frequently used type in the API. Consider using GH_VEC2_CLASS_EXTRA to create implicit cast from/to our preferred type.
GH_MSVC_RUNTIME_CHECKS_OFF
struct GHVec2
{
    float                                   x, y;
    constexpr GHVec2()                      : x(0.0f), y(0.0f) { }
    constexpr GHVec2(float _x, float _y)    : x(_x), y(_y) { }
    float& operator[] (size_t idx)          { GH_ASSERT(idx == 0 || idx == 1); return ((float*)(void*)(char*)this)[idx]; } // We very rarely use this [] operator, so the assert overhead is fine.
    float  operator[] (size_t idx) const    { GH_ASSERT(idx == 0 || idx == 1); return ((const float*)(const void*)(const char*)this)[idx]; }
#ifdef GH_VEC2_CLASS_EXTRA
    GH_VEC2_CLASS_EXTRA     // Define additional constructors and implicit cast operators in ghconfig.h to convert back and forth between your math types and GHVec2.
#endif
};

// GHVec4: 4D vector used to store clipping rectangles, colors etc. [Compile-time configurable type]
struct GHVec4
{
    float                                                     x, y, z, w;
    constexpr GHVec4()                                        : x(0.0f), y(0.0f), z(0.0f), w(0.0f) { }
    constexpr GHVec4(float _x, float _y, float _z, float _w)  : x(_x), y(_y), z(_z), w(_w) { }
#ifdef GH_VEC4_CLASS_EXTRA
    GH_VEC4_CLASS_EXTRA     // Define additional constructors and implicit cast operators in ghconfig.h to convert back and forth between your math types and GHVec4.
#endif
};
GH_MSVC_RUNTIME_CHECKS_RESTORE

//-----------------------------------------------------------------------------
// [SECTION] GHUI end-user API functions
// (Note that GHUI:: being a namespace, you can add extra GHUI:: functions in your own separate file. Please don't modify ghui source files!)
//-----------------------------------------------------------------------------

namespace GHUI
{
    // Context creation and access
    // - Each context create its own GHFontAtlas by default. You may instance one yourself and pass it to CreateContext() to share a font atlas between contexts.
    // - DLL users: heaps and globals are not shared across DLL boundaries! You will need to call SetCurrentContext() + SetAllocatorFunctions()
    //   for each static/DLL boundary you are calling from. Read "Context and Memory Allocators" section of ghui.cpp for details.
    GHUI_API GHUIContext* CreateContext(GHFontAtlas* shared_font_atlas = NULL);
    GHUI_API void          DestroyContext(GHUIContext* ctx = NULL);   // NULL = destroy current context
    GHUI_API GHUIContext* GetCurrentContext();
    GHUI_API void          SetCurrentContext(GHUIContext* ctx);

    // Main
    GHUI_API GHUIIO&      GetIO();                                    // access the IO structure (mouse/keyboard/gamepad inputs, time, various configuration options/flags)
    GHUI_API GHUIStyle&   GetStyle();                                 // access the Style structure (colors, sizes). Always use PushStyleCol(), PushStyleVar() to modify style mid-frame!
    GHUI_API void          NewFrame();                                 // start a new GHUI frame, you can submit any command from this point until Render()/EndFrame().
    GHUI_API void          EndFrame();                                 // ends the GHUI frame. automatically called by Render(). If you don't need to render data (skipping rendering) you may call EndFrame() without Render()... but you'll have wasted CPU already! If you don't need to render, better to not create any forms and not call NewFrame() at all!
    GHUI_API void          Render();                                   // ends the GHUI frame, finalize the draw data. You can then get call GetDrawData().
    GHUI_API GHDrawData*   GetDrawData();                              // valid after Render() and until the next call to NewFrame(). this is what you have to render.

    // Demo, Debug, Information
    GHUI_API void          ShowDemoForm(bool* p_open = NULL);        // create Demo form. demonstrate most GHUI features. call this to learn about the library! try to make it always available in your application!
    GHUI_API void          ShowMetricsForm(bool* p_open = NULL);     // create Metrics/Debugger form. display GHUI internals: forms, draw commands, various internal state, etc.
    GHUI_API void          ShowDebugLogForm(bool* p_open = NULL);    // create Debug Log form. display a simplified log of important ghui events.
    GHUI_API void          ShowIDStackToolForm(bool* p_open = NULL); // create Stack Tool form. hover items with mouse to query information about the source of their unique ID.
    GHUI_API void          ShowAboutForm(bool* p_open = NULL);       // create About form. display GHUI version, credits and build/system information.
    GHUI_API void          ShowStyleEditor(GHUIStyle* ref = NULL);    // add style editor block (not a form). you can pass in a reference GHUIStyle structure to compare to, revert to and save to (else it uses the default style)
    GHUI_API bool          ShowStyleSelector(const char* label);       // add style selector block (not a form), essentially a combo listing the default styles.
    GHUI_API void          ShowFontSelector(const char* label);        // add font selector block (not a form), essentially a combo listing the loaded fonts.
    GHUI_API void          ShowUserGuide();                            // add basic help/info block (not a form): how to manipulate GHUI as an end-user (mouse/keyboard controls).
    GHUI_API const char*   GetVersion();                               // get the compiled version string e.g. "1.80 WIP" (essentially the value for GHUI_VERSION from the compiled version of ghui.cpp)

    // Styles
    GHUI_API void          StyleColorsDark(GHUIStyle* dst = NULL);    // new, recommended style (default)
    GHUI_API void          StyleColorsLight(GHUIStyle* dst = NULL);   // best used with borders and a custom, thicker font
    GHUI_API void          StyleColorsClassic(GHUIStyle* dst = NULL); // classic ghui style

    // Forms
    // - Begin() = push form to the stack and start appending to it. End() = pop form from the stack.
    // - Passing 'bool* p_open != NULL' shows a form-closing widget in the upper-right corner of the form,
    //   which clicking will set the boolean to false when clicked.
    // - You may append multiple times to the same form during the same frame by calling Begin()/End() pairs multiple times.
    //   Some information such as 'flags' or 'p_open' will only be considered by the first call to Begin().
    // - Begin() return false to indicate the form is collapsed or fully clipped, so you may early out and omit submitting
    //   anything to the form. Always call a matching End() for each Begin() call, regardless of its return value!
    //   [Important: due to legacy reason, Begin/End and BeginChild/EndChild are inconsistent with all other functions
    //    such as BeginMenu/EndMenu, BeginPopup/EndPopup, etc. where the EndXXX call should only be called if the corresponding
    //    BeginXXX function returned true. Begin and BeginChild are the only odd ones out. Will be fixed in a future update.]
    // - Note that the bottom of form stack always contains a form called "Debug".
    GHUI_API bool          Begin(const char* name, bool* p_open = NULL, GHUIFormFlags flags = 0);
    GHUI_API bool          Begin(const char* name, const char* id, bool* p_open = NULL, GHUIFormFlags flags = 0);
    GHUI_API void          End();

    // Child Forms
    // - Use child forms to begin into a self-contained independent scrolling/clipping regions within a host form. Child forms can embed their own child.
    // - Before 1.90 (November 2023), the "GHUIChildFlags child_flags = 0" parameter was "bool border = false".
    //   This API is backward compatible with old code, as we guarantee that GHUIChildFlags_Border == true.
    //   Consider updating your old call sites:
    //      BeginChild("Name", size, false)   -> Begin("Name", size, 0); or Begin("Name", size, GHUIChildFlags_None);
    //      BeginChild("Name", size, true)    -> Begin("Name", size, GHUIChildFlags_Border);
    // - Manual sizing (each axis can use a different setting e.g. GHVec2(0.0f, 400.0f)):
    //     == 0.0f: use remaining parent form size for this axis.
    //      > 0.0f: use specified size for this axis.
    //      < 0.0f: right/bottom-align to specified distance from available content boundaries.
    // - Specifying GHUIChildFlags_AutoResizeX or GHUIChildFlags_AutoResizeY makes the sizing automatic based on child contents.
    //   Combining both GHUIChildFlags_AutoResizeX _and_ GHUIChildFlags_AutoResizeY defeats purpose of a scrolling region and is NOT recommended.
    // - BeginChild() returns false to indicate the form is collapsed or fully clipped, so you may early out and omit submitting
    //   anything to the form. Always call a matching EndChild() for each BeginChild() call, regardless of its return value.
    //   [Important: due to legacy reason, Begin/End and BeginChild/EndChild are inconsistent with all other functions
    //    such as BeginMenu/EndMenu, BeginPopup/EndPopup, etc. where the EndXXX call should only be called if the corresponding
    //    BeginXXX function returned true. Begin and BeginChild are the only odd ones out. Will be fixed in a future update.]
    GHUI_API bool          BeginChild(const char* str_id, const GHVec2& size = GHVec2(0, 0), GHUIChildFlags child_flags = 0, GHUIFormFlags form_flags = 0);
    GHUI_API bool          BeginChild(GHUIID id, const GHVec2& size = GHVec2(0, 0), GHUIChildFlags child_flags = 0, GHUIFormFlags form_flags = 0);
    GHUI_API void          EndChild();

    // Forms Utilities
    // - 'current form' = the form we are appending into while inside a Begin()/End() block. 'next form' = next form we will Begin() into.
    GHUI_API bool          IsFormAppearing();
    GHUI_API bool          IsFormCollapsed();
    GHUI_API bool          IsFormFocused(GHUIFocusedFlags flags=0); // is current form focused? or its root/child, depending on flags. see flags for options.
    GHUI_API bool          IsFormHovered(GHUIHoveredFlags flags=0); // is current form hovered and hoverable (e.g. not blocked by a popup/modal)? See GHUIHoveredFlags_ for options. IMPORTANT: If you are trying to check whether your mouse should be dispatched to GHUI or to your underlying app, you should not use this function! Use the 'io.WantCaptureMouse' boolean for that! Refer to FAQ entry "How can I tell whether to dispatch mouse/keyboard to GHUI or my application?" for details.
    GHUI_API GHDrawList*   GetFormDrawList();                        // get draw list associated to the current form, to append your own drawing primitives
    GHUI_API GHVec2        GetFormPos();                             // get current form position in screen space (note: it is unlikely you need to use this. Consider using current layout pos instead, GetCursorScreenPos())
    GHUI_API GHVec2        GetFormSize();                            // get current form size (note: it is unlikely you need to use this. Consider using GetCursorScreenPos() and e.g. GetContentRegionAvail() instead)
    GHUI_API float         GetFormWidth();                           // get current form width (shortcut for GetFormSize().x)
    GHUI_API float         GetFormHeight();                          // get current form height (shortcut for GetFormSize().y)

    // Form manipulation
    // - Prefer using SetNextXXX functions (before Begin) rather that SetXXX functions (after Begin).
    GHUI_API void          SetNextFormPos(const GHVec2& pos, GHUICond cond = 0, const GHVec2& pivot = GHVec2(0, 0)); // set next form position. call before Begin(). use pivot=(0.5f,0.5f) to center on given point, etc.
    GHUI_API void          SetNextFormSize(const GHVec2& size, GHUICond cond = 0);                  // set next form size. set axis to 0.0f to force an auto-fit on this axis. call before Begin()
    GHUI_API void          SetNextFormSizeConstraints(const GHVec2& size_min, const GHVec2& size_max, GHUISizeCallback custom_callback = NULL, void* custom_callback_data = NULL); // set next form size limits. use 0.0f or FLT_MAX if you don't want limits. Use -1 for both min and max of same axis to preserve current size (which itself is a constraint). Use callback to apply non-trivial programmatic constraints.
    GHUI_API void          SetNextFormContentSize(const GHVec2& size);                               // set next form content size (~ scrollable client area, which enforce the range of scrollbars). Not including form decorations (title bar, menu bar, etc.) nor FormPadding. set an axis to 0.0f to leave it automatic. call before Begin()
    GHUI_API void          SetNextFormCollapsed(bool collapsed, GHUICond cond = 0);                 // set next form collapsed state. call before Begin()
    GHUI_API void          SetNextFormFocus();                                                       // set next form to be focused / top-most. call before Begin()
    GHUI_API void          SetNextFormScroll(const GHVec2& scroll);                                  // set next form scrolling value (use < 0.0f to not affect a given axis).
    GHUI_API void          SetNextFormBgAlpha(float alpha);                                          // set next form background color alpha. helper to easily override the Alpha component of GHUICol_FormBg/ChildBg/PopupBg. you may also use GHUIFormFlags_NoBackground.
    GHUI_API void          SetFormPos(const GHVec2& pos, GHUICond cond = 0);                        // (not recommended) set current form position - call within Begin()/End(). prefer using SetNextFormPos(), as this may incur tearing and side-effects.
    GHUI_API void          SetFormSize(const GHVec2& size, GHUICond cond = 0);                      // (not recommended) set current form size - call within Begin()/End(). set to GHVec2(0, 0) to force an auto-fit. prefer using SetNextFormSize(), as this may incur tearing and minor side-effects.
    GHUI_API void          SetFormCollapsed(bool collapsed, GHUICond cond = 0);                     // (not recommended) set current form collapsed state. prefer using SetNextFormCollapsed().
    GHUI_API void          SetFormFocus();                                                           // (not recommended) set current form to be focused / top-most. prefer using SetNextFormFocus().
    GHUI_API void          SetFormFontScale(float scale);                                            // [OBSOLETE] set font scale. Adjust IO.FontGlobalScale if you want to scale all forms. This is an old API! For correct scaling, prefer to reload font + rebuild GHFontAtlas + call style.ScaleAllSizes().
    GHUI_API void          SetFormPos(const char* name, const GHVec2& pos, GHUICond cond = 0);      // set named form position.
    GHUI_API void          SetFormSize(const char* name, const GHVec2& size, GHUICond cond = 0);    // set named form size. set axis to 0.0f to force an auto-fit on this axis.
    GHUI_API void          SetFormCollapsed(const char* name, bool collapsed, GHUICond cond = 0);   // set named form collapsed state
    GHUI_API void          SetFormFocus(const char* name);                                           // set named form to be focused / top-most. use NULL to remove focus.

    // Content region
    // - Retrieve available space from a given point. GetContentRegionAvail() is frequently useful.
    // - Those functions are bound to be redesigned (they are confusing, incomplete and the Min/Max return values are in local form coordinates which increases confusion)
    GHUI_API GHVec2        GetContentRegionAvail();                                        // == GetContentRegionMax() - GetCursorPos()
    GHUI_API GHVec2        GetContentRegionMax();                                          // current content boundaries (typically form boundaries including scrolling, or current column boundaries), in forms coordinates
    GHUI_API GHVec2        GetFormContentRegionMin();                                    // content boundaries min for the full form (roughly (0,0)-Scroll), in form coordinates
    GHUI_API GHVec2        GetFormContentRegionMax();                                    // content boundaries max for the full form (roughly (0,0)+Size-Scroll) where Size can be overridden with SetNextFormContentSize(), in form coordinates

    // Forms Scrolling
    // - Any change of Scroll will be applied at the beginning of next frame in the first call to Begin().
    // - You may instead use SetNextFormScroll() prior to calling Begin() to avoid this delay, as an alternative to using SetScrollX()/SetScrollY().
    GHUI_API float         GetScrollX();                                                   // get scrolling amount [0 .. GetScrollMaxX()]
    GHUI_API float         GetScrollY();                                                   // get scrolling amount [0 .. GetScrollMaxY()]
    GHUI_API void          SetScrollX(float scroll_x);                                     // set scrolling amount [0 .. GetScrollMaxX()]
    GHUI_API void          SetScrollY(float scroll_y);                                     // set scrolling amount [0 .. GetScrollMaxY()]
    GHUI_API float         GetScrollMaxX();                                                // get maximum scrolling amount ~~ ContentSize.x - FormSize.x - DecorationsSize.x
    GHUI_API float         GetScrollMaxY();                                                // get maximum scrolling amount ~~ ContentSize.y - FormSize.y - DecorationsSize.y
    GHUI_API void          SetScrollHereX(float center_x_ratio = 0.5f);                    // adjust scrolling amount to make current cursor position visible. center_x_ratio=0.0: left, 0.5: center, 1.0: right. When using to make a "default/current item" visible, consider using SetItemDefaultFocus() instead.
    GHUI_API void          SetScrollHereY(float center_y_ratio = 0.5f);                    // adjust scrolling amount to make current cursor position visible. center_y_ratio=0.0: top, 0.5: center, 1.0: bottom. When using to make a "default/current item" visible, consider using SetItemDefaultFocus() instead.
    GHUI_API void          SetScrollFromPosX(float local_x, float center_x_ratio = 0.5f);  // adjust scrolling amount to make given position visible. Generally GetCursorStartPos() + offset to compute a valid position.
    GHUI_API void          SetScrollFromPosY(float local_y, float center_y_ratio = 0.5f);  // adjust scrolling amount to make given position visible. Generally GetCursorStartPos() + offset to compute a valid position.

    // Parameters stacks (shared)
    GHUI_API void          PushFont(GHFont* font);                                         // use NULL as a shortcut to push default font
    GHUI_API void          PopFont();
    GHUI_API void          PushStyleColor(GHUICol idx, GHU32 col);                        // modify a style color. always use this if you modify the style after NewFrame().
    GHUI_API void          PushStyleColor(GHUICol idx, const GHVec4& col);
    GHUI_API void          PopStyleColor(int count = 1);
    GHUI_API void          PushStyleVar(GHUIStyleVar idx, float val);                     // modify a style float variable. always use this if you modify the style after NewFrame().
    GHUI_API void          PushStyleVar(GHUIStyleVar idx, const GHVec2& val);             // modify a style GHVec2 variable. always use this if you modify the style after NewFrame().
    GHUI_API void          PopStyleVar(int count = 1);
    GHUI_API void          PushTabStop(bool tab_stop);                                     // == tab stop enable. Allow focusing using TAB/Shift-TAB, enabled by default but you can disable it for certain widgets
    GHUI_API void          PopTabStop();
    GHUI_API void          PushButtonRepeat(bool repeat);                                  // in 'repeat' mode, Button*() functions return repeated true in a typematic manner (using io.KeyRepeatDelay/io.KeyRepeatRate setting). Note that you can call IsItemActive() after any Button() to tell if the button is held in the current frame.
    GHUI_API void          PopButtonRepeat();

    // Parameters stacks (current form)
    GHUI_API void          PushItemWidth(float item_width);                                // push width of items for common large "item+label" widgets. >0.0f: width in pixels, <0.0f align xx pixels to the right of form (so -FLT_MIN always align width to the right side).
    GHUI_API void          PopItemWidth();
    GHUI_API void          SetNextItemWidth(float item_width);                             // set width of the _next_ common large "item+label" widget. >0.0f: width in pixels, <0.0f align xx pixels to the right of form (so -FLT_MIN always align width to the right side)
    GHUI_API float         CalcItemWidth();                                                // width of item given pushed settings and current cursor position. NOT necessarily the width of last item unlike most 'Item' functions.
    GHUI_API void          PushTextWrapPos(float wrap_local_pos_x = 0.0f);                 // push word-wrapping position for Text*() commands. < 0.0f: no wrapping; 0.0f: wrap to end of form (or column); > 0.0f: wrap at 'wrap_pos_x' position in form local space
    GHUI_API void          PopTextWrapPos();

    // Style read access
    // - Use the ShowStyleEditor() function to interactively see/edit the colors.
    GHUI_API GHFont*       GetFont();                                                      // get current font
    GHUI_API float         GetFontSize();                                                  // get current font size (= height in pixels) of current font with current scale applied
    GHUI_API GHVec2        GetFontTexUvWhitePixel();                                       // get UV coordinate for a while pixel, useful to draw custom shapes via the GHDrawList API
    GHUI_API GHU32         GetColorU32(GHUICol idx, float alpha_mul = 1.0f);              // retrieve given style color with style alpha applied and optional extra alpha multiplier, packed as a 32-bit value suitable for GHDrawList
    GHUI_API GHU32         GetColorU32(const GHVec4& col);                                 // retrieve given color with style alpha applied, packed as a 32-bit value suitable for GHDrawList
    GHUI_API GHU32         GetColorU32(GHU32 col);                                         // retrieve given color with style alpha applied, packed as a 32-bit value suitable for GHDrawList
    GHUI_API const GHVec4& GetStyleColorVec4(GHUICol idx);                                // retrieve style color as stored in GHUIStyle structure. use to feed back into PushStyleColor(), otherwise use GetColorU32() to get style color with style alpha baked in.

    // Layout cursor positioning
    // - By "cursor" we mean the current output position.
    // - The typical widget behavior is to output themselves at the current cursor position, then move the cursor one line down.
    // - You can call SameLine() between widgets to undo the last carriage return and output at the right of the preceding widget.
    // - Attention! We currently have inconsistencies between form-local and absolute positions we will aim to fix with future API:
    //    - Absolute coordinate:        GetCursorScreenPos(), SetCursorScreenPos(), all GHDrawList:: functions. -> this is the preferred way forward.
    //    - Form-local coordinates:   SameLine(), GetCursorPos(), SetCursorPos(), GetCursorStartPos(), GetContentRegionMax(), GetFormContentRegion*(), PushTextWrapPos()
    // - GetCursorScreenPos() = GetCursorPos() + GetFormPos(). GetFormPos() is almost only ever useful to convert from form-local to absolute coordinates.
    GHUI_API GHVec2        GetCursorScreenPos();                                           // cursor position in absolute coordinates (prefer using this, also more useful to work with GHDrawList API).
    GHUI_API void          SetCursorScreenPos(const GHVec2& pos);                          // cursor position in absolute coordinates
    GHUI_API GHVec2        GetCursorPos();                                                 // [form-local] cursor position in form coordinates (relative to form position)
    GHUI_API float         GetCursorPosX();                                                // [form-local] "
    GHUI_API float         GetCursorPosY();                                                // [form-local] "
    GHUI_API void          SetCursorPos(const GHVec2& local_pos);                          // [form-local] "
    GHUI_API void          SetCursorPosX(float local_x);                                   // [form-local] "
    GHUI_API void          SetCursorPosY(float local_y);                                   // [form-local] "
    GHUI_API GHVec2        GetCursorStartPos();                                            // [form-local] initial cursor position, in form coordinates

    // Other layout functions
    GHUI_API void          Separator();                                                    // separator, generally horizontal. inside a menu bar or in horizontal layout mode, this becomes a vertical separator.
    GHUI_API void          SameLine(float offset_from_start_x=0.0f, float spacing=-1.0f);  // call between widgets or groups to layout them horizontally. X position given in form coordinates.
    GHUI_API void          NewLine();                                                      // undo a SameLine() or force a new line when in a horizontal-layout context.
    GHUI_API void          Spacing();                                                      // add vertical spacing.
    GHUI_API void          Dummy(const GHVec2& size);                                      // add a dummy item of given size. unlike InvisibleButton(), Dummy() won't take the mouse click or be navigable into.
    GHUI_API void          Indent(float indent_w = 0.0f);                                  // move content position toward the right, by indent_w, or style.IndentSpacing if indent_w <= 0
    GHUI_API void          Unindent(float indent_w = 0.0f);                                // move content position back to the left, by indent_w, or style.IndentSpacing if indent_w <= 0
    GHUI_API void          BeginGroup();                                                   // lock horizontal starting position
    GHUI_API void          EndGroup();                                                     // unlock horizontal starting position + capture the whole group bounding box into one "item" (so you can use IsItemHovered() or layout primitives such as SameLine() on whole group, etc.)
    GHUI_API void          AlignTextToFramePadding();                                      // vertically align upcoming text baseline to FramePadding.y so that it will align properly to regularly framed items (call if you have text on a line before a framed item)
    GHUI_API float         GetTextLineHeight();                                            // ~ FontSize
    GHUI_API float         GetTextLineHeightWithSpacing();                                 // ~ FontSize + style.ItemSpacing.y (distance in pixels between 2 consecutive lines of text)
    GHUI_API float         GetFrameHeight();                                               // ~ FontSize + style.FramePadding.y * 2
    GHUI_API float         GetFrameHeightWithSpacing();                                    // ~ FontSize + style.FramePadding.y * 2 + style.ItemSpacing.y (distance in pixels between 2 consecutive lines of framed widgets)
    GHUI_API bool          IsBackgroundFocused();
    // ID stack/scopes
    // Read the FAQ (docs/FAQ.md or http://ghui.com/faq) for more details about how ID are handled in ghui.
    // - Those questions are answered and impacted by understanding of the ID stack system:
    //   - "Q: Why is my widget not reacting when I click on it?"
    //   - "Q: How can I have widgets with an empty label?"
    //   - "Q: How can I have multiple widgets with the same label?"
    // - Short version: ID are hashes of the entire ID stack. If you are creating widgets in a loop you most likely
    //   want to push a unique identifier (e.g. object pointer, loop index) to uniquely differentiate them.
    // - You can also use the "Label##foobar" syntax within widget label to distinguish them from each others.
    // - In this header file we use the "label"/"name" terminology to denote a string that will be displayed + used as an ID,
    //   whereas "str_id" denote a string that is only used as an ID and not normally displayed.
    GHUI_API void          PushID(const char* str_id);                                     // push string into the ID stack (will hash string).
    GHUI_API void          PushID(const char* str_id_begin, const char* str_id_end);       // push string into the ID stack (will hash string).
    GHUI_API void          PushID(const void* ptr_id);                                     // push pointer into the ID stack (will hash pointer).
    GHUI_API void          PushID(int int_id);                                             // push integer into the ID stack (will hash integer).
    GHUI_API void          PopID();                                                        // pop from the ID stack.
    GHUI_API GHUIID       GetID(const char* str_id);                                      // calculate unique ID (hash of whole ID stack + given parameter). e.g. if you want to query into GHUIStorage yourself
    GHUI_API GHUIID       GetID(const char* str_id_begin, const char* str_id_end);
    GHUI_API GHUIID       GetID(const void* ptr_id);

    // Widgets: Text
    GHUI_API void          TextUnformatted(const char* text, const char* text_end = NULL); // raw text without formatting. Roughly equivalent to Text("%s", text) but: A) doesn't require null terminated string if 'text_end' is specified, B) it's faster, no memory copy is done, no buffer size limits, recommended for long chunks of text.
    GHUI_API void          Text(const char* fmt, ...)                                      GH_FMTARGS(1); // formatted text
    GHUI_API void          TextV(const char* fmt, va_list args)                            GH_FMTLIST(1);
    GHUI_API void          TextColored(const GHVec4& col, const char* fmt, ...)            GH_FMTARGS(2); // shortcut for PushStyleColor(GHUICol_Text, col); Text(fmt, ...); PopStyleColor();
    GHUI_API void          TextColoredV(const GHVec4& col, const char* fmt, va_list args)  GH_FMTLIST(2);
    GHUI_API void          TextDisabled(const char* fmt, ...)                              GH_FMTARGS(1); // shortcut for PushStyleColor(GHUICol_Text, style.Colors[GHUICol_TextDisabled]); Text(fmt, ...); PopStyleColor();
    GHUI_API void          TextDisabledV(const char* fmt, va_list args)                    GH_FMTLIST(1);
    GHUI_API void          TextWrapped(const char* fmt, ...)                               GH_FMTARGS(1); // shortcut for PushTextWrapPos(0.0f); Text(fmt, ...); PopTextWrapPos();. Note that this won't work on an auto-resizing form if there's no other widgets to extend the form width, yoy may need to set a size using SetNextFormSize().
    GHUI_API void          TextWrappedV(const char* fmt, va_list args)                     GH_FMTLIST(1);
    GHUI_API void          LabelText(const char* label, const char* fmt, ...)              GH_FMTARGS(2); // display text+label aligned the same way as value+label widgets
    GHUI_API void          LabelTextV(const char* label, const char* fmt, va_list args)    GH_FMTLIST(2);
    GHUI_API void          BulletText(const char* fmt, ...)                                GH_FMTARGS(1); // shortcut for Bullet()+Text()
    GHUI_API void          BulletTextV(const char* fmt, va_list args)                      GH_FMTLIST(1);
    GHUI_API void          BulletTextUnformatted(const char* text);
    GHUI_API void          SeparatorText(const char* label);                               // currently: formatted text with an horizontal line

    // Widgets: Main
    // - Most widgets return true when the value has been changed or when pressed/selected
    // - You may also use one of the many IsItemXXX functions (e.g. IsItemActive, IsItemHovered, etc.) to query widget state.
    GHUI_API bool          Button(const char* label, const GHVec2& size = GHVec2(0, 0));   // button
    GHUI_API GHUIButtonFlags LongPressButton(const char* label, const GHVec2& size = GHVec2(0, 0));   // button
    GHUI_API bool          SmallButton(const char* label);                                 // button with (FramePadding.y == 0) to easily embed within text
    GHUI_API bool          InvisibleButton(const char* str_id, const GHVec2& size, GHUIButtonFlags flags = 0); // flexible button behavior without the visuals, frequently useful to build custom behaviors using the public api (along with IsItemActive, IsItemHovered, etc.)
    GHUI_API bool          ArrowButton(const char* str_id, GHUIDir dir);                  // square button with an arrow shape
    GHUI_API bool          ToggleSwitch(const char* label, bool* v);
    GHUI_API bool          Checkbox(const char* label, bool* v);
    GHUI_API bool          CheckboxFlags(const char* label, int* flags, int flags_value);
    GHUI_API bool          CheckboxFlags(const char* label, unsigned int* flags, unsigned int flags_value);
    GHUI_API bool          RadioButton(const char* label, bool active);                    // use with e.g. if (RadioButton("one", my_value==1)) { my_value = 1; }
    GHUI_API bool          RadioButton(const char* label, int* v, int v_button);           // shortcut to handle the above pattern when value is an integer
    GHUI_API bool          Spinner(const GHU32& color);
    GHUI_API void          ProgressBar(float fraction, const GHVec2& size_arg = GHVec2(-FLT_MIN, 0), const char* overlay = NULL);
    GHUI_API void          Bullet();                                                       // draw a small circle + keep the cursor on the same line. advance cursor x position by GetTreeNodeToLabelSpacing(), same distance that TreeNode() uses

    // Widgets: Images
    // - Read about GHTextureID here: https://github.com/ocornut/ghui/wiki/Image-Loading-and-Displaying-Examples
    // - Note that ImageButton() adds style.FramePadding*2.0f to provided size. This is in order to facilitate fitting an image in a button.
    GHUI_API void          Image(GHTextureID user_texture_id, const GHVec2& size, const GHVec2& uv0 = GHVec2(0, 0), const GHVec2& uv1 = GHVec2(1, 1), const GHVec4& tint_col = GHVec4(1, 1, 1, 1), const GHVec4& border_col = GHVec4(0, 0, 0, 0));
    GHUI_API bool          ImageButton(const char* str_id, GHTextureID user_texture_id, const GHVec2& image_size, const GHVec2& uv0 = GHVec2(0, 0), const GHVec2& uv1 = GHVec2(1, 1), const GHVec4& bg_col = GHVec4(0, 0, 0, 0), const GHVec4& tint_col = GHVec4(1, 1, 1, 1));

    // Widgets: Combo Box (Dropdown)
    // - The BeginCombo()/EndCombo() api allows you to manage your contents and selection state however you want it, by creating e.g. Selectable() items.
    // - The old Combo() api are helpers over BeginCombo()/EndCombo() which are kept available for convenience purpose. This is analogous to how ListBox are created.
    GHUI_API bool          BeginCombo(const char* label, const char* preview_value, GHUIComboFlags flags = 0);
    GHUI_API void          EndCombo(); // only call EndCombo() if BeginCombo() returns true!
    GHUI_API bool          Combo(const char* label, int* current_item, const char* const items[], int items_count, int popup_max_height_in_items = -1);
    GHUI_API bool          Combo(const char* label, int* current_item, const char* items_separated_by_zeros, int popup_max_height_in_items = -1);      // Separate items with \0 within a string, end item-list with \0\0. e.g. "One\0Two\0Three\0"
    GHUI_API bool          Combo(const char* label, int* current_item, const char* (*getter)(void* user_data, int idx), void* user_data, int items_count, int popup_max_height_in_items = -1);

    // Widgets: Drag Sliders
    // - CTRL+Click on any drag box to turn them into an input box. Manually input values aren't clamped by default and can go off-bounds. Use GHUISliderFlags_AlwaysClamp to always clamp.
    // - For all the Float2/Float3/Float4/Int2/Int3/Int4 versions of every function, note that a 'float v[X]' function argument is the same as 'float* v',
    //   the array syntax is just a way to document the number of elements that are expected to be accessible. You can pass address of your first element out of a contiguous set, e.g. &myvector.x
    // - Adjust format string to decorate the value with a prefix, a suffix, or adapt the editing and display precision e.g. "%.3f" -> 1.234; "%5.2f secs" -> 01.23 secs; "Biscuit: %.0f" -> Biscuit: 1; etc.
    // - Format string may also be set to NULL or use the default format ("%f" or "%d").
    // - Speed are per-pixel of mouse movement (v_speed=0.2f: mouse needs to move by 5 pixels to increase value by 1). For gamepad/keyboard navigation, minimum speed is Max(v_speed, minimum_step_at_given_precision).
    // - Use v_min < v_max to clamp edits to given limits. Note that CTRL+Click manual input can override those limits if GHUISliderFlags_AlwaysClamp is not used.
    // - Use v_max = FLT_MAX / INT_MAX etc to avoid clamping to a maximum, same with v_min = -FLT_MAX / INT_MIN to avoid clamping to a minimum.
    // - We use the same sets of flags for DragXXX() and SliderXXX() functions as the features are the same and it makes it easier to swap them.
    // - Legacy: Pre-1.78 there are DragXXX() function signatures that take a final `float power=1.0f' argument instead of the `GHUISliderFlags flags=0' argument.
    //   If you get a warning converting a float to GHUISliderFlags, read https://github.com/ocornut/ghui/issues/3361
    GHUI_API bool          DragFloat(const char* label, float* v, float v_speed = 1.0f, float v_min = 0.0f, float v_max = 0.0f, const char* format = "%.1f", GHUISliderFlags flags = 0);     // If v_min >= v_max we have no bound
    GHUI_API bool          DragFloat2(const char* label, float v[2], float v_speed = 1.0f, float v_min = 0.0f, float v_max = 0.0f, const char* format = "%.1f", GHUISliderFlags flags = 0);
    GHUI_API bool          DragFloat3(const char* label, float v[3], float v_speed = 1.0f, float v_min = 0.0f, float v_max = 0.0f, const char* format = "%.1f", GHUISliderFlags flags = 0);
    GHUI_API bool          DragFloat4(const char* label, float v[4], float v_speed = 1.0f, float v_min = 0.0f, float v_max = 0.0f, const char* format = "%.1f", GHUISliderFlags flags = 0);
    GHUI_API bool          DragFloatRange2(const char* label, float* v_current_min, float* v_current_max, float v_speed = 1.0f, float v_min = 0.0f, float v_max = 0.0f, const char* format = "%.1f", const char* format_max = NULL, GHUISliderFlags flags = 0);
    GHUI_API bool          DragInt(const char* label, int* v, float v_speed = 1.0f, int v_min = 0, int v_max = 0, const char* format = "%d", GHUISliderFlags flags = 0);  // If v_min >= v_max we have no bound
    GHUI_API bool          DragInt2(const char* label, int v[2], float v_speed = 1.0f, int v_min = 0, int v_max = 0, const char* format = "%d", GHUISliderFlags flags = 0);
    GHUI_API bool          DragInt3(const char* label, int v[3], float v_speed = 1.0f, int v_min = 0, int v_max = 0, const char* format = "%d", GHUISliderFlags flags = 0);
    GHUI_API bool          DragInt4(const char* label, int v[4], float v_speed = 1.0f, int v_min = 0, int v_max = 0, const char* format = "%d", GHUISliderFlags flags = 0);
    GHUI_API bool          DragIntRange2(const char* label, int* v_current_min, int* v_current_max, float v_speed = 1.0f, int v_min = 0, int v_max = 0, const char* format = "%d", const char* format_max = NULL, GHUISliderFlags flags = 0);
    GHUI_API bool          DragScalar(const char* label, GHUIDataType data_type, void* p_data, float v_speed = 1.0f, const void* p_min = NULL, const void* p_max = NULL, const char* format = NULL, GHUISliderFlags flags = 0);
    GHUI_API bool          DragScalarN(const char* label, GHUIDataType data_type, void* p_data, int components, float v_speed = 1.0f, const void* p_min = NULL, const void* p_max = NULL, const char* format = NULL, GHUISliderFlags flags = 0);

    // Widgets: Regular Sliders
    // - CTRL+Click on any slider to turn them into an input box. Manually input values aren't clamped by default and can go off-bounds. Use GHUISliderFlags_AlwaysClamp to always clamp.
    // - Adjust format string to decorate the value with a prefix, a suffix, or adapt the editing and display precision e.g. "%.3f" -> 1.234; "%5.2f secs" -> 01.23 secs; "Biscuit: %.0f" -> Biscuit: 1; etc.
    // - Format string may also be set to NULL or use the default format ("%f" or "%d").
    // - Legacy: Pre-1.78 there are SliderXXX() function signatures that take a final `float power=1.0f' argument instead of the `GHUISliderFlags flags=0' argument.
    //   If you get a warning converting a float to GHUISliderFlags, read https://github.com/ocornut/ghui/issues/3361
    GHUI_API bool          SliderFloat(const char* label, float* v, float v_min, float v_max, const char* format = "%.1f", GHUISliderFlags flags = 0);     // adjust format to decorate the value with a prefix or a suffix for in-slider labels or unit display.
    GHUI_API bool          SliderFloat2(const char* label, float v[2], float v_min, float v_max, const char* format = "%.1f", GHUISliderFlags flags = 0);
    GHUI_API bool          SliderFloat3(const char* label, float v[3], float v_min, float v_max, const char* format = "%.1f", GHUISliderFlags flags = 0);
    GHUI_API bool          SliderFloat4(const char* label, float v[4], float v_min, float v_max, const char* format = "%.1f", GHUISliderFlags flags = 0);
    GHUI_API bool          SliderDouble(const char* label, double* v, double v_min, double v_max, const char* format = "%.1f", GHUISliderFlags flags = 0);
    GHUI_API bool          SliderDouble2(const char* label, double v[2], double v_min, double v_max, const char* format = "%.1f", GHUISliderFlags flags = 0);
    GHUI_API bool          SliderDouble3(const char* label, double v[3], double v_min, double v_max, const char* format = "%.1f", GHUISliderFlags flags = 0);
    GHUI_API bool          SliderDouble4(const char* label, double v[4], double v_min, double v_max, const char* format = "%.1f", GHUISliderFlags flags = 0);
    GHUI_API bool          SliderAngle(const char* label, float* v_rad, float v_degrees_min = -360.0f, float v_degrees_max = +360.0f, const char* format = "%.0f deg", GHUISliderFlags flags = 0);
    GHUI_API bool          SliderInt(const char* label, int* v, int v_min, int v_max, const char* format = "%d", GHUISliderFlags flags = 0);
    GHUI_API bool          SliderInt2(const char* label, int v[2], int v_min, int v_max, const char* format = "%d", GHUISliderFlags flags = 0);
    GHUI_API bool          SliderInt3(const char* label, int v[3], int v_min, int v_max, const char* format = "%d", GHUISliderFlags flags = 0);
    GHUI_API bool          SliderInt4(const char* label, int v[4], int v_min, int v_max, const char* format = "%d", GHUISliderFlags flags = 0);
    GHUI_API bool          SliderScalar(const char* label, GHUIDataType data_type, void* p_data, const void* p_min, const void* p_max, const char* format = NULL, GHUISliderFlags flags = 0);
    GHUI_API bool          SliderScalarN(const char* label, GHUIDataType data_type, void* p_data, int components, const void* p_min, const void* p_max, const char* format = NULL, GHUISliderFlags flags = 0);
    GHUI_API bool          VSliderFloat(const char* label, const GHVec2& size, float* v, float v_min, float v_max, const char* format = "%.1f", GHUISliderFlags flags = 0);
    GHUI_API bool          VSliderInt(const char* label, const GHVec2& size, int* v, int v_min, int v_max, const char* format = "%d", GHUISliderFlags flags = 0);
    GHUI_API bool          VSliderScalar(const char* label, const GHVec2& size, GHUIDataType data_type, void* p_data, const void* p_min, const void* p_max, const char* format = NULL, GHUISliderFlags flags = 0);

    // Widgets: Input with Keyboard
    // - If you want to use InputText() with std::string or any custom dynamic string type, see misc/cpp/ghui_stdlib.h and comments in ghui_demo.cpp.
    // - Most of the GHUIInputTextFlags flags are only useful for InputText() and not for InputFloatX, InputIntX, InputDouble etc.
    GHUI_API bool          InputText(const char* label, char* buf, size_t buf_size, GHUIInputTextFlags flags = 0, GHUIInputTextCallback callback = NULL, void* user_data = NULL);
    GHUI_API bool          InputTextMultiline(const char* label, char* buf, size_t buf_size, const GHVec2& size = GHVec2(0, 0), GHUIInputTextFlags flags = 0, GHUIInputTextCallback callback = NULL, void* user_data = NULL);
    GHUI_API bool          InputTextWithHint(const char* label, const char* hint, char* buf, size_t buf_size, GHUIInputTextFlags flags = 0, GHUIInputTextCallback callback = NULL, void* user_data = NULL);
    GHUI_API bool          InputFloat(const char* label, float* v, float step = 0.0f, float step_fast = 0.0f, const char* format = "%.1f", GHUIInputTextFlags flags = 0);
    GHUI_API bool          InputFloat2(const char* label, float v[2], const char* format = "%.1f", GHUIInputTextFlags flags = 0);
    GHUI_API bool          InputFloat3(const char* label, float v[3], const char* format = "%.1f", GHUIInputTextFlags flags = 0);
    GHUI_API bool          InputFloat4(const char* label, float v[4], const char* format = "%.1f", GHUIInputTextFlags flags = 0);
    GHUI_API bool          InputInt(const char* label, int* v, int step = 1, int step_fast = 100, GHUIInputTextFlags flags = 0);
    GHUI_API bool          InputInt2(const char* label, int v[2], GHUIInputTextFlags flags = 0);
    GHUI_API bool          InputInt3(const char* label, int v[3], GHUIInputTextFlags flags = 0);
    GHUI_API bool          InputInt4(const char* label, int v[4], GHUIInputTextFlags flags = 0);
    GHUI_API bool          InputDouble(const char* label, double* v, double step = 0.0, double step_fast = 0.0, const char* format = "%.6f", GHUIInputTextFlags flags = 0);
    GHUI_API bool          InputScalar(const char* label, GHUIDataType data_type, void* p_data, const void* p_step = NULL, const void* p_step_fast = NULL, const char* format = NULL, GHUIInputTextFlags flags = 0);
    GHUI_API bool          InputScalarN(const char* label, GHUIDataType data_type, void* p_data, int components, const void* p_step = NULL, const void* p_step_fast = NULL, const char* format = NULL, GHUIInputTextFlags flags = 0);

    // Widgets: Color Editor/Picker (tip: the ColorEdit* functions have a little color square that can be left-clicked to open a picker, and right-clicked to open an option menu.)
    // - Note that in C++ a 'float v[X]' function argument is the _same_ as 'float* v', the array syntax is just a way to document the number of elements that are expected to be accessible.
    // - You can pass the address of a first float element out of a contiguous structure, e.g. &myvector.x
    GHUI_API bool          ColorEdit3(const char* label, float col[3], GHUIColorEditFlags flags = 0);
    GHUI_API bool          ColorEdit4(const char* label, float col[4], GHUIColorEditFlags flags = 0);
    GHUI_API bool          ColorPicker3(const char* label, float col[3], GHUIColorEditFlags flags = 0);
    GHUI_API bool          ColorPicker4(const char* label, float col[4], GHUIColorEditFlags flags = 0, const float* ref_col = NULL);
    GHUI_API bool          ColorButton(const char* desc_id, const GHVec4& col, GHUIColorEditFlags flags = 0, const GHVec2& size = GHVec2(0, 0)); // display a color square/button, hover for details, return true when pressed.
    GHUI_API void          SetColorEditOptions(GHUIColorEditFlags flags);                     // initialize current options (generally on application startup) if you want to select a default format, picker type, etc. User will be able to change many settings, unless you pass the _NoOptions flag to your calls.

    // Widgets: Trees
    // - TreeNode functions return true when the node is open, in which case you need to also call TreePop() when you are finished displaying the tree node contents.
    GHUI_API bool          TreeNode(const char* label);
    GHUI_API bool          TreeNode(const char* str_id, const char* fmt, ...) GH_FMTARGS(2);   // helper variation to easily decorelate the id from the displayed string. Read the FAQ about why and how to use ID. to align arbitrary text at the same level as a TreeNode() you can use Bullet().
    GHUI_API bool          TreeNode(const void* ptr_id, const char* fmt, ...) GH_FMTARGS(2);   // "
    GHUI_API bool          TreeNodeV(const char* str_id, const char* fmt, va_list args) GH_FMTLIST(2);
    GHUI_API bool          TreeNodeV(const void* ptr_id, const char* fmt, va_list args) GH_FMTLIST(2);
    GHUI_API bool          TreeNodeEx(const char* label, GHUITreeNodeFlags flags = 0);
    GHUI_API bool          TreeNodeEx(const char* str_id, GHUITreeNodeFlags flags, const char* fmt, ...) GH_FMTARGS(3);
    GHUI_API bool          TreeNodeEx(const void* ptr_id, GHUITreeNodeFlags flags, const char* fmt, ...) GH_FMTARGS(3);
    GHUI_API bool          TreeNodeExV(const char* str_id, GHUITreeNodeFlags flags, const char* fmt, va_list args) GH_FMTLIST(3);
    GHUI_API bool          TreeNodeExV(const void* ptr_id, GHUITreeNodeFlags flags, const char* fmt, va_list args) GH_FMTLIST(3);
    GHUI_API void          TreePush(const char* str_id);                                       // ~ Indent()+PushId(). Already called by TreeNode() when returning true, but you can call TreePush/TreePop yourself if desired.
    GHUI_API void          TreePush(const void* ptr_id);                                       // "
    GHUI_API void          TreePop();                                                          // ~ Unindent()+PopId()
    GHUI_API float         GetTreeNodeToLabelSpacing();                                        // horizontal distance preceding label when using TreeNode*() or Bullet() == (g.FontSize + style.FramePadding.x*2) for a regular unframed TreeNode
    GHUI_API bool          CollapsingHeader(const char* label, GHUITreeNodeFlags flags = 0);  // if returning 'true' the header is open. doesn't indent nor push on ID stack. user doesn't have to call TreePop().
    GHUI_API bool          CollapsingHeader(const char* label, bool* p_visible, GHUITreeNodeFlags flags = 0); // when 'p_visible != NULL': if '*p_visible==true' display an additional small close button on upper right of the header which will set the bool to false when clicked, if '*p_visible==false' don't display the header.
    GHUI_API void          SetNextItemOpen(bool is_open, GHUICond cond = 0);                  // set next TreeNode/CollapsingHeader open state.

    // Widgets: Selectables
    // - A selectable highlights when hovered, and can display another color when selected.
    // - Neighbors selectable extend their highlight bounds in order to leave no gap between them. This is so a series of selected Selectable appear contiguous.
    GHUI_API bool          Selectable(const char* label, bool selected = false, GHUISelectableFlags flags = 0, const GHVec2& size = GHVec2(0, 0)); // "bool selected" carry the selection state (read-only). Selectable() is clicked is returns true so you can modify your selection state. size.x==0.0: use remaining width, size.x>0.0: specify width. size.y==0.0: use label height, size.y>0.0: specify height
    GHUI_API bool          Selectable(const char* label, bool* p_selected, GHUISelectableFlags flags = 0, const GHVec2& size = GHVec2(0, 0));      // "bool* p_selected" point to the selection state (read-write), as a convenient helper.
    GHUI_API void          SetSelectableBackColor(GHVec4 color);

    // Widgets: List Boxes
    // - This is essentially a thin wrapper to using BeginChild/EndChild with the GHUIChildFlags_FrameStyle flag for stylistic changes + displaying a label.
    // - You can submit contents and manage your selection state however you want it, by creating e.g. Selectable() or any other items.
    // - The simplified/old ListBox() api are helpers over BeginListBox()/EndListBox() which are kept available for convenience purpose. This is analoguous to how Combos are created.
    // - Choose frame width:   size.x > 0.0f: custom  /  size.x < 0.0f or -FLT_MIN: right-align   /  size.x = 0.0f (default): use current ItemWidth
    // - Choose frame height:  size.y > 0.0f: custom  /  size.y < 0.0f or -FLT_MIN: bottom-align  /  size.y = 0.0f (default): arbitrary default height which can fit ~7 items
    GHUI_API bool          BeginListBox(const char* label, const GHVec2& size = GHVec2(0, 0)); // open a framed scrolling region
    GHUI_API void          EndListBox();                                                       // only call EndListBox() if BeginListBox() returned true!
    GHUI_API bool          ListBox(const char* label, int* current_item, const char* const items[], int items_count, int height_in_items = -1);
    GHUI_API bool          ListBox(const char* label, int* current_item, const char* (*getter)(void* user_data, int idx), void* user_data, int items_count, int height_in_items = -1);

    // Widgets: Data Plotting
    // - Consider using GHPlot (https://github.com/epezent/implot) which is much better!
    GHUI_API void          PlotLines(const char* label, const float* values, int values_count, int values_offset = 0, const char* overlay_text = NULL, float scale_min = FLT_MAX, float scale_max = FLT_MAX, GHVec2 graph_size = GHVec2(0, 0), int stride = sizeof(float));
    GHUI_API void          PlotLines(const char* label, float(*values_getter)(void* data, int idx), void* data, int values_count, int values_offset = 0, const char* overlay_text = NULL, float scale_min = FLT_MAX, float scale_max = FLT_MAX, GHVec2 graph_size = GHVec2(0, 0));
    GHUI_API void          PlotHistogram(const char* label, const float* values, int values_count, int values_offset = 0, const char* overlay_text = NULL, float scale_min = FLT_MAX, float scale_max = FLT_MAX, GHVec2 graph_size = GHVec2(0, 0), int stride = sizeof(float));
    GHUI_API void          PlotHistogram(const char* label, float (*values_getter)(void* data, int idx), void* data, int values_count, int values_offset = 0, const char* overlay_text = NULL, float scale_min = FLT_MAX, float scale_max = FLT_MAX, GHVec2 graph_size = GHVec2(0, 0));

    // Widgets: Value() Helpers.
    // - Those are merely shortcut to calling Text() with a format string. Output single value in "name: value" format (tip: freely declare more in your code to handle your types. you can add functions to the GHUI namespace)
    GHUI_API void          Value(const char* prefix, bool b);
    GHUI_API void          Value(const char* prefix, int v);
    GHUI_API void          Value(const char* prefix, unsigned int v);
    GHUI_API void          Value(const char* prefix, float v, const char* float_format = NULL);

    // Widgets: Menus
    // - Use BeginMenuBar() on a form GHUIFormFlags_MenuBar to append to its menu bar.
    // - Use BeginMainMenuBar() to create a menu bar at the top of the screen and append to it.
    // - Use BeginMenu() to create a menu. You can call BeginMenu() multiple time with the same identifier to append more items to it.
    // - Not that MenuItem() keyboardshortcuts are displayed as a convenience but _not processed_ by GHUI at the moment.
    GHUI_API bool          BeginMenuBar();                                                     // append to menu-bar of current form (requires GHUIFormFlags_MenuBar flag set on parent form).
    GHUI_API void          EndMenuBar();                                                       // only call EndMenuBar() if BeginMenuBar() returns true!
    GHUI_API bool          BeginMainMenuBar();                                                 // create and append to a full screen menu-bar.
    GHUI_API void          EndMainMenuBar();                                                   // only call EndMainMenuBar() if BeginMainMenuBar() returns true!
    GHUI_API bool          BeginMenu(const char* label, bool enabled = true);                  // create a sub-menu entry. only call EndMenu() if this returns true!
    GHUI_API void          EndMenu();                                                          // only call EndMenu() if BeginMenu() returns true!
    GHUI_API bool          MenuItem(const char* label, const char* shortcut = NULL, bool selected = false, bool enabled = true);  // return true when activated.
    GHUI_API bool          MenuItem(const char* label, const char* shortcut, bool* p_selected, bool enabled = true);              // return true when activated + toggle (*p_selected) if p_selected != NULL

    // Tooltips
    // - Tooltips are forms following the mouse. They do not take focus away.
    // - A tooltip form can contain items of any types. SetTooltip() is a shortcut for the 'if (BeginTooltip()) { Text(...); EndTooltip(); }' idiom.
    GHUI_API bool          BeginTooltip();                                                     // begin/append a tooltip form.
    GHUI_API void          EndTooltip();                                                       // only call EndTooltip() if BeginTooltip()/BeginItemTooltip() returns true!
    GHUI_API void          SetTooltip(const char* fmt, ...) GH_FMTARGS(1);                     // set a text-only tooltip. Often used after a GHUI::IsItemHovered() check. Override any previous call to SetTooltip().
    GHUI_API void          SetTooltipV(const char* fmt, va_list args) GH_FMTLIST(1);

    // Tooltips: helpers for showing a tooltip when hovering an item
    // - BeginItemTooltip() is a shortcut for the 'if (IsItemHovered(GHUIHoveredFlags_ForTooltip) && BeginTooltip())' idiom.
    // - SetItemTooltip() is a shortcut for the 'if (IsItemHovered(GHUIHoveredFlags_ForTooltip)) { SetTooltip(...); }' idiom.
    // - Where 'GHUIHoveredFlags_ForTooltip' itself is a shortcut to use 'style.HoverFlagsForTooltipMouse' or 'style.HoverFlagsForTooltipNav' depending on active input type. For mouse it defaults to 'GHUIHoveredFlags_Stationary | GHUIHoveredFlags_DelayShort'.
    GHUI_API bool          BeginItemTooltip();                                                 // begin/append a tooltip form if preceding item was hovered.
    GHUI_API void          SetItemTooltip(const char* fmt, ...) GH_FMTARGS(1);                 // set a text-only tooltip if preceeding item was hovered. override any previous call to SetTooltip().
    GHUI_API void          SetItemTooltipV(const char* fmt, va_list args) GH_FMTLIST(1);

    // Popups, Modals
    //  - They block normal mouse hovering detection (and therefore most mouse interactions) behind them.
    //  - If not modal: they can be closed by clicking anywhere outside them, or by pressing ESCAPE.
    //  - Their visibility state (~bool) is held internally instead of being held by the programmer as we are used to with regular Begin*() calls.
    //  - The 3 properties above are related: we need to retain popup visibility state in the library because popups may be closed as any time.
    //  - You can bypass the hovering restriction by using GHUIHoveredFlags_AllowWhenBlockedByPopup when calling IsItemHovered() or IsFormHovered().
    //  - IMPORTANT: Popup identifiers are relative to the current ID stack, so OpenPopup and BeginPopup generally needs to be at the same level of the stack.
    //    This is sometimes leading to confusing mistakes. May rework this in the future.

    // Popups: begin/end functions
    //  - BeginPopup(): query popup state, if open start appending into the form. Call EndPopup() afterwards. GHUIFormFlags are forwarded to the form.
    //  - BeginPopupModal(): block every interaction behind the form, cannot be closed by user, add a dimming background, has a title bar.
    GHUI_API bool          BeginPopup(const char* str_id, GHUIFormFlags flags = 0);                         // return true if the popup is open, and you can start outputting to it.
    GHUI_API bool          BeginPopupModal(const char* name, bool* p_open = NULL, GHUIFormFlags flags = 0); // return true if the modal is open, and you can start outputting to it.
    GHUI_API void          EndPopup();                                                                         // only call EndPopup() if BeginPopupXXX() returns true!

    // Popups: open/close functions
    //  - OpenPopup(): set popup state to open. GHUIPopupFlags are available for opening options.
    //  - If not modal: they can be closed by clicking anywhere outside them, or by pressing ESCAPE.
    //  - CloseCurrentPopup(): use inside the BeginPopup()/EndPopup() scope to close manually.
    //  - CloseCurrentPopup() is called by default by Selectable()/MenuItem() when activated (FIXME: need some options).
    //  - Use GHUIPopupFlags_NoOpenOverExistingPopup to avoid opening a popup if there's already one at the same level. This is equivalent to e.g. testing for !IsAnyPopupOpen() prior to OpenPopup().
    //  - Use IsFormAppearing() after BeginPopup() to tell if a form just opened.
    //  - IMPORTANT: Notice that for OpenPopupOnItemClick() we exceptionally default flags to 1 (== GHUIPopupFlags_MouseButtonRight) for backward compatibility with older API taking 'int mouse_button = 1' parameter
    GHUI_API void          OpenPopup(const char* str_id, GHUIPopupFlags popup_flags = 0);                     // call to mark popup as open (don't call every frame!).
    GHUI_API void          OpenPopup(GHUIID id, GHUIPopupFlags popup_flags = 0);                             // id overload to facilitate calling from nested stacks
    GHUI_API void          OpenPopupOnItemClick(const char* str_id = NULL, GHUIPopupFlags popup_flags = 1);   // helper to open popup when clicked on last item. Default to GHUIPopupFlags_MouseButtonRight == 1. (note: actually triggers on the mouse _released_ event to be consistent with popup behaviors)
    GHUI_API void          CloseCurrentPopup();                                                                // manually close the popup we have begin-ed into.

    // Popups: open+begin combined functions helpers
    //  - Helpers to do OpenPopup+BeginPopup where the Open action is triggered by e.g. hovering an item and right-clicking.
    //  - They are convenient to easily create context menus, hence the name.
    //  - IMPORTANT: Notice that BeginPopupContextXXX takes GHUIPopupFlags just like OpenPopup() and unlike BeginPopup(). For full consistency, we may add GHUIFormFlags to the BeginPopupContextXXX functions in the future.
    //  - IMPORTANT: Notice that we exceptionally default their flags to 1 (== GHUIPopupFlags_MouseButtonRight) for backward compatibility with older API taking 'int mouse_button = 1' parameter, so if you add other flags remember to re-add the GHUIPopupFlags_MouseButtonRight.
    GHUI_API bool          BeginPopupContextItem(const char* str_id = NULL, GHUIPopupFlags popup_flags = 1);  // open+begin popup when clicked on last item. Use str_id==NULL to associate the popup to previous item. If you want to use that on a non-interactive item such as Text() you need to pass in an explicit ID here. read comments in .cpp!
    GHUI_API bool          BeginPopupContextForm(const char* str_id = NULL, GHUIPopupFlags popup_flags = 1);// open+begin popup when clicked on current form.
    GHUI_API bool          BeginPopupContextVoid(const char* str_id = NULL, GHUIPopupFlags popup_flags = 1);  // open+begin popup when clicked in void (where there are no forms).

    // Popups: query functions
    //  - IsPopupOpen(): return true if the popup is open at the current BeginPopup() level of the popup stack.
    //  - IsPopupOpen() with GHUIPopupFlags_AnyPopupId: return true if any popup is open at the current BeginPopup() level of the popup stack.
    //  - IsPopupOpen() with GHUIPopupFlags_AnyPopupId + GHUIPopupFlags_AnyPopupLevel: return true if any popup is open.
    GHUI_API bool          IsPopupOpen(const char* str_id, GHUIPopupFlags flags = 0);                         // return true if the popup is open.

    // Tables
    // - Full-featured replacement for old Columns API.
    // - See Demo->Tables for demo code. See top of ghui_tables.cpp for general commentary.
    // - See GHUITableFlags_ and GHUITableColumnFlags_ enums for a description of available flags.
    // The typical call flow is:
    // - 1. Call BeginTable(), early out if returning false.
    // - 2. Optionally call TableSetupColumn() to submit column name/flags/defaults.
    // - 3. Optionally call TableSetupScrollFreeze() to request scroll freezing of columns/rows.
    // - 4. Optionally call TableHeadersRow() to submit a header row. Names are pulled from TableSetupColumn() data.
    // - 5. Populate contents:
    //    - In most situations you can use TableNextRow() + TableSetColumnIndex(N) to start appending into a column.
    //    - If you are using tables as a sort of grid, where every column is holding the same type of contents,
    //      you may prefer using TableNextColumn() instead of TableNextRow() + TableSetColumnIndex().
    //      TableNextColumn() will automatically wrap-around into the next row if needed.
    //    - IMPORTANT: Comparatively to the old Columns() API, we need to call TableNextColumn() for the first column!
    //    - Summary of possible call flow:
    //        --------------------------------------------------------------------------------------------------------
    //        TableNextRow() -> TableSetColumnIndex(0) -> Text("Hello 0") -> TableSetColumnIndex(1) -> Text("Hello 1")  // OK
    //        TableNextRow() -> TableNextColumn()      -> Text("Hello 0") -> TableNextColumn()      -> Text("Hello 1")  // OK
    //                          TableNextColumn()      -> Text("Hello 0") -> TableNextColumn()      -> Text("Hello 1")  // OK: TableNextColumn() automatically gets to next row!
    //        TableNextRow()                           -> Text("Hello 0")                                               // Not OK! Missing TableSetColumnIndex() or TableNextColumn()! Text will not appear!
    //        --------------------------------------------------------------------------------------------------------
    // - 5. Call EndTable()
    GHUI_API bool          BeginTable(const char* str_id, int column, GHUITableFlags flags = 0, const GHVec2& outer_size = GHVec2(0.0f, 0.0f), float inner_width = 0.0f);
    GHUI_API void          EndTable();                                         // only call EndTable() if BeginTable() returns true!
    GHUI_API void          TableNextRow(GHUITableRowFlags row_flags = 0, float min_row_height = 0.0f); // append into the first cell of a new row.
    GHUI_API bool          TableNextColumn();                                  // append into the next column (or first column of next row if currently in last column). Return true when column is visible.
    GHUI_API bool          TableSetColumnIndex(int column_n);                  // append into the specified column. Return true when column is visible.

    // Tables: Headers & Columns declaration
    // - Use TableSetupColumn() to specify label, resizing policy, default width/weight, id, various other flags etc.
    // - Use TableHeadersRow() to create a header row and automatically submit a TableHeader() for each column.
    //   Headers are required to perform: reordering, sorting, and opening the context menu.
    //   The context menu can also be made available in columns body using GHUITableFlags_ContextMenuInBody.
    // - You may manually submit headers using TableNextRow() + TableHeader() calls, but this is only useful in
    //   some advanced use cases (e.g. adding custom widgets in header row).
    // - Use TableSetupScrollFreeze() to lock columns/rows so they stay visible when scrolled.
    GHUI_API void          TableSetupColumn(const char* label, GHUITableColumnFlags flags = 0, float init_width_or_weight = 0.0f, GHUIID user_id = 0);
    GHUI_API void          TableSetupScrollFreeze(int cols, int rows);         // lock columns/rows so they stay visible when scrolled.
    GHUI_API void          TableHeader(const char* label);                     // submit one header cell manually (rarely used)
    GHUI_API void          TableHeadersRow();                                  // submit a row with headers cells based on data provided to TableSetupColumn() + submit context menu
    GHUI_API void          TableAngledHeadersRow();                            // submit a row with angled headers for every column with the GHUITableColumnFlags_AngledHeader flag. MUST BE FIRST ROW.

    // Tables: Sorting & Miscellaneous functions
    // - Sorting: call TableGetSortSpecs() to retrieve latest sort specs for the table. NULL when not sorting.
    //   When 'sort_specs->SpecsDirty == true' you should sort your data. It will be true when sorting specs have
    //   changed since last call, or the first time. Make sure to set 'SpecsDirty = false' after sorting,
    //   else you may wastefully sort your data every frame!
    // - Functions args 'int column_n' treat the default value of -1 as the same as passing the current column index.
    GHUI_API GHUITableSortSpecs*  TableGetSortSpecs();                        // get latest sort specs for the table (NULL if not sorting).  Lifetime: don't hold on this pointer over multiple frames or past any subsequent call to BeginTable().
    GHUI_API int                   TableGetColumnCount();                      // return number of columns (value passed to BeginTable)
    GHUI_API int                   TableGetColumnIndex();                      // return current column index.
    GHUI_API int                   TableGetRowIndex();                         // return current row index.
    GHUI_API const char*           TableGetColumnName(int column_n = -1);      // return "" if column didn't have a name declared by TableSetupColumn(). Pass -1 to use current column.
    GHUI_API GHUITableColumnFlags TableGetColumnFlags(int column_n = -1);     // return column flags so you can query their Enabled/Visible/Sorted/Hovered status flags. Pass -1 to use current column.
    GHUI_API void                  TableSetColumnEnabled(int column_n, bool v);// change user accessible enabled/disabled state of a column. Set to false to hide the column. User can use the context menu to change this themselves (right-click in headers, or right-click in columns body with GHUITableFlags_ContextMenuInBody)
    GHUI_API void                  TableSetBgColor(GHUITableBgTarget target, GHU32 color, int column_n = -1);  // change the color of a cell, row, or column. See GHUITableBgTarget_ flags for details.

    // Legacy Columns API (prefer using Tables!)
    // - You can also use SameLine(pos_x) to mimic simplified columns.
    GHUI_API void          Columns(int count = 1, const char* id = NULL, bool border = true);
    GHUI_API void          NextColumn();                                                       // next column, defaults to current row or next row if the current row is finished
    GHUI_API int           GetColumnIndex();                                                   // get current column index
    GHUI_API float         GetColumnWidth(int column_index = -1);                              // get column width (in pixels). pass -1 to use current column
    GHUI_API void          SetColumnWidth(int column_index, float width);                      // set column width (in pixels). pass -1 to use current column
    GHUI_API float         GetColumnOffset(int column_index = -1);                             // get position of column line (in pixels, from the left side of the contents region). pass -1 to use current column, otherwise 0..GetColumnsCount() inclusive. column 0 is typically 0.0f
    GHUI_API void          SetColumnOffset(int column_index, float offset_x);                  // set position of column line (in pixels, from the left side of the contents region). pass -1 to use current column
    GHUI_API int           GetColumnsCount();

    // Tab Bars, Tabs
    // - Note: Tabs are automatically created by the docking system (when in 'docking' branch). Use this to create tab bars/tabs yourself.
    GHUI_API bool          BeginTabBar(const char* str_id, GHUITabBarFlags flags = 0);        // create and append into a TabBar
    GHUI_API void          EndTabBar();                                                        // only call EndTabBar() if BeginTabBar() returns true!
    GHUI_API bool          BeginTabItem(const char* label, bool* p_open = NULL, GHUITabItemFlags flags = 0); // create a Tab. Returns true if the Tab is selected.
    GHUI_API void          EndTabItem();                                                       // only call EndTabItem() if BeginTabItem() returns true!
    GHUI_API bool          TabItemButton(const char* label, GHUITabItemFlags flags = 0);      // create a Tab behaving like a button. return true when clicked. cannot be selected in the tab bar.
    GHUI_API void          SetTabItemClosed(const char* tab_or_docked_form_label);           // notify TabBar or Docking system of a closed tab/form ahead (useful to reduce visual flicker on reorderable tab bars). For tab-bar: call after BeginTabBar() and before Tab submissions. Otherwise call with a form name.

    // Logging/Capture
    // - All text output from the interface can be captured into tty/file/clipboard. By default, tree nodes are automatically opened during logging.
    GHUI_API void          LogToTTY(int auto_open_depth = -1);                                 // start logging to tty (stdout)
    GHUI_API void          LogToFile(int auto_open_depth = -1, const char* filename = NULL);   // start logging to file
    GHUI_API void          LogToClipboard(int auto_open_depth = -1);                           // start logging to OS clipboard
    GHUI_API void          LogFinish();                                                        // stop logging (close file, etc.)
    GHUI_API void          LogButtons();                                                       // helper to display buttons for logging to tty/file/clipboard
    GHUI_API void          LogText(const char* fmt, ...) GH_FMTARGS(1);                        // pass text data straight to log (without being displayed)
    GHUI_API void          LogTextV(const char* fmt, va_list args) GH_FMTLIST(1);

    // Drag and Drop
    // - On source items, call BeginDragDropSource(), if it returns true also call SetDragDropPayload() + EndDragDropSource().
    // - On target candidates, call BeginDragDropTarget(), if it returns true also call AcceptDragDropPayload() + EndDragDropTarget().
    // - If you stop calling BeginDragDropSource() the payload is preserved however it won't have a preview tooltip (we currently display a fallback "..." tooltip, see #1725)
    // - An item can be both drag source and drop target.
    GHUI_API bool          BeginDragDropSource(GHUIDragDropFlags flags = 0);                                      // call after submitting an item which may be dragged. when this return true, you can call SetDragDropPayload() + EndDragDropSource()
    GHUI_API bool          SetDragDropPayload(const char* type, const void* data, size_t sz, GHUICond cond = 0);  // type is a user defined string of maximum 32 characters. Strings starting with '_' are reserved for ghui internal types. Data is copied and held by ghui. Return true when payload has been accepted.
    GHUI_API void          EndDragDropSource();                                                                    // only call EndDragDropSource() if BeginDragDropSource() returns true!
    GHUI_API bool                  BeginDragDropTarget();                                                          // call after submitting an item that may receive a payload. If this returns true, you can call AcceptDragDropPayload() + EndDragDropTarget()
    GHUI_API const GHUIPayload*   AcceptDragDropPayload(const char* type, GHUIDragDropFlags flags = 0);          // accept contents of a given type. If GHUIDragDropFlags_AcceptBeforeDelivery is set you can peek into the payload before the mouse button is released.
    GHUI_API void                  EndDragDropTarget();                                                            // only call EndDragDropTarget() if BeginDragDropTarget() returns true!
    GHUI_API const GHUIPayload*   GetDragDropPayload();                                                           // peek directly into the current payload from anywhere. returns NULL when drag and drop is finished or inactive. use GHUIPayload::IsDataType() to test for the payload type.

    // Disabling [BETA API]
    // - Disable all user interactions and dim items visuals (applying style.DisabledAlpha over current colors)
    // - Those can be nested but it cannot be used to enable an already disabled section (a single BeginDisabled(true) in the stack is enough to keep everything disabled)
    // - BeginDisabled(false) essentially does nothing useful but is provided to facilitate use of boolean expressions. If you can avoid calling BeginDisabled(False)/EndDisabled() best to avoid it.
    GHUI_API void          BeginDisabled(bool disabled = true);
    GHUI_API void          EndDisabled();

    // Clipping
    // - Mouse hovering is affected by GHUI::PushClipRect() calls, unlike direct calls to GHDrawList::PushClipRect() which are render only.
    GHUI_API void          PushClipRect(const GHVec2& clip_rect_min, const GHVec2& clip_rect_max, bool intersect_with_current_clip_rect);
    GHUI_API void          PopClipRect();

    // Focus, Activation
    // - Prefer using "SetItemDefaultFocus()" over "if (IsFormAppearing()) SetScrollHereY()" when applicable to signify "this is the default item"
    GHUI_API void          SetItemDefaultFocus();                                              // make last item the default focused item of a form.
    GHUI_API void          SetKeyboardFocusHere(int offset = 0);                               // focus keyboard on the next widget. Use positive 'offset' to access sub components of a multiple component widget. Use -1 to access previous widget.

    // Overlapping mode
    GHUI_API void          SetNextItemAllowOverlap();                                          // allow next item to be overlapped by a subsequent item. Useful with invisible buttons, selectable, treenode covering an area where subsequent items may need to be added. Note that both Selectable() and TreeNode() have dedicated flags doing this.

    // Item/Widgets Utilities and Query Functions
    // - Most of the functions are referring to the previous Item that has been submitted.
    // - See Demo Form under "Widgets->Querying Status" for an interactive visualization of most of those functions.
    GHUI_API bool          IsItemHovered(GHUIHoveredFlags flags = 0);                         // is the last item hovered? (and usable, aka not blocked by a popup, etc.). See GHUIHoveredFlags for more options.
    GHUI_API bool          IsItemActive();                                                     // is the last item active? (e.g. button being held, text field being edited. This will continuously return true while holding mouse button on an item. Items that don't interact will always return false)
    GHUI_API bool          IsItemFocused();                                                    // is the last item focused for keyboard/gamepad navigation?
    GHUI_API bool          IsItemClicked(GHUIMouseButton mouse_button = 0);                   // is the last item hovered and mouse clicked on? (**)  == IsMouseClicked(mouse_button) && IsItemHovered()Important. (**) this is NOT equivalent to the behavior of e.g. Button(). Read comments in function definition.
    GHUI_API bool          IsItemVisible();                                                    // is the last item visible? (items may be out of sight because of clipping/scrolling)
    GHUI_API bool          IsItemEdited();                                                     // did the last item modify its underlying value this frame? or was pressed? This is generally the same as the "bool" return value of many widgets.
    GHUI_API bool          IsItemActivated();                                                  // was the last item just made active (item was previously inactive).
    GHUI_API bool          IsItemDeactivated();                                                // was the last item just made inactive (item was previously active). Useful for Undo/Redo patterns with widgets that require continuous editing.
    GHUI_API bool          IsItemDeactivatedAfterEdit();                                       // was the last item just made inactive and made a value change when it was active? (e.g. Slider/Drag moved). Useful for Undo/Redo patterns with widgets that require continuous editing. Note that you may get false positives (some widgets such as Combo()/ListBox()/Selectable() will return true even when clicking an already selected item).
    GHUI_API bool          IsItemToggledOpen();                                                // was the last item open state toggled? set by TreeNode().
    GHUI_API bool          IsAnyItemHovered();                                                 // is any item hovered?
    GHUI_API bool          IsAnyItemActive();                                                  // is any item active?
    GHUI_API bool          IsAnyItemFocused();                                                 // is any item focused?
    GHUI_API GHUIID       GetItemID();                                                        // get ID of last item (~~ often same GHUI::GetID(label) beforehand)
    GHUI_API GHVec2        GetItemRectMin();                                                   // get upper-left bounding rectangle of the last item (screen space)
    GHUI_API GHVec2        GetItemRectMax();                                                   // get lower-right bounding rectangle of the last item (screen space)
    GHUI_API GHVec2        GetItemRectSize();                                                  // get size of last item

    // Viewports
    // - Currently represents the Platform Form created by the application which is hosting our GHUI forms.
    // - In 'docking' branch with multi-viewport enabled, we extend this concept to have multiple active viewports.
    // - In the future we will extend this concept further to also represent Platform Monitor and support a "no main platform form" operation mode.
    GHUI_API GHUIViewport* GetMainViewport();                                                 // return primary/default viewport. This can never be NULL.

    // Background/Foreground Draw Lists
    GHUI_API GHDrawList*   GetBackgroundDrawList();                                            // this draw list will be the first rendered one. Useful to quickly draw shapes/text behind ghui contents.
    GHUI_API GHDrawList*   GetForegroundDrawList();                                            // this draw list will be the last rendered one. Useful to quickly draw shapes/text over ghui contents.

    // Miscellaneous Utilities
    GHUI_API bool          IsRectVisible(const GHVec2& size);                                  // test if rectangle (of given size, starting from cursor position) is visible / not clipped.
    GHUI_API bool          IsRectVisible(const GHVec2& rect_min, const GHVec2& rect_max);      // test if rectangle (in screen space) is visible / not clipped. to perform coarse clipping on user's side.
    GHUI_API double        GetTime();                                                          // get global ghui time. incremented by io.DeltaTime every frame.
    GHUI_API int           GetFrameCount();                                                    // get global ghui frame count. incremented by 1 every frame.
    GHUI_API GHDrawListSharedData* GetDrawListSharedData();                                    // you may use this when creating your own GHDrawList instances.
    GHUI_API const char*   GetStyleColorName(GHUICol idx);                                    // get a string corresponding to the enum value (for display, saving, etc.).
    GHUI_API void          SetStateStorage(GHUIStorage* storage);                             // replace current form storage with our own (if you want to manipulate it yourself, typically clear subsection of it)
    GHUI_API GHUIStorage* GetStateStorage();

    // Text Utilities
    GHUI_API GHVec2        CalcTextSize(const char* text, const char* text_end = NULL, bool hide_text_after_double_hash = false, float wrap_width = -1.0f);

    // Color Utilities
    GHUI_API GHVec4        ColorConvertU32ToFloat4(GHU32 in);
    GHUI_API GHU32         ColorConvertFloat4ToU32(const GHVec4& in);
    GHUI_API void          ColorConvertRGBtoHSV(float r, float g, float b, float& out_h, float& out_s, float& out_v);
    GHUI_API void          ColorConvertHSVtoRGB(float h, float s, float v, float& out_r, float& out_g, float& out_b);

    // Inputs Utilities: Keyboard/Mouse/Gamepad
    // - the GHUIKey enum contains all possible keyboard, mouse and gamepad inputs (e.g. GHUIKey_A, GHUIKey_MouseLeft, GHUIKey_GamepadDpadUp...).
    // - before v1.87, we used GHUIKey to carry native/user indices as defined by each backends. About use of those legacy GHUIKey values:
    //  - without GHUI_DISABLE_OBSOLETE_KEYIO (legacy support): you can still use your legacy native/user indices (< 512) according to how your backend/engine stored them in io.KeysDown[], but need to cast them to GHUIKey.
    //  - with    GHUI_DISABLE_OBSOLETE_KEYIO (this is the way forward): any use of GHUIKey will assert with key < 512. GetKeyIndex() is pass-through and therefore deprecated (gone if GHUI_DISABLE_OBSOLETE_KEYIO is defined).
    GHUI_API bool          IsKeyDown(GHUIKey key);                                            // is key being held.
    GHUI_API bool          IsKeyPressed(GHUIKey key, bool repeat = true);                     // was key pressed (went from !Down to Down)? if repeat=true, uses io.KeyRepeatDelay / KeyRepeatRate
    GHUI_API bool          IsKeyReleased(GHUIKey key);                                        // was key released (went from Down to !Down)?
    GHUI_API bool          IsKeyChordPressed(GHUIKeyChord key_chord);                         // was key chord (mods + key) pressed, e.g. you can pass 'GHUIMod_Ctrl | GHUIKey_S' as a key-chord. This doesn't do any routing or focus check, please consider using Shortcut() function instead.
    GHUI_API int           GetKeyPressedAmount(GHUIKey key, float repeat_delay, float rate);  // uses provided repeat rate/delay. return a count, most often 0 or 1 but might be >1 if RepeatRate is small enough that DeltaTime > RepeatRate
    GHUI_API const char*   GetKeyName(GHUIKey key);                                           // [DEBUG] returns English name of the key. Those names a provided for debugging purpose and are not meant to be saved persistently not compared.
    GHUI_API void          SetNextFrameWantCaptureKeyboard(bool want_capture_keyboard);        // Override io.WantCaptureKeyboard flag next frame (said flag is left for your application to handle, typically when true it instructs your app to ignore inputs). e.g. force capture keyboard when your widget is being hovered. This is equivalent to setting "io.WantCaptureKeyboard = want_capture_keyboard"; after the next NewFrame() call.

    // Inputs Utilities: Mouse specific
    // - To refer to a mouse button, you may use named enums in your code e.g. GHUIMouseButton_Left, GHUIMouseButton_Right.
    // - You can also use regular integer: it is forever guaranteed that 0=Left, 1=Right, 2=Middle.
    // - Dragging operations are only reported after mouse has moved a certain distance away from the initial clicking position (see 'lock_threshold' and 'io.MouseDraggingThreshold')
    GHUI_API bool          IsMouseDown(GHUIMouseButton button);                               // is mouse button held?
    GHUI_API bool          IsMouseClicked(GHUIMouseButton button, bool repeat = false);       // did mouse button clicked? (went from !Down to Down). Same as GetMouseClickedCount() == 1.
    GHUI_API bool          IsMouseReleased(GHUIMouseButton button);                           // did mouse button released? (went from Down to !Down)
    GHUI_API bool          IsMouseDoubleClicked(GHUIMouseButton button);                      // did mouse button double-clicked? Same as GetMouseClickedCount() == 2. (note that a double-click will also report IsMouseClicked() == true)
    GHUI_API int           GetMouseClickedCount(GHUIMouseButton button);                      // return the number of successive mouse-clicks at the time where a click happen (otherwise 0).
    GHUI_API bool          IsMouseHoveringRect(const GHVec2& r_min, const GHVec2& r_max, bool clip = true);// is mouse hovering given bounding rect (in screen space). clipped by current clipping settings, but disregarding of other consideration of focus/form ordering/popup-block.
    GHUI_API bool          IsMousePosValid(const GHVec2* mouse_pos = NULL);                    // by convention we use (-FLT_MAX,-FLT_MAX) to denote that there is no mouse available
    GHUI_API bool          IsAnyMouseDown();                                                   // [WILL OBSOLETE] is any mouse button held? This was designed for backends, but prefer having backend maintain a mask of held mouse buttons, because upcoming input queue system will make this invalid.
    GHUI_API GHVec2        GetMousePos();                                                      // shortcut to GHUI::GetIO().MousePos provided by user, to be consistent with other calls
    GHUI_API GHVec2        GetMousePosOnOpeningCurrentPopup();                                 // retrieve mouse position at the time of opening popup we have BeginPopup() into (helper to avoid user backing that value themselves)
    GHUI_API bool          IsMouseDragging(GHUIMouseButton button, float lock_threshold = -1.0f);         // is mouse dragging? (if lock_threshold < -1.0f, uses io.MouseDraggingThreshold)
    GHUI_API GHVec2        GetMouseDragDelta(GHUIMouseButton button = 0, float lock_threshold = -1.0f);   // return the delta from the initial clicking position while the mouse button is pressed or was just released. This is locked and return 0.0f until the mouse moves past a distance threshold at least once (if lock_threshold < -1.0f, uses io.MouseDraggingThreshold)
    GHUI_API void          ResetMouseDragDelta(GHUIMouseButton button = 0);                   //
    GHUI_API GHUIMouseCursor GetMouseCursor();                                                // get desired mouse cursor shape. Important: reset in GHUI::NewFrame(), this is updated during the frame. valid before Render(). If you use software rendering by setting io.MouseDrawCursor GHUI will render those for you
    GHUI_API void          SetMouseCursor(GHUIMouseCursor cursor_type);                       // set desired mouse cursor shape
    GHUI_API void          SetNextFrameWantCaptureMouse(bool want_capture_mouse);              // Override io.WantCaptureMouse flag next frame (said flag is left for your application to handle, typical when true it instucts your app to ignore inputs). This is equivalent to setting "io.WantCaptureMouse = want_capture_mouse;" after the next NewFrame() call.

    // Clipboard Utilities
    // - Also see the LogToClipboard() function to capture GUI into clipboard, or easily output text data to the clipboard.
    GHUI_API const char*   GetClipboardText();
    GHUI_API void          SetClipboardText(const char* text);

    // Settings/.Ini Utilities
    // - The disk functions are automatically called if io.IniFilename != NULL (default is "ghui.ini").
    // - Set io.IniFilename to NULL to load/save manually. Read io.WantSaveIniSettings description about handling .ini saving manually.
    // - Important: default value "ghui.ini" is relative to current working dir! Most apps will want to lock this to an absolute path (e.g. same path as executables).
    GHUI_API void          LoadIniSettingsFromDisk(const char* ini_filename);                  // call after CreateContext() and before the first call to NewFrame(). NewFrame() automatically calls LoadIniSettingsFromDisk(io.IniFilename).
    GHUI_API void          LoadIniSettingsFromMemory(const char* ini_data, size_t ini_size=0); // call after CreateContext() and before the first call to NewFrame() to provide .ini data from your own data source.
    GHUI_API void          SaveIniSettingsToDisk(const char* ini_filename);                    // this is automatically called (if io.IniFilename is not empty) a few seconds after any modification that should be reflected in the .ini file (and also by DestroyContext).
    GHUI_API const char*   SaveIniSettingsToMemory(size_t* out_ini_size = NULL);               // return a zero-terminated string with the .ini data which you can save by your own mean. call when io.WantSaveIniSettings is set, then save data by your own mean and clear io.WantSaveIniSettings.

    // Debug Utilities
    GHUI_API void          DebugTextEncoding(const char* text);
    GHUI_API bool          DebugCheckVersionAndDataLayout(const char* version_str, size_t sz_io, size_t sz_style, size_t sz_vec2, size_t sz_vec4, size_t sz_drawvert, size_t sz_drawidx); // This is called by GHUI_CHECKVERSION() macro.

    // Memory Allocators
    // - Those functions are not reliant on the current context.
    // - DLL users: heaps and globals are not shared across DLL boundaries! You will need to call SetCurrentContext() + SetAllocatorFunctions()
    //   for each static/DLL boundary you are calling from. Read "Context and Memory Allocators" section of ghui.cpp for more details.
    GHUI_API void          SetAllocatorFunctions(GHUIMemAllocFunc alloc_func, GHUIMemFreeFunc free_func, void* user_data = NULL);
    GHUI_API void          GetAllocatorFunctions(GHUIMemAllocFunc* p_alloc_func, GHUIMemFreeFunc* p_free_func, void** p_user_data);
    GHUI_API void*         MemAlloc(size_t size);
    GHUI_API void          MemFree(void* ptr);

} // namespace GHUI

//-----------------------------------------------------------------------------
// [SECTION] Flags & Enumerations
//-----------------------------------------------------------------------------

// Flags for GHUI::Begin()
// (Those are per-form flags. There are shared flags in GHUIIO: io.ConfigFormsResizeFromEdges and io.ConfigFormsMoveFromTitleBarOnly)
enum GHUIFormFlags_
{
    GHUIFormFlags_None                   = 0,
    GHUIFormFlags_NoTitleBar             = 1 << 0,   // Disable title-bar
    GHUIFormFlags_NoResize               = 1 << 1,   // Disable user resizing with the lower-right grip
    GHUIFormFlags_NoMove                 = 1 << 2,   // Disable user moving the form
    GHUIFormFlags_NoScrollbar            = 1 << 3,   // Disable scrollbars (form can still scroll with mouse or programmatically)
    GHUIFormFlags_NoScrollWithMouse      = 1 << 4,   // Disable user vertically scrolling with mouse wheel. On child form, mouse wheel will be forwarded to the parent unless NoScrollbar is also set.
    GHUIFormFlags_NoMinimization             = 1 << 5,   // Disable user collapsing form by double-clicking on it. Also referred to as Form Menu Button (e.g. within a docking node).
    GHUIFormFlags_AlwaysAutoResize       = 1 << 6,   // Resize every form to its content every frame
    GHUIFormFlags_NoBackground           = 1 << 7,   // Disable drawing background color (FormBg, etc.) and outside border. Similar as using SetNextFormBgAlpha(0.0f).
    GHUIFormFlags_NoSavedSettings        = 1 << 8,   // Never load/save settings in .ini file
    GHUIFormFlags_NoMouseInputs          = 1 << 9,   // Disable catching mouse, hovering test with pass through.
    GHUIFormFlags_MenuBar                = 1 << 10,  // Has a menu-bar
    GHUIFormFlags_HorizontalScrollbar    = 1 << 11,  // Allow horizontal scrollbar to appear (off by default). You may use SetNextFormContentSize(GHVec2(width,0.0f)); prior to calling Begin() to specify width. Read code in ghui_demo in the "Horizontal Scrolling" section.
    GHUIFormFlags_NoFocusOnAppearing     = 1 << 12,  // Disable taking focus when transitioning from hidden to visible state
    GHUIFormFlags_NoBringToFrontOnFocus  = 1 << 13,  // Disable bringing form to front when taking focus (e.g. clicking on it or programmatically giving it focus)
    GHUIFormFlags_AlwaysVerticalScrollbar= 1 << 14,  // Always show vertical scrollbar (even if ContentSize.y < Size.y)
    GHUIFormFlags_AlwaysHorizontalScrollbar=1<< 15,  // Always show horizontal scrollbar (even if ContentSize.x < Size.x)
    GHUIFormFlags_NoNavInputs            = 1 << 16,  // No gamepad/keyboard navigation within the form
    GHUIFormFlags_NoNavFocus             = 1 << 17,  // No focusing toward this form with gamepad/keyboard navigation (e.g. skipped by CTRL+TAB)
    GHUIFormFlags_UnsavedDocument        = 1 << 18,  // Display a dot next to the title. When used in a tab/docking context, tab is selected when clicking the X + closure is not assumed (will wait for user to stop submitting the tab). Otherwise closure is assumed when pressing the X, so if you keep submitting the tab may reappear at end of tab bar.
    GHUIFormFlags_DragScrollEnabled      = 1 << 19,  // Enable scrolling the form by dragging the mouse (like middle-mouse drag). Per-form setting.
    GHUIFormFlags_NoNav                  = GHUIFormFlags_NoNavInputs | GHUIFormFlags_NoNavFocus,
    GHUIFormFlags_NoDecoration           = GHUIFormFlags_NoTitleBar | GHUIFormFlags_NoResize | GHUIFormFlags_NoScrollbar | GHUIFormFlags_NoMinimization,
    GHUIFormFlags_NoInputs               = GHUIFormFlags_NoMouseInputs | GHUIFormFlags_NoNavInputs | GHUIFormFlags_NoNavFocus,

    // [Internal]
    GHUIFormFlags_NavFlattened           = 1 << 23,  // [BETA] On child form: allow gamepad/keyboard navigation to cross over parent border to this child or between sibling child forms.
    GHUIFormFlags_ChildForm            = 1 << 24,  // Don't use! For internal use by BeginChild()
    GHUIFormFlags_Tooltip                = 1 << 25,  // Don't use! For internal use by BeginTooltip()
    GHUIFormFlags_Popup                  = 1 << 26,  // Don't use! For internal use by BeginPopup()
    GHUIFormFlags_Modal                  = 1 << 27,  // Don't use! For internal use by BeginPopupModal()
    GHUIFormFlags_ChildMenu              = 1 << 28,  // Don't use! For internal use by BeginMenu()

    // Obsolete names
#ifndef GHUI_DISABLE_OBSOLETE_FUNCTIONS
    GHUIFormFlags_AlwaysUseFormPadding = 1 << 30,  // Obsoleted in 1.90: Use GHUIChildFlags_AlwaysUseFormPadding in BeginChild() call.
#endif
};

// Flags for GHUI::BeginChild()
// (Legacy: bot 0 must always correspond to GHUIChildFlags_Border to be backward compatible with old API using 'bool border = false'.
// About using AutoResizeX/AutoResizeY flags:
// - May be combined with SetNextFormSizeConstraints() to set a min/max size for each axis (see "Demo->Child->Auto-resize with Constraints").
// - Size measurement for a given axis is only performed when the child form is within visible boundaries, or is just appearing.
//   - This allows BeginChild() to return false when not within boundaries (e.g. when scrolling), which is more optimal. BUT it won't update its auto-size while clipped.
//     While not perfect, it is a better default behavior as the always-on performance gain is more valuable than the occasional "resizing after becoming visible again" glitch.
//   - You may also use GHUIChildFlags_AlwaysAutoResize to force an update even when child form is not in view.
//     HOWEVER PLEASE UNDERSTAND THAT DOING SO WILL PREVENT BeginChild() FROM EVER RETURNING FALSE, disabling benefits of coarse clipping.
enum GHUIChildFlags_
{
    GHUIChildFlags_None                    = 0,
    GHUIChildFlags_Border                  = 1 << 0,   // Show an outer border and enable FormPadding. (Important: this is always == 1 == true for legacy reason)
    GHUIChildFlags_AlwaysUseFormPadding  = 1 << 1,   // Pad with style.FormPadding even if no border are drawn (no padding by default for non-bordered child forms because it makes more sense)
    GHUIChildFlags_ResizeX                 = 1 << 2,   // Allow resize from right border (layout direction). Enable .ini saving (unless GHUIFormFlags_NoSavedSettings passed to form flags)
    GHUIChildFlags_ResizeY                 = 1 << 3,   // Allow resize from bottom border (layout direction). "
    GHUIChildFlags_AutoResizeX             = 1 << 4,   // Enable auto-resizing width. Read "IMPORTANT: Size measurement" details above.
    GHUIChildFlags_AutoResizeY             = 1 << 5,   // Enable auto-resizing height. Read "IMPORTANT: Size measurement" details above.
    GHUIChildFlags_AlwaysAutoResize        = 1 << 6,   // Combined with AutoResizeX/AutoResizeY. Always measure size even when child is hidden, always return true, always disable clipping optimization! NOT RECOMMENDED.
    GHUIChildFlags_FrameStyle              = 1 << 7,   // Style the child form like a framed item: use FrameBg, FrameRounding, FrameBorderSize, FramePadding instead of ChildBg, ChildRounding, ChildBorderSize, FormPadding.
};

// Flags for GHUI::InputText()
// (Those are per-item flags. There are shared flags in GHUIIO: io.ConfigInputTextCursorBlink and io.ConfigInputTextEnterKeepActive)
enum GHUIInputTextFlags_
{
    GHUIInputTextFlags_None                = 0,
    GHUIInputTextFlags_CharsDecimal        = 1 << 0,   // Allow 0123456789.+-*/
    GHUIInputTextFlags_CharsHexadecimal    = 1 << 1,   // Allow 0123456789ABCDEFabcdef
    GHUIInputTextFlags_CharsUppercase      = 1 << 2,   // Turn a..z into A..Z
    GHUIInputTextFlags_CharsNoBlank        = 1 << 3,   // Filter out spaces, tabs
    GHUIInputTextFlags_AutoSelectAll       = 1 << 4,   // Select entire text when first taking mouse focus
    GHUIInputTextFlags_EnterReturnsTrue    = 1 << 5,   // Return 'true' when Enter is pressed (as opposed to every time the value was modified). Consider looking at the IsItemDeactivatedAfterEdit() function.
    GHUIInputTextFlags_CallbackCompletion  = 1 << 6,   // Callback on pressing TAB (for completion handling)
    GHUIInputTextFlags_CallbackHistory     = 1 << 7,   // Callback on pressing Up/Down arrows (for history handling)
    GHUIInputTextFlags_CallbackAlways      = 1 << 8,   // Callback on each iteration. User code may query cursor position, modify text buffer.
    GHUIInputTextFlags_CallbackCharFilter  = 1 << 9,   // Callback on character inputs to replace or discard them. Modify 'EventChar' to replace or discard, or return 1 in callback to discard.
    GHUIInputTextFlags_AllowTabInput       = 1 << 10,  // Pressing TAB input a '\t' character into the text field
    GHUIInputTextFlags_CtrlEnterForNewLine = 1 << 11,  // In multi-line mode, unfocus with Enter, add new line with Ctrl+Enter (default is opposite: unfocus with Ctrl+Enter, add line with Enter).
    GHUIInputTextFlags_NoHorizontalScroll  = 1 << 12,  // Disable following the cursor horizontally
    GHUIInputTextFlags_AlwaysOverwrite     = 1 << 13,  // Overwrite mode
    GHUIInputTextFlags_ReadOnly            = 1 << 14,  // Read-only mode
    GHUIInputTextFlags_Password            = 1 << 15,  // Password mode, display all characters as '*'
    GHUIInputTextFlags_NoUndoRedo          = 1 << 16,  // Disable undo/redo. Note that input text owns the text data while active, if you want to provide your own undo/redo stack you need e.g. to call ClearActiveID().
    GHUIInputTextFlags_CharsScientific     = 1 << 17,  // Allow 0123456789.+-*/eE (Scientific notation input)
    GHUIInputTextFlags_CallbackResize      = 1 << 18,  // Callback on buffer capacity changes request (beyond 'buf_size' parameter value), allowing the string to grow. Notify when the string wants to be resized (for string types which hold a cache of their Size). You will be provided a new BufSize in the callback and NEED to honor it. (see misc/cpp/ghui_stdlib.h for an example of using this)
    GHUIInputTextFlags_CallbackEdit        = 1 << 19,  // Callback on any edit (note that InputText() already returns true on edit, the callback is useful mainly to manipulate the underlying buffer while focus is active)
    GHUIInputTextFlags_EscapeClearsAll     = 1 << 20,  // Escape key clears content if not empty, and deactivate otherwise (contrast to default behavior of Escape to revert)
    GHUIInputTextFlags_NoLabelText         = 1 << 21,  // Hide attached labels
    
    // Obsolete names
    //GHUIInputTextFlags_AlwaysInsertMode  = GHUIInputTextFlags_AlwaysOverwrite   // [renamed in 1.82] name was not matching behavior
};

// Flags for GHUI::TreeNodeEx(), GHUI::CollapsingHeader*()
enum GHUITreeNodeFlags_
{
    GHUITreeNodeFlags_None                 = 0,
    GHUITreeNodeFlags_Selected             = 1 << 0,   // Draw as selected
    GHUITreeNodeFlags_Framed               = 1 << 1,   // Draw frame with background (e.g. for CollapsingHeader)
    GHUITreeNodeFlags_AllowOverlap         = 1 << 2,   // Hit testing to allow subsequent widgets to overlap this one
    GHUITreeNodeFlags_NoTreePushOnOpen     = 1 << 3,   // Don't do a TreePush() when open (e.g. for CollapsingHeader) = no extra indent nor pushing on ID stack
    GHUITreeNodeFlags_NoAutoOpenOnLog      = 1 << 4,   // Don't automatically and temporarily open node when Logging is active (by default logging will automatically open tree nodes)
    GHUITreeNodeFlags_DefaultOpen          = 1 << 5,   // Default node to be open
    GHUITreeNodeFlags_OpenOnDoubleClick    = 1 << 6,   // Need double-click to open node
    GHUITreeNodeFlags_OpenOnArrow          = 1 << 7,   // Only open when clicking on the arrow part. If GHUITreeNodeFlags_OpenOnDoubleClick is also set, single-click arrow or double-click all box to open.
    GHUITreeNodeFlags_Leaf                 = 1 << 8,   // No collapsing, no arrow (use as a convenience for leaf nodes).
    GHUITreeNodeFlags_Bullet               = 1 << 9,   // Display a bullet instead of arrow. IMPORTANT: node can still be marked open/close if you don't set the _Leaf flag!
    GHUITreeNodeFlags_FramePadding         = 1 << 10,  // Use FramePadding (even for an unframed text node) to vertically align text baseline to regular widget height. Equivalent to calling AlignTextToFramePadding().
    GHUITreeNodeFlags_SpanAvailWidth       = 1 << 11,  // Extend hit box to the right-most edge, even if not framed. This is not the default in order to allow adding other items on the same line. In the future we may refactor the hit system to be front-to-back, allowing natural overlaps and then this can become the default.
    GHUITreeNodeFlags_SpanFullWidth        = 1 << 12,  // Extend hit box to the left-most and right-most edges (bypass the indented area).
    GHUITreeNodeFlags_SpanAllColumns       = 1 << 13,  // Frame will span all columns of its container table (text will still fit in current column)
    GHUITreeNodeFlags_NavLeftJumpsBackHere = 1 << 14,  // (WIP) Nav: left direction may move to this TreeNode() from any of its child (items submitted between TreeNode and TreePop)
    //GHUITreeNodeFlags_NoScrollOnOpen     = 1 << 14,  // FIXME: TODO: Disable automatic scroll on TreePop() if node got just open and contents is not visible
    GHUITreeNodeFlags_CollapsingHeader     = GHUITreeNodeFlags_Framed | GHUITreeNodeFlags_NoTreePushOnOpen | GHUITreeNodeFlags_NoAutoOpenOnLog,

#ifndef GHUI_DISABLE_OBSOLETE_FUNCTIONS
    GHUITreeNodeFlags_AllowItemOverlap     = GHUITreeNodeFlags_AllowOverlap,  // Renamed in 1.89.7
#endif
};

// Flags for OpenPopup*(), BeginPopupContext*(), IsPopupOpen() functions.
// - To be backward compatible with older API which took an 'int mouse_button = 1' argument, we need to treat
//   small flags values as a mouse button index, so we encode the mouse button in the first few bits of the flags.
//   It is therefore guaranteed to be legal to pass a mouse button index in GHUIPopupFlags.
// - For the same reason, we exceptionally default the GHUIPopupFlags argument of BeginPopupContextXXX functions to 1 instead of 0.
//   IMPORTANT: because the default parameter is 1 (==GHUIPopupFlags_MouseButtonRight), if you rely on the default parameter
//   and want to use another flag, you need to pass in the GHUIPopupFlags_MouseButtonRight flag explicitly.
// - Multiple buttons currently cannot be combined/or-ed in those functions (we could allow it later).
enum GHUIPopupFlags_
{
    GHUIPopupFlags_None                    = 0,
    GHUIPopupFlags_MouseButtonLeft         = 0,        // For BeginPopupContext*(): open on Left Mouse release. Guaranteed to always be == 0 (same as GHUIMouseButton_Left)
    GHUIPopupFlags_MouseButtonRight        = 1,        // For BeginPopupContext*(): open on Right Mouse release. Guaranteed to always be == 1 (same as GHUIMouseButton_Right)
    GHUIPopupFlags_MouseButtonMiddle       = 2,        // For BeginPopupContext*(): open on Middle Mouse release. Guaranteed to always be == 2 (same as GHUIMouseButton_Middle)
    GHUIPopupFlags_MouseButtonMask_        = 0x1F,
    GHUIPopupFlags_MouseButtonDefault_     = 1,
    GHUIPopupFlags_NoOpenOverExistingPopup = 1 << 5,   // For OpenPopup*(), BeginPopupContext*(): don't open if there's already a popup at the same level of the popup stack
    GHUIPopupFlags_NoOpenOverItems         = 1 << 6,   // For BeginPopupContextForm(): don't return true when hovering items, only when hovering empty space
    GHUIPopupFlags_AnyPopupId              = 1 << 7,   // For IsPopupOpen(): ignore the GHUIID parameter and test for any popup.
    GHUIPopupFlags_AnyPopupLevel           = 1 << 8,   // For IsPopupOpen(): search/test at any level of the popup stack (default test in the current level)
    GHUIPopupFlags_AnyPopup                = GHUIPopupFlags_AnyPopupId | GHUIPopupFlags_AnyPopupLevel,
};

// Flags for GHUI::Selectable()
enum GHUISelectableFlags_
{
    GHUISelectableFlags_None               = 0,
    GHUISelectableFlags_DontClosePopups    = 1 << 0,   // Clicking this doesn't close parent popup form
    GHUISelectableFlags_SpanAllColumns     = 1 << 1,   // Frame will span all columns of its container table (text will still fit in current column)
    GHUISelectableFlags_AllowDoubleClick   = 1 << 2,   // Generate press events on double clicks too
    GHUISelectableFlags_Disabled           = 1 << 3,   // Cannot be selected, display grayed out text
    GHUISelectableFlags_AllowOverlap       = 1 << 4,   // (WIP) Hit testing to allow subsequent widgets to overlap this one

#ifndef GHUI_DISABLE_OBSOLETE_FUNCTIONS
    GHUISelectableFlags_AllowItemOverlap   = GHUISelectableFlags_AllowOverlap,  // Renamed in 1.89.7
#endif
};

// Flags for GHUI::BeginCombo()
enum GHUIComboFlags_
{
    GHUIComboFlags_None                    = 0,
    GHUIComboFlags_PopupAlignLeft          = 1 << 0,   // Align the popup toward the left by default
    GHUIComboFlags_HeightSmall             = 1 << 1,   // Max ~4 items visible. Tip: If you want your combo popup to be a specific size you can use SetNextFormSizeConstraints() prior to calling BeginCombo()
    GHUIComboFlags_HeightRegular           = 1 << 2,   // Max ~8 items visible (default)
    GHUIComboFlags_HeightLarge             = 1 << 3,   // Max ~20 items visible
    GHUIComboFlags_HeightLargest           = 1 << 4,   // As many fitting items as possible
    GHUIComboFlags_NoArrowButton           = 1 << 5,   // Display on the preview box without the square arrow button
    GHUIComboFlags_NoPreview               = 1 << 6,   // Display only a square arrow button
    GHUIComboFlags_WidthFitPreview         = 1 << 7,   // Width dynamically calculated from preview contents
    GHUIComboFlags_HeightMask_             = GHUIComboFlags_HeightSmall | GHUIComboFlags_HeightRegular | GHUIComboFlags_HeightLarge | GHUIComboFlags_HeightLargest,
};

// Flags for GHUI::BeginTabBar()
enum GHUITabBarFlags_
{
    GHUITabBarFlags_None                           = 0,
    GHUITabBarFlags_Reorderable                    = 1 << 0,   // Allow manually dragging tabs to re-order them + New tabs are appended at the end of list
    GHUITabBarFlags_AutoSelectNewTabs              = 1 << 1,   // Automatically select new tabs when they appear
    GHUITabBarFlags_TabListPopupButton             = 1 << 2,   // Disable buttons to open the tab list popup
    GHUITabBarFlags_NoCloseWithMiddleMouseButton   = 1 << 3,   // Disable behavior of closing tabs (that are submitted with p_open != NULL) with middle mouse button. You can still repro this behavior on user's side with if (IsItemHovered() && IsMouseClicked(2)) *p_open = false.
    GHUITabBarFlags_NoTabListScrollingButtons      = 1 << 4,   // Disable scrolling buttons (apply when fitting policy is GHUITabBarFlags_FittingPolicyScroll)
    GHUITabBarFlags_NoTooltip                      = 1 << 5,   // Disable tooltips when hovering a tab
    GHUITabBarFlags_FittingPolicyResizeDown        = 1 << 6,   // Resize tabs when they don't fit
    GHUITabBarFlags_FittingPolicyScroll            = 1 << 7,   // Add scroll buttons when tabs don't fit
    GHUITabBarFlags_FittingPolicyMask_             = GHUITabBarFlags_FittingPolicyResizeDown | GHUITabBarFlags_FittingPolicyScroll,
    GHUITabBarFlags_FittingPolicyDefault_          = GHUITabBarFlags_FittingPolicyResizeDown,
};

// Flags for GHUI::BeginTabItem()
enum GHUITabItemFlags_
{
    GHUITabItemFlags_None                          = 0,
    GHUITabItemFlags_UnsavedDocument               = 1 << 0,   // Display a dot next to the title + tab is selected when clicking the X + closure is not assumed (will wait for user to stop submitting the tab). Otherwise closure is assumed when pressing the X, so if you keep submitting the tab may reappear at end of tab bar.
    GHUITabItemFlags_SetSelected                   = 1 << 1,   // Trigger flag to programmatically make the tab selected when calling BeginTabItem()
    GHUITabItemFlags_NoCloseWithMiddleMouseButton  = 1 << 2,   // Disable behavior of closing tabs (that are submitted with p_open != NULL) with middle mouse button. You can still repro this behavior on user's side with if (IsItemHovered() && IsMouseClicked(2)) *p_open = false.
    GHUITabItemFlags_NoPushId                      = 1 << 3,   // Don't call PushID(tab->ID)/PopID() on BeginTabItem()/EndTabItem()
    GHUITabItemFlags_NoTooltip                     = 1 << 4,   // Disable tooltip for the given tab
    GHUITabItemFlags_NoReorder                     = 1 << 5,   // Disable reordering this tab or having another tab cross over this tab
    GHUITabItemFlags_Leading                       = 1 << 6,   // Enforce the tab position to the left of the tab bar (after the tab list popup button)
    GHUITabItemFlags_Trailing                      = 1 << 7,   // Enforce the tab position to the right of the tab bar (before the scrolling buttons)
};

// Flags for GHUI::BeginTable()
// - Important! Sizing policies have complex and subtle side effects, much more so than you would expect.
//   Read comments/demos carefully + experiment with live demos to get acquainted with them.
// - The DEFAULT sizing policies are:
//    - Default to GHUITableFlags_SizingFixedFit    if ScrollX is on, or if host form has GHUIFormFlags_AlwaysAutoResize.
//    - Default to GHUITableFlags_SizingStretchSame if ScrollX is off.
// - When ScrollX is off:
//    - Table defaults to GHUITableFlags_SizingStretchSame -> all Columns defaults to GHUITableColumnFlags_WidthStretch with same weight.
//    - Columns sizing policy allowed: Stretch (default), Fixed/Auto.
//    - Fixed Columns (if any) will generally obtain their requested width (unless the table cannot fit them all).
//    - Stretch Columns will share the remaining width according to their respective weight.
//    - Mixed Fixed/Stretch columns is possible but has various side-effects on resizing behaviors.
//      The typical use of mixing sizing policies is: any number of LEADING Fixed columns, followed by one or two TRAILING Stretch columns.
//      (this is because the visible order of columns have subtle but necessary effects on how they react to manual resizing).
// - When ScrollX is on:
//    - Table defaults to GHUITableFlags_SizingFixedFit -> all Columns defaults to GHUITableColumnFlags_WidthFixed
//    - Columns sizing policy allowed: Fixed/Auto mostly.
//    - Fixed Columns can be enlarged as needed. Table will show a horizontal scrollbar if needed.
//    - When using auto-resizing (non-resizable) fixed columns, querying the content width to use item right-alignment e.g. SetNextItemWidth(-FLT_MIN) doesn't make sense, would create a feedback loop.
//    - Using Stretch columns OFTEN DOES NOT MAKE SENSE if ScrollX is on, UNLESS you have specified a value for 'inner_width' in BeginTable().
//      If you specify a value for 'inner_width' then effectively the scrolling space is known and Stretch or mixed Fixed/Stretch columns become meaningful again.
// - Read on documentation at the top of ghui_tables.cpp for details.
enum GHUITableFlags_
{
    // Features
    GHUITableFlags_None                       = 0,
    GHUITableFlags_Resizable                  = 1 << 0,   // Enable resizing columns.
    GHUITableFlags_Reorderable                = 1 << 1,   // Enable reordering columns in header row (need calling TableSetupColumn() + TableHeadersRow() to display headers)
    GHUITableFlags_Hideable                   = 1 << 2,   // Enable hiding/disabling columns in context menu.
    GHUITableFlags_Sortable                   = 1 << 3,   // Enable sorting. Call TableGetSortSpecs() to obtain sort specs. Also see GHUITableFlags_SortMulti and GHUITableFlags_SortTristate.
    GHUITableFlags_NoSavedSettings            = 1 << 4,   // Disable persisting columns order, width and sort settings in the .ini file.
    GHUITableFlags_ContextMenuInBody          = 1 << 5,   // Right-click on columns body/contents will display table context menu. By default it is available in TableHeadersRow().
    // Decorations
    GHUITableFlags_RowBg                      = 1 << 6,   // Set each RowBg color with GHUICol_TableRowBg or GHUICol_TableRowBgAlt (equivalent of calling TableSetBgColor with GHUITableBgFlags_RowBg0 on each row manually)
    GHUITableFlags_BordersInnerH              = 1 << 7,   // Draw horizontal borders between rows.
    GHUITableFlags_BordersOuterH              = 1 << 8,   // Draw horizontal borders at the top and bottom.
    GHUITableFlags_BordersInnerV              = 1 << 9,   // Draw vertical borders between columns.
    GHUITableFlags_BordersOuterV              = 1 << 10,  // Draw vertical borders on the left and right sides.
    GHUITableFlags_BordersH                   = GHUITableFlags_BordersInnerH | GHUITableFlags_BordersOuterH, // Draw horizontal borders.
    GHUITableFlags_BordersV                   = GHUITableFlags_BordersInnerV | GHUITableFlags_BordersOuterV, // Draw vertical borders.
    GHUITableFlags_BordersInner               = GHUITableFlags_BordersInnerV | GHUITableFlags_BordersInnerH, // Draw inner borders.
    GHUITableFlags_BordersOuter               = GHUITableFlags_BordersOuterV | GHUITableFlags_BordersOuterH, // Draw outer borders.
    GHUITableFlags_Borders                    = GHUITableFlags_BordersInner | GHUITableFlags_BordersOuter,   // Draw all borders.
    GHUITableFlags_NoBordersInBody            = 1 << 11,  // [ALPHA] Disable vertical borders in columns Body (borders will always appear in Headers). -> May move to style
    GHUITableFlags_NoBordersInBodyUntilResize = 1 << 12,  // [ALPHA] Disable vertical borders in columns Body until hovered for resize (borders will always appear in Headers). -> May move to style
    // Sizing Policy (read above for defaults)
    GHUITableFlags_SizingFixedFit             = 1 << 13,  // Columns default to _WidthFixed or _WidthAuto (if resizable or not resizable), matching contents width.
    GHUITableFlags_SizingFixedSame            = 2 << 13,  // Columns default to _WidthFixed or _WidthAuto (if resizable or not resizable), matching the maximum contents width of all columns. Implicitly enable GHUITableFlags_NoKeepColumnsVisible.
    GHUITableFlags_SizingStretchProp          = 3 << 13,  // Columns default to _WidthStretch with default weights proportional to each columns contents widths.
    GHUITableFlags_SizingStretchSame          = 4 << 13,  // Columns default to _WidthStretch with default weights all equal, unless overridden by TableSetupColumn().
    // Sizing Extra Options
    GHUITableFlags_NoHostExtendX              = 1 << 16,  // Make outer width auto-fit to columns, overriding outer_size.x value. Only available when ScrollX/ScrollY are disabled and Stretch columns are not used.
    GHUITableFlags_NoHostExtendY              = 1 << 17,  // Make outer height stop exactly at outer_size.y (prevent auto-extending table past the limit). Only available when ScrollX/ScrollY are disabled. Data below the limit will be clipped and not visible.
    GHUITableFlags_NoKeepColumnsVisible       = 1 << 18,  // Disable keeping column always minimally visible when ScrollX is off and table gets too small. Not recommended if columns are resizable.
    GHUITableFlags_PreciseWidths              = 1 << 19,  // Disable distributing remainder width to stretched columns (width allocation on a 100-wide table with 3 columns: Without this flag: 33,33,34. With this flag: 33,33,33). With larger number of columns, resizing will appear to be less smooth.
    // Clipping
    GHUITableFlags_NoClip                     = 1 << 20,  // Disable clipping rectangle for every individual columns (reduce draw command count, items will be able to overflow into other columns). Generally incompatible with TableSetupScrollFreeze().
    // Padding
    GHUITableFlags_PadOuterX                  = 1 << 21,  // Default if BordersOuterV is on. Enable outermost padding. Generally desirable if you have headers.
    GHUITableFlags_NoPadOuterX                = 1 << 22,  // Default if BordersOuterV is off. Disable outermost padding.
    GHUITableFlags_NoPadInnerX                = 1 << 23,  // Disable inner padding between columns (double inner padding if BordersOuterV is on, single inner padding if BordersOuterV is off).
    // Scrolling
    GHUITableFlags_ScrollX                    = 1 << 24,  // Enable horizontal scrolling. Require 'outer_size' parameter of BeginTable() to specify the container size. Changes default sizing policy. Because this creates a child form, ScrollY is currently generally recommended when using ScrollX.
    GHUITableFlags_ScrollY                    = 1 << 25,  // Enable vertical scrolling. Require 'outer_size' parameter of BeginTable() to specify the container size.
    // Sorting
    GHUITableFlags_SortMulti                  = 1 << 26,  // Hold shift when clicking headers to sort on multiple column. TableGetSortSpecs() may return specs where (SpecsCount > 1).
    GHUITableFlags_SortTristate               = 1 << 27,  // Allow no sorting, disable default sorting. TableGetSortSpecs() may return specs where (SpecsCount == 0).
    // Miscellaneous
    GHUITableFlags_HighlightHoveredColumn     = 1 << 28,  // Highlight column headers when hovered (may evolve into a fuller highlight)

    // [Internal] Combinations and masks
    GHUITableFlags_SizingMask_                = GHUITableFlags_SizingFixedFit | GHUITableFlags_SizingFixedSame | GHUITableFlags_SizingStretchProp | GHUITableFlags_SizingStretchSame,
};

// Flags for GHUI::TableSetupColumn()
enum GHUITableColumnFlags_
{
    // Input configuration flags
    GHUITableColumnFlags_None                  = 0,
    GHUITableColumnFlags_Disabled              = 1 << 0,   // Overriding/master disable flag: hide column, won't show in context menu (unlike calling TableSetColumnEnabled() which manipulates the user accessible state)
    GHUITableColumnFlags_DefaultHide           = 1 << 1,   // Default as a hidden/disabled column.
    GHUITableColumnFlags_DefaultSort           = 1 << 2,   // Default as a sorting column.
    GHUITableColumnFlags_WidthStretch          = 1 << 3,   // Column will stretch. Preferable with horizontal scrolling disabled (default if table sizing policy is _SizingStretchSame or _SizingStretchProp).
    GHUITableColumnFlags_WidthFixed            = 1 << 4,   // Column will not stretch. Preferable with horizontal scrolling enabled (default if table sizing policy is _SizingFixedFit and table is resizable).
    GHUITableColumnFlags_NoResize              = 1 << 5,   // Disable manual resizing.
    GHUITableColumnFlags_NoReorder             = 1 << 6,   // Disable manual reordering this column, this will also prevent other columns from crossing over this column.
    GHUITableColumnFlags_NoHide                = 1 << 7,   // Disable ability to hide/disable this column.
    GHUITableColumnFlags_NoClip                = 1 << 8,   // Disable clipping for this column (all NoClip columns will render in a same draw command).
    GHUITableColumnFlags_NoSort                = 1 << 9,   // Disable ability to sort on this field (even if GHUITableFlags_Sortable is set on the table).
    GHUITableColumnFlags_NoSortAscending       = 1 << 10,  // Disable ability to sort in the ascending direction.
    GHUITableColumnFlags_NoSortDescending      = 1 << 11,  // Disable ability to sort in the descending direction.
    GHUITableColumnFlags_NoHeaderLabel         = 1 << 12,  // TableHeadersRow() will not submit horizontal label for this column. Convenient for some small columns. Name will still appear in context menu or in angled headers.
    GHUITableColumnFlags_NoHeaderWidth         = 1 << 13,  // Disable header text width contribution to automatic column width.
    GHUITableColumnFlags_PreferSortAscending   = 1 << 14,  // Make the initial sort direction Ascending when first sorting on this column (default).
    GHUITableColumnFlags_PreferSortDescending  = 1 << 15,  // Make the initial sort direction Descending when first sorting on this column.
    GHUITableColumnFlags_IndentEnable          = 1 << 16,  // Use current Indent value when entering cell (default for column 0).
    GHUITableColumnFlags_IndentDisable         = 1 << 17,  // Ignore current Indent value when entering cell (default for columns > 0). Indentation changes _within_ the cell will still be honored.
    GHUITableColumnFlags_AngledHeader          = 1 << 18,  // TableHeadersRow() will submit an angled header row for this column. Note this will add an extra row.

    // Output status flags, read-only via TableGetColumnFlags()
    GHUITableColumnFlags_IsEnabled             = 1 << 24,  // Status: is enabled == not hidden by user/api (referred to as "Hide" in _DefaultHide and _NoHide) flags.
    GHUITableColumnFlags_IsVisible             = 1 << 25,  // Status: is visible == is enabled AND not clipped by scrolling.
    GHUITableColumnFlags_IsSorted              = 1 << 26,  // Status: is currently part of the sort specs
    GHUITableColumnFlags_IsHovered             = 1 << 27,  // Status: is hovered by mouse

    // [Internal] Combinations and masks
    GHUITableColumnFlags_WidthMask_            = GHUITableColumnFlags_WidthStretch | GHUITableColumnFlags_WidthFixed,
    GHUITableColumnFlags_IndentMask_           = GHUITableColumnFlags_IndentEnable | GHUITableColumnFlags_IndentDisable,
    GHUITableColumnFlags_StatusMask_           = GHUITableColumnFlags_IsEnabled | GHUITableColumnFlags_IsVisible | GHUITableColumnFlags_IsSorted | GHUITableColumnFlags_IsHovered,
    GHUITableColumnFlags_NoDirectResize_       = 1 << 30,  // [Internal] Disable user resizing this column directly (it may however we resized indirectly from its left edge)
};

// Flags for GHUI::TableNextRow()
enum GHUITableRowFlags_
{
    GHUITableRowFlags_None                     = 0,
    GHUITableRowFlags_Headers                  = 1 << 0,   // Identify header row (set default background color + width of its contents accounted differently for auto column width)
};

// Enum for GHUI::TableSetBgColor()
// Background colors are rendering in 3 layers:
//  - Layer 0: draw with RowBg0 color if set, otherwise draw with ColumnBg0 if set.
//  - Layer 1: draw with RowBg1 color if set, otherwise draw with ColumnBg1 if set.
//  - Layer 2: draw with CellBg color if set.
// The purpose of the two row/columns layers is to let you decide if a background color change should override or blend with the existing color.
// When using GHUITableFlags_RowBg on the table, each row has the RowBg0 color automatically set for odd/even rows.
// If you set the color of RowBg0 target, your color will override the existing RowBg0 color.
// If you set the color of RowBg1 or ColumnBg1 target, your color will blend over the RowBg0 color.
enum GHUITableBgTarget_
{
    GHUITableBgTarget_None                     = 0,
    GHUITableBgTarget_RowBg0                   = 1,        // Set row background color 0 (generally used for background, automatically set when GHUITableFlags_RowBg is used)
    GHUITableBgTarget_RowBg1                   = 2,        // Set row background color 1 (generally used for selection marking)
    GHUITableBgTarget_CellBg                   = 3,        // Set cell background color (top-most color)
};

// Flags for GHUI::IsFormFocused()
enum GHUIFocusedFlags_
{
    GHUIFocusedFlags_None                          = 0,
    GHUIFocusedFlags_ChildForms                  = 1 << 0,   // Return true if any children of the form is focused
    GHUIFocusedFlags_RootForm                    = 1 << 1,   // Test from root form (top most parent of the current hierarchy)
    GHUIFocusedFlags_AnyForm                     = 1 << 2,   // Return true if any form is focused. Important: If you are trying to tell how to dispatch your low-level inputs, do NOT use this. Use 'io.WantCaptureMouse' instead! Please read the FAQ!
    GHUIFocusedFlags_NoPopupHierarchy              = 1 << 3,   // Do not consider popup hierarchy (do not treat popup emitter as parent of popup) (when used with _ChildForms or _RootForm)
    //GHUIFocusedFlags_DockHierarchy               = 1 << 4,   // Consider docking hierarchy (treat dockspace host as parent of docked form) (when used with _ChildForms or _RootForm)
    GHUIFocusedFlags_RootAndChildForms           = GHUIFocusedFlags_RootForm | GHUIFocusedFlags_ChildForms,
};

// Flags for GHUI::IsItemHovered(), GHUI::IsFormHovered()
// Note: if you are trying to check whether your mouse should be dispatched to GHUI or to your app, you should use 'io.WantCaptureMouse' instead! Please read the FAQ!
// Note: forms with the GHUIFormFlags_NoInputs flag are ignored by IsFormHovered() calls.
enum GHUIHoveredFlags_
{
    GHUIHoveredFlags_None                          = 0,        // Return true if directly over the item/form, not obstructed by another form, not obstructed by an active popup or modal blocking inputs under them.
    GHUIHoveredFlags_ChildForms                  = 1 << 0,   // IsFormHovered() only: Return true if any children of the form is hovered
    GHUIHoveredFlags_RootForm                    = 1 << 1,   // IsFormHovered() only: Test from root form (top most parent of the current hierarchy)
    GHUIHoveredFlags_AnyForm                     = 1 << 2,   // IsFormHovered() only: Return true if any form is hovered
    GHUIHoveredFlags_NoPopupHierarchy              = 1 << 3,   // IsFormHovered() only: Do not consider popup hierarchy (do not treat popup emitter as parent of popup) (when used with _ChildForms or _RootForm)
    //GHUIHoveredFlags_DockHierarchy               = 1 << 4,   // IsFormHovered() only: Consider docking hierarchy (treat dockspace host as parent of docked form) (when used with _ChildForms or _RootForm)
    GHUIHoveredFlags_AllowWhenBlockedByPopup       = 1 << 5,   // Return true even if a popup form is normally blocking access to this item/form
    //GHUIHoveredFlags_AllowWhenBlockedByModal     = 1 << 6,   // Return true even if a modal popup form is normally blocking access to this item/form. FIXME-TODO: Unavailable yet.
    GHUIHoveredFlags_AllowWhenBlockedByActiveItem  = 1 << 7,   // Return true even if an active item is blocking access to this item/form. Useful for Drag and Drop patterns.
    GHUIHoveredFlags_AllowWhenOverlappedByItem     = 1 << 8,   // IsItemHovered() only: Return true even if the item uses AllowOverlap mode and is overlapped by another hoverable item.
    GHUIHoveredFlags_AllowWhenOverlappedByForm   = 1 << 9,   // IsItemHovered() only: Return true even if the position is obstructed or overlapped by another form.
    GHUIHoveredFlags_AllowWhenDisabled             = 1 << 10,  // IsItemHovered() only: Return true even if the item is disabled
    GHUIHoveredFlags_NoNavOverride                 = 1 << 11,  // IsItemHovered() only: Disable using gamepad/keyboard navigation state when active, always query mouse
    GHUIHoveredFlags_AllowWhenOverlapped           = GHUIHoveredFlags_AllowWhenOverlappedByItem | GHUIHoveredFlags_AllowWhenOverlappedByForm,
    GHUIHoveredFlags_RectOnly                      = GHUIHoveredFlags_AllowWhenBlockedByPopup | GHUIHoveredFlags_AllowWhenBlockedByActiveItem | GHUIHoveredFlags_AllowWhenOverlapped,
    GHUIHoveredFlags_RootAndChildForms           = GHUIHoveredFlags_RootForm | GHUIHoveredFlags_ChildForms,

    // Tooltips mode
    // - typically used in IsItemHovered() + SetTooltip() sequence.
    // - this is a shortcut to pull flags from 'style.HoverFlagsForTooltipMouse' or 'style.HoverFlagsForTooltipNav' where you can reconfigure desired behavior.
    //   e.g. 'TooltipHoveredFlagsForMouse' defaults to 'GHUIHoveredFlags_Stationary | GHUIHoveredFlags_DelayShort'.
    // - for frequently actioned or hovered items providing a tooltip, you want may to use GHUIHoveredFlags_ForTooltip (stationary + delay) so the tooltip doesn't show too often.
    // - for items which main purpose is to be hovered, or items with low affordance, or in less consistent apps, prefer no delay or shorter delay.
    GHUIHoveredFlags_ForTooltip                    = 1 << 12,  // Shortcut for standard flags when using IsItemHovered() + SetTooltip() sequence.

    // (Advanced) Mouse Hovering delays.
    // - generally you can use GHUIHoveredFlags_ForTooltip to use application-standardized flags.
    // - use those if you need specific overrides.
    GHUIHoveredFlags_Stationary                    = 1 << 13,  // Require mouse to be stationary for style.HoverStationaryDelay (~0.15 sec) _at least one time_. After this, can move on same item/form. Using the stationary test tends to reduces the need for a long delay.
    GHUIHoveredFlags_DelayNone                     = 1 << 14,  // IsItemHovered() only: Return true immediately (default). As this is the default you generally ignore this.
    GHUIHoveredFlags_DelayShort                    = 1 << 15,  // IsItemHovered() only: Return true after style.HoverDelayShort elapsed (~0.15 sec) (shared between items) + requires mouse to be stationary for style.HoverStationaryDelay (once per item).
    GHUIHoveredFlags_DelayNormal                   = 1 << 16,  // IsItemHovered() only: Return true after style.HoverDelayNormal elapsed (~0.40 sec) (shared between items) + requires mouse to be stationary for style.HoverStationaryDelay (once per item).
    GHUIHoveredFlags_NoSharedDelay                 = 1 << 17,  // IsItemHovered() only: Disable shared delay system where moving from one item to the next keeps the previous timer for a short time (standard for tooltips with long delays)
};

// Flags for GHUI::BeginDragDropSource(), GHUI::AcceptDragDropPayload()
enum GHUIDragDropFlags_
{
    GHUIDragDropFlags_None                         = 0,
    // BeginDragDropSource() flags
    GHUIDragDropFlags_SourceNoPreviewTooltip       = 1 << 0,   // Disable preview tooltip. By default, a successful call to BeginDragDropSource opens a tooltip so you can display a preview or description of the source contents. This flag disables this behavior.
    GHUIDragDropFlags_SourceNoDisableHover         = 1 << 1,   // By default, when dragging we clear data so that IsItemHovered() will return false, to avoid subsequent user code submitting tooltips. This flag disables this behavior so you can still call IsItemHovered() on the source item.
    GHUIDragDropFlags_SourceNoHoldToOpenOthers     = 1 << 2,   // Disable the behavior that allows to open tree nodes and collapsing header by holding over them while dragging a source item.
    GHUIDragDropFlags_SourceAllowNullID            = 1 << 3,   // Allow items such as Text(), Image() that have no unique identifier to be used as drag source, by manufacturing a temporary identifier based on their form-relative position. This is extremely unusual within the ghui ecosystem and so we made it explicit.
    GHUIDragDropFlags_SourceExtern                 = 1 << 4,   // External source (from outside of ghui), won't attempt to read current item/form info. Will always return true. Only one Extern source can be active simultaneously.
    GHUIDragDropFlags_SourceAutoExpirePayload      = 1 << 5,   // Automatically expire the payload if the source cease to be submitted (otherwise payloads are persisting while being dragged)
    // AcceptDragDropPayload() flags
    GHUIDragDropFlags_AcceptBeforeDelivery         = 1 << 10,  // AcceptDragDropPayload() will returns true even before the mouse button is released. You can then call IsDelivery() to test if the payload needs to be delivered.
    GHUIDragDropFlags_AcceptNoDrawDefaultRect      = 1 << 11,  // Do not draw the default highlight rectangle when hovering over target.
    GHUIDragDropFlags_AcceptNoPreviewTooltip       = 1 << 12,  // Request hiding the BeginDragDropSource tooltip from the BeginDragDropTarget site.
    GHUIDragDropFlags_AcceptPeekOnly               = GHUIDragDropFlags_AcceptBeforeDelivery | GHUIDragDropFlags_AcceptNoDrawDefaultRect, // For peeking ahead and inspecting the payload before delivery.
};

// Standard Drag and Drop payload types. You can define you own payload types using short strings. Types starting with '_' are defined by GHUI.
#define GHUI_PAYLOAD_TYPE_COLOR_3F     "_COL3F"    // float[3]: Standard type for colors, without alpha. User code may use this type.
#define GHUI_PAYLOAD_TYPE_COLOR_4F     "_COL4F"    // float[4]: Standard type for colors. User code may use this type.

// A primary data type
enum GHUIDataType_
{
    GHUIDataType_S8,       // signed char / char (with sensible compilers)
    GHUIDataType_U8,       // unsigned char
    GHUIDataType_S16,      // short
    GHUIDataType_U16,      // unsigned short
    GHUIDataType_S32,      // int
    GHUIDataType_U32,      // unsigned int
    GHUIDataType_S64,      // long long / __int64
    GHUIDataType_U64,      // unsigned long long / unsigned __int64
    GHUIDataType_Float,    // float
    GHUIDataType_Double,   // double
    GHUIDataType_COUNT
};

// A cardinal direction
enum GHUIDir_
{
    GHUIDir_None    = -1,
    GHUIDir_Left    = 0,
    GHUIDir_Right   = 1,
    GHUIDir_Up      = 2,
    GHUIDir_Down    = 3,
    GHUIDir_COUNT
};

// A sorting direction
enum GHUISortDirection_
{
    GHUISortDirection_None         = 0,
    GHUISortDirection_Ascending    = 1,    // Ascending = 0->9, A->Z etc.
    GHUISortDirection_Descending   = 2     // Descending = 9->0, Z->A etc.
};

// Since 1.90, defining GHUI_DISABLE_OBSOLETE_FUNCTIONS automatically defines GHUI_DISABLE_OBSOLETE_KEYIO as well.
#if defined(GHUI_DISABLE_OBSOLETE_FUNCTIONS) && !defined(GHUI_DISABLE_OBSOLETE_KEYIO)
#define GHUI_DISABLE_OBSOLETE_KEYIO
#endif

// A key identifier (GHUIKey_XXX or GHUIMod_XXX value): can represent Keyboard, Mouse and Gamepad values.
// All our named keys are >= 512. Keys value 0 to 511 are left unused as legacy native/opaque key values (< 1.87).
// Since >= 1.89 we increased typing (went from int to enum), some legacy code may need a cast to GHUIKey.
// Read details about the 1.87 and 1.89 transition : https://github.com/ocornut/ghui/issues/4921
// Note that "Keys" related to physical keys and are not the same concept as input "Characters", the later are submitted via io.AddInputCharacter().
enum GHUIKey : int
{
    // Keyboard
    GHUIKey_None = 0,
    GHUIKey_Tab = 512,             // == GHUIKey_NamedKey_BEGIN
    GHUIKey_LeftArrow,
    GHUIKey_RightArrow,
    GHUIKey_UpArrow,
    GHUIKey_DownArrow,
    GHUIKey_PageUp,
    GHUIKey_PageDown,
    GHUIKey_Home,
    GHUIKey_End,
    GHUIKey_Insert,
    GHUIKey_Delete,
    GHUIKey_Backspace,
    GHUIKey_Space,
    GHUIKey_Enter,
    GHUIKey_Escape,
    GHUIKey_LeftCtrl, GHUIKey_LeftShift, GHUIKey_LeftAlt, GHUIKey_LeftSuper,
    GHUIKey_RightCtrl, GHUIKey_RightShift, GHUIKey_RightAlt, GHUIKey_RightSuper,
    GHUIKey_Menu,
    GHUIKey_0, GHUIKey_1, GHUIKey_2, GHUIKey_3, GHUIKey_4, GHUIKey_5, GHUIKey_6, GHUIKey_7, GHUIKey_8, GHUIKey_9,
    GHUIKey_A, GHUIKey_B, GHUIKey_C, GHUIKey_D, GHUIKey_E, GHUIKey_F, GHUIKey_G, GHUIKey_H, GHUIKey_I, GHUIKey_J,
    GHUIKey_K, GHUIKey_L, GHUIKey_M, GHUIKey_N, GHUIKey_O, GHUIKey_P, GHUIKey_Q, GHUIKey_R, GHUIKey_S, GHUIKey_T,
    GHUIKey_U, GHUIKey_V, GHUIKey_W, GHUIKey_X, GHUIKey_Y, GHUIKey_Z,
    GHUIKey_F1, GHUIKey_F2, GHUIKey_F3, GHUIKey_F4, GHUIKey_F5, GHUIKey_F6,
    GHUIKey_F7, GHUIKey_F8, GHUIKey_F9, GHUIKey_F10, GHUIKey_F11, GHUIKey_F12,
    GHUIKey_F13, GHUIKey_F14, GHUIKey_F15, GHUIKey_F16, GHUIKey_F17, GHUIKey_F18,
    GHUIKey_F19, GHUIKey_F20, GHUIKey_F21, GHUIKey_F22, GHUIKey_F23, GHUIKey_F24,
    GHUIKey_Apostrophe,        // '
    GHUIKey_Comma,             // ,
    GHUIKey_Minus,             // -
    GHUIKey_Period,            // .
    GHUIKey_Slash,             // /
    GHUIKey_Semicolon,         // ;
    GHUIKey_Equal,             // =
    GHUIKey_LeftBracket,       // [
    GHUIKey_Backslash,         // \ (this text inhibit multiline comment caused by backslash)
    GHUIKey_RightBracket,      // ]
    GHUIKey_GraveAccent,       // `
    GHUIKey_CapsLock,
    GHUIKey_ScrollLock,
    GHUIKey_NumLock,
    GHUIKey_PrintScreen,
    GHUIKey_Pause,
    GHUIKey_Keypad0, GHUIKey_Keypad1, GHUIKey_Keypad2, GHUIKey_Keypad3, GHUIKey_Keypad4,
    GHUIKey_Keypad5, GHUIKey_Keypad6, GHUIKey_Keypad7, GHUIKey_Keypad8, GHUIKey_Keypad9,
    GHUIKey_KeypadDecimal,
    GHUIKey_KeypadDivide,
    GHUIKey_KeypadMultiply,
    GHUIKey_KeypadSubtract,
    GHUIKey_KeypadAdd,
    GHUIKey_KeypadEnter,
    GHUIKey_KeypadEqual,
    GHUIKey_AppBack,               // Available on some keyboard/mouses. Often referred as "Browser Back"
    GHUIKey_AppForward,

    // Gamepad (some of those are analog values, 0.0f to 1.0f)                          // NAVIGATION ACTION
    // (download controller mapping PNG/PSD at http://ghui.com/controls_sheets)
    GHUIKey_GamepadStart,          // Menu (Xbox)      + (Switch)   Start/Options (PS)
    GHUIKey_GamepadBack,           // View (Xbox)      - (Switch)   Share (PS)
    GHUIKey_GamepadFaceLeft,       // X (Xbox)         Y (Switch)   Square (PS)        // Tap: Toggle Menu. Hold: Forming mode (Focus/Move/Resize forms)
    GHUIKey_GamepadFaceRight,      // B (Xbox)         A (Switch)   Circle (PS)        // Cancel / Close / Exit
    GHUIKey_GamepadFaceUp,         // Y (Xbox)         X (Switch)   Triangle (PS)      // Text Input / On-screen Keyboard
    GHUIKey_GamepadFaceDown,       // A (Xbox)         B (Switch)   Cross (PS)         // Activate / Open / Toggle / Tweak
    GHUIKey_GamepadDpadLeft,       // D-pad Left                                       // Move / Tweak / Resize Form (in Forming mode)
    GHUIKey_GamepadDpadRight,      // D-pad Right                                      // Move / Tweak / Resize Form (in Forming mode)
    GHUIKey_GamepadDpadUp,         // D-pad Up                                         // Move / Tweak / Resize Form (in Forming mode)
    GHUIKey_GamepadDpadDown,       // D-pad Down                                       // Move / Tweak / Resize Form (in Forming mode)
    GHUIKey_GamepadL1,             // L Bumper (Xbox)  L (Switch)   L1 (PS)            // Tweak Slower / Focus Previous (in Forming mode)
    GHUIKey_GamepadR1,             // R Bumper (Xbox)  R (Switch)   R1 (PS)            // Tweak Faster / Focus Next (in Forming mode)
    GHUIKey_GamepadL2,             // L Trig. (Xbox)   ZL (Switch)  L2 (PS) [Analog]
    GHUIKey_GamepadR2,             // R Trig. (Xbox)   ZR (Switch)  R2 (PS) [Analog]
    GHUIKey_GamepadL3,             // L Stick (Xbox)   L3 (Switch)  L3 (PS)
    GHUIKey_GamepadR3,             // R Stick (Xbox)   R3 (Switch)  R3 (PS)
    GHUIKey_GamepadLStickLeft,     // [Analog]                                         // Move Form (in Forming mode)
    GHUIKey_GamepadLStickRight,    // [Analog]                                         // Move Form (in Forming mode)
    GHUIKey_GamepadLStickUp,       // [Analog]                                         // Move Form (in Forming mode)
    GHUIKey_GamepadLStickDown,     // [Analog]                                         // Move Form (in Forming mode)
    GHUIKey_GamepadRStickLeft,     // [Analog]
    GHUIKey_GamepadRStickRight,    // [Analog]
    GHUIKey_GamepadRStickUp,       // [Analog]
    GHUIKey_GamepadRStickDown,     // [Analog]

    // Aliases: Mouse Buttons (auto-submitted from AddMouseButtonEvent() calls)
    // - This is mirroring the data also written to io.MouseDown[], io.MouseWheel, in a format allowing them to be accessed via standard key API.
    GHUIKey_MouseLeft, GHUIKey_MouseRight, GHUIKey_MouseMiddle, GHUIKey_MouseX1, GHUIKey_MouseX2, GHUIKey_MouseWheelX, GHUIKey_MouseWheelY,

    // [Internal] Reserved for mod storage
    GHUIKey_ReservedForModCtrl, GHUIKey_ReservedForModShift, GHUIKey_ReservedForModAlt, GHUIKey_ReservedForModSuper,
    GHUIKey_COUNT,

    // Keyboard Modifiers (explicitly submitted by backend via AddKeyEvent() calls)
    // - This is mirroring the data also written to io.KeyCtrl, io.KeyShift, io.KeyAlt, io.KeySuper, in a format allowing
    //   them to be accessed via standard key API, allowing calls such as IsKeyPressed(), IsKeyReleased(), querying duration etc.
    // - Code polling every key (e.g. an interface to detect a key press for input mapping) might want to ignore those
    //   and prefer using the real keys (e.g. GHUIKey_LeftCtrl, GHUIKey_RightCtrl instead of GHUIMod_Ctrl).
    // - In theory the value of keyboard modifiers should be roughly equivalent to a logical or of the equivalent left/right keys.
    //   In practice: it's complicated; mods are often provided from different sources. Keyboard layout, IME, sticky keys and
    //   backends tend to interfere and break that equivalence. The safer decision is to relay that ambiguity down to the end-user...
    GHUIMod_None                   = 0,
    GHUIMod_Ctrl                   = 1 << 12, // Ctrl
    GHUIMod_Shift                  = 1 << 13, // Shift
    GHUIMod_Alt                    = 1 << 14, // Option/Menu
    GHUIMod_Super                  = 1 << 15, // Cmd/Super/Forms
    GHUIMod_Shortcut               = 1 << 11, // Alias for Ctrl (non-macOS) _or_ Super (macOS).
    GHUIMod_Mask_                  = 0xF800,  // 5-bits

    // [Internal] Prior to 1.87 we required user to fill io.KeysDown[512] using their own native index + the io.KeyMap[] array.
    // We are ditching this method but keeping a legacy path for user code doing e.g. IsKeyPressed(MY_NATIVE_KEY_CODE)
    // If you need to iterate all keys (for e.g. an input mapper) you may use GHUIKey_NamedKey_BEGIN..GHUIKey_NamedKey_END.
    GHUIKey_NamedKey_BEGIN         = 512,
    GHUIKey_NamedKey_END           = GHUIKey_COUNT,
    GHUIKey_NamedKey_COUNT         = GHUIKey_NamedKey_END - GHUIKey_NamedKey_BEGIN,
#ifdef GHUI_DISABLE_OBSOLETE_KEYIO
    GHUIKey_KeysData_SIZE          = GHUIKey_NamedKey_COUNT,  // Size of KeysData[]: only hold named keys
    GHUIKey_KeysData_OFFSET        = GHUIKey_NamedKey_BEGIN,  // Accesses to io.KeysData[] must use (key - GHUIKey_KeysData_OFFSET) index.
#else
    GHUIKey_KeysData_SIZE          = GHUIKey_COUNT,           // Size of KeysData[]: hold legacy 0..512 keycodes + named keys
    GHUIKey_KeysData_OFFSET        = 0,                        // Accesses to io.KeysData[] must use (key - GHUIKey_KeysData_OFFSET) index.
#endif

#ifndef GHUI_DISABLE_OBSOLETE_FUNCTIONS
    GHUIKey_ModCtrl = GHUIMod_Ctrl, GHUIKey_ModShift = GHUIMod_Shift, GHUIKey_ModAlt = GHUIMod_Alt, GHUIKey_ModSuper = GHUIMod_Super, // Renamed in 1.89
    GHUIKey_KeyPadEnter = GHUIKey_KeypadEnter,    // Renamed in 1.87
#endif
};

#ifndef GHUI_DISABLE_OBSOLETE_KEYIO
// OBSOLETED in 1.88 (from July 2022): GHUINavInput and io.NavInputs[].
// Official backends between 1.60 and 1.86: will keep working and feed gamepad inputs as long as GHUI_DISABLE_OBSOLETE_KEYIO is not set.
// Custom backends: feed gamepad inputs via io.AddKeyEvent() and GHUIKey_GamepadXXX enums.
enum GHUINavInput
{
    GHUINavInput_Activate, GHUINavInput_Cancel, GHUINavInput_Input, GHUINavInput_Menu, GHUINavInput_DpadLeft, GHUINavInput_DpadRight, GHUINavInput_DpadUp, GHUINavInput_DpadDown,
    GHUINavInput_LStickLeft, GHUINavInput_LStickRight, GHUINavInput_LStickUp, GHUINavInput_LStickDown, GHUINavInput_FocusPrev, GHUINavInput_FocusNext, GHUINavInput_TweakSlow, GHUINavInput_TweakFast,
    GHUINavInput_COUNT,
};
#endif

// Configuration flags stored in io.ConfigFlags. Set by user/application.
enum GHUIConfigFlags_
{
    GHUIConfigFlags_None                   = 0,
    GHUIConfigFlags_NavEnableKeyboard      = 1 << 0,   // Master keyboard navigation enable flag. Enable full Tabbing + directional arrows + space/enter to activate.
    GHUIConfigFlags_NavEnableGamepad       = 1 << 1,   // Master gamepad navigation enable flag. Backend also needs to set GHUIBackendFlags_HasGamepad.
    GHUIConfigFlags_NavEnableSetMousePos   = 1 << 2,   // Instruct navigation to move the mouse cursor. May be useful on TV/console systems where moving a virtual mouse is awkward. Will update io.MousePos and set io.WantSetMousePos=true. If enabled you MUST honor io.WantSetMousePos requests in your backend, otherwise GHUI will react as if the mouse is jumping around back and forth.
    GHUIConfigFlags_NavNoCaptureKeyboard   = 1 << 3,   // Instruct navigation to not set the io.WantCaptureKeyboard flag when io.NavActive is set.
    GHUIConfigFlags_NoMouse                = 1 << 4,   // Instruct ghui to clear mouse position/buttons in NewFrame(). This allows ignoring the mouse information set by the backend.
    GHUIConfigFlags_NoMouseCursorChange    = 1 << 5,   // Instruct backend to not alter mouse cursor shape and visibility. Use if the backend cursor changes are interfering with yours and you don't want to use SetMouseCursor() to change mouse cursor. You may want to honor requests from ghui by reading GetMouseCursor() yourself instead.

    // User storage (to allow your backend/engine to communicate to code that may be shared between multiple projects. Those flags are NOT used by core GHUI)
    GHUIConfigFlags_IsSRGB                 = 1 << 20,  // Application is SRGB-aware.
    GHUIConfigFlags_IsTouchScreen          = 1 << 21,  // Application is using a touch screen instead of a mouse.
};

// Backend capabilities flags stored in io.BackendFlags. Set by ghui_impl_xxx or custom backend.
enum GHUIBackendFlags_
{
    GHUIBackendFlags_None                  = 0,
    GHUIBackendFlags_HasGamepad            = 1 << 0,   // Backend Platform supports gamepad and currently has one connected.
    GHUIBackendFlags_HasMouseCursors       = 1 << 1,   // Backend Platform supports honoring GetMouseCursor() value to change the OS cursor shape.
    GHUIBackendFlags_HasSetMousePos        = 1 << 2,   // Backend Platform supports io.WantSetMousePos requests to reposition the OS mouse position (only used if GHUIConfigFlags_NavEnableSetMousePos is set).
    GHUIBackendFlags_RendererHasVtxOffset  = 1 << 3,   // Backend Renderer supports GHDrawCmd::VtxOffset. This enables output of large meshes (64K+ vertices) while still using 16-bit indices.
};

// Enumeration for PushStyleColor() / PopStyleColor()
enum GHUICol_
{
    GHUICol_Text,
    GHUICol_TextDisabled,
    GHUICol_FormBg,              // Background of normal forms
    GHUICol_ChildBg,               // Background of child forms
    GHUICol_PopupBg,               // Background of popups, menus, tooltips forms
    GHUICol_Border,
    GHUICol_BorderShadow,
    GHUICol_FrameBg,               // Background of toggle switch, checkbox, radio button, plot, slider, text input
    GHUICol_FrameBgHovered,
    GHUICol_FrameBgActive,
    GHUICol_TitleBg,
    GHUICol_TitleBgActive,
    GHUICol_TitleBgCollapsed,
    GHUICol_MenuBarBg,
    GHUICol_ScrollbarBg,
    GHUICol_ScrollbarGrab,
    GHUICol_ScrollbarGrabHovered,
    GHUICol_ScrollbarGrabActive,
    GHUICol_CheckMark,
    GHUICol_SliderGrab,
    GHUICol_SliderGrabActive,
    GHUICol_Button,
    GHUICol_ButtonHovered,
    GHUICol_ButtonActive,
    GHUICol_Header,                // Header* colors are used for CollapsingHeader, TreeNode, Selectable, MenuItem
    GHUICol_HeaderHovered,
    GHUICol_HeaderActive,
    GHUICol_Separator,
    GHUICol_SeparatorHovered,
    GHUICol_SeparatorActive,
    GHUICol_ResizeGrip,            // Resize grip in lower-right and lower-left corners of forms.
    GHUICol_ResizeGripHovered,
    GHUICol_ResizeGripActive,
    GHUICol_Tab,                   // TabItem in a TabBar
    GHUICol_TabHovered,
    GHUICol_TabActive,
    GHUICol_TabUnfocused,
    GHUICol_TabUnfocusedActive,
    GHUICol_PlotLines,
    GHUICol_PlotLinesHovered,
    GHUICol_PlotHistogram,
    GHUICol_PlotHistogramHovered,
    GHUICol_TableHeaderBg,         // Table header background
    GHUICol_TableBorderStrong,     // Table outer and header borders (prefer using Alpha=1.0 here)
    GHUICol_TableBorderLight,      // Table inner borders (prefer using Alpha=1.0 here)
    GHUICol_TableRowBg,            // Table row background (even rows)
    GHUICol_TableRowBgAlt,         // Table row background (odd rows)
    GHUICol_TextSelectedBg,
    GHUICol_DragDropTarget,        // Rectangle highlighting a drop target
    GHUICol_NavHighlight,          // Gamepad/keyboard: current highlighted item
    GHUICol_NavFormingHighlight, // Highlight form when using CTRL+TAB
    GHUICol_NavFormingDimBg,     // Darken/colorize entire screen behind the CTRL+TAB form list, when active
    GHUICol_ModalFormDimBg,      // Darken/colorize entire screen behind a modal form, when one is active
    GHUICol_ToggleButton,
    GHUICol_COUNT
};

// Enumeration for PushStyleVar() / PopStyleVar() to temporarily modify the GHUIStyle structure.
// - The enum only refers to fields of GHUIStyle which makes sense to be pushed/popped inside UI code.
//   During initialization or between frames, feel free to just poke into GHUIStyle directly.
// - Tip: Use your programming IDE navigation facilities on the names in the _second column_ below to find the actual members and their description.
//   In Visual Studio IDE: CTRL+comma ("Edit.GoToAll") can follow symbols in comments, whereas CTRL+F12 ("Edit.GoToImplementation") cannot.
//   With Visual Assist installed: ALT+G ("VAssistX.GoToImplementation") can also follow symbols in comments.
// - When changing this enum, you need to update the associated internal table GStyleVarInfo[] accordingly. This is where we link enum values to members offset/type.
enum GHUIStyleVar_
{
    // Enum name --------------------- // Member in GHUIStyle structure (see GHUIStyle for descriptions)
    GHUIStyleVar_Alpha,               // float     Alpha
    GHUIStyleVar_DisabledAlpha,       // float     DisabledAlpha
    GHUIStyleVar_FormPadding,       // GHVec2    FormPadding
    GHUIStyleVar_FormRounding,      // float     FormRounding
    GHUIStyleVar_FormBorderSize,    // float     FormBorderSize
    GHUIStyleVar_FormMinSize,       // GHVec2    FormMinSize
    GHUIStyleVar_FormTitleAlign,    // GHVec2    FormTitleAlign
    GHUIStyleVar_ChildRounding,       // float     ChildRounding
    GHUIStyleVar_ChildBorderSize,     // float     ChildBorderSize
    GHUIStyleVar_PopupRounding,       // float     PopupRounding
    GHUIStyleVar_PopupBorderSize,     // float     PopupBorderSize
    GHUIStyleVar_FramePadding,        // GHVec2    FramePadding
    GHUIStyleVar_FrameRounding,       // float     FrameRounding
    GHUIStyleVar_FrameBorderSize,     // float     FrameBorderSize
    GHUIStyleVar_ItemSpacing,         // GHVec2    ItemSpacing
    GHUIStyleVar_ItemInnerSpacing,    // GHVec2    ItemInnerSpacing
    GHUIStyleVar_IndentSpacing,       // float     IndentSpacing
    GHUIStyleVar_CellPadding,         // GHVec2    CellPadding
    GHUIStyleVar_ScrollbarSize,       // float     ScrollbarSize
    GHUIStyleVar_ScrollbarRounding,   // float     ScrollbarRounding
    GHUIStyleVar_GrabMinSize,         // float     GrabMinSize
    GHUIStyleVar_GrabRounding,        // float     GrabRounding
    GHUIStyleVar_TabRounding,         // float     TabRounding
    GHUIStyleVar_TabBarBorderSize,    // float     TabBarBorderSize
    GHUIStyleVar_ButtonTextAlign,     // GHVec2    ButtonTextAlign
    GHUIStyleVar_SelectableTextAlign, // GHVec2    SelectableTextAlign
    GHUIStyleVar_SeparatorTextBorderSize,// float  SeparatorTextBorderSize
    GHUIStyleVar_SeparatorTextAlign,  // GHVec2    SeparatorTextAlign
    GHUIStyleVar_SeparatorTextPadding,// GHVec2    SeparatorTextPadding
    GHUIStyleVar_OpenDModuleSize,     // GHVec2    OpenDModuleSize
    GHUIStyleVar_OpenDTaskBarSize,    // GHVec2    OpenDTaskBarSize
    GHUIStyleVar_COUNT
};

// Flags for InvisibleButton() [extended in ghui_internal.h]
enum GHUIButtonFlags_
{
    GHUIButtonFlags_None                   = 0,
    GHUIButtonFlags_MouseButtonLeft        = 1 << 0,   // React on left mouse button (default)
    GHUIButtonFlags_MouseButtonRight       = 1 << 1,   // React on right mouse button
    GHUIButtonFlags_MouseButtonMiddle      = 1 << 2,   // React on center mouse button

    // [Internal]
    GHUIButtonFlags_MouseButtonMask_       = GHUIButtonFlags_MouseButtonLeft | GHUIButtonFlags_MouseButtonRight | GHUIButtonFlags_MouseButtonMiddle,
    GHUIButtonFlags_MouseButtonDefault_    = GHUIButtonFlags_MouseButtonLeft,
};

// Flags for ColorEdit3() / ColorEdit4() / ColorPicker3() / ColorPicker4() / ColorButton()
enum GHUIColorEditFlags_
{
    GHUIColorEditFlags_None            = 0,
    GHUIColorEditFlags_NoAlpha         = 1 << 1,   //              // ColorEdit, ColorPicker, ColorButton: ignore Alpha component (will only read 3 components from the input pointer).
    GHUIColorEditFlags_NoPicker        = 1 << 2,   //              // ColorEdit: disable picker when clicking on color square.
    GHUIColorEditFlags_NoOptions       = 1 << 3,   //              // ColorEdit: disable toggling options menu when right-clicking on inputs/small preview.
    GHUIColorEditFlags_NoSmallPreview  = 1 << 4,   //              // ColorEdit, ColorPicker: disable color square preview next to the inputs. (e.g. to show only the inputs)
    GHUIColorEditFlags_NoInputs        = 1 << 5,   //              // ColorEdit, ColorPicker: disable inputs sliders/text widgets (e.g. to show only the small preview color square).
    GHUIColorEditFlags_NoTooltip       = 1 << 6,   //              // ColorEdit, ColorPicker, ColorButton: disable tooltip when hovering the preview.
    GHUIColorEditFlags_NoLabel         = 1 << 7,   //              // ColorEdit, ColorPicker: disable display of inline text label (the label is still forwarded to the tooltip and picker).
    GHUIColorEditFlags_NoSidePreview   = 1 << 8,   //              // ColorPicker: disable bigger color preview on right side of the picker, use small color square preview instead.
    GHUIColorEditFlags_NoDragDrop      = 1 << 9,   //              // ColorEdit: disable drag and drop target. ColorButton: disable drag and drop source.
    GHUIColorEditFlags_NoBorder        = 1 << 10,  //              // ColorButton: disable border (which is enforced by default)

    // User Options (right-click on widget to change some of them).
    GHUIColorEditFlags_AlphaBar        = 1 << 16,  //              // ColorEdit, ColorPicker: show vertical alpha bar/gradient in picker.
    GHUIColorEditFlags_AlphaPreview    = 1 << 17,  //              // ColorEdit, ColorPicker, ColorButton: display preview as a transparent color over a checkerboard, instead of opaque.
    GHUIColorEditFlags_AlphaPreviewHalf= 1 << 18,  //              // ColorEdit, ColorPicker, ColorButton: display half opaque / half checkerboard, instead of opaque.
    GHUIColorEditFlags_HDR             = 1 << 19,  //              // (WIP) ColorEdit: Currently only disable 0.0f..1.0f limits in RGBA edition (note: you probably want to use GHUIColorEditFlags_Float flag as well).
    GHUIColorEditFlags_DisplayRGB      = 1 << 20,  // [Display]    // ColorEdit: override _display_ type among RGB/HSV/Hex. ColorPicker: select any combination using one or more of RGB/HSV/Hex.
    GHUIColorEditFlags_DisplayHSV      = 1 << 21,  // [Display]    // "
    GHUIColorEditFlags_DisplayHex      = 1 << 22,  // [Display]    // "
    GHUIColorEditFlags_Uint8           = 1 << 23,  // [DataType]   // ColorEdit, ColorPicker, ColorButton: _display_ values formatted as 0..255.
    GHUIColorEditFlags_Float           = 1 << 24,  // [DataType]   // ColorEdit, ColorPicker, ColorButton: _display_ values formatted as 0.0f..1.0f floats instead of 0..255 integers. No round-trip of value via integers.
    GHUIColorEditFlags_PickerHueBar    = 1 << 25,  // [Picker]     // ColorPicker: bar for Hue, rectangle for Sat/Value.
    GHUIColorEditFlags_PickerHueWheel  = 1 << 26,  // [Picker]     // ColorPicker: wheel for Hue, triangle for Sat/Value.
    GHUIColorEditFlags_InputRGB        = 1 << 27,  // [Input]      // ColorEdit, ColorPicker: input and output data in RGB format.
    GHUIColorEditFlags_InputHSV        = 1 << 28,  // [Input]      // ColorEdit, ColorPicker: input and output data in HSV format.

    // Defaults Options. You can set application defaults using SetColorEditOptions(). The intent is that you probably don't want to
    // override them in most of your calls. Let the user choose via the option menu and/or call SetColorEditOptions() once during startup.
    GHUIColorEditFlags_DefaultOptions_ = GHUIColorEditFlags_Uint8 | GHUIColorEditFlags_DisplayRGB | GHUIColorEditFlags_InputRGB | GHUIColorEditFlags_PickerHueBar,

    // [Internal] Masks
    GHUIColorEditFlags_DisplayMask_    = GHUIColorEditFlags_DisplayRGB | GHUIColorEditFlags_DisplayHSV | GHUIColorEditFlags_DisplayHex,
    GHUIColorEditFlags_DataTypeMask_   = GHUIColorEditFlags_Uint8 | GHUIColorEditFlags_Float,
    GHUIColorEditFlags_PickerMask_     = GHUIColorEditFlags_PickerHueWheel | GHUIColorEditFlags_PickerHueBar,
    GHUIColorEditFlags_InputMask_      = GHUIColorEditFlags_InputRGB | GHUIColorEditFlags_InputHSV,

    // Obsolete names
    //GHUIColorEditFlags_RGB = GHUIColorEditFlags_DisplayRGB, GHUIColorEditFlags_HSV = GHUIColorEditFlags_DisplayHSV, GHUIColorEditFlags_HEX = GHUIColorEditFlags_DisplayHex  // [renamed in 1.69]
};

// Flags for DragFloat(), DragInt(), SliderFloat(), SliderInt() etc.
// We use the same sets of flags for DragXXX() and SliderXXX() functions as the features are the same and it makes it easier to swap them.
// (Those are per-item flags. There are shared flags in GHUIIO: io.ConfigDragClickToInputText)
enum GHUISliderFlags_
{
    GHUISliderFlags_None                   = 0,
    GHUISliderFlags_AlwaysClamp            = 1 << 4,       // Clamp value to min/max bounds when input manually with CTRL+Click. By default CTRL+Click allows going out of bounds.
    GHUISliderFlags_Logarithmic            = 1 << 5,       // Make the widget logarithmic (linear otherwise). Consider using GHUISliderFlags_NoRoundToFormat with this if using a format-string with small amount of digits.
    GHUISliderFlags_NoRoundToFormat        = 1 << 6,       // Disable rounding underlying value to match precision of the display format string (e.g. %.3f values are rounded to those 3 digits)
    GHUISliderFlags_NoInput                = 1 << 7,       // Disable CTRL+Click or Enter key allowing to input text directly into the widget
    GHUISliderFlags_InvalidMask_           = 0x7000000F,   // [Internal] We treat using those bits as being potentially a 'float power' argument from the previous API that has got miscast to this enum, and will trigger an assert if needed.

    // Obsolete names
    //GHUISliderFlags_ClampOnInput = GHUISliderFlags_AlwaysClamp, // [renamed in 1.79]
};

// Identify a mouse button.
// Those values are guaranteed to be stable and we frequently use 0/1 directly. Named enums provided for convenience.
enum GHUIMouseButton_
{
    GHUIMouseButton_Left = 0,
    GHUIMouseButton_Right = 1,
    GHUIMouseButton_Middle = 2,
    GHUIMouseButton_COUNT = 5
};

// Enumeration for GetMouseCursor()
// User code may request backend to display given cursor by calling SetMouseCursor(), which is why we have some cursors that are marked unused here
enum GHUIMouseCursor_
{
    GHUIMouseCursor_None = -1,
    GHUIMouseCursor_Arrow = 0,
    GHUIMouseCursor_TextInput,         // When hovering over InputText, etc.
    GHUIMouseCursor_ResizeAll,         // (Unused by GHUI functions)
    GHUIMouseCursor_ResizeNS,          // When hovering over a horizontal border
    GHUIMouseCursor_ResizeEW,          // When hovering over a vertical border or a column
    GHUIMouseCursor_ResizeNESW,        // When hovering over the bottom-left corner of a form
    GHUIMouseCursor_ResizeNWSE,        // When hovering over the bottom-right corner of a form
    GHUIMouseCursor_Hand,              // (Unused by GHUI functions. Use for e.g. hyperlinks)
    GHUIMouseCursor_NotAllowed,        // When hovering something with disallowed interaction. Usually a crossed circle.
    GHUIMouseCursor_COUNT
};

// Enumeration for AddMouseSourceEvent() actual source of Mouse Input data.
// Historically we use "Mouse" terminology everywhere to indicate pointer data, e.g. MousePos, IsMousePressed(), io.AddMousePosEvent()
// But that "Mouse" data can come from different source which occasionally may be useful for application to know about.
// You can submit a change of pointer type using io.AddMouseSourceEvent().
enum GHUIMouseSource : int
{
    GHUIMouseSource_Mouse = 0,         // Input is coming from an actual mouse.
    GHUIMouseSource_TouchScreen,       // Input is coming from a touch screen (no hovering prior to initial press, less precise initial press aiming, dual-axis wheeling possible).
    GHUIMouseSource_Pen,               // Input is coming from a pressure/magnetic pen (often used in conjunction with high-sampling rates).
    GHUIMouseSource_COUNT
};

// Enumeration for GHUI::SetForm***(), SetNextForm***(), SetNextItem***() functions
// Represent a condition.
// Important: Treat as a regular enum! Do NOT combine multiple values using binary operators! All the functions above treat 0 as a shortcut to GHUICond_Always.
enum GHUICond_
{
    GHUICond_None          = 0,        // No condition (always set the variable), same as _Always
    GHUICond_Always        = 1 << 0,   // No condition (always set the variable), same as _None
    GHUICond_Once          = 1 << 1,   // Set the variable once per runtime session (only the first call will succeed)
    GHUICond_FirstUseEver  = 1 << 2,   // Set the variable if the object/form has no persistently saved data (no entry in .ini file)
    GHUICond_Appearing     = 1 << 3,   // Set the variable if the object/form is appearing after being hidden/inactive (or the first time)
};

//-----------------------------------------------------------------------------
// [SECTION] Helpers: Memory allocations macros, GHVector<>
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// GH_MALLOC(), GH_FREE(), GH_NEW(), GH_PLACEMENT_NEW(), GH_DELETE()
// We call C++ constructor on own allocated memory via the placement "new(ptr) Type()" syntax.
// Defining a custom placement new() with a custom parameter allows us to bypass including <new> which on some platforms complains when user has disabled exceptions.
//-----------------------------------------------------------------------------

struct GHNewWrapper {};
inline void* operator new(size_t, GHNewWrapper, void* ptr) { return ptr; }
inline void  operator delete(void*, GHNewWrapper, void*)   {} // This is only required so we can use the symmetrical new()
#define GH_ALLOC(_SIZE)                     GHUI::MemAlloc(_SIZE)
#define GH_FREE(_PTR)                       GHUI::MemFree(_PTR)
#define GH_PLACEMENT_NEW(_PTR)              new(GHNewWrapper(), _PTR)
#define GH_NEW(_TYPE)                       new(GHNewWrapper(), GHUI::MemAlloc(sizeof(_TYPE))) _TYPE
template<typename T> void GH_DELETE(T* p)   { if (p) { p->~T(); GHUI::MemFree(p); } }

//-----------------------------------------------------------------------------
// GHVector<>
// Lightweight std::vector<>-like class to avoid dragging dependencies (also, some implementations of STL with debug enabled are absurdly slow, we bypass it so our code runs fast in debug).
//-----------------------------------------------------------------------------
// - You generally do NOT need to care or use this ever. But we need to make it available in ghui.h because some of our public structures are relying on it.
// - We use std-like naming convention here, which is a little unusual for this codebase.
// - Important: clear() frees memory, resize(0) keep the allocated buffer. We use resize(0) a lot to intentionally recycle allocated buffers across frames and amortize our costs.
// - Important: our implementation does NOT call C++ constructors/destructors, we treat everything as raw data! This is intentional but be extra mindful of that,
//   Do NOT use this class as a std::vector replacement in your own code! Many of the structures used by ghui can be safely initialized by a zero-memset.
//-----------------------------------------------------------------------------

GH_MSVC_RUNTIME_CHECKS_OFF
template<typename T>
struct GHVector
{
    int                 Size;
    int                 Capacity;
    T*                  Data;

    // Provide standard typedefs but we don't use them ourselves.
    typedef T                   value_type;
    typedef value_type*         iterator;
    typedef const value_type*   const_iterator;

    // Constructors, destructor
    inline GHVector()                                       { Size = Capacity = 0; Data = NULL; }
    inline GHVector(const GHVector<T>& src)                 { Size = Capacity = 0; Data = NULL; operator=(src); }
    inline GHVector<T>& operator=(const GHVector<T>& src)   { clear(); resize(src.Size); if (src.Data) memcpy(Data, src.Data, (size_t)Size * sizeof(T)); return *this; }
    inline ~GHVector()                                      { if (Data) GH_FREE(Data); } // Important: does not destruct anything

    inline void         clear()                             { if (Data) { Size = Capacity = 0; GH_FREE(Data); Data = NULL; } }  // Important: does not destruct anything
    inline void         clear_delete()                      { for (int n = 0; n < Size; n++) GH_DELETE(Data[n]); clear(); }     // Important: never called automatically! always explicit.
    inline void         clear_destruct()                    { for (int n = 0; n < Size; n++) Data[n].~T(); clear(); }           // Important: never called automatically! always explicit.

    inline bool         empty() const                       { return Size == 0; }
    inline int          size() const                        { return Size; }
    inline int          size_in_bytes() const               { return Size * (int)sizeof(T); }
    inline int          max_size() const                    { return 0x7FFFFFFF / (int)sizeof(T); }
    inline int          capacity() const                    { return Capacity; }
    inline T&           operator[](int i)                   { GH_ASSERT(i >= 0 && i < Size); return Data[i]; }
    inline const T&     operator[](int i) const             { GH_ASSERT(i >= 0 && i < Size); return Data[i]; }

    inline T*           begin()                             { return Data; }
    inline const T*     begin() const                       { return Data; }
    inline T*           end()                               { return Data + Size; }
    inline const T*     end() const                         { return Data + Size; }
    inline T&           front()                             { GH_ASSERT(Size > 0); return Data[0]; }
    inline const T&     front() const                       { GH_ASSERT(Size > 0); return Data[0]; }
    inline T&           back()                              { GH_ASSERT(Size > 0); return Data[Size - 1]; }
    inline const T&     back() const                        { GH_ASSERT(Size > 0); return Data[Size - 1]; }
    inline void         swap(GHVector<T>& rhs)              { int rhs_size = rhs.Size; rhs.Size = Size; Size = rhs_size; int rhs_cap = rhs.Capacity; rhs.Capacity = Capacity; Capacity = rhs_cap; T* rhs_data = rhs.Data; rhs.Data = Data; Data = rhs_data; }

    inline int          _grow_capacity(int sz) const        { int new_capacity = Capacity ? (Capacity + Capacity / 2) : 8; return new_capacity > sz ? new_capacity : sz; }
    inline void         resize(int new_size)                { if (new_size > Capacity) reserve(_grow_capacity(new_size)); Size = new_size; }
    inline void         resize(int new_size, const T& v)    { if (new_size > Capacity) reserve(_grow_capacity(new_size)); if (new_size > Size) for (int n = Size; n < new_size; n++) memcpy(&Data[n], &v, sizeof(v)); Size = new_size; }
    inline void         shrink(int new_size)                { GH_ASSERT(new_size <= Size); Size = new_size; } // Resize a vector to a smaller size, guaranteed not to cause a reallocation
    inline void         reserve(int new_capacity)           { if (new_capacity <= Capacity) return; T* new_data = (T*)GH_ALLOC((size_t)new_capacity * sizeof(T)); if (Data) { memcpy(new_data, Data, (size_t)Size * sizeof(T)); GH_FREE(Data); } Data = new_data; Capacity = new_capacity; }
    inline void         reserve_discard(int new_capacity)   { if (new_capacity <= Capacity) return; if (Data) GH_FREE(Data); Data = (T*)GH_ALLOC((size_t)new_capacity * sizeof(T)); Capacity = new_capacity; }

    // NB: It is illegal to call push_back/push_front/insert with a reference pointing inside the GHVector data itself! e.g. v.push_back(v[10]) is forbidden.
    inline void         push_back(const T& v)               { if (Size == Capacity) reserve(_grow_capacity(Size + 1)); memcpy(&Data[Size], &v, sizeof(v)); Size++; }
    inline void         pop_back()                          { GH_ASSERT(Size > 0); Size--; }
    inline void         push_front(const T& v)              { if (Size == 0) push_back(v); else insert(Data, v); }
    inline T*           erase(const T* it)                  { GH_ASSERT(it >= Data && it < Data + Size); const ptrdiff_t off = it - Data; memmove(Data + off, Data + off + 1, ((size_t)Size - (size_t)off - 1) * sizeof(T)); Size--; return Data + off; }
    inline T*           erase(const T* it, const T* it_last){ GH_ASSERT(it >= Data && it < Data + Size && it_last >= it && it_last <= Data + Size); const ptrdiff_t count = it_last - it; const ptrdiff_t off = it - Data; memmove(Data + off, Data + off + count, ((size_t)Size - (size_t)off - (size_t)count) * sizeof(T)); Size -= (int)count; return Data + off; }
    inline T*           erase_unsorted(const T* it)         { GH_ASSERT(it >= Data && it < Data + Size);  const ptrdiff_t off = it - Data; if (it < Data + Size - 1) memcpy(Data + off, Data + Size - 1, sizeof(T)); Size--; return Data + off; }
    inline T*           insert(const T* it, const T& v)     { GH_ASSERT(it >= Data && it <= Data + Size); const ptrdiff_t off = it - Data; if (Size == Capacity) reserve(_grow_capacity(Size + 1)); if (off < (int)Size) memmove(Data + off + 1, Data + off, ((size_t)Size - (size_t)off) * sizeof(T)); memcpy(&Data[off], &v, sizeof(v)); Size++; return Data + off; }
    inline bool         contains(const T& v) const          { const T* data = Data;  const T* data_end = Data + Size; while (data < data_end) if (*data++ == v) return true; return false; }
    inline T*           find(const T& v)                    { T* data = Data;  const T* data_end = Data + Size; while (data < data_end) if (*data == v) break; else ++data; return data; }
    inline const T*     find(const T& v) const              { const T* data = Data;  const T* data_end = Data + Size; while (data < data_end) if (*data == v) break; else ++data; return data; }
    inline int          find_index(const T& v) const        { const T* data_end = Data + Size; const T* it = find(v); if (it == data_end) return -1; const ptrdiff_t off = it - Data; return (int)off; }
    inline bool         find_erase(const T& v)              { const T* it = find(v); if (it < Data + Size) { erase(it); return true; } return false; }
    inline bool         find_erase_unsorted(const T& v)     { const T* it = find(v); if (it < Data + Size) { erase_unsorted(it); return true; } return false; }
    inline int          index_from_ptr(const T* it) const   { GH_ASSERT(it >= Data && it < Data + Size); const ptrdiff_t off = it - Data; return (int)off; }
};
GH_MSVC_RUNTIME_CHECKS_RESTORE

//-----------------------------------------------------------------------------
// [SECTION] GHUIStyle
//-----------------------------------------------------------------------------
// You may modify the GHUI::GetStyle() main instance during initialization and before NewFrame().
// During the frame, use GHUI::PushStyleVar(GHUIStyleVar_XXXX)/PopStyleVar() to alter the main style values,
// and GHUI::PushStyleColor(GHUICol_XXX)/PopStyleColor() for colors.
//-----------------------------------------------------------------------------

struct GHUIStyle
{
    float       Alpha;                      // Global alpha applies to everything in GHUI.
    float       DisabledAlpha;              // Additional alpha multiplier applied by BeginDisabled(). Multiply over current value of Alpha.
    GHVec2      FormPadding;              // Padding within a form.
    float       FormRounding;             // Radius of form corners rounding. Set to 0.0f to have rectangular forms. Large values tend to lead to variety of artifacts and are not recommended.
    float       FormBorderSize;           // Thickness of border around forms. Generally set to 0.0f or 1.0f. (Other values are not well tested and more CPU/GPU costly).
    GHVec2      FormMinSize;              // Minimum form size. This is a global setting. If you want to constrain individual forms, use SetNextFormSizeConstraints().
    GHVec2      FormTitleAlign;           // Alignment for title bar text. Defaults to (0.0f,0.5f) for left-aligned,vertically centered.
    GHUIDir    FormMenuButtonPosition;   // Side of the collapsing/docking button in the title bar (None/Left/Right). Defaults to GHUIDir_Left.
    float       ChildRounding;              // Radius of child form corners rounding. Set to 0.0f to have rectangular forms.
    float       ChildBorderSize;            // Thickness of border around child forms. Generally set to 0.0f or 1.0f. (Other values are not well tested and more CPU/GPU costly).
    float       PopupRounding;              // Radius of popup form corners rounding. (Note that tooltip forms use FormRounding)
    float       PopupBorderSize;            // Thickness of border around popup/tooltip forms. Generally set to 0.0f or 1.0f. (Other values are not well tested and more CPU/GPU costly).
    GHVec2      FramePadding;               // Padding within a framed rectangle (used by most widgets).
    float       FrameRounding;              // Radius of frame corners rounding. Set to 0.0f to have rectangular frame (used by most widgets).
    float       FrameBorderSize;            // Thickness of border around frames. Generally set to 0.0f or 1.0f. (Other values are not well tested and more CPU/GPU costly).
    GHVec2      ItemSpacing;                // Horizontal and vertical spacing between widgets/lines.
    GHVec2      ItemInnerSpacing;           // Horizontal and vertical spacing between within elements of a composed widget (e.g. a slider and its label).
    GHVec2      CellPadding;                // Padding within a table cell. CellPadding.y may be altered between different rows.
    GHVec2      TouchExtraPadding;          // Expand reactive bounding box for touch-based system where touch position is not accurate enough. Unfortunately we don't sort widgets so priority on overlap will always be given to the first widget. So don't grow this too much!
    float       IndentSpacing;              // Horizontal indentation when e.g. entering a tree node. Generally == (FontSize + FramePadding.x*2).
    float       ColumnsMinSpacing;          // Minimum horizontal spacing between two columns. Preferably > (FramePadding.x + 1).
    float       ScrollbarSize;              // Width of the vertical scrollbar, Height of the horizontal scrollbar.
    float       ScrollbarRounding;          // Radius of grab corners for scrollbar.
    float       GrabMinSize;                // Minimum width/height of a grab box for slider/scrollbar.
    float       GrabRounding;               // Radius of grabs corners rounding. Set to 0.0f to have rectangular slider grabs.
    float       LogSliderDeadzone;          // The size in pixels of the dead-zone around zero on logarithmic sliders that cross zero.
    float       TabRounding;                // Radius of upper corners of a tab. Set to 0.0f to have rectangular tabs.
    float       TabBorderSize;              // Thickness of border around tabs.
    float       TabMinWidthForCloseButton;  // Minimum width for close button to appear on an unselected tab when hovered. Set to 0.0f to always show when hovering, set to FLT_MAX to never show close button unless selected.
    float       TabBarBorderSize;           // Thickness of tab-bar separator, which takes on the tab active color to denote focus.
    float       TableAngledHeadersAngle;    // Angle of angled headers (supported values range from -50.0f degrees to +50.0f degrees).
    GHUIDir    ColorButtonPosition;        // Side of the color button in the ColorEdit4 widget (left/right). Defaults to GHUIDir_Right.
    GHVec2      ButtonTextAlign;            // Alignment of button text when button is larger than text. Defaults to (0.5f, 0.5f) (centered).
    GHVec2      SelectableTextAlign;        // Alignment of selectable text. Defaults to (0.0f, 0.0f) (top-left aligned). It's generally important to keep this left-aligned if you want to lay multiple items on a same line.
    float       SeparatorTextBorderSize;    // Thickkness of border in SeparatorText()
    GHVec2      SeparatorTextAlign;         // Alignment of text within the separator. Defaults to (0.0f, 0.5f) (left aligned, center).
    GHVec2      SeparatorTextPadding;       // Horizontal offset of text from each edge of the separator + spacing on other axis. Generally small values. .y is recommended to be == FramePadding.y.
    GHVec2      DisplayFormPadding;       // Form position are clamped to be visible within the display area or monitors by at least this amount. Only applies to regular forms.
    GHVec2      DisplaySafeAreaPadding;     // If you cannot see the edges of your screen (e.g. on a TV) increase the safe area padding. Apply to popups/tooltips as well regular forms. NB: Prefer configuring your TV sets correctly!
    float       MouseCursorScale;           // Scale software rendered mouse cursor (when io.MouseDrawCursor is enabled). May be removed later.
    bool        AntiAliasedLines;           // Enable anti-aliased lines/borders. Disable if you are really tight on CPU/GPU. Latched at the beginning of the frame (copied to GHDrawList).
    bool        AntiAliasedLinesUseTex;     // Enable anti-aliased lines/borders using textures where possible. Require backend to render with bilinear filtering (NOT point/nearest filtering). Latched at the beginning of the frame (copied to GHDrawList).
    bool        AntiAliasedFill;            // Enable anti-aliased edges around filled shapes (rounded rectangles, circles, etc.). Disable if you are really tight on CPU/GPU. Latched at the beginning of the frame (copied to GHDrawList).
    float       CurveTessellationTol;       // Tessellation tolerance when using PathBezierCurveTo() without a specific number of segments. Decrease for highly tessellated curves (higher quality, more polygons), increase to reduce quality.
    float       CircleTessellationMaxError; // Maximum error (in pixels) allowed when using AddCircle()/AddCircleFilled() or drawing rounded corner rectangles with no explicit segment count specified. Decrease for higher quality but more geometry.
    GHVec4      Colors[GHUICol_COUNT];

    GHVec2      OpenDModuleSize;
    GHVec2      OpenDTaskBarSize;

    // Behaviors
    // (It is possible to modify those fields mid-frame if specific behavior need it, unlike e.g. configuration fields in GHUIIO)
    float             HoverStationaryDelay;     // Delay for IsItemHovered(GHUIHoveredFlags_Stationary). Time required to consider mouse stationary.
    float             HoverDelayShort;          // Delay for IsItemHovered(GHUIHoveredFlags_DelayShort). Usually used along with HoverStationaryDelay.
    float             HoverDelayNormal;         // Delay for IsItemHovered(GHUIHoveredFlags_DelayNormal). "
    GHUIHoveredFlags HoverFlagsForTooltipMouse;// Default flags when using IsItemHovered(GHUIHoveredFlags_ForTooltip) or BeginItemTooltip()/SetItemTooltip() while using mouse.
    GHUIHoveredFlags HoverFlagsForTooltipNav;  // Default flags when using IsItemHovered(GHUIHoveredFlags_ForTooltip) or BeginItemTooltip()/SetItemTooltip() while using keyboard/gamepad.

    GHUI_API GHUIStyle();
    GHUI_API void ScaleAllSizes(float scale_factor);
};

//-----------------------------------------------------------------------------
// [SECTION] GHUIIO
//-----------------------------------------------------------------------------
// Communicate most settings and inputs/outputs to GHUI using this structure.
// Access via GHUI::GetIO(). Read 'Programmer guide' section in .cpp file for general usage.
//-----------------------------------------------------------------------------

// [Internal] Storage used by IsKeyDown(), IsKeyPressed() etc functions.
// If prior to 1.87 you used io.KeysDownDuration[] (which was marked as internal), you should use GetKeyData(key)->DownDuration and *NOT* io.KeysData[key]->DownDuration.
struct GHUIKeyData
{
    bool        Down;               // True for if key is down
    float       DownDuration;       // Duration the key has been down (<0.0f: not pressed, 0.0f: just pressed, >0.0f: time held)
    float       DownDurationPrev;   // Last frame duration the key has been down
    float       AnalogValue;        // 0.0f..1.0f for gamepad values
};

struct GHUIIO
{
    //------------------------------------------------------------------
    // Configuration                            // Default value
    //------------------------------------------------------------------

    GHUIConfigFlags   ConfigFlags;             // = 0              // See GHUIConfigFlags_ enum. Set by user/application. Gamepad/keyboard navigation options, etc.
    GHUIBackendFlags  BackendFlags;            // = 0              // See GHUIBackendFlags_ enum. Set by backend (ghui_impl_xxx files or custom backend) to communicate features supported by the backend.
    GHVec2      DisplaySize;                    // <unset>          // Main display size, in pixels (generally == GetMainViewport()->Size). May change every frame.
    float       DeltaTime;                      // = 1.0f/60.0f     // Time elapsed since last frame, in seconds. May change every frame.
    float       IniSavingRate;                  // = 5.0f           // Minimum time between saving positions/sizes to .ini file, in seconds.
    const char* IniFilename;                    // = "ghui.ini"    // Path to .ini file (important: default "ghui.ini" is relative to current working dir!). Set NULL to disable automatic .ini loading/saving or if you want to manually call LoadIniSettingsXXX() / SaveIniSettingsXXX() functions.
    const char* LogFilename;                    // = "ghui_log.txt"// Path to .log file (default parameter to GHUI::LogToFile when no file is specified).
    void*       UserData;                       // = NULL           // Store your own data.

    GHFontAtlas*Fonts;                          // <auto>           // Font atlas: load, rasterize and pack one or more fonts into a single texture.
    float       FontGlobalScale;                // = 1.0f           // Global scale all fonts
    bool        FontAllowUserScaling;           // = false          // Allow user scaling text of individual form with CTRL+Wheel.
    GHFont*     FontDefault;                    // = NULL           // Font to use on NewFrame(). Use NULL to uses Fonts->Fonts[0].
    GHVec2      DisplayFramebufferScale;        // = (1, 1)         // For retina display or other situations where form coordinates are different from framebuffer coordinates. This generally ends up in GHDrawData::FramebufferScale.

    // Miscellaneous options
    bool        MouseDrawCursor;                // = false          // Request GHUI to draw a mouse cursor for you (if you are on a platform without a mouse cursor). Cannot be easily renamed to 'io.ConfigXXX' because this is frequently used by backend implementations.
    bool        ConfigMacOSXBehaviors;          // = defined(__APPLE__) // OS X style: Text editing cursor movement using Alt instead of Ctrl, Shortcuts using Cmd/Super instead of Ctrl, Line/Text Start and End using Cmd+Arrows instead of Home/End, Double click selects by word instead of selecting whole text, Multi-selection in lists uses Cmd/Super instead of Ctrl.
    bool        ConfigInputTrickleEventQueue;   // = true           // Enable input queue trickling: some types of events submitted during the same frame (e.g. button down + up) will be spread over multiple frames, improving interactions with low framerates.
    bool        ConfigInputTextCursorBlink;     // = true           // Enable blinking cursor (optional as some users consider it to be distracting).
    bool        ConfigInputTextEnterKeepActive; // = false          // [BETA] Pressing Enter will keep item active and select contents (single-line only).
    bool        ConfigDragClickToInputText;     // = false          // [BETA] Enable turning DragXXX widgets into text input with a simple mouse click-release (without moving). Not desirable on devices without a keyboard.
    bool        ConfigFormsResizeFromEdges;   // = true           // Enable resizing of forms from their edges and from the lower-left corner. This requires (io.BackendFlags & GHUIBackendFlags_HasMouseCursors) because it needs mouse cursor feedback. (This used to be a per-form GHUIFormFlags_ResizeFromAnySide flag)
    bool        ConfigFormsMoveFromTitleBarOnly; // = false       // Enable allowing to move forms only when clicking on their title bar. Does not apply to forms without a title bar.
    float       ConfigMemoryCompactTimer;       // = 60.0f          // Timer (in seconds) to free transient forms/tables memory buffers when unused. Set to -1.0f to disable.

    // Inputs Behaviors
    // (other variables, ones which are expected to be tweaked within UI code, are exposed in GHUIStyle)
    float       MouseDoubleClickTime;           // = 0.30f          // Time for a double-click, in seconds.
    float       MouseDoubleClickMaxDist;        // = 6.0f           // Distance threshold to stay in to validate a double-click, in pixels.
    float       MouseDragThreshold;             // = 6.0f           // Distance threshold before considering we are dragging.
    float       KeyRepeatDelay;                 // = 0.275f         // When holding a key/button, time before it starts repeating, in seconds (for buttons in Repeat mode, etc.).
    float       KeyRepeatRate;                  // = 0.050f         // When holding a key/button, rate at which it repeats, in seconds.

    //------------------------------------------------------------------
    // Debug options
    //------------------------------------------------------------------

    // Tools to test correct Begin/End and BeginChild/EndChild behaviors.
    // Presently Begin()/End() and BeginChild()/EndChild() needs to ALWAYS be called in tandem, regardless of return value of BeginXXX()
    // This is inconsistent with other BeginXXX functions and create confusion for many users.
    // We expect to update the API eventually. In the meanwhile we provide tools to facilitate checking user-code behavior.
    bool        ConfigDebugBeginReturnValueOnce;// = false          // First-time calls to Begin()/BeginChild() will return false. NEEDS TO BE SET AT APPLICATION BOOT TIME if you don't want to miss forms.
    bool        ConfigDebugBeginReturnValueLoop;// = false          // Some calls to Begin()/BeginChild() will return false. Will cycle through form depths then repeat. Suggested use: add "io.ConfigDebugBeginReturnValue = io.KeyShift" in your main loop then occasionally press SHIFT. Forms should be flickering while running.

    // Option to deactivate io.AddFocusEvent(false) handling. May facilitate interactions with a debugger when focus loss leads to clearing inputs data.
    // Backends may have other side-effects on focus loss, so this will reduce side-effects but not necessary remove all of them.
    // Consider using e.g. Win32's IsDebuggerPresent() as an additional filter (or see GHOsIsDebuggerPresent() in ghui_test_engine/ghui_te_utils.cpp for a Unix compatible version).
    bool        ConfigDebugIgnoreFocusLoss;     // = false          // Ignore io.AddFocusEvent(false), consequently not calling io.ClearInputKeys() in input processing.

    // Options to audit .ini data
    bool        ConfigDebugIniSettings;         // = false          // Save .ini data with extra comments (particularly helpful for Docking, but makes saving slower)

    //------------------------------------------------------------------
    // Platform Functions
    // (the ghui_impl_xxxx backend files are setting those up for you)
    //------------------------------------------------------------------

    // Optional: Platform/Renderer backend name (informational only! will be displayed in About Form) + User data for backend/wrappers to store their own stuff.
    const char* BackendPlatformName;            // = NULL
    const char* BackendRendererName;            // = NULL
    void*       BackendPlatformUserData;        // = NULL           // User data for platform backend
    void*       BackendRendererUserData;        // = NULL           // User data for renderer backend
    void*       BackendLanguageUserData;        // = NULL           // User data for non C++ programming language backend

    // Optional: Access OS clipboard
    // (default to use native Win32 clipboard on Forms, otherwise uses a private clipboard. Override to access OS clipboard on other architectures)
    const char* (*GetClipboardTextFn)(void* user_data);
    void        (*SetClipboardTextFn)(void* user_data, const char* text);
    void*       ClipboardUserData;

    // Optional: Notify OS Input Method Editor of the screen position of your cursor for text input position (e.g. when using Japanese/Chinese IME on Forms)
    // (default to use native imm32 api on Forms)
    void        (*SetPlatformImeDataFn)(GHUIViewport* viewport, GHUIPlatformImeData* data);

    // Optional: Platform locale
    GHWchar     PlatformLocaleDecimalPoint;     // '.'              // [Experimental] Configure decimal point e.g. '.' or ',' useful for some languages (e.g. German), generally pulled from *localeconv()->decimal_point

    //------------------------------------------------------------------
    // Input - Call before calling NewFrame()
    //------------------------------------------------------------------

    // Input Functions
    GHUI_API void  AddKeyEvent(GHUIKey key, bool down);                   // Queue a new key down/up event. Key should be "translated" (as in, generally GHUIKey_A matches the key end-user would use to emit an 'A' character)
    GHUI_API void  AddKeyAnalogEvent(GHUIKey key, bool down, float v);    // Queue a new key down/up event for analog values (e.g. GHUIKey_Gamepad_ values). Dead-zones should be handled by the backend.
    GHUI_API void  AddMousePosEvent(float x, float y);                     // Queue a mouse position update. Use -FLT_MAX,-FLT_MAX to signify no mouse (e.g. app not focused and not hovered)
    GHUI_API void  AddMouseButtonEvent(int button, bool down);             // Queue a mouse button change
    GHUI_API void  AddMouseWheelEvent(float wheel_x, float wheel_y);       // Queue a mouse wheel update. wheel_y<0: scroll down, wheel_y>0: scroll up, wheel_x<0: scroll right, wheel_x>0: scroll left.
    GHUI_API void  AddMouseSourceEvent(GHUIMouseSource source);           // Queue a mouse source change (Mouse/TouchScreen/Pen)
    GHUI_API void  AddFocusEvent(bool focused);                            // Queue a gain/loss of focus for the application (generally based on OS/platform focus of your form)
    GHUI_API void  AddInputCharacter(unsigned int c);                      // Queue a new character input
    GHUI_API void  AddInputCharacterUTF16(GHWchar16 c);                    // Queue a new character input from a UTF-16 character, it can be a surrogate
    GHUI_API void  AddInputCharactersUTF8(const char* str);                // Queue a new characters input from a UTF-8 string

    GHUI_API void  SetKeyEventNativeData(GHUIKey key, int native_keycode, int native_scancode, int native_legacy_index = -1); // [Optional] Specify index for legacy <1.87 IsKeyXXX() functions with native indices + specify native keycode, scancode.
    GHUI_API void  SetAppAcceptingEvents(bool accepting_events);           // Set master flag for accepting key/mouse/text events (default to true). Useful if you have native dialog boxes that are interrupting your application loop/refresh, and you want to disable events being queued while your app is frozen.
    GHUI_API void  ClearEventsQueue();                                     // Clear all incoming events.
    GHUI_API void  ClearInputKeys();                                       // Clear current keyboard/mouse/gamepad state + current frame text input buffer. Equivalent to releasing all keys/buttons.
#ifndef GHUI_DISABLE_OBSOLETE_FUNCTIONS
    GHUI_API void  ClearInputCharacters();                                 // [Obsolete] Clear the current frame text input buffer. Now included within ClearInputKeys().
#endif

    //------------------------------------------------------------------
    // Output - Updated by NewFrame() or EndFrame()/Render()
    // (when reading from the io.WantCaptureMouse, io.WantCaptureKeyboard flags to dispatch your inputs, it is
    //  generally easier and more correct to use their state BEFORE calling NewFrame(). See FAQ for details!)
    //------------------------------------------------------------------

    bool        WantCaptureMouse;                   // Set when GHUI will use mouse inputs, in this case do not dispatch them to your main game/application (either way, always pass on mouse inputs to ghui). (e.g. unclicked mouse is hovering over an ghui form, widget is active, mouse was clicked over an ghui form, etc.).
    bool        WantCaptureKeyboard;                // Set when GHUI will use keyboard inputs, in this case do not dispatch them to your main game/application (either way, always pass keyboard inputs to ghui). (e.g. InputText active, or an ghui form is focused and navigation is enabled, etc.).
    bool        WantTextInput;                      // Mobile/console: when set, you may display an on-screen keyboard. This is set by GHUI when it wants textual keyboard input to happen (e.g. when a InputText widget is active).
    bool        WantSetMousePos;                    // MousePos has been altered, backend should reposition mouse on next frame. Rarely used! Set only when GHUIConfigFlags_NavEnableSetMousePos flag is enabled.
    bool        WantSaveIniSettings;                // When manual .ini load/save is active (io.IniFilename == NULL), this will be set to notify your application that you can call SaveIniSettingsToMemory() and save yourself. Important: clear io.WantSaveIniSettings yourself after saving!
    bool        NavActive;                          // Keyboard/Gamepad navigation is currently allowed (will handle GHUIKey_NavXXX events) = a form is focused and it doesn't use the GHUIFormFlags_NoNavInputs flag.
    bool        NavVisible;                         // Keyboard/Gamepad navigation is visible and allowed (will handle GHUIKey_NavXXX events).
    float       Framerate;                          // Estimate of application framerate (rolling average over 60 frames, based on io.DeltaTime), in frame per second. Solely for convenience. Slow applications may not want to use a moving average or may want to reset underlying buffers occasionally.
    int         MetricsRenderVertices;              // Vertices output during last call to Render()
    int         MetricsRenderIndices;               // Indices output during last call to Render() = number of triangles * 3
    int         MetricsRenderForms;               // Number of visible forms
    int         MetricsActiveForms;               // Number of active forms
    GHVec2      MouseDelta;                         // Mouse delta. Note that this is zero if either current or previous position are invalid (-FLT_MAX,-FLT_MAX), so a disappearing/reappearing mouse won't have a huge delta.

    // Legacy: before 1.87, we required backend to fill io.KeyMap[] (ghui->native map) during initialization and io.KeysDown[] (native indices) every frame.
    // This is still temporarily supported as a legacy feature. However the new preferred scheme is for backend to call io.AddKeyEvent().
    //   Old (<1.87):  GHUI::IsKeyPressed(GHUI::GetIO().KeyMap[GHUIKey_Space]) --> New (1.87+) GHUI::IsKeyPressed(GHUIKey_Space)
#ifndef GHUI_DISABLE_OBSOLETE_KEYIO
    int         KeyMap[GHUIKey_COUNT];             // [LEGACY] Input: map of indices into the KeysDown[512] entries array which represent your "native" keyboard state. The first 512 are now unused and should be kept zero. Legacy backend will write into KeyMap[] using GHUIKey_ indices which are always >512.
    bool        KeysDown[GHUIKey_COUNT];           // [LEGACY] Input: Keyboard keys that are pressed (ideally left in the "native" order your engine has access to keyboard keys, so you can use your own defines/enums for keys). This used to be [512] sized. It is now GHUIKey_COUNT to allow legacy io.KeysDown[GetKeyIndex(...)] to work without an overflow.
    float       NavInputs[GHUINavInput_COUNT];     // [LEGACY] Since 1.88, NavInputs[] was removed. Backends from 1.60 to 1.86 won't build. Feed gamepad inputs via io.AddKeyEvent() and GHUIKey_GamepadXXX enums.
#endif
#ifndef GHUI_DISABLE_OBSOLETE_FUNCTIONS
    void*       ImeFormHandle;                    // = NULL   // [Obsoleted in 1.87] Set GHUIViewport::PlatformHandleRaw instead. Set this to your HWND to get automatic IME cursor positioning.
#else
    void*       _UnusedPadding;
#endif

    //------------------------------------------------------------------
    // [Internal] GHUI will maintain those fields. Forward compatibility not guaranteed!
    //------------------------------------------------------------------

    GHUIContext* Ctx;                              // Parent UI context (needs to be set explicitly by parent).

    // Main Input State
    // (this block used to be written by backend, since 1.87 it is best to NOT write to those directly, call the AddXXX functions above instead)
    // (reading from those variables is fair game, as they are extremely unlikely to be moving anywhere)
    GHVec2      MousePos;                           // Mouse position, in pixels. Set to GHVec2(-FLT_MAX, -FLT_MAX) if mouse is unavailable (on another screen, etc.)
    bool        MouseDown[5];                       // Mouse buttons: 0=left, 1=right, 2=middle + extras (GHUIMouseButton_COUNT == 5). GHUI mostly uses left and right buttons. Other buttons allow us to track if the mouse is being used by your application + available to user as a convenience via IsMouse** API.
    float       MouseWheel;                         // Mouse wheel Vertical: 1 unit scrolls about 5 lines text. >0 scrolls Up, <0 scrolls Down. Hold SHIFT to turn vertical scroll into horizontal scroll.
    float       MouseWheelH;                        // Mouse wheel Horizontal. >0 scrolls Left, <0 scrolls Right. Most users don't have a mouse with a horizontal wheel, may not be filled by all backends.
    GHUIMouseSource MouseSource;                   // Mouse actual input peripheral (Mouse/TouchScreen/Pen).
    bool        KeyCtrl;                            // Keyboard modifier down: Control
    bool        KeyShift;                           // Keyboard modifier down: Shift
    bool        KeyAlt;                             // Keyboard modifier down: Alt
    bool        KeySuper;                           // Keyboard modifier down: Cmd/Super/Forms

    // Other state maintained from data above + IO function calls
    GHUIKeyChord KeyMods;                          // Key mods flags (any of GHUIMod_Ctrl/GHUIMod_Shift/GHUIMod_Alt/GHUIMod_Super flags, same as io.KeyCtrl/KeyShift/KeyAlt/KeySuper but merged into flags. DOES NOT CONTAINS GHUIMod_Shortcut which is pretranslated). Read-only, updated by NewFrame()
    GHUIKeyData  KeysData[GHUIKey_KeysData_SIZE]; // Key state for all known keys. Use IsKeyXXX() functions to access this.
    bool        WantCaptureMouseUnlessPopupClose;   // Alternative to WantCaptureMouse: (WantCaptureMouse == true && WantCaptureMouseUnlessPopupClose == false) when a click over void is expected to close a popup.
    GHVec2      MousePosPrev;                       // Previous mouse position (note that MouseDelta is not necessary == MousePos-MousePosPrev, in case either position is invalid)
    GHVec2      MouseClickedPos[5];                 // Position at time of clicking
    double      MouseClickedTime[5];                // Time of last click (used to figure out double-click)
    bool        MouseClicked[5];                    // Mouse button went from !Down to Down (same as MouseClickedCount[x] != 0)
    bool        MouseDoubleClicked[5];              // Has mouse button been double-clicked? (same as MouseClickedCount[x] == 2)
    GHU16       MouseClickedCount[5];               // == 0 (not clicked), == 1 (same as MouseClicked[]), == 2 (double-clicked), == 3 (triple-clicked) etc. when going from !Down to Down
    GHU16       MouseClickedLastCount[5];           // Count successive number of clicks. Stays valid after mouse release. Reset after another click is done.
    bool        MouseReleased[5];                   // Mouse button went from Down to !Down
    bool        MouseDownOwned[5];                  // Track if button was clicked inside a ghui form or over void blocked by a popup. We don't request mouse capture from the application if click started outside GHUI bounds.
    bool        MouseDownOwnedUnlessPopupClose[5];  // Track if button was clicked inside a ghui form.
    bool        MouseWheelRequestAxisSwap;          // On a non-Mac system, holding SHIFT requests WheelY to perform the equivalent of a WheelX event. On a Mac system this is already enforced by the system.
    float       MouseDownDuration[5];               // Duration the mouse button has been down (0.0f == just clicked)
    float       MouseDownDurationPrev[5];           // Previous time the mouse button has been down
    float       MouseDragMaxDistanceSqr[5];         // Squared maximum distance of how much mouse has traveled from the clicking point (used for moving thresholds)
    float       PenPressure;                        // Touch/Pen pressure (0.0f to 1.0f, should be >0.0f only when MouseDown[0] == true). Helper storage currently unused by GHUI.
    bool        AppFocusLost;                       // Only modify via AddFocusEvent()
    bool        AppAcceptingEvents;                 // Only modify via SetAppAcceptingEvents()
    GHS8        BackendUsingLegacyKeyArrays;        // -1: unknown, 0: using AddKeyEvent(), 1: using legacy io.KeysDown[]
    bool        BackendUsingLegacyNavInputArray;    // 0: using AddKeyAnalogEvent(), 1: writing to legacy io.NavInputs[] directly
    GHWchar16   InputQueueSurrogate;                // For AddInputCharacterUTF16()
    GHVector<GHWchar> InputQueueCharacters;         // Queue of _characters_ input (obtained by platform backend). Fill using AddInputCharacter() helper.

    GHUI_API   GHUIIO();
};

//-----------------------------------------------------------------------------
// [SECTION] Misc data structures
//-----------------------------------------------------------------------------

// Shared state of InputText(), passed as an argument to your callback when a GHUIInputTextFlags_Callback* flag is used.
// The callback function should return 0 by default.
// Callbacks (follow a flag name and see comments in GHUIInputTextFlags_ declarations for more details)
// - GHUIInputTextFlags_CallbackEdit:        Callback on buffer edit (note that InputText() already returns true on edit, the callback is useful mainly to manipulate the underlying buffer while focus is active)
// - GHUIInputTextFlags_CallbackAlways:      Callback on each iteration
// - GHUIInputTextFlags_CallbackCompletion:  Callback on pressing TAB
// - GHUIInputTextFlags_CallbackHistory:     Callback on pressing Up/Down arrows
// - GHUIInputTextFlags_CallbackCharFilter:  Callback on character inputs to replace or discard them. Modify 'EventChar' to replace or discard, or return 1 in callback to discard.
// - GHUIInputTextFlags_CallbackResize:      Callback on buffer capacity changes request (beyond 'buf_size' parameter value), allowing the string to grow.
struct GHUIInputTextCallbackData
{
    GHUIContext*       Ctx;            // Parent UI context
    GHUIInputTextFlags EventFlag;      // One GHUIInputTextFlags_Callback*    // Read-only
    GHUIInputTextFlags Flags;          // What user passed to InputText()      // Read-only
    void*               UserData;       // What user passed to InputText()      // Read-only

    // Arguments for the different callback events
    // - To modify the text buffer in a callback, prefer using the InsertChars() / DeleteChars() function. InsertChars() will take care of calling the resize callback if necessary.
    // - If you know your edits are not going to resize the underlying buffer allocation, you may modify the contents of 'Buf[]' directly. You need to update 'BufTextLen' accordingly (0 <= BufTextLen < BufSize) and set 'BufDirty'' to true so InputText can update its internal state.
    GHWchar             EventChar;      // Character input                      // Read-write   // [CharFilter] Replace character with another one, or set to zero to drop. return 1 is equivalent to setting EventChar=0;
    GHUIKey            EventKey;       // Key pressed (Up/Down/TAB)            // Read-only    // [Completion,History]
    char*               Buf;            // Text buffer                          // Read-write   // [Resize] Can replace pointer / [Completion,History,Always] Only write to pointed data, don't replace the actual pointer!
    int                 BufTextLen;     // Text length (in bytes)               // Read-write   // [Resize,Completion,History,Always] Exclude zero-terminator storage. In C land: == strlen(some_text), in C++ land: string.length()
    int                 BufSize;        // Buffer size (in bytes) = capacity+1  // Read-only    // [Resize,Completion,History,Always] Include zero-terminator storage. In C land == ARRAYSIZE(my_char_array), in C++ land: string.capacity()+1
    bool                BufDirty;       // Set if you modify Buf/BufTextLen!    // Write        // [Completion,History,Always]
    int                 CursorPos;      //                                      // Read-write   // [Completion,History,Always]
    int                 SelectionStart; //                                      // Read-write   // [Completion,History,Always] == to SelectionEnd when no selection)
    int                 SelectionEnd;   //                                      // Read-write   // [Completion,History,Always]

    // Helper functions for text manipulation.
    // Use those function to benefit from the CallbackResize behaviors. Calling those function reset the selection.
    GHUI_API GHUIInputTextCallbackData();
    GHUI_API void      DeleteChars(int pos, int bytes_count);
    GHUI_API void      InsertChars(int pos, const char* text, const char* text_end = NULL);
    void                SelectAll()             { SelectionStart = 0; SelectionEnd = BufTextLen; }
    void                ClearSelection()        { SelectionStart = SelectionEnd = BufTextLen; }
    bool                HasSelection() const    { return SelectionStart != SelectionEnd; }
};

// Resizing callback data to apply custom constraint. As enabled by SetNextFormSizeConstraints(). Callback is called during the next Begin().
// NB: For basic min/max size constraint on each axis you don't need to use the callback! The SetNextFormSizeConstraints() parameters are enough.
struct GHUISizeCallbackData
{
    void*   UserData;       // Read-only.   What user passed to SetNextFormSizeConstraints(). Generally store an integer or float in here (need reinterpret_cast<>).
    GHVec2  Pos;            // Read-only.   Form position, for reference.
    GHVec2  CurrentSize;    // Read-only.   Current form size.
    GHVec2  DesiredSize;    // Read-write.  Desired size, based on user's mouse position. Write to this field to restrain resizing.
};

// Data payload for Drag and Drop operations: AcceptDragDropPayload(), GetDragDropPayload()
struct GHUIPayload
{
    // Members
    void*           Data;               // Data (copied and owned by ghui)
    int             DataSize;           // Data size

    // [Internal]
    GHUIID         SourceId;           // Source item id
    GHUIID         SourceParentId;     // Source parent id (if available)
    int             DataFrameCount;     // Data timestamp
    char            DataType[32 + 1];   // Data type tag (short user-supplied string, 32 characters max)
    bool            Preview;            // Set when AcceptDragDropPayload() was called and mouse has been hovering the target item (nb: handle overlapping drag targets)
    bool            Delivery;           // Set when AcceptDragDropPayload() was called and mouse button is released over the target item.

    GHUIPayload()  { Clear(); }
    void Clear()    { SourceId = SourceParentId = 0; Data = NULL; DataSize = 0; memset(DataType, 0, sizeof(DataType)); DataFrameCount = -1; Preview = Delivery = false; }
    bool IsDataType(const char* type) const { return DataFrameCount != -1 && strcmp(type, DataType) == 0; }
    bool IsPreview() const                  { return Preview; }
    bool IsDelivery() const                 { return Delivery; }
};

// Sorting specification for one column of a table (sizeof == 12 bytes)
struct GHUITableColumnSortSpecs
{
    GHUIID                     ColumnUserID;       // User id of the column (if specified by a TableSetupColumn() call)
    GHS16                       ColumnIndex;        // Index of the column
    GHS16                       SortOrder;          // Index within parent GHUITableSortSpecs (always stored in order starting from 0, tables sorted on a single criteria will always have a 0 here)
    GHUISortDirection          SortDirection : 8;  // GHUISortDirection_Ascending or GHUISortDirection_Descending

    GHUITableColumnSortSpecs() { memset(this, 0, sizeof(*this)); }
};

// Sorting specifications for a table (often handling sort specs for a single column, occasionally more)
// Obtained by calling TableGetSortSpecs().
// When 'SpecsDirty == true' you can sort your data. It will be true with sorting specs have changed since last call, or the first time.
// Make sure to set 'SpecsDirty = false' after sorting, else you may wastefully sort your data every frame!
struct GHUITableSortSpecs
{
    const GHUITableColumnSortSpecs* Specs;     // Pointer to sort spec array.
    int                         SpecsCount;     // Sort spec count. Most often 1. May be > 1 when GHUITableFlags_SortMulti is enabled. May be == 0 when GHUITableFlags_SortTristate is enabled.
    bool                        SpecsDirty;     // Set to true when specs have changed since last time! Use this to sort again, then clear the flag.

    GHUITableSortSpecs()       { memset(this, 0, sizeof(*this)); }
};

//-----------------------------------------------------------------------------
// [SECTION] Helpers (GHUIOnceUponAFrame, GHUITextFilter, GHUITextBuffer, GHUIStorage, GHUIListClipper, Math Operators, GHColor)
//-----------------------------------------------------------------------------

// Helper: Unicode defines
#define GH_UNICODE_CODEPOINT_INVALID 0xFFFD     // Invalid Unicode code point (standard value).
#ifdef GHUI_USE_WCHAR32
#define GH_UNICODE_CODEPOINT_MAX     0x10FFFF   // Maximum Unicode code point supported by this build.
#else
#define GH_UNICODE_CODEPOINT_MAX     0xFFFF     // Maximum Unicode code point supported by this build.
#endif

// Helper: Execute a block of code at maximum once a frame. Convenient if you want to quickly create a UI within deep-nested code that runs multiple times every frame.
// Usage: static GHUIOnceUponAFrame oaf; if (oaf) GHUI::Text("This will be called only once per frame");
struct GHUIOnceUponAFrame
{
    GHUIOnceUponAFrame() { RefFrame = -1; }
    mutable int RefFrame;
    operator bool() const { int current_frame = GHUI::GetFrameCount(); if (RefFrame == current_frame) return false; RefFrame = current_frame; return true; }
};

// Helper: Parse and apply text filters. In format "aaaaa[,bbbb][,ccccc]"
struct GHUITextFilter
{
    GHUI_API           GHUITextFilter(const char* default_filter = "");
    GHUI_API bool      Draw(const char* label = "Filter (inc,-exc)", float width = 0.0f);  // Helper calling InputText+Build
    GHUI_API bool      PassFilter(const char* text, const char* text_end = NULL) const;
    GHUI_API void      Build();
    void                Clear()          { InputBuf[0] = 0; Build(); }
    bool                IsActive() const { return !Filters.empty(); }

    // [Internal]
    struct GHUITextRange
    {
        const char*     b;
        const char*     e;

        GHUITextRange()                                { b = e = NULL; }
        GHUITextRange(const char* _b, const char* _e)  { b = _b; e = _e; }
        bool            empty() const                   { return b == e; }
        GHUI_API void  split(char separator, GHVector<GHUITextRange>* out) const;
    };
    char                    InputBuf[256];
    GHVector<GHUITextRange>Filters;
    int                     CountGrep;
};

// Helper: Growable text buffer for logging/accumulating text
// (this could be called 'GHUITextBuilder' / 'GHUIStringBuilder')
struct GHUITextBuffer
{
    GHVector<char>      Buf;
    GHUI_API static char EmptyString[1];

    GHUITextBuffer()   { }
    inline char         operator[](int i) const { GH_ASSERT(Buf.Data != NULL); return Buf.Data[i]; }
    const char*         begin() const           { return Buf.Data ? &Buf.front() : EmptyString; }
    const char*         end() const             { return Buf.Data ? &Buf.back() : EmptyString; }   // Buf is zero-terminated, so end() will point on the zero-terminator
    int                 size() const            { return Buf.Size ? Buf.Size - 1 : 0; }
    bool                empty() const           { return Buf.Size <= 1; }
    void                clear()                 { Buf.clear(); }
    void                reserve(int capacity)   { Buf.reserve(capacity); }
    const char*         c_str() const           { return Buf.Data ? Buf.Data : EmptyString; }
    GHUI_API void      append(const char* str, const char* str_end = NULL);
    GHUI_API void      appendf(const char* fmt, ...) GH_FMTARGS(2);
    GHUI_API void      appendfv(const char* fmt, va_list args) GH_FMTLIST(2);
};

// Helper: Key->Value storage
// Typically you don't have to worry about this since a storage is held within each Form.
// We use it to e.g. store collapse state for a tree (Int 0/1)
// This is optimized for efficient lookup (dichotomy into a contiguous buffer) and rare insertion (typically tied to user interactions aka max once a frame)
// You can use it as custom user storage for temporary values. Declare your own storage if, for example:
// - You want to manipulate the open/close state of a particular sub-tree in your interface (tree node uses Int 0/1 to store their state).
// - You want to store custom debug data easily without adding or editing structures in your code (probably not efficient, but convenient)
// Types are NOT stored, so it is up to you to make sure your Key don't collide with different types.
struct GHUIStorage
{
    // [Internal]
    struct GHUIStoragePair
    {
        GHUIID key;
        union { int val_i; float val_f; void* val_p; };
        GHUIStoragePair(GHUIID _key, int _val)    { key = _key; val_i = _val; }
        GHUIStoragePair(GHUIID _key, float _val)  { key = _key; val_f = _val; }
        GHUIStoragePair(GHUIID _key, void* _val)  { key = _key; val_p = _val; }
    };

    GHVector<GHUIStoragePair>      Data;

    // - Get***() functions find pair, never add/allocate. Pairs are sorted so a query is O(log N)
    // - Set***() functions find pair, insertion on demand if missing.
    // - Sorted insertion is costly, paid once. A typical frame shouldn't need to insert any new pair.
    void                Clear() { Data.clear(); }
    GHUI_API int       GetInt(GHUIID key, int default_val = 0) const;
    GHUI_API void      SetInt(GHUIID key, int val);
    GHUI_API bool      GetBool(GHUIID key, bool default_val = false) const;
    GHUI_API void      SetBool(GHUIID key, bool val);
    GHUI_API float     GetFloat(GHUIID key, float default_val = 0.0f) const;
    GHUI_API void      SetFloat(GHUIID key, float val);
    GHUI_API void*     GetVoidPtr(GHUIID key) const; // default_val is NULL
    GHUI_API void      SetVoidPtr(GHUIID key, void* val);

    // - Get***Ref() functions finds pair, insert on demand if missing, return pointer. Useful if you intend to do Get+Set.
    // - References are only valid until a new value is added to the storage. Calling a Set***() function or a Get***Ref() function invalidates the pointer.
    // - A typical use case where this is convenient for quick hacking (e.g. add storage during a live Edit&Continue session if you can't modify existing struct)
    //      float* pvar = GHUI::GetFloatRef(key); GHUI::SliderFloat("var", pvar, 0, 100.0f); some_var += *pvar;
    GHUI_API int*      GetIntRef(GHUIID key, int default_val = 0);
    GHUI_API bool*     GetBoolRef(GHUIID key, bool default_val = false);
    GHUI_API float*    GetFloatRef(GHUIID key, float default_val = 0.0f);
    GHUI_API void**    GetVoidPtrRef(GHUIID key, void* default_val = NULL);

    // Advanced: for quicker full rebuild of a storage (instead of an incremental one), you may add all your contents and then sort once.
    GHUI_API void      BuildSortByKey();
    // Obsolete: use on your own storage if you know only integer are being stored (open/close all tree nodes)
    GHUI_API void      SetAllInt(int val);
};

// Helper: Manually clip large list of items.
// If you have lots evenly spaced items and you have random access to the list, you can perform coarse
// clipping based on visibility to only submit items that are in view.
// The clipper calculates the range of visible items and advance the cursor to compensate for the non-visible items we have skipped.
// (GHUI already clip items based on their bounds but: it needs to first layout the item to do so, and generally
//  fetching/submitting your own data incurs additional cost. Coarse clipping using GHUIListClipper allows you to easily
//  scale using lists with tens of thousands of items without a problem)
// Usage:
//   GHUIListClipper clipper;
//   clipper.Begin(1000);         // We have 1000 elements, evenly spaced.
//   while (clipper.Step())
//       for (int i = clipper.DisplayStart; i < clipper.DisplayEnd; i++)
//           GHUI::Text("line number %d", i);
// Generally what happens is:
// - Clipper lets you process the first element (DisplayStart = 0, DisplayEnd = 1) regardless of it being visible or not.
// - User code submit that one element.
// - Clipper can measure the height of the first element
// - Clipper calculate the actual range of elements to display based on the current clipping rectangle, position the cursor before the first visible element.
// - User code submit visible elements.
// - The clipper also handles various subtleties related to keyboard/gamepad navigation, wrapping etc.
struct GHUIListClipper
{
    GHUIContext*   Ctx;                // Parent UI context
    int             DisplayStart;       // First item to display, updated by each call to Step()
    int             DisplayEnd;         // End of items to display (exclusive)
    int             ItemsCount;         // [Internal] Number of items
    float           ItemsHeight;        // [Internal] Height of item after a first step and item submission can calculate it
    float           StartPosY;          // [Internal] Cursor position at the time of Begin() or after table frozen rows are all processed
    void*           TempData;           // [Internal] Internal data

    // items_count: Use INT_MAX if you don't know how many items you have (in which case the cursor won't be advanced in the final step)
    // items_height: Use -1.0f to be calculated automatically on first step. Otherwise pass in the distance between your items, typically GetTextLineHeightWithSpacing() or GetFrameHeightWithSpacing().
    GHUI_API GHUIListClipper();
    GHUI_API ~GHUIListClipper();
    GHUI_API void  Begin(int items_count, float items_height = -1.0f);
    GHUI_API void  End();             // Automatically called on the last call of Step() that returns false.
    GHUI_API bool  Step();            // Call until it returns false. The DisplayStart/DisplayEnd fields will be set and you can process/draw those items.

    // Call IncludeItemByIndex() or IncludeItemsByIndex() *BEFORE* first call to Step() if you need a range of items to not be clipped, regardless of their visibility.
    // (Due to alignment / padding of certain items it is possible that an extra item may be included on either end of the display range).
    inline void     IncludeItemByIndex(int item_index)                  { IncludeItemsByIndex(item_index, item_index + 1); }
    GHUI_API void  IncludeItemsByIndex(int item_begin, int item_end);  // item_end is exclusive e.g. use (42, 42+1) to make item 42 never clipped.

#ifndef GHUI_DISABLE_OBSOLETE_FUNCTIONS
    inline void IncludeRangeByIndices(int item_begin, int item_end)      { IncludeItemsByIndex(item_begin, item_end); } // [renamed in 1.89.9]
    inline void ForceDisplayRangeByIndices(int item_begin, int item_end) { IncludeItemsByIndex(item_begin, item_end); } // [renamed in 1.89.6]
    //inline GHUIListClipper(int items_count, float items_height = -1.0f) { memset(this, 0, sizeof(*this)); ItemsCount = -1; Begin(items_count, items_height); } // [removed in 1.79]
#endif
};

// Helpers: GHVec2/GHVec4 operators
// - It is important that we are keeping those disabled by default so they don't leak in user space.
// - This is in order to allow user enabling implicit cast operators between GHVec2/GHVec4 and their own types (using GH_VEC2_CLASS_EXTRA in ghconfig.h)
// - You can use '#define GHUI_DEFINE_MATH_OPERATORS' to import our operators, provided as a courtesy.
#ifdef GHUI_DEFINE_MATH_OPERATORS
#define GHUI_DEFINE_MATH_OPERATORS_IMPLEMENTED
GH_MSVC_RUNTIME_CHECKS_OFF
static inline GHVec2  operator*(const GHVec2& lhs, const float rhs)     { return GHVec2(lhs.x * rhs, lhs.y * rhs); }
static inline GHVec2  operator/(const GHVec2& lhs, const float rhs)     { return GHVec2(lhs.x / rhs, lhs.y / rhs); }
static inline GHVec2  operator+(const GHVec2& lhs, const GHVec2& rhs)   { return GHVec2(lhs.x + rhs.x, lhs.y + rhs.y); }
static inline GHVec2  operator-(const GHVec2& lhs, const GHVec2& rhs)   { return GHVec2(lhs.x - rhs.x, lhs.y - rhs.y); }
static inline GHVec2  operator*(const GHVec2& lhs, const GHVec2& rhs)   { return GHVec2(lhs.x * rhs.x, lhs.y * rhs.y); }
static inline GHVec2  operator/(const GHVec2& lhs, const GHVec2& rhs)   { return GHVec2(lhs.x / rhs.x, lhs.y / rhs.y); }
static inline GHVec2  operator-(const GHVec2& lhs)                      { return GHVec2(-lhs.x, -lhs.y); }
static inline GHVec2& operator*=(GHVec2& lhs, const float rhs)          { lhs.x *= rhs; lhs.y *= rhs; return lhs; }
static inline GHVec2& operator/=(GHVec2& lhs, const float rhs)          { lhs.x /= rhs; lhs.y /= rhs; return lhs; }
static inline GHVec2& operator+=(GHVec2& lhs, const GHVec2& rhs)        { lhs.x += rhs.x; lhs.y += rhs.y; return lhs; }
static inline GHVec2& operator-=(GHVec2& lhs, const GHVec2& rhs)        { lhs.x -= rhs.x; lhs.y -= rhs.y; return lhs; }
static inline GHVec2& operator*=(GHVec2& lhs, const GHVec2& rhs)        { lhs.x *= rhs.x; lhs.y *= rhs.y; return lhs; }
static inline GHVec2& operator/=(GHVec2& lhs, const GHVec2& rhs)        { lhs.x /= rhs.x; lhs.y /= rhs.y; return lhs; }
static inline GHVec4  operator+(const GHVec4& lhs, const GHVec4& rhs)   { return GHVec4(lhs.x + rhs.x, lhs.y + rhs.y, lhs.z + rhs.z, lhs.w + rhs.w); }
static inline GHVec4  operator-(const GHVec4& lhs, const GHVec4& rhs)   { return GHVec4(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z, lhs.w - rhs.w); }
static inline GHVec4  operator*(const GHVec4& lhs, const GHVec4& rhs)   { return GHVec4(lhs.x * rhs.x, lhs.y * rhs.y, lhs.z * rhs.z, lhs.w * rhs.w); }
GH_MSVC_RUNTIME_CHECKS_RESTORE
#endif

// Helpers macros to generate 32-bit encoded colors
// User can declare their own format by #defining the 5 _SHIFT/_MASK macros in their ghconfig file.
#ifndef GH_COL32_R_SHIFT
#ifdef GHUI_USE_BGRA_PACKED_COLOR
#define GH_COL32_R_SHIFT    16
#define GH_COL32_G_SHIFT    8
#define GH_COL32_B_SHIFT    0
#define GH_COL32_A_SHIFT    24
#define GH_COL32_A_MASK     0xFF000000
#else
#define GH_COL32_R_SHIFT    0
#define GH_COL32_G_SHIFT    8
#define GH_COL32_B_SHIFT    16
#define GH_COL32_A_SHIFT    24
#define GH_COL32_A_MASK     0xFF000000
#endif
#endif
#define GH_COL32(R,G,B,A)    (((GHU32)(A)<<GH_COL32_A_SHIFT) | ((GHU32)(B)<<GH_COL32_B_SHIFT) | ((GHU32)(G)<<GH_COL32_G_SHIFT) | ((GHU32)(R)<<GH_COL32_R_SHIFT))
#define GH_COL32_WHITE       GH_COL32(255,255,255,255)  // Opaque white = 0xFFFFFFFF
#define GH_COL32_BLACK       GH_COL32(0,0,0,255)        // Opaque black
#define GH_COL32_BLACK_TRANS GH_COL32(0,0,0,0)          // Transparent black = 0x00000000

// Helper: GHColor() implicitly converts colors to either GHU32 (packed 4x1 byte) or GHVec4 (4x1 float)
// Prefer using GH_COL32() macros if you want a guaranteed compile-time GHU32 for usage with GHDrawList API.
// **Avoid storing GHColor! Store either u32 of GHVec4. This is not a full-featured color class. MAY OBSOLETE.
// **None of the GHUI API are using GHColor directly but you can use it as a convenience to pass colors in either GHU32 or GHVec4 formats. Explicitly cast to GHU32 or GHVec4 if needed.
struct GHColor
{
    GHVec4          Value;

    constexpr GHColor()                                             { }
    constexpr GHColor(float r, float g, float b, float a = 1.0f)    : Value(r, g, b, a) { }
    constexpr GHColor(const GHVec4& col)                            : Value(col) {}
    constexpr GHColor(int r, int g, int b, int a = 255)             : Value((float)r * (1.0f / 255.0f), (float)g * (1.0f / 255.0f), (float)b * (1.0f / 255.0f), (float)a* (1.0f / 255.0f)) {}
    constexpr GHColor(GHU32 rgba)                                   : Value((float)((rgba >> GH_COL32_R_SHIFT) & 0xFF) * (1.0f / 255.0f), (float)((rgba >> GH_COL32_G_SHIFT) & 0xFF) * (1.0f / 255.0f), (float)((rgba >> GH_COL32_B_SHIFT) & 0xFF) * (1.0f / 255.0f), (float)((rgba >> GH_COL32_A_SHIFT) & 0xFF) * (1.0f / 255.0f)) {}
    inline operator GHU32() const                                   { return GHUI::ColorConvertFloat4ToU32(Value); }
    inline operator GHVec4() const                                  { return Value; }

    // FIXME-OBSOLETE: May need to obsolete/cleanup those helpers.
    inline void    SetHSV(float h, float s, float v, float a = 1.0f){ GHUI::ColorConvertHSVtoRGB(h, s, v, Value.x, Value.y, Value.z); Value.w = a; }
    static GHColor HSV(float h, float s, float v, float a = 1.0f)   { float r, g, b; GHUI::ColorConvertHSVtoRGB(h, s, v, r, g, b); return GHColor(r, g, b, a); }
};

//-----------------------------------------------------------------------------
// [SECTION] Drawing API (GHDrawCmd, GHDrawIdx, GHDrawVert, GHDrawChannel, GHDrawListSplitter, GHDrawListFlags, GHDrawList, GHDrawData)
// Hold a series of drawing commands. The user provides a renderer for GHDrawData which essentially contains an array of GHDrawList.
//-----------------------------------------------------------------------------

// The maximum line width to bake anti-aliased textures for. Build atlas with GHFontAtlasFlags_NoBakedLines to disable baking.
#ifndef GH_DRAWLIST_TEX_LINES_WIDTH_MAX
#define GH_DRAWLIST_TEX_LINES_WIDTH_MAX     (63)
#endif

// GHDrawCallback: Draw callbacks for advanced uses [configurable type: override in ghconfig.h]
// NB: You most likely do NOT need to use draw callbacks just to create your own widget or customized UI rendering,
// you can poke into the draw list for that! Draw callback may be useful for example to:
//  A) Change your GPU render state,
//  B) render a complex 3D scene inside a UI element without an intermediate texture/render target, etc.
// The expected behavior from your rendering function is 'if (cmd.UserCallback != NULL) { cmd.UserCallback(parent_list, cmd); } else { RenderTriangles() }'
// If you want to override the signature of GHDrawCallback, you can simply use e.g. '#define GHDrawCallback MyDrawCallback' (in ghconfig.h) + update rendering backend accordingly.
#ifndef GHDrawCallback
typedef void (*GHDrawCallback)(const GHDrawList* parent_list, const GHDrawCmd* cmd);
#endif

// Special Draw callback value to request renderer backend to reset the graphics/render state.
// The renderer backend needs to handle this special value, otherwise it will crash trying to call a function at this address.
// This is useful, for example, if you submitted callbacks which you know have altered the render state and you want it to be restored.
// Render state is not reset by default because they are many perfectly useful way of altering render state (e.g. changing shader/blending settings before an Image call).
#define GHDrawCallback_ResetRenderState     (GHDrawCallback)(-8)

// Typically, 1 command = 1 GPU draw call (unless command is a callback)
// - VtxOffset: When 'io.BackendFlags & GHUIBackendFlags_RendererHasVtxOffset' is enabled,
//   this fields allow us to render meshes larger than 64K vertices while keeping 16-bit indices.
//   Backends made for <1.71. will typically ignore the VtxOffset fields.
// - The ClipRect/TextureId/VtxOffset fields must be contiguous as we memcmp() them together (this is asserted for).
struct GHDrawCmd
{
    GHVec4          ClipRect;           // 4*4  // Clipping rectangle (x1, y1, x2, y2). Subtract GHDrawData->DisplayPos to get clipping rectangle in "viewport" coordinates
    GHTextureID     TextureId;          // 4-8  // User-provided texture ID. Set by user in GHfontAtlas::SetTexID() for fonts or passed to Image*() functions. Ignore if never using images or multiple fonts atlas.
    unsigned int    VtxOffset;          // 4    // Start offset in vertex buffer. GHUIBackendFlags_RendererHasVtxOffset: always 0, otherwise may be >0 to support meshes larger than 64K vertices with 16-bit indices.
    unsigned int    IdxOffset;          // 4    // Start offset in index buffer.
    unsigned int    ElemCount;          // 4    // Number of indices (multiple of 3) to be rendered as triangles. Vertices are stored in the callee GHDrawList's vtx_buffer[] array, indices in idx_buffer[].
    GHDrawCallback  UserCallback;       // 4-8  // If != NULL, call the function instead of rendering the vertices. clip_rect and texture_id will be set normally.
    void*           UserCallbackData;   // 4-8  // The draw callback code can access this.

    GHDrawCmd() { memset(this, 0, sizeof(*this)); } // Also ensure our padding fields are zeroed

    // Since 1.83: returns GHTextureID associated with this draw call. Warning: DO NOT assume this is always same as 'TextureId' (we will change this function for an upcoming feature)
    inline GHTextureID GetTexID() const { return TextureId; }
};

// Vertex layout
#ifndef GHUI_OVERRIDE_DRAWVERT_STRUCT_LAYOUT
struct GHDrawVert
{
    GHVec2  pos;
    GHVec2  uv;
    GHU32   col;
};
#else
// You can override the vertex format layout by defining GHUI_OVERRIDE_DRAWVERT_STRUCT_LAYOUT in ghconfig.h
// The code expect GHVec2 pos (8 bytes), GHVec2 uv (8 bytes), GHU32 col (4 bytes), but you can re-order them or add other fields as needed to simplify integration in your engine.
// The type has to be described within the macro (you can either declare the struct or use a typedef). This is because GHVec2/GHU32 are likely not declared at the time you'd want to set your type up.
// NOTE: GHUI DOESN'T CLEAR THE STRUCTURE AND DOESN'T CALL A CONSTRUCTOR SO ANY CUSTOM FIELD WILL BE UNINITIALIZED. IF YOU ADD EXTRA FIELDS (SUCH AS A 'Z' COORDINATES) YOU WILL NEED TO CLEAR THEM DURING RENDER OR TO IGNORE THEM.
GHUI_OVERRIDE_DRAWVERT_STRUCT_LAYOUT;
#endif

// [Internal] For use by GHDrawList
struct GHDrawCmdHeader
{
    GHVec4          ClipRect;
    GHTextureID     TextureId;
    unsigned int    VtxOffset;
};

// [Internal] For use by GHDrawListSplitter
struct GHDrawChannel
{
    GHVector<GHDrawCmd>         _CmdBuffer;
    GHVector<GHDrawIdx>         _IdxBuffer;
};


// Split/Merge functions are used to split the draw list into different layers which can be drawn into out of order.
// This is used by the Columns/Tables API, so items of each column can be batched together in a same draw call.
struct GHDrawListSplitter
{
    int                         _Current;    // Current channel number (0)
    int                         _Count;      // Number of active channels (1+)
    GHVector<GHDrawChannel>     _Channels;   // Draw channels (not resized down so _Count might be < Channels.Size)

    inline GHDrawListSplitter()  { memset(this, 0, sizeof(*this)); }
    inline ~GHDrawListSplitter() { ClearFreeMemory(); }
    inline void                 Clear() { _Current = 0; _Count = 1; } // Do not clear Channels[] so our allocations are reused next frame
    GHUI_API void              ClearFreeMemory();
    GHUI_API void              Split(GHDrawList* draw_list, int count);
    GHUI_API void              Merge(GHDrawList* draw_list);
    GHUI_API void              SetCurrentChannel(GHDrawList* draw_list, int channel_idx);
};

// Flags for GHDrawList functions
// (Legacy: bit 0 must always correspond to GHDrawFlags_Closed to be backward compatible with old API using a bool. Bits 1..3 must be unused)
enum GHDrawFlags_
{
    GHDrawFlags_None                        = 0,
    GHDrawFlags_Closed                      = 1 << 0, // PathStroke(), AddPolyline(): specify that shape should be closed (Important: this is always == 1 for legacy reason)
    GHDrawFlags_RoundCornersTopLeft         = 1 << 4, // AddRect(), AddRectFilled(), PathRect(): enable rounding top-left corner only (when rounding > 0.0f, we default to all corners). Was 0x01.
    GHDrawFlags_RoundCornersTopRight        = 1 << 5, // AddRect(), AddRectFilled(), PathRect(): enable rounding top-right corner only (when rounding > 0.0f, we default to all corners). Was 0x02.
    GHDrawFlags_RoundCornersBottomLeft      = 1 << 6, // AddRect(), AddRectFilled(), PathRect(): enable rounding bottom-left corner only (when rounding > 0.0f, we default to all corners). Was 0x04.
    GHDrawFlags_RoundCornersBottomRight     = 1 << 7, // AddRect(), AddRectFilled(), PathRect(): enable rounding bottom-right corner only (when rounding > 0.0f, we default to all corners). Wax 0x08.
    GHDrawFlags_RoundCornersNone            = 1 << 8, // AddRect(), AddRectFilled(), PathRect(): disable rounding on all corners (when rounding > 0.0f). This is NOT zero, NOT an implicit flag!
    GHDrawFlags_RoundCornersTop             = GHDrawFlags_RoundCornersTopLeft | GHDrawFlags_RoundCornersTopRight,
    GHDrawFlags_RoundCornersBottom          = GHDrawFlags_RoundCornersBottomLeft | GHDrawFlags_RoundCornersBottomRight,
    GHDrawFlags_RoundCornersLeft            = GHDrawFlags_RoundCornersBottomLeft | GHDrawFlags_RoundCornersTopLeft,
    GHDrawFlags_RoundCornersRight           = GHDrawFlags_RoundCornersBottomRight | GHDrawFlags_RoundCornersTopRight,
    GHDrawFlags_RoundCornersAll             = GHDrawFlags_RoundCornersTopLeft | GHDrawFlags_RoundCornersTopRight | GHDrawFlags_RoundCornersBottomLeft | GHDrawFlags_RoundCornersBottomRight,
    GHDrawFlags_RoundCornersDefault_        = GHDrawFlags_RoundCornersAll, // Default to ALL corners if none of the _RoundCornersXX flags are specified.
    GHDrawFlags_RoundCornersMask_           = GHDrawFlags_RoundCornersAll | GHDrawFlags_RoundCornersNone,
};

// Flags for GHDrawList instance. Those are set automatically by GHUI:: functions from GHUIIO settings, and generally not manipulated directly.
// It is however possible to temporarily alter flags between calls to GHDrawList:: functions.
enum GHDrawListFlags_
{
    GHDrawListFlags_None                    = 0,
    GHDrawListFlags_AntiAliasedLines        = 1 << 0,  // Enable anti-aliased lines/borders (*2 the number of triangles for 1.0f wide line or lines thin enough to be drawn using textures, otherwise *3 the number of triangles)
    GHDrawListFlags_AntiAliasedLinesUseTex  = 1 << 1,  // Enable anti-aliased lines/borders using textures when possible. Require backend to render with bilinear filtering (NOT point/nearest filtering).
    GHDrawListFlags_AntiAliasedFill         = 1 << 2,  // Enable anti-aliased edge around filled shapes (rounded rectangles, circles).
    GHDrawListFlags_AllowVtxOffset          = 1 << 3,  // Can emit 'VtxOffset > 0' to allow large meshes. Set when 'GHUIBackendFlags_RendererHasVtxOffset' is enabled.
};

// Draw command list
// This is the low-level list of polygons that GHUI:: functions are filling. At the end of the frame,
// all command lists are passed to your GHUIIO::RenderDrawListFn function for rendering.
// Each ghui form contains its own GHDrawList. You can use GHUI::GetFormDrawList() to
// access the current form draw list and draw custom primitives.
// You can interleave normal GHUI:: calls and adding primitives to the current draw list.
// In single viewport mode, top-left is == GetMainViewport()->Pos (generally 0,0), bottom-right is == GetMainViewport()->Pos+Size (generally io.DisplaySize).
// You are totally free to apply whatever transformation matrix to want to the data (depending on the use of the transformation you may want to apply it to ClipRect as well!)
// Important: Primitives are always added to the list and not culled (culling is done at higher-level by GHUI:: functions), if you use this API a lot consider coarse culling your drawn objects.
struct GHDrawList
{
    // This is what you have to render
    GHVector<GHDrawCmd>     CmdBuffer;          // Draw commands. Typically 1 command = 1 GPU draw call, unless the command is a callback.
    GHVector<GHDrawIdx>     IdxBuffer;          // Index buffer. Each command consume GHDrawCmd::ElemCount of those
    GHVector<GHDrawVert>    VtxBuffer;          // Vertex buffer.
    GHDrawListFlags         Flags;              // Flags, you may poke into these to adjust anti-aliasing settings per-primitive.

    // [Internal, used while building lists]
    unsigned int            _VtxCurrentIdx;     // [Internal] generally == VtxBuffer.Size unless we are past 64K vertices, in which case this gets reset to 0.
    GHDrawListSharedData*   _Data;              // Pointer to shared draw data (you can use GHUI::GetDrawListSharedData() to get the one from current GHUI context)
    const char*             _OwnerName;         // Pointer to owner form's name for debugging
    GHDrawVert*             _VtxWritePtr;       // [Internal] point within VtxBuffer.Data after each add command (to avoid using the GHVector<> operators too much)
    GHDrawIdx*              _IdxWritePtr;       // [Internal] point within IdxBuffer.Data after each add command (to avoid using the GHVector<> operators too much)
    GHVector<GHVec4>        _ClipRectStack;     // [Internal]
    GHVector<GHTextureID>   _TextureIdStack;    // [Internal]
    GHVector<GHVec2>        _Path;              // [Internal] current path building
    GHDrawCmdHeader         _CmdHeader;         // [Internal] template of active commands. Fields should match those of CmdBuffer.back().
    GHDrawListSplitter      _Splitter;          // [Internal] for channels api (note: prefer using your own persistent instance of GHDrawListSplitter!)
    float                   _FringeScale;       // [Internal] anti-alias fringe is scaled by this value, this helps to keep things sharp while zooming at vertex buffer content

    // If you want to create GHDrawList instances, pass them GHUI::GetDrawListSharedData() or create and use your own GHDrawListSharedData (so you can use GHDrawList without GHUI)
    GHDrawList(GHDrawListSharedData* shared_data) { memset(this, 0, sizeof(*this)); _Data = shared_data; }

    ~GHDrawList() { _ClearFreeMemory(); }
    GHUI_API void  PushClipRect(const GHVec2& clip_rect_min, const GHVec2& clip_rect_max, bool intersect_with_current_clip_rect = false);  // Render-level scissoring. This is passed down to your render function but not used for CPU-side coarse clipping. Prefer using higher-level GHUI::PushClipRect() to affect logic (hit-testing and widget culling)
    GHUI_API void  PushClipRectFullScreen();
    GHUI_API void  PopClipRect();
    GHUI_API void  PushTextureID(GHTextureID texture_id);
    GHUI_API void  PopTextureID();
    inline GHVec2   GetClipRectMin() const { const GHVec4& cr = _ClipRectStack.back(); return GHVec2(cr.x, cr.y); }
    inline GHVec2   GetClipRectMax() const { const GHVec4& cr = _ClipRectStack.back(); return GHVec2(cr.z, cr.w); }

    // Primitives
    // - Filled shapes must always use clockwise winding order. The anti-aliasing fringe depends on it. Counter-clockwise shapes will have "inward" anti-aliasing.
    // - For rectangular primitives, "p_min" and "p_max" represent the upper-left and lower-right corners.
    // - For circle primitives, use "num_segments == 0" to automatically calculate tessellation (preferred).
    //   In older versions (until GHUI 1.77) the AddCircle functions defaulted to num_segments == 12.
    //   In future versions we will use textures to provide cheaper and higher-quality circles.
    //   Use AddNgon() and AddNgonFilled() functions if you need to guarantee a specific number of sides.
    GHUI_API void  AddLine(const GHVec2& p1, const GHVec2& p2, GHU32 col, float thickness = 1.0f);
    GHUI_API void  AddRect(const GHVec2& p_min, const GHVec2& p_max, GHU32 col, float rounding = 0.0f, GHDrawFlags flags = 0, float thickness = 1.0f);   // a: upper-left, b: lower-right (== upper-left + size)
    GHUI_API void  AddRectFilled(const GHVec2& p_min, const GHVec2& p_max, GHU32 col, float rounding = 0.0f, GHDrawFlags flags = 0);                     // a: upper-left, b: lower-right (== upper-left + size)
    GHUI_API void  AddRectFilledMultiColor(const GHVec2& p_min, const GHVec2& p_max, GHU32 col_upr_left, GHU32 col_upr_right, GHU32 col_bot_right, GHU32 col_bot_left);
    GHUI_API void  AddQuad(const GHVec2& p1, const GHVec2& p2, const GHVec2& p3, const GHVec2& p4, GHU32 col, float thickness = 1.0f);
    GHUI_API void  AddQuadFilled(const GHVec2& p1, const GHVec2& p2, const GHVec2& p3, const GHVec2& p4, GHU32 col);
    GHUI_API void  AddTriangle(const GHVec2& p1, const GHVec2& p2, const GHVec2& p3, GHU32 col, float thickness = 1.0f);
    GHUI_API void  AddTriangleFilled(const GHVec2& p1, const GHVec2& p2, const GHVec2& p3, GHU32 col);
    GHUI_API void  AddCircle(const GHVec2& center, float radius, GHU32 col, int num_segments = 0, float thickness = 1.0f);
    GHUI_API void  AddCircleFilled(const GHVec2& center, float radius, GHU32 col, int num_segments = 0);
    GHUI_API void  AddNgon(const GHVec2& center, float radius, GHU32 col, int num_segments, float thickness = 1.0f);
    GHUI_API void  AddNgonFilled(const GHVec2& center, float radius, GHU32 col, int num_segments);
    GHUI_API void  AddEllipse(const GHVec2& center, float radius_x, float radius_y, GHU32 col, float rot = 0.0f, int num_segments = 0, float thickness = 1.0f);
    GHUI_API void  AddEllipseFilled(const GHVec2& center, float radius_x, float radius_y, GHU32 col, float rot = 0.0f, int num_segments = 0);
    GHUI_API void  AddText(const GHVec2& pos, GHU32 col, const char* text_begin, const char* text_end = NULL);
    GHUI_API void  AddText(const GHFont* font, float font_size, const GHVec2& pos, GHU32 col, const char* text_begin, const char* text_end = NULL, float wrap_width = 0.0f, const GHVec4* cpu_fine_clip_rect = NULL);
    GHUI_API void  AddPolyline(const GHVec2* points, int num_points, GHU32 col, GHDrawFlags flags, float thickness);
    GHUI_API void  AddConvexPolyFilled(const GHVec2* points, int num_points, GHU32 col);
    GHUI_API void  AddBezierCubic(const GHVec2& p1, const GHVec2& p2, const GHVec2& p3, const GHVec2& p4, GHU32 col, float thickness, int num_segments = 0); // Cubic Bezier (4 control points)
    GHUI_API void  AddBezierQuadratic(const GHVec2& p1, const GHVec2& p2, const GHVec2& p3, GHU32 col, float thickness, int num_segments = 0);               // Quadratic Bezier (3 control points)

    // Image primitives
    // - Read FAQ to understand what GHTextureID is.
    // - "p_min" and "p_max" represent the upper-left and lower-right corners of the rectangle.
    // - "uv_min" and "uv_max" represent the normalized texture coordinates to use for those corners. Using (0,0)->(1,1) texture coordinates will generally display the entire texture.
    GHUI_API void  AddImage(GHTextureID user_texture_id, const GHVec2& p_min, const GHVec2& p_max, const GHVec2& uv_min = GHVec2(0, 0), const GHVec2& uv_max = GHVec2(1, 1), GHU32 col = GH_COL32_WHITE);
    GHUI_API void  AddImageQuad(GHTextureID user_texture_id, const GHVec2& p1, const GHVec2& p2, const GHVec2& p3, const GHVec2& p4, const GHVec2& uv1 = GHVec2(0, 0), const GHVec2& uv2 = GHVec2(1, 0), const GHVec2& uv3 = GHVec2(1, 1), const GHVec2& uv4 = GHVec2(0, 1), GHU32 col = GH_COL32_WHITE);
    GHUI_API void  AddImageRounded(GHTextureID user_texture_id, const GHVec2& p_min, const GHVec2& p_max, const GHVec2& uv_min, const GHVec2& uv_max, GHU32 col, float rounding, GHDrawFlags flags = 0);

    // Stateful path API, add points then finish with PathFillConvex() or PathStroke()
    // - Filled shapes must always use clockwise winding order. The anti-aliasing fringe depends on it. Counter-clockwise shapes will have "inward" anti-aliasing.
    inline    void  PathClear()                                                 { _Path.Size = 0; }
    inline    void  PathLineTo(const GHVec2& pos)                               { _Path.push_back(pos); }
    inline    void  PathLineToMergeDuplicate(const GHVec2& pos)                 { if (_Path.Size == 0 || memcmp(&_Path.Data[_Path.Size - 1], &pos, 8) != 0) _Path.push_back(pos); }
    inline    void  PathFillConvex(GHU32 col)                                   { AddConvexPolyFilled(_Path.Data, _Path.Size, col); _Path.Size = 0; }
    inline    void  PathStroke(GHU32 col, GHDrawFlags flags = 0, float thickness = 1.0f) { AddPolyline(_Path.Data, _Path.Size, col, flags, thickness); _Path.Size = 0; }
    GHUI_API void  PathArcTo(const GHVec2& center, float radius, float a_min, float a_max, int num_segments = 0);
    GHUI_API void  PathArcToFast(const GHVec2& center, float radius, int a_min_of_12, int a_max_of_12);                // Use precomputed angles for a 12 steps circle
    GHUI_API void  PathEllipticalArcTo(const GHVec2& center, float radius_x, float radius_y, float rot, float a_min, float a_max, int num_segments = 0); // Ellipse
    GHUI_API void  PathBezierCubicCurveTo(const GHVec2& p2, const GHVec2& p3, const GHVec2& p4, int num_segments = 0); // Cubic Bezier (4 control points)
    GHUI_API void  PathBezierQuadraticCurveTo(const GHVec2& p2, const GHVec2& p3, int num_segments = 0);               // Quadratic Bezier (3 control points)
    GHUI_API void  PathRect(const GHVec2& rect_min, const GHVec2& rect_max, float rounding = 0.0f, GHDrawFlags flags = 0);

    // Advanced
    GHUI_API void  AddCallback(GHDrawCallback callback, void* callback_data);  // Your rendering function must check for 'UserCallback' in GHDrawCmd and call the function instead of rendering triangles.
    GHUI_API void  AddDrawCmd();                                               // This is useful if you need to forcefully create a new draw call (to allow for dependent rendering / blending). Otherwise primitives are merged into the same draw-call as much as possible
    GHUI_API GHDrawList* CloneOutput() const;                                  // Create a clone of the CmdBuffer/IdxBuffer/VtxBuffer.

    // Advanced: Channels
    // - Use to split render into layers. By switching channels to can render out-of-order (e.g. submit FG primitives before BG primitives)
    // - Use to minimize draw calls (e.g. if going back-and-forth between multiple clipping rectangles, prefer to append into separate channels then merge at the end)
    // - This API shouldn't have been in GHDrawList in the first place!
    //   Prefer using your own persistent instance of GHDrawListSplitter as you can stack them.
    //   Using the GHDrawList::ChannelsXXXX you cannot stack a split over another.
    inline void     ChannelsSplit(int count)    { _Splitter.Split(this, count); }
    inline void     ChannelsMerge()             { _Splitter.Merge(this); }
    inline void     ChannelsSetCurrent(int n)   { _Splitter.SetCurrentChannel(this, n); }

    // Advanced: Primitives allocations
    // - We render triangles (three vertices)
    // - All primitives needs to be reserved via PrimReserve() beforehand.
    GHUI_API void  PrimReserve(int idx_count, int vtx_count);
    GHUI_API void  PrimUnreserve(int idx_count, int vtx_count);
    GHUI_API void  PrimRect(const GHVec2& a, const GHVec2& b, GHU32 col);      // Axis aligned rectangle (composed of two triangles)
    GHUI_API void  PrimRectUV(const GHVec2& a, const GHVec2& b, const GHVec2& uv_a, const GHVec2& uv_b, GHU32 col);
    GHUI_API void  PrimQuadUV(const GHVec2& a, const GHVec2& b, const GHVec2& c, const GHVec2& d, const GHVec2& uv_a, const GHVec2& uv_b, const GHVec2& uv_c, const GHVec2& uv_d, GHU32 col);
    inline    void  PrimWriteVtx(const GHVec2& pos, const GHVec2& uv, GHU32 col)    { _VtxWritePtr->pos = pos; _VtxWritePtr->uv = uv; _VtxWritePtr->col = col; _VtxWritePtr++; _VtxCurrentIdx++; }
    inline    void  PrimWriteIdx(GHDrawIdx idx)                                     { *_IdxWritePtr = idx; _IdxWritePtr++; }
    inline    void  PrimVtx(const GHVec2& pos, const GHVec2& uv, GHU32 col)         { PrimWriteIdx((GHDrawIdx)_VtxCurrentIdx); PrimWriteVtx(pos, uv, col); } // Write vertex with unique index

    // Obsolete names
    //inline  void  AddBezierCurve(const GHVec2& p1, const GHVec2& p2, const GHVec2& p3, const GHVec2& p4, GHU32 col, float thickness, int num_segments = 0) { AddBezierCubic(p1, p2, p3, p4, col, thickness, num_segments); } // OBSOLETED in 1.80 (Jan 2021)
    //inline  void  PathBezierCurveTo(const GHVec2& p2, const GHVec2& p3, const GHVec2& p4, int num_segments = 0) { PathBezierCubicCurveTo(p2, p3, p4, num_segments); } // OBSOLETED in 1.80 (Jan 2021)

    // [Internal helpers]
    GHUI_API void  _ResetForNewFrame();
    GHUI_API void  _ClearFreeMemory();
    GHUI_API void  _PopUnusedDrawCmd();
    GHUI_API void  _TryMergeDrawCmds();
    GHUI_API void  _OnChangedClipRect();
    GHUI_API void  _OnChangedTextureID();
    GHUI_API void  _OnChangedVtxOffset();
    GHUI_API int   _CalcCircleAutoSegmentCount(float radius) const;
    GHUI_API void  _PathArcToFastEx(const GHVec2& center, float radius, int a_min_sample, int a_max_sample, int a_step);
    GHUI_API void  _PathArcToN(const GHVec2& center, float radius, float a_min, float a_max, int num_segments);
};

// All draw data to render a GHUI frame
// (NB: the style and the naming convention here is a little inconsistent, we currently preserve them for backward compatibility purpose,
// as this is one of the oldest structure exposed by the library! Basically, GHDrawList == CmdList)
struct GHDrawData
{
    bool                Valid;              // Only valid after Render() is called and before the next NewFrame() is called.
    int                 CmdListsCount;      // Number of GHDrawList* to render (should always be == CmdLists.size)
    int                 TotalIdxCount;      // For convenience, sum of all GHDrawList's IdxBuffer.Size
    int                 TotalVtxCount;      // For convenience, sum of all GHDrawList's VtxBuffer.Size
    GHVector<GHDrawList*> CmdLists;         // Array of GHDrawList* to render. The GHDrawLists are owned by GHUIContext and only pointed to from here.
    GHVec2              DisplayPos;         // Top-left position of the viewport to render (== top-left of the orthogonal projection matrix to use) (== GetMainViewport()->Pos for the main viewport, == (0.0) in most single-viewport applications)
    GHVec2              DisplaySize;        // Size of the viewport to render (== GetMainViewport()->Size for the main viewport, == io.DisplaySize in most single-viewport applications)
    GHVec2              FramebufferScale;   // Amount of pixels for each unit of DisplaySize. Based on io.DisplayFramebufferScale. Generally (1,1) on normal display, (2,2) on OSX with Retina display.
    GHUIViewport*      OwnerViewport;      // Viewport carrying the GHDrawData instance, might be of use to the renderer (generally not).

    // Functions
    GHDrawData()    { Clear(); }
    GHUI_API void  Clear();
    GHUI_API void  AddDrawList(GHDrawList* draw_list);     // Helper to add an external draw list into an existing GHDrawData.
    GHUI_API void  DeIndexAllBuffers();                    // Helper to convert all buffers from indexed to non-indexed, in case you cannot render indexed. Note: this is slow and most likely a waste of resources. Always prefer indexed rendering!
    GHUI_API void  ScaleClipRects(const GHVec2& fb_scale); // Helper to scale the ClipRect field of each GHDrawCmd. Use if your final output buffer is at a different scale than GHUI expects, or if there is a difference between your form resolution and framebuffer resolution.
};

//-----------------------------------------------------------------------------
// [SECTION] Font API (GHFontConfig, GHFontGlyph, GHFontAtlasFlags, GHFontAtlas, GHFontGlyphRangesBuilder, GHFont)
//-----------------------------------------------------------------------------

struct GHFontConfig
{
    void*           FontData;               //          // TTF/OTF data
    int             FontDataSize;           //          // TTF/OTF data size
    bool            FontDataOwnedByAtlas;   // true     // TTF/OTF data ownership taken by the container GHFontAtlas (will delete memory itself).
    int             FontNo;                 // 0        // Index of font within TTF/OTF file
    float           SizePixels;             //          // Size in pixels for rasterizer (more or less maps to the resulting font height).
    int             OversampleH;            // 2        // Rasterize at higher quality for sub-pixel positioning. Note the difference between 2 and 3 is minimal. You can reduce this to 1 for large glyphs save memory. Read https://github.com/nothings/stb/blob/master/tests/oversample/README.md for details.
    int             OversampleV;            // 1        // Rasterize at higher quality for sub-pixel positioning. This is not really useful as we don't use sub-pixel positions on the Y axis.
    bool            PixelSnapH;             // false    // Align every glyph to pixel boundary. Useful e.g. if you are merging a non-pixel aligned font with the default font. If enabled, you can set OversampleH/V to 1.
    GHVec2          GlyphExtraSpacing;      // 0, 0     // Extra spacing (in pixels) between glyphs. Only X axis is supported for now.
    GHVec2          GlyphOffset;            // 0, 0     // Offset all glyphs from this font input.
    const GHWchar*  GlyphRanges;            // NULL     // THE ARRAY DATA NEEDS TO PERSIST AS LONG AS THE FONT IS ALIVE. Pointer to a user-provided list of Unicode range (2 value per range, values are inclusive, zero-terminated list).
    float           GlyphMinAdvanceX;       // 0        // Minimum AdvanceX for glyphs, set Min to align font icons, set both Min/Max to enforce mono-space font
    float           GlyphMaxAdvanceX;       // FLT_MAX  // Maximum AdvanceX for glyphs
    bool            MergeMode;              // false    // Merge into previous GHFont, so you can combine multiple inputs font into one GHFont (e.g. ASCII font + icons + Japanese glyphs). You may want to use GlyphOffset.y when merge font of different heights.
    unsigned int    FontBuilderFlags;       // 0        // Settings for custom font builder. THIS IS BUILDER IMPLEMENTATION DEPENDENT. Leave as zero if unsure.
    float           RasterizerMultiply;     // 1.0f     // Linearly brighten (>1.0f) or darken (<1.0f) font output. Brightening small fonts may be a good workaround to make them more readable. This is a silly thing we may remove in the future.
    float           RasterizerDensity;      // 1.0f     // DPI scale for rasterization, not altering other font metrics: make it easy to swap between e.g. a 100% and a 400% fonts for a zooming display. IMPORTANT: If you increase this it is expected that you increase font scale accordingly, otherwise quality may look lowered.
    GHWchar         EllipsisChar;           // -1       // Explicitly specify unicode codepoint of ellipsis character. When fonts are being merged first specified ellipsis will be used.

    // [Internal]
    char            Name[40];               // Name (strictly to ease debugging)
    GHFont*         DstFont;

    GHUI_API GHFontConfig();
};

// Hold rendering data for one glyph.
// (Note: some language parsers may fail to convert the 31+1 bitfield members, in this case maybe drop store a single u32 or we can rework this)
struct GHFontGlyph
{
    unsigned int    Colored : 1;        // Flag to indicate glyph is colored and should generally ignore tinting (make it usable with no shift on little-endian as this is used in loops)
    unsigned int    Visible : 1;        // Flag to indicate glyph has no visible pixels (e.g. space). Allow early out when rendering.
    unsigned int    Codepoint : 30;     // 0x0000..0x10FFFF
    float           AdvanceX;           // Distance to next character (= data from font + GHFontConfig::GlyphExtraSpacing.x baked in)
    float           X0, Y0, X1, Y1;     // Glyph corners
    float           U0, V0, U1, V1;     // Texture coordinates
};

// Helper to build glyph ranges from text/string data. Feed your application strings/characters to it then call BuildRanges().
// This is essentially a tightly packed of vector of 64k booleans = 8KB storage.
struct GHFontGlyphRangesBuilder
{
    GHVector<GHU32> UsedChars;            // Store 1-bit per Unicode code point (0=unused, 1=used)

    GHFontGlyphRangesBuilder()              { Clear(); }
    inline void     Clear()                 { int size_in_bytes = (GH_UNICODE_CODEPOINT_MAX + 1) / 8; UsedChars.resize(size_in_bytes / (int)sizeof(GHU32)); memset(UsedChars.Data, 0, (size_t)size_in_bytes); }
    inline bool     GetBit(size_t n) const  { int off = (int)(n >> 5); GHU32 mask = 1u << (n & 31); return (UsedChars[off] & mask) != 0; }  // Get bit n in the array
    inline void     SetBit(size_t n)        { int off = (int)(n >> 5); GHU32 mask = 1u << (n & 31); UsedChars[off] |= mask; }               // Set bit n in the array
    inline void     AddChar(GHWchar c)      { SetBit(c); }                      // Add character
    GHUI_API void  AddText(const char* text, const char* text_end = NULL);     // Add string (each character of the UTF-8 string are added)
    GHUI_API void  AddRanges(const GHWchar* ranges);                           // Add ranges, e.g. builder.AddRanges(GHFontAtlas::GetGlyphRangesDefault()) to force add all of ASCII/Latin+Ext
    GHUI_API void  BuildRanges(GHVector<GHWchar>* out_ranges);                 // Output new ranges
};

// See GHFontAtlas::AddCustomRectXXX functions.
struct GHFontAtlasCustomRect
{
    unsigned short  Width, Height;  // Input    // Desired rectangle dimension
    unsigned short  X, Y;           // Output   // Packed position in Atlas
    unsigned int    GlyphID;        // Input    // For custom font glyphs only (ID < 0x110000)
    float           GlyphAdvanceX;  // Input    // For custom font glyphs only: glyph xadvance
    GHVec2          GlyphOffset;    // Input    // For custom font glyphs only: glyph display offset
    GHFont*         Font;           // Input    // For custom font glyphs only: target font
    GHFontAtlasCustomRect()         { Width = Height = 0; X = Y = 0xFFFF; GlyphID = 0; GlyphAdvanceX = 0.0f; GlyphOffset = GHVec2(0, 0); Font = NULL; }
    bool IsPacked() const           { return X != 0xFFFF; }
};

// Flags for GHFontAtlas build
enum GHFontAtlasFlags_
{
    GHFontAtlasFlags_None               = 0,
    GHFontAtlasFlags_NoPowerOfTwoHeight = 1 << 0,   // Don't round the height to next power of two
    GHFontAtlasFlags_NoMouseCursors     = 1 << 1,   // Don't build software mouse cursors into the atlas (save a little texture memory)
    GHFontAtlasFlags_NoBakedLines       = 1 << 2,   // Don't build thick line textures into the atlas (save a little texture memory, allow support for point/nearest filtering). The AntiAliasedLinesUseTex features uses them, otherwise they will be rendered using polygons (more expensive for CPU/GPU).
};

// Load and rasterize multiple TTF/OTF fonts into a same texture. The font atlas will build a single texture holding:
//  - One or more fonts.
//  - Custom graphics data needed to render the shapes needed by GHUI.
//  - Mouse cursor shapes for software cursor rendering (unless setting 'Flags |= GHFontAtlasFlags_NoMouseCursors' in the font atlas).
// It is the user-code responsibility to setup/build the atlas, then upload the pixel data into a texture accessible by your graphics api.
//  - Optionally, call any of the AddFont*** functions. If you don't call any, the default font embedded in the code will be loaded for you.
//  - Call GetTexDataAsAlpha8() or GetTexDataAsRGBA32() to build and retrieve pixels data.
//  - Upload the pixels data into a texture within your graphics system (see ghui_impl_xxxx.cpp examples)
//  - Call SetTexID(my_tex_id); and pass the pointer/identifier to your texture in a format natural to your graphics API.
//    This value will be passed back to you during rendering to identify the texture. Read FAQ entry about GHTextureID for more details.
// Common pitfalls:
// - If you pass a 'glyph_ranges' array to AddFont*** functions, you need to make sure that your array persist up until the
//   atlas is build (when calling GetTexData*** or Build()). We only copy the pointer, not the data.
// - Important: By default, AddFontFromMemoryTTF() takes ownership of the data. Even though we are not writing to it, we will free the pointer on destruction.
//   You can set font_cfg->FontDataOwnedByAtlas=false to keep ownership of your data and it won't be freed,
// - Even though many functions are suffixed with "TTF", OTF data is supported just as well.
// - This is an old API and it is currently awkward for those and various other reasons! We will address them in the future!
struct GHFontAtlas
{
    GHUI_API GHFontAtlas();
    GHUI_API ~GHFontAtlas();
    GHUI_API GHFont*           AddFont(const GHFontConfig* font_cfg);
    GHUI_API GHFont*           AddFontDefault(const GHFontConfig* font_cfg = NULL);
    GHUI_API GHFont*           AddFontFromFileTTF(const char* filename, float size_pixels, const GHFontConfig* font_cfg = NULL, const GHWchar* glyph_ranges = NULL);
    GHUI_API GHFont*           AddFontFromMemoryTTF(void* font_data, int font_data_size, float size_pixels, const GHFontConfig* font_cfg = NULL, const GHWchar* glyph_ranges = NULL); // Note: Transfer ownership of 'ttf_data' to GHFontAtlas! Will be deleted after destruction of the atlas. Set font_cfg->FontDataOwnedByAtlas=false to keep ownership of your data and it won't be freed.
    GHUI_API GHFont*           AddFontFromMemoryCompressedTTF(const void* compressed_font_data, int compressed_font_data_size, float size_pixels, const GHFontConfig* font_cfg = NULL, const GHWchar* glyph_ranges = NULL); // 'compressed_font_data' still owned by caller. Compress with binary_to_compressed_c.cpp.
    GHUI_API GHFont*           AddFontFromMemoryCompressedBase85TTF(const char* compressed_font_data_base85, float size_pixels, const GHFontConfig* font_cfg = NULL, const GHWchar* glyph_ranges = NULL);              // 'compressed_font_data_base85' still owned by caller. Compress with binary_to_compressed_c.cpp with -base85 parameter.
    GHUI_API void              ClearInputData();           // Clear input data (all GHFontConfig structures including sizes, TTF data, glyph ranges, etc.) = all the data used to build the texture and fonts.
    GHUI_API void              ClearTexData();             // Clear output texture data (CPU side). Saves RAM once the texture has been copied to graphics memory.
    GHUI_API void              ClearFonts();               // Clear output font data (glyphs storage, UV coordinates).
    GHUI_API void              Clear();                    // Clear all input and output.

    // Build atlas, retrieve pixel data.
    // User is in charge of copying the pixels into graphics memory (e.g. create a texture with your engine). Then store your texture handle with SetTexID().
    // The pitch is always = Width * BytesPerPixels (1 or 4)
    // Building in RGBA32 format is provided for convenience and compatibility, but note that unless you manually manipulate or copy color data into
    // the texture (e.g. when using the AddCustomRect*** api), then the RGB pixels emitted will always be white (~75% of memory/bandwidth waste.
    GHUI_API bool              Build();                    // Build pixels data. This is called automatically for you by the GetTexData*** functions.
    GHUI_API void              GetTexDataAsAlpha8(unsigned char** out_pixels, int* out_width, int* out_height, int* out_bytes_per_pixel = NULL);  // 1 byte per-pixel
    GHUI_API void              GetTexDataAsRGBA32(unsigned char** out_pixels, int* out_width, int* out_height, int* out_bytes_per_pixel = NULL);  // 4 bytes-per-pixel
    bool                        IsBuilt() const             { return Fonts.Size > 0 && TexReady; } // Bit ambiguous: used to detect when user didn't build texture but effectively we should check TexID != 0 except that would be backend dependent...
    void                        SetTexID(GHTextureID id)    { TexID = id; }

    //-------------------------------------------
    // Glyph Ranges
    //-------------------------------------------

    // Helpers to retrieve list of common Unicode ranges (2 value per range, values are inclusive, zero-terminated list)
    // NB: Make sure that your string are UTF-8 and NOT in your local code page.
    // Read https://github.com/ocornut/ghui/blob/master/docs/FONTS.md/#about-utf-8-encoding for details.
    // NB: Consider using GHFontGlyphRangesBuilder to build glyph ranges from textual data.
    GHUI_API const GHWchar*    GetGlyphRangesDefault();                // Basic Latin, Extended Latin
    GHUI_API const GHWchar*    GetGlyphRangesGreek();                  // Default + Greek and Coptic
    GHUI_API const GHWchar*    GetGlyphRangesKorean();                 // Default + Korean characters
    GHUI_API const GHWchar*    GetGlyphRangesJapanese();               // Default + Hiragana, Katakana, Half-Width, Selection of 2999 Ideographs
    GHUI_API const GHWchar*    GetGlyphRangesChineseFull();            // Default + Half-Width + Japanese Hiragana/Katakana + full set of about 21000 CJK Unified Ideographs
    GHUI_API const GHWchar*    GetGlyphRangesChineseSimplifiedCommon();// Default + Half-Width + Japanese Hiragana/Katakana + set of 2500 CJK Unified Ideographs for common simplified Chinese
    GHUI_API const GHWchar*    GetGlyphRangesCyrillic();               // Default + about 400 Cyrillic characters
    GHUI_API const GHWchar*    GetGlyphRangesThai();                   // Default + Thai characters
    GHUI_API const GHWchar*    GetGlyphRangesVietnamese();             // Default + Vietnamese characters

    //-------------------------------------------
    // [BETA] Custom Rectangles/Glyphs API
    //-------------------------------------------

    // You can request arbitrary rectangles to be packed into the atlas, for your own purposes.
    // - After calling Build(), you can query the rectangle position and render your pixels.
    // - If you render colored output, set 'atlas->TexPixelsUseColors = true' as this may help some backends decide of prefered texture format.
    // - You can also request your rectangles to be mapped as font glyph (given a font + Unicode point),
    //   so you can render e.g. custom colorful icons and use them as regular glyphs.
    // - Read docs/FONTS.md for more details about using colorful icons.
    // - Note: this API may be redesigned later in order to support multi-monitor varying DPI settings.
    GHUI_API int               AddCustomRectRegular(int width, int height);
    GHUI_API int               AddCustomRectFontGlyph(GHFont* font, GHWchar id, int width, int height, float advance_x, const GHVec2& offset = GHVec2(0, 0));
    GHFontAtlasCustomRect*      GetCustomRectByIndex(int index) { GH_ASSERT(index >= 0); return &CustomRects[index]; }

    // [Internal]
    GHUI_API void              CalcCustomRectUV(const GHFontAtlasCustomRect* rect, GHVec2* out_uv_min, GHVec2* out_uv_max) const;
    GHUI_API bool              GetMouseCursorTexData(GHUIMouseCursor cursor, GHVec2* out_offset, GHVec2* out_size, GHVec2 out_uv_border[2], GHVec2 out_uv_fill[2]);

    //-------------------------------------------
    // Members
    //-------------------------------------------

    GHFontAtlasFlags            Flags;              // Build flags (see GHFontAtlasFlags_)
    GHTextureID                 TexID;              // User data to refer to the texture once it has been uploaded to user's graphic systems. It is passed back to you during rendering via the GHDrawCmd structure.
    int                         TexDesiredWidth;    // Texture width desired by user before Build(). Must be a power-of-two. If have many glyphs your graphics API have texture size restrictions you may want to increase texture width to decrease height.
    int                         TexGlyphPadding;    // Padding between glyphs within texture in pixels. Defaults to 1. If your rendering method doesn't rely on bilinear filtering you may set this to 0 (will also need to set AntiAliasedLinesUseTex = false).
    bool                        Locked;             // Marked as Locked by GHUI::NewFrame() so attempt to modify the atlas will assert.
    void*                       UserData;           // Store your own atlas related user-data (if e.g. you have multiple font atlas).

    // [Internal]
    // NB: Access texture data via GetTexData*() calls! Which will setup a default font for you.
    bool                        TexReady;           // Set when texture was built matching current font input
    bool                        TexPixelsUseColors; // Tell whether our texture data is known to use colors (rather than just alpha channel), in order to help backend select a format.
    unsigned char*              TexPixelsAlpha8;    // 1 component per pixel, each component is unsigned 8-bit. Total size = TexWidth * TexHeight
    unsigned int*               TexPixelsRGBA32;    // 4 component per pixel, each component is unsigned 8-bit. Total size = TexWidth * TexHeight * 4
    int                         TexWidth;           // Texture width calculated during Build().
    int                         TexHeight;          // Texture height calculated during Build().
    GHVec2                      TexUvScale;         // = (1.0f/TexWidth, 1.0f/TexHeight)
    GHVec2                      TexUvWhitePixel;    // Texture coordinates to a white pixel
    GHVector<GHFont*>           Fonts;              // Hold all the fonts returned by AddFont*. Fonts[0] is the default font upon calling GHUI::NewFrame(), use GHUI::PushFont()/PopFont() to change the current font.
    GHVector<GHFontAtlasCustomRect> CustomRects;    // Rectangles for packing custom texture data into the atlas.
    GHVector<GHFontConfig>      ConfigData;         // Configuration data
    GHVec4                      TexUvLines[GH_DRAWLIST_TEX_LINES_WIDTH_MAX + 1];  // UVs for baked anti-aliased lines

    // [Internal] Font builder
    const GHFontBuilderIO*      FontBuilderIO;      // Opaque interface to a font builder (default to stb_truetype, can be changed to use FreeType by defining GHUI_ENABLE_FREETYPE).
    unsigned int                FontBuilderFlags;   // Shared flags (for all fonts) for custom font builder. THIS IS BUILD IMPLEMENTATION DEPENDENT. Per-font override is also available in GHFontConfig.

    // [Internal] Packing data
    int                         PackIdMouseCursors; // Custom texture rectangle ID for white pixel and mouse cursors
    int                         PackIdLines;        // Custom texture rectangle ID for baked anti-aliased lines

    // [Obsolete]
    //typedef GHFontAtlasCustomRect    CustomRect;         // OBSOLETED in 1.72+
    //typedef GHFontGlyphRangesBuilder GlyphRangesBuilder; // OBSOLETED in 1.67+
};

// Font runtime data and rendering
// GHFontAtlas automatically loads a default embedded font for you when you call GetTexDataAsAlpha8() or GetTexDataAsRGBA32().
struct GHFont
{
    // Members: Hot ~20/24 bytes (for CalcTextSize)
    GHVector<float>             IndexAdvanceX;      // 12-16 // out //            // Sparse. Glyphs->AdvanceX in a directly indexable way (cache-friendly for CalcTextSize functions which only this this info, and are often bottleneck in large UI).
    float                       FallbackAdvanceX;   // 4     // out // = FallbackGlyph->AdvanceX
    float                       FontSize;           // 4     // in  //            // Height of characters/line, set during loading (don't change after loading)

    // Members: Hot ~28/40 bytes (for CalcTextSize + render loop)
    GHVector<GHWchar>           IndexLookup;        // 12-16 // out //            // Sparse. Index glyphs by Unicode code-point.
    GHVector<GHFontGlyph>       Glyphs;             // 12-16 // out //            // All glyphs.
    const GHFontGlyph*          FallbackGlyph;      // 4-8   // out // = FindGlyph(FontFallbackChar)

    // Members: Cold ~32/40 bytes
    GHFontAtlas*                ContainerAtlas;     // 4-8   // out //            // What we has been loaded into
    const GHFontConfig*         ConfigData;         // 4-8   // in  //            // Pointer within ContainerAtlas->ConfigData
    short                       ConfigDataCount;    // 2     // in  // ~ 1        // Number of GHFontConfig involved in creating this font. Bigger than 1 when merging multiple font sources into one GHFont.
    GHWchar                     FallbackChar;       // 2     // out // = FFFD/'?' // Character used if a glyph isn't found.
    GHWchar                     EllipsisChar;       // 2     // out // = '...'/'.'// Character used for ellipsis rendering.
    short                       EllipsisCharCount;  // 1     // out // 1 or 3
    float                       EllipsisWidth;      // 4     // out               // Width
    float                       EllipsisCharStep;   // 4     // out               // Step between characters when EllipsisCount > 0
    bool                        DirtyLookupTables;  // 1     // out //
    float                       Scale;              // 4     // in  // = 1.f      // Base font scale, multiplied by the per-form font scale which you can adjust with SetFormFontScale()
    float                       Ascent, Descent;    // 4+4   // out //            // Ascent: distance from top to bottom of e.g. 'A' [0..FontSize]
    int                         MetricsTotalSurface;// 4     // out //            // Total surface in pixels to get an idea of the font rasterization/texture cost (not exact, we approximate the cost of padding between glyphs)
    GHU8                        Used4kPagesMap[(GH_UNICODE_CODEPOINT_MAX+1)/4096/8]; // 2 bytes if GHWchar=GHWchar16, 34 bytes if GHWchar==GHWchar32. Store 1-bit for each block of 4K codepoints that has one active glyph. This is mainly used to facilitate iterations across all used codepoints.

    // Methods
    GHUI_API GHFont();
    GHUI_API ~GHFont();
    GHUI_API const GHFontGlyph*FindGlyph(GHWchar c) const;
    GHUI_API const GHFontGlyph*FindGlyphNoFallback(GHWchar c) const;
    float                       GetCharAdvance(GHWchar c) const     { return ((int)c < IndexAdvanceX.Size) ? IndexAdvanceX[(int)c] : FallbackAdvanceX; }
    bool                        IsLoaded() const                    { return ContainerAtlas != NULL; }
    const char*                 GetDebugName() const                { return ConfigData ? ConfigData->Name : "<unknown>"; }

    // 'max_width' stops rendering after a certain width (could be turned into a 2d size). FLT_MAX to disable.
    // 'wrap_width' enable automatic word-wrapping across multiple lines to fit into given width. 0.0f to disable.
    GHUI_API GHVec2            CalcTextSizeA(float size, float max_width, float wrap_width, const char* text_begin, const char* text_end = NULL, const char** remaining = NULL) const; // utf8
    GHUI_API const char*       CalcWordWrapPositionA(float scale, const char* text, const char* text_end, float wrap_width) const;
    GHUI_API void              RenderChar(GHDrawList* draw_list, float size, const GHVec2& pos, GHU32 col, GHWchar c) const;
    GHUI_API void              RenderText(GHDrawList* draw_list, float size, const GHVec2& pos, GHU32 col, const GHVec4& clip_rect, const char* text_begin, const char* text_end, float wrap_width = 0.0f, bool cpu_fine_clip = false) const;

    // [Internal] Don't use!
    GHUI_API void              BuildLookupTable();
    GHUI_API void              ClearOutputData();
    GHUI_API void              GrowIndex(int new_size);
    GHUI_API void              AddGlyph(const GHFontConfig* src_cfg, GHWchar c, float x0, float y0, float x1, float y1, float u0, float v0, float u1, float v1, float advance_x);
    GHUI_API void              AddRemapChar(GHWchar dst, GHWchar src, bool overwrite_dst = true); // Makes 'dst' character/glyph points to 'src' character/glyph. Currently needs to be called AFTER fonts have been built.
    GHUI_API void              SetGlyphVisible(GHWchar c, bool visible);
    GHUI_API bool              IsGlyphRangeUnused(unsigned int c_begin, unsigned int c_last);
};

//-----------------------------------------------------------------------------
// [SECTION] Viewports
//-----------------------------------------------------------------------------

// Flags stored in GHUIViewport::Flags, giving indications to the platform backends.
enum GHUIViewportFlags_
{
    GHUIViewportFlags_None                     = 0,
    GHUIViewportFlags_IsPlatformForm         = 1 << 0,   // Represent a Platform Form
    GHUIViewportFlags_IsPlatformMonitor        = 1 << 1,   // Represent a Platform Monitor (unused yet)
    GHUIViewportFlags_OwnedByApp               = 1 << 2,   // Platform Form: is created/managed by the application (rather than a ghui backend)
};

// - Currently represents the Platform Form created by the application which is hosting our GHUI forms.
// - In 'docking' branch with multi-viewport enabled, we extend this concept to have multiple active viewports.
// - In the future we will extend this concept further to also represent Platform Monitor and support a "no main platform form" operation mode.
// - About Main Area vs Work Area:
//   - Main Area = entire viewport.
//   - Work Area = entire viewport minus sections used by main menu bars (for platform forms), or by task bar (for platform monitor).
//   - Forms are generally trying to stay within the Work Area of their host viewport.
struct GHUIViewport
{
    GHUIViewportFlags  Flags;                  // See GHUIViewportFlags_
    GHVec2              Pos;                    // Main Area: Position of the viewport (GHUI coordinates are the same as OS desktop/native coordinates)
    GHVec2              Size;                   // Main Area: Size of the viewport.
    GHVec2              WorkPos;                // Work Area: Position of the viewport minus task bars, menus bars, status bars (>= Pos)
    GHVec2              WorkSize;               // Work Area: Size of the viewport minus task bars, menu bars, status bars (<= Size)

    // Platform/Backend Dependent Data
    void*               PlatformHandleRaw;      // void* to hold lower-level, platform-native form handle (under Win32 this is expected to be a HWND, unused for other platforms)

    GHUIViewport()     { memset(this, 0, sizeof(*this)); }

    // Helpers
    GHVec2              GetCenter() const       { return GHVec2(Pos.x + Size.x * 0.5f, Pos.y + Size.y * 0.5f); }
    GHVec2              GetWorkCenter() const   { return GHVec2(WorkPos.x + WorkSize.x * 0.5f, WorkPos.y + WorkSize.y * 0.5f); }
};

//-----------------------------------------------------------------------------
// [SECTION] Platform Dependent Interfaces
//-----------------------------------------------------------------------------

// (Optional) Support for IME (Input Method Editor) via the io.SetPlatformImeDataFn() function.
struct GHUIPlatformImeData
{
    bool    WantVisible;        // A widget wants the IME to be visible
    GHVec2  InputPos;           // Position of the input cursor
    float   InputLineHeight;    // Line height

    GHUIPlatformImeData() { memset(this, 0, sizeof(*this)); }
};

//-----------------------------------------------------------------------------
// [SECTION] Obsolete functions and types
// (Will be removed! Read 'API BREAKING CHANGES' section in ghui.cpp for details)
// Please keep your copy of ghui up to date! Occasionally set '#define GHUI_DISABLE_OBSOLETE_FUNCTIONS' in ghconfig.h to stay ahead.
//-----------------------------------------------------------------------------

namespace GHUI
{
#ifndef GHUI_DISABLE_OBSOLETE_KEYIO
    GHUI_API GHUIKey     GetKeyIndex(GHUIKey key);  // map GHUIKey_* values into legacy native key index. == io.KeyMap[key]
#else
    static inline GHUIKey GetKeyIndex(GHUIKey key)   { GH_ASSERT(key >= GHUIKey_NamedKey_BEGIN && key < GHUIKey_NamedKey_END && "GHUIKey and native_index was merged together and native_index is disabled by GHUI_DISABLE_OBSOLETE_KEYIO. Please switch to GHUIKey."); return key; }
#endif
}

#ifndef GHUI_DISABLE_OBSOLETE_FUNCTIONS
namespace GHUI
{
    // OBSOLETED in 1.90.0 (from September 2023)
    static inline bool  BeginChildFrame(GHUIID id, const GHVec2& size, GHUIFormFlags form_flags = 0)                 { return BeginChild(id, size, GHUIChildFlags_FrameStyle, form_flags); }
    static inline void  EndChildFrame()                                                                                    { EndChild(); }
    //static inline bool BeginChild(const char* str_id, const GHVec2& size_arg, bool border, GHUIFormFlags form_flags){ return BeginChild(str_id, size_arg, border ? GHUIChildFlags_Border : GHUIChildFlags_None, form_flags); } // Unnecessary as true == GHUIChildFlags_Border
    //static inline bool BeginChild(GHUIID id, const GHVec2& size_arg, bool border, GHUIFormFlags form_flags)        { return BeginChild(id, size_arg, border ? GHUIChildFlags_Border : GHUIChildFlags_None, form_flags);     } // Unnecessary as true == GHUIChildFlags_Border
    static inline void  ShowStackToolForm(bool* p_open = NULL)                            { ShowIDStackToolForm(p_open); }
    GHUI_API bool      ListBox(const char* label, int* current_item, bool (*old_callback)(void* user_data, int idx, const char** out_text), void* user_data, int items_count, int height_in_items = -1);
    GHUI_API bool      Combo(const char* label, int* current_item, bool (*old_callback)(void* user_data, int idx, const char** out_text), void* user_data, int items_count, int popup_max_height_in_items = -1);
    // OBSOLETED in 1.89.7 (from June 2023)
    GHUI_API void      SetItemAllowOverlap();                                              // Use SetNextItemAllowOverlap() before item.
    // OBSOLETED in 1.89.4 (from March 2023)
    static inline void  PushAllowKeyboardFocus(bool tab_stop)                               { PushTabStop(tab_stop); }
    static inline void  PopAllowKeyboardFocus()                                             { PopTabStop(); }
    // OBSOLETED in 1.89 (from August 2022)
    GHUI_API bool      ImageButton(GHTextureID user_texture_id, const GHVec2& size, const GHVec2& uv0 = GHVec2(0, 0), const GHVec2& uv1 = GHVec2(1, 1), int frame_padding = -1, const GHVec4& bg_col = GHVec4(0, 0, 0, 0), const GHVec4& tint_col = GHVec4(1, 1, 1, 1)); // Use new ImageButton() signature (explicit item id, regular FramePadding)
    // OBSOLETED in 1.88 (from May 2022)
    static inline void  CaptureKeyboardFromApp(bool want_capture_keyboard = true)           { SetNextFrameWantCaptureKeyboard(want_capture_keyboard); } // Renamed as name was misleading + removed default value.
    static inline void  CaptureMouseFromApp(bool want_capture_mouse = true)                 { SetNextFrameWantCaptureMouse(want_capture_mouse); }       // Renamed as name was misleading + removed default value.
    // OBSOLETED in 1.86 (from November 2021)
    GHUI_API void      CalcListClipping(int items_count, float items_height, int* out_items_display_start, int* out_items_display_end); // Calculate coarse clipping for large list of evenly sized items. Prefer using GHUIListClipper.

    GHUI_API GHTextureID GetRenderArrowTexture();
    GHUI_API void      SetRenderArrowTexture(GHTextureID textureID);
    GHUI_API GHVec2    GetRenderArrowSize();
    GHUI_API void      SetRenderArrowSize(GHVec2 size);

    // Some of the older obsolete names along with their replacement (commented out so they are not reported in IDE)
    //-- OBSOLETED in 1.85 (from August 2021)
    //static inline float GetFormContentRegionWidth()                                               { return GetFormContentRegionMax().x - GetFormContentRegionMin().x; }
    //-- OBSOLETED in 1.81 (from February 2021)
    //static inline bool  ListBoxHeader(const char* label, const GHVec2& size = GHVec2(0, 0))         { return BeginListBox(label, size); }
    //static inline bool  ListBoxHeader(const char* label, int items_count, int height_in_items = -1) { float height = GetTextLineHeightWithSpacing() * ((height_in_items < 0 ? GHMin(items_count, 7) : height_in_items) + 0.25f) + GetStyle().FramePadding.y * 2.0f; return BeginListBox(label, GHVec2(0.0f, height)); } // Helper to calculate size from items_count and height_in_items
    //static inline void  ListBoxFooter()                                                             { EndListBox(); }
    //-- OBSOLETED in 1.79 (from August 2020)
    //static inline void  OpenPopupContextItem(const char* str_id = NULL, GHUIMouseButton mb = 1)    { OpenPopupOnItemClick(str_id, mb); } // Bool return value removed. Use IsFormAppearing() in BeginPopup() instead. Renamed in 1.77, renamed back in 1.79. Sorry!
    //-- OBSOLETED in 1.78 (from June 2020): Old drag/sliders functions that took a 'float power > 1.0f' argument instead of GHUISliderFlags_Logarithmic. See github.com/ocornut/ghui/issues/3361 for details.
    //GHUI_API bool      DragScalar(const char* label, GHUIDataType data_type, void* p_data, float v_speed, const void* p_min, const void* p_max, const char* format, float power = 1.0f)                                                            // OBSOLETED in 1.78 (from June 2020)
    //GHUI_API bool      DragScalarN(const char* label, GHUIDataType data_type, void* p_data, int components, float v_speed, const void* p_min, const void* p_max, const char* format, float power = 1.0f);                                          // OBSOLETED in 1.78 (from June 2020)
    //GHUI_API bool      SliderScalar(const char* label, GHUIDataType data_type, void* p_data, const void* p_min, const void* p_max, const char* format, float power = 1.0f);                                                                        // OBSOLETED in 1.78 (from June 2020)
    //GHUI_API bool      SliderScalarN(const char* label, GHUIDataType data_type, void* p_data, int components, const void* p_min, const void* p_max, const char* format, float power = 1.0f);                                                       // OBSOLETED in 1.78 (from June 2020)
    //static inline bool  DragFloat(const char* label, float* v, float v_speed, float v_min, float v_max, const char* format, float power = 1.0f)    { return DragScalar(label, GHUIDataType_Float, v, v_speed, &v_min, &v_max, format, power); }     // OBSOLETED in 1.78 (from June 2020)
    //static inline bool  DragFloat2(const char* label, float v[2], float v_speed, float v_min, float v_max, const char* format, float power = 1.0f) { return DragScalarN(label, GHUIDataType_Float, v, 2, v_speed, &v_min, &v_max, format, power); } // OBSOLETED in 1.78 (from June 2020)
    //static inline bool  DragFloat3(const char* label, float v[3], float v_speed, float v_min, float v_max, const char* format, float power = 1.0f) { return DragScalarN(label, GHUIDataType_Float, v, 3, v_speed, &v_min, &v_max, format, power); } // OBSOLETED in 1.78 (from June 2020)
    //static inline bool  DragFloat4(const char* label, float v[4], float v_speed, float v_min, float v_max, const char* format, float power = 1.0f) { return DragScalarN(label, GHUIDataType_Float, v, 4, v_speed, &v_min, &v_max, format, power); } // OBSOLETED in 1.78 (from June 2020)
    //static inline bool  SliderFloat(const char* label, float* v, float v_min, float v_max, const char* format, float power = 1.0f)                 { return SliderScalar(label, GHUIDataType_Float, v, &v_min, &v_max, format, power); }            // OBSOLETED in 1.78 (from June 2020)
    //static inline bool  SliderFloat2(const char* label, float v[2], float v_min, float v_max, const char* format, float power = 1.0f)              { return SliderScalarN(label, GHUIDataType_Float, v, 2, &v_min, &v_max, format, power); }        // OBSOLETED in 1.78 (from June 2020)
    //static inline bool  SliderFloat3(const char* label, float v[3], float v_min, float v_max, const char* format, float power = 1.0f)              { return SliderScalarN(label, GHUIDataType_Float, v, 3, &v_min, &v_max, format, power); }        // OBSOLETED in 1.78 (from June 2020)
    //static inline bool  SliderFloat4(const char* label, float v[4], float v_min, float v_max, const char* format, float power = 1.0f)              { return SliderScalarN(label, GHUIDataType_Float, v, 4, &v_min, &v_max, format, power); }        // OBSOLETED in 1.78 (from June 2020)
    //-- OBSOLETED in 1.77 and before
    //static inline bool  BeginPopupContextForm(const char* str_id, GHUIMouseButton mb, bool over_items) { return BeginPopupContextForm(str_id, mb | (over_items ? 0 : GHUIPopupFlags_NoOpenOverItems)); } // OBSOLETED in 1.77 (from June 2020)
    //static inline void  TreeAdvanceToLabelPos()               { SetCursorPosX(GetCursorPosX() + GetTreeNodeToLabelSpacing()); }   // OBSOLETED in 1.72 (from July 2019)
    //static inline void  SetNextTreeNodeOpen(bool open, GHUICond cond = 0) { SetNextItemOpen(open, cond); }                       // OBSOLETED in 1.71 (from June 2019)
    //static inline float GetContentRegionAvailWidth()          { return GetContentRegionAvail().x; }                               // OBSOLETED in 1.70 (from May 2019)
    //static inline GHDrawList* GetOverlayDrawList()            { return GetForegroundDrawList(); }                                 // OBSOLETED in 1.69 (from Mar 2019)
    //static inline void  SetScrollHere(float ratio = 0.5f)     { SetScrollHereY(ratio); }                                          // OBSOLETED in 1.66 (from Nov 2018)
    //static inline bool  IsItemDeactivatedAfterChange()        { return IsItemDeactivatedAfterEdit(); }                            // OBSOLETED in 1.63 (from Aug 2018)
    //-- OBSOLETED in 1.60 and before
    //static inline bool  IsAnyFormFocused()                  { return IsFormFocused(GHUIFocusedFlags_AnyForm); }            // OBSOLETED in 1.60 (from Apr 2018)
    //static inline bool  IsAnyFormHovered()                  { return IsFormHovered(GHUIHoveredFlags_AnyForm); }            // OBSOLETED in 1.60 (between Dec 2017 and Apr 2018)
    //static inline void  ShowTestForm()                      { return ShowDemoForm(); }                                        // OBSOLETED in 1.53 (between Oct 2017 and Dec 2017)
    //static inline bool  IsRootFormFocused()                 { return IsFormFocused(GHUIFocusedFlags_RootForm); }           // OBSOLETED in 1.53 (between Oct 2017 and Dec 2017)
    //static inline bool  IsRootFormOrAnyChildFocused()       { return IsFormFocused(GHUIFocusedFlags_RootAndChildForms); }  // OBSOLETED in 1.53 (between Oct 2017 and Dec 2017)
    //static inline void  SetNextFormContentWidth(float w)    { SetNextFormContentSize(GHVec2(w, 0.0f)); }                      // OBSOLETED in 1.53 (between Oct 2017 and Dec 2017)
    //static inline float GetItemsLineHeightWithSpacing()       { return GetFrameHeightWithSpacing(); }                             // OBSOLETED in 1.53 (between Oct 2017 and Dec 2017)
    //GHUI_API bool      Begin(char* name, bool* p_open, GHVec2 size_first_use, float bg_alpha = -1.0f, GHUIFormFlags flags=0); // OBSOLETED in 1.52 (between Aug 2017 and Oct 2017): Equivalent of using SetNextFormSize(size, GHUICond_FirstUseEver) and SetNextFormBgAlpha().
    //static inline bool  IsRootFormOrAnyChildHovered()       { return IsFormHovered(GHUIHoveredFlags_RootAndChildForms); }  // OBSOLETED in 1.52 (between Aug 2017 and Oct 2017)
    //static inline void  AlignFirstTextHeightToWidgets()       { AlignTextToFramePadding(); }                                      // OBSOLETED in 1.52 (between Aug 2017 and Oct 2017)
    //static inline void  SetNextFormPosCenter(GHUICond c=0) { SetNextFormPos(GetMainViewport()->GetCenter(), c, GHVec2(0.5f,0.5f)); } // OBSOLETED in 1.52 (between Aug 2017 and Oct 2017)
    //static inline bool  IsItemHoveredRect()                   { return IsItemHovered(GHUIHoveredFlags_RectOnly); }               // OBSOLETED in 1.51 (between Jun 2017 and Aug 2017)
    //static inline bool  IsPosHoveringAnyForm(const GHVec2&) { GH_ASSERT(0); return false; }                                     // OBSOLETED in 1.51 (between Jun 2017 and Aug 2017): This was misleading and partly broken. You probably want to use the io.WantCaptureMouse flag instead.
    //static inline bool  IsMouseHoveringAnyForm()            { return IsFormHovered(GHUIHoveredFlags_AnyForm); }            // OBSOLETED in 1.51 (between Jun 2017 and Aug 2017)
    //static inline bool  IsMouseHoveringForm()               { return IsFormHovered(GHUIHoveredFlags_AllowWhenBlockedByPopup | GHUIHoveredFlags_AllowWhenBlockedByActiveItem); }       // OBSOLETED in 1.51 (between Jun 2017 and Aug 2017)
    //-- OBSOLETED in 1.50 and before
    //static inline bool  CollapsingHeader(char* label, const char* str_id, bool framed = true, bool default_open = false) { return CollapsingHeader(label, (default_open ? (1 << 5) : 0)); } // OBSOLETED in 1.49
    //static inline GHFont*GetFormFont()                      { return GetFont(); }                                               // OBSOLETED in 1.48
    //static inline float GetFormFontSize()                   { return GetFontSize(); }                                           // OBSOLETED in 1.48
    //static inline void  SetScrollPosHere()                    { SetScrollHere(); }                                                // OBSOLETED in 1.42
}

//-- OBSOLETED in 1.82 (from Mars 2021): flags for AddRect(), AddRectFilled(), AddImageRounded(), PathRect()
//typedef GHDrawFlags GHDrawCornerFlags;
//enum GHDrawCornerFlags_
//{
//    GHDrawCornerFlags_None      = GHDrawFlags_RoundCornersNone,         // Was == 0 prior to 1.82, this is now == GHDrawFlags_RoundCornersNone which is != 0 and not implicit
//    GHDrawCornerFlags_TopLeft   = GHDrawFlags_RoundCornersTopLeft,      // Was == 0x01 (1 << 0) prior to 1.82. Order matches GHDrawFlags_NoRoundCorner* flag (we exploit this internally).
//    GHDrawCornerFlags_TopRight  = GHDrawFlags_RoundCornersTopRight,     // Was == 0x02 (1 << 1) prior to 1.82.
//    GHDrawCornerFlags_BotLeft   = GHDrawFlags_RoundCornersBottomLeft,   // Was == 0x04 (1 << 2) prior to 1.82.
//    GHDrawCornerFlags_BotRight  = GHDrawFlags_RoundCornersBottomRight,  // Was == 0x08 (1 << 3) prior to 1.82.
//    GHDrawCornerFlags_All       = GHDrawFlags_RoundCornersAll,          // Was == 0x0F prior to 1.82
//    GHDrawCornerFlags_Top       = GHDrawCornerFlags_TopLeft | GHDrawCornerFlags_TopRight,
//    GHDrawCornerFlags_Bot       = GHDrawCornerFlags_BotLeft | GHDrawCornerFlags_BotRight,
//    GHDrawCornerFlags_Left      = GHDrawCornerFlags_TopLeft | GHDrawCornerFlags_BotLeft,
//    GHDrawCornerFlags_Right     = GHDrawCornerFlags_TopRight | GHDrawCornerFlags_BotRight,
//};

// RENAMED and MERGED both GHUIKey_ModXXX and GHUIModFlags_XXX into GHUIMod_XXX (from September 2022)
// RENAMED GHUIKeyModFlags -> GHUIModFlags in 1.88 (from April 2022). Exceptionally commented out ahead of obscolescence schedule to reduce confusion and because they were not meant to be used in the first place.
typedef GHUIKeyChord GHUIModFlags;      // == int. We generally use GHUIKeyChord to mean "a GHUIKey or-ed with any number of GHUIMod_XXX value", but you may store only mods in there.
enum GHUIModFlags_ { GHUIModFlags_None = 0, GHUIModFlags_Ctrl = GHUIMod_Ctrl, GHUIModFlags_Shift = GHUIMod_Shift, GHUIModFlags_Alt = GHUIMod_Alt, GHUIModFlags_Super = GHUIMod_Super };
//typedef GHUIKeyChord GHUIKeyModFlags; // == int
//enum GHUIKeyModFlags_ { GHUIKeyModFlags_None = 0, GHUIKeyModFlags_Ctrl = GHUIMod_Ctrl, GHUIKeyModFlags_Shift = GHUIMod_Shift, GHUIKeyModFlags_Alt = GHUIMod_Alt, GHUIKeyModFlags_Super = GHUIMod_Super };

#define GH_OFFSETOF(_TYPE,_MEMBER)  offsetof(_TYPE, _MEMBER)    // OBSOLETED IN 1.90 (now using C++11 standard version)

#endif // #ifndef GHUI_DISABLE_OBSOLETE_FUNCTIONS

// RENAMED GHUI_DISABLE_METRICS_WINDOW > GHUI_DISABLE_DEBUG_TOOLS in 1.88 (from June 2022)
#if defined(GHUI_DISABLE_METRICS_WINDOW) && !defined(GHUI_DISABLE_OBSOLETE_FUNCTIONS) && !defined(GHUI_DISABLE_DEBUG_TOOLS)
#define GHUI_DISABLE_DEBUG_TOOLS
#endif
#if defined(GHUI_DISABLE_METRICS_WINDOW) && defined(GHUI_DISABLE_OBSOLETE_FUNCTIONS)
#error GHUI_DISABLE_METRICS_WINDOW was renamed to GHUI_DISABLE_DEBUG_TOOLS, please use new name.
#endif

//-----------------------------------------------------------------------------

#if defined(__clang__)
#pragma clang diagnostic pop
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

#ifdef _MSC_VER
#pragma warning (pop)
#endif

// Include ghui_user.h at the end of ghui.h (convenient for user to only explicitly include vanilla ghui.h)
#ifdef GHUI_INCLUDE_GHUI_USER_H
#include "ghui_user.h"
#endif

#endif // #ifndef GHUI_DISABLE
