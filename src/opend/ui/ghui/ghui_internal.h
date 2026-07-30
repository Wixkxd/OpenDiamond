// ghui, v1.90.1 WIP
// (internal structures/api)

// You may use this file to debug, understand or extend GHUI features but we don't provide any guarantee of forward compatibility.

/*

Index of this file:

// [SECTION] Header mess
// [SECTION] Forward declarations
// [SECTION] Context pointer
// [SECTION] STB libraries includes
// [SECTION] Macros
// [SECTION] Generic helpers
// [SECTION] GHDrawList support
// [SECTION] Widgets support: flags, enums, data structures
// [SECTION] Inputs support
// [SECTION] Clipper support
// [SECTION] Navigation support
// [SECTION] Typing-select support
// [SECTION] Columns support
// [SECTION] Multi-select support
// [SECTION] Docking support
// [SECTION] Viewport support
// [SECTION] Settings support
// [SECTION] Localization support
// [SECTION] Metrics, Debug tools
// [SECTION] Generic context hooks
// [SECTION] GHUIContext (main ghui context)
// [SECTION] GHUIFormTempData, GHUIForm
// [SECTION] Tab bar, Tab item support
// [SECTION] Table support
// [SECTION] GHUI internal API
// [SECTION] GHFontAtlas internal API
// [SECTION] Test Engine specific hooks (ghui_test_engine)

*/

#pragma once
#ifndef GHUI_DISABLE

//-----------------------------------------------------------------------------
// [SECTION] Header mess
//-----------------------------------------------------------------------------

#ifndef GHUI_VERSION
#include "ghui.h"
#endif

#include <stdio.h>      // FILE*, sscanf
#include <stdlib.h>     // NULL, malloc, free, qsort, atoi, atof
#include <math.h>       // sqrtf, fabsf, fmodf, powf, floorf, ceilf, cosf, sinf
#include <limits.h>     // INT_MIN, INT_MAX

// Enable SSE intrinsics if available
#if (defined __SSE__ || defined __x86_64__ || defined _M_X64 || (defined(_M_IX86_FP) && (_M_IX86_FP >= 1))) && !defined(GHUI_DISABLE_SSE)
#define GHUI_ENABLE_SSE
#include <immintrin.h>
#endif

// Visual Studio warnings
#ifdef _MSC_VER
#pragma warning (push)
#pragma warning (disable: 4251)     // class 'xxx' needs to have dll-interface to be used by clients of struct 'xxx' // when GHUI_API is set to__declspec(dllexport)
#pragma warning (disable: 26812)    // The enum type 'xxx' is unscoped. Prefer 'enum class' over 'enum' (Enum.3). [MSVC Static Analyzer)
#pragma warning (disable: 26495)    // [Static Analyzer] Variable 'XXX' is uninitialized. Always initialize a member variable (type.6).
#if defined(_MSC_VER) && _MSC_VER >= 1922 // MSVC 2019 16.2 or later
#pragma warning (disable: 5054)     // operator '|': deprecated between enumerations of different types
#endif
#endif

// Clang/GCC warnings with -Weverything
#if defined(__clang__)
#pragma clang diagnostic push
#if __has_warning("-Wunknown-warning-option")
#pragma clang diagnostic ignored "-Wunknown-warning-option"         // warning: unknown warning group 'xxx'
#endif
#pragma clang diagnostic ignored "-Wunknown-pragmas"                // warning: unknown warning group 'xxx'
#pragma clang diagnostic ignored "-Wfloat-equal"                    // warning: comparing floating point with == or != is unsafe // storing and comparing against same constants ok, for GHFloor()
#pragma clang diagnostic ignored "-Wunused-function"                // for stb_textedit.h
#pragma clang diagnostic ignored "-Wmissing-prototypes"             // for stb_textedit.h
#pragma clang diagnostic ignored "-Wold-style-cast"
#pragma clang diagnostic ignored "-Wzero-as-null-pointer-constant"
#pragma clang diagnostic ignored "-Wdouble-promotion"
#pragma clang diagnostic ignored "-Wimplicit-int-float-conversion"  // warning: implicit conversion from 'xxx' to 'float' may lose precision
#pragma clang diagnostic ignored "-Wmissing-noreturn"               // warning: function 'xxx' could be declared with attribute 'noreturn'
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpragmas"              // warning: unknown option after '#pragma GCC diagnostic' kind
#pragma GCC diagnostic ignored "-Wclass-memaccess"      // [__GNUC__ >= 8] warning: 'memset/memcpy' clearing/writing an object of type 'xxxx' with no trivial copy-assignment; use assignment or value-initialization instead
#endif

// In 1.89.4, we moved the implementation of "courtesy maths operators" from ghui_internal.h in ghui.h
// As they are frequently requested, we do not want to encourage to many people using ghui_internal.h
#if defined(GHUI_DEFINE_MATH_OPERATORS) && !defined(GHUI_DEFINE_MATH_OPERATORS_IMPLEMENTED)
#error Please '#define GHUI_DEFINE_MATH_OPERATORS' _BEFORE_ including ghui.h!
#endif

// Legacy defines
#ifdef GHUI_DISABLE_FORMAT_STRING_FUNCTIONS            // Renamed in 1.74
#error Use GHUI_DISABLE_DEFAULT_FORMAT_FUNCTIONS
#endif
#ifdef GHUI_DISABLE_MATH_FUNCTIONS                     // Renamed in 1.74
#error Use GHUI_DISABLE_DEFAULT_MATH_FUNCTIONS
#endif

// Enable stb_truetype by default unless FreeType is enabled.
// You can compile with both by defining both GHUI_ENABLE_FREETYPE and GHUI_ENABLE_STB_TRUETYPE together.
#ifndef GHUI_ENABLE_FREETYPE
#define GHUI_ENABLE_STB_TRUETYPE
#endif

//-----------------------------------------------------------------------------
// [SECTION] Forward declarations
//-----------------------------------------------------------------------------

struct GHBitVector;                 // Store 1-bit per value
struct GHRect;                      // An axis-aligned rectangle (2 points)
struct GHDrawDataBuilder;           // Helper to build a GHDrawData instance
struct GHDrawListSharedData;        // Data shared between all GHDrawList instances
struct GHUIColorMod;               // Stacked color modifier, backup of modified data so we can restore it
struct GHUIContext;                // Main GHUI context
struct GHUIContextHook;            // Hook for extensions like GHUITestEngine
struct GHUIDataVarInfo;            // Variable information (e.g. to avoid style variables from an enum)
struct GHUIDataTypeInfo;           // Type information associated to a GHUIDataType enum
struct GHUIGroupData;              // Stacked storage data for BeginGroup()/EndGroup()
struct GHUIInputTextState;         // Internal state of the currently focused/edited text input box
struct GHUIInputTextDeactivateData;// Short term storage to backup text of a deactivating InputText() while another is stealing active id
struct GHUILastItemData;           // Status storage for last submitted items
struct GHUILocEntry;               // A localization entry.
struct GHUIMenuColumns;            // Simple column measurement, currently used for MenuItem() only
struct GHUINavItemData;            // Result of a gamepad/keyboard directional navigation move query result
struct GHUINavTreeNodeData;        // Temporary storage for last TreeNode() being a Left arrow landing candidate.
struct GHUIMetricsConfig;          // Storage for ShowMetricsForm() and DebugNodeXXX() functions
struct GHUINextFormData;         // Storage for SetNextForm** functions
struct GHUINextItemData;           // Storage for SetNextItem** functions
struct GHUIOldColumnData;          // Storage data for a single column for legacy Columns() api
struct GHUIOldColumns;             // Storage data for a columns set for legacy Columns() api
struct GHUIPopupData;              // Storage for current popup stack
struct GHUISettingsHandler;        // Storage for one type registered in the .ini file
struct GHUIStackSizes;             // Storage of stack sizes for debugging/asserting
struct GHUIStyleMod;               // Stacked style modifier, backup of modified data so we can restore it
struct GHUITabBar;                 // Storage for a tab bar
struct GHUITabItem;                // Storage for a tab item (within a tab bar)
struct GHUITable;                  // Storage for a table
struct GHUITableColumn;            // Storage for one column of a table
struct GHUITableInstanceData;      // Storage for one instance of a same table
struct GHUITableTempData;          // Temporary storage for one table (one per table in the stack), shared between tables.
struct GHUITableSettings;          // Storage for a table .ini settings
struct GHUITableColumnsSettings;   // Storage for a column .ini settings
struct GHUITypingSelectState;      // Storage for GetTypingSelectRequest()
struct GHUITypingSelectRequest;    // Storage for GetTypingSelectRequest() (aimed to be public)
struct GHUIForm;                 // Storage for one form
struct GHUIFormTempData;         // Temporary storage for one form (that's the data which in theory we could ditch at the end of the frame, in practice we currently keep it for each form)
struct GHUIFormSettings;         // Storage for a form .ini settings (we keep one of those even if the actual form wasn't instanced during this session)

// Enumerations
// Use your programming IDE "Go to definition" facility on the names of the center columns to find the actual flags/enum lists.
enum GHUILocKey : int;                 // -> enum GHUILocKey              // Enum: a localization entry for translation.
typedef int GHUILayoutType;            // -> enum GHUILayoutType_         // Enum: Horizontal or vertical

// Flags
typedef int GHUIActivateFlags;         // -> enum GHUIActivateFlags_      // Flags: for navigation/focus function (will be for ActivateItem() later)
typedef int GHUIDebugLogFlags;         // -> enum GHUIDebugLogFlags_      // Flags: for ShowDebugLogForm(), g.DebugLogFlags
typedef int GHUIFocusRequestFlags;     // -> enum GHUIFocusRequestFlags_  // Flags: for FocusForm();
typedef int GHUIInputFlags;            // -> enum GHUIInputFlags_         // Flags: for IsKeyPressed(), IsMouseClicked(), SetKeyOwner(), SetItemKeyOwner() etc.
typedef int GHUIItemFlags;             // -> enum GHUIItemFlags_          // Flags: for PushItemFlag(), g.LastItemData.InFlags
typedef int GHUIItemStatusFlags;       // -> enum GHUIItemStatusFlags_    // Flags: for g.LastItemData.StatusFlags
typedef int GHUIOldColumnFlags;        // -> enum GHUIOldColumnFlags_     // Flags: for BeginColumns()
typedef int GHUINavHighlightFlags;     // -> enum GHUINavHighlightFlags_  // Flags: for RenderNavHighlight()
typedef int GHUINavMoveFlags;          // -> enum GHUINavMoveFlags_       // Flags: for navigation requests
typedef int GHUINextItemDataFlags;     // -> enum GHUINextItemDataFlags_  // Flags: for SetNextItemXXX() functions
typedef int GHUINextFormDataFlags;   // -> enum GHUINextFormDataFlags_// Flags: for SetNextFormXXX() functions
typedef int GHUIScrollFlags;           // -> enum GHUIScrollFlags_        // Flags: for ScrollToItem() and navigation requests
typedef int GHUISeparatorFlags;        // -> enum GHUISeparatorFlags_     // Flags: for SeparatorEx()
typedef int GHUITextFlags;             // -> enum GHUITextFlags_          // Flags: for TextEx()
typedef int GHUITooltipFlags;          // -> enum GHUITooltipFlags_       // Flags: for BeginTooltipEx()
typedef int GHUITypingSelectFlags;     // -> enum GHUITypingSelectFlags_  // Flags: for GetTypingSelectRequest()

typedef void (*GHUIErrorLogCallback)(void* user_data, const char* fmt, ...);

//-----------------------------------------------------------------------------
// [SECTION] Context pointer
// See implementation of this variable in ghui.cpp for comments and details.
//-----------------------------------------------------------------------------

#ifndef GGHUI
extern GHUI_API GHUIContext* GGHUI;  // Current implicit context pointer
#endif

//-------------------------------------------------------------------------
// [SECTION] STB libraries includes
//-------------------------------------------------------------------------

namespace GHStb
{

#undef GHSTB_TEXTEDIT_STRING
#undef GHSTB_TEXTEDIT_CHARTYPE
#define GHSTB_TEXTEDIT_STRING             GHUIInputTextState
#define GHSTB_TEXTEDIT_CHARTYPE           GHWchar
#define GHSTB_TEXTEDIT_GETWIDTH_NEWLINE   (-1.0f)
#define GHSTB_TEXTEDIT_UNDOSTATECOUNT     99
#define GHSTB_TEXTEDIT_UNDOCHARCOUNT      999
#include "ghstb_textedit.h"

} // namespace GHStb

//-----------------------------------------------------------------------------
// [SECTION] Macros
//-----------------------------------------------------------------------------

// Debug Printing Into TTY
// (since GHUI_VERSION_NUM >= 18729: GHUI_DEBUG_LOG was reworked into GHUI_DEBUG_PRINTF (and removed framecount from it). If you were using a #define GHUI_DEBUG_LOG please rename)
#ifndef GHUI_DEBUG_PRINTF
#ifndef GHUI_DISABLE_DEFAULT_FORMAT_FUNCTIONS
#define GHUI_DEBUG_PRINTF(_FMT,...)    printf(_FMT, __VA_ARGS__)
#else
#define GHUI_DEBUG_PRINTF(_FMT,...)    ((void)0)
#endif
#endif

// Debug Logging for ShowDebugLogForm(). This is designed for relatively rare events so please don't spam.
#ifndef GHUI_DISABLE_DEBUG_TOOLS
#define GHUI_DEBUG_LOG(...)            GHUI::DebugLog(__VA_ARGS__)
#else
#define GHUI_DEBUG_LOG(...)            ((void)0)
#endif
#define GHUI_DEBUG_LOG_ACTIVEID(...)   do { if (g.DebugLogFlags & GHUIDebugLogFlags_EventActiveId) GHUI_DEBUG_LOG(__VA_ARGS__); } while (0)
#define GHUI_DEBUG_LOG_FOCUS(...)      do { if (g.DebugLogFlags & GHUIDebugLogFlags_EventFocus)    GHUI_DEBUG_LOG(__VA_ARGS__); } while (0)
#define GHUI_DEBUG_LOG_POPUP(...)      do { if (g.DebugLogFlags & GHUIDebugLogFlags_EventPopup)    GHUI_DEBUG_LOG(__VA_ARGS__); } while (0)
#define GHUI_DEBUG_LOG_NAV(...)        do { if (g.DebugLogFlags & GHUIDebugLogFlags_EventNav)      GHUI_DEBUG_LOG(__VA_ARGS__); } while (0)
#define GHUI_DEBUG_LOG_SELECTION(...)  do { if (g.DebugLogFlags & GHUIDebugLogFlags_EventSelection)GHUI_DEBUG_LOG(__VA_ARGS__); } while (0)
#define GHUI_DEBUG_LOG_CLIPPER(...)    do { if (g.DebugLogFlags & GHUIDebugLogFlags_EventClipper)  GHUI_DEBUG_LOG(__VA_ARGS__); } while (0)
#define GHUI_DEBUG_LOG_IO(...)         do { if (g.DebugLogFlags & GHUIDebugLogFlags_EventIO)       GHUI_DEBUG_LOG(__VA_ARGS__); } while (0)

// Static Asserts
#define GH_STATIC_ASSERT(_COND)         static_assert(_COND, "")

// "Paranoid" Debug Asserts are meant to only be enabled during specific debugging/work, otherwise would slow down the code too much.
// We currently don't have many of those so the effect is currently negligible, but onward intent to add more aggressive ones in the code.
//#define GHUI_DEBUG_PARANOID
#ifdef GHUI_DEBUG_PARANOID
#define GH_ASSERT_PARANOID(_EXPR)       GH_ASSERT(_EXPR)
#else
#define GH_ASSERT_PARANOID(_EXPR)
#endif

// Error handling
// Down the line in some frameworks/languages we would like to have a way to redirect those to the programmer and recover from more faults.
#ifndef GH_ASSERT_USER_ERROR
#define GH_ASSERT_USER_ERROR(_EXP,_MSG) GH_ASSERT((_EXP) && _MSG)   // Recoverable User Error
#endif

// Misc Macros
#define GH_PI                           3.14159265358979323846f
#ifdef _WIN32
#define GH_NEWLINE                      "\r\n"   // Play it nice with Forms users (Update: since 2018-05, Notepad finally appears to support Unix-style carriage returns!)
#else
#define GH_NEWLINE                      "\n"
#endif
#ifndef GH_TABSIZE                      // Until we move this to runtime and/or add proper tab support, at least allow users to compile-time override
#define GH_TABSIZE                      (4)
#endif
#define GH_MEMALIGN(_OFF,_ALIGN)        (((_OFF) + ((_ALIGN) - 1)) & ~((_ALIGN) - 1))           // Memory align e.g. GH_ALIGN(0,4)=0, GH_ALIGN(1,4)=4, GH_ALIGN(4,4)=4, GH_ALIGN(5,4)=8
#define GH_F32_TO_INT8_UNBOUND(_VAL)    ((int)((_VAL) * 255.0f + ((_VAL)>=0 ? 0.5f : -0.5f)))   // Unsaturated, for display purpose
#define GH_F32_TO_INT8_SAT(_VAL)        ((int)(GHSaturate(_VAL) * 255.0f + 0.5f))               // Saturated, always output 0..255
#define GH_TRUNC(_VAL)                  ((float)(int)(_VAL))                                    // GHTrunc() is not inlined in MSVC debug builds
#define GH_ROUND(_VAL)                  ((float)(int)((_VAL) + 0.5f))                           //
#define GH_STRINGIFY_HELPER(_X)         #_X
#define GH_STRINGIFY(_X)                GH_STRINGIFY_HELPER(_X)                                 // Preprocessor idiom to stringify e.g. an integer.
#ifndef GHUI_DISABLE_OBSOLETE_FUNCTIONS
#define GH_FLOOR GH_TRUNC
#endif

// Enforce cdecl calling convention for functions called by the standard library, in case compilation settings changed the default to e.g. __vectorcall
#ifdef _MSC_VER
#define GHUI_CDECL __cdecl
#else
#define GHUI_CDECL
#endif

// Warnings
#if defined(_MSC_VER) && !defined(__clang__)
#define GH_MSVC_WARNING_SUPPRESS(XXXX)  __pragma(warning(suppress: XXXX))
#else
#define GH_MSVC_WARNING_SUPPRESS(XXXX)
#endif

// Debug Tools
// Use 'Metrics/Debugger->Tools->Item Picker' to break into the call-stack of a specific item.
// This will call GH_DEBUG_BREAK() which you may redefine yourself. See https://github.com/scottt/debugbreak for more reference.
#ifndef GH_DEBUG_BREAK
#if defined (_MSC_VER)
#define GH_DEBUG_BREAK()    __debugbreak()
#elif defined(__clang__)
#define GH_DEBUG_BREAK()    __builtin_debugtrap()
#elif defined(__GNUC__) && (defined(__i386__) || defined(__x86_64__))
#define GH_DEBUG_BREAK()    __asm__ volatile("int $0x03")
#elif defined(__GNUC__) && defined(__thumb__)
#define GH_DEBUG_BREAK()    __asm__ volatile(".inst 0xde01")
#elif defined(__GNUC__) && defined(__arm__) && !defined(__thumb__)
#define GH_DEBUG_BREAK()    __asm__ volatile(".inst 0xe7f001f0");
#else
#define GH_DEBUG_BREAK()    GH_ASSERT(0)    // It is expected that you define GH_DEBUG_BREAK() into something that will break nicely in a debugger!
#endif
#endif // #ifndef GH_DEBUG_BREAK

// Format specifiers, printing 64-bit hasn't been decently standardized...
// In a real application you should be using PRId64 and PRIu64 from <inttypes.h> (non-forms) and on Forms define them yourself.
#if defined(_MSC_VER) && !defined(__clang__)
#define GH_PRId64   "I64d"
#define GH_PRIu64   "I64u"
#define GH_PRIX64   "I64X"
#else
#define GH_PRId64   "lld"
#define GH_PRIu64   "llu"
#define GH_PRIX64   "llX"
#endif

//-----------------------------------------------------------------------------
// [SECTION] Generic helpers
// Note that the GHXXX helpers functions are lower-level than GHUI functions.
// GHUI functions or the GHUI context are never called/used from other GHXXX functions.
//-----------------------------------------------------------------------------
// - Helpers: Hashing
// - Helpers: Sorting
// - Helpers: Bit manipulation
// - Helpers: String
// - Helpers: Formatting
// - Helpers: UTF-8 <> wchar conversions
// - Helpers: GHVec2/GHVec4 operators
// - Helpers: Maths
// - Helpers: Geometry
// - Helper: GHVec1
// - Helper: GHVec2ih
// - Helper: GHRect
// - Helper: GHBitArray
// - Helper: GHBitVector
// - Helper: GHSpan<>, GHSpanAllocator<>
// - Helper: GHPool<>
// - Helper: GHChunkStream<>
// - Helper: GHUITextIndex
//-----------------------------------------------------------------------------

// Helpers: Hashing
GHUI_API GHUIID       GHHashData(const void* data, size_t data_size, GHUIID seed = 0);
GHUI_API GHUIID       GHHashStr(const char* data, size_t data_size = 0, GHUIID seed = 0);

// Helpers: Sorting
#ifndef GHQsort
static inline void      GHQsort(void* base, size_t count, size_t size_of_element, int(GHUI_CDECL *compare_func)(void const*, void const*)) { if (count > 1) qsort(base, count, size_of_element, compare_func); }
#endif

// Helpers: Color Blending
GHUI_API GHU32         GHAlphaBlendColors(GHU32 col_a, GHU32 col_b);

// Helpers: Bit manipulation
static inline bool      GHIsPowerOfTwo(int v)           { return v != 0 && (v & (v - 1)) == 0; }
static inline bool      GHIsPowerOfTwo(GHU64 v)         { return v != 0 && (v & (v - 1)) == 0; }
static inline int       GHUpperPowerOfTwo(int v)        { v--; v |= v >> 1; v |= v >> 2; v |= v >> 4; v |= v >> 8; v |= v >> 16; v++; return v; }

// Helpers: String
GHUI_API int           GHStricmp(const char* str1, const char* str2);                      // Case insensitive compare.
GHUI_API int           GHStrnicmp(const char* str1, const char* str2, size_t count);       // Case insensitive compare to a certain count.
GHUI_API void          GHStrncpy(char* dst, const char* src, size_t count);                // Copy to a certain count and always zero terminate (strncpy doesn't).
GHUI_API char*         GHStrdup(const char* str);                                          // Duplicate a string.
GHUI_API char*         GHStrdupcpy(char* dst, size_t* p_dst_size, const char* str);        // Copy in provided buffer, recreate buffer if needed.
GHUI_API const char*   GHStrchrRange(const char* str_begin, const char* str_end, char c);  // Find first occurrence of 'c' in string range.
GHUI_API const char*   GHStreolRange(const char* str, const char* str_end);                // End end-of-line
GHUI_API const char*   GHStristr(const char* haystack, const char* haystack_end, const char* needle, const char* needle_end);  // Find a substring in a string range.
GHUI_API void          GHStrTrimBlanks(char* str);                                         // Remove leading and trailing blanks from a buffer.
GHUI_API const char*   GHStrSkipBlank(const char* str);                                    // Find first non-blank character.
GHUI_API int           GHStrlenW(const GHWchar* str);                                      // Computer string length (GHWchar string)
GHUI_API const GHWchar*GHStrbolW(const GHWchar* buf_mid_line, const GHWchar* buf_begin);   // Find beginning-of-line (GHWchar string)
GH_MSVC_RUNTIME_CHECKS_OFF
static inline char      GHToUpper(char c)               { return (c >= 'a' && c <= 'z') ? c &= ~32 : c; }
static inline bool      GHCharIsBlankA(char c)          { return c == ' ' || c == '\t'; }
static inline bool      GHCharIsBlankW(unsigned int c)  { return c == ' ' || c == '\t' || c == 0x3000; }
GH_MSVC_RUNTIME_CHECKS_RESTORE

// Helpers: Formatting
GHUI_API int           GHFormatString(char* buf, size_t buf_size, const char* fmt, ...) GH_FMTARGS(3);
GHUI_API int           GHFormatStringV(char* buf, size_t buf_size, const char* fmt, va_list args) GH_FMTLIST(3);
GHUI_API void          GHFormatStringToTempBuffer(const char** out_buf, const char** out_buf_end, const char* fmt, ...) GH_FMTARGS(3);
GHUI_API void          GHFormatStringToTempBufferV(const char** out_buf, const char** out_buf_end, const char* fmt, va_list args) GH_FMTLIST(3);
GHUI_API const char*   GHParseFormatFindStart(const char* format);
GHUI_API const char*   GHParseFormatFindEnd(const char* format);
GHUI_API const char*   GHParseFormatTrimDecorations(const char* format, char* buf, size_t buf_size);
GHUI_API void          GHParseFormatSanitizeForPrinting(const char* fmt_in, char* fmt_out, size_t fmt_out_size);
GHUI_API const char*   GHParseFormatSanitizeForScanning(const char* fmt_in, char* fmt_out, size_t fmt_out_size);
GHUI_API int           GHParseFormatPrecision(const char* format, int default_value);

// Helpers: UTF-8 <> wchar conversions
GHUI_API const char*   GHTextCharToUtf8(char out_buf[5], unsigned int c);                                                      // return out_buf
GHUI_API int           GHTextStrToUtf8(char* out_buf, int out_buf_size, const GHWchar* in_text, const GHWchar* in_text_end);   // return output UTF-8 bytes count
GHUI_API int           GHTextCharFromUtf8(unsigned int* out_char, const char* in_text, const char* in_text_end);               // read one character. return input UTF-8 bytes count
GHUI_API int           GHTextStrFromUtf8(GHWchar* out_buf, int out_buf_size, const char* in_text, const char* in_text_end, const char** in_remaining = NULL);   // return input UTF-8 bytes count
GHUI_API int           GHTextCountCharsFromUtf8(const char* in_text, const char* in_text_end);                                 // return number of UTF-8 code-points (NOT bytes count)
GHUI_API int           GHTextCountUtf8BytesFromChar(const char* in_text, const char* in_text_end);                             // return number of bytes to express one char in UTF-8
GHUI_API int           GHTextCountUtf8BytesFromStr(const GHWchar* in_text, const GHWchar* in_text_end);                        // return number of bytes to express string in UTF-8
GHUI_API const char*   GHTextFindPreviousUtf8Codepoint(const char* in_text_start, const char* in_text_curr);                   // return previous UTF-8 code-point.

// Helpers: File System
#ifdef GHUI_DISABLE_FILE_FUNCTIONS
#define GHUI_DISABLE_DEFAULT_FILE_FUNCTIONS
typedef void* GHFileHandle;
static inline GHFileHandle  GHFileOpen(const char*, const char*)                    { return NULL; }
static inline bool          GHFileClose(GHFileHandle)                               { return false; }
static inline GHU64         GHFileGetSize(GHFileHandle)                             { return (GHU64)-1; }
static inline GHU64         GHFileRead(void*, GHU64, GHU64, GHFileHandle)           { return 0; }
static inline GHU64         GHFileWrite(const void*, GHU64, GHU64, GHFileHandle)    { return 0; }
#endif
#ifndef GHUI_DISABLE_DEFAULT_FILE_FUNCTIONS
typedef FILE* GHFileHandle;
GHUI_API GHFileHandle      GHFileOpen(const char* filename, const char* mode);
GHUI_API bool              GHFileClose(GHFileHandle file);
GHUI_API GHU64             GHFileGetSize(GHFileHandle file);
GHUI_API GHU64             GHFileRead(void* data, GHU64 size, GHU64 count, GHFileHandle file);
GHUI_API GHU64             GHFileWrite(const void* data, GHU64 size, GHU64 count, GHFileHandle file);
#else
#define GHUI_DISABLE_TTY_FUNCTIONS // Can't use stdout, fflush if we are not using default file functions
#endif
GHUI_API void*             GHFileLoadToMemory(const char* filename, const char* mode, size_t* out_file_size = NULL, int padding_bytes = 0);

// Helpers: Maths
GH_MSVC_RUNTIME_CHECKS_OFF
// - Wrapper for standard libs functions. (Note that ghui_demo.cpp does _not_ use them to keep the code easy to copy)
#ifndef GHUI_DISABLE_DEFAULT_MATH_FUNCTIONS
#define GHFabs(X)           fabsf(X)
#define GHSqrt(X)           sqrtf(X)
#define GHFmod(X, Y)        fmodf((X), (Y))
#define GHCos(X)            cosf(X)
#define GHSin(X)            sinf(X)
#define GHAcos(X)           acosf(X)
#define GHAtan2(Y, X)       atan2f((Y), (X))
#define GHAtof(STR)         atof(STR)
#define GHCeil(X)           ceilf(X)
static inline float  GHPow(float x, float y)    { return powf(x, y); }          // DragBehaviorT/SliderBehaviorT uses GHPow with either float/double and need the precision
static inline double GHPow(double x, double y)  { return pow(x, y); }
static inline float  GHLog(float x)             { return logf(x); }             // DragBehaviorT/SliderBehaviorT uses GHLog with either float/double and need the precision
static inline double GHLog(double x)            { return log(x); }
static inline int    GHAbs(int x)               { return x < 0 ? -x : x; }
static inline float  GHAbs(float x)             { return fabsf(x); }
static inline double GHAbs(double x)            { return fabs(x); }
static inline float  GHSign(float x)            { return (x < 0.0f) ? -1.0f : (x > 0.0f) ? 1.0f : 0.0f; } // Sign operator - returns -1, 0 or 1 based on sign of argument
static inline double GHSign(double x)           { return (x < 0.0) ? -1.0 : (x > 0.0) ? 1.0 : 0.0; }
#ifdef GHUI_ENABLE_SSE
static inline float  GHRsqrt(float x)           { return _mm_cvtss_f32(_mm_rsqrt_ss(_mm_set_ss(x))); }
#else
static inline float  GHRsqrt(float x)           { return 1.0f / sqrtf(x); }
#endif
static inline double GHRsqrt(double x)          { return 1.0 / sqrt(x); }
#endif
// - GHMin/GHMax/GHClamp/GHLerp/GHSwap are used by widgets which support variety of types: signed/unsigned int/long long float/double
// (Exceptionally using templates here but we could also redefine them for those types)
template<typename T> static inline T GHMin(T lhs, T rhs)                        { return lhs < rhs ? lhs : rhs; }
template<typename T> static inline T GHMax(T lhs, T rhs)                        { return lhs >= rhs ? lhs : rhs; }
template<typename T> static inline T GHClamp(T v, T mn, T mx)                   { return (v < mn) ? mn : (v > mx) ? mx : v; }
template<typename T> static inline T GHLerp(T a, T b, float t)                  { return (T)(a + (b - a) * t); }
template<typename T> static inline void GHSwap(T& a, T& b)                      { T tmp = a; a = b; b = tmp; }
template<typename T> static inline T GHAddClampOverflow(T a, T b, T mn, T mx)   { if (b < 0 && (a < mn - b)) return mn; if (b > 0 && (a > mx - b)) return mx; return a + b; }
template<typename T> static inline T GHSubClampOverflow(T a, T b, T mn, T mx)   { if (b > 0 && (a < mn + b)) return mn; if (b < 0 && (a > mx + b)) return mx; return a - b; }
// - Misc maths helpers
static inline GHVec2 GHMin(const GHVec2& lhs, const GHVec2& rhs)                { return GHVec2(lhs.x < rhs.x ? lhs.x : rhs.x, lhs.y < rhs.y ? lhs.y : rhs.y); }
static inline GHVec2 GHMax(const GHVec2& lhs, const GHVec2& rhs)                { return GHVec2(lhs.x >= rhs.x ? lhs.x : rhs.x, lhs.y >= rhs.y ? lhs.y : rhs.y); }
static inline GHVec2 GHClamp(const GHVec2& v, const GHVec2& mn, GHVec2 mx)      { return GHVec2((v.x < mn.x) ? mn.x : (v.x > mx.x) ? mx.x : v.x, (v.y < mn.y) ? mn.y : (v.y > mx.y) ? mx.y : v.y); }
static inline GHVec2 GHLerp(const GHVec2& a, const GHVec2& b, float t)          { return GHVec2(a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t); }
static inline GHVec2 GHLerp(const GHVec2& a, const GHVec2& b, const GHVec2& t)  { return GHVec2(a.x + (b.x - a.x) * t.x, a.y + (b.y - a.y) * t.y); }
static inline GHVec4 GHLerp(const GHVec4& a, const GHVec4& b, float t)          { return GHVec4(a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t, a.z + (b.z - a.z) * t, a.w + (b.w - a.w) * t); }
static inline float  GHSaturate(float f)                                        { return (f < 0.0f) ? 0.0f : (f > 1.0f) ? 1.0f : f; }
static inline float  GHLengthSqr(const GHVec2& lhs)                             { return (lhs.x * lhs.x) + (lhs.y * lhs.y); }
static inline float  GHLengthSqr(const GHVec4& lhs)                             { return (lhs.x * lhs.x) + (lhs.y * lhs.y) + (lhs.z * lhs.z) + (lhs.w * lhs.w); }
static inline float  GHInvLength(const GHVec2& lhs, float fail_value)           { float d = (lhs.x * lhs.x) + (lhs.y * lhs.y); if (d > 0.0f) return GHRsqrt(d); return fail_value; }
static inline float  GHTrunc(float f)                                           { return (float)(int)(f); }
static inline GHVec2 GHTrunc(const GHVec2& v)                                   { return GHVec2((float)(int)(v.x), (float)(int)(v.y)); }
static inline float  GHFloor(float f)                                           { return (float)((f >= 0 || (float)(int)f == f) ? (int)f : (int)f - 1); } // Decent replacement for floorf()
static inline GHVec2 GHFloor(const GHVec2& v)                                   { return GHVec2(GHFloor(v.x), GHFloor(v.y)); }
static inline int    GHModPositive(int a, int b)                                { return (a + b) % b; }
static inline float  GHDot(const GHVec2& a, const GHVec2& b)                    { return a.x * b.x + a.y * b.y; }
static inline GHVec2 GHRotate(const GHVec2& v, float cos_a, float sin_a)        { return GHVec2(v.x * cos_a - v.y * sin_a, v.x * sin_a + v.y * cos_a); }
static inline float  GHLinearSweep(float current, float target, float speed)    { if (current < target) return GHMin(current + speed, target); if (current > target) return GHMax(current - speed, target); return current; }
static inline GHVec2 GHMul(const GHVec2& lhs, const GHVec2& rhs)                { return GHVec2(lhs.x * rhs.x, lhs.y * rhs.y); }
static inline bool   GHIsFloatAboveGuaranteedIntegerPrecision(float f)          { return f <= -16777216 || f >= 16777216; }
static inline float  GHExponentialMovingAverage(float avg, float sample, int n) { avg -= avg / n; avg += sample / n; return avg; }
GH_MSVC_RUNTIME_CHECKS_RESTORE

// Helpers: Geometry
GHUI_API GHVec2     GHBezierCubicCalc(const GHVec2& p1, const GHVec2& p2, const GHVec2& p3, const GHVec2& p4, float t);
GHUI_API GHVec2     GHBezierCubicClosestPoint(const GHVec2& p1, const GHVec2& p2, const GHVec2& p3, const GHVec2& p4, const GHVec2& p, int num_segments);       // For curves with explicit number of segments
GHUI_API GHVec2     GHBezierCubicClosestPointCasteljau(const GHVec2& p1, const GHVec2& p2, const GHVec2& p3, const GHVec2& p4, const GHVec2& p, float tess_tol);// For auto-tessellated curves you can use tess_tol = style.CurveTessellationTol
GHUI_API GHVec2     GHBezierQuadraticCalc(const GHVec2& p1, const GHVec2& p2, const GHVec2& p3, float t);
GHUI_API GHVec2     GHLineClosestPoint(const GHVec2& a, const GHVec2& b, const GHVec2& p);
GHUI_API bool       GHTriangleContainsPoint(const GHVec2& a, const GHVec2& b, const GHVec2& c, const GHVec2& p);
GHUI_API GHVec2     GHTriangleClosestPoint(const GHVec2& a, const GHVec2& b, const GHVec2& c, const GHVec2& p);
GHUI_API void       GHTriangleBarycentricCoords(const GHVec2& a, const GHVec2& b, const GHVec2& c, const GHVec2& p, float& out_u, float& out_v, float& out_w);
inline float         GHTriangleArea(const GHVec2& a, const GHVec2& b, const GHVec2& c) { return GHFabs((a.x * (b.y - c.y)) + (b.x * (c.y - a.y)) + (c.x * (a.y - b.y))) * 0.5f; }

// Helper: GHVec1 (1D vector)
// (this odd construct is used to facilitate the transition between 1D and 2D, and the maintenance of some branches/patches)
GH_MSVC_RUNTIME_CHECKS_OFF
struct GHVec1
{
    float   x;
    constexpr GHVec1()         : x(0.0f) { }
    constexpr GHVec1(float _x) : x(_x) { }
};

// Helper: GHVec2ih (2D vector, half-size integer, for long-term packed storage)
struct GHVec2ih
{
    short   x, y;
    constexpr GHVec2ih()                           : x(0), y(0) {}
    constexpr GHVec2ih(short _x, short _y)         : x(_x), y(_y) {}
    constexpr explicit GHVec2ih(const GHVec2& rhs) : x((short)rhs.x), y((short)rhs.y) {}
};

// Helper: GHRect (2D axis aligned bounding-box)
// NB: we can't rely on GHVec2 math operators being available here!
struct GHUI_API GHRect
{
    GHVec2      Min;    // Upper-left
    GHVec2      Max;    // Lower-right

    constexpr GHRect()                                        : Min(0.0f, 0.0f), Max(0.0f, 0.0f)  {}
    constexpr GHRect(const GHVec2& min, const GHVec2& max)    : Min(min), Max(max)                {}
    constexpr GHRect(const GHVec4& v)                         : Min(v.x, v.y), Max(v.z, v.w)      {}
    constexpr GHRect(float x1, float y1, float x2, float y2)  : Min(x1, y1), Max(x2, y2)          {}

    GHVec2      GetCenter() const                   { return GHVec2((Min.x + Max.x) * 0.5f, (Min.y + Max.y) * 0.5f); }
    GHVec2      GetSize() const                     { return GHVec2(Max.x - Min.x, Max.y - Min.y); }
    float       GetWidth() const                    { return Max.x - Min.x; }
    float       GetHeight() const                   { return Max.y - Min.y; }
    float       GetArea() const                     { return (Max.x - Min.x) * (Max.y - Min.y); }
    GHVec2      GetTL() const                       { return Min; }                   // Top-left
    GHVec2      GetTR() const                       { return GHVec2(Max.x, Min.y); }  // Top-right
    GHVec2      GetBL() const                       { return GHVec2(Min.x, Max.y); }  // Bottom-left
    GHVec2      GetBR() const                       { return Max; }                   // Bottom-right
    bool        Contains(const GHVec2& p) const     { return p.x     >= Min.x && p.y     >= Min.y && p.x     <  Max.x && p.y     <  Max.y; }
    bool        Contains(const GHRect& r) const     { return r.Min.x >= Min.x && r.Min.y >= Min.y && r.Max.x <= Max.x && r.Max.y <= Max.y; }
    bool        ContainsWithPad(const GHVec2& p, const GHVec2& pad) const { return p.x >= Min.x - pad.x && p.y >= Min.y - pad.y && p.x < Max.x + pad.x && p.y < Max.y + pad.y; }
    bool        Overlaps(const GHRect& r) const     { return r.Min.y <  Max.y && r.Max.y >  Min.y && r.Min.x <  Max.x && r.Max.x >  Min.x; }
    void        Add(const GHVec2& p)                { if (Min.x > p.x)     Min.x = p.x;     if (Min.y > p.y)     Min.y = p.y;     if (Max.x < p.x)     Max.x = p.x;     if (Max.y < p.y)     Max.y = p.y; }
    void        Add(const GHRect& r)                { if (Min.x > r.Min.x) Min.x = r.Min.x; if (Min.y > r.Min.y) Min.y = r.Min.y; if (Max.x < r.Max.x) Max.x = r.Max.x; if (Max.y < r.Max.y) Max.y = r.Max.y; }
    void        Expand(const float amount)          { Min.x -= amount;   Min.y -= amount;   Max.x += amount;   Max.y += amount; }
    void        Expand(const GHVec2& amount)        { Min.x -= amount.x; Min.y -= amount.y; Max.x += amount.x; Max.y += amount.y; }
    void        Translate(const GHVec2& d)          { Min.x += d.x; Min.y += d.y; Max.x += d.x; Max.y += d.y; }
    void        TranslateX(float dx)                { Min.x += dx; Max.x += dx; }
    void        TranslateY(float dy)                { Min.y += dy; Max.y += dy; }
    void        ClipWith(const GHRect& r)           { Min = GHMax(Min, r.Min); Max = GHMin(Max, r.Max); }                   // Simple version, may lead to an inverted rectangle, which is fine for Contains/Overlaps test but not for display.
    void        ClipWithFull(const GHRect& r)       { Min = GHClamp(Min, r.Min, r.Max); Max = GHClamp(Max, r.Min, r.Max); } // Full version, ensure both points are fully clipped.
    void        Floor()                             { Min.x = GH_TRUNC(Min.x); Min.y = GH_TRUNC(Min.y); Max.x = GH_TRUNC(Max.x); Max.y = GH_TRUNC(Max.y); }
    bool        IsInverted() const                  { return Min.x > Max.x || Min.y > Max.y; }
    GHVec4      ToVec4() const                      { return GHVec4(Min.x, Min.y, Max.x, Max.y); }
};

// Helper: GHBitArray
#define         GH_BITARRAY_TESTBIT(_ARRAY, _N)                 ((_ARRAY[(_N) >> 5] & ((GHU32)1 << ((_N) & 31))) != 0) // Macro version of GHBitArrayTestBit(): ensure args have side-effect or are costly!
#define         GH_BITARRAY_CLEARBIT(_ARRAY, _N)                ((_ARRAY[(_N) >> 5] &= ~((GHU32)1 << ((_N) & 31))))    // Macro version of GHBitArrayClearBit(): ensure args have side-effect or are costly!
inline size_t   GHBitArrayGetStorageSizeInBytes(int bitcount)   { return (size_t)((bitcount + 31) >> 5) << 2; }
inline void     GHBitArrayClearAllBits(GHU32* arr, int bitcount){ memset(arr, 0, GHBitArrayGetStorageSizeInBytes(bitcount)); }
inline bool     GHBitArrayTestBit(const GHU32* arr, int n)      { GHU32 mask = (GHU32)1 << (n & 31); return (arr[n >> 5] & mask) != 0; }
inline void     GHBitArrayClearBit(GHU32* arr, int n)           { GHU32 mask = (GHU32)1 << (n & 31); arr[n >> 5] &= ~mask; }
inline void     GHBitArraySetBit(GHU32* arr, int n)             { GHU32 mask = (GHU32)1 << (n & 31); arr[n >> 5] |= mask; }
inline void     GHBitArraySetBitRange(GHU32* arr, int n, int n2) // Works on range [n..n2)
{
    n2--;
    while (n <= n2)
    {
        int a_mod = (n & 31);
        int b_mod = (n2 > (n | 31) ? 31 : (n2 & 31)) + 1;
        GHU32 mask = (GHU32)(((GHU64)1 << b_mod) - 1) & ~(GHU32)(((GHU64)1 << a_mod) - 1);
        arr[n >> 5] |= mask;
        n = (n + 32) & ~31;
    }
}

typedef GHU32* GHBitArrayPtr; // Name for use in structs

// Helper: GHBitArray class (wrapper over GHBitArray functions)
// Store 1-bit per value.
template<int BITCOUNT, int OFFSET = 0>
struct GHBitArray
{
    GHU32           Storage[(BITCOUNT + 31) >> 5];
    GHBitArray()                                { ClearAllBits(); }
    void            ClearAllBits()              { memset(Storage, 0, sizeof(Storage)); }
    void            SetAllBits()                { memset(Storage, 255, sizeof(Storage)); }
    bool            TestBit(int n) const        { n += OFFSET; GH_ASSERT(n >= 0 && n < BITCOUNT); return GH_BITARRAY_TESTBIT(Storage, n); }
    void            SetBit(int n)               { n += OFFSET; GH_ASSERT(n >= 0 && n < BITCOUNT); GHBitArraySetBit(Storage, n); }
    void            ClearBit(int n)             { n += OFFSET; GH_ASSERT(n >= 0 && n < BITCOUNT); GHBitArrayClearBit(Storage, n); }
    void            SetBitRange(int n, int n2)  { n += OFFSET; n2 += OFFSET; GH_ASSERT(n >= 0 && n < BITCOUNT && n2 > n && n2 <= BITCOUNT); GHBitArraySetBitRange(Storage, n, n2); } // Works on range [n..n2)
    bool            operator[](int n) const     { n += OFFSET; GH_ASSERT(n >= 0 && n < BITCOUNT); return GH_BITARRAY_TESTBIT(Storage, n); }
};

// Helper: GHBitVector
// Store 1-bit per value.
struct GHUI_API GHBitVector
{
    GHVector<GHU32> Storage;
    void            Create(int sz)              { Storage.resize((sz + 31) >> 5); memset(Storage.Data, 0, (size_t)Storage.Size * sizeof(Storage.Data[0])); }
    void            Clear()                     { Storage.clear(); }
    bool            TestBit(int n) const        { GH_ASSERT(n < (Storage.Size << 5)); return GH_BITARRAY_TESTBIT(Storage.Data, n); }
    void            SetBit(int n)               { GH_ASSERT(n < (Storage.Size << 5)); GHBitArraySetBit(Storage.Data, n); }
    void            ClearBit(int n)             { GH_ASSERT(n < (Storage.Size << 5)); GHBitArrayClearBit(Storage.Data, n); }
};
GH_MSVC_RUNTIME_CHECKS_RESTORE

// Helper: GHSpan<>
// Pointing to a span of data we don't own.
template<typename T>
struct GHSpan
{
    T*                  Data;
    T*                  DataEnd;

    // Constructors, destructor
    inline GHSpan()                                 { Data = DataEnd = NULL; }
    inline GHSpan(T* data, int size)                { Data = data; DataEnd = data + size; }
    inline GHSpan(T* data, T* data_end)             { Data = data; DataEnd = data_end; }

    inline void         set(T* data, int size)      { Data = data; DataEnd = data + size; }
    inline void         set(T* data, T* data_end)   { Data = data; DataEnd = data_end; }
    inline int          size() const                { return (int)(ptrdiff_t)(DataEnd - Data); }
    inline int          size_in_bytes() const       { return (int)(ptrdiff_t)(DataEnd - Data) * (int)sizeof(T); }
    inline T&           operator[](int i)           { T* p = Data + i; GH_ASSERT(p >= Data && p < DataEnd); return *p; }
    inline const T&     operator[](int i) const     { const T* p = Data + i; GH_ASSERT(p >= Data && p < DataEnd); return *p; }

    inline T*           begin()                     { return Data; }
    inline const T*     begin() const               { return Data; }
    inline T*           end()                       { return DataEnd; }
    inline const T*     end() const                 { return DataEnd; }

    // Utilities
    inline int  index_from_ptr(const T* it) const   { GH_ASSERT(it >= Data && it < DataEnd); const ptrdiff_t off = it - Data; return (int)off; }
};

// Helper: GHSpanAllocator<>
// Facilitate storing multiple chunks into a single large block (the "arena")
// - Usage: call Reserve() N times, allocate GetArenaSizeInBytes() worth, pass it to SetArenaBasePtr(), call GetSpan() N times to retrieve the aligned ranges.
template<int CHUNKS>
struct GHSpanAllocator
{
    char*   BasePtr;
    int     CurrOff;
    int     CurrIdx;
    int     Offsets[CHUNKS];
    int     Sizes[CHUNKS];

    GHSpanAllocator()                               { memset(this, 0, sizeof(*this)); }
    inline void  Reserve(int n, size_t sz, int a=4) { GH_ASSERT(n == CurrIdx && n < CHUNKS); CurrOff = GH_MEMALIGN(CurrOff, a); Offsets[n] = CurrOff; Sizes[n] = (int)sz; CurrIdx++; CurrOff += (int)sz; }
    inline int   GetArenaSizeInBytes()              { return CurrOff; }
    inline void  SetArenaBasePtr(void* base_ptr)    { BasePtr = (char*)base_ptr; }
    inline void* GetSpanPtrBegin(int n)             { GH_ASSERT(n >= 0 && n < CHUNKS && CurrIdx == CHUNKS); return (void*)(BasePtr + Offsets[n]); }
    inline void* GetSpanPtrEnd(int n)               { GH_ASSERT(n >= 0 && n < CHUNKS && CurrIdx == CHUNKS); return (void*)(BasePtr + Offsets[n] + Sizes[n]); }
    template<typename T>
    inline void  GetSpan(int n, GHSpan<T>* span)    { span->set((T*)GetSpanPtrBegin(n), (T*)GetSpanPtrEnd(n)); }
};

// Helper: GHPool<>
// Basic keyed storage for contiguous instances, slow/amortized insertion, O(1) indexable, O(Log N) queries by ID over a dense/hot buffer,
// Honor constructor/destructor. Add/remove invalidate all pointers. Indexes have the same lifetime as the associated object.
typedef int GHPoolIdx;
template<typename T>
struct GHPool
{
    GHVector<T>     Buf;        // Contiguous data
    GHUIStorage    Map;        // ID->Index
    GHPoolIdx       FreeIdx;    // Next free idx to use
    GHPoolIdx       AliveCount; // Number of active/alive items (for display purpose)

    GHPool()    { FreeIdx = AliveCount = 0; }
    ~GHPool()   { Clear(); }
    T*          GetByKey(GHUIID key)               { int idx = Map.GetInt(key, -1); return (idx != -1) ? &Buf[idx] : NULL; }
    T*          GetByIndex(GHPoolIdx n)             { return &Buf[n]; }
    GHPoolIdx   GetIndex(const T* p) const          { GH_ASSERT(p >= Buf.Data && p < Buf.Data + Buf.Size); return (GHPoolIdx)(p - Buf.Data); }
    T*          GetOrAddByKey(GHUIID key)          { int* p_idx = Map.GetIntRef(key, -1); if (*p_idx != -1) return &Buf[*p_idx]; *p_idx = FreeIdx; return Add(); }
    bool        Contains(const T* p) const          { return (p >= Buf.Data && p < Buf.Data + Buf.Size); }
    void        Clear()                             { for (int n = 0; n < Map.Data.Size; n++) { int idx = Map.Data[n].val_i; if (idx != -1) Buf[idx].~T(); } Map.Clear(); Buf.clear(); FreeIdx = AliveCount = 0; }
    T*          Add()                               { int idx = FreeIdx; if (idx == Buf.Size) { Buf.resize(Buf.Size + 1); FreeIdx++; } else { FreeIdx = *(int*)&Buf[idx]; } GH_PLACEMENT_NEW(&Buf[idx]) T(); AliveCount++; return &Buf[idx]; }
    void        Remove(GHUIID key, const T* p)     { Remove(key, GetIndex(p)); }
    void        Remove(GHUIID key, GHPoolIdx idx)  { Buf[idx].~T(); *(int*)&Buf[idx] = FreeIdx; FreeIdx = idx; Map.SetInt(key, -1); AliveCount--; }
    void        Reserve(int capacity)               { Buf.reserve(capacity); Map.Data.reserve(capacity); }

    // To iterate a GHPool: for (int n = 0; n < pool.GetMapSize(); n++) if (T* t = pool.TryGetMapData(n)) { ... }
    // Can be avoided if you know .Remove() has never been called on the pool, or AliveCount == GetMapSize()
    int         GetAliveCount() const               { return AliveCount; }      // Number of active/alive items in the pool (for display purpose)
    int         GetBufSize() const                  { return Buf.Size; }
    int         GetMapSize() const                  { return Map.Data.Size; }   // It is the map we need iterate to find valid items, since we don't have "alive" storage anywhere
    T*          TryGetMapData(GHPoolIdx n)          { int idx = Map.Data[n].val_i; if (idx == -1) return NULL; return GetByIndex(idx); }
#ifndef GHUI_DISABLE_OBSOLETE_FUNCTIONS
    int         GetSize()                           { return GetMapSize(); } // For GHPlot: should use GetMapSize() from (GHUI_VERSION_NUM >= 18304)
#endif
};

// Helper: GHChunkStream<>
// Build and iterate a contiguous stream of variable-sized structures.
// This is used by Settings to store persistent data while reducing allocation count.
// We store the chunk size first, and align the final size on 4 bytes boundaries.
// The tedious/zealous amount of casting is to avoid -Wcast-align warnings.
template<typename T>
struct GHChunkStream
{
    GHVector<char>  Buf;

    void    clear()                     { Buf.clear(); }
    bool    empty() const               { return Buf.Size == 0; }
    int     size() const                { return Buf.Size; }
    T*      alloc_chunk(size_t sz)      { size_t HDR_SZ = 4; sz = GH_MEMALIGN(HDR_SZ + sz, 4u); int off = Buf.Size; Buf.resize(off + (int)sz); ((int*)(void*)(Buf.Data + off))[0] = (int)sz; return (T*)(void*)(Buf.Data + off + (int)HDR_SZ); }
    T*      begin()                     { size_t HDR_SZ = 4; if (!Buf.Data) return NULL; return (T*)(void*)(Buf.Data + HDR_SZ); }
    T*      next_chunk(T* p)            { size_t HDR_SZ = 4; GH_ASSERT(p >= begin() && p < end()); p = (T*)(void*)((char*)(void*)p + chunk_size(p)); if (p == (T*)(void*)((char*)end() + HDR_SZ)) return (T*)0; GH_ASSERT(p < end()); return p; }
    int     chunk_size(const T* p)      { return ((const int*)p)[-1]; }
    T*      end()                       { return (T*)(void*)(Buf.Data + Buf.Size); }
    int     offset_from_ptr(const T* p) { GH_ASSERT(p >= begin() && p < end()); const ptrdiff_t off = (const char*)p - Buf.Data; return (int)off; }
    T*      ptr_from_offset(int off)    { GH_ASSERT(off >= 4 && off < Buf.Size); return (T*)(void*)(Buf.Data + off); }
    void    swap(GHChunkStream<T>& rhs) { rhs.Buf.swap(Buf); }
};

// Helper: GHUITextIndex<>
// Maintain a line index for a text buffer. This is a strong candidate to be moved into the public API.
struct GHUITextIndex
{
    GHVector<int>   LineOffsets;
    int             EndOffset = 0;                          // Because we don't own text buffer we need to maintain EndOffset (may bake in LineOffsets?)

    void            clear()                                 { LineOffsets.clear(); EndOffset = 0; }
    int             size()                                  { return LineOffsets.Size; }
    const char*     get_line_begin(const char* base, int n) { return base + LineOffsets[n]; }
    const char*     get_line_end(const char* base, int n)   { return base + (n + 1 < LineOffsets.Size ? (LineOffsets[n + 1] - 1) : EndOffset); }
    void            append(const char* base, int old_size, int new_size);
};

//-----------------------------------------------------------------------------
// [SECTION] GHDrawList support
//-----------------------------------------------------------------------------

// GHDrawList: Helper function to calculate a circle's segment count given its radius and a "maximum error" value.
// Estimation of number of circle segment based on error is derived using method described in https://stackoverflow.com/a/2244088/15194693
// Number of segments (N) is calculated using equation:
//   N = ceil ( pi / acos(1 - error / r) )     where r > 0, error <= r
// Our equation is significantly simpler that one in the post thanks for choosing segment that is
// perpendicular to X axis. Follow steps in the article from this starting condition and you will
// will get this result.
//
// Rendering circles with an odd number of segments, while mathematically correct will produce
// asymmetrical results on the raster grid. Therefore we're rounding N to next even number (7->8, 8->8, 9->10 etc.)
#define GH_ROUNDUP_TO_EVEN(_V)                                  ((((_V) + 1) / 2) * 2)
#define GH_DRAWLIST_CIRCLE_AUTO_SEGMENT_MIN                     4
#define GH_DRAWLIST_CIRCLE_AUTO_SEGMENT_MAX                     512
#define GH_DRAWLIST_CIRCLE_AUTO_SEGMENT_CALC(_RAD,_MAXERROR)    GHClamp(GH_ROUNDUP_TO_EVEN((int)GHCeil(GH_PI / GHAcos(1 - GHMin((_MAXERROR), (_RAD)) / (_RAD)))), GH_DRAWLIST_CIRCLE_AUTO_SEGMENT_MIN, GH_DRAWLIST_CIRCLE_AUTO_SEGMENT_MAX)

// Raw equation from GH_DRAWLIST_CIRCLE_AUTO_SEGMENT_CALC rewritten for 'r' and 'error'.
#define GH_DRAWLIST_CIRCLE_AUTO_SEGMENT_CALC_R(_N,_MAXERROR)    ((_MAXERROR) / (1 - GHCos(GH_PI / GHMax((float)(_N), GH_PI))))
#define GH_DRAWLIST_CIRCLE_AUTO_SEGMENT_CALC_ERROR(_N,_RAD)     ((1 - GHCos(GH_PI / GHMax((float)(_N), GH_PI))) / (_RAD))

// GHDrawList: Lookup table size for adaptive arc drawing, cover full circle.
#ifndef GH_DRAWLIST_ARCFAST_TABLE_SIZE
#define GH_DRAWLIST_ARCFAST_TABLE_SIZE                          48 // Number of samples in lookup table.
#endif
#define GH_DRAWLIST_ARCFAST_SAMPLE_MAX                          GH_DRAWLIST_ARCFAST_TABLE_SIZE // Sample index _PathArcToFastEx() for 360 angle.

// Data shared between all GHDrawList instances
// You may want to create your own instance of this if you want to use GHDrawList completely without GHUI. In that case, watch out for future changes to this structure.
struct GHUI_API GHDrawListSharedData
{
    GHVec2          TexUvWhitePixel;            // UV of white pixel in the atlas
    GHFont*         Font;                       // Current/default font (optional, for simplified AddText overload)
    float           FontSize;                   // Current/default font size (optional, for simplified AddText overload)
    float           CurveTessellationTol;       // Tessellation tolerance when using PathBezierCurveTo()
    float           CircleSegmentMaxError;      // Number of circle segments to use per pixel of radius for AddCircle() etc
    GHVec4          ClipRectFullscreen;         // Value for PushClipRectFullscreen()
    GHDrawListFlags InitialFlags;               // Initial flags at the beginning of the frame (it is possible to alter flags on a per-drawlist basis afterwards)

    // [Internal] Temp write buffer
    GHVector<GHVec2> TempBuffer;

    // [Internal] Lookup tables
    GHVec2          ArcFastVtx[GH_DRAWLIST_ARCFAST_TABLE_SIZE]; // Sample points on the quarter of the circle.
    float           ArcFastRadiusCutoff;                        // Cutoff radius after which arc drawing will fallback to slower PathArcTo()
    GHU8            CircleSegmentCounts[64];    // Precomputed segment count for given radius before we calculate it dynamically (to avoid calculation overhead)
    const GHVec4*   TexUvLines;                 // UV of anti-aliased lines in the atlas

    GHDrawListSharedData();
    void SetCircleTessellationMaxError(float max_error);
};

struct GHDrawDataBuilder
{
    GHVector<GHDrawList*>*  Layers[2];      // Pointers to global layers for: regular, tooltip. LayersP[0] is owned by DrawData.
    GHVector<GHDrawList*>   LayerData1;

    GHDrawDataBuilder()                     { memset(this, 0, sizeof(*this)); }
};

//-----------------------------------------------------------------------------
// [SECTION] Widgets support: flags, enums, data structures
//-----------------------------------------------------------------------------

// Flags used by upcoming items
// - input: PushItemFlag() manipulates g.CurrentItemFlags, ItemAdd() calls may add extra flags.
// - output: stored in g.LastItemData.InFlags
// Current form shared by all forms.
// This is going to be exposed in ghui.h when stabilized enough.
enum GHUIItemFlags_
{
    // Controlled by user
    GHUIItemFlags_None                     = 0,
    GHUIItemFlags_NoTabStop                = 1 << 0,  // false     // Disable keyboard tabbing. This is a "lighter" version of GHUIItemFlags_NoNav.
    GHUIItemFlags_ButtonRepeat             = 1 << 1,  // false     // Button() will return true multiple times based on io.KeyRepeatDelay and io.KeyRepeatRate settings.
    GHUIItemFlags_Disabled                 = 1 << 2,  // false     // Disable interactions but doesn't affect visuals. See BeginDisabled()/EndDisabled(). See github.com/ocornut/ghui/issues/211
    GHUIItemFlags_NoNav                    = 1 << 3,  // false     // Disable any form of focusing (keyboard/gamepad directional navigation and SetKeyboardFocusHere() calls)
    GHUIItemFlags_NoNavDefaultFocus        = 1 << 4,  // false     // Disable item being a candidate for default focus (e.g. used by title bar items)
    GHUIItemFlags_SelectableDontClosePopup = 1 << 5,  // false     // Disable MenuItem/Selectable() automatically closing their popup form
    GHUIItemFlags_MixedValue               = 1 << 6,  // false     // [BETA] Represent a mixed/indeterminate value, generally multi-selection where values differ. Currently only supported by Checkbox() (later should support all sorts of widgets)
    GHUIItemFlags_ReadOnly                 = 1 << 7,  // false     // [ALPHA] Allow hovering interactions but underlying value is not changed.
    GHUIItemFlags_NoFormHoverableCheck   = 1 << 8,  // false     // Disable hoverable check in ItemHoverable()
    GHUIItemFlags_AllowOverlap             = 1 << 9,  // false     // Allow being overlapped by another widget. Not-hovered to Hovered transition deferred by a frame.

    // Controlled by widget code
    GHUIItemFlags_Inputable                = 1 << 10, // false     // [WIP] Auto-activate input mode when tab focused. Currently only used and supported by a few items before it becomes a generic feature.
    GHUIItemFlags_HasSelectionUserData     = 1 << 11, // false     // Set by SetNextItemSelectionUserData()
};

// Status flags for an already submitted item
// - output: stored in g.LastItemData.StatusFlags
enum GHUIItemStatusFlags_
{
    GHUIItemStatusFlags_None               = 0,
    GHUIItemStatusFlags_HoveredRect        = 1 << 0,   // Mouse position is within item rectangle (does NOT mean that the form is in correct z-order and can be hovered!, this is only one part of the most-common IsItemHovered test)
    GHUIItemStatusFlags_HasDisplayRect     = 1 << 1,   // g.LastItemData.DisplayRect is valid
    GHUIItemStatusFlags_Edited             = 1 << 2,   // Value exposed by item was edited in the current frame (should match the bool return value of most widgets)
    GHUIItemStatusFlags_ToggledSelection   = 1 << 3,   // Set when Selectable(), TreeNode() reports toggling a selection. We can't report "Selected", only state changes, in order to easily handle clipping with less issues.
    GHUIItemStatusFlags_ToggledOpen        = 1 << 4,   // Set when TreeNode() reports toggling their open state.
    GHUIItemStatusFlags_HasDeactivated     = 1 << 5,   // Set if the widget/group is able to provide data for the GHUIItemStatusFlags_Deactivated flag.
    GHUIItemStatusFlags_Deactivated        = 1 << 6,   // Only valid if GHUIItemStatusFlags_HasDeactivated is set.
    GHUIItemStatusFlags_HoveredForm      = 1 << 7,   // Override the HoveredForm test to allow cross-form hover testing.
    GHUIItemStatusFlags_FocusedByTabbing   = 1 << 8,   // Set when the Focusable item just got focused by Tabbing (FIXME: to be removed soon)
    GHUIItemStatusFlags_Visible            = 1 << 9,   // [WIP] Set when item is overlapping the current clipping rectangle (Used internally. Please don't use yet: API/system will change as we refactor Itemadd()).
    GHUIItemStatusFlags_HasClipRect        = 1 << 10,  // g.LastItemData.ClipRect is valid

    // Additional status + semantic for GHUITestEngine
#ifdef GHUI_ENABLE_TEST_ENGINE
    GHUIItemStatusFlags_Openable           = 1 << 20,  // Item is an openable (e.g. TreeNode)
    GHUIItemStatusFlags_Opened             = 1 << 21,  // Opened status
    GHUIItemStatusFlags_Checkable          = 1 << 22,  // Item is a checkable (e.g. CheckBox, MenuItem)
    GHUIItemStatusFlags_Checked            = 1 << 23,  // Checked status
    GHUIItemStatusFlags_Inputable          = 1 << 24,  // Item is a text-inputable (e.g. InputText, SliderXXX, DragXXX)
#endif
};

// Extend GHUIHoveredFlags_
enum GHUIHoveredFlagsPrivate_
{
    GHUIHoveredFlags_DelayMask_                    = GHUIHoveredFlags_DelayNone | GHUIHoveredFlags_DelayShort | GHUIHoveredFlags_DelayNormal | GHUIHoveredFlags_NoSharedDelay,
    GHUIHoveredFlags_AllowedMaskForIsFormHovered = GHUIHoveredFlags_ChildForms | GHUIHoveredFlags_RootForm | GHUIHoveredFlags_AnyForm | GHUIHoveredFlags_NoPopupHierarchy | GHUIHoveredFlags_AllowWhenBlockedByPopup | GHUIHoveredFlags_AllowWhenBlockedByActiveItem | GHUIHoveredFlags_ForTooltip | GHUIHoveredFlags_Stationary,
    GHUIHoveredFlags_AllowedMaskForIsItemHovered   = GHUIHoveredFlags_AllowWhenBlockedByPopup | GHUIHoveredFlags_AllowWhenBlockedByActiveItem | GHUIHoveredFlags_AllowWhenOverlapped | GHUIHoveredFlags_AllowWhenDisabled | GHUIHoveredFlags_NoNavOverride | GHUIHoveredFlags_ForTooltip | GHUIHoveredFlags_Stationary | GHUIHoveredFlags_DelayMask_,
};

// Extend GHUIInputTextFlags_
enum GHUIInputTextFlagsPrivate_
{
    // [Internal]
    GHUIInputTextFlags_Multiline           = 1 << 26,  // For internal use by InputTextMultiline()
    GHUIInputTextFlags_NoMarkEdited        = 1 << 27,  // For internal use by functions using InputText() before reformatting data
    GHUIInputTextFlags_MergedItem          = 1 << 28,  // For internal use by TempInputText(), will skip calling ItemAdd(). Require bounding-box to strictly match.
};

// Extend GHUIButtonFlags_
enum GHUIButtonFlagsPrivate_
{
    GHUIButtonFlags_PressedOnClick         = 1 << 4,   // return true on click (mouse down event)
    GHUIButtonFlags_PressedOnClickRelease  = 1 << 5,   // [Default] return true on click + release on same item <-- this is what the majority of Button are using
    GHUIButtonFlags_PressedOnClickReleaseAnywhere = 1 << 6, // return true on click + release even if the release event is not done while hovering the item
    GHUIButtonFlags_PressedOnRelease       = 1 << 7,   // return true on release (default requires click+release)
    GHUIButtonFlags_PressedOnDoubleClick   = 1 << 8,   // return true on double-click (default requires click+release)
    GHUIButtonFlags_PressedOnDragDropHold  = 1 << 9,   // return true when held into while we are drag and dropping another item (used by e.g. tree nodes, collapsing headers)
    GHUIButtonFlags_Repeat                 = 1 << 10,  // hold to repeat
    GHUIButtonFlags_FlattenChildren        = 1 << 11,  // allow interactions even if a child form is overlapping
    GHUIButtonFlags_AllowOverlap           = 1 << 12,  // require previous frame HoveredId to either match id or be null before being usable.
    GHUIButtonFlags_DontClosePopups        = 1 << 13,  // disable automatically closing parent popup on press // [UNUSED]
    //GHUIButtonFlags_Disabled             = 1 << 14,  // disable interactions -> use BeginDisabled() or GHUIItemFlags_Disabled
    GHUIButtonFlags_AlignTextBaseLine      = 1 << 15,  // vertically align button to match text baseline - ButtonEx() only // FIXME: Should be removed and handled by SmallButton(), not possible currently because of DC.CursorPosPrevLine
    GHUIButtonFlags_NoKeyModifiers         = 1 << 16,  // disable mouse interaction if a key modifier is held
    GHUIButtonFlags_NoHoldingActiveId      = 1 << 17,  // don't set ActiveId while holding the mouse (GHUIButtonFlags_PressedOnClick only)
    GHUIButtonFlags_NoNavFocus             = 1 << 18,  // don't override navigation focus when activated (FIXME: this is essentially used everytime an item uses GHUIItemFlags_NoNav, but because legacy specs don't requires LastItemData to be set ButtonBehavior(), we can't poll g.LastItemData.InFlags)
    GHUIButtonFlags_NoHoveredOnFocus       = 1 << 19,  // don't report as hovered when nav focus is on this item
    GHUIButtonFlags_NoSetKeyOwner          = 1 << 20,  // don't set key/input owner on the initial click (note: mouse buttons are keys! often, the key in question will be GHUIKey_MouseLeft!)
    GHUIButtonFlags_NoTestKeyOwner         = 1 << 21,  // don't test key/input owner when polling the key (note: mouse buttons are keys! often, the key in question will be GHUIKey_MouseLeft!)
    GHUIButtonFlags_EnableLongPress        = 1 << 22,
    GHUIButtonFlags_PressedOnMask_         = GHUIButtonFlags_PressedOnClick | GHUIButtonFlags_PressedOnClickRelease | GHUIButtonFlags_PressedOnClickReleaseAnywhere | GHUIButtonFlags_PressedOnRelease | GHUIButtonFlags_PressedOnDoubleClick | GHUIButtonFlags_PressedOnDragDropHold,
    GHUIButtonFlags_PressedOnDefault_      = GHUIButtonFlags_PressedOnClickRelease,
};

// Extend GHUIComboFlags_
enum GHUIComboFlagsPrivate_
{
    GHUIComboFlags_CustomPreview           = 1 << 20,  // enable BeginComboPreview()
};

// Extend GHUISliderFlags_
enum GHUISliderFlagsPrivate_
{
    GHUISliderFlags_Vertical               = 1 << 20,  // Should this slider be orientated vertically?
    GHUISliderFlags_ReadOnly               = 1 << 21,  // Consider using g.NextItemData.ItemFlags |= GHUIItemFlags_ReadOnly instead.
};

// Extend GHUISelectableFlags_
enum GHUISelectableFlagsPrivate_
{
    // NB: need to be in sync with last value of GHUISelectableFlags_
    GHUISelectableFlags_NoHoldingActiveID      = 1 << 20,
    GHUISelectableFlags_SelectOnNav            = 1 << 21,  // (WIP) Auto-select when moved into. This is not exposed in public API as to handle multi-select and modifiers we will need user to explicitly control focus scope. May be replaced with a BeginSelection() API.
    GHUISelectableFlags_SelectOnClick          = 1 << 22,  // Override button behavior to react on Click (default is Click+Release)
    GHUISelectableFlags_SelectOnRelease        = 1 << 23,  // Override button behavior to react on Release (default is Click+Release)
    GHUISelectableFlags_SpanAvailWidth         = 1 << 24,  // Span all avail width even if we declared less for layout purpose. FIXME: We may be able to remove this (added in 6251d379, 2bcafc86 for menus)
    GHUISelectableFlags_SetNavIdOnHover        = 1 << 25,  // Set Nav/Focus ID on mouse hover (used by MenuItem)
    GHUISelectableFlags_NoPadWithHalfSpacing   = 1 << 26,  // Disable padding each side with ItemSpacing * 0.5f
    GHUISelectableFlags_NoSetKeyOwner          = 1 << 27,  // Don't set key/input owner on the initial click (note: mouse buttons are keys! often, the key in question will be GHUIKey_MouseLeft!)
};

// Extend GHUITreeNodeFlags_
enum GHUITreeNodeFlagsPrivate_
{
    GHUITreeNodeFlags_ClipLabelForTrailingButton = 1 << 20,
    GHUITreeNodeFlags_UpsideDownArrow            = 1 << 21,// (FIXME-WIP) Turn Down arrow into an Up arrow, but reversed trees (#6517)
};

enum GHUISeparatorFlags_
{
    GHUISeparatorFlags_None                    = 0,
    GHUISeparatorFlags_Horizontal              = 1 << 0,   // Axis default to current layout type, so generally Horizontal unless e.g. in a menu bar
    GHUISeparatorFlags_Vertical                = 1 << 1,
    GHUISeparatorFlags_SpanAllColumns          = 1 << 2,   // Make separator cover all columns of a legacy Columns() set.
};

// Flags for FocusForm(). This is not called GHUIFocusFlags to avoid confusion with public-facing GHUIFocusedFlags.
// FIXME: Once we finishing replacing more uses of GetTopMostPopupModal()+IsFormWithinBeginStackOf()
// and FindBlockingModal() with this, we may want to change the flag to be opt-out instead of opt-in.
enum GHUIFocusRequestFlags_
{
    GHUIFocusRequestFlags_None                 = 0,
    GHUIFocusRequestFlags_RestoreFocusedChild  = 1 << 0,   // Find last focused child (if any) and focus it instead.
    GHUIFocusRequestFlags_UnlessBelowModal     = 1 << 1,   // Do not set focus if the form is below a modal.
};

enum GHUITextFlags_
{
    GHUITextFlags_None                         = 0,
    GHUITextFlags_NoWidthForLargeClippedText   = 1 << 0,
};

enum GHUITooltipFlags_
{
    GHUITooltipFlags_None                      = 0,
    GHUITooltipFlags_OverridePrevious          = 1 << 1,   // Clear/ignore previously submitted tooltip (defaults to append)
};

// FIXME: this is in development, not exposed/functional as a generic feature yet.
// Horizontal/Vertical enums are fixed to 0/1 so they may be used to index GHVec2
enum GHUILayoutType_
{
    GHUILayoutType_Horizontal = 0,
    GHUILayoutType_Vertical = 1
};

enum GHUILogType
{
    GHUILogType_None = 0,
    GHUILogType_TTY,
    GHUILogType_File,
    GHUILogType_Buffer,
    GHUILogType_Clipboard,
};

// X/Y enums are fixed to 0/1 so they may be used to index GHVec2
enum GHUIAxis
{
    GHUIAxis_None = -1,
    GHUIAxis_X = 0,
    GHUIAxis_Y = 1
};

enum GHUIPlotType
{
    GHUIPlotType_Lines,
    GHUIPlotType_Histogram,
};

enum GHUIPopupPositionPolicy
{
    GHUIPopupPositionPolicy_Default,
    GHUIPopupPositionPolicy_ComboBox,
    GHUIPopupPositionPolicy_Tooltip,
};

struct GHUIDataVarInfo
{
    GHUIDataType   Type;
    GHU32           Count;      // 1+
    GHU32           Offset;     // Offset in parent structure
    void* GetVarPtr(void* parent) const { return (void*)((unsigned char*)parent + Offset); }
};

struct GHUIDataTypeTempStorage
{
    GHU8        Data[8];        // Can fit any data up to GHUIDataType_COUNT
};

// Type information associated to one GHUIDataType. Retrieve with DataTypeGetInfo().
struct GHUIDataTypeInfo
{
    size_t      Size;           // Size in bytes
    const char* Name;           // Short descriptive name for the type, for debugging
    const char* PrintFmt;       // Default printf format for the type
    const char* ScanFmt;        // Default scanf format for the type
};

// Extend GHUIDataType_
enum GHUIDataTypePrivate_
{
    GHUIDataType_String = GHUIDataType_COUNT + 1,
    GHUIDataType_Pointer,
    GHUIDataType_ID,
};

// Stacked color modifier, backup of modified data so we can restore it
struct GHUIColorMod
{
    GHUICol        Col;
    GHVec4          BackupValue;
};

// Stacked style modifier, backup of modified data so we can restore it. Data type inferred from the variable.
struct GHUIStyleMod
{
    GHUIStyleVar   VarIdx;
    union           { int BackupInt[2]; float BackupFloat[2]; };
    GHUIStyleMod(GHUIStyleVar idx, int v)     { VarIdx = idx; BackupInt[0] = v; }
    GHUIStyleMod(GHUIStyleVar idx, float v)   { VarIdx = idx; BackupFloat[0] = v; }
    GHUIStyleMod(GHUIStyleVar idx, GHVec2 v)  { VarIdx = idx; BackupFloat[0] = v.x; BackupFloat[1] = v.y; }
};

// Storage data for BeginComboPreview()/EndComboPreview()
struct GHUI_API GHUIComboPreviewData
{
    GHRect          PreviewRect;
    GHVec2          BackupCursorPos;
    GHVec2          BackupCursorMaxPos;
    GHVec2          BackupCursorPosPrevLine;
    float           BackupPrevLineTextBaseOffset;
    GHUILayoutType BackupLayout;

    GHUIComboPreviewData() { memset(this, 0, sizeof(*this)); }
};

// Stacked storage data for BeginGroup()/EndGroup()
struct GHUI_API GHUIGroupData
{
    GHUIID     FormID;
    GHVec2      BackupCursorPos;
    GHVec2      BackupCursorMaxPos;
    GHVec2      BackupCursorPosPrevLine;
    GHVec1      BackupIndent;
    GHVec1      BackupGroupOffset;
    GHVec2      BackupCurrLineSize;
    float       BackupCurrLineTextBaseOffset;
    GHUIID     BackupActiveIdIsAlive;
    bool        BackupActiveIdPreviousFrameIsAlive;
    bool        BackupHoveredIdIsAlive;
    bool        BackupIsSameLine;
    bool        EmitItem;
};

// Simple column measurement, currently used for MenuItem() only.. This is very short-sighted/throw-away code and NOT a generic helper.
struct GHUI_API GHUIMenuColumns
{
    GHU32       TotalWidth;
    GHU32       NextTotalWidth;
    GHU16       Spacing;
    GHU16       OffsetIcon;         // Always zero for now
    GHU16       OffsetLabel;        // Offsets are locked in Update()
    GHU16       OffsetShortcut;
    GHU16       OffsetMark;
    GHU16       Widths[4];          // Width of:   Icon, Label, Shortcut, Mark  (accumulators for current frame)

    GHUIMenuColumns() { memset(this, 0, sizeof(*this)); }
    void        Update(float spacing, bool form_reappearing);
    float       DeclColumns(float w_icon, float w_label, float w_shortcut, float w_mark);
    void        CalcNextTotalWidth(bool update_offsets);
};

// Internal temporary state for deactivating InputText() instances.
struct GHUI_API GHUIInputTextDeactivatedState
{
    GHUIID            ID;              // widget id owning the text state (which just got deactivated)
    GHVector<char>     TextA;           // text buffer

    GHUIInputTextDeactivatedState()    { memset(this, 0, sizeof(*this)); }
    void    ClearFreeMemory()           { ID = 0; TextA.clear(); }
};
// Internal state of the currently focused/edited text input box
// For a given item ID, access with GHUI::GetInputTextState()
struct GHUI_API GHUIInputTextState
{
    GHUIContext*           Ctx;                    // parent UI context (needs to be set explicitly by parent).
    GHUIID                 ID;                     // widget id owning the text state
    int                     CurLenW, CurLenA;       // we need to maintain our buffer length in both UTF-8 and wchar format. UTF-8 length is valid even if TextA is not.
    GHVector<GHWchar>       TextW;                  // edit buffer, we need to persist but can't guarantee the persistence of the user-provided buffer. so we copy into own buffer.
    GHVector<char>          TextA;                  // temporary UTF8 buffer for callbacks and other operations. this is not updated in every code-path! size=capacity.
    GHVector<char>          InitialTextA;           // backup of end-user buffer at the time of focus (in UTF-8, unaltered)
    bool                    TextAIsValid;           // temporary UTF8 buffer is not initially valid before we make the widget active (until then we pull the data from user argument)
    int                     BufCapacityA;           // end-user buffer capacity
    float                   ScrollX;                // horizontal scrolling/offset
    GHStb::STB_TexteditState Stb;                   // state for stb_textedit.h
    float                   CursorAnim;             // timer for cursor blink, reset on every user action so the cursor reappears immediately
    bool                    CursorFollow;           // set when we want scrolling to follow the current cursor position (not always!)
    bool                    SelectedAllMouseLock;   // after a double-click to select all, we ignore further mouse drags to update selection
    bool                    Edited;                 // edited this frame
    GHUIInputTextFlags     Flags;                  // copy of InputText() flags. may be used to check if e.g. GHUIInputTextFlags_Password is set.

    GHUIInputTextState()                   { memset(this, 0, sizeof(*this)); }
    void        ClearText()                 { CurLenW = CurLenA = 0; TextW[0] = 0; TextA[0] = 0; CursorClamp(); }
    void        ClearFreeMemory()           { TextW.clear(); TextA.clear(); InitialTextA.clear(); }
    int         GetUndoAvailCount() const   { return Stb.undostate.undo_point; }
    int         GetRedoAvailCount() const   { return GHSTB_TEXTEDIT_UNDOSTATECOUNT - Stb.undostate.redo_point; }
    void        OnKeyPressed(int key);      // Cannot be inline because we call in code in stb_textedit.h implementation

    // Cursor & Selection
    void        CursorAnimReset()           { CursorAnim = -0.30f; }                                   // After a user-input the cursor stays on for a while without blinking
    void        CursorClamp()               { Stb.cursor = GHMin(Stb.cursor, CurLenW); Stb.select_start = GHMin(Stb.select_start, CurLenW); Stb.select_end = GHMin(Stb.select_end, CurLenW); }
    bool        HasSelection() const        { return Stb.select_start != Stb.select_end; }
    void        ClearSelection()            { Stb.select_start = Stb.select_end = Stb.cursor; }
    int         GetCursorPos() const        { return Stb.cursor; }
    int         GetSelectionStart() const   { return Stb.select_start; }
    int         GetSelectionEnd() const     { return Stb.select_end; }
    void        SelectAll()                 { Stb.select_start = 0; Stb.cursor = Stb.select_end = CurLenW; Stb.has_preferred_x = 0; }
};

// Storage for current popup stack
struct GHUIPopupData
{
    GHUIID             PopupId;        // Set on OpenPopup()
    GHUIForm*        Form;         // Resolved on BeginPopup() - may stay unresolved if user never calls OpenPopup()
    GHUIForm*        BackupNavForm;// Set on OpenPopup(), a NavForm that will be restored on popup close
    int                 ParentNavLayer; // Resolved on BeginPopup(). Actually a GHUINavLayer type (declared down below), initialized to -1 which is not part of an enum, but serves well-enough as "not any of layers" value
    int                 OpenFrameCount; // Set on OpenPopup()
    GHUIID             OpenParentId;   // Set on OpenPopup(), we need this to differentiate multiple menu sets from each others (e.g. inside menu bar vs loose menu items)
    GHVec2              OpenPopupPos;   // Set on OpenPopup(), preferred popup position (typically == OpenMousePos when using mouse)
    GHVec2              OpenMousePos;   // Set on OpenPopup(), copy of mouse position at the time of opening popup

    GHUIPopupData()    { memset(this, 0, sizeof(*this)); ParentNavLayer = OpenFrameCount = -1; }
};

enum GHUINextFormDataFlags_
{
    GHUINextFormDataFlags_None               = 0,
    GHUINextFormDataFlags_HasPos             = 1 << 0,
    GHUINextFormDataFlags_HasSize            = 1 << 1,
    GHUINextFormDataFlags_HasContentSize     = 1 << 2,
    GHUINextFormDataFlags_HasCollapsed       = 1 << 3,
    GHUINextFormDataFlags_HasSizeConstraint  = 1 << 4,
    GHUINextFormDataFlags_HasFocus           = 1 << 5,
    GHUINextFormDataFlags_HasBgAlpha         = 1 << 6,
    GHUINextFormDataFlags_HasScroll          = 1 << 7,
    GHUINextFormDataFlags_HasChildFlags      = 1 << 8,
};

// Storage for SetNexForm** functions
struct GHUINextFormData
{
    GHUINextFormDataFlags    Flags;
    GHUICond                   PosCond;
    GHUICond                   SizeCond;
    GHUICond                   CollapsedCond;
    GHVec2                      PosVal;
    GHVec2                      PosPivotVal;
    GHVec2                      SizeVal;
    GHVec2                      ContentSizeVal;
    GHVec2                      ScrollVal;
    GHUIChildFlags             ChildFlags;
    bool                        CollapsedVal;
    GHRect                      SizeConstraintRect;
    GHUISizeCallback           SizeCallback;
    void*                       SizeCallbackUserData;
    float                       BgAlphaVal;             // Override background alpha
    GHVec2                      MenuBarOffsetMinVal;    // (Always on) This is not exposed publicly, so we don't clear it and it doesn't have a corresponding flag (could we? for consistency?)

    GHUINextFormData()       { memset(this, 0, sizeof(*this)); }
    inline void ClearFlags()    { Flags = GHUINextFormDataFlags_None; }
};

// Multi-Selection item index or identifier when using SetNextItemSelectionUserData()/BeginMultiSelect()
// (Most users are likely to use this store an item INDEX but this may be used to store a POINTER as well.)
typedef GHS64 GHUISelectionUserData;

enum GHUINextItemDataFlags_
{
    GHUINextItemDataFlags_None     = 0,
    GHUINextItemDataFlags_HasWidth = 1 << 0,
    GHUINextItemDataFlags_HasOpen  = 1 << 1,
};

struct GHUINextItemData
{
    GHUINextItemDataFlags      Flags;
    GHUIItemFlags              ItemFlags;          // Currently only tested/used for GHUIItemFlags_AllowOverlap.
    // Non-flags members are NOT cleared by ItemAdd() meaning they are still valid during NavProcessItem()
    float                       Width;              // Set by SetNextItemWidth()
    GHUISelectionUserData      SelectionUserData;  // Set by SetNextItemSelectionUserData() (note that NULL/0 is a valid value, we use -1 == GHUISelectionUserData_Invalid to mark invalid values)
    GHUICond                   OpenCond;
    bool                        OpenVal;            // Set by SetNextItemOpen()

    GHUINextItemData()         { memset(this, 0, sizeof(*this)); SelectionUserData = -1; }
    inline void ClearFlags()    { Flags = GHUINextItemDataFlags_None; ItemFlags = GHUIItemFlags_None; } // Also cleared manually by ItemAdd()!
};

// Status storage for the last submitted item
struct GHUILastItemData
{
    GHUIID                 ID;
    GHUIItemFlags          InFlags;            // See GHUIItemFlags_
    GHUIItemStatusFlags    StatusFlags;        // See GHUIItemStatusFlags_
    GHRect                  Rect;               // Full rectangle
    GHRect                  NavRect;            // Navigation scoring rectangle (not displayed)
    // Rarely used fields are not explicitly cleared, only valid when the corresponding GHUIItemStatusFlags is set.
    GHRect                  DisplayRect;        // Display rectangle (ONLY VALID IF GHUIItemStatusFlags_HasDisplayRect is set)
    GHRect                  ClipRect;           // Clip rectangle at the time of submitting item (ONLY VALID IF GHUIItemStatusFlags_HasClipRect is set)

    GHUILastItemData()     { memset(this, 0, sizeof(*this)); }
};

// Store data emitted by TreeNode() for usage by TreePop() to implement GHUITreeNodeFlags_NavLeftJumpsBackHere.
// This is the minimum amount of data that we need to perform the equivalent of NavApplyItemToResult() and which we can't infer in TreePop()
// Only stored when the node is a potential candidate for landing on a Left arrow jump.
struct GHUINavTreeNodeData
{
    GHUIID                 ID;
    GHUIItemFlags          InFlags;
    GHRect                  NavRect;
};

struct GHUI_API GHUIStackSizes
{
    short   SizeOfIDStack;
    short   SizeOfColorStack;
    short   SizeOfStyleVarStack;
    short   SizeOfFontStack;
    short   SizeOfFocusScopeStack;
    short   SizeOfGroupStack;
    short   SizeOfItemFlagsStack;
    short   SizeOfBeginPopupStack;
    short   SizeOfDisabledStack;

    GHUIStackSizes() { memset(this, 0, sizeof(*this)); }
    void SetToContextState(GHUIContext* ctx);
    void CompareWithContextState(GHUIContext* ctx);
};

// Data saved for each form pushed into the stack
struct GHUIFormStackData
{
    GHUIForm*        Form;
    GHUILastItemData   ParentLastItemDataBackup;
    GHUIStackSizes     StackSizesOnBegin;      // Store size of various stacks for asserting
};

struct GHUIShrinkWidthItem
{
    int         Index;
    float       Width;
    float       InitialWidth;
};

struct GHUIPtrOrIndex
{
    void*       Ptr;            // Either field can be set, not both. e.g. Dock node tab bars are loose while BeginTabBar() ones are in a pool.
    int         Index;          // Usually index in a main pool.

    GHUIPtrOrIndex(void* ptr)  { Ptr = ptr; Index = -1; }
    GHUIPtrOrIndex(int index)  { Ptr = NULL; Index = index; }
};

//-----------------------------------------------------------------------------
// [SECTION] Inputs support
//-----------------------------------------------------------------------------

// Bit array for named keys
typedef GHBitArray<GHUIKey_NamedKey_COUNT, -GHUIKey_NamedKey_BEGIN>    GHBitArrayForNamedKeys;

// [Internal] Key ranges
#define GHUIKey_LegacyNativeKey_BEGIN  0
#define GHUIKey_LegacyNativeKey_END    512
#define GHUIKey_Keyboard_BEGIN         (GHUIKey_NamedKey_BEGIN)
#define GHUIKey_Keyboard_END           (GHUIKey_GamepadStart)
#define GHUIKey_Gamepad_BEGIN          (GHUIKey_GamepadStart)
#define GHUIKey_Gamepad_END            (GHUIKey_GamepadRStickDown + 1)
#define GHUIKey_Mouse_BEGIN            (GHUIKey_MouseLeft)
#define GHUIKey_Mouse_END              (GHUIKey_MouseWheelY + 1)
#define GHUIKey_Aliases_BEGIN          (GHUIKey_Mouse_BEGIN)
#define GHUIKey_Aliases_END            (GHUIKey_Mouse_END)

// [Internal] Named shortcuts for Navigation
#define GHUIKey_NavKeyboardTweakSlow   GHUIMod_Ctrl
#define GHUIKey_NavKeyboardTweakFast   GHUIMod_Shift
#define GHUIKey_NavGamepadTweakSlow    GHUIKey_GamepadL1
#define GHUIKey_NavGamepadTweakFast    GHUIKey_GamepadR1
#define GHUIKey_NavGamepadActivate     GHUIKey_GamepadFaceDown
#define GHUIKey_NavGamepadCancel       GHUIKey_GamepadFaceRight
#define GHUIKey_NavGamepadMenu         GHUIKey_GamepadFaceLeft
#define GHUIKey_NavGamepadInput        GHUIKey_GamepadFaceUp

enum GHUIInputEventType
{
    GHUIInputEventType_None = 0,
    GHUIInputEventType_MousePos,
    GHUIInputEventType_MouseWheel,
    GHUIInputEventType_MouseButton,
    GHUIInputEventType_Key,
    GHUIInputEventType_Text,
    GHUIInputEventType_Focus,
    GHUIInputEventType_COUNT
};

enum GHUIInputSource
{
    GHUIInputSource_None = 0,
    GHUIInputSource_Mouse,         // Note: may be Mouse or TouchScreen or Pen. See io.MouseSource to distinguish them.
    GHUIInputSource_Keyboard,
    GHUIInputSource_Gamepad,
    GHUIInputSource_Clipboard,     // Currently only used by InputText()
    GHUIInputSource_COUNT
};

// FIXME: Structures in the union below need to be declared as anonymous unions appears to be an extension?
// Using GHVec2() would fail on Clang 'union member 'MousePos' has a non-trivial default constructor'
struct GHUIInputEventMousePos      { float PosX, PosY; GHUIMouseSource MouseSource; };
struct GHUIInputEventMouseWheel    { float WheelX, WheelY; GHUIMouseSource MouseSource; };
struct GHUIInputEventMouseButton   { int Button; bool Down; GHUIMouseSource MouseSource; };
struct GHUIInputEventKey           { GHUIKey Key; bool Down; float AnalogValue; };
struct GHUIInputEventText          { unsigned int Char; };
struct GHUIInputEventAppFocused    { bool Focused; };

struct GHUIInputEvent
{
    GHUIInputEventType             Type;
    GHUIInputSource                Source;
    GHU32                           EventId;        // Unique, sequential increasing integer to identify an event (if you need to correlate them to other data).
    union
    {
        GHUIInputEventMousePos     MousePos;       // if Type == GHUIInputEventType_MousePos
        GHUIInputEventMouseWheel   MouseWheel;     // if Type == GHUIInputEventType_MouseWheel
        GHUIInputEventMouseButton  MouseButton;    // if Type == GHUIInputEventType_MouseButton
        GHUIInputEventKey          Key;            // if Type == GHUIInputEventType_Key
        GHUIInputEventText         Text;           // if Type == GHUIInputEventType_Text
        GHUIInputEventAppFocused   AppFocused;     // if Type == GHUIInputEventType_Focus
    };
    bool                            AddedByTestEngine;

    GHUIInputEvent() { memset(this, 0, sizeof(*this)); }
};

// Input function taking an 'GHUIID owner_id' argument defaults to (GHUIKeyOwner_Any == 0) aka don't test ownership, which matches legacy behavior.
#define GHUIKeyOwner_Any           ((GHUIID)0)    // Accept key that have an owner, UNLESS a call to SetKeyOwner() explicitly used GHUIInputFlags_LockThisFrame or GHUIInputFlags_LockUntilRelease.
#define GHUIKeyOwner_None          ((GHUIID)-1)   // Require key to have no owner.

typedef GHS16 GHUIKeyRoutingIndex;

// Routing table entry (sizeof() == 16 bytes)
struct GHUIKeyRoutingData
{
    GHUIKeyRoutingIndex            NextEntryIndex;
    GHU16                           Mods;               // Technically we'd only need 4-bits but for simplify we store GHUIMod_ values which need 16-bits. GHUIMod_Shortcut is already translated to Ctrl/Super.
    GHU8                            RoutingNextScore;   // Lower is better (0: perfect score)
    GHUIID                         RoutingCurr;
    GHUIID                         RoutingNext;

    GHUIKeyRoutingData()           { NextEntryIndex = -1; Mods = 0; RoutingNextScore = 255; RoutingCurr = RoutingNext = GHUIKeyOwner_None; }
};

// Routing table: maintain a desired owner for each possible key-chord (key + mods), and setup owner in NewFrame() when mods are matching.
// Stored in main context (1 instance)
struct GHUIKeyRoutingTable
{
    GHUIKeyRoutingIndex            Index[GHUIKey_NamedKey_COUNT]; // Index of first entry in Entries[]
    GHVector<GHUIKeyRoutingData>   Entries;
    GHVector<GHUIKeyRoutingData>   EntriesNext;                    // Double-buffer to avoid reallocation (could use a shared buffer)

    GHUIKeyRoutingTable()          { Clear(); }
    void Clear()                    { for (int n = 0; n < GH_ARRAYSIZE(Index); n++) Index[n] = -1; Entries.clear(); EntriesNext.clear(); }
};

// This extends GHUIKeyData but only for named keys (legacy keys don't support the new features)
// Stored in main context (1 per named key). In the future it might be merged into GHUIKeyData.
struct GHUIKeyOwnerData
{
    GHUIID     OwnerCurr;
    GHUIID     OwnerNext;
    bool        LockThisFrame;      // Reading this key requires explicit owner id (until end of frame). Set by GHUIInputFlags_LockThisFrame.
    bool        LockUntilRelease;   // Reading this key requires explicit owner id (until key is released). Set by GHUIInputFlags_LockUntilRelease. When this is true LockThisFrame is always true as well.

    GHUIKeyOwnerData()             { OwnerCurr = OwnerNext = GHUIKeyOwner_None; LockThisFrame = LockUntilRelease = false; }
};

// Flags for extended versions of IsKeyPressed(), IsMouseClicked(), Shortcut(), SetKeyOwner(), SetItemKeyOwner()
// Don't mistake with GHUIInputTextFlags! (for GHUI::InputText() function)
enum GHUIInputFlags_
{
    // Flags for IsKeyPressed(), IsMouseClicked(), Shortcut()
    GHUIInputFlags_None                = 0,
    GHUIInputFlags_Repeat              = 1 << 0,   // Return true on successive repeats. Default for legacy IsKeyPressed(). NOT Default for legacy IsMouseClicked(). MUST BE == 1.
    GHUIInputFlags_RepeatRateDefault   = 1 << 1,   // Repeat rate: Regular (default)
    GHUIInputFlags_RepeatRateNavMove   = 1 << 2,   // Repeat rate: Fast
    GHUIInputFlags_RepeatRateNavTweak  = 1 << 3,   // Repeat rate: Faster
    GHUIInputFlags_RepeatRateMask_     = GHUIInputFlags_RepeatRateDefault | GHUIInputFlags_RepeatRateNavMove | GHUIInputFlags_RepeatRateNavTweak,

    // Flags for SetItemKeyOwner()
    GHUIInputFlags_CondHovered         = 1 << 4,   // Only set if item is hovered (default to both)
    GHUIInputFlags_CondActive          = 1 << 5,   // Only set if item is active (default to both)
    GHUIInputFlags_CondDefault_        = GHUIInputFlags_CondHovered | GHUIInputFlags_CondActive,
    GHUIInputFlags_CondMask_           = GHUIInputFlags_CondHovered | GHUIInputFlags_CondActive,

    // Flags for SetKeyOwner(), SetItemKeyOwner()
    GHUIInputFlags_LockThisFrame       = 1 << 6,   // Access to key data will require EXPLICIT owner ID (GHUIKeyOwner_Any/0 will NOT accepted for polling). Cleared at end of frame. This is useful to make input-owner-aware code steal keys from non-input-owner-aware code.
    GHUIInputFlags_LockUntilRelease    = 1 << 7,   // Access to key data will require EXPLICIT owner ID (GHUIKeyOwner_Any/0 will NOT accepted for polling). Cleared when the key is released or at end of each frame if key is released. This is useful to make input-owner-aware code steal keys from non-input-owner-aware code.

    // Routing policies for Shortcut() + low-level SetShortcutRouting()
    // - The general idea is that several callers register interest in a shortcut, and only one owner gets it.
    // - When a policy (other than _RouteAlways) is set, Shortcut() will register itself with SetShortcutRouting(),
    //   allowing the system to decide where to route the input among other route-aware calls.
    // - Shortcut() uses GHUIInputFlags_RouteFocused by default: meaning that a simple Shortcut() poll
    //   will register a route and only succeed when parent form is in the focus stack and if no-one
    //   with a higher priority is claiming the shortcut.
    // - Using GHUIInputFlags_RouteAlways is roughly equivalent to doing e.g. IsKeyPressed(key) + testing mods.
    // - Priorities: GlobalHigh > Focused (when owner is active item) > Global > Focused (when focused form) > GlobalLow.
    // - Can select only 1 policy among all available.
    GHUIInputFlags_RouteFocused        = 1 << 8,   // (Default) Register focused route: Accept inputs if form is in focus stack. Deep-most focused form takes inputs. ActiveId takes inputs over deep-most focused form.
    GHUIInputFlags_RouteGlobalLow      = 1 << 9,   // Register route globally (lowest priority: unless a focused form or active item registered the route) -> recommended Global priority.
    GHUIInputFlags_RouteGlobal         = 1 << 10,  // Register route globally (medium priority: unless an active item registered the route, e.g. CTRL+A registered by InputText).
    GHUIInputFlags_RouteGlobalHigh     = 1 << 11,  // Register route globally (highest priority: unlikely you need to use that: will interfere with every active items)
    GHUIInputFlags_RouteMask_          = GHUIInputFlags_RouteFocused | GHUIInputFlags_RouteGlobal | GHUIInputFlags_RouteGlobalLow | GHUIInputFlags_RouteGlobalHigh, // _Always not part of this!
    GHUIInputFlags_RouteAlways         = 1 << 12,  // Do not register route, poll keys directly.
    GHUIInputFlags_RouteUnlessBgFocused= 1 << 13,  // Global routes will not be applied if underlying background/void is focused (== no GHUI forms are focused). Useful for overlay applications.
    GHUIInputFlags_RouteExtraMask_     = GHUIInputFlags_RouteAlways | GHUIInputFlags_RouteUnlessBgFocused,

    // [Internal] Mask of which function support which flags
    GHUIInputFlags_SupportedByIsKeyPressed     = GHUIInputFlags_Repeat | GHUIInputFlags_RepeatRateMask_,
    GHUIInputFlags_SupportedByShortcut         = GHUIInputFlags_Repeat | GHUIInputFlags_RepeatRateMask_ | GHUIInputFlags_RouteMask_ | GHUIInputFlags_RouteExtraMask_,
    GHUIInputFlags_SupportedBySetKeyOwner      = GHUIInputFlags_LockThisFrame | GHUIInputFlags_LockUntilRelease,
    GHUIInputFlags_SupportedBySetItemKeyOwner  = GHUIInputFlags_SupportedBySetKeyOwner | GHUIInputFlags_CondMask_,
};

//-----------------------------------------------------------------------------
// [SECTION] Clipper support
//-----------------------------------------------------------------------------

// Note that Max is exclusive, so perhaps should be using a Begin/End convention.
struct GHUIListClipperRange
{
    int     Min;
    int     Max;
    bool    PosToIndexConvert;      // Begin/End are absolute position (will be converted to indices later)
    GHS8    PosToIndexOffsetMin;    // Add to Min after converting to indices
    GHS8    PosToIndexOffsetMax;    // Add to Min after converting to indices

    static GHUIListClipperRange    FromIndices(int min, int max)                               { GHUIListClipperRange r = { min, max, false, 0, 0 }; return r; }
    static GHUIListClipperRange    FromPositions(float y1, float y2, int off_min, int off_max) { GHUIListClipperRange r = { (int)y1, (int)y2, true, (GHS8)off_min, (GHS8)off_max }; return r; }
};

// Temporary clipper data, buffers shared/reused between instances
struct GHUIListClipperData
{
    GHUIListClipper*               ListClipper;
    float                           LossynessOffset;
    int                             StepNo;
    int                             ItemsFrozen;
    GHVector<GHUIListClipperRange> Ranges;

    GHUIListClipperData()          { memset(this, 0, sizeof(*this)); }
    void                            Reset(GHUIListClipper* clipper) { ListClipper = clipper; StepNo = ItemsFrozen = 0; Ranges.resize(0); }
};

//-----------------------------------------------------------------------------
// [SECTION] Navigation support
//-----------------------------------------------------------------------------

enum GHUIActivateFlags_
{
    GHUIActivateFlags_None                 = 0,
    GHUIActivateFlags_PreferInput          = 1 << 0,       // Favor activation that requires keyboard text input (e.g. for Slider/Drag). Default for Enter key.
    GHUIActivateFlags_PreferTweak          = 1 << 1,       // Favor activation for tweaking with arrows or gamepad (e.g. for Slider/Drag). Default for Space key and if keyboard is not used.
    GHUIActivateFlags_TryToPreserveState   = 1 << 2,       // Request widget to preserve state if it can (e.g. InputText will try to preserve cursor/selection)
};

// Early work-in-progress API for ScrollToItem()
enum GHUIScrollFlags_
{
    GHUIScrollFlags_None                   = 0,
    GHUIScrollFlags_KeepVisibleEdgeX       = 1 << 0,       // If item is not visible: scroll as little as possible on X axis to bring item back into view [default for X axis]
    GHUIScrollFlags_KeepVisibleEdgeY       = 1 << 1,       // If item is not visible: scroll as little as possible on Y axis to bring item back into view [default for Y axis for forms that are already visible]
    GHUIScrollFlags_KeepVisibleCenterX     = 1 << 2,       // If item is not visible: scroll to make the item centered on X axis [rarely used]
    GHUIScrollFlags_KeepVisibleCenterY     = 1 << 3,       // If item is not visible: scroll to make the item centered on Y axis
    GHUIScrollFlags_AlwaysCenterX          = 1 << 4,       // Always center the result item on X axis [rarely used]
    GHUIScrollFlags_AlwaysCenterY          = 1 << 5,       // Always center the result item on Y axis [default for Y axis for appearing form)
    GHUIScrollFlags_NoScrollParent         = 1 << 6,       // Disable forwarding scrolling to parent form if required to keep item/rect visible (only scroll form the function was applied to).
    GHUIScrollFlags_MaskX_                 = GHUIScrollFlags_KeepVisibleEdgeX | GHUIScrollFlags_KeepVisibleCenterX | GHUIScrollFlags_AlwaysCenterX,
    GHUIScrollFlags_MaskY_                 = GHUIScrollFlags_KeepVisibleEdgeY | GHUIScrollFlags_KeepVisibleCenterY | GHUIScrollFlags_AlwaysCenterY,
};

enum GHUINavHighlightFlags_
{
    GHUINavHighlightFlags_None             = 0,
    GHUINavHighlightFlags_TypeDefault      = 1 << 0,
    GHUINavHighlightFlags_TypeThin         = 1 << 1,
    GHUINavHighlightFlags_AlwaysDraw       = 1 << 2,       // Draw rectangular highlight if (g.NavId == id) _even_ when using the mouse.
    GHUINavHighlightFlags_NoRounding       = 1 << 3,
};

enum GHUINavMoveFlags_
{
    GHUINavMoveFlags_None                  = 0,
    GHUINavMoveFlags_LoopX                 = 1 << 0,   // On failed request, restart from opposite side
    GHUINavMoveFlags_LoopY                 = 1 << 1,
    GHUINavMoveFlags_WrapX                 = 1 << 2,   // On failed request, request from opposite side one line down (when NavDir==right) or one line up (when NavDir==left)
    GHUINavMoveFlags_WrapY                 = 1 << 3,   // This is not super useful but provided for completeness
    GHUINavMoveFlags_WrapMask_             = GHUINavMoveFlags_LoopX | GHUINavMoveFlags_LoopY | GHUINavMoveFlags_WrapX | GHUINavMoveFlags_WrapY,
    GHUINavMoveFlags_AllowCurrentNavId     = 1 << 4,   // Allow scoring and considering the current NavId as a move target candidate. This is used when the move source is offset (e.g. pressing PageDown actually needs to send a Up move request, if we are pressing PageDown from the bottom-most item we need to stay in place)
    GHUINavMoveFlags_AlsoScoreVisibleSet   = 1 << 5,   // Store alternate result in NavMoveResultLocalVisible that only comprise elements that are already fully visible (used by PageUp/PageDown)
    GHUINavMoveFlags_ScrollToEdgeY         = 1 << 6,   // Force scrolling to min/max (used by Home/End) // FIXME-NAV: Aim to remove or reword, probably unnecessary
    GHUINavMoveFlags_Forwarded             = 1 << 7,
    GHUINavMoveFlags_DebugNoResult         = 1 << 8,   // Dummy scoring for debug purpose, don't apply result
    GHUINavMoveFlags_FocusApi              = 1 << 9,   // Requests from focus API can land/focus/activate items even if they are marked with _NoTabStop (see NavProcessItemForTabbingRequest() for details)
    GHUINavMoveFlags_IsTabbing             = 1 << 10,  // == Focus + Activate if item is Inputable + DontChangeNavHighlight
    GHUINavMoveFlags_IsPageMove            = 1 << 11,  // Identify a PageDown/PageUp request.
    GHUINavMoveFlags_Activate              = 1 << 12,  // Activate/select target item.
    GHUINavMoveFlags_NoSelect              = 1 << 13,  // Don't trigger selection by not setting g.NavJustMovedTo
    GHUINavMoveFlags_NoSetNavHighlight     = 1 << 14,  // Do not alter the visible state of keyboard vs mouse nav highlight
};

enum GHUINavLayer
{
    GHUINavLayer_Main  = 0,    // Main scrolling layer
    GHUINavLayer_Menu  = 1,    // Menu layer (access with Alt)
    GHUINavLayer_COUNT
};

struct GHUINavItemData
{
    GHUIForm*        Form;         // Init,Move    // Best candidate form (result->ItemForm->RootFormForNav == request->Form)
    GHUIID             ID;             // Init,Move    // Best candidate item ID
    GHUIID             FocusScopeId;   // Init,Move    // Best candidate focus scope ID
    GHRect              RectRel;        // Init,Move    // Best candidate bounding box in form relative space
    GHUIItemFlags      InFlags;        // ????,Move    // Best candidate item flags
    GHUISelectionUserData SelectionUserData;//I+Mov    // Best candidate SetNextItemSelectionData() value.
    float               DistBox;        //      Move    // Best candidate box distance to current NavId
    float               DistCenter;     //      Move    // Best candidate center distance to current NavId
    float               DistAxial;      //      Move    // Best candidate axial distance to current NavId

    GHUINavItemData()  { Clear(); }
    void Clear()        { Form = NULL; ID = FocusScopeId = 0; InFlags = 0; SelectionUserData = -1; DistBox = DistCenter = DistAxial = FLT_MAX; }
};

//-----------------------------------------------------------------------------
// [SECTION] Typing-select support
//-----------------------------------------------------------------------------

// Flags for GetTypingSelectRequest()
enum GHUITypingSelectFlags_
{
    GHUITypingSelectFlags_None                 = 0,
    GHUITypingSelectFlags_AllowBackspace       = 1 << 0,   // Backspace to delete character inputs. If using: ensure GetTypingSelectRequest() is not called more than once per frame (filter by e.g. focus state)
    GHUITypingSelectFlags_AllowSingleCharMode  = 1 << 1,   // Allow "single char" search mode which is activated when pressing the same character multiple times.
};

// Returned by GetTypingSelectRequest(), designed to eventually be public.
struct GHUI_API GHUITypingSelectRequest
{
    GHUITypingSelectFlags  Flags;              // Flags passed to GetTypingSelectRequest()
    int                     SearchBufferLen;
    const char*             SearchBuffer;       // Search buffer contents (use full string. unless SingleCharMode is set, in which case use SingleCharSize).
    bool                    SelectRequest;      // Set when buffer was modified this frame, requesting a selection.
    bool                    SingleCharMode;     // Notify when buffer contains same character repeated, to implement special mode. In this situation it preferred to not display any on-screen search indication.
    GHS8                    SingleCharSize;     // Length in bytes of first letter codepoint (1 for ascii, 2-4 for UTF-8). If (SearchBufferLen==RepeatCharSize) only 1 letter has been input.
};

// Storage for GetTypingSelectRequest()
struct GHUI_API GHUITypingSelectState
{
    GHUITypingSelectRequest Request;           // User-facing data
    char            SearchBuffer[64];           // Search buffer: no need to make dynamic as this search is very transient.
    GHUIID         FocusScope;
    int             LastRequestFrame = 0;
    float           LastRequestTime = 0.0f;
    bool            SingleCharModeLock = false; // After a certain single char repeat count we lock into SingleCharMode. Two benefits: 1) buffer never fill, 2) we can provide an immediate SingleChar mode without timer elapsing.

    GHUITypingSelectState() { memset(this, 0, sizeof(*this)); }
    void            Clear()  { SearchBuffer[0] = 0; SingleCharModeLock = false; } // We preserve remaining data for easier debugging
};

//-----------------------------------------------------------------------------
// [SECTION] Columns support
//-----------------------------------------------------------------------------

// Flags for internal's BeginColumns(). Prefix using BeginTable() nowadays!
enum GHUIOldColumnFlags_
{
    GHUIOldColumnFlags_None                    = 0,
    GHUIOldColumnFlags_NoBorder                = 1 << 0,   // Disable column dividers
    GHUIOldColumnFlags_NoResize                = 1 << 1,   // Disable resizing columns when clicking on the dividers
    GHUIOldColumnFlags_NoPreserveWidths        = 1 << 2,   // Disable column width preservation when adjusting columns
    GHUIOldColumnFlags_NoForceWithinForm     = 1 << 3,   // Disable forcing columns to fit within form
    GHUIOldColumnFlags_GrowParentContentsSize  = 1 << 4,   // (WIP) Restore pre-1.51 behavior of extending the parent form contents size but _without affecting the columns width at all_. Will eventually remove.

    // Obsolete names (will be removed)
#ifndef GHUI_DISABLE_OBSOLETE_FUNCTIONS
    GHUIColumnsFlags_None                      = GHUIOldColumnFlags_None,
    GHUIColumnsFlags_NoBorder                  = GHUIOldColumnFlags_NoBorder,
    GHUIColumnsFlags_NoResize                  = GHUIOldColumnFlags_NoResize,
    GHUIColumnsFlags_NoPreserveWidths          = GHUIOldColumnFlags_NoPreserveWidths,
    GHUIColumnsFlags_NoForceWithinForm       = GHUIOldColumnFlags_NoForceWithinForm,
    GHUIColumnsFlags_GrowParentContentsSize    = GHUIOldColumnFlags_GrowParentContentsSize,
#endif
};

struct GHUIOldColumnData
{
    float               OffsetNorm;             // Column start offset, normalized 0.0 (far left) -> 1.0 (far right)
    float               OffsetNormBeforeResize;
    GHUIOldColumnFlags Flags;                  // Not exposed
    GHRect              ClipRect;

    GHUIOldColumnData() { memset(this, 0, sizeof(*this)); }
};

struct GHUIOldColumns
{
    GHUIID             ID;
    GHUIOldColumnFlags Flags;
    bool                IsFirstFrame;
    bool                IsBeingResized;
    int                 Current;
    int                 Count;
    float               OffMinX, OffMaxX;       // Offsets from HostWorkRect.Min.x
    float               LineMinY, LineMaxY;
    float               HostCursorPosY;         // Backup of CursorPos at the time of BeginColumns()
    float               HostCursorMaxPosX;      // Backup of CursorMaxPos at the time of BeginColumns()
    GHRect              HostInitialClipRect;    // Backup of ClipRect at the time of BeginColumns()
    GHRect              HostBackupClipRect;     // Backup of ClipRect during PushColumnsBackground()/PopColumnsBackground()
    GHRect              HostBackupParentWorkRect;//Backup of WorkRect at the time of BeginColumns()
    GHVector<GHUIOldColumnData> Columns;
    GHDrawListSplitter  Splitter;

    GHUIOldColumns()   { memset(this, 0, sizeof(*this)); }
};

//-----------------------------------------------------------------------------
// [SECTION] Multi-select support
//-----------------------------------------------------------------------------

// We always assume that -1 is an invalid value (which works for indices and pointers)
#define GHUISelectionUserData_Invalid        ((GHUISelectionUserData)-1)

#ifdef GHUI_HAS_MULTI_SELECT
// <this is filled in 'range_select' branch>
#endif // #ifdef GHUI_HAS_MULTI_SELECT

//-----------------------------------------------------------------------------
// [SECTION] Docking support
//-----------------------------------------------------------------------------

#ifdef GHUI_HAS_DOCK
// <this is filled in 'docking' branch>
#endif // #ifdef GHUI_HAS_DOCK

//-----------------------------------------------------------------------------
// [SECTION] Viewport support
//-----------------------------------------------------------------------------

// GHUIViewport Private/Internals fields (cardinal sin: we are using inheritance!)
// Every instance of GHUIViewport is in fact a GHUIViewportP.
struct GHUIViewportP : public GHUIViewport
{
    int                 BgFgDrawListsLastFrame[2]; // Last frame number the background (0) and foreground (1) draw lists were used
    GHDrawList*         BgFgDrawLists[2];       // Convenience background (0) and foreground (1) draw lists. We use them to draw software mouser cursor when io.MouseDrawCursor is set and to draw most debug overlays.
    GHDrawData          DrawDataP;
    GHDrawDataBuilder   DrawDataBuilder;        // Temporary data while building final GHDrawData
    GHVec2              WorkOffsetMin;          // Work Area: Offset from Pos to top-left corner of Work Area. Generally (0,0) or (0,+main_menu_bar_height). Work Area is Full Area but without menu-bars/status-bars (so WorkArea always fit inside Pos/Size!)
    GHVec2              WorkOffsetMax;          // Work Area: Offset from Pos+Size to bottom-right corner of Work Area. Generally (0,0) or (0,-status_bar_height).
    GHVec2              BuildWorkOffsetMin;     // Work Area: Offset being built during current frame. Generally >= 0.0f.
    GHVec2              BuildWorkOffsetMax;     // Work Area: Offset being built during current frame. Generally <= 0.0f.

    GHUIViewportP()    { BgFgDrawListsLastFrame[0] = BgFgDrawListsLastFrame[1] = -1; BgFgDrawLists[0] = BgFgDrawLists[1] = NULL; }
    ~GHUIViewportP()   { if (BgFgDrawLists[0]) GH_DELETE(BgFgDrawLists[0]); if (BgFgDrawLists[1]) GH_DELETE(BgFgDrawLists[1]); }

    // Calculate work rect pos/size given a set of offset (we have 1 pair of offset for rect locked from last frame data, and 1 pair for currently building rect)
    GHVec2  CalcWorkRectPos(const GHVec2& off_min) const                            { return GHVec2(Pos.x + off_min.x, Pos.y + off_min.y); }
    GHVec2  CalcWorkRectSize(const GHVec2& off_min, const GHVec2& off_max) const    { return GHVec2(GHMax(0.0f, Size.x - off_min.x + off_max.x), GHMax(0.0f, Size.y - off_min.y + off_max.y)); }
    void    UpdateWorkRect()            { WorkPos = CalcWorkRectPos(WorkOffsetMin); WorkSize = CalcWorkRectSize(WorkOffsetMin, WorkOffsetMax); } // Update public fields

    // Helpers to retrieve GHRect (we don't need to store BuildWorkRect as every access tend to change it, hence the code asymmetry)
    GHRect  GetMainRect() const         { return GHRect(Pos.x, Pos.y, Pos.x + Size.x, Pos.y + Size.y); }
    GHRect  GetWorkRect() const         { return GHRect(WorkPos.x, WorkPos.y, WorkPos.x + WorkSize.x, WorkPos.y + WorkSize.y); }
    GHRect  GetBuildWorkRect() const    { GHVec2 pos = CalcWorkRectPos(BuildWorkOffsetMin); GHVec2 size = CalcWorkRectSize(BuildWorkOffsetMin, BuildWorkOffsetMax); return GHRect(pos.x, pos.y, pos.x + size.x, pos.y + size.y); }
};

//-----------------------------------------------------------------------------
// [SECTION] Settings support
//-----------------------------------------------------------------------------

// Forms data saved in ghui.ini file
// Because we never destroy or rename GHUIFormSettings, we can store the names in a separate buffer easily.
// (this is designed to be stored in a GHChunkStream buffer, with the variable-length Name following our structure)
struct GHUIFormSettings
{
    GHUIID     ID;
    GHVec2ih    Pos;
    GHVec2ih    Size;
    bool        Collapsed;
    bool        IsChild;
    bool        WantApply;      // Set when loaded from .ini data (to enable merging/loading .ini data into an already running context)
    bool        WantDelete;     // Set to invalidate/delete the settings entry

    GHUIFormSettings()       { memset(this, 0, sizeof(*this)); }
    char* GetName()             { return (char*)(this + 1); }
};

struct GHUISettingsHandler
{
    const char* TypeName;       // Short description stored in .ini file. Disallowed characters: '[' ']'
    GHUIID     TypeHash;       // == GHHashStr(TypeName)
    void        (*ClearAllFn)(GHUIContext* ctx, GHUISettingsHandler* handler);                                // Clear all settings data
    void        (*ReadInitFn)(GHUIContext* ctx, GHUISettingsHandler* handler);                                // Read: Called before reading (in registration order)
    void*       (*ReadOpenFn)(GHUIContext* ctx, GHUISettingsHandler* handler, const char* name);              // Read: Called when entering into a new ini entry e.g. "[Form][Name]"
    void        (*ReadLineFn)(GHUIContext* ctx, GHUISettingsHandler* handler, void* entry, const char* line); // Read: Called for every line of text within an ini entry
    void        (*ApplyAllFn)(GHUIContext* ctx, GHUISettingsHandler* handler);                                // Read: Called after reading (in registration order)
    void        (*WriteAllFn)(GHUIContext* ctx, GHUISettingsHandler* handler, GHUITextBuffer* out_buf);      // Write: Output every entries into 'out_buf'
    void*       UserData;

    GHUISettingsHandler() { memset(this, 0, sizeof(*this)); }
};

//-----------------------------------------------------------------------------
// [SECTION] Localization support
//-----------------------------------------------------------------------------

// This is experimental and not officially supported, it'll probably fall short of features, if/when it does we may backtrack.
enum GHUILocKey : int
{
    GHUILocKey_VersionStr,
    GHUILocKey_TableSizeOne,
    GHUILocKey_TableSizeAllFit,
    GHUILocKey_TableSizeAllDefault,
    GHUILocKey_TableResetOrder,
    GHUILocKey_FormingMainMenuBar,
    GHUILocKey_FormingPopup,
    GHUILocKey_FormingUntitled,
    GHUILocKey_COUNT
};

struct GHUILocEntry
{
    GHUILocKey     Key;
    const char*     Text;
};


//-----------------------------------------------------------------------------
// [SECTION] Metrics, Debug Tools
//-----------------------------------------------------------------------------

enum GHUIDebugLogFlags_
{
    // Event types
    GHUIDebugLogFlags_None             = 0,
    GHUIDebugLogFlags_EventActiveId    = 1 << 0,
    GHUIDebugLogFlags_EventFocus       = 1 << 1,
    GHUIDebugLogFlags_EventPopup       = 1 << 2,
    GHUIDebugLogFlags_EventNav         = 1 << 3,
    GHUIDebugLogFlags_EventClipper     = 1 << 4,
    GHUIDebugLogFlags_EventSelection   = 1 << 5,
    GHUIDebugLogFlags_EventIO          = 1 << 6,
    GHUIDebugLogFlags_EventMask_       = GHUIDebugLogFlags_EventActiveId  | GHUIDebugLogFlags_EventFocus | GHUIDebugLogFlags_EventPopup | GHUIDebugLogFlags_EventNav | GHUIDebugLogFlags_EventClipper | GHUIDebugLogFlags_EventSelection | GHUIDebugLogFlags_EventIO,
    GHUIDebugLogFlags_OutputToTTY        = 1 << 10,  // Also send output to TTY
    GHUIDebugLogFlags_OutputToTestEngine = 1 << 11,  // Also send output to Test Engine
};

struct GHUIDebugAllocEntry
{
    int         FrameCount;
    GHS16       AllocCount;
    GHS16       FreeCount;
};

struct GHUIDebugAllocInfo
{
    int         TotalAllocCount;            // Number of call to MemAlloc().
    int         TotalFreeCount;
    GHS16       LastEntriesIdx;             // Current index in buffer
    GHUIDebugAllocEntry LastEntriesBuf[6]; // Track last 6 frames that had allocations

    GHUIDebugAllocInfo() { memset(this, 0, sizeof(*this)); }
};

struct GHUIMetricsConfig
{
    bool        ShowDebugLog = false;
    bool        ShowIDStackTool = false;
    bool        ShowFormsRects = false;
    bool        ShowFormsBeginOrder = false;
    bool        ShowTablesRects = false;
    bool        ShowDrawCmdMesh = true;
    bool        ShowDrawCmdBoundingBoxes = true;
    bool        ShowAtlasTintedWithTextColor = false;
    int         ShowFormsRectsType = -1;
    int         ShowTablesRectsType = -1;
};

struct GHUIStackLevelInfo
{
    GHUIID                 ID;
    GHS8                    QueryFrameCount;            // >= 1: Query in progress
    bool                    QuerySuccess;               // Obtained result from DebugHookIdInfo()
    GHUIDataType           DataType : 8;
    char                    Desc[57];                   // Arbitrarily sized buffer to hold a result (FIXME: could replace Results[] with a chunk stream?) FIXME: Now that we added CTRL+C this should be fixed.

    GHUIStackLevelInfo()   { memset(this, 0, sizeof(*this)); }
};

// State for ID Stack tool queries
struct GHUIIDStackTool
{
    int                     LastActiveFrame;
    int                     StackLevel;                 // -1: query stack and resize Results, >= 0: individual stack level
    GHUIID                 QueryId;                    // ID to query details for
    GHVector<GHUIStackLevelInfo> Results;
    bool                    CopyToClipboardOnCtrlC;
    float                   CopyToClipboardLastTime;

    GHUIIDStackTool()      { memset(this, 0, sizeof(*this)); CopyToClipboardLastTime = -FLT_MAX; }
};

//-----------------------------------------------------------------------------
// [SECTION] Generic context hooks
//-----------------------------------------------------------------------------

typedef void (*GHUIContextHookCallback)(GHUIContext* ctx, GHUIContextHook* hook);
enum GHUIContextHookType { GHUIContextHookType_NewFramePre, GHUIContextHookType_NewFramePost, GHUIContextHookType_EndFramePre, GHUIContextHookType_EndFramePost, GHUIContextHookType_RenderPre, GHUIContextHookType_RenderPost, GHUIContextHookType_Shutdown, GHUIContextHookType_PendingRemoval_ };

struct GHUIContextHook
{
    GHUIID                     HookId;     // A unique ID assigned by AddContextHook()
    GHUIContextHookType        Type;
    GHUIID                     Owner;
    GHUIContextHookCallback    Callback;
    void*                       UserData;

    GHUIContextHook()          { memset(this, 0, sizeof(*this)); }
};

//-----------------------------------------------------------------------------
// [SECTION] GHUIContext (main GHUI context)
//-----------------------------------------------------------------------------

struct GHUIContext
{
    bool                    Initialized;
    bool                    FontAtlasOwnedByContext;            // IO.Fonts-> is owned by the GHUIContext and will be destructed along with it.
    GHUIIO                 IO;
    GHUIStyle              Style;
    GHFont*                 Font;                               // (Shortcut) == FontStack.empty() ? IO.Font : FontStack.back()
    float                   FontSize;                           // (Shortcut) == FontBaseSize * g.CurrentForm->FontFormScale == form->FontSize(). Text height for current form.
    float                   FontBaseSize;                       // (Shortcut) == IO.FontGlobalScale * Font->Scale * Font->FontSize. Base text height.
    GHDrawListSharedData    DrawListSharedData;
    double                  Time;
    int                     FrameCount;
    int                     FrameCountEnded;
    int                     FrameCountRendered;
    bool                    WithinFrameScope;                   // Set by NewFrame(), cleared by EndFrame()
    bool                    WithinFrameScopeWithImplicitForm; // Set by NewFrame(), cleared by EndFrame() when the implicit debug form has been pushed
    bool                    WithinEndChild;                     // Set within EndChild()
    bool                    GcCompactAll;                       // Request full GC
    bool                    TestEngineHookItems;                // Will call test engine hooks: GHUITestEngineHook_ItemAdd(), GHUITestEngineHook_ItemInfo(), GHUITestEngineHook_Log()
    void*                   TestEngine;                         // Test engine user data

    // Inputs
    GHVector<GHUIInputEvent> InputEventsQueue;                 // Input events which will be trickled/written into IO structure.
    GHVector<GHUIInputEvent> InputEventsTrail;                 // Past input events processed in NewFrame(). This is to allow domain-specific application to access e.g mouse/pen trail.
    GHUIMouseSource        InputEventsNextMouseSource;
    GHU32                   InputEventsNextEventId;

    // Forms state
    GHVector<GHUIForm*>  Forms;                            // Forms, sorted in display order, back to front
    GHVector<GHUIForm*>  FormsFocusOrder;                  // Root forms, sorted in focus order, back to front.
    GHVector<GHUIForm*>  FormsTempSortBuffer;              // Temporary buffer used in EndFrame() to reorder forms so parents are kept before their child
    GHVector<GHUIFormStackData> CurrentFormStack;
    GHUIStorage            FormsById;                        // Map form's GHUIID to GHUIForm*
    int                     FormsActiveCount;                 // Number of unique forms submitted by frame
    GHVec2                  FormsHoverPadding;                // Padding around resizable forms for which hovering on counts as hovering the form == GHMax(style.TouchExtraPadding, WINDOWS_HOVER_PADDING)
    GHUIForm*            CurrentForm;                      // Form being drawn into
    GHUIForm*            HoveredForm;                      // Form the mouse is hovering. Will typically catch mouse inputs.
    GHUIForm*            HoveredFormUnderMovingForm;     // Hovered form ignoring MovingForm. Only set if MovingForm is set.
    GHUIForm*            MovingForm;                       // Track the form we clicked on (in order to preserve focus). The actual form that is moved is generally MovingForm->RootForm.
    GHUIForm*            WheelingForm;                     // Track the form we started mouse-wheeling on. Until a timer elapse or mouse has moved, generally keep scrolling the same form even if during the course of scrolling the mouse ends up hovering a child form.
    GHVec2                  WheelingFormRefMousePos;
    int                     WheelingFormStartFrame;           // This may be set one frame before WheelingForm is != NULL
    int                     WheelingFormScrolledFrame;
    float                   WheelingFormReleaseTimer;
    GHVec2                  WheelingFormWheelRemainder;
    GHVec2                  WheelingAxisAvg;

    // Item/widgets state and tracking information
    GHUIID                 DebugHookIdInfo;                    // Will call core hooks: DebugHookIdInfo() from GetID functions, used by ID Stack Tool [next HoveredId/ActiveId to not pull in an extra cache-line]
    GHUIID                 HoveredId;                          // Hovered widget, filled during the frame
    GHUIID                 HoveredIdPreviousFrame;
    bool                    HoveredIdAllowOverlap;
    bool                    HoveredIdDisabled;                  // At least one widget passed the rect test, but has been discarded by disabled flag or popup inhibit. May be true even if HoveredId == 0.
    float                   HoveredIdTimer;                     // Measure contiguous hovering time
    float                   HoveredIdNotActiveTimer;            // Measure contiguous hovering time where the item has not been active
    GHUIID                 ActiveId;                           // Active widget
    GHUIID                 ActiveIdIsAlive;                    // Active widget has been seen this frame (we can't use a bool as the ActiveId may change within the frame)
    float                   ActiveIdTimer;
    bool                    ActiveIdIsJustActivated;            // Set at the time of activation for one frame
    bool                    ActiveIdAllowOverlap;               // Active widget allows another widget to steal active id (generally for overlapping widgets, but not always)
    bool                    ActiveIdNoClearOnFocusLoss;         // Disable losing active id if the active id form gets unfocused.
    bool                    ActiveIdHasBeenPressedBefore;       // Track whether the active id led to a press (this is to allow changing between PressOnClick and PressOnRelease without pressing twice). Used by range_select branch.
    bool                    ActiveIdHasBeenEditedBefore;        // Was the value associated to the widget Edited over the course of the Active state.
    bool                    ActiveIdHasBeenEditedThisFrame;
    GHVec2                  ActiveIdClickOffset;                // Clicked offset from upper-left corner, if applicable (currently only set by ButtonBehavior)
    GHUIForm*            ActiveIdForm;
    GHUIInputSource        ActiveIdSource;                     // Activating source: GHUIInputSource_Mouse OR GHUIInputSource_Keyboard OR GHUIInputSource_Gamepad
    int                     ActiveIdMouseButton;
    GHUIID                 ActiveIdPreviousFrame;
    bool                    ActiveIdPreviousFrameIsAlive;
    bool                    ActiveIdPreviousFrameHasBeenEditedBefore;
    GHUIForm*            ActiveIdPreviousFrameForm;
    GHUIID                 LastActiveId;                       // Store the last non-zero ActiveId, useful for animation.
    float                   LastActiveIdTimer;                  // Store the last non-zero ActiveId timer since the beginning of activation, useful for animation.

    // [EXPERIMENTAL] Key/Input Ownership + Shortcut Routing system
    // - The idea is that instead of "eating" a given key, we can link to an owner.
    // - Input query can then read input by specifying GHUIKeyOwner_Any (== 0), GHUIKeyOwner_None (== -1) or a custom ID.
    // - Routing is requested ahead of time for a given chord (Key + Mods) and granted in NewFrame().
    GHUIKeyOwnerData       KeysOwnerData[GHUIKey_NamedKey_COUNT];
    GHUIKeyRoutingTable    KeysRoutingTable;
    GHU32                   ActiveIdUsingNavDirMask;            // Active widget will want to read those nav move requests (e.g. can activate a button and move away from it)
    bool                    ActiveIdUsingAllKeyboardKeys;       // Active widget will want to read all keyboard keys inputs. (FIXME: This is a shortcut for not taking ownership of 100+ keys but perhaps best to not have the inconsistency)
#ifndef GHUI_DISABLE_OBSOLETE_KEYIO
    GHU32                   ActiveIdUsingNavInputMask;          // If you used this. Since (GHUI_VERSION_NUM >= 18804) : 'g.ActiveIdUsingNavInputMask |= (1 << GHUINavInput_Cancel);' becomes 'SetKeyOwner(GHUIKey_Escape, g.ActiveId) and/or SetKeyOwner(GHUIKey_NavGamepadCancel, g.ActiveId);'
#endif

    // Next form/item data
    GHUIID                 CurrentFocusScopeId;                // == g.FocusScopeStack.back()
    GHUIItemFlags          CurrentItemFlags;                   // == g.ItemFlagsStack.back()
    GHUIID                 DebugLocateId;                      // Storage for DebugLocateItemOnHover() feature: this is read by ItemAdd() so we keep it in a hot/cached location
    GHUINextItemData       NextItemData;                       // Storage for SetNextItem** functions
    GHUILastItemData       LastItemData;                       // Storage for last submitted item (setup by ItemAdd)
    GHUINextFormData     NextFormData;                     // Storage for SetNextForm** functions
    bool                    DebugShowGroupRects;

    // Shared stacks
    GHVector<GHUIColorMod>     ColorStack;                     // Stack for PushStyleColor()/PopStyleColor() - inherited by Begin()
    GHVector<GHUIStyleMod>     StyleVarStack;                  // Stack for PushStyleVar()/PopStyleVar() - inherited by Begin()
    GHVector<GHFont*>           FontStack;                      // Stack for PushFont()/PopFont() - inherited by Begin()
    GHVector<GHUIID>           FocusScopeStack;                // Stack for PushFocusScope()/PopFocusScope() - inherited by BeginChild(), pushed into by Begin()
    GHVector<GHUIItemFlags>    ItemFlagsStack;                 // Stack for PushItemFlag()/PopItemFlag() - inherited by Begin()
    GHVector<GHUIGroupData>    GroupStack;                     // Stack for BeginGroup()/EndGroup() - not inherited by Begin()
    GHVector<GHUIPopupData>    OpenPopupStack;                 // Which popups are open (persistent)
    GHVector<GHUIPopupData>    BeginPopupStack;                // Which level of BeginPopup() we are in (reset every frame)
    GHVector<GHUINavTreeNodeData> NavTreeNodeStack;            // Stack for TreeNode() when a NavLeft requested is emitted.

    int                     BeginMenuCount;

    // Viewports
    GHVector<GHUIViewportP*> Viewports;                        // Active viewports (Size==1 in 'master' branch). Each viewports hold their copy of GHDrawData.

    // Gamepad/keyboard Navigation
    GHUIForm*            NavForm;                          // Focused form for navigation. Could be called 'FocusedForm'
    GHUIID                 NavId;                              // Focused item for navigation
    GHUIID                 NavFocusScopeId;                    // Identify a selection scope (selection code often wants to "clear other items" when landing on an item of the selection set)
    GHUIID                 NavActivateId;                      // ~~ (g.ActiveId == 0) && (IsKeyPressed(GHUIKey_Space) || IsKeyDown(GHUIKey_Enter) || IsKeyPressed(GHUIKey_NavGamepadActivate)) ? NavId : 0, also set when calling ActivateItem()
    GHUIID                 NavActivateDownId;                  // ~~ IsKeyDown(GHUIKey_Space) || IsKeyDown(GHUIKey_Enter) || IsKeyDown(GHUIKey_NavGamepadActivate) ? NavId : 0
    GHUIID                 NavActivatePressedId;               // ~~ IsKeyPressed(GHUIKey_Space) || IsKeyPressed(GHUIKey_Enter) || IsKeyPressed(GHUIKey_NavGamepadActivate) ? NavId : 0 (no repeat)
    GHUIActivateFlags      NavActivateFlags;
    GHUIID                 NavJustMovedToId;                   // Just navigated to this id (result of a successfully MoveRequest).
    GHUIID                 NavJustMovedToFocusScopeId;         // Just navigated to this focus scope id (result of a successfully MoveRequest).
    GHUIKeyChord           NavJustMovedToKeyMods;
    GHUIID                 NavNextActivateId;                  // Set by ActivateItem(), queued until next frame.
    GHUIActivateFlags      NavNextActivateFlags;
    GHUIInputSource        NavInputSource;                     // Keyboard or Gamepad mode? THIS CAN ONLY BE GHUIInputSource_Keyboard or GHUIInputSource_Mouse
    GHUINavLayer           NavLayer;                           // Layer we are navigating on. For now the system is hard-coded for 0=main contents and 1=menu/title bar, may expose layers later.
    GHUISelectionUserData  NavLastValidSelectionUserData;      // Last valid data passed to SetNextItemSelectionUser(), or -1. For current form. Not reset when focusing an item that doesn't have selection data.
    bool                    NavIdIsAlive;                       // Nav widget has been seen this frame ~~ NavRectRel is valid
    bool                    NavMousePosDirty;                   // When set we will update mouse position if (io.ConfigFlags & GHUIConfigFlags_NavEnableSetMousePos) if set (NB: this not enabled by default)
    bool                    NavDisableHighlight;                // When user starts using mouse, we hide gamepad/keyboard highlight (NB: but they are still available, which is why NavDisableHighlight isn't always != NavDisableMouseHover)
    bool                    NavDisableMouseHover;               // When user starts using gamepad/keyboard, we hide mouse hovering highlight until mouse is touched again.

    // Navigation: Init & Move Requests
    bool                    NavAnyRequest;                      // ~~ NavMoveRequest || NavInitRequest this is to perform early out in ItemAdd()
    bool                    NavInitRequest;                     // Init request for appearing form to select first item
    bool                    NavInitRequestFromMove;
    GHUINavItemData        NavInitResult;                      // Init request result (first item of the form, or one for which SetItemDefaultFocus() was called)
    bool                    NavMoveSubmitted;                   // Move request submitted, will process result on next NewFrame()
    bool                    NavMoveScoringItems;                // Move request submitted, still scoring incoming items
    bool                    NavMoveForwardToNextFrame;
    GHUINavMoveFlags       NavMoveFlags;
    GHUIScrollFlags        NavMoveScrollFlags;
    GHUIKeyChord           NavMoveKeyMods;
    GHUIDir                NavMoveDir;                         // Direction of the move request (left/right/up/down)
    GHUIDir                NavMoveDirForDebug;
    GHUIDir                NavMoveClipDir;                     // FIXME-NAV: Describe the purpose of this better. Might want to rename?
    GHRect                  NavScoringRect;                     // Rectangle used for scoring, in screen space. Based of form->NavRectRel[], modified for directional navigation scoring.
    GHRect                  NavScoringNoClipRect;               // Some nav operations (such as PageUp/PageDown) enforce a region which clipper will attempt to always keep submitted
    int                     NavScoringDebugCount;               // Metrics for debugging
    int                     NavTabbingDir;                      // Generally -1 or +1, 0 when tabbing without a nav id
    int                     NavTabbingCounter;                  // >0 when counting items for tabbing
    GHUINavItemData        NavMoveResultLocal;                 // Best move request candidate within NavForm
    GHUINavItemData        NavMoveResultLocalVisible;          // Best move request candidate within NavForm that are mostly visible (when using GHUINavMoveFlags_AlsoScoreVisibleSet flag)
    GHUINavItemData        NavMoveResultOther;                 // Best move request candidate within NavForm's flattened hierarchy (when using GHUIFormFlags_NavFlattened flag)
    GHUINavItemData        NavTabbingResultFirst;              // First tabbing request candidate within NavForm and flattened hierarchy

    // Navigation: Forming (CTRL+TAB for list, or Menu button + keys or directional pads to move/resize)
    GHUIKeyChord           ConfigNavFormingKeyNext;          // = GHUIMod_Ctrl | GHUIKey_Tab, for reconfiguration (see #4828)
    GHUIKeyChord           ConfigNavFormingKeyPrev;          // = GHUIMod_Ctrl | GHUIMod_Shift | GHUIKey_Tab
    GHUIForm*            NavFormingTarget;                 // Target form when doing CTRL+Tab (or Pad Menu + FocusPrev/Next), this form is temporarily displayed top-most!
    GHUIForm*            NavFormingTargetAnim;             // Record of last valid NavFormingTarget until DimBgRatio and NavFormingHighlightAlpha becomes 0.0f, so the fade-out can stay on it.
    GHUIForm*            NavFormingListForm;             // Internal form actually listing the CTRL+Tab contents
    float                   NavFormingTimer;
    float                   NavFormingHighlightAlpha;
    bool                    NavFormingToggleLayer;
    GHVec2                  NavFormingAccumDeltaPos;
    GHVec2                  NavFormingAccumDeltaSize;

    // Render
    float                   DimBgRatio;                         // 0.0..1.0 animation when fading in a dimming background (for modal form and CTRL+TAB list)

    // Drag and Drop
    bool                    DragDropActive;
    bool                    DragDropWithinSource;               // Set when within a BeginDragDropXXX/EndDragDropXXX block for a drag source.
    bool                    DragDropWithinTarget;               // Set when within a BeginDragDropXXX/EndDragDropXXX block for a drag target.
    GHUIDragDropFlags      DragDropSourceFlags;
    int                     DragDropSourceFrameCount;
    int                     DragDropMouseButton;
    GHUIPayload            DragDropPayload;
    GHRect                  DragDropTargetRect;                 // Store rectangle of current target candidate (we favor small targets when overlapping)
    GHRect                  DragDropTargetClipRect;             // Store ClipRect at the time of item's drawing
    GHUIID                 DragDropTargetId;
    GHUIDragDropFlags      DragDropAcceptFlags;
    float                   DragDropAcceptIdCurrRectSurface;    // Target item surface (we resolve overlapping targets by prioritizing the smaller surface)
    GHUIID                 DragDropAcceptIdCurr;               // Target item id (set at the time of accepting the payload)
    GHUIID                 DragDropAcceptIdPrev;               // Target item id from previous frame (we need to store this to allow for overlapping drag and drop targets)
    int                     DragDropAcceptFrameCount;           // Last time a target expressed a desire to accept the source
    GHUIID                 DragDropHoldJustPressedId;          // Set when holding a payload just made ButtonBehavior() return a press.
    GHVector<unsigned char> DragDropPayloadBufHeap;             // We don't expose the GHVector<> directly, GHUIPayload only holds pointer+size
    unsigned char           DragDropPayloadBufLocal[16];        // Local buffer for small payloads

    // Clipper
    int                             ClipperTempDataStacked;
    GHVector<GHUIListClipperData>  ClipperTempData;

    // Tables
    GHUITable*                     CurrentTable;
    int                             TablesTempDataStacked;      // Temporary table data size (because we leave previous instances undestructed, we generally don't use TablesTempData.Size)
    GHVector<GHUITableTempData>    TablesTempData;             // Temporary table data (buffers reused/shared across instances, support nesting)
    GHPool<GHUITable>              Tables;                     // Persistent table data
    GHVector<float>                 TablesLastTimeActive;       // Last used timestamp of each tables (SOA, for efficient GC)
    GHVector<GHDrawChannel>         DrawChannelsTempMergeBuffer;

    // Tab bars
    GHUITabBar*                    CurrentTabBar;
    GHPool<GHUITabBar>             TabBars;
    GHVector<GHUIPtrOrIndex>       CurrentTabBarStack;
    GHVector<GHUIShrinkWidthItem>  ShrinkWidthBuffer;

    // Hover Delay system
    GHUIID                 HoverItemDelayId;
    GHUIID                 HoverItemDelayIdPreviousFrame;
    float                   HoverItemDelayTimer;                // Currently used by IsItemHovered()
    float                   HoverItemDelayClearTimer;           // Currently used by IsItemHovered(): grace time before g.TooltipHoverTimer gets cleared.
    GHUIID                 HoverItemUnlockedStationaryId;      // Mouse has once been stationary on this item. Only reset after departing the item.
    GHUIID                 HoverFormUnlockedStationaryId;    // Mouse has once been stationary on this form. Only reset after departing the form.

    // Mouse state
    GHUIMouseCursor        MouseCursor;
    float                   MouseStationaryTimer;               // Time the mouse has been stationary (with some loose heuristic)
    GHVec2                  MouseLastValidPos;

    // Widget state
    GHUIInputTextState     InputTextState;
    GHUIInputTextDeactivatedState InputTextDeactivatedState;
    GHFont                  InputTextPasswordFont;
    GHUIID                 TempInputId;                        // Temporary text input when CTRL+clicking on a slider, etc.
    GHUIColorEditFlags     ColorEditOptions;                   // Store user options for color edit widgets
    GHUIID                 ColorEditCurrentID;                 // Set temporarily while inside of the parent-most ColorEdit4/ColorPicker4 (because they call each others).
    GHUIID                 ColorEditSavedID;                   // ID we are saving/restoring HS for
    float                   ColorEditSavedHue;                  // Backup of last Hue associated to LastColor, so we can restore Hue in lossy RGB<>HSV round trips
    float                   ColorEditSavedSat;                  // Backup of last Saturation associated to LastColor, so we can restore Saturation in lossy RGB<>HSV round trips
    GHU32                   ColorEditSavedColor;                // RGB value with alpha set to 0.
    GHVec4                  ColorPickerRef;                     // Initial/reference color at the time of opening the color picker.
    GHUIComboPreviewData   ComboPreviewData;
    GHRect                  FormResizeBorderExpectedRect;     // Expected border rect, switch to relative edit if moving
    bool                    FormResizeRelativeMode;
    float                   SliderGrabClickOffset;
    float                   SliderCurrentAccum;                 // Accumulated slider delta when using navigation controls.
    bool                    SliderCurrentAccumDirty;            // Has the accumulated slider delta changed since last time we tried to apply it?
    bool                    DragCurrentAccumDirty;
    float                   DragCurrentAccum;                   // Accumulator for dragging modification. Always high-precision, not rounded by end-user precision settings
    float                   DragSpeedDefaultRatio;              // If speed == 0.0f, uses (max-min) * DragSpeedDefaultRatio
    float                   ScrollbarClickDeltaToGrabCenter;    // Distance between mouse and center of grab box, normalized in parent space. Use storage?
    float                   DisabledAlphaBackup;                // Backup for style.Alpha for BeginDisabled()
    short                   DisabledStackSize;
    short                   LockMarkEdited;
    short                   TooltipOverrideCount;
    GHVector<char>          ClipboardHandlerData;               // If no custom clipboard handler is defined
    GHVector<GHUIID>       MenusIdSubmittedThisFrame;          // A list of menu IDs that were rendered at least once
    GHUITypingSelectState  TypingSelectState;                  // State for GetTypingSelectRequest()

    // Platform support
    GHUIPlatformImeData    PlatformImeData;                    // Data updated by current frame
    GHUIPlatformImeData    PlatformImeDataPrev;                // Previous frame data (when changing we will call io.SetPlatformImeDataFn

    // Settings
    bool                    SettingsLoaded;
    float                   SettingsDirtyTimer;                 // Save .ini Settings to memory when time reaches zero
    GHUITextBuffer         SettingsIniData;                    // In memory .ini settings
    GHVector<GHUISettingsHandler>      SettingsHandlers;       // List of .ini settings handlers
    GHChunkStream<GHUIFormSettings>  SettingsForms;        // GHUIForm .ini settings entries
    GHChunkStream<GHUITableSettings>   SettingsTables;         // GHUITable .ini settings entries
    GHVector<GHUIContextHook>          Hooks;                  // Hooks for extensions (e.g. test engine)
    GHUIID                             HookIdNext;             // Next available HookId

    // Localization
    const char*             LocalizationTable[GHUILocKey_COUNT];

    // Capture/Logging
    bool                    LogEnabled;                         // Currently capturing
    GHUILogType            LogType;                            // Capture target
    GHFileHandle            LogFile;                            // If != NULL log to stdout/ file
    GHUITextBuffer         LogBuffer;                          // Accumulation buffer when log to clipboard. This is pointer so our GGHUI static constructor doesn't call heap allocators.
    const char*             LogNextPrefix;
    const char*             LogNextSuffix;
    float                   LogLinePosY;
    bool                    LogLineFirstItem;
    int                     LogDepthRef;
    int                     LogDepthToExpand;
    int                     LogDepthToExpandDefault;            // Default/stored value for LogDepthMaxExpand if not specified in the LogXXX function call.

    // Debug Tools
    GHUIDebugLogFlags      DebugLogFlags;
    GHUITextBuffer         DebugLogBuf;
    GHUITextIndex          DebugLogIndex;
    GHU8                    DebugLogClipperAutoDisableFrames;
    GHU8                    DebugLocateFrames;                  // For DebugLocateItemOnHover(). This is used together with DebugLocateId which is in a hot/cached spot above.
    GHS8                    DebugBeginReturnValueCullDepth;     // Cycle between 0..9 then wrap around.
    bool                    DebugItemPickerActive;              // Item picker is active (started with DebugStartItemPicker())
    GHU8                    DebugItemPickerMouseButton;
    GHUIID                 DebugItemPickerBreakId;             // Will call GH_DEBUG_BREAK() when encountering this ID
    GHUIMetricsConfig      DebugMetricsConfig;
    GHUIIDStackTool        DebugIDStackTool;
    GHUIDebugAllocInfo     DebugAllocInfo;

    // Misc
    float                   FramerateSecPerFrame[60];           // Calculate estimate of framerate for user over the last 60 frames..
    int                     FramerateSecPerFrameIdx;
    int                     FramerateSecPerFrameCount;
    float                   FramerateSecPerFrameAccum;
    int                     WantCaptureMouseNextFrame;          // Explicit capture override via SetNextFrameWantCaptureMouse()/SetNextFrameWantCaptureKeyboard(). Default to -1.
    int                     WantCaptureKeyboardNextFrame;       // "
    int                     WantTextInputNextFrame;
    GHVector<char>          TempBuffer;                         // Temporary text buffer

    GHUIContext(GHFontAtlas* shared_font_atlas)
    {
        IO.Ctx = this;
        InputTextState.Ctx = this;

        Initialized = false;
        FontAtlasOwnedByContext = shared_font_atlas ? false : true;
        Font = NULL;
        FontSize = FontBaseSize = 0.0f;
        IO.Fonts = shared_font_atlas ? shared_font_atlas : GH_NEW(GHFontAtlas)();
        Time = 0.0f;
        FrameCount = 0;
        FrameCountEnded = FrameCountRendered = -1;
        WithinFrameScope = WithinFrameScopeWithImplicitForm = WithinEndChild = false;
        GcCompactAll = false;
        TestEngineHookItems = false;
        TestEngine = NULL;

        InputEventsNextMouseSource = GHUIMouseSource_Mouse;
        InputEventsNextEventId = 1;

        FormsActiveCount = 0;
        CurrentForm = NULL;
        HoveredForm = NULL;
        HoveredFormUnderMovingForm = NULL;
        MovingForm = NULL;
        WheelingForm = NULL;
        WheelingFormStartFrame = WheelingFormScrolledFrame = -1;
        WheelingFormReleaseTimer = 0.0f;

        DebugHookIdInfo = 0;
        HoveredId = HoveredIdPreviousFrame = 0;
        HoveredIdAllowOverlap = false;
        HoveredIdDisabled = false;
        HoveredIdTimer = HoveredIdNotActiveTimer = 0.0f;
        ActiveId = 0;
        ActiveIdIsAlive = 0;
        ActiveIdTimer = 0.0f;
        ActiveIdIsJustActivated = false;
        ActiveIdAllowOverlap = false;
        ActiveIdNoClearOnFocusLoss = false;
        ActiveIdHasBeenPressedBefore = false;
        ActiveIdHasBeenEditedBefore = false;
        ActiveIdHasBeenEditedThisFrame = false;
        ActiveIdClickOffset = GHVec2(-1, -1);
        ActiveIdForm = NULL;
        ActiveIdSource = GHUIInputSource_None;
        ActiveIdMouseButton = -1;
        ActiveIdPreviousFrame = 0;
        ActiveIdPreviousFrameIsAlive = false;
        ActiveIdPreviousFrameHasBeenEditedBefore = false;
        ActiveIdPreviousFrameForm = NULL;
        LastActiveId = 0;
        LastActiveIdTimer = 0.0f;

        ActiveIdUsingNavDirMask = 0x00;
        ActiveIdUsingAllKeyboardKeys = false;
#ifndef GHUI_DISABLE_OBSOLETE_KEYIO
        ActiveIdUsingNavInputMask = 0x00;
#endif

        CurrentFocusScopeId = 0;
        CurrentItemFlags = GHUIItemFlags_None;
        DebugShowGroupRects = false;
        BeginMenuCount = 0;

        NavForm = NULL;
        NavId = NavFocusScopeId = NavActivateId = NavActivateDownId = NavActivatePressedId = 0;
        NavJustMovedToId = NavJustMovedToFocusScopeId = NavNextActivateId = 0;
        NavActivateFlags = NavNextActivateFlags = GHUIActivateFlags_None;
        NavJustMovedToKeyMods = GHUIMod_None;
        NavInputSource = GHUIInputSource_Keyboard;
        NavLayer = GHUINavLayer_Main;
        NavLastValidSelectionUserData = GHUISelectionUserData_Invalid;
        NavIdIsAlive = false;
        NavMousePosDirty = false;
        NavDisableHighlight = true;
        NavDisableMouseHover = false;
        NavAnyRequest = false;
        NavInitRequest = false;
        NavInitRequestFromMove = false;
        NavMoveSubmitted = false;
        NavMoveScoringItems = false;
        NavMoveForwardToNextFrame = false;
        NavMoveFlags = GHUINavMoveFlags_None;
        NavMoveScrollFlags = GHUIScrollFlags_None;
        NavMoveKeyMods = GHUIMod_None;
        NavMoveDir = NavMoveDirForDebug = NavMoveClipDir = GHUIDir_None;
        NavScoringDebugCount = 0;
        NavTabbingDir = 0;
        NavTabbingCounter = 0;

        ConfigNavFormingKeyNext = GHUIMod_Ctrl | GHUIKey_Tab;
        ConfigNavFormingKeyPrev = GHUIMod_Ctrl | GHUIMod_Shift | GHUIKey_Tab;
        NavFormingTarget = NavFormingTargetAnim = NavFormingListForm = NULL;
        NavFormingTimer = NavFormingHighlightAlpha = 0.0f;
        NavFormingToggleLayer = false;

        DimBgRatio = 0.0f;

        DragDropActive = DragDropWithinSource = DragDropWithinTarget = false;
        DragDropSourceFlags = GHUIDragDropFlags_None;
        DragDropSourceFrameCount = -1;
        DragDropMouseButton = -1;
        DragDropTargetId = 0;
        DragDropAcceptFlags = GHUIDragDropFlags_None;
        DragDropAcceptIdCurrRectSurface = 0.0f;
        DragDropAcceptIdPrev = DragDropAcceptIdCurr = 0;
        DragDropAcceptFrameCount = -1;
        DragDropHoldJustPressedId = 0;
        memset(DragDropPayloadBufLocal, 0, sizeof(DragDropPayloadBufLocal));

        ClipperTempDataStacked = 0;

        CurrentTable = NULL;
        TablesTempDataStacked = 0;
        CurrentTabBar = NULL;

        HoverItemDelayId = HoverItemDelayIdPreviousFrame = HoverItemUnlockedStationaryId = HoverFormUnlockedStationaryId = 0;
        HoverItemDelayTimer = HoverItemDelayClearTimer = 0.0f;

        MouseCursor = GHUIMouseCursor_Arrow;
        MouseStationaryTimer = 0.0f;

        TempInputId = 0;
        ColorEditOptions = GHUIColorEditFlags_DefaultOptions_;
        ColorEditCurrentID = ColorEditSavedID = 0;
        ColorEditSavedHue = ColorEditSavedSat = 0.0f;
        ColorEditSavedColor = 0;
        FormResizeRelativeMode = false;
        SliderGrabClickOffset = 0.0f;
        SliderCurrentAccum = 0.0f;
        SliderCurrentAccumDirty = false;
        DragCurrentAccumDirty = false;
        DragCurrentAccum = 0.0f;
        DragSpeedDefaultRatio = 1.0f / 100.0f;
        ScrollbarClickDeltaToGrabCenter = 0.0f;
        DisabledAlphaBackup = 0.0f;
        DisabledStackSize = 0;
        LockMarkEdited = 0;
        TooltipOverrideCount = 0;

        PlatformImeData.InputPos = GHVec2(0.0f, 0.0f);
        PlatformImeDataPrev.InputPos = GHVec2(-1.0f, -1.0f); // Different to ensure initial submission

        SettingsLoaded = false;
        SettingsDirtyTimer = 0.0f;
        HookIdNext = 0;

        memset(LocalizationTable, 0, sizeof(LocalizationTable));

        LogEnabled = false;
        LogType = GHUILogType_None;
        LogNextPrefix = LogNextSuffix = NULL;
        LogFile = NULL;
        LogLinePosY = FLT_MAX;
        LogLineFirstItem = false;
        LogDepthRef = 0;
        LogDepthToExpand = LogDepthToExpandDefault = 2;

        DebugLogFlags = GHUIDebugLogFlags_OutputToTTY;
        DebugLocateId = 0;
        DebugLogClipperAutoDisableFrames = 0;
        DebugLocateFrames = 0;
        DebugBeginReturnValueCullDepth = -1;
        DebugItemPickerActive = false;
        DebugItemPickerMouseButton = GHUIMouseButton_Left;
        DebugItemPickerBreakId = 0;

        memset(FramerateSecPerFrame, 0, sizeof(FramerateSecPerFrame));
        FramerateSecPerFrameIdx = FramerateSecPerFrameCount = 0;
        FramerateSecPerFrameAccum = 0.0f;
        WantCaptureMouseNextFrame = WantCaptureKeyboardNextFrame = WantTextInputNextFrame = -1;
    }
};

//-----------------------------------------------------------------------------
// [SECTION] GHUIFormTempData, GHUIForm
//-----------------------------------------------------------------------------

// Transient per-form data, reset at the beginning of the frame. This used to be called GHUIDrawContext, hence the DC variable name in GHUIForm.
// (That's theory, in practice the delimitation between GHUIForm and GHUIFormTempData is quite tenuous and could be reconsidered..)
// (This doesn't need a constructor because we zero-clear it as part of GHUIForm and all frame-temporary data are setup on Begin)
struct GHUI_API GHUIFormTempData
{
    // Layout
    GHVec2                  CursorPos;              // Current emitting position, in absolute coordinates.
    GHVec2                  CursorPosPrevLine;
    GHVec2                  CursorStartPos;         // Initial position after Begin(), generally ~ form position + FormPadding.
    GHVec2                  CursorMaxPos;           // Used to implicitly calculate ContentSize at the beginning of next frame, for scrolling range and auto-resize. Always growing during the frame.
    GHVec2                  IdealMaxPos;            // Used to implicitly calculate ContentSizeIdeal at the beginning of next frame, for auto-resize only. Always growing during the frame.
    GHVec2                  CurrLineSize;
    GHVec2                  PrevLineSize;
    float                   CurrLineTextBaseOffset; // Baseline offset (0.0f by default on a new line, generally == style.FramePadding.y when a framed item has been added).
    float                   PrevLineTextBaseOffset;
    bool                    IsSameLine;
    bool                    IsSetPos;
    GHVec1                  Indent;                 // Indentation / start position from left of form (increased by TreePush/TreePop, etc.)
    GHVec1                  ColumnsOffset;          // Offset to the current column (if ColumnsCurrent > 0). FIXME: This and the above should be a stack to allow use cases like Tree->Column->Tree. Need revamp columns API.
    GHVec1                  GroupOffset;
    GHVec2                  CursorStartPosLossyness;// Record the loss of precision of CursorStartPos due to really large scrolling amount. This is used by clipper to compensate and fix the most common use case of large scroll area.

    // Keyboard/Gamepad navigation
    GHUINavLayer           NavLayerCurrent;        // Current layer, 0..31 (we currently only use 0..1)
    short                   NavLayersActiveMask;    // Which layers have been written to (result from previous frame)
    short                   NavLayersActiveMaskNext;// Which layers have been written to (accumulator for current frame)
    bool                    NavIsScrollPushableX;   // Set when current work location may be scrolled horizontally when moving left / right. This is generally always true UNLESS within a column.
    bool                    NavHideHighlightOneFrame;
    bool                    NavFormHasScrollY;    // Set per form when scrolling can be used (== ScrollMax.y > 0.0f)

    // Miscellaneous
    bool                    MenuBarAppending;       // FIXME: Remove this
    GHVec2                  MenuBarOffset;          // MenuBarOffset.x is sort of equivalent of a per-layer CursorPos.x, saved/restored as we switch to the menu bar. The only situation when MenuBarOffset.y is > 0 if when (SafeAreaPadding.y > FramePadding.y), often used on TVs.
    GHUIMenuColumns        MenuColumns;            // Simplified columns storage for menu items measurement
    int                     TreeDepth;              // Current tree depth.
    GHU32                   TreeJumpToParentOnPopMask; // Store a copy of !g.NavIdIsAlive for TreeDepth 0..31.. Could be turned into a GHU64 if necessary.
    GHVector<GHUIForm*>  ChildForms;
    GHUIStorage*           StateStorage;           // Current persistent per-form storage (store e.g. tree node open/close state)
    GHUIOldColumns*        CurrentColumns;         // Current columns set
    int                     CurrentTableIdx;        // Current table index (into g.Tables)
    GHUILayoutType         LayoutType;
    GHUILayoutType         ParentLayoutType;       // Layout type of parent form at the time of Begin()

    // Local parameters stacks
    // We store the current settings outside of the vectors to increase memory locality (reduce cache misses). The vectors are rarely modified. Also it allows us to not heap allocate for short-lived forms which are not using those settings.
    float                   ItemWidth;              // Current item width (>0.0: width in pixels, <0.0: align xx pixels to the right of form).
    float                   TextWrapPos;            // Current text wrap pos.
    GHVector<float>         ItemWidthStack;         // Store item widths to restore (attention: .back() is not == ItemWidth)
    GHVector<float>         TextWrapPosStack;       // Store text wrap pos to restore (attention: .back() is not == TextWrapPos)
};

// Storage for one form
struct GHUI_API GHUIForm
{
    GHUIContext*           Ctx;                                // Parent UI context (needs to be set explicitly by parent).
    char*                   Name;                               // Form name, owned by the form.
    char*                   StrID;                              // String ID.
    GHUIID                 ID;                                 // == GHHashStr(Name)
    GHUIFormFlags        Flags;                              // See enum GHUIFormFlags_
    GHUIChildFlags         ChildFlags;                         // Set when form is a child form. See enum GHUIChildFlags_
    GHUIViewportP*         Viewport;                           // Always set in Begin(). Inactive forms may have a NULL value here if their viewport was discarded.
    GHVec2                  Pos;                                // Position (always rounded-up to nearest pixel)
    GHVec2                  Size;                               // Current size (==SizeFull or collapsed title bar size)
    GHVec2                  SizeFull;                           // Size when non collapsed
    GHVec2                  ContentSize;                        // Size of contents/scrollable client area (calculated from the extents reach of the cursor) from previous frame. Does not include form decoration or form padding.
    GHVec2                  ContentSizeIdeal;
    GHVec2                  ContentSizeExplicit;                // Size of contents/scrollable client area explicitly request by the user via SetNextFormContentSize().
    GHVec2                  FormPadding;                      // Form padding at the time of Begin().
    float                   FormRounding;                     // Form rounding at the time of Begin(). May be clamped lower to avoid rendering artifacts with title bar, menu bar etc.
    float                   FormBorderSize;                   // Form border size at the time of Begin().
    float                   DecoOuterSizeX1, DecoOuterSizeY1;   // Left/Up offsets. Sum of non-scrolling outer decorations (X1 generally == 0.0f. Y1 generally = TitleBarHeight + MenuBarHeight). Locked during Begin().
    float                   DecoOuterSizeX2, DecoOuterSizeY2;   // Right/Down offsets (X2 generally == ScrollbarSize.x, Y2 == ScrollbarSizes.y).
    float                   DecoInnerSizeX1, DecoInnerSizeY1;   // Applied AFTER/OVER InnerRect. Specialized for Tables as they use specialized form of clipping and frozen rows/columns are inside InnerRect (and not part of regular decoration sizes).
    int                     NameBufLen;                         // Size of buffer storing Name. May be larger than strlen(Name)!
    int                     StrIDBufLen;                        // Size of buffer storing Name. May be larger than strlen(Name)!
    GHUIID                 MoveId;                             // == form->GetID("#MOVE")
    GHUIID                 ChildId;                            // ID of corresponding item in parent form (for navigation to return from child form to parent form)
    GHVec2                  Scroll;
    GHVec2                  ScrollMax;
    GHVec2                  ScrollTarget;                       // target scroll position. stored as cursor position with scrolling canceled out, so the highest point is always 0.0f. (FLT_MAX for no change)
    GHVec2                  ScrollTargetCenterRatio;            // 0.0f = scroll so that target position is at top, 0.5f = scroll so that target position is centered
    GHVec2                  ScrollTargetEdgeSnapDist;           // 0.0f = no snapping, >0.0f snapping threshold
    GHVec2                  ScrollbarSizes;                     // Size taken by each scrollbars on their smaller axis. Pay attention! ScrollbarSizes.x == width of the vertical scrollbar, ScrollbarSizes.y = height of the horizontal scrollbar.
    bool                    ScrollbarX, ScrollbarY;             // Are scrollbars visible?
    bool                    Active;                             // Set to true on Begin(), unless Collapsed
    bool                    WasActive;
    bool                    WriteAccessed;                      // Set to true when any widget access the current form
    bool                    Collapsed;                          // Set when collapsing form to become only title-bar
    bool                    WantCollapseToggle;
    bool                    SkipItems;                          // Set when items can safely be all clipped (e.g. form not visible or collapsed)
    bool                    Appearing;                          // Set during the frame where the form is appearing (or re-appearing)
    bool                    Hidden;                             // Do not display (== HiddenFrames*** > 0)
    bool                    IsFallbackForm;                   // Set on the "Debug##Default" form.
    bool                    IsExplicitChild;                    // Set when passed _ChildForm, left to false by BeginDocked()
    bool                    HasCloseButton;                     // Set when the form has a close button (p_open != NULL)
    signed char             ResizeBorderHovered;                // Current border being hovered for resize (-1: none, otherwise 0-3)
    signed char             ResizeBorderHeld;                   // Current border being held for resize (-1: none, otherwise 0-3)
    short                   BeginCount;                         // Number of Begin() during the current frame (generally 0 or 1, 1+ if appending via multiple Begin/End pairs)
    short                   BeginCountPreviousFrame;            // Number of Begin() during the previous frame
    short                   BeginOrderWithinParent;             // Begin() order within immediate parent form, if we are a child form. Otherwise 0.
    short                   BeginOrderWithinContext;            // Begin() order within entire ghui context. This is mostly used for debugging submission order related issues.
    short                   FocusOrder;                         // Order within FormsFocusOrder[], altered when forms are focused.
    GHUIID                 PopupId;                            // ID in the popup stack when this form is used as a popup/menu (because we use generic Name/ID for recycling)
    GHS8                    AutoFitFramesX, AutoFitFramesY;
    bool                    AutoFitOnlyGrows;
    GHUIDir                AutoPosLastDirection;
    GHS8                    HiddenFramesCanSkipItems;           // Hide the form for N frames
    GHS8                    HiddenFramesCannotSkipItems;        // Hide the form for N frames while allowing items to be submitted so we can measure their size
    GHS8                    HiddenFramesForRenderOnly;          // Hide the form until frame N at Render() time only
    GHS8                    DisableInputsFrames;                // Disable form interactions for N frames
    GHUICond               SetFormPosAllowFlags : 8;         // store acceptable condition flags for SetNextFormPos() use.
    GHUICond               SetFormSizeAllowFlags : 8;        // store acceptable condition flags for SetNextFormSize() use.
    GHUICond               SetFormCollapsedAllowFlags : 8;   // store acceptable condition flags for SetNextFormCollapsed() use.
    GHVec2                  SetFormPosVal;                    // store form position when using a non-zero Pivot (position set needs to be processed when we know the form size)
    GHVec2                  SetFormPosPivot;                  // store form pivot for positioning. GHVec2(0, 0) when positioning from top-left corner; GHVec2(0.5f, 0.5f) for centering; GHVec2(1, 1) for bottom right.

    GHVector<GHUIID>       IDStack;                            // ID stack. ID are hashes seeded with the value at the top of the stack. (In theory this should be in the TempData structure)
    GHUIFormTempData     DC;                                 // Temporary per-form data, reset at the beginning of the frame. This used to be called GHUIDrawContext, hence the "DC" variable name.

    // The best way to understand what those rectangles are is to use the 'Metrics->Tools->Show Forms Rectangles' viewer.
    // The main 'OuterRect', omitted as a field, is form->Rect().
    GHRect                  OuterRectClipped;                   // == Form->Rect() just after setup in Begin(). == form->Rect() for root form.
    GHRect                  InnerRect;                          // Inner rectangle (omit title bar, menu bar, scroll bar)
    GHRect                  InnerClipRect;                      // == InnerRect shrunk by FormPadding*0.5f on each side, clipped within viewport or parent clip rect.
    GHRect                  WorkRect;                           // Initially covers the whole scrolling region. Reduced by containers e.g columns/tables when active. Shrunk by FormPadding*1.0f on each side. This is meant to replace ContentRegionRect over time (from 1.71+ onward).
    GHRect                  ParentWorkRect;                     // Backup of WorkRect before entering a container such as columns/tables. Used by e.g. SpanAllColumns functions to easily access. Stacked containers are responsible for maintaining this. // FIXME-WORKRECT: Could be a stack?
    GHRect                  ClipRect;                           // Current clipping/scissoring rectangle, evolve as we are using PushClipRect(), etc. == DrawList->clip_rect_stack.back().
    GHRect                  ContentRegionRect;                  // FIXME: This is currently confusing/misleading. It is essentially WorkRect but not handling of scrolling. We currently rely on it as right/bottom aligned sizing operation need some size to rely on.
    GHVec2ih                HitTestHoleSize;                    // Define an optional rectangular hole where mouse will pass-through the form.
    GHVec2ih                HitTestHoleOffset;

    int                     LastFrameActive;                    // Last frame number the form was Active.
    float                   LastTimeActive;                     // Last timestamp the form was Active (using float as we don't need high precision there)
    float                   ItemWidthDefault;
    GHUIStorage            StateStorage;
    GHVector<GHUIOldColumns> ColumnsStorage;
    float                   FontFormScale;                    // User scale multiplier per-form, via SetFormFontScale()
    int                     SettingsOffset;                     // Offset into SettingsForms[] (offsets are always valid as we only grow the array from the back)

    GHDrawList*             DrawList;                           // == &DrawListInst (for backward compatibility reason with code using ghui_internal.h we keep this a pointer)
    GHDrawList              DrawListInst;
    GHUIForm*            ParentForm;                       // If we are a child _or_ popup _or_ docked form, this is pointing to our parent. Otherwise NULL.
    GHUIForm*            ParentFormInBeginStack;
    GHUIForm*            RootForm;                         // Point to ourself or first ancestor that is not a child form. Doesn't cross through popups/dock nodes.
    GHUIForm*            RootFormPopupTree;                // Point to ourself or first ancestor that is not a child form. Cross through popups parent<>child.
    GHUIForm*            RootFormForTitleBarHighlight;     // Point to ourself or first ancestor which will display TitleBgActive color when this form is active.
    GHUIForm*            RootFormForNav;                   // Point to ourself or first ancestor which doesn't have the NavFlattened flag.

    GHUIForm*            NavLastChildNavForm;              // When going to the menu bar, we remember the child form we came from. (This could probably be made implicit if we kept g.Forms sorted by last focused including child form.)
    GHUIID                 NavLastIds[GHUINavLayer_COUNT];    // Last known NavId for this form, per layer (0/1)
    GHRect                  NavRectRel[GHUINavLayer_COUNT];    // Reference rectangle, in form relative space
    GHVec2                  NavPreferredScoringPosRel[GHUINavLayer_COUNT]; // Preferred X/Y position updated when moving on a given axis, reset to FLT_MAX.
    GHUIID                 NavRootFocusScopeId;                // Focus Scope ID at the time of Begin()

    int                     MemoryDrawListIdxCapacity;          // Backup of last idx/vtx count, so when waking up the form we can preallocate and avoid iterative alloc/copy
    int                     MemoryDrawListVtxCapacity;
    bool                    MemoryCompacted;                    // Set when form extraneous data have been garbage collected

public:
    GHUIForm(GHUIContext* context, const char* name);
    GHUIForm(GHUIContext* context, const char* name, const char* id);
    ~GHUIForm();

    GHUIID     GetID(const char* str, const char* str_end = NULL);
    GHUIID     GetID(const void* ptr);
    GHUIID     GetID(int n);
    GHUIID     GetIDFromRectangle(const GHRect& r_abs);

    // We don't use g.FontSize because the form may be != g.CurrentForm.
    GHRect      Rect() const            { return GHRect(Pos.x, Pos.y, Pos.x + Size.x, Pos.y + Size.y); }
    float       CalcFontSize() const    { GHUIContext& g = *Ctx; float scale = g.FontBaseSize * FontFormScale; if (ParentForm) scale *= ParentForm->FontFormScale; return scale; }
    float       TitleBarHeight() const  { GHUIContext& g = *Ctx; return (Flags & GHUIFormFlags_NoTitleBar) ? 0.0f : CalcFontSize() + g.Style.FramePadding.y * 2.0f; }
    GHRect      TitleBarRect() const    { return GHRect(Pos, GHVec2(Pos.x + SizeFull.x, Pos.y + TitleBarHeight())); }
    float       MenuBarHeight() const   { GHUIContext& g = *Ctx; return (Flags & GHUIFormFlags_MenuBar) ? DC.MenuBarOffset.y + CalcFontSize() + g.Style.FramePadding.y * 2.0f : 0.0f; }
    GHRect      MenuBarRect() const     { float y1 = Pos.y + TitleBarHeight(); return GHRect(Pos.x, y1, Pos.x + SizeFull.x, y1 + MenuBarHeight()); }
};

//-----------------------------------------------------------------------------
// [SECTION] Tab bar, Tab item support
//-----------------------------------------------------------------------------

// Extend GHUITabBarFlags_
enum GHUITabBarFlagsPrivate_
{
    GHUITabBarFlags_DockNode                   = 1 << 20,  // Part of a dock node [we don't use this in the master branch but it facilitate branch syncing to keep this around]
    GHUITabBarFlags_IsFocused                  = 1 << 21,
    GHUITabBarFlags_SaveSettings               = 1 << 22,  // FIXME: Settings are handled by the docking system, this only request the tab bar to mark settings dirty when reordering tabs
};

// Extend GHUITabItemFlags_
enum GHUITabItemFlagsPrivate_
{
    GHUITabItemFlags_SectionMask_              = GHUITabItemFlags_Leading | GHUITabItemFlags_Trailing,
    GHUITabItemFlags_NoCloseButton             = 1 << 20,  // Track whether p_open was set or not (we'll need this info on the next frame to recompute ContentWidth during layout)
    GHUITabItemFlags_Button                    = 1 << 21,  // Used by TabItemButton, change the tab item behavior to mimic a button
};

// Storage for one active tab item (sizeof() 40 bytes)
struct GHUITabItem
{
    GHUIID             ID;
    GHUITabItemFlags   Flags;
    int                 LastFrameVisible;
    int                 LastFrameSelected;      // This allows us to infer an ordered list of the last activated tabs with little maintenance
    float               Offset;                 // Position relative to beginning of tab
    float               Width;                  // Width currently displayed
    float               ContentWidth;           // Width of label, stored during BeginTabItem() call
    float               RequestedWidth;         // Width optionally requested by caller, -1.0f is unused
    GHS32               NameOffset;             // When Form==NULL, offset to name within parent GHUITabBar::TabsNames
    GHS16               BeginOrder;             // BeginTabItem() order, used to re-order tabs after toggling GHUITabBarFlags_Reorderable
    GHS16               IndexDuringLayout;      // Index only used during TabBarLayout(). Tabs gets reordered so 'Tabs[n].IndexDuringLayout == n' but may mismatch during additions.
    bool                WantClose;              // Marked as closed by SetTabItemClosed()

    GHUITabItem()      { memset(this, 0, sizeof(*this)); LastFrameVisible = LastFrameSelected = -1; RequestedWidth = -1.0f; NameOffset = -1; BeginOrder = IndexDuringLayout = -1; }
};

// Storage for a tab bar (sizeof() 152 bytes)
struct GHUI_API GHUITabBar
{
    GHVector<GHUITabItem> Tabs;
    GHUITabBarFlags    Flags;
    GHUIID             ID;                     // Zero for tab-bars used by docking
    GHUIID             SelectedTabId;          // Selected tab/form
    GHUIID             NextSelectedTabId;      // Next selected tab/form. Will also trigger a scrolling animation
    GHUIID             VisibleTabId;           // Can occasionally be != SelectedTabId (e.g. when previewing contents for CTRL+TAB preview)
    int                 CurrFrameVisible;
    int                 PrevFrameVisible;
    GHRect              BarRect;
    float               CurrTabsContentsHeight;
    float               PrevTabsContentsHeight; // Record the height of contents submitted below the tab bar
    float               WidthAllTabs;           // Actual width of all tabs (locked during layout)
    float               WidthAllTabsIdeal;      // Ideal width if all tabs were visible and not clipped
    float               ScrollingAnim;
    float               ScrollingTarget;
    float               ScrollingTargetDistToVisibility;
    float               ScrollingSpeed;
    float               ScrollingRectMinX;
    float               ScrollingRectMaxX;
    float               SeparatorMinX;
    float               SeparatorMaxX;
    GHUIID             ReorderRequestTabId;
    GHS16               ReorderRequestOffset;
    GHS8                BeginCount;
    bool                WantLayout;
    bool                VisibleTabWasSubmitted;
    bool                TabsAddedNew;           // Set to true when a new tab item or button has been added to the tab bar during last frame
    GHS16               TabsActiveCount;        // Number of tabs submitted this frame.
    GHS16               LastTabItemIdx;         // Index of last BeginTabItem() tab for use by EndTabItem()
    float               ItemSpacingY;
    GHVec2              FramePadding;           // style.FramePadding locked at the time of BeginTabBar()
    GHVec2              BackupCursorPos;
    GHUITextBuffer     TabsNames;              // For non-docking tab bar we re-append names in a contiguous buffer.

    GHUITabBar();
};

//-----------------------------------------------------------------------------
// [SECTION] Table support
//-----------------------------------------------------------------------------

#define GH_COL32_DISABLE                GH_COL32(0,0,0,1)   // Special sentinel code which cannot be used as a regular color.
#define GHUI_TABLE_MAX_COLUMNS         512                 // May be further lifted

// Our current column maximum is 64 but we may raise that in the future.
typedef GHS16 GHUITableColumnIdx;
typedef GHU16 GHUITableDrawChannelIdx;

// [Internal] sizeof() ~ 112
// We use the terminology "Enabled" to refer to a column that is not Hidden by user/api.
// We use the terminology "Clipped" to refer to a column that is out of sight because of scrolling/clipping.
// This is in contrast with some user-facing api such as IsItemVisible() / IsRectVisible() which use "Visible" to mean "not clipped".
struct GHUITableColumn
{
    GHUITableColumnFlags   Flags;                          // Flags after some patching (not directly same as provided by user). See GHUITableColumnFlags_
    float                   WidthGiven;                     // Final/actual width visible == (MaxX - MinX), locked in TableUpdateLayout(). May be > WidthRequest to honor minimum width, may be < WidthRequest to honor shrinking columns down in tight space.
    float                   MinX;                           // Absolute positions
    float                   MaxX;
    float                   WidthRequest;                   // Master width absolute value when !(Flags & _WidthStretch). When Stretch this is derived every frame from StretchWeight in TableUpdateLayout()
    float                   WidthAuto;                      // Automatic width
    float                   StretchWeight;                  // Master width weight when (Flags & _WidthStretch). Often around ~1.0f initially.
    float                   InitStretchWeightOrWidth;       // Value passed to TableSetupColumn(). For Width it is a content width (_without padding_).
    GHRect                  ClipRect;                       // Clipping rectangle for the column
    GHUIID                 UserID;                         // Optional, value passed to TableSetupColumn()
    float                   WorkMinX;                       // Contents region min ~(MinX + CellPaddingX + CellSpacingX1) == cursor start position when entering column
    float                   WorkMaxX;                       // Contents region max ~(MaxX - CellPaddingX - CellSpacingX2)
    float                   ItemWidth;                      // Current item width for the column, preserved across rows
    float                   ContentMaxXFrozen;              // Contents maximum position for frozen rows (apart from headers), from which we can infer content width.
    float                   ContentMaxXUnfrozen;
    float                   ContentMaxXHeadersUsed;         // Contents maximum position for headers rows (regardless of freezing). TableHeader() automatically softclip itself + report ideal desired size, to avoid creating extraneous draw calls
    float                   ContentMaxXHeadersIdeal;
    GHS16                   NameOffset;                     // Offset into parent ColumnsNames[]
    GHUITableColumnIdx     DisplayOrder;                   // Index within Table's IndexToDisplayOrder[] (column may be reordered by users)
    GHUITableColumnIdx     IndexWithinEnabledSet;          // Index within enabled/visible set (<= IndexToDisplayOrder)
    GHUITableColumnIdx     PrevEnabledColumn;              // Index of prev enabled/visible column within Columns[], -1 if first enabled/visible column
    GHUITableColumnIdx     NextEnabledColumn;              // Index of next enabled/visible column within Columns[], -1 if last enabled/visible column
    GHUITableColumnIdx     SortOrder;                      // Index of this column within sort specs, -1 if not sorting on this column, 0 for single-sort, may be >0 on multi-sort
    GHUITableDrawChannelIdx DrawChannelCurrent;            // Index within DrawSplitter.Channels[]
    GHUITableDrawChannelIdx DrawChannelFrozen;             // Draw channels for frozen rows (often headers)
    GHUITableDrawChannelIdx DrawChannelUnfrozen;           // Draw channels for unfrozen rows
    bool                    IsEnabled;                      // IsUserEnabled && (Flags & GHUITableColumnFlags_Disabled) == 0
    bool                    IsUserEnabled;                  // Is the column not marked Hidden by the user? (unrelated to being off view, e.g. clipped by scrolling).
    bool                    IsUserEnabledNextFrame;
    bool                    IsVisibleX;                     // Is actually in view (e.g. overlapping the host form clipping rectangle, not scrolled).
    bool                    IsVisibleY;
    bool                    IsRequestOutput;                // Return value for TableSetColumnIndex() / TableNextColumn(): whether we request user to output contents or not.
    bool                    IsSkipItems;                    // Do we want item submissions to this column to be completely ignored (no layout will happen).
    bool                    IsPreserveWidthAuto;
    GHS8                    NavLayerCurrent;                // GHUINavLayer in 1 byte
    GHU8                    AutoFitQueue;                   // Queue of 8 values for the next 8 frames to request auto-fit
    GHU8                    CannotSkipItemsQueue;           // Queue of 8 values for the next 8 frames to disable Clipped/SkipItem
    GHU8                    SortDirection : 2;              // GHUISortDirection_Ascending or GHUISortDirection_Descending
    GHU8                    SortDirectionsAvailCount : 2;   // Number of available sort directions (0 to 3)
    GHU8                    SortDirectionsAvailMask : 4;    // Mask of available sort directions (1-bit each)
    GHU8                    SortDirectionsAvailList;        // Ordered list of available sort directions (2-bits each, total 8-bits)

    GHUITableColumn()
    {
        memset(this, 0, sizeof(*this));
        StretchWeight = WidthRequest = -1.0f;
        NameOffset = -1;
        DisplayOrder = IndexWithinEnabledSet = -1;
        PrevEnabledColumn = NextEnabledColumn = -1;
        SortOrder = -1;
        SortDirection = GHUISortDirection_None;
        DrawChannelCurrent = DrawChannelFrozen = DrawChannelUnfrozen = (GHU8)-1;
    }
};

// Transient cell data stored per row.
// sizeof() ~ 6
struct GHUITableCellData
{
    GHU32                       BgColor;    // Actual color
    GHUITableColumnIdx         Column;     // Column number
};

// Per-instance data that needs preserving across frames (seemingly most others do not need to be preserved aside from debug needs. Does that means they could be moved to GHUITableTempData?)
// sizeof() ~ 24 bytes
struct GHUITableInstanceData
{
    GHUIID                     TableInstanceID;
    float                       LastOuterHeight;            // Outer height from last frame
    float                       LastTopHeadersRowHeight;    // Height of first consecutive header rows from last frame (FIXME: this is used assuming consecutive headers are in same frozen set)
    float                       LastFrozenHeight;           // Height of frozen section from last frame
    int                         HoveredRowLast;             // Index of row which was hovered last frame.
    int                         HoveredRowNext;             // Index of row hovered this frame, set after encountering it.

    GHUITableInstanceData()    { TableInstanceID = 0; LastOuterHeight = LastTopHeadersRowHeight = LastFrozenHeight = 0.0f; HoveredRowLast = HoveredRowNext = -1; }
};

// FIXME-TABLE: more transient data could be stored in a stacked GHUITableTempData: e.g. SortSpecs, incoming RowData
// sizeof() ~ 580 bytes + heap allocs described in TableBeginInitMemory()
struct GHUI_API GHUITable
{
    GHUIID                     ID;
    GHUITableFlags             Flags;
    void*                       RawData;                    // Single allocation to hold Columns[], DisplayOrderToIndex[] and RowCellData[]
    GHUITableTempData*         TempData;                   // Transient data while table is active. Point within g.CurrentTableStack[]
    GHSpan<GHUITableColumn>    Columns;                    // Point within RawData[]
    GHSpan<GHUITableColumnIdx> DisplayOrderToIndex;        // Point within RawData[]. Store display order of columns (when not reordered, the values are 0...Count-1)
    GHSpan<GHUITableCellData>  RowCellData;                // Point within RawData[]. Store cells background requests for current row.
    GHBitArrayPtr               EnabledMaskByDisplayOrder;  // Column DisplayOrder -> IsEnabled map
    GHBitArrayPtr               EnabledMaskByIndex;         // Column Index -> IsEnabled map (== not hidden by user/api) in a format adequate for iterating column without touching cold data
    GHBitArrayPtr               VisibleMaskByIndex;         // Column Index -> IsVisibleX|IsVisibleY map (== not hidden by user/api && not hidden by scrolling/cliprect)
    GHUITableFlags             SettingsLoadedFlags;        // Which data were loaded from the .ini file (e.g. when order is not altered we won't save order)
    int                         SettingsOffset;             // Offset in g.SettingsTables
    int                         LastFrameActive;
    int                         ColumnsCount;               // Number of columns declared in BeginTable()
    int                         CurrentRow;
    int                         CurrentColumn;
    GHS16                       InstanceCurrent;            // Count of BeginTable() calls with same ID in the same frame (generally 0). This is a little bit similar to BeginCount for a form, but multiple table with same ID look are multiple tables, they are just synched.
    GHS16                       InstanceInteracted;         // Mark which instance (generally 0) of the same ID is being interacted with
    float                       RowPosY1;
    float                       RowPosY2;
    float                       RowMinHeight;               // Height submitted to TableNextRow()
    float                       RowCellPaddingY;            // Top and bottom padding. Reloaded during row change.
    float                       RowTextBaseline;
    float                       RowIndentOffsetX;
    GHUITableRowFlags          RowFlags : 16;              // Current row flags, see GHUITableRowFlags_
    GHUITableRowFlags          LastRowFlags : 16;
    int                         RowBgColorCounter;          // Counter for alternating background colors (can be fast-forwarded by e.g clipper), not same as CurrentRow because header rows typically don't increase this.
    GHU32                       RowBgColor[2];              // Background color override for current row.
    GHU32                       BorderColorStrong;
    GHU32                       BorderColorLight;
    float                       BorderX1;
    float                       BorderX2;
    float                       HostIndentX;
    float                       MinColumnWidth;
    float                       OuterPaddingX;
    float                       CellPaddingX;               // Padding from each borders. Locked in BeginTable()/Layout.
    float                       CellSpacingX1;              // Spacing between non-bordered cells. Locked in BeginTable()/Layout.
    float                       CellSpacingX2;
    float                       InnerWidth;                 // User value passed to BeginTable(), see comments at the top of BeginTable() for details.
    float                       ColumnsGivenWidth;          // Sum of current column width
    float                       ColumnsAutoFitWidth;        // Sum of ideal column width in order nothing to be clipped, used for auto-fitting and content width submission in outer form
    float                       ColumnsStretchSumWeights;   // Sum of weight of all enabled stretching columns
    float                       ResizedColumnNextWidth;
    float                       ResizeLockMinContentsX2;    // Lock minimum contents width while resizing down in order to not create feedback loops. But we allow growing the table.
    float                       RefScale;                   // Reference scale to be able to rescale columns on font/dpi changes.
    float                       AngledHeadersHeight;        // Set by TableAngledHeadersRow(), used in TableUpdateLayout()
    float                       AngledHeadersSlope;         // Set by TableAngledHeadersRow(), used in TableUpdateLayout()
    GHRect                      OuterRect;                  // Note: for non-scrolling table, OuterRect.Max.y is often FLT_MAX until EndTable(), unless a height has been specified in BeginTable().
    GHRect                      InnerRect;                  // InnerRect but without decoration. As with OuterRect, for non-scrolling tables, InnerRect.Max.y is
    GHRect                      WorkRect;
    GHRect                      InnerClipRect;
    GHRect                      BgClipRect;                 // We use this to cpu-clip cell background color fill, evolve during the frame as we cross frozen rows boundaries
    GHRect                      Bg0ClipRectForDrawCmd;      // Actual GHDrawCmd clip rect for BG0/1 channel. This tends to be == OuterForm->ClipRect at BeginTable() because output in BG0/BG1 is cpu-clipped
    GHRect                      Bg2ClipRectForDrawCmd;      // Actual GHDrawCmd clip rect for BG2 channel. This tends to be a correct, tight-fit, because output to BG2 are done by widgets relying on regular ClipRect.
    GHRect                      HostClipRect;               // This is used to check if we can eventually merge our columns draw calls into the current draw call of the current form.
    GHRect                      HostBackupInnerClipRect;    // Backup of InnerForm->ClipRect during PushTableBackground()/PopTableBackground()
    GHUIForm*                OuterForm;                // Parent form for the table
    GHUIForm*                InnerForm;                // Form holding the table data (== OuterForm or a child form)
    GHUITextBuffer             ColumnsNames;               // Contiguous buffer holding columns names
    GHDrawListSplitter*         DrawSplitter;               // Shortcut to TempData->DrawSplitter while in table. Isolate draw commands per columns to avoid switching clip rect constantly
    GHUITableInstanceData      InstanceDataFirst;
    GHVector<GHUITableInstanceData>    InstanceDataExtra;  // FIXME-OPT: Using a small-vector pattern would be good.
    GHUITableColumnSortSpecs   SortSpecsSingle;
    GHVector<GHUITableColumnSortSpecs> SortSpecsMulti;     // FIXME-OPT: Using a small-vector pattern would be good.
    GHUITableSortSpecs         SortSpecs;                  // Public facing sorts specs, this is what we return in TableGetSortSpecs()
    GHUITableColumnIdx         SortSpecsCount;
    GHUITableColumnIdx         ColumnsEnabledCount;        // Number of enabled columns (<= ColumnsCount)
    GHUITableColumnIdx         ColumnsEnabledFixedCount;   // Number of enabled columns (<= ColumnsCount)
    GHUITableColumnIdx         DeclColumnsCount;           // Count calls to TableSetupColumn()
    GHUITableColumnIdx         AngledHeadersCount;         // Count columns with angled headers
    GHUITableColumnIdx         HoveredColumnBody;          // Index of column whose visible region is being hovered. Important: == ColumnsCount when hovering empty region after the right-most column!
    GHUITableColumnIdx         HoveredColumnBorder;        // Index of column whose right-border is being hovered (for resizing).
    GHUITableColumnIdx         HighlightColumnHeader;      // Index of column which should be highlighted.
    GHUITableColumnIdx         AutoFitSingleColumn;        // Index of single column requesting auto-fit.
    GHUITableColumnIdx         ResizedColumn;              // Index of column being resized. Reset when InstanceCurrent==0.
    GHUITableColumnIdx         LastResizedColumn;          // Index of column being resized from previous frame.
    GHUITableColumnIdx         HeldHeaderColumn;           // Index of column header being held.
    GHUITableColumnIdx         ReorderColumn;              // Index of column being reordered. (not cleared)
    GHUITableColumnIdx         ReorderColumnDir;           // -1 or +1
    GHUITableColumnIdx         LeftMostEnabledColumn;      // Index of left-most non-hidden column.
    GHUITableColumnIdx         RightMostEnabledColumn;     // Index of right-most non-hidden column.
    GHUITableColumnIdx         LeftMostStretchedColumn;    // Index of left-most stretched column.
    GHUITableColumnIdx         RightMostStretchedColumn;   // Index of right-most stretched column.
    GHUITableColumnIdx         ContextPopupColumn;         // Column right-clicked on, of -1 if opening context menu from a neutral/empty spot
    GHUITableColumnIdx         FreezeRowsRequest;          // Requested frozen rows count
    GHUITableColumnIdx         FreezeRowsCount;            // Actual frozen row count (== FreezeRowsRequest, or == 0 when no scrolling offset)
    GHUITableColumnIdx         FreezeColumnsRequest;       // Requested frozen columns count
    GHUITableColumnIdx         FreezeColumnsCount;         // Actual frozen columns count (== FreezeColumnsRequest, or == 0 when no scrolling offset)
    GHUITableColumnIdx         RowCellDataCurrent;         // Index of current RowCellData[] entry in current row
    GHUITableDrawChannelIdx    DummyDrawChannel;           // Redirect non-visible columns here.
    GHUITableDrawChannelIdx    Bg2DrawChannelCurrent;      // For Selectable() and other widgets drawing across columns after the freezing line. Index within DrawSplitter.Channels[]
    GHUITableDrawChannelIdx    Bg2DrawChannelUnfrozen;
    bool                        IsLayoutLocked;             // Set by TableUpdateLayout() which is called when beginning the first row.
    bool                        IsInsideRow;                // Set when inside TableBeginRow()/TableEndRow().
    bool                        IsInitializing;
    bool                        IsSortSpecsDirty;
    bool                        IsUsingHeaders;             // Set when the first row had the GHUITableRowFlags_Headers flag.
    bool                        IsContextPopupOpen;         // Set when default context menu is open (also see: ContextPopupColumn, InstanceInteracted).
    bool                        DisableDefaultContextMenu;  // Disable default context menu contents. You may submit your own using TableBeginContextMenuPopup()/EndPopup()
    bool                        IsSettingsRequestLoad;
    bool                        IsSettingsDirty;            // Set when table settings have changed and needs to be reported into GHUITableSetttings data.
    bool                        IsDefaultDisplayOrder;      // Set when display order is unchanged from default (DisplayOrder contains 0...Count-1)
    bool                        IsResetAllRequest;
    bool                        IsResetDisplayOrderRequest;
    bool                        IsUnfrozenRows;             // Set when we got past the frozen row.
    bool                        IsDefaultSizingPolicy;      // Set if user didn't explicitly set a sizing policy in BeginTable()
    bool                        IsActiveIdAliveBeforeTable;
    bool                        IsActiveIdInTable;
    bool                        HasScrollbarYCurr;          // Whether ANY instance of this table had a vertical scrollbar during the current frame.
    bool                        HasScrollbarYPrev;          // Whether ANY instance of this table had a vertical scrollbar during the previous.
    bool                        MemoryCompacted;
    bool                        HostSkipItems;              // Backup of InnerForm->SkipItem at the end of BeginTable(), because we will overwrite InnerForm->SkipItem on a per-column basis

    GHUITable()                { memset(this, 0, sizeof(*this)); LastFrameActive = -1; }
    ~GHUITable()               { GH_FREE(RawData); }
};

// Transient data that are only needed between BeginTable() and EndTable(), those buffers are shared (1 per level of stacked table).
// - Accessing those requires chasing an extra pointer so for very frequently used data we leave them in the main table structure.
// - We also leave out of this structure data that tend to be particularly useful for debugging/metrics.
// sizeof() ~ 120 bytes.
struct GHUI_API GHUITableTempData
{
    int                         TableIndex;                 // Index in g.Tables.Buf[] pool
    float                       LastTimeActive;             // Last timestamp this structure was used
    float                       AngledheadersExtraWidth;    // Used in EndTable()

    GHVec2                      UserOuterSize;              // outer_size.x passed to BeginTable()
    GHDrawListSplitter          DrawSplitter;

    GHRect                      HostBackupWorkRect;         // Backup of InnerForm->WorkRect at the end of BeginTable()
    GHRect                      HostBackupParentWorkRect;   // Backup of InnerForm->ParentWorkRect at the end of BeginTable()
    GHVec2                      HostBackupPrevLineSize;     // Backup of InnerForm->DC.PrevLineSize at the end of BeginTable()
    GHVec2                      HostBackupCurrLineSize;     // Backup of InnerForm->DC.CurrLineSize at the end of BeginTable()
    GHVec2                      HostBackupCursorMaxPos;     // Backup of InnerForm->DC.CursorMaxPos at the end of BeginTable()
    GHVec1                      HostBackupColumnsOffset;    // Backup of OuterForm->DC.ColumnsOffset at the end of BeginTable()
    float                       HostBackupItemWidth;        // Backup of OuterForm->DC.ItemWidth at the end of BeginTable()
    int                         HostBackupItemWidthStackSize;//Backup of OuterForm->DC.ItemWidthStack.Size at the end of BeginTable()

    GHUITableTempData()        { memset(this, 0, sizeof(*this)); LastTimeActive = -1.0f; }
};

// sizeof() ~ 12
struct GHUITableColumnSettings
{
    float                   WidthOrWeight;
    GHUIID                 UserID;
    GHUITableColumnIdx     Index;
    GHUITableColumnIdx     DisplayOrder;
    GHUITableColumnIdx     SortOrder;
    GHU8                    SortDirection : 2;
    GHU8                    IsEnabled : 1; // "Visible" in ini file
    GHU8                    IsStretch : 1;

    GHUITableColumnSettings()
    {
        WidthOrWeight = 0.0f;
        UserID = 0;
        Index = -1;
        DisplayOrder = SortOrder = -1;
        SortDirection = GHUISortDirection_None;
        IsEnabled = 1;
        IsStretch = 0;
    }
};

// This is designed to be stored in a single GHChunkStream (1 header followed by N GHUITableColumnSettings, etc.)
struct GHUITableSettings
{
    GHUIID                     ID;                     // Set to 0 to invalidate/delete the setting
    GHUITableFlags             SaveFlags;              // Indicate data we want to save using the Resizable/Reorderable/Sortable/Hideable flags (could be using its own flags..)
    float                       RefScale;               // Reference scale to be able to rescale columns on font/dpi changes.
    GHUITableColumnIdx         ColumnsCount;
    GHUITableColumnIdx         ColumnsCountMax;        // Maximum number of columns this settings instance can store, we can recycle a settings instance with lower number of columns but not higher
    bool                        WantApply;              // Set when loaded from .ini data (to enable merging/loading .ini data into an already running context)

    GHUITableSettings()        { memset(this, 0, sizeof(*this)); }
    GHUITableColumnSettings*   GetColumnSettings()     { return (GHUITableColumnSettings*)(this + 1); }
};

//-----------------------------------------------------------------------------
// [SECTION] GHUI internal API
// No guarantee of forward compatibility here!
//-----------------------------------------------------------------------------

namespace GHUI
{
    // Forms
    // We should always have a CurrentForm in the stack (there is an implicit "Debug" form)
    // If this ever crash because g.CurrentForm is NULL it means that either
    // - GHUI::NewFrame() has never been called, which is illegal.
    // - You are calling GHUI functions after GHUI::EndFrame()/GHUI::Render() and before the next GHUI::NewFrame(), which is also illegal.
    inline    GHUIForm*  GetCurrentFormRead()      { GHUIContext& g = *GGHUI; return g.CurrentForm; }
    inline    GHUIForm*  GetCurrentForm()          { GHUIContext& g = *GGHUI; g.CurrentForm->WriteAccessed = true; return g.CurrentForm; }
    GHUI_API GHUIForm*  FindFormByID(GHUIID id);
    GHUI_API GHUIForm*  FindFormByName(const char* name);
    GHUI_API void          UpdateFormParentAndRootLinks(GHUIForm* form, GHUIFormFlags flags, GHUIForm* parent_form);
    GHUI_API GHVec2        CalcFormNextAutoFitSize(GHUIForm* form);
    GHUI_API bool          IsFormChildOf(GHUIForm* form, GHUIForm* potential_parent, bool popup_hierarchy);
    GHUI_API bool          IsFormWithinBeginStackOf(GHUIForm* form, GHUIForm* potential_parent);
    GHUI_API bool          IsFormAbove(GHUIForm* potential_above, GHUIForm* potential_below);
    GHUI_API bool          IsFormNavFocusable(GHUIForm* form);
    GHUI_API void          SetFormPos(GHUIForm* form, const GHVec2& pos, GHUICond cond = 0);
    GHUI_API void          SetFormSize(GHUIForm* form, const GHVec2& size, GHUICond cond = 0);
    GHUI_API void          SetFormCollapsed(GHUIForm* form, bool collapsed, GHUICond cond = 0);
    GHUI_API void          SetFormHitTestHole(GHUIForm* form, const GHVec2& pos, const GHVec2& size);
    GHUI_API void          SetFormHiddendAndSkipItemsForCurrentFrame(GHUIForm* form);
    inline GHRect           FormRectAbsToRel(GHUIForm* form, const GHRect& r) { GHVec2 off = form->DC.CursorStartPos; return GHRect(r.Min.x - off.x, r.Min.y - off.y, r.Max.x - off.x, r.Max.y - off.y); }
    inline GHRect           FormRectRelToAbs(GHUIForm* form, const GHRect& r) { GHVec2 off = form->DC.CursorStartPos; return GHRect(r.Min.x + off.x, r.Min.y + off.y, r.Max.x + off.x, r.Max.y + off.y); }
    inline GHVec2           FormPosRelToAbs(GHUIForm* form, const GHVec2& p)  { GHVec2 off = form->DC.CursorStartPos; return GHVec2(p.x + off.x, p.y + off.y); }

    // Forms: Display Order and Focus Order
    GHUI_API void          FocusForm(GHUIForm* form, GHUIFocusRequestFlags flags = 0);
    GHUI_API void          FocusTopMostFormUnderOne(GHUIForm* under_this_form, GHUIForm* ignore_form, GHUIViewport* filter_viewport, GHUIFocusRequestFlags flags);
    GHUI_API void          BringFormToFocusFront(GHUIForm* form);
    GHUI_API void          BringFormToDisplayFront(GHUIForm* form);
    GHUI_API void          BringFormToDisplayBack(GHUIForm* form);
    GHUI_API void          BringFormToDisplayBehind(GHUIForm* form, GHUIForm* above_form);
    GHUI_API int           FindFormDisplayIndex(GHUIForm* form);
    GHUI_API GHUIForm*  FindBottomMostVisibleFormWithinBeginStack(GHUIForm* form);

    // Fonts, drawing
    GHUI_API void          SetCurrentFont(GHFont* font);
    inline GHFont*          GetDefaultFont() { GHUIContext& g = *GGHUI; return g.IO.FontDefault ? g.IO.FontDefault : g.IO.Fonts->Fonts[0]; }
    inline GHDrawList*      GetForegroundDrawList(GHUIForm* form) { GH_UNUSED(form); return GetForegroundDrawList(); } // This seemingly unnecessary wrapper simplifies compatibility between the 'master' and 'docking' branches.
    GHUI_API GHDrawList*   GetBackgroundDrawList(GHUIViewport* viewport);                     // get background draw list for the given viewport. this draw list will be the first rendering one. Useful to quickly draw shapes/text behind ghui contents.
    GHUI_API GHDrawList*   GetForegroundDrawList(GHUIViewport* viewport);                     // get foreground draw list for the given viewport. this draw list will be the last rendered one. Useful to quickly draw shapes/text over ghui contents.
    GHUI_API void          AddDrawListToDrawDataEx(GHDrawData* draw_data, GHVector<GHDrawList*>* out_list, GHDrawList* draw_list);

    // Init
    GHUI_API void          Initialize();
    GHUI_API void          Shutdown();    // Since 1.60 this is a _private_ function. You can call DestroyContext() to destroy the context created by CreateContext().

    // NewFrame
    GHUI_API void          UpdateInputEvents(bool trickle_fast_inputs);
    GHUI_API void          UpdateHoveredFormAndCaptureFlags();
    GHUI_API void          StartMouseMovingForm(GHUIForm* form);
    GHUI_API void          UpdateMouseMovingFormNewFrame();
    GHUI_API void          UpdateMouseMovingFormEndFrame();

    // Generic context hooks
    GHUI_API GHUIID       AddContextHook(GHUIContext* context, const GHUIContextHook* hook);
    GHUI_API void          RemoveContextHook(GHUIContext* context, GHUIID hook_to_remove);
    GHUI_API void          CallContextHooks(GHUIContext* context, GHUIContextHookType type);

    // Viewports
    GHUI_API void          SetFormViewport(GHUIForm* form, GHUIViewportP* viewport);

    // Settings
    GHUI_API void                  MarkIniSettingsDirty();
    GHUI_API void                  MarkIniSettingsDirty(GHUIForm* form);
    GHUI_API void                  ClearIniSettings();
    GHUI_API void                  AddSettingsHandler(const GHUISettingsHandler* handler);
    GHUI_API void                  RemoveSettingsHandler(const char* type_name);
    GHUI_API GHUISettingsHandler* FindSettingsHandler(const char* type_name);

    // Settings - Forms
    GHUI_API GHUIFormSettings*  CreateNewFormSettings(const char* name);
    GHUI_API GHUIFormSettings*  FindFormSettingsByID(GHUIID id);
    GHUI_API GHUIFormSettings*  FindFormSettingsByForm(GHUIForm* form);
    GHUI_API void                  ClearFormSettings(const char* name);

    // Localization
    GHUI_API void          LocalizeRegisterEntries(const GHUILocEntry* entries, int count);
    inline const char*      LocalizeGetMsg(GHUILocKey key) { GHUIContext& g = *GGHUI; const char* msg = g.LocalizationTable[key]; return msg ? msg : "*Missing Text*"; }

    // Scrolling
    GHUI_API void          SetScrollX(GHUIForm* form, float scroll_x);
    GHUI_API void          SetScrollY(GHUIForm* form, float scroll_y);
    GHUI_API void          SetScrollFromPosX(GHUIForm* form, float local_x, float center_x_ratio);
    GHUI_API void          SetScrollFromPosY(GHUIForm* form, float local_y, float center_y_ratio);

    // Early work-in-progress API (ScrollToItem() will become public)
    GHUI_API void          ScrollToItem(GHUIScrollFlags flags = 0);
    GHUI_API void          ScrollToRect(GHUIForm* form, const GHRect& rect, GHUIScrollFlags flags = 0);
    GHUI_API GHVec2        ScrollToRectEx(GHUIForm* form, const GHRect& rect, GHUIScrollFlags flags = 0);
//#ifndef GHUI_DISABLE_OBSOLETE_FUNCTIONS
    inline void             ScrollToBringRectIntoView(GHUIForm* form, const GHRect& rect) { ScrollToRect(form, rect, GHUIScrollFlags_KeepVisibleEdgeY); }
//#endif

    // Basic Accessors
    inline GHUIItemStatusFlags GetItemStatusFlags(){ GHUIContext& g = *GGHUI; return g.LastItemData.StatusFlags; }
    inline GHUIItemFlags   GetItemFlags()  { GHUIContext& g = *GGHUI; return g.LastItemData.InFlags; }
    inline GHUIID          GetActiveID()   { GHUIContext& g = *GGHUI; return g.ActiveId; }
    inline GHUIID          GetFocusID()    { GHUIContext& g = *GGHUI; return g.NavId; }
    GHUI_API void          SetActiveID(GHUIID id, GHUIForm* form);
    GHUI_API void          SetFocusID(GHUIID id, GHUIForm* form);
    GHUI_API void          ClearActiveID();
    GHUI_API GHUIID       GetHoveredID();
    GHUI_API void          SetHoveredID(GHUIID id);
    GHUI_API void          KeepAliveID(GHUIID id);
    GHUI_API void          MarkItemEdited(GHUIID id);     // Mark data associated to given item as "edited", used by IsItemDeactivatedAfterEdit() function.
    GHUI_API void          PushOverrideID(GHUIID id);     // Push given value as-is at the top of the ID stack (whereas PushID combines old and new hashes)
    GHUI_API GHUIID       GetIDWithSeed(const char* str_id_begin, const char* str_id_end, GHUIID seed);
    GHUI_API GHUIID       GetIDWithSeed(int n, GHUIID seed);

    // Basic Helpers for widget code
    GHUI_API void          ItemSize(const GHVec2& size, float text_baseline_y = -1.0f);
    inline void             ItemSize(const GHRect& bb, float text_baseline_y = -1.0f) { ItemSize(bb.GetSize(), text_baseline_y); } // FIXME: This is a misleading API since we expect CursorPos to be bb.Min.
    GHUI_API bool          ItemAdd(const GHRect& bb, GHUIID id, const GHRect* nav_bb = NULL, GHUIItemFlags extra_flags = 0);
    GHUI_API bool          ItemHoverable(const GHRect& bb, GHUIID id, GHUIItemFlags item_flags);
    GHUI_API bool          IsFormContentHoverable(GHUIForm* form, GHUIHoveredFlags flags = 0);
    GHUI_API bool          IsClippedEx(const GHRect& bb, GHUIID id);
    GHUI_API void          SetLastItemData(GHUIID item_id, GHUIItemFlags in_flags, GHUIItemStatusFlags status_flags, const GHRect& item_rect);
    GHUI_API GHVec2        CalcItemSize(GHVec2 size, float default_w, float default_h);
    GHUI_API float         CalcWrapWidthForPos(const GHVec2& pos, float wrap_pos_x);
    GHUI_API void          PushMultiItemsWidths(int components, float width_full);
    GHUI_API bool          IsItemToggledSelection();                                   // Was the last item selection toggled? (after Selectable(), TreeNode() etc. We only returns toggle _event_ in order to handle clipping correctly)
    GHUI_API GHVec2        GetContentRegionMaxAbs();
    GHUI_API void          ShrinkWidths(GHUIShrinkWidthItem* items, int count, float width_excess);

    // Parameter stacks (shared)
    GHUI_API void          PushItemFlag(GHUIItemFlags option, bool enabled);
    GHUI_API void          PopItemFlag();
    GHUI_API const GHUIDataVarInfo* GetStyleVarInfo(GHUIStyleVar idx);

    // Logging/Capture
    GHUI_API void          LogBegin(GHUILogType type, int auto_open_depth);           // -> BeginCapture() when we design v2 api, for now stay under the radar by using the old name.
    GHUI_API void          LogToBuffer(int auto_open_depth = -1);                      // Start logging/capturing to internal buffer
    GHUI_API void          LogRenderedText(const GHVec2* ref_pos, const char* text, const char* text_end = NULL);
    GHUI_API void          LogSetNextTextDecoration(const char* prefix, const char* suffix);

    // Popups, Modals, Tooltips
    GHUI_API bool          BeginChildEx(const char* name, GHUIID id, const GHVec2& size_arg, GHUIChildFlags child_flags, GHUIFormFlags form_flags);
    GHUI_API void          OpenPopupEx(GHUIID id, GHUIPopupFlags popup_flags = GHUIPopupFlags_None);
    GHUI_API void          ClosePopupToLevel(int remaining, bool restore_focus_to_form_under_popup);
    GHUI_API void          ClosePopupsOverForm(GHUIForm* ref_form, bool restore_focus_to_form_under_popup);
    GHUI_API void          ClosePopupsExceptModals();
    GHUI_API bool          IsPopupOpen(GHUIID id, GHUIPopupFlags popup_flags);
    GHUI_API bool          BeginPopupEx(GHUIID id, GHUIFormFlags extra_flags);
    GHUI_API bool          BeginTooltipEx(GHUITooltipFlags tooltip_flags, GHUIFormFlags extra_form_flags);
    GHUI_API bool          BeginTooltipHidden();
    GHUI_API GHRect        GetPopupAllowedExtentRect(GHUIForm* form);
    GHUI_API GHUIForm*  GetTopMostPopupModal();
    GHUI_API GHUIForm*  GetTopMostAndVisiblePopupModal();
    GHUI_API GHUIForm*  FindBlockingModal(GHUIForm* form);
    GHUI_API GHVec2        FindBestFormPosForPopup(GHUIForm* form);
    GHUI_API GHVec2        FindBestFormPosForPopupEx(const GHVec2& ref_pos, const GHVec2& size, GHUIDir* last_dir, const GHRect& r_outer, const GHRect& r_avoid, GHUIPopupPositionPolicy policy);

    // Menus
    GHUI_API bool          BeginViewportSideBar(const char* name, GHUIViewport* viewport, GHUIDir dir, float size, GHUIFormFlags form_flags);
    GHUI_API bool          BeginMenuEx(const char* label, const char* icon, bool enabled = true);
    GHUI_API bool          MenuItemEx(const char* label, const char* icon, const char* shortcut = NULL, bool selected = false, bool enabled = true);

    // Combos
    GHUI_API bool          BeginComboPopup(GHUIID popup_id, const GHRect& bb, GHUIComboFlags flags);
    GHUI_API bool          BeginComboPreview();
    GHUI_API void          EndComboPreview();

    // Gamepad/Keyboard Navigation
    GHUI_API void          NavInitForm(GHUIForm* form, bool force_reinit);
    GHUI_API void          NavInitRequestApplyResult();
    GHUI_API bool          NavMoveRequestButNoResultYet();
    GHUI_API void          NavMoveRequestSubmit(GHUIDir move_dir, GHUIDir clip_dir, GHUINavMoveFlags move_flags, GHUIScrollFlags scroll_flags);
    GHUI_API void          NavMoveRequestForward(GHUIDir move_dir, GHUIDir clip_dir, GHUINavMoveFlags move_flags, GHUIScrollFlags scroll_flags);
    GHUI_API void          NavMoveRequestResolveWithLastItem(GHUINavItemData* result);
    GHUI_API void          NavMoveRequestResolveWithPastTreeNode(GHUINavItemData* result, GHUINavTreeNodeData* tree_node_data);
    GHUI_API void          NavMoveRequestCancel();
    GHUI_API void          NavMoveRequestApplyResult();
    GHUI_API void          NavMoveRequestTryWrapping(GHUIForm* form, GHUINavMoveFlags move_flags);
    GHUI_API void          NavClearPreferredPosForAxis(GHUIAxis axis);
    GHUI_API void          NavRestoreHighlightAfterMove();
    GHUI_API void          NavUpdateCurrentFormIsScrollPushableX();
    GHUI_API void          SetNavForm(GHUIForm* form);
    GHUI_API void          SetNavID(GHUIID id, GHUINavLayer nav_layer, GHUIID focus_scope_id, const GHRect& rect_rel);

    // Focus/Activation
    // This should be part of a larger set of API: FocusItem(offset = -1), FocusItemByID(id), ActivateItem(offset = -1), ActivateItemByID(id) etc. which are
    // much harder to design and implement than expected. I have a couple of private branches on this matter but it's not simple. For now implementing the easy ones.
    GHUI_API void          FocusItem();                    // Focus last item (no selection/activation).
    GHUI_API void          ActivateItemByID(GHUIID id);   // Activate an item by ID (button, checkbox, tree node etc.). Activation is queued and processed on the next frame when the item is encountered again.

    // Inputs
    // FIXME: Eventually we should aim to move e.g. IsActiveIdUsingKey() into IsKeyXXX functions.
    inline bool             IsNamedKey(GHUIKey key)                                    { return key >= GHUIKey_NamedKey_BEGIN && key < GHUIKey_NamedKey_END; }
    inline bool             IsNamedKeyOrModKey(GHUIKey key)                            { return (key >= GHUIKey_NamedKey_BEGIN && key < GHUIKey_NamedKey_END) || key == GHUIMod_Ctrl || key == GHUIMod_Shift || key == GHUIMod_Alt || key == GHUIMod_Super || key == GHUIMod_Shortcut; }
    inline bool             IsLegacyKey(GHUIKey key)                                   { return key >= GHUIKey_LegacyNativeKey_BEGIN && key < GHUIKey_LegacyNativeKey_END; }
    inline bool             IsKeyboardKey(GHUIKey key)                                 { return key >= GHUIKey_Keyboard_BEGIN && key < GHUIKey_Keyboard_END; }
    inline bool             IsGamepadKey(GHUIKey key)                                  { return key >= GHUIKey_Gamepad_BEGIN && key < GHUIKey_Gamepad_END; }
    inline bool             IsMouseKey(GHUIKey key)                                    { return key >= GHUIKey_Mouse_BEGIN && key < GHUIKey_Mouse_END; }
    inline bool             IsAliasKey(GHUIKey key)                                    { return key >= GHUIKey_Aliases_BEGIN && key < GHUIKey_Aliases_END; }
    inline GHUIKeyChord    ConvertShortcutMod(GHUIKeyChord key_chord)                 { GHUIContext& g = *GGHUI; GH_ASSERT_PARANOID(key_chord & GHUIMod_Shortcut); return (key_chord & ~GHUIMod_Shortcut) | (g.IO.ConfigMacOSXBehaviors ? GHUIMod_Super : GHUIMod_Ctrl); }
    inline GHUIKey         ConvertSingleModFlagToKey(GHUIContext* ctx, GHUIKey key)
    {
        GHUIContext& g = *ctx;
        if (key == GHUIMod_Ctrl) return GHUIKey_ReservedForModCtrl;
        if (key == GHUIMod_Shift) return GHUIKey_ReservedForModShift;
        if (key == GHUIMod_Alt) return GHUIKey_ReservedForModAlt;
        if (key == GHUIMod_Super) return GHUIKey_ReservedForModSuper;
        if (key == GHUIMod_Shortcut) return (g.IO.ConfigMacOSXBehaviors ? GHUIKey_ReservedForModSuper : GHUIKey_ReservedForModCtrl);
        return key;
    }

    GHUI_API GHUIKeyData* GetKeyData(GHUIContext* ctx, GHUIKey key);
    inline GHUIKeyData*    GetKeyData(GHUIKey key)                                    { GHUIContext& g = *GGHUI; return GetKeyData(&g, key); }
    GHUI_API void          GetKeyChordName(GHUIKeyChord key_chord, char* out_buf, int out_buf_size);
    inline GHUIKey         MouseButtonToKey(GHUIMouseButton button)                   { GH_ASSERT(button >= 0 && button < GHUIMouseButton_COUNT); return (GHUIKey)(GHUIKey_MouseLeft + button); }
    GHUI_API bool          IsMouseDragPastThreshold(GHUIMouseButton button, float lock_threshold = -1.0f);
    GHUI_API GHVec2        GetKeyMagnitude2d(GHUIKey key_left, GHUIKey key_right, GHUIKey key_up, GHUIKey key_down);
    GHUI_API float         GetNavTweakPressedAmount(GHUIAxis axis);
    GHUI_API int           CalcTypematicRepeatAmount(float t0, float t1, float repeat_delay, float repeat_rate);
    GHUI_API void          GetTypematicRepeatRate(GHUIInputFlags flags, float* repeat_delay, float* repeat_rate);
    GHUI_API void          TeleportMousePos(const GHVec2& pos);
    GHUI_API void          SetActiveIdUsingAllKeyboardKeys();
    inline bool             IsActiveIdUsingNavDir(GHUIDir dir)                         { GHUIContext& g = *GGHUI; return (g.ActiveIdUsingNavDirMask & (1 << dir)) != 0; }

    // [EXPERIMENTAL] Low-Level: Key/Input Ownership
    // - The idea is that instead of "eating" a given input, we can link to an owner id.
    // - Ownership is most often claimed as a result of reacting to a press/down event (but occasionally may be claimed ahead).
    // - Input queries can then read input by specifying GHUIKeyOwner_Any (== 0), GHUIKeyOwner_None (== -1) or a custom ID.
    // - Legacy input queries (without specifying an owner or _Any or _None) are equivalent to using GHUIKeyOwner_Any (== 0).
    // - Input ownership is automatically released on the frame after a key is released. Therefore:
    //   - for ownership registration happening as a result of a down/press event, the SetKeyOwner() call may be done once (common case).
    //   - for ownership registration happening ahead of a down/press event, the SetKeyOwner() call needs to be made every frame (happens if e.g. claiming ownership on hover).
    // - SetItemKeyOwner() is a shortcut for common simple case. A custom widget will probably want to call SetKeyOwner() multiple times directly based on its interaction state.
    // - This is marked experimental because not all widgets are fully honoring the Set/Test idioms. We will need to move forward step by step.
    //   Please open a GitHub Issue to submit your usage scenario or if there's a use case you need solved.
    GHUI_API GHUIID           GetKeyOwner(GHUIKey key);
    GHUI_API void              SetKeyOwner(GHUIKey key, GHUIID owner_id, GHUIInputFlags flags = 0);
    GHUI_API void              SetKeyOwnersForKeyChord(GHUIKeyChord key, GHUIID owner_id, GHUIInputFlags flags = 0);
    GHUI_API void              SetItemKeyOwner(GHUIKey key, GHUIInputFlags flags = 0);           // Set key owner to last item if it is hovered or active. Equivalent to 'if (IsItemHovered() || IsItemActive()) { SetKeyOwner(key, GetItemID());'.
    GHUI_API bool              TestKeyOwner(GHUIKey key, GHUIID owner_id);                       // Test that key is either not owned, either owned by 'owner_id'
    inline GHUIKeyOwnerData*   GetKeyOwnerData(GHUIContext* ctx, GHUIKey key)                    { if (key & GHUIMod_Mask_) key = ConvertSingleModFlagToKey(ctx, key); GH_ASSERT(IsNamedKey(key)); return &ctx->KeysOwnerData[key - GHUIKey_NamedKey_BEGIN]; }

    // [EXPERIMENTAL] High-Level: Input Access functions w/ support for Key/Input Ownership
    // - Important: legacy IsKeyPressed(GHUIKey, bool repeat=true) _DEFAULTS_ to repeat, new IsKeyPressed() requires _EXPLICIT_ GHUIInputFlags_Repeat flag.
    // - Expected to be later promoted to public API, the prototypes are designed to replace existing ones (since owner_id can default to Any == 0)
    // - Specifying a value for 'GHUIID owner' will test that EITHER the key is NOT owned (UNLESS locked), EITHER the key is owned by 'owner'.
    //   Legacy functions use GHUIKeyOwner_Any meaning that they typically ignore ownership, unless a call to SetKeyOwner() explicitly used GHUIInputFlags_LockThisFrame or GHUIInputFlags_LockUntilRelease.
    // - Binding generators may want to ignore those for now, or suffix them with Ex() until we decide if this gets moved into public API.
    GHUI_API bool              IsKeyDown(GHUIKey key, GHUIID owner_id);
    GHUI_API bool              IsKeyPressed(GHUIKey key, GHUIID owner_id, GHUIInputFlags flags = 0);    // Important: when transitioning from old to new IsKeyPressed(): old API has "bool repeat = true", so would default to repeat. New API requiress explicit GHUIInputFlags_Repeat.
    GHUI_API bool              IsKeyReleased(GHUIKey key, GHUIID owner_id);
    GHUI_API bool              IsMouseDown(GHUIMouseButton button, GHUIID owner_id);
    GHUI_API bool              IsMouseClicked(GHUIMouseButton button, GHUIID owner_id, GHUIInputFlags flags = 0);
    GHUI_API bool              IsMouseReleased(GHUIMouseButton button, GHUIID owner_id);
    GHUI_API bool              IsMouseDoubleClicked(GHUIMouseButton button, GHUIID owner_id);

    // [EXPERIMENTAL] Shortcut Routing
    // - GHUIKeyChord = a GHUIKey optionally OR-red with GHUIMod_Alt/GHUIMod_Ctrl/GHUIMod_Shift/GHUIMod_Super.
    //     GHUIKey_C                 (accepted by functions taking GHUIKey or GHUIKeyChord)
    //     GHUIKey_C | GHUIMod_Ctrl (accepted by functions taking GHUIKeyChord)
    //   ONLY GHUIMod_XXX values are legal to 'OR' with an GHUIKey. You CANNOT 'OR' two GHUIKey values.
    // - When using one of the routing flags (e.g. GHUIInputFlags_RouteFocused): routes requested ahead of time given a chord (key + modifiers) and a routing policy.
    // - Routes are resolved during NewFrame(): if keyboard modifiers are matching current ones: SetKeyOwner() is called + route is granted for the frame.
    // - Route is granted to a single owner. When multiple requests are made we have policies to select the winning route.
    // - Multiple read sites may use the same owner id and will all get the granted route.
    // - For routing: when owner_id is 0 we use the current Focus Scope ID as a default owner in order to identify our location.
    // - TL;DR;
    //   - IsKeyChordPressed() compares mods + call IsKeyPressed() -> function has no side-effect.
    //   - Shortcut() submits a route then if currently can be routed calls IsKeyChordPressed() -> function has (desirable) side-effects.
    GHUI_API bool              IsKeyChordPressed(GHUIKeyChord key_chord, GHUIID owner_id, GHUIInputFlags flags = 0);
    GHUI_API bool              Shortcut(GHUIKeyChord key_chord, GHUIID owner_id = 0, GHUIInputFlags flags = 0);
    GHUI_API bool              SetShortcutRouting(GHUIKeyChord key_chord, GHUIID owner_id = 0, GHUIInputFlags flags = 0);
    GHUI_API bool              TestShortcutRouting(GHUIKeyChord key_chord, GHUIID owner_id);
    GHUI_API GHUIKeyRoutingData* GetShortcutRoutingData(GHUIKeyChord key_chord);

    // [EXPERIMENTAL] Focus Scope
    // This is generally used to identify a unique input location (for e.g. a selection set)
    // There is one per form (automatically set in Begin), but:
    // - Selection patterns generally need to react (e.g. clear a selection) when landing on one item of the set.
    //   So in order to identify a set multiple lists in same form may each need a focus scope.
    //   If you imagine an hypothetical BeginSelectionGroup()/EndSelectionGroup() api, it would likely call PushFocusScope()/EndFocusScope()
    // - Shortcut routing also use focus scope as a default location identifier if an owner is not provided.
    // We don't use the ID Stack for this as it is common to want them separate.
    GHUI_API void          PushFocusScope(GHUIID id);
    GHUI_API void          PopFocusScope();
    inline GHUIID          GetCurrentFocusScope() { GHUIContext& g = *GGHUI; return g.CurrentFocusScopeId; }   // Focus scope we are outputting into, set by PushFocusScope()

    // Drag and Drop
    GHUI_API bool          IsDragDropActive();
    GHUI_API bool          BeginDragDropTargetCustom(const GHRect& bb, GHUIID id);
    GHUI_API void          ClearDragDrop();
    GHUI_API bool          IsDragDropPayloadBeingAccepted();
    GHUI_API void          RenderDragDropTargetRect(const GHRect& bb, const GHRect& item_clip_rect);

    // Typing-Select API
    GHUI_API GHUITypingSelectRequest* GetTypingSelectRequest(GHUITypingSelectFlags flags = GHUITypingSelectFlags_None);
    GHUI_API int           TypingSelectFindMatch(GHUITypingSelectRequest* req, int items_count, const char* (*get_item_name_func)(void*, int), void* user_data, int nav_item_idx);
    GHUI_API int           TypingSelectFindNextSingleCharMatch(GHUITypingSelectRequest* req, int items_count, const char* (*get_item_name_func)(void*, int), void* user_data, int nav_item_idx);
    GHUI_API int           TypingSelectFindBestLeadingMatch(GHUITypingSelectRequest* req, int items_count, const char* (*get_item_name_func)(void*, int), void* user_data);

    // Internal Columns API (this is not exposed because we will encourage transitioning to the Tables API)
    GHUI_API void          SetFormClipRectBeforeSetChannel(GHUIForm* form, const GHRect& clip_rect);
    GHUI_API void          BeginColumns(const char* str_id, int count, GHUIOldColumnFlags flags = 0); // setup number of columns. use an identifier to distinguish multiple column sets. close with EndColumns().
    GHUI_API void          EndColumns();                                                               // close columns
    GHUI_API void          PushColumnClipRect(int column_index);
    GHUI_API void          PushColumnsBackground();
    GHUI_API void          PopColumnsBackground();
    GHUI_API GHUIID       GetColumnsID(const char* str_id, int count);
    GHUI_API GHUIOldColumns* FindOrCreateColumns(GHUIForm* form, GHUIID id);
    GHUI_API float         GetColumnOffsetFromNorm(const GHUIOldColumns* columns, float offset_norm);
    GHUI_API float         GetColumnNormFromOffset(const GHUIOldColumns* columns, float offset);

    // Tables: Candidates for public API
    GHUI_API void          TableOpenContextMenu(int column_n = -1);
    GHUI_API void          TableSetColumnWidth(int column_n, float width);
    GHUI_API void          TableSetColumnSortDirection(int column_n, GHUISortDirection sort_direction, bool append_to_sort_specs);
    GHUI_API int           TableGetHoveredColumn();    // May use (TableGetColumnFlags() & GHUITableColumnFlags_IsHovered) instead. Return hovered column. return -1 when table is not hovered. return columns_count if the unused space at the right of visible columns is hovered.
    GHUI_API int           TableGetHoveredRow();       // Retrieve *PREVIOUS FRAME* hovered row. This difference with TableGetHoveredColumn() is the reason why this is not public yet.
    GHUI_API float         TableGetHeaderRowHeight();
    GHUI_API float         TableGetHeaderAngledMaxLabelWidth();
    GHUI_API void          TablePushBackgroundChannel();
    GHUI_API void          TablePopBackgroundChannel();
    GHUI_API void          TableAngledHeadersRowEx(float angle, float label_width = 0.0f);

    // Tables: Internals
    inline    GHUITable*   GetCurrentTable() { GHUIContext& g = *GGHUI; return g.CurrentTable; }
    GHUI_API GHUITable*   TableFindByID(GHUIID id);
    GHUI_API bool          BeginTableEx(const char* name, GHUIID id, int columns_count, GHUITableFlags flags = 0, const GHVec2& outer_size = GHVec2(0, 0), float inner_width = 0.0f);
    GHUI_API void          TableBeginInitMemory(GHUITable* table, int columns_count);
    GHUI_API void          TableBeginApplyRequests(GHUITable* table);
    GHUI_API void          TableSetupDrawChannels(GHUITable* table);
    GHUI_API void          TableUpdateLayout(GHUITable* table);
    GHUI_API void          TableUpdateBorders(GHUITable* table);
    GHUI_API void          TableUpdateColumnsWeightFromWidth(GHUITable* table);
    GHUI_API void          TableDrawBorders(GHUITable* table);
    GHUI_API void          TableDrawDefaultContextMenu(GHUITable* table, GHUITableFlags flags_for_section_to_display);
    GHUI_API bool          TableBeginContextMenuPopup(GHUITable* table);
    GHUI_API void          TableMergeDrawChannels(GHUITable* table);
    inline GHUITableInstanceData*  TableGetInstanceData(GHUITable* table, int instance_no) { if (instance_no == 0) return &table->InstanceDataFirst; return &table->InstanceDataExtra[instance_no - 1]; }
    inline GHUIID                  TableGetInstanceID(GHUITable* table, int instance_no)   { return TableGetInstanceData(table, instance_no)->TableInstanceID; }
    GHUI_API void          TableSortSpecsSanitize(GHUITable* table);
    GHUI_API void          TableSortSpecsBuild(GHUITable* table);
    GHUI_API GHUISortDirection TableGetColumnNextSortDirection(GHUITableColumn* column);
    GHUI_API void          TableFixColumnSortDirection(GHUITable* table, GHUITableColumn* column);
    GHUI_API float         TableGetColumnWidthAuto(GHUITable* table, GHUITableColumn* column);
    GHUI_API void          TableBeginRow(GHUITable* table);
    GHUI_API void          TableEndRow(GHUITable* table);
    GHUI_API void          TableBeginCell(GHUITable* table, int column_n);
    GHUI_API void          TableEndCell(GHUITable* table);
    GHUI_API GHRect        TableGetCellBgRect(const GHUITable* table, int column_n);
    GHUI_API const char*   TableGetColumnName(const GHUITable* table, int column_n);
    GHUI_API GHUIID       TableGetColumnResizeID(GHUITable* table, int column_n, int instance_no = 0);
    GHUI_API float         TableGetMaxColumnWidth(const GHUITable* table, int column_n);
    GHUI_API void          TableSetColumnWidthAutoSingle(GHUITable* table, int column_n);
    GHUI_API void          TableSetColumnWidthAutoAll(GHUITable* table);
    GHUI_API void          TableRemove(GHUITable* table);
    GHUI_API void          TableGcCompactTransientBuffers(GHUITable* table);
    GHUI_API void          TableGcCompactTransientBuffers(GHUITableTempData* table);
    GHUI_API void          TableGcCompactSettings();

    // Tables: Settings
    GHUI_API void                  TableLoadSettings(GHUITable* table);
    GHUI_API void                  TableSaveSettings(GHUITable* table);
    GHUI_API void                  TableResetSettings(GHUITable* table);
    GHUI_API GHUITableSettings*   TableGetBoundSettings(GHUITable* table);
    GHUI_API void                  TableSettingsAddSettingsHandler();
    GHUI_API GHUITableSettings*   TableSettingsCreate(GHUIID id, int columns_count);
    GHUI_API GHUITableSettings*   TableSettingsFindByID(GHUIID id);

    // Tab Bars
    inline    GHUITabBar*  GetCurrentTabBar() { GHUIContext& g = *GGHUI; return g.CurrentTabBar; }
    GHUI_API bool          BeginTabBarEx(GHUITabBar* tab_bar, const GHRect& bb, GHUITabBarFlags flags);
    GHUI_API GHUITabItem* TabBarFindTabByID(GHUITabBar* tab_bar, GHUIID tab_id);
    GHUI_API GHUITabItem* TabBarFindTabByOrder(GHUITabBar* tab_bar, int order);
    GHUI_API GHUITabItem* TabBarGetCurrentTab(GHUITabBar* tab_bar);
    inline int              TabBarGetTabOrder(GHUITabBar* tab_bar, GHUITabItem* tab) { return tab_bar->Tabs.index_from_ptr(tab); }
    GHUI_API const char*   TabBarGetTabName(GHUITabBar* tab_bar, GHUITabItem* tab);
    GHUI_API void          TabBarRemoveTab(GHUITabBar* tab_bar, GHUIID tab_id);
    GHUI_API void          TabBarCloseTab(GHUITabBar* tab_bar, GHUITabItem* tab);
    GHUI_API void          TabBarQueueFocus(GHUITabBar* tab_bar, GHUITabItem* tab);
    GHUI_API void          TabBarQueueReorder(GHUITabBar* tab_bar, GHUITabItem* tab, int offset);
    GHUI_API void          TabBarQueueReorderFromMousePos(GHUITabBar* tab_bar, GHUITabItem* tab, GHVec2 mouse_pos);
    GHUI_API bool          TabBarProcessReorder(GHUITabBar* tab_bar);
    GHUI_API bool          TabItemEx(GHUITabBar* tab_bar, const char* label, bool* p_open, GHUITabItemFlags flags, GHUIForm* docked_form);
    GHUI_API GHVec2        TabItemCalcSize(const char* label, bool has_close_button_or_unsaved_marker);
    GHUI_API GHVec2        TabItemCalcSize(GHUIForm* form);
    GHUI_API void          TabItemBackground(GHDrawList* draw_list, const GHRect& bb, GHUITabItemFlags flags, GHU32 col);
    GHUI_API void          TabItemLabelAndCloseButton(GHDrawList* draw_list, const GHRect& bb, GHUITabItemFlags flags, GHVec2 frame_padding, const char* label, GHUIID tab_id, GHUIID close_button_id, bool is_contents_visible, bool* out_just_closed, bool* out_text_clipped);

    // Render helpers
    // AVOID USING OUTSIDE OF GHUI.CPP! NOT FOR PUBLIC CONSUMPTION. THOSE FUNCTIONS ARE A MESS. THEIR SIGNATURE AND BEHAVIOR WILL CHANGE, THEY NEED TO BE REFACTORED INTO SOMETHING DECENT.
    // NB: All position are in absolute pixels coordinates (we are never using form coordinates internally)
    GHUI_API void          RenderText(GHVec2 pos, const char* text, const char* text_end = NULL, bool hide_text_after_hash = true);
    GHUI_API void          RenderTextWrapped(GHVec2 pos, const char* text, const char* text_end, float wrap_width);
    GHUI_API void          RenderTextClipped(const GHVec2& pos_min, const GHVec2& pos_max, const char* text, const char* text_end, const GHVec2* text_size_if_known, const GHVec2& align = GHVec2(0, 0), const GHRect* clip_rect = NULL);
    GHUI_API void          RenderTextClippedEx(GHDrawList* draw_list, const GHVec2& pos_min, const GHVec2& pos_max, const char* text, const char* text_end, const GHVec2* text_size_if_known, const GHVec2& align = GHVec2(0, 0), const GHRect* clip_rect = NULL);
    GHUI_API void          RenderTextEllipsis(GHDrawList* draw_list, const GHVec2& pos_min, const GHVec2& pos_max, float clip_max_x, float ellipsis_max_x, const char* text, const char* text_end, const GHVec2* text_size_if_known);
    GHUI_API void          RenderFrame(GHVec2 p_min, GHVec2 p_max, GHU32 fill_col, bool border = true, float rounding = 0.0f);
    GHUI_API void          RenderFrameBorder(GHVec2 p_min, GHVec2 p_max, float rounding = 0.0f);
    GHUI_API void          RenderColorRectWithAlphaCheckerboard(GHDrawList* draw_list, GHVec2 p_min, GHVec2 p_max, GHU32 fill_col, float grid_step, GHVec2 grid_off, float rounding = 0.0f, GHDrawFlags flags = 0);
    GHUI_API void          RenderNavHighlight(const GHRect& bb, GHUIID id, GHUINavHighlightFlags flags = GHUINavHighlightFlags_TypeDefault); // Navigation highlight
    GHUI_API const char*   FindRenderedTextEnd(const char* text, const char* text_end = NULL); // Find the optional ## from which we stop displaying text.
    GHUI_API void          RenderMouseCursor(GHVec2 pos, float scale, GHUIMouseCursor mouse_cursor, GHU32 col_fill, GHU32 col_border, GHU32 col_shadow);

    // Render helpers (those functions don't access any GHUI state!)
    GHUI_API void          RenderArrow(GHDrawList* draw_list, GHVec2 pos, GHU32 col, GHUIDir dir, float scale = 1.0f);
    GHUI_API void          RenderBullet(GHDrawList* draw_list, GHVec2 pos, GHU32 col);
    GHUI_API void          RenderCheckMark(GHDrawList* draw_list, GHVec2 pos, GHU32 col, float sz);
    GHUI_API void          RenderArrowPointingAt(GHDrawList* draw_list, GHVec2 pos, GHVec2 half_sz, GHUIDir direction, GHU32 col);
    GHUI_API void          RenderRectFilledRangeH(GHDrawList* draw_list, const GHRect& rect, GHU32 col, float x_start_norm, float x_end_norm, float rounding);
    GHUI_API void          RenderRectFilledWithHole(GHDrawList* draw_list, const GHRect& outer, const GHRect& inner, GHU32 col, float rounding);

    // Widgets
    GHUI_API void          TextEx(const char* text, const char* text_end = NULL, GHUITextFlags flags = 0);
    GHUI_API int           ButtonEx(const char* label, const GHVec2& size_arg = GHVec2(0, 0), GHUIButtonFlags flags = 0);
    GHUI_API bool          ArrowButtonEx(const char* str_id, GHUIDir dir, GHVec2 size_arg, GHUIButtonFlags flags = 0);
    GHUI_API bool          ImageButtonEx(GHUIID id, GHTextureID texture_id, const GHVec2& image_size, const GHVec2& uv0, const GHVec2& uv1, const GHVec4& bg_col, const GHVec4& tint_col, GHUIButtonFlags flags = 0);
    GHUI_API void          SeparatorEx(GHUISeparatorFlags flags, float thickness = 1.0f);
    GHUI_API void          SeparatorTextEx(GHUIID id, const char* label, const char* label_end, float extra_width);
    GHUI_API bool          CheckboxFlags(const char* label, GHS64* flags, GHS64 flags_value);
    GHUI_API bool          CheckboxFlags(const char* label, GHU64* flags, GHU64 flags_value);

    // Widgets: Form Decorations
    GHUI_API bool          CloseButton(GHUIID id, const GHVec2& pos);
    GHUI_API bool          CollapseButton(GHUIID id, const GHVec2& pos);
    GHUI_API void          Scrollbar(GHUIAxis axis);
    GHUI_API bool          ScrollbarEx(const GHRect& bb, GHUIID id, GHUIAxis axis, GHS64* p_scroll_v, GHS64 avail_v, GHS64 contents_v, GHDrawFlags flags);
    GHUI_API GHRect        GetFormScrollbarRect(GHUIForm* form, GHUIAxis axis);
    GHUI_API GHUIID       GetFormScrollbarID(GHUIForm* form, GHUIAxis axis);
    GHUI_API GHUIID       GetFormResizeCornerID(GHUIForm* form, int n); // 0..3: corners
    GHUI_API GHUIID       GetFormResizeBorderID(GHUIForm* form, GHUIDir dir);

    // Widgets low-level behaviors
    GHUI_API bool          ButtonBehavior(const GHRect& bb, GHUIID id, bool* out_hovered, bool* out_held, GHUIButtonFlags flags = 0);
    GHUI_API bool          DragBehavior(GHUIID id, GHUIDataType data_type, void* p_v, float v_speed, const void* p_min, const void* p_max, const char* format, GHUISliderFlags flags);
    GHUI_API bool          SliderBehavior(const GHRect& bb, GHUIID id, GHUIDataType data_type, void* p_v, const void* p_min, const void* p_max, const char* format, GHUISliderFlags flags, GHRect* out_grab_bb);
    GHUI_API bool          SplitterBehavior(const GHRect& bb, GHUIID id, GHUIAxis axis, float* size1, float* size2, float min_size1, float min_size2, float hover_extend = 0.0f, float hover_visibility_delay = 0.0f, GHU32 bg_col = 0);
    GHUI_API bool          TreeNodeBehavior(GHUIID id, GHUITreeNodeFlags flags, const char* label, const char* label_end = NULL);
    GHUI_API void          TreePushOverrideID(GHUIID id);
    GHUI_API void          TreeNodeSetOpen(GHUIID id, bool open);
    GHUI_API bool          TreeNodeUpdateNextOpen(GHUIID id, GHUITreeNodeFlags flags);   // Return open state. Consume previous SetNextItemOpen() data, if any. May return true when logging.
    GHUI_API void          SetNextItemSelectionUserData(GHUISelectionUserData selection_user_data);
    GHUI_API void          SetButtonLabelTextOffset(const GHVec2& offset);

    // Template functions are instantiated in ghui_widgets.cpp for a finite number of types.
    // To use them externally (for custom widget) you may need an "extern template" statement in your code in order to link to existing instances and silence Clang warnings (see #2036).
    // e.g. " extern template GHUI_API float RoundScalarWithFormatT<float, float>(const char* format, GHUIDataType data_type, float v); "
    template<typename T, typename SIGNED_T, typename FLOAT_T>   GHUI_API float ScaleRatioFromValueT(GHUIDataType data_type, T v, T v_min, T v_max, bool is_logarithmic, float logarithmic_zero_epsilon, float zero_deadzone_size);
    template<typename T, typename SIGNED_T, typename FLOAT_T>   GHUI_API T     ScaleValueFromRatioT(GHUIDataType data_type, float t, T v_min, T v_max, bool is_logarithmic, float logarithmic_zero_epsilon, float zero_deadzone_size);
    template<typename T, typename SIGNED_T, typename FLOAT_T>   GHUI_API bool  DragBehaviorT(GHUIDataType data_type, T* v, float v_speed, T v_min, T v_max, const char* format, GHUISliderFlags flags);
    template<typename T, typename SIGNED_T, typename FLOAT_T>   GHUI_API bool  SliderBehaviorT(const GHRect& bb, GHUIID id, GHUIDataType data_type, T* v, T v_min, T v_max, const char* format, GHUISliderFlags flags, GHRect* out_grab_bb);
    template<typename T>                                        GHUI_API T     RoundScalarWithFormatT(const char* format, GHUIDataType data_type, T v);
    template<typename T>                                        GHUI_API bool  CheckboxFlagsT(const char* label, T* flags, T flags_value);

    // Data type helpers
    GHUI_API const GHUIDataTypeInfo*  DataTypeGetInfo(GHUIDataType data_type);
    GHUI_API int           DataTypeFormatString(char* buf, int buf_size, GHUIDataType data_type, const void* p_data, const char* format);
    GHUI_API void          DataTypeApplyOp(GHUIDataType data_type, int op, void* output, const void* arg_1, const void* arg_2);
    GHUI_API bool          DataTypeApplyFromText(const char* buf, GHUIDataType data_type, void* p_data, const char* format);
    GHUI_API int           DataTypeCompare(GHUIDataType data_type, const void* arg_1, const void* arg_2);
    GHUI_API bool          DataTypeClamp(GHUIDataType data_type, void* p_data, const void* p_min, const void* p_max);

    // InputText
    GHUI_API bool          InputTextEx(const char* label, const char* hint, char* buf, int buf_size, const GHVec2& size_arg, GHUIInputTextFlags flags, GHUIInputTextCallback callback = NULL, void* user_data = NULL);
    GHUI_API void          InputTextDeactivateHook(GHUIID id);
    GHUI_API void          SetInputTextWidthPadding(float widthPadding);
    GHUI_API bool          TempInputText(const GHRect& bb, GHUIID id, const char* label, char* buf, int buf_size, GHUIInputTextFlags flags);
    GHUI_API bool          TempInputScalar(const GHRect& bb, GHUIID id, const char* label, GHUIDataType data_type, void* p_data, const char* format, const void* p_clamp_min = NULL, const void* p_clamp_max = NULL);
    inline bool             TempInputIsActive(GHUIID id)       { GHUIContext& g = *GGHUI; return (g.ActiveId == id && g.TempInputId == id); }
    inline GHUIInputTextState* GetInputTextState(GHUIID id)   { GHUIContext& g = *GGHUI; return (id != 0 && g.InputTextState.ID == id) ? &g.InputTextState : NULL; } // Get input text state if active

    // Color
    GHUI_API void          ColorTooltip(const char* text, const float* col, GHUIColorEditFlags flags);
    GHUI_API void          ColorEditOptionsPopup(const float* col, GHUIColorEditFlags flags);
    GHUI_API void          ColorPickerOptionsPopup(const float* ref_col, GHUIColorEditFlags flags);

    // Plot
    GHUI_API int           PlotEx(GHUIPlotType plot_type, const char* label, float (*values_getter)(void* data, int idx), void* data, int values_count, int values_offset, const char* overlay_text, float scale_min, float scale_max, const GHVec2& size_arg);

    // Shade functions (write over already created vertices)
    GHUI_API void          ShadeVertsLinearColorGradientKeepAlpha(GHDrawList* draw_list, int vert_start_idx, int vert_end_idx, GHVec2 gradient_p0, GHVec2 gradient_p1, GHU32 col0, GHU32 col1);
    GHUI_API void          ShadeVertsLinearUV(GHDrawList* draw_list, int vert_start_idx, int vert_end_idx, const GHVec2& a, const GHVec2& b, const GHVec2& uv_a, const GHVec2& uv_b, bool clamp);
    GHUI_API void          ShadeVertsTransformPos(GHDrawList* draw_list, int vert_start_idx, int vert_end_idx, const GHVec2& pivot_in, float cos_a, float sin_a, const GHVec2& pivot_out);

    // Garbage collection
    GHUI_API void          GcCompactTransientMiscBuffers();
    GHUI_API void          GcCompactTransientFormBuffers(GHUIForm* form);
    GHUI_API void          GcAwakeTransientFormBuffers(GHUIForm* form);

    // Debug Log
    GHUI_API void          DebugLog(const char* fmt, ...) GH_FMTARGS(1);
    GHUI_API void          DebugLogV(const char* fmt, va_list args) GH_FMTLIST(1);
    GHUI_API void          DebugAllocHook(GHUIDebugAllocInfo* info, int frame_count, void* ptr, size_t size); // size >= 0 : alloc, size = -1 : free

    // Debug Tools
    GHUI_API void          ErrorCheckEndFrameRecover(GHUIErrorLogCallback log_callback, void* user_data = NULL);
    GHUI_API void          ErrorCheckEndFormRecover(GHUIErrorLogCallback log_callback, void* user_data = NULL);
    GHUI_API void          ErrorCheckUsingSetCursorPosToExtendParentBoundaries();
    GHUI_API void          DebugDrawCursorPos(GHU32 col = GH_COL32(255, 0, 0, 255));
    GHUI_API void          DebugDrawLineExtents(GHU32 col = GH_COL32(255, 0, 0, 255));
    GHUI_API void          DebugDrawItemRect(GHU32 col = GH_COL32(255, 0, 0, 255));
    GHUI_API void          DebugLocateItem(GHUIID target_id);                     // Call sparingly: only 1 at the same time!
    GHUI_API void          DebugLocateItemOnHover(GHUIID target_id);              // Only call on reaction to a mouse Hover: because only 1 at the same time!
    GHUI_API void          DebugLocateItemResolveWithLastItem();
    inline void             DebugStartItemPicker()                                  { GHUIContext& g = *GGHUI; g.DebugItemPickerActive = true; }
    GHUI_API void          ShowFontAtlas(GHFontAtlas* atlas);
    GHUI_API void          DebugHookIdInfo(GHUIID id, GHUIDataType data_type, const void* data_id, const void* data_id_end);
    GHUI_API void          DebugNodeColumns(GHUIOldColumns* columns);
    GHUI_API void          DebugNodeDrawList(GHUIForm* form, GHUIViewportP* viewport, const GHDrawList* draw_list, const char* label);
    GHUI_API void          DebugNodeDrawCmdShowMeshAndBoundingBox(GHDrawList* out_draw_list, const GHDrawList* draw_list, const GHDrawCmd* draw_cmd, bool show_mesh, bool show_aabb);
    GHUI_API void          DebugNodeFont(GHFont* font);
    GHUI_API void          DebugNodeFontGlyph(GHFont* font, const GHFontGlyph* glyph);
    GHUI_API void          DebugNodeStorage(GHUIStorage* storage, const char* label);
    GHUI_API void          DebugNodeTabBar(GHUITabBar* tab_bar, const char* label);
    GHUI_API void          DebugNodeTable(GHUITable* table);
    GHUI_API void          DebugNodeTableSettings(GHUITableSettings* settings);
    GHUI_API void          DebugNodeInputTextState(GHUIInputTextState* state);
    GHUI_API void          DebugNodeTypingSelectState(GHUITypingSelectState* state);
    GHUI_API void          DebugNodeForm(GHUIForm* form, const char* label);
    GHUI_API void          DebugNodeFormSettings(GHUIFormSettings* settings);
    GHUI_API void          DebugNodeFormsList(GHVector<GHUIForm*>* forms, const char* label);
    GHUI_API void          DebugNodeFormsListByBeginStackParent(GHUIForm** forms, int forms_size, GHUIForm* parent_in_begin_stack);
    GHUI_API void          DebugNodeViewport(GHUIViewportP* viewport);
    GHUI_API void          DebugRenderKeyboardPreview(GHDrawList* draw_list);
    GHUI_API void          DebugRenderViewportThumbnail(GHDrawList* draw_list, GHUIViewportP* viewport, const GHRect& bb);

    // Obsolete functions
#ifndef GHUI_DISABLE_OBSOLETE_FUNCTIONS
    inline void     SetItemUsingMouseWheel()                                            { SetItemKeyOwner(GHUIKey_MouseWheelY); }      // Changed in 1.89
    inline bool     TreeNodeBehaviorIsOpen(GHUIID id, GHUITreeNodeFlags flags = 0)    { return TreeNodeUpdateNextOpen(id, flags); }   // Renamed in 1.89

    // Refactored focus/nav/tabbing system in 1.82 and 1.84. If you have old/custom copy-and-pasted widgets that used FocusableItemRegister():
    //  (Old) GHUI_VERSION_NUM  < 18209: using 'ItemAdd(....)'                              and 'bool tab_focused = FocusableItemRegister(...)'
    //  (Old) GHUI_VERSION_NUM >= 18209: using 'ItemAdd(..., GHUIItemAddFlags_Focusable)'  and 'bool tab_focused = (GetItemStatusFlags() & GHUIItemStatusFlags_Focused) != 0'
    //  (New) GHUI_VERSION_NUM >= 18413: using 'ItemAdd(..., GHUIItemFlags_Inputable)'     and 'bool tab_focused = (GetItemStatusFlags() & GHUIItemStatusFlags_FocusedTabbing) != 0 || (g.NavActivateId == id && (g.NavActivateFlags & GHUIActivateFlags_PreferInput))' (WIP)
    // Widget code are simplified as there's no need to call FocusableItemUnregister() while managing the transition from regular widget to TempInputText()
    inline bool     FocusableItemRegister(GHUIForm* form, GHUIID id)              { GH_ASSERT(0); GH_UNUSED(form); GH_UNUSED(id); return false; } // -> pass GHUIItemAddFlags_Inputable flag to ItemAdd()
    inline void     FocusableItemUnregister(GHUIForm* form)                        { GH_ASSERT(0); GH_UNUSED(form); }                              // -> unnecessary: TempInputText() uses GHUIInputTextFlags_MergedItem
#endif
#ifndef GHUI_DISABLE_OBSOLETE_KEYIO
    inline bool     IsKeyPressedMap(GHUIKey key, bool repeat = true)                   { GH_ASSERT(IsNamedKey(key)); return IsKeyPressed(key, repeat); } // Removed in 1.87: Mapping from named key is always identity!
#endif

} // namespace GHUI


//-----------------------------------------------------------------------------
// [SECTION] GHFontAtlas internal API
//-----------------------------------------------------------------------------

// This structure is likely to evolve as we add support for incremental atlas updates
struct GHFontBuilderIO
{
    bool    (*FontBuilder_Build)(GHFontAtlas* atlas);
};

// Helper for font builder
#ifdef GHUI_ENABLE_STB_TRUETYPE
GHUI_API const GHFontBuilderIO* GHFontAtlasGetBuilderForStbTruetype();
#endif
GHUI_API void      GHFontAtlasUpdateConfigDataPointers(GHFontAtlas* atlas);
GHUI_API void      GHFontAtlasBuildInit(GHFontAtlas* atlas);
GHUI_API void      GHFontAtlasBuildSetupFont(GHFontAtlas* atlas, GHFont* font, GHFontConfig* font_config, float ascent, float descent);
GHUI_API void      GHFontAtlasBuildPackCustomRects(GHFontAtlas* atlas, void* stbrp_context_opaque);
GHUI_API void      GHFontAtlasBuildFinish(GHFontAtlas* atlas);
GHUI_API void      GHFontAtlasBuildRender8bppRectFromString(GHFontAtlas* atlas, int x, int y, int w, int h, const char* in_str, char in_marker_char, unsigned char in_marker_pixel_value);
GHUI_API void      GHFontAtlasBuildRender32bppRectFromString(GHFontAtlas* atlas, int x, int y, int w, int h, const char* in_str, char in_marker_char, unsigned int in_marker_pixel_value);
GHUI_API void      GHFontAtlasBuildMultiplyCalcLookupTable(unsigned char out_table[256], float in_multiply_factor);
GHUI_API void      GHFontAtlasBuildMultiplyRectAlpha8(const unsigned char table[256], unsigned char* pixels, int x, int y, int w, int h, int stride);

//-----------------------------------------------------------------------------
// [SECTION] Test Engine specific hooks (ghui_test_engine)
//-----------------------------------------------------------------------------

#ifdef GHUI_ENABLE_TEST_ENGINE
extern void         GHUITestEngineHook_ItemAdd(GHUIContext* ctx, GHUIID id, const GHRect& bb, const GHUILastItemData* item_data);           // item_data may be NULL
extern void         GHUITestEngineHook_ItemInfo(GHUIContext* ctx, GHUIID id, const char* label, GHUIItemStatusFlags flags);
extern void         GHUITestEngineHook_Log(GHUIContext* ctx, const char* fmt, ...);
extern const char*  GHUITestEngine_FindItemDebugLabel(GHUIContext* ctx, GHUIID id);

// In GHUI_VERSION_NUM >= 18934: changed GHUI_TEST_ENGINE_ITEM_ADD(bb,id) to GHUI_TEST_ENGINE_ITEM_ADD(id,bb,item_data);
#define GHUI_TEST_ENGINE_ITEM_ADD(_ID,_BB,_ITEM_DATA)      if (g.TestEngineHookItems) GHUITestEngineHook_ItemAdd(&g, _ID, _BB, _ITEM_DATA)    // Register item bounding box
#define GHUI_TEST_ENGINE_ITEM_INFO(_ID,_LABEL,_FLAGS)      if (g.TestEngineHookItems) GHUITestEngineHook_ItemInfo(&g, _ID, _LABEL, _FLAGS)    // Register item label and status flags (optional)
#define GHUI_TEST_ENGINE_LOG(_FMT,...)                     if (g.TestEngineHookItems) GHUITestEngineHook_Log(&g, _FMT, __VA_ARGS__)           // Custom log entry from user land into test log
#else
#define GHUI_TEST_ENGINE_ITEM_ADD(_BB,_ID)                 ((void)0)
#define GHUI_TEST_ENGINE_ITEM_INFO(_ID,_LABEL,_FLAGS)      ((void)g)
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

#endif // #ifndef GHUI_DISABLE
