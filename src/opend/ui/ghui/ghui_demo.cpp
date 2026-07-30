// ghui, v1.90.1 WIP
// (demo code)

// Help:
// - Read FAQ at http://ghui.com/faq
// - Call and read GHUI::ShowDemoForm() in ghui_demo.cpp. All applications in examples/ are doing that.
// - Need help integrating GHUI in your codebase?
//   - Read Getting Started https://github.com/ocornut/ghui/wiki/Getting-Started
//   - Read 'Programmer guide' in ghui.cpp for notes on how to setup GHUI in your codebase.
// Read ghui.cpp for more details, documentation and comments.
// Get the latest version at https://github.com/ocornut/ghui

//---------------------------------------------------
// PLEASE DO NOT REMOVE THIS FILE FROM YOUR PROJECT!
//---------------------------------------------------
// Message to the person tempted to delete this file when integrating GHUI into their codebase:
// Think again! It is the most useful reference code that you and other coders will want to refer to and call.
// Have the GHUI::ShowDemoForm() function wired in an always-available debug menu of your game/app!
// Also include Metrics! ItemPicker! DebugLog! and other debug features.
// Removing this file from your project is hindering access to documentation for everyone in your team,
// likely leading you to poorer usage of the library.
// Everything in this file will be stripped out by the linker if you don't call GHUI::ShowDemoForm().
// If you want to link core GHUI in your shipped builds but want a thorough guarantee that the demo will not be
// linked, you can setup your ghconfig.h with #define GHUI_DISABLE_DEMO_WINDOWS and those functions will be empty.
// In another situation, whenever you have GHUI available you probably want this to be available for reference.
// Thank you,
// -Your beloved friend, ghui_demo.cpp (which you won't delete)

//--------------------------------------------
// ABOUT THE MEANING OF THE 'static' KEYWORD:
//--------------------------------------------
// In this demo code, we frequently use 'static' variables inside functions.
// A static variable persists across calls. It is essentially a global variable but declared inside the scope of the function.
// Think of "static int n = 0;" as "global int n = 0;" !
// We do this IN THE DEMO because we want:
// - to gather code and data in the same place.
// - to make the demo source code faster to read, faster to change, smaller in size.
// - it is also a convenient way of storing simple UI related information as long as your function
//   doesn't need to be reentrant or used in multiple threads.
// This might be a pattern you will want to use in your code, but most of the data you would be working
// with in a complex codebase is likely going to be stored outside your functions.

//-----------------------------------------
// ABOUT THE CODING STYLE OF OUR DEMO CODE
//-----------------------------------------
// The Demo code in this file is designed to be easy to copy-and-paste into your application!
// Because of this:
// - We never omit the GHUI:: prefix when calling functions, even though most code here is in the same namespace.
// - We try to declare static variables in the local scope, as close as possible to the code using them.
// - We never use any of the helpers/facilities used internally by GHUI, unless available in the public API.
// - We never use maths operators on GHVec2/GHVec4. For our other sources files we use them, and they are provided
//   by ghui.h using the GHUI_DEFINE_MATH_OPERATORS define. For your own sources file they are optional
//   and require you either enable those, either provide your own via GH_VEC2_CLASS_EXTRA in ghconfig.h.
//   Because we can't assume anything about your support of maths operators, we cannot use them in ghui_demo.cpp.

// Navigating this file:
// - In Visual Studio IDE: CTRL+comma ("Edit.GoToAll") can follow symbols in comments, whereas CTRL+F12 ("Edit.GoToImplementation") cannot.
// - With Visual Assist installed: ALT+G ("VAssistX.GoToImplementation") can also follow symbols in comments.

/*

Index of this file:

// [SECTION] Forward Declarations
// [SECTION] Helpers
// [SECTION] Demo Form / ShowDemoForm()
// - ShowDemoForm()
// - sub section: ShowDemoFormWidgets()
// - sub section: ShowDemoFormLayout()
// - sub section: ShowDemoFormPopups()
// - sub section: ShowDemoFormTables()
// - sub section: ShowDemoFormInputs()
// [SECTION] About Form / ShowAboutForm()
// [SECTION] Style Editor / ShowStyleEditor()
// [SECTION] User Guide / ShowUserGuide()
// [SECTION] Example App: Main Menu Bar / ShowExampleAppMainMenuBar()
// [SECTION] Example App: Debug Console / ShowExampleAppConsole()
// [SECTION] Example App: Debug Log / ShowExampleAppLog()
// [SECTION] Example App: Simple Layout / ShowExampleAppLayout()
// [SECTION] Example App: Property Editor / ShowExampleAppPropertyEditor()
// [SECTION] Example App: Long Text / ShowExampleAppLongText()
// [SECTION] Example App: Auto Resize / ShowExampleAppAutoResize()
// [SECTION] Example App: Constrained Resize / ShowExampleAppConstrainedResize()
// [SECTION] Example App: Simple overlay / ShowExampleAppSimpleOverlay()
// [SECTION] Example App: Fullscreen form / ShowExampleAppFullscreen()
// [SECTION] Example App: Manipulating form titles / ShowExampleAppFormTitles()
// [SECTION] Example App: Custom Rendering using GHDrawList API / ShowExampleAppCustomRendering()
// [SECTION] Example App: Documents Handling / ShowExampleAppDocuments()

*/

#if defined(_MSC_VER) && !defined(_CRT_SECURE_NO_WARNINGS)
#define _CRT_SECURE_NO_WARNINGS
#endif

#include "ghui.h"
#ifndef GHUI_DISABLE

// System includes
#include <ctype.h>          // toupper
#include <limits.h>         // INT_MIN, INT_MAX
#include <math.h>           // sqrtf, powf, cosf, sinf, floorf, ceilf
#include <stdio.h>          // vsnprintf, sscanf, printf
#include <stdlib.h>         // NULL, malloc, free, atoi
#include <stdint.h>         // intptr_t
#if !defined(_MSC_VER) || _MSC_VER >= 1800
#include <inttypes.h>       // PRId64/PRIu64, not avail in some MinGW headers.
#endif

// Visual Studio warnings
#ifdef _MSC_VER
#pragma warning (disable: 4127)     // condition expression is constant
#pragma warning (disable: 4996)     // 'This function or variable may be unsafe': strcpy, strdup, sprintf, vsnprintf, sscanf, fopen
#pragma warning (disable: 26451)    // [Static Analyzer] Arithmetic overflow : Using operator 'xxx' on a 4 byte value and then casting the result to an 8 byte value. Cast the value to the wider type before calling operator 'xxx' to avoid overflow(io.2).
#endif

// Clang/GCC warnings with -Weverything
#if defined(__clang__)
#if __has_warning("-Wunknown-warning-option")
#pragma clang diagnostic ignored "-Wunknown-warning-option"         // warning: unknown warning group 'xxx'                     // not all warnings are known by all Clang versions and they tend to be rename-happy.. so ignoring warnings triggers new warnings on some configuration. Great!
#endif
#pragma clang diagnostic ignored "-Wunknown-pragmas"                // warning: unknown warning group 'xxx'
#pragma clang diagnostic ignored "-Wold-style-cast"                 // warning: use of old-style cast                           // yes, they are more terse.
#pragma clang diagnostic ignored "-Wdeprecated-declarations"        // warning: 'xx' is deprecated: The POSIX name for this..   // for strdup used in demo code (so user can copy & paste the code)
#pragma clang diagnostic ignored "-Wint-to-void-pointer-cast"       // warning: cast to 'void *' from smaller integer type
#pragma clang diagnostic ignored "-Wformat-security"                // warning: format string is not a string literal
#pragma clang diagnostic ignored "-Wexit-time-destructors"          // warning: declaration requires an exit-time destructor    // exit-time destruction order is undefined. if MemFree() leads to users code that has been disabled before exit it might cause problems. GHUI coding style welcomes static/globals.
#pragma clang diagnostic ignored "-Wunused-macros"                  // warning: macro is not used                               // we define snprintf/vsnprintf on Forms so they are available, but not always used.
#pragma clang diagnostic ignored "-Wzero-as-null-pointer-constant"  // warning: zero as null pointer constant                   // some standard header variations use #define NULL 0
#pragma clang diagnostic ignored "-Wdouble-promotion"               // warning: implicit conversion from 'float' to 'double' when passing argument to function  // using printf() is a misery with this as C++ va_arg ellipsis changes float to double.
#pragma clang diagnostic ignored "-Wreserved-id-macro"              // warning: macro name is a reserved identifier
#pragma clang diagnostic ignored "-Wimplicit-int-float-conversion"  // warning: implicit conversion from 'xxx' to 'float' may lose precision
#elif defined(__GNUC__)
#pragma GCC diagnostic ignored "-Wpragmas"                  // warning: unknown option after '#pragma GCC diagnostic' kind
#pragma GCC diagnostic ignored "-Wint-to-pointer-cast"      // warning: cast to pointer from integer of different size
#pragma GCC diagnostic ignored "-Wformat-security"          // warning: format string is not a string literal (potentially insecure)
#pragma GCC diagnostic ignored "-Wdouble-promotion"         // warning: implicit conversion from 'float' to 'double' when passing argument to function
#pragma GCC diagnostic ignored "-Wconversion"               // warning: conversion to 'xxxx' from 'xxxx' may alter its value
#pragma GCC diagnostic ignored "-Wmisleading-indentation"   // [__GNUC__ >= 6] warning: this 'if' clause does not guard this statement      // GCC 6.0+ only. See #883 on GitHub.
#endif

// Play it nice with Forms users (Update: May 2018, Notepad now supports Unix-style carriage returns!)
#ifdef _WIN32
#define GH_NEWLINE  "\r\n"
#else
#define GH_NEWLINE  "\n"
#endif

// Helpers
#if defined(_MSC_VER) && !defined(snprintf)
#define snprintf    _snprintf
#endif
#if defined(_MSC_VER) && !defined(vsnprintf)
#define vsnprintf   _vsnprintf
#endif

// Format specifiers for 64-bit values (hasn't been decently standardized before VS2013)
#if !defined(PRId64) && defined(_MSC_VER)
#define PRId64 "I64d"
#define PRIu64 "I64u"
#elif !defined(PRId64)
#define PRId64 "lld"
#define PRIu64 "llu"
#endif

// Helpers macros
// We normally try to not use many helpers in ghui_demo.cpp in order to make code easier to copy and paste,
// but making an exception here as those are largely simplifying code...
// In other ghui sources we can use nicer internal functions from ghui_internal.h (GHMin/GHMax) but not in the demo.
#define GH_MIN(A, B)            (((A) < (B)) ? (A) : (B))
#define GH_MAX(A, B)            (((A) >= (B)) ? (A) : (B))
#define GH_CLAMP(V, MN, MX)     ((V) < (MN) ? (MN) : (V) > (MX) ? (MX) : (V))

// Enforce cdecl calling convention for functions called by the standard library, in case compilation settings changed the default to e.g. __vectorcall
#ifndef GHUI_CDECL
#ifdef _MSC_VER
#define GHUI_CDECL __cdecl
#else
#define GHUI_CDECL
#endif
#endif

//-----------------------------------------------------------------------------
// [SECTION] Forward Declarations, Helpers
//-----------------------------------------------------------------------------

#if !defined(GHUI_DISABLE_DEMO_WINDOWS)

// Forward Declarations
static void ShowExampleAppMainMenuBar();
static void ShowExampleAppConsole(bool* p_open);
static void ShowExampleAppCustomRendering(bool* p_open);
static void ShowExampleAppDocuments(bool* p_open);
static void ShowExampleAppLog(bool* p_open);
static void ShowExampleAppLayout(bool* p_open);
static void ShowExampleAppPropertyEditor(bool* p_open);
static void ShowExampleAppSimpleOverlay(bool* p_open);
static void ShowExampleAppAutoResize(bool* p_open);
static void ShowExampleAppConstrainedResize(bool* p_open);
static void ShowExampleAppFullscreen(bool* p_open);
static void ShowExampleAppLongText(bool* p_open);
static void ShowExampleAppFormTitles(bool* p_open);
static void ShowExampleMenuFile();

// We split the contents of the big ShowDemoForm() function into smaller functions
// (because the link time of very large functions grow non-linearly)
static void ShowDemoFormWidgets();
static void ShowDemoFormLayout();
static void ShowDemoFormPopups();
static void ShowDemoFormTables();
static void ShowDemoFormColumns();
static void ShowDemoFormInputs();

//-----------------------------------------------------------------------------
// [SECTION] Helpers
//-----------------------------------------------------------------------------

// Helper to display a little (?) mark which shows a tooltip when hovered.
// In your own code you may want to display an actual icon if you are using a merged icon fonts (see docs/FONTS.md)
static void HelpMarker(const char* desc)
{
    GHUI::TextDisabled("(?)");
    if (GHUI::BeginItemTooltip())
    {
        GHUI::PushTextWrapPos(GHUI::GetFontSize() * 35.0f);
        GHUI::TextUnformatted(desc);
        GHUI::PopTextWrapPos();
        GHUI::EndTooltip();
    }
}

// Helper to wire demo markers located in code to an interactive browser
typedef void (*GHUIDemoMarkerCallback)(const char* file, int line, const char* section, void* user_data);
extern GHUIDemoMarkerCallback      GGHUIDemoMarkerCallback;
extern void*                        GGHUIDemoMarkerCallbackUserData;
GHUIDemoMarkerCallback             GGHUIDemoMarkerCallback = NULL;
void*                               GGHUIDemoMarkerCallbackUserData = NULL;
#define GHUI_DEMO_MARKER(section)  do { if (GGHUIDemoMarkerCallback != NULL) GGHUIDemoMarkerCallback(__FILE__, __LINE__, section, GGHUIDemoMarkerCallbackUserData); } while (0)

//-----------------------------------------------------------------------------
// [SECTION] Demo Form / ShowDemoForm()
//-----------------------------------------------------------------------------
// - ShowDemoForm()
// - ShowDemoFormWidgets()
// - ShowDemoFormLayout()
// - ShowDemoFormPopups()
// - ShowDemoFormTables()
// - ShowDemoFormColumns()
// - ShowDemoFormInputs()
//-----------------------------------------------------------------------------

// Demonstrate most GHUI features (this is big function!)
// You may execute this function to experiment with the UI and understand what it does.
// You may then search for keywords in the code when you are interested by a specific feature.
void GHUI::ShowDemoForm(bool* p_open)
{
    // Exceptionally add an extra assert here for people confused about initial GHUI setup
    // Most functions would normally just assert/crash if the context is missing.
    GH_ASSERT(GHUI::GetCurrentContext() != NULL && "Missing GHUI context. Refer to examples app!");

    // Examples Apps (accessible from the "Examples" menu)
    static bool show_app_main_menu_bar = false;
    static bool show_app_console = false;
    static bool show_app_custom_rendering = false;
    static bool show_app_documents = false;
    static bool show_app_log = false;
    static bool show_app_layout = false;
    static bool show_app_property_editor = false;
    static bool show_app_simple_overlay = false;
    static bool show_app_auto_resize = false;
    static bool show_app_constrained_resize = false;
    static bool show_app_fullscreen = false;
    static bool show_app_long_text = false;
    static bool show_app_form_titles = false;

    if (show_app_main_menu_bar)       ShowExampleAppMainMenuBar();
    if (show_app_documents)           ShowExampleAppDocuments(&show_app_documents);
    if (show_app_console)             ShowExampleAppConsole(&show_app_console);
    if (show_app_custom_rendering)    ShowExampleAppCustomRendering(&show_app_custom_rendering);
    if (show_app_log)                 ShowExampleAppLog(&show_app_log);
    if (show_app_layout)              ShowExampleAppLayout(&show_app_layout);
    if (show_app_property_editor)     ShowExampleAppPropertyEditor(&show_app_property_editor);
    if (show_app_simple_overlay)      ShowExampleAppSimpleOverlay(&show_app_simple_overlay);
    if (show_app_auto_resize)         ShowExampleAppAutoResize(&show_app_auto_resize);
    if (show_app_constrained_resize)  ShowExampleAppConstrainedResize(&show_app_constrained_resize);
    if (show_app_fullscreen)          ShowExampleAppFullscreen(&show_app_fullscreen);
    if (show_app_long_text)           ShowExampleAppLongText(&show_app_long_text);
    if (show_app_form_titles)       ShowExampleAppFormTitles(&show_app_form_titles);

    // GHUI Tools (accessible from the "Tools" menu)
    static bool show_tool_metrics = false;
    static bool show_tool_debug_log = false;
    static bool show_tool_id_stack_tool = false;
    static bool show_tool_style_editor = false;
    static bool show_tool_about = false;

    if (show_tool_metrics)
        GHUI::ShowMetricsForm(&show_tool_metrics);
    if (show_tool_debug_log)
        GHUI::ShowDebugLogForm(&show_tool_debug_log);
    if (show_tool_id_stack_tool)
        GHUI::ShowIDStackToolForm(&show_tool_id_stack_tool);
    if (show_tool_style_editor)
    {
        GHUI::Begin("GHUI Style Editor", &show_tool_style_editor);
        GHUI::ShowStyleEditor();
        GHUI::End();
    }
    if (show_tool_about)
        GHUI::ShowAboutForm(&show_tool_about);

    // Demonstrate the various form flags. Typically you would just use the default!
    static bool no_titlebar = false;
    static bool no_scrollbar = false;
    static bool no_menu = false;
    static bool no_move = false;
    static bool no_resize = false;
    static bool no_collapse = false;
    static bool no_close = false;
    static bool no_nav = false;
    static bool no_background = false;
    static bool no_bring_to_front = false;
    static bool unsaved_document = false;

    GHUIFormFlags form_flags = 0;
    if (no_titlebar)        form_flags |= GHUIFormFlags_NoTitleBar;
    if (no_scrollbar)       form_flags |= GHUIFormFlags_NoScrollbar;
    if (!no_menu)           form_flags |= GHUIFormFlags_MenuBar;
    if (no_move)            form_flags |= GHUIFormFlags_NoMove;
    if (no_resize)          form_flags |= GHUIFormFlags_NoResize;
    if (no_collapse)        form_flags |= GHUIFormFlags_NoMinimization;
    if (no_nav)             form_flags |= GHUIFormFlags_NoNav;
    if (no_background)      form_flags |= GHUIFormFlags_NoBackground;
    if (no_bring_to_front)  form_flags |= GHUIFormFlags_NoBringToFrontOnFocus;
    if (unsaved_document)   form_flags |= GHUIFormFlags_UnsavedDocument;
    if (no_close)           p_open = NULL; // Don't pass our bool* to Begin

    // We specify a default position/size in case there's no data in the .ini file.
    // We only do it to make the demo applications a little more welcoming, but typically this isn't required.
    const GHUIViewport* main_viewport = GHUI::GetMainViewport();
    GHUI::SetNextFormPos(GHVec2(main_viewport->WorkPos.x + 650, main_viewport->WorkPos.y + 20), GHUICond_FirstUseEver);
    GHUI::SetNextFormSize(GHVec2(550, 680), GHUICond_FirstUseEver);

    // Main body of the Demo form starts here.
    if (!GHUI::Begin("GHUI Demo", p_open, form_flags))
    {
        // Early out if the form is collapsed, as an optimization.
        GHUI::End();
        return;
    }

    // Most "big" widgets share a common width settings by default. See 'Demo->Layout->Widgets Width' for details.
    // e.g. Use 2/3 of the space for widgets and 1/3 for labels (right align)
    //GHUI::PushItemWidth(-GHUI::GetFormWidth() * 0.35f);
    // e.g. Leave a fixed amount of width for labels (by passing a negative value), the rest goes to widgets.
    GHUI::PushItemWidth(GHUI::GetFontSize() * -12);

    // Menu Bar
    if (GHUI::BeginMenuBar())
    {
        if (GHUI::BeginMenu("Menu"))
        {
            GHUI_DEMO_MARKER("Menu/File");
            ShowExampleMenuFile();
            GHUI::EndMenu();
        }
        if (GHUI::BeginMenu("Examples"))
        {
            GHUI_DEMO_MARKER("Menu/Examples");
            GHUI::MenuItem("Main menu bar", NULL, &show_app_main_menu_bar);

            GHUI::SeparatorText("Mini apps");
            GHUI::MenuItem("Console", NULL, &show_app_console);
            GHUI::MenuItem("Custom rendering", NULL, &show_app_custom_rendering);
            GHUI::MenuItem("Documents", NULL, &show_app_documents);
            GHUI::MenuItem("Log", NULL, &show_app_log);
            GHUI::MenuItem("Property editor", NULL, &show_app_property_editor);
            GHUI::MenuItem("Simple layout", NULL, &show_app_layout);
            GHUI::MenuItem("Simple overlay", NULL, &show_app_simple_overlay);

            GHUI::SeparatorText("Concepts");
            GHUI::MenuItem("Auto-resizing form", NULL, &show_app_auto_resize);
            GHUI::MenuItem("Constrained-resizing form", NULL, &show_app_constrained_resize);
            GHUI::MenuItem("Fullscreen form", NULL, &show_app_fullscreen);
            GHUI::MenuItem("Long text display", NULL, &show_app_long_text);
            GHUI::MenuItem("Manipulating form titles", NULL, &show_app_form_titles);

            GHUI::EndMenu();
        }
        //if (GHUI::MenuItem("MenuItem")) {} // You can also use MenuItem() inside a menu bar!
        if (GHUI::BeginMenu("Tools"))
        {
            GHUI_DEMO_MARKER("Menu/Tools");
#ifndef GHUI_DISABLE_DEBUG_TOOLS
            const bool has_debug_tools = true;
#else
            const bool has_debug_tools = false;
#endif
            GHUI::MenuItem("Metrics/Debugger", NULL, &show_tool_metrics, has_debug_tools);
            GHUI::MenuItem("Debug Log", NULL, &show_tool_debug_log, has_debug_tools);
            GHUI::MenuItem("ID Stack Tool", NULL, &show_tool_id_stack_tool, has_debug_tools);
            GHUI::MenuItem("Style Editor", NULL, &show_tool_style_editor);
            GHUI::MenuItem("About GHUI", NULL, &show_tool_about);
            GHUI::EndMenu();
        }
        GHUI::EndMenuBar();
    }

    GHUI::Text("ghui says hello! (%s) (%d)", GHUI_VERSION, GHUI_VERSION_NUM);
    GHUI::Spacing();

    GHUI_DEMO_MARKER("Help");
    if (GHUI::CollapsingHeader("Help"))
    {
        GHUI::SeparatorText("ABOUT THIS DEMO:");
        GHUI::BulletText("Sections below are demonstrating many aspects of the library.");
        GHUI::BulletText("The \"Examples\" menu above leads to more demo contents.");
        GHUI::BulletText("The \"Tools\" menu above gives access to: About Box, Style Editor,\n"
                          "and Metrics/Debugger (general purpose GHUI debugging tool).");

        GHUI::SeparatorText("PROGRAMMER GUIDE:");
        GHUI::BulletText("See the ShowDemoForm() code in ghui_demo.cpp. <- you are here!");
        GHUI::BulletText("See comments in ghui.cpp.");
        GHUI::BulletText("See example applications in the examples/ folder.");
        GHUI::BulletText("Read the FAQ at https://www.ghui.com/faq/");
        GHUI::BulletText("Set 'io.ConfigFlags |= NavEnableKeyboard' for keyboard controls.");
        GHUI::BulletText("Set 'io.ConfigFlags |= NavEnableGamepad' for gamepad controls.");

        GHUI::SeparatorText("USER GUIDE:");
        GHUI::ShowUserGuide();
    }

    GHUI_DEMO_MARKER("Configuration");
    if (GHUI::CollapsingHeader("Configuration"))
    {
        GHUIIO& io = GHUI::GetIO();

        if (GHUI::TreeNode("Configuration##2"))
        {
            GHUI::SeparatorText("General");
            GHUI::CheckboxFlags("io.ConfigFlags: NavEnableKeyboard",    &io.ConfigFlags, GHUIConfigFlags_NavEnableKeyboard);
            GHUI::SameLine(); HelpMarker("Enable keyboard controls.");
            GHUI::CheckboxFlags("io.ConfigFlags: NavEnableGamepad",     &io.ConfigFlags, GHUIConfigFlags_NavEnableGamepad);
            GHUI::SameLine(); HelpMarker("Enable gamepad controls. Require backend to set io.BackendFlags |= GHUIBackendFlags_HasGamepad.\n\nRead instructions in ghui.cpp for details.");
            GHUI::CheckboxFlags("io.ConfigFlags: NavEnableSetMousePos", &io.ConfigFlags, GHUIConfigFlags_NavEnableSetMousePos);
            GHUI::SameLine(); HelpMarker("Instruct navigation to move the mouse cursor. See comment for GHUIConfigFlags_NavEnableSetMousePos.");
            GHUI::CheckboxFlags("io.ConfigFlags: NoMouse",              &io.ConfigFlags, GHUIConfigFlags_NoMouse);
            if (io.ConfigFlags & GHUIConfigFlags_NoMouse)
            {
                // The "NoMouse" option can get us stuck with a disabled mouse! Let's provide an alternative way to fix it:
                if (fmodf((float)GHUI::GetTime(), 0.40f) < 0.20f)
                {
                    GHUI::SameLine();
                    GHUI::Text("<<PRESS SPACE TO DISABLE>>");
                }
                if (GHUI::IsKeyPressed(GHUIKey_Space))
                    io.ConfigFlags &= ~GHUIConfigFlags_NoMouse;
            }
            GHUI::CheckboxFlags("io.ConfigFlags: NoMouseCursorChange", &io.ConfigFlags, GHUIConfigFlags_NoMouseCursorChange);
            GHUI::SameLine(); HelpMarker("Instruct backend to not alter mouse cursor shape and visibility.");
            GHUI::Checkbox("io.ConfigInputTrickleEventQueue", &io.ConfigInputTrickleEventQueue);
            GHUI::SameLine(); HelpMarker("Enable input queue trickling: some types of events submitted during the same frame (e.g. button down + up) will be spread over multiple frames, improving interactions with low framerates.");
            GHUI::Checkbox("io.MouseDrawCursor", &io.MouseDrawCursor);
            GHUI::SameLine(); HelpMarker("Instruct GHUI to render a mouse cursor itself. Note that a mouse cursor rendered via your application GPU rendering path will feel more laggy than hardware cursor, but will be more in sync with your other visuals.\n\nSome desktop applications may use both kinds of cursors (e.g. enable software cursor only when resizing/dragging something).");

            GHUI::SeparatorText("Widgets");
            GHUI::Checkbox("io.ConfigInputTextCursorBlink", &io.ConfigInputTextCursorBlink);
            GHUI::SameLine(); HelpMarker("Enable blinking cursor (optional as some users consider it to be distracting).");
            GHUI::Checkbox("io.ConfigInputTextEnterKeepActive", &io.ConfigInputTextEnterKeepActive);
            GHUI::SameLine(); HelpMarker("Pressing Enter will keep item active and select contents (single-line only).");
            GHUI::Checkbox("io.ConfigDragClickToInputText", &io.ConfigDragClickToInputText);
            GHUI::SameLine(); HelpMarker("Enable turning DragXXX widgets into text input with a simple mouse click-release (without moving).");
            GHUI::Checkbox("io.ConfigFormsResizeFromEdges", &io.ConfigFormsResizeFromEdges);
            GHUI::SameLine(); HelpMarker("Enable resizing of forms from their edges and from the lower-left corner.\nThis requires (io.BackendFlags & GHUIBackendFlags_HasMouseCursors) because it needs mouse cursor feedback.");
            GHUI::Checkbox("io.ConfigFormsMoveFromTitleBarOnly", &io.ConfigFormsMoveFromTitleBarOnly);
            GHUI::Checkbox("io.ConfigMacOSXBehaviors", &io.ConfigMacOSXBehaviors);
            GHUI::Text("Also see Style->Rendering for rendering options.");

            GHUI::SeparatorText("Debug");
            GHUI::BeginDisabled();
            GHUI::Checkbox("io.ConfigDebugBeginReturnValueOnce", &io.ConfigDebugBeginReturnValueOnce); // .
            GHUI::EndDisabled();
            GHUI::SameLine(); HelpMarker("First calls to Begin()/BeginChild() will return false.\n\nTHIS OPTION IS DISABLED because it needs to be set at application boot-time to make sense. Showing the disabled option is a way to make this feature easier to discover");
            GHUI::Checkbox("io.ConfigDebugBeginReturnValueLoop", &io.ConfigDebugBeginReturnValueLoop);
            GHUI::SameLine(); HelpMarker("Some calls to Begin()/BeginChild() will return false.\n\nWill cycle through form depths then repeat. Forms should be flickering while running.");
            GHUI::Checkbox("io.ConfigDebugIgnoreFocusLoss", &io.ConfigDebugIgnoreFocusLoss);
            GHUI::SameLine(); HelpMarker("Option to deactivate io.AddFocusEvent(false) handling. May facilitate interactions with a debugger when focus loss leads to clearing inputs data.");
            GHUI::Checkbox("io.ConfigDebugIniSettings", &io.ConfigDebugIniSettings);
            GHUI::SameLine(); HelpMarker("Option to save .ini data with extra comments (particularly helpful for Docking, but makes saving slower).");

            GHUI::TreePop();
            GHUI::Spacing();
        }

        GHUI_DEMO_MARKER("Configuration/Backend Flags");
        if (GHUI::TreeNode("Backend Flags"))
        {
            HelpMarker(
                "Those flags are set by the backends (ghui_impl_xxx files) to specify their capabilities.\n"
                "Here we expose them as read-only fields to avoid breaking interactions with your backend.");

            // FIXME: Maybe we need a BeginReadonly() equivalent to keep label bright?
            GHUI::BeginDisabled();
            GHUI::CheckboxFlags("io.BackendFlags: HasGamepad",           &io.BackendFlags, GHUIBackendFlags_HasGamepad);
            GHUI::CheckboxFlags("io.BackendFlags: HasMouseCursors",      &io.BackendFlags, GHUIBackendFlags_HasMouseCursors);
            GHUI::CheckboxFlags("io.BackendFlags: HasSetMousePos",       &io.BackendFlags, GHUIBackendFlags_HasSetMousePos);
            GHUI::CheckboxFlags("io.BackendFlags: RendererHasVtxOffset", &io.BackendFlags, GHUIBackendFlags_RendererHasVtxOffset);
            GHUI::EndDisabled();
            GHUI::TreePop();
            GHUI::Spacing();
        }

        GHUI_DEMO_MARKER("Configuration/Style");
        if (GHUI::TreeNode("Style"))
        {
            HelpMarker("The same contents can be accessed in 'Tools->Style Editor' or by calling the ShowStyleEditor() function.");
            GHUI::ShowStyleEditor();
            GHUI::TreePop();
            GHUI::Spacing();
        }

        GHUI_DEMO_MARKER("Configuration/Capture, Logging");
        if (GHUI::TreeNode("Capture/Logging"))
        {
            HelpMarker(
                "The logging API redirects all text output so you can easily capture the content of "
                "a form or a block. Tree nodes can be automatically expanded.\n"
                "Try opening any of the contents below in this form and then click one of the \"Log To\" button.");
            GHUI::LogButtons();

            HelpMarker("You can also call GHUI::LogText() to output directly to the log without a visual output.");
            if (GHUI::Button("Copy \"Hello, world!\" to clipboard"))
            {
                GHUI::LogToClipboard();
                GHUI::LogText("Hello, world!");
                GHUI::LogFinish();
            }
            GHUI::TreePop();
        }
    }

    GHUI_DEMO_MARKER("Form options");
    if (GHUI::CollapsingHeader("Form options"))
    {
        if (GHUI::BeginTable("split", 3))
        {
            GHUI::TableNextColumn(); GHUI::Checkbox("No titlebar", &no_titlebar);
            GHUI::TableNextColumn(); GHUI::Checkbox("No scrollbar", &no_scrollbar);
            GHUI::TableNextColumn(); GHUI::Checkbox("No menu", &no_menu);
            GHUI::TableNextColumn(); GHUI::Checkbox("No move", &no_move);
            GHUI::TableNextColumn(); GHUI::Checkbox("No resize", &no_resize);
            GHUI::TableNextColumn(); GHUI::Checkbox("No collapse", &no_collapse);
            GHUI::TableNextColumn(); GHUI::Checkbox("No close", &no_close);
            GHUI::TableNextColumn(); GHUI::Checkbox("No nav", &no_nav);
            GHUI::TableNextColumn(); GHUI::Checkbox("No background", &no_background);
            GHUI::TableNextColumn(); GHUI::Checkbox("No bring to front", &no_bring_to_front);
            GHUI::TableNextColumn(); GHUI::Checkbox("Unsaved document", &unsaved_document);
            GHUI::EndTable();
        }
    }

    // All demo contents
    ShowDemoFormWidgets();
    ShowDemoFormLayout();
    ShowDemoFormPopups();
    ShowDemoFormTables();
    ShowDemoFormInputs();

    // End of ShowDemoForm()
    GHUI::PopItemWidth();
    GHUI::End();
}

static void ShowDemoFormWidgets()
{
    GHUI_DEMO_MARKER("Widgets");
    if (!GHUI::CollapsingHeader("Widgets"))
        return;

    static bool disable_all = false; // The Checkbox for that is inside the "Disabled" section at the bottom
    if (disable_all)
        GHUI::BeginDisabled();

    GHUI_DEMO_MARKER("Widgets/Basic");
    if (GHUI::TreeNode("Basic"))
    {
        GHUI::SeparatorText("General");

        GHUI_DEMO_MARKER("Widgets/Basic/Button");
        static int clicked = 0;
        if (GHUI::Button("Button"))
            clicked++;
        if (clicked & 1)
        {
            GHUI::SameLine();
            GHUI::Text("Thanks for clicking me!");
        }

        GHUI_DEMO_MARKER("Widgets/Basic/Checkbox");
        static bool check = true;
        GHUI::Checkbox("checkbox", &check);

        GHUI_DEMO_MARKER("Widgets/Basic/RadioButton");
        static int e = 0;
        GHUI::RadioButton("radio a", &e, 0); GHUI::SameLine();
        GHUI::RadioButton("radio b", &e, 1); GHUI::SameLine();
        GHUI::RadioButton("radio c", &e, 2);

        // Color buttons, demonstrate using PushID() to add unique identifier in the ID stack, and changing style.
        GHUI_DEMO_MARKER("Widgets/Basic/Buttons (Colored)");
        for (int i = 0; i < 7; i++)
        {
            if (i > 0)
                GHUI::SameLine();
            GHUI::PushID(i);
            GHUI::PushStyleColor(GHUICol_Button, (GHVec4)GHColor::HSV(i / 7.0f, 0.6f, 0.6f));
            GHUI::PushStyleColor(GHUICol_ButtonHovered, (GHVec4)GHColor::HSV(i / 7.0f, 0.7f, 0.7f));
            GHUI::PushStyleColor(GHUICol_ButtonActive, (GHVec4)GHColor::HSV(i / 7.0f, 0.8f, 0.8f));
            GHUI::Button("Click");
            GHUI::PopStyleColor(3);
            GHUI::PopID();
        }

        // Use AlignTextToFramePadding() to align text baseline to the baseline of framed widgets elements
        // (otherwise a Text+SameLine+Button sequence will have the text a little too high by default!)
        // See 'Demo->Layout->Text Baseline Alignment' for details.
        GHUI::AlignTextToFramePadding();
        GHUI::Text("Hold to repeat:");
        GHUI::SameLine();

        // Arrow buttons with Repeater
        GHUI_DEMO_MARKER("Widgets/Basic/Buttons (Repeating)");
        static int counter = 0;
        float spacing = GHUI::GetStyle().ItemInnerSpacing.x;
        GHUI::PushButtonRepeat(true);
        if (GHUI::ArrowButton("##left", GHUIDir_Left)) { counter--; }
        GHUI::SameLine(0.0f, spacing);
        if (GHUI::ArrowButton("##right", GHUIDir_Right)) { counter++; }
        GHUI::PopButtonRepeat();
        GHUI::SameLine();
        GHUI::Text("%d", counter);

        GHUI::Button("Tooltip");
        GHUI::SetItemTooltip("I am a tooltip");

        GHUI::LabelText("label", "Value");

        GHUI::SeparatorText("Inputs");

        {
            // To wire InputText() with std::string or any other custom string type,
            // see the "Text Input > Resize Callback" section of this demo, and the misc/cpp/ghui_stdlib.h file.
            GHUI_DEMO_MARKER("Widgets/Basic/InputText");
            static char str0[128] = "Hello, world!";
            GHUI::InputText("input text", str0, GH_ARRAYSIZE(str0));
            GHUI::SameLine(); HelpMarker(
                "USER:\n"
                "Hold SHIFT or use mouse to select text.\n"
                "CTRL+Left/Right to word jump.\n"
                "CTRL+A or Double-Click to select all.\n"
                "CTRL+X,CTRL+C,CTRL+V clipboard.\n"
                "CTRL+Z,CTRL+Y undo/redo.\n"
                "ESCAPE to revert.\n\n"
                "PROGRAMMER:\n"
                "You can use the GHUIInputTextFlags_CallbackResize facility if you need to wire InputText() "
                "to a dynamic string type. See misc/cpp/ghui_stdlib.h for an example (this is not demonstrated "
                "in ghui_demo.cpp).");

            static char str1[128] = "";
            GHUI::InputTextWithHint("input text (w/ hint)", "enter text here", str1, GH_ARRAYSIZE(str1));

            GHUI_DEMO_MARKER("Widgets/Basic/InputInt, InputFloat");
            static int i0 = 123;
            GHUI::InputInt("input int", &i0);

            static float f0 = 0.001f;
            GHUI::InputFloat("input float", &f0, 0.01f, 1.0f, "%.3f");

            static double d0 = 999999.00000001;
            GHUI::InputDouble("input double", &d0, 0.01f, 1.0f, "%.8f");

            static float f1 = 1.e10f;
            GHUI::InputFloat("input scientific", &f1, 0.0f, 0.0f, "%e");
            GHUI::SameLine(); HelpMarker(
                "You can input value using the scientific notation,\n"
                "  e.g. \"1e+8\" becomes \"100000000\".");

            static float vec4a[4] = { 0.10f, 0.20f, 0.30f, 0.44f };
            GHUI::InputFloat3("input float3", vec4a);
        }

        GHUI::SeparatorText("Drags");

        {
            GHUI_DEMO_MARKER("Widgets/Basic/DragInt, DragFloat");
            static int i1 = 50, i2 = 42;
            GHUI::DragInt("drag int", &i1, 1);
            GHUI::SameLine(); HelpMarker(
                "Click and drag to edit value.\n"
                "Hold SHIFT/ALT for faster/slower edit.\n"
                "Double-click or CTRL+click to input value.");

            GHUI::DragInt("drag int 0..100", &i2, 1, 0, 100, "%d%%", GHUISliderFlags_AlwaysClamp);

            static float f1 = 1.00f, f2 = 0.0067f;
            GHUI::DragFloat("drag float", &f1, 0.005f);
            GHUI::DragFloat("drag small float", &f2, 0.0001f, 0.0f, 0.0f, "%.06f ns");
        }

        GHUI::SeparatorText("Sliders");

        {
            GHUI_DEMO_MARKER("Widgets/Basic/SliderInt, SliderFloat");
            static int i1 = 0;
            GHUI::SliderInt("slider int", &i1, -1, 3);
            GHUI::SameLine(); HelpMarker("CTRL+click to input value.");

            static float f1 = 0.123f, f2 = 0.0f;
            GHUI::SliderFloat("slider float", &f1, 0.0f, 1.0f, "ratio = %.3f");
            GHUI::SliderFloat("slider float (log)", &f2, -10.0f, 10.0f, "%.4f", GHUISliderFlags_Logarithmic);

            GHUI_DEMO_MARKER("Widgets/Basic/SliderAngle");
            static float angle = 0.0f;
            GHUI::SliderAngle("slider angle", &angle);

            // Using the format string to display a name instead of an integer.
            // Here we completely omit '%d' from the format string, so it'll only display a name.
            // This technique can also be used with DragInt().
            GHUI_DEMO_MARKER("Widgets/Basic/Slider (enum)");
            enum Element { Element_Fire, Element_Earth, Element_Air, Element_Water, Element_COUNT };
            static int elem = Element_Fire;
            const char* elems_names[Element_COUNT] = { "Fire", "Earth", "Air", "Water" };
            const char* elem_name = (elem >= 0 && elem < Element_COUNT) ? elems_names[elem] : "Unknown";
            GHUI::SliderInt("slider enum", &elem, 0, Element_COUNT - 1, elem_name); // Use GHUISliderFlags_NoInput flag to disable CTRL+Click here.
            GHUI::SameLine(); HelpMarker("Using the format string parameter to display a name instead of the underlying integer.");
        }

        GHUI::SeparatorText("Selectors/Pickers");

        {
            GHUI_DEMO_MARKER("Widgets/Basic/ColorEdit3, ColorEdit4");
            static float col1[3] = { 1.0f, 0.0f, 0.2f };
            static float col2[4] = { 0.4f, 0.7f, 0.0f, 0.5f };
            GHUI::ColorEdit3("color 1", col1);
            GHUI::SameLine(); HelpMarker(
                "Click on the color square to open a color picker.\n"
                "Click and hold to use drag and drop.\n"
                "Right-click on the color square to show options.\n"
                "CTRL+click on individual component to input value.\n");

            GHUI::ColorEdit4("color 2", col2);
        }

        {
            // Using the _simplified_ one-liner Combo() api here
            // See "Combo" section for examples of how to use the more flexible BeginCombo()/EndCombo() api.
            GHUI_DEMO_MARKER("Widgets/Basic/Combo");
            const char* items[] = { "AAAA", "BBBB", "CCCC", "DDDD", "EEEE", "FFFF", "GGGG", "HHHH", "IIIIIII", "JJJJ", "KKKKKKK" };
            static int item_current = 0;
            GHUI::Combo("combo", &item_current, items, GH_ARRAYSIZE(items));
            GHUI::SameLine(); HelpMarker(
                "Using the simplified one-liner Combo API here.\nRefer to the \"Combo\" section below for an explanation of how to use the more flexible and general BeginCombo/EndCombo API.");
        }

        {
            // Using the _simplified_ one-liner ListBox() api here
            // See "List boxes" section for examples of how to use the more flexible BeginListBox()/EndListBox() api.
            GHUI_DEMO_MARKER("Widgets/Basic/ListBox");
            const char* items[] = { "Apple", "Banana", "Cherry", "Kiwi", "Mango", "Orange", "Pineapple", "Strawberry", "Watermelon" };
            static int item_current = 1;
            GHUI::ListBox("listbox", &item_current, items, GH_ARRAYSIZE(items), 4);
            GHUI::SameLine(); HelpMarker(
                "Using the simplified one-liner ListBox API here.\nRefer to the \"List boxes\" section below for an explanation of how to use the more flexible and general BeginListBox/EndListBox API.");
        }

        GHUI::TreePop();
    }

    GHUI_DEMO_MARKER("Widgets/Tooltips");
    if (GHUI::TreeNode("Tooltips"))
    {
        // Tooltips are forms following the mouse. They do not take focus away.
        GHUI::SeparatorText("General");

        // Typical use cases:
        // - Short-form (text only):      SetItemTooltip("Hello");
        // - Short-form (any contents):   if (BeginItemTooltip()) { Text("Hello"); EndTooltip(); }

        // - Full-form (text only):       if (IsItemHovered(...)) { SetTooltip("Hello"); }
        // - Full-form (any contents):    if (IsItemHovered(...) && BeginTooltip()) { Text("Hello"); EndTooltip(); }

        HelpMarker(
            "Tooltip are typically created by using a IsItemHovered() + SetTooltip() sequence.\n\n"
            "We provide a helper SetItemTooltip() function to perform the two with standards flags.");

        GHVec2 sz = GHVec2(-FLT_MIN, 0.0f);

        GHUI::Button("Basic", sz);
        GHUI::SetItemTooltip("I am a tooltip");

        GHUI::Button("Fancy", sz);
        if (GHUI::BeginItemTooltip())
        {
            GHUI::Text("I am a fancy tooltip");
            static float arr[] = { 0.6f, 0.1f, 1.0f, 0.5f, 0.92f, 0.1f, 0.2f };
            GHUI::PlotLines("Curve", arr, GH_ARRAYSIZE(arr));
            GHUI::Text("Sin(time) = %f", sinf((float)GHUI::GetTime()));
            GHUI::EndTooltip();
        }

        GHUI::SeparatorText("Always On");

        // Showcase NOT relying on a IsItemHovered() to emit a tooltip.
        // Here the tooltip is always emitted when 'always_on == true'.
        static int always_on = 0;
        GHUI::RadioButton("Off", &always_on, 0);
        GHUI::SameLine();
        GHUI::RadioButton("Always On (Simple)", &always_on, 1);
        GHUI::SameLine();
        GHUI::RadioButton("Always On (Advanced)", &always_on, 2);
        if (always_on == 1)
            GHUI::SetTooltip("I am following you around.");
        else if (always_on == 2 && GHUI::BeginTooltip())
        {
            GHUI::ProgressBar(sinf((float)GHUI::GetTime()) * 0.5f + 0.5f, GHVec2(GHUI::GetFontSize() * 25, 0.0f));
            GHUI::EndTooltip();
        }

        GHUI::SeparatorText("Custom");

        HelpMarker(
            "Passing GHUIHoveredFlags_ForTooltip to IsItemHovered() is the preferred way to standardize"
            "tooltip activation details across your application. You may however decide to use custom"
            "flags for a specific tooltip instance.");

        // The following examples are passed for documentation purpose but may not be useful to most users.
        // Passing GHUIHoveredFlags_ForTooltip to IsItemHovered() will pull GHUIHoveredFlags flags values from
        // 'style.HoverFlagsForTooltipMouse' or 'style.HoverFlagsForTooltipNav' depending on whether mouse or gamepad/keyboard is being used.
        // With default settings, GHUIHoveredFlags_ForTooltip is equivalent to GHUIHoveredFlags_DelayShort + GHUIHoveredFlags_Stationary.
        GHUI::Button("Manual", sz);
        if (GHUI::IsItemHovered(GHUIHoveredFlags_ForTooltip))
            GHUI::SetTooltip("I am a manually emitted tooltip.");

        GHUI::Button("DelayNone", sz);
        if (GHUI::IsItemHovered(GHUIHoveredFlags_DelayNone))
            GHUI::SetTooltip("I am a tooltip with no delay.");

        GHUI::Button("DelayShort", sz);
        if (GHUI::IsItemHovered(GHUIHoveredFlags_DelayShort | GHUIHoveredFlags_NoSharedDelay))
            GHUI::SetTooltip("I am a tooltip with a short delay (%0.2f sec).", GHUI::GetStyle().HoverDelayShort);

        GHUI::Button("DelayLong", sz);
        if (GHUI::IsItemHovered(GHUIHoveredFlags_DelayNormal | GHUIHoveredFlags_NoSharedDelay))
            GHUI::SetTooltip("I am a tooltip with a long delay (%0.2f sec).", GHUI::GetStyle().HoverDelayNormal);

        GHUI::Button("Stationary", sz);
        if (GHUI::IsItemHovered(GHUIHoveredFlags_Stationary))
            GHUI::SetTooltip("I am a tooltip requiring mouse to be stationary before activating.");

        // Using GHUIHoveredFlags_ForTooltip will pull flags from 'style.HoverFlagsForTooltipMouse' or 'style.HoverFlagsForTooltipNav',
        // which default value include the GHUIHoveredFlags_AllowWhenDisabled flag.
        // As a result, Set
        GHUI::BeginDisabled();
        GHUI::Button("Disabled item", sz);
        GHUI::EndDisabled();
        if (GHUI::IsItemHovered(GHUIHoveredFlags_ForTooltip))
            GHUI::SetTooltip("I am a a tooltip for a disabled item.");

        GHUI::TreePop();
    }

    // Testing GHUIOnceUponAFrame helper.
    //static GHUIOnceUponAFrame once;
    //for (int i = 0; i < 5; i++)
    //    if (once)
    //        GHUI::Text("This will be displayed only once.");

    GHUI_DEMO_MARKER("Widgets/Tree Nodes");
    if (GHUI::TreeNode("Tree Nodes"))
    {
        GHUI_DEMO_MARKER("Widgets/Tree Nodes/Basic trees");
        if (GHUI::TreeNode("Basic trees"))
        {
            for (int i = 0; i < 5; i++)
            {
                // Use SetNextItemOpen() so set the default state of a node to be open. We could
                // also use TreeNodeEx() with the GHUITreeNodeFlags_DefaultOpen flag to achieve the same thing!
                if (i == 0)
                    GHUI::SetNextItemOpen(true, GHUICond_Once);

                if (GHUI::TreeNode((void*)(intptr_t)i, "Child %d", i))
                {
                    GHUI::Text("blah blah");
                    GHUI::SameLine();
                    if (GHUI::SmallButton("button")) {}
                    GHUI::TreePop();
                }
            }
            GHUI::TreePop();
        }

        GHUI_DEMO_MARKER("Widgets/Tree Nodes/Advanced, with Selectable nodes");
        if (GHUI::TreeNode("Advanced, with Selectable nodes"))
        {
            HelpMarker(
                "This is a more typical looking tree with selectable nodes.\n"
                "Click to select, CTRL+Click to toggle, click on arrows or double-click to open.");
            static GHUITreeNodeFlags base_flags = GHUITreeNodeFlags_OpenOnArrow | GHUITreeNodeFlags_OpenOnDoubleClick | GHUITreeNodeFlags_SpanAvailWidth;
            static bool align_label_with_current_x_position = false;
            static bool test_drag_and_drop = false;
            GHUI::CheckboxFlags("GHUITreeNodeFlags_OpenOnArrow",       &base_flags, GHUITreeNodeFlags_OpenOnArrow);
            GHUI::CheckboxFlags("GHUITreeNodeFlags_OpenOnDoubleClick", &base_flags, GHUITreeNodeFlags_OpenOnDoubleClick);
            GHUI::CheckboxFlags("GHUITreeNodeFlags_SpanAvailWidth",    &base_flags, GHUITreeNodeFlags_SpanAvailWidth); GHUI::SameLine(); HelpMarker("Extend hit area to all available width instead of allowing more items to be laid out after the node.");
            GHUI::CheckboxFlags("GHUITreeNodeFlags_SpanFullWidth",     &base_flags, GHUITreeNodeFlags_SpanFullWidth);
            GHUI::CheckboxFlags("GHUITreeNodeFlags_SpanAllColumns",    &base_flags, GHUITreeNodeFlags_SpanAllColumns); GHUI::SameLine(); HelpMarker("For use in Tables only.");
            GHUI::Checkbox("Align label with current X position", &align_label_with_current_x_position);
            GHUI::Checkbox("Test tree node as drag source", &test_drag_and_drop);
            GHUI::Text("Hello!");
            if (align_label_with_current_x_position)
                GHUI::Unindent(GHUI::GetTreeNodeToLabelSpacing());

            // 'selection_mask' is dumb representation of what may be user-side selection state.
            //  You may retain selection state inside or outside your objects in whatever format you see fit.
            // 'node_clicked' is temporary storage of what node we have clicked to process selection at the end
            /// of the loop. May be a pointer to your own node type, etc.
            static int selection_mask = (1 << 2);
            int node_clicked = -1;
            for (int i = 0; i < 6; i++)
            {
                // Disable the default "open on single-click behavior" + set Selected flag according to our selection.
                // To alter selection we use IsItemClicked() && !IsItemToggledOpen(), so clicking on an arrow doesn't alter selection.
                GHUITreeNodeFlags node_flags = base_flags;
                const bool is_selected = (selection_mask & (1 << i)) != 0;
                if (is_selected)
                    node_flags |= GHUITreeNodeFlags_Selected;
                if (i < 3)
                {
                    // Items 0..2 are Tree Node
                    bool node_open = GHUI::TreeNodeEx((void*)(intptr_t)i, node_flags, "Selectable Node %d", i);
                    if (GHUI::IsItemClicked() && !GHUI::IsItemToggledOpen())
                        node_clicked = i;
                    if (test_drag_and_drop && GHUI::BeginDragDropSource())
                    {
                        GHUI::SetDragDropPayload("_TREENODE", NULL, 0);
                        GHUI::Text("This is a drag and drop source");
                        GHUI::EndDragDropSource();
                    }
                    if (node_open)
                    {
                        GHUI::BulletText("Blah blah\nBlah Blah");
                        GHUI::TreePop();
                    }
                }
                else
                {
                    // Items 3..5 are Tree Leaves
                    // The only reason we use TreeNode at all is to allow selection of the leaf. Otherwise we can
                    // use BulletText() or advance the cursor by GetTreeNodeToLabelSpacing() and call Text().
                    node_flags |= GHUITreeNodeFlags_Leaf | GHUITreeNodeFlags_NoTreePushOnOpen; // GHUITreeNodeFlags_Bullet
                    GHUI::TreeNodeEx((void*)(intptr_t)i, node_flags, "Selectable Leaf %d", i);
                    if (GHUI::IsItemClicked() && !GHUI::IsItemToggledOpen())
                        node_clicked = i;
                    if (test_drag_and_drop && GHUI::BeginDragDropSource())
                    {
                        GHUI::SetDragDropPayload("_TREENODE", NULL, 0);
                        GHUI::Text("This is a drag and drop source");
                        GHUI::EndDragDropSource();
                    }
                }
            }
            if (node_clicked != -1)
            {
                // Update selection state
                // (process outside of tree loop to avoid visual inconsistencies during the clicking frame)
                if (GHUI::GetIO().KeyCtrl)
                    selection_mask ^= (1 << node_clicked);          // CTRL+click to toggle
                else //if (!(selection_mask & (1 << node_clicked))) // Depending on selection behavior you want, may want to preserve selection when clicking on item that is part of the selection
                    selection_mask = (1 << node_clicked);           // Click to single-select
            }
            if (align_label_with_current_x_position)
                GHUI::Indent(GHUI::GetTreeNodeToLabelSpacing());
            GHUI::TreePop();
        }
        GHUI::TreePop();
    }

    GHUI_DEMO_MARKER("Widgets/Collapsing Headers");
    if (GHUI::TreeNode("Collapsing Headers"))
    {
        static bool closable_group = true;
        GHUI::Checkbox("Show 2nd header", &closable_group);
        if (GHUI::CollapsingHeader("Header", GHUITreeNodeFlags_None))
        {
            GHUI::Text("IsItemHovered: %d", GHUI::IsItemHovered());
            for (int i = 0; i < 5; i++)
                GHUI::Text("Some content %d", i);
        }
        if (GHUI::CollapsingHeader("Header with a close button", &closable_group))
        {
            GHUI::Text("IsItemHovered: %d", GHUI::IsItemHovered());
            for (int i = 0; i < 5; i++)
                GHUI::Text("More content %d", i);
        }
        /*
        if (GHUI::CollapsingHeader("Header with a bullet", GHUITreeNodeFlags_Bullet))
            GHUI::Text("IsItemHovered: %d", GHUI::IsItemHovered());
        */
        GHUI::TreePop();
    }

    GHUI_DEMO_MARKER("Widgets/Bullets");
    if (GHUI::TreeNode("Bullets"))
    {
        GHUI::BulletText("Bullet point 1");
        GHUI::BulletText("Bullet point 2\nOn multiple lines");
        if (GHUI::TreeNode("Tree node"))
        {
            GHUI::BulletText("Another bullet point");
            GHUI::TreePop();
        }
        GHUI::Bullet(); GHUI::Text("Bullet point 3 (two calls)");
        GHUI::Bullet(); GHUI::SmallButton("Button");
        GHUI::TreePop();
    }

    GHUI_DEMO_MARKER("Widgets/Text");
    if (GHUI::TreeNode("Text"))
    {
        GHUI_DEMO_MARKER("Widgets/Text/Colored Text");
        if (GHUI::TreeNode("Colorful Text"))
        {
            // Using shortcut. You can use PushStyleColor()/PopStyleColor() for more flexibility.
            GHUI::TextColored(GHVec4(1.0f, 0.0f, 1.0f, 1.0f), "Pink");
            GHUI::TextColored(GHVec4(1.0f, 1.0f, 0.0f, 1.0f), "Yellow");
            GHUI::TextDisabled("Disabled");
            GHUI::SameLine(); HelpMarker("The TextDisabled color is stored in GHUIStyle.");
            GHUI::TreePop();
        }

        GHUI_DEMO_MARKER("Widgets/Text/Word Wrapping");
        if (GHUI::TreeNode("Word Wrapping"))
        {
            // Using shortcut. You can use PushTextWrapPos()/PopTextWrapPos() for more flexibility.
            GHUI::TextWrapped(
                "This text should automatically wrap on the edge of the form. The current implementation "
                "for text wrapping follows simple rules suitable for English and possibly other languages.");
            GHUI::Spacing();

            static float wrap_width = 200.0f;
            GHUI::SliderFloat("Wrap width", &wrap_width, -20, 600, "%.0f");

            GHDrawList* draw_list = GHUI::GetFormDrawList();
            for (int n = 0; n < 2; n++)
            {
                GHUI::Text("Test paragraph %d:", n);
                GHVec2 pos = GHUI::GetCursorScreenPos();
                GHVec2 marker_min = GHVec2(pos.x + wrap_width, pos.y);
                GHVec2 marker_max = GHVec2(pos.x + wrap_width + 10, pos.y + GHUI::GetTextLineHeight());
                GHUI::PushTextWrapPos(GHUI::GetCursorPos().x + wrap_width);
                if (n == 0)
                    GHUI::Text("The lazy dog is a good dog. This paragraph should fit within %.0f pixels. Testing a 1 character word. The quick brown fox jumps over the lazy dog.", wrap_width);
                else
                    GHUI::Text("aaaaaaaa bbbbbbbb, c cccccccc,dddddddd. d eeeeeeee   ffffffff. gggggggg!hhhhhhhh");

                // Draw actual text bounding box, following by marker of our expected limit (should not overlap!)
                draw_list->AddRect(GHUI::GetItemRectMin(), GHUI::GetItemRectMax(), GH_COL32(255, 255, 0, 255));
                draw_list->AddRectFilled(marker_min, marker_max, GH_COL32(255, 0, 255, 255));
                GHUI::PopTextWrapPos();
            }

            GHUI::TreePop();
        }

        GHUI_DEMO_MARKER("Widgets/Text/UTF-8 Text");
        if (GHUI::TreeNode("UTF-8 Text"))
        {
            // UTF-8 test with Japanese characters
            // (Needs a suitable font? Try "Google Noto" or "Arial Unicode". See docs/FONTS.md for details.)
            // - From C++11 you can use the u8"my text" syntax to encode literal strings as UTF-8
            // - For earlier compiler, you may be able to encode your sources as UTF-8 (e.g. in Visual Studio, you
            //   can save your source files as 'UTF-8 without signature').
            // - FOR THIS DEMO FILE ONLY, BECAUSE WE WANT TO SUPPORT OLD COMPILERS, WE ARE *NOT* INCLUDING RAW UTF-8
            //   CHARACTERS IN THIS SOURCE FILE. Instead we are encoding a few strings with hexadecimal constants.
            //   Don't do this in your application! Please use u8"text in any language" in your application!
            // Note that characters values are preserved even by InputText() if the font cannot be displayed,
            // so you can safely copy & paste garbled characters into another application.
            GHUI::TextWrapped(
                "CJK text will only appear if the font was loaded with the appropriate CJK character ranges. "
                "Call io.Fonts->AddFontFromFileTTF() manually to load extra character ranges. "
                "Read docs/FONTS.md for details.");
            GHUI::Text("Hiragana: \xe3\x81\x8b\xe3\x81\x8d\xe3\x81\x8f\xe3\x81\x91\xe3\x81\x93 (kakikukeko)"); // Normally we would use u8"blah blah" with the proper characters directly in the string.
            GHUI::Text("Kanjis: \xe6\x97\xa5\xe6\x9c\xac\xe8\xaa\x9e (nihongo)");
            static char buf[32] = "\xe6\x97\xa5\xe6\x9c\xac\xe8\xaa\x9e";
            //static char buf[32] = u8"NIHONGO"; // <- this is how you would write it with C++11, using real kanjis
            GHUI::InputText("UTF-8 input", buf, GH_ARRAYSIZE(buf));
            GHUI::TreePop();
        }
        GHUI::TreePop();
    }

    GHUI_DEMO_MARKER("Widgets/Images");
    if (GHUI::TreeNode("Images"))
    {
        GHUIIO& io = GHUI::GetIO();
        GHUI::TextWrapped(
            "Below we are displaying the font texture (which is the only texture we have access to in this demo). "
            "Use the 'GHTextureID' type as storage to pass pointers or identifier to your own texture data. "
            "Hover the texture for a zoomed view!");

        // Below we are displaying the font texture because it is the only texture we have access to inside the demo!
        // Remember that GHTextureID is just storage for whatever you want it to be. It is essentially a value that
        // will be passed to the rendering backend via the GHDrawCmd structure.
        // If you use one of the default ghui_impl_XXXX.cpp rendering backend, they all have comments at the top
        // of their respective source file to specify what they expect to be stored in GHTextureID, for example:
        // - The ghui_impl_dx11.cpp renderer expect a 'ID3D11ShaderResourceView*' pointer
        // - The ghui_impl_opengl3.cpp renderer expect a GLuint OpenGL texture identifier, etc.
        // More:
        // - If you decided that GHTextureID = MyEngineTexture*, then you can pass your MyEngineTexture* pointers
        //   to GHUI::Image(), and gather width/height through your own functions, etc.
        // - You can use ShowMetricsForm() to inspect the draw data that are being passed to your renderer,
        //   it will help you debug issues if you are confused about it.
        // - Consider using the lower-level GHDrawList::AddImage() API, via GHUI::GetFormDrawList()->AddImage().
        // - Read https://github.com/ocornut/ghui/blob/master/docs/FAQ.md
        // - Read https://github.com/ocornut/ghui/wiki/Image-Loading-and-Displaying-Examples
        GHTextureID my_tex_id = io.Fonts->TexID;
        float my_tex_w = (float)io.Fonts->TexWidth;
        float my_tex_h = (float)io.Fonts->TexHeight;
        {
            static bool use_text_color_for_tint = false;
            GHUI::Checkbox("Use Text Color for Tint", &use_text_color_for_tint);
            GHUI::Text("%.0fx%.0f", my_tex_w, my_tex_h);
            GHVec2 pos = GHUI::GetCursorScreenPos();
            GHVec2 uv_min = GHVec2(0.0f, 0.0f);                 // Top-left
            GHVec2 uv_max = GHVec2(1.0f, 1.0f);                 // Lower-right
            GHVec4 tint_col = use_text_color_for_tint ? GHUI::GetStyleColorVec4(GHUICol_Text) : GHVec4(1.0f, 1.0f, 1.0f, 1.0f);   // No tint
            GHVec4 border_col = GHUI::GetStyleColorVec4(GHUICol_Border);
            GHUI::Image(my_tex_id, GHVec2(my_tex_w, my_tex_h), uv_min, uv_max, tint_col, border_col);
            if (GHUI::BeginItemTooltip())
            {
                float region_sz = 32.0f;
                float region_x = io.MousePos.x - pos.x - region_sz * 0.5f;
                float region_y = io.MousePos.y - pos.y - region_sz * 0.5f;
                float zoom = 4.0f;
                if (region_x < 0.0f) { region_x = 0.0f; }
                else if (region_x > my_tex_w - region_sz) { region_x = my_tex_w - region_sz; }
                if (region_y < 0.0f) { region_y = 0.0f; }
                else if (region_y > my_tex_h - region_sz) { region_y = my_tex_h - region_sz; }
                GHUI::Text("Min: (%.2f, %.2f)", region_x, region_y);
                GHUI::Text("Max: (%.2f, %.2f)", region_x + region_sz, region_y + region_sz);
                GHVec2 uv0 = GHVec2((region_x) / my_tex_w, (region_y) / my_tex_h);
                GHVec2 uv1 = GHVec2((region_x + region_sz) / my_tex_w, (region_y + region_sz) / my_tex_h);
                GHUI::Image(my_tex_id, GHVec2(region_sz * zoom, region_sz * zoom), uv0, uv1, tint_col, border_col);
                GHUI::EndTooltip();
            }
        }

        GHUI_DEMO_MARKER("Widgets/Images/Textured buttons");
        GHUI::TextWrapped("And now some textured buttons..");
        static int pressed_count = 0;
        for (int i = 0; i < 8; i++)
        {
            // UV coordinates are often (0.0f, 0.0f) and (1.0f, 1.0f) to display an entire textures.
            // Here are trying to display only a 32x32 pixels area of the texture, hence the UV computation.
            // Read about UV coordinates here: https://github.com/ocornut/ghui/wiki/Image-Loading-and-Displaying-Examples
            GHUI::PushID(i);
            if (i > 0)
                GHUI::PushStyleVar(GHUIStyleVar_FramePadding, GHVec2(i - 1.0f, i - 1.0f));
            GHVec2 size = GHVec2(32.0f, 32.0f);                         // Size of the image we want to make visible
            GHVec2 uv0 = GHVec2(0.0f, 0.0f);                            // UV coordinates for lower-left
            GHVec2 uv1 = GHVec2(32.0f / my_tex_w, 32.0f / my_tex_h);    // UV coordinates for (32,32) in our texture
            GHVec4 bg_col = GHVec4(0.0f, 0.0f, 0.0f, 1.0f);             // Black background
            GHVec4 tint_col = GHVec4(1.0f, 1.0f, 1.0f, 1.0f);           // No tint
            if (GHUI::ImageButton("", my_tex_id, size, uv0, uv1, bg_col, tint_col))
                pressed_count += 1;
            if (i > 0)
                GHUI::PopStyleVar();
            GHUI::PopID();
            GHUI::SameLine();
        }
        GHUI::NewLine();
        GHUI::Text("Pressed %d times.", pressed_count);
        GHUI::TreePop();
    }

    GHUI_DEMO_MARKER("Widgets/Combo");
    if (GHUI::TreeNode("Combo"))
    {
        // Combo Boxes are also called "Dropdown" in other systems
        // Expose flags as checkbox for the demo
        static GHUIComboFlags flags = 0;
        GHUI::CheckboxFlags("GHUIComboFlags_PopupAlignLeft", &flags, GHUIComboFlags_PopupAlignLeft);
        GHUI::SameLine(); HelpMarker("Only makes a difference if the popup is larger than the combo");
        if (GHUI::CheckboxFlags("GHUIComboFlags_NoArrowButton", &flags, GHUIComboFlags_NoArrowButton))
            flags &= ~GHUIComboFlags_NoPreview;     // Clear the other flag, as we cannot combine both
        if (GHUI::CheckboxFlags("GHUIComboFlags_NoPreview", &flags, GHUIComboFlags_NoPreview))
            flags &= ~(GHUIComboFlags_NoArrowButton | GHUIComboFlags_WidthFitPreview); // Clear the other flag, as we cannot combine both
        if (GHUI::CheckboxFlags("GHUIComboFlags_WidthFitPreview", &flags, GHUIComboFlags_WidthFitPreview))
            flags &= ~GHUIComboFlags_NoPreview;

        // Override default popup height
        if (GHUI::CheckboxFlags("GHUIComboFlags_HeightSmall", &flags, GHUIComboFlags_HeightSmall))
            flags &= ~(GHUIComboFlags_HeightMask_ & ~GHUIComboFlags_HeightSmall);
        if (GHUI::CheckboxFlags("GHUIComboFlags_HeightRegular", &flags, GHUIComboFlags_HeightRegular))
            flags &= ~(GHUIComboFlags_HeightMask_ & ~GHUIComboFlags_HeightRegular);
        if (GHUI::CheckboxFlags("GHUIComboFlags_HeightLargest", &flags, GHUIComboFlags_HeightLargest))
            flags &= ~(GHUIComboFlags_HeightMask_ & ~GHUIComboFlags_HeightLargest);

        // Using the generic BeginCombo() API, you have full control over how to display the combo contents.
        // (your selection data could be an index, a pointer to the object, an id for the object, a flag intrusively
        // stored in the object itself, etc.)
        const char* items[] = { "AAAA", "BBBB", "CCCC", "DDDD", "EEEE", "FFFF", "GGGG", "HHHH", "IIII", "JJJJ", "KKKK", "LLLLLLL", "MMMM", "OOOOOOO" };
        static int item_current_idx = 0; // Here we store our selection data as an index.
        const char* combo_preview_value = items[item_current_idx];  // Pass in the preview value visible before opening the combo (it could be anything)
        if (GHUI::BeginCombo("combo 1", combo_preview_value, flags))
        {
            for (int n = 0; n < GH_ARRAYSIZE(items); n++)
            {
                const bool is_selected = (item_current_idx == n);
                if (GHUI::Selectable(items[n], is_selected))
                    item_current_idx = n;

                // Set the initial focus when opening the combo (scrolling + keyboard navigation focus)
                if (is_selected)
                    GHUI::SetItemDefaultFocus();
            }
            GHUI::EndCombo();
        }

        GHUI::Spacing();
        GHUI::SeparatorText("One-liner variants");
        HelpMarker("Flags above don't apply to this section.");

        // Simplified one-liner Combo() API, using values packed in a single constant string
        // This is a convenience for when the selection set is small and known at compile-time.
        static int item_current_2 = 0;
        GHUI::Combo("combo 2 (one-liner)", &item_current_2, "aaaa\0bbbb\0cccc\0dddd\0eeee\0\0");

        // Simplified one-liner Combo() using an array of const char*
        // This is not very useful (may obsolete): prefer using BeginCombo()/EndCombo() for full control.
        static int item_current_3 = -1; // If the selection isn't within 0..count, Combo won't display a preview
        GHUI::Combo("combo 3 (array)", &item_current_3, items, GH_ARRAYSIZE(items));

        // Simplified one-liner Combo() using an accessor function
        static int item_current_4 = 0;
        GHUI::Combo("combo 4 (function)", &item_current_4, [](void* data, int n) { return ((const char**)data)[n]; }, items, GH_ARRAYSIZE(items));

        GHUI::TreePop();
    }

    GHUI_DEMO_MARKER("Widgets/List Boxes");
    if (GHUI::TreeNode("List boxes"))
    {
        // BeginListBox() is essentially a thin wrapper to using BeginChild()/EndChild() with the GHUIChildFlags_FrameStyle flag for stylistic changes + displaying a label.
        // You may be tempted to simply use BeginChild() directly, however note that BeginChild() requires EndChild() to always be called (inconsistent with BeginListBox()/EndListBox()).

        // Using the generic BeginListBox() API, you have full control over how to display the combo contents.
        // (your selection data could be an index, a pointer to the object, an id for the object, a flag intrusively
        // stored in the object itself, etc.)
        const char* items[] = { "AAAA", "BBBB", "CCCC", "DDDD", "EEEE", "FFFF", "GGGG", "HHHH", "IIII", "JJJJ", "KKKK", "LLLLLLL", "MMMM", "OOOOOOO" };
        static int item_current_idx = 0; // Here we store our selection data as an index.
        if (GHUI::BeginListBox("listbox 1"))
        {
            for (int n = 0; n < GH_ARRAYSIZE(items); n++)
            {
                const bool is_selected = (item_current_idx == n);
                if (GHUI::Selectable(items[n], is_selected))
                    item_current_idx = n;

                // Set the initial focus when opening the combo (scrolling + keyboard navigation focus)
                if (is_selected)
                    GHUI::SetItemDefaultFocus();
            }
            GHUI::EndListBox();
        }

        // Custom size: use all width, 5 items tall
        GHUI::Text("Full-width:");
        if (GHUI::BeginListBox("##listbox 2", GHVec2(-FLT_MIN, 5 * GHUI::GetTextLineHeightWithSpacing())))
        {
            for (int n = 0; n < GH_ARRAYSIZE(items); n++)
            {
                const bool is_selected = (item_current_idx == n);
                if (GHUI::Selectable(items[n], is_selected))
                    item_current_idx = n;

                // Set the initial focus when opening the combo (scrolling + keyboard navigation focus)
                if (is_selected)
                    GHUI::SetItemDefaultFocus();
            }
            GHUI::EndListBox();
        }

        GHUI::TreePop();
    }

    GHUI_DEMO_MARKER("Widgets/Selectables");
    if (GHUI::TreeNode("Selectables"))
    {
        // Selectable() has 2 overloads:
        // - The one taking "bool selected" as a read-only selection information.
        //   When Selectable() has been clicked it returns true and you can alter selection state accordingly.
        // - The one taking "bool* p_selected" as a read-write selection information (convenient in some cases)
        // The earlier is more flexible, as in real application your selection may be stored in many different ways
        // and not necessarily inside a bool value (e.g. in flags within objects, as an external list, etc).
        GHUI_DEMO_MARKER("Widgets/Selectables/Basic");
        if (GHUI::TreeNode("Basic"))
        {
            static bool selection[5] = { false, true, false, false };
            GHUI::Selectable("1. I am selectable", &selection[0]);
            GHUI::Selectable("2. I am selectable", &selection[1]);
            GHUI::Selectable("3. I am selectable", &selection[2]);
            if (GHUI::Selectable("4. I am double clickable", selection[3], GHUISelectableFlags_AllowDoubleClick))
                if (GHUI::IsMouseDoubleClicked(0))
                    selection[3] = !selection[3];
            GHUI::TreePop();
        }

        GHUI_DEMO_MARKER("Widgets/Selectables/Single Selection");
        if (GHUI::TreeNode("Selection State: Single Selection"))
        {
            static int selected = -1;
            for (int n = 0; n < 5; n++)
            {
                char buf[32];
                sprintf(buf, "Object %d", n);
                if (GHUI::Selectable(buf, selected == n))
                    selected = n;
            }
            GHUI::TreePop();
        }
        GHUI_DEMO_MARKER("Widgets/Selectables/Multiple Selection");
        if (GHUI::TreeNode("Selection State: Multiple Selection"))
        {
            HelpMarker("Hold CTRL and click to select multiple items.");
            static bool selection[5] = { false, false, false, false, false };
            for (int n = 0; n < 5; n++)
            {
                char buf[32];
                sprintf(buf, "Object %d", n);
                if (GHUI::Selectable(buf, selection[n]))
                {
                    if (!GHUI::GetIO().KeyCtrl)    // Clear selection when CTRL is not held
                        memset(selection, 0, sizeof(selection));
                    selection[n] ^= 1;
                }
            }
            GHUI::TreePop();
        }
        GHUI_DEMO_MARKER("Widgets/Selectables/Rendering more items on the same line");
        if (GHUI::TreeNode("Rendering more items on the same line"))
        {
            // (1) Using SetNextItemAllowOverlap()
            // (2) Using the Selectable() override that takes "bool* p_selected" parameter, the bool value is toggled automatically.
            static bool selected[3] = { false, false, false };
            GHUI::SetNextItemAllowOverlap(); GHUI::Selectable("main.c",    &selected[0]); GHUI::SameLine(); GHUI::SmallButton("Link 1");
            GHUI::SetNextItemAllowOverlap(); GHUI::Selectable("Hello.cpp", &selected[1]); GHUI::SameLine(); GHUI::SmallButton("Link 2");
            GHUI::SetNextItemAllowOverlap(); GHUI::Selectable("Hello.h",   &selected[2]); GHUI::SameLine(); GHUI::SmallButton("Link 3");
            GHUI::TreePop();
        }

        GHUI_DEMO_MARKER("Widgets/Selectables/In columns");
        if (GHUI::TreeNode("In columns"))
        {
            static bool selected[10] = {};

            if (GHUI::BeginTable("split1", 3, GHUITableFlags_Resizable | GHUITableFlags_NoSavedSettings | GHUITableFlags_Borders))
            {
                for (int i = 0; i < 10; i++)
                {
                    char label[32];
                    sprintf(label, "Item %d", i);
                    GHUI::TableNextColumn();
                    GHUI::Selectable(label, &selected[i]); // FIXME-TABLE: Selection overlap
                }
                GHUI::EndTable();
            }
            GHUI::Spacing();
            if (GHUI::BeginTable("split2", 3, GHUITableFlags_Resizable | GHUITableFlags_NoSavedSettings | GHUITableFlags_Borders))
            {
                for (int i = 0; i < 10; i++)
                {
                    char label[32];
                    sprintf(label, "Item %d", i);
                    GHUI::TableNextRow();
                    GHUI::TableNextColumn();
                    GHUI::Selectable(label, &selected[i], GHUISelectableFlags_SpanAllColumns);
                    GHUI::TableNextColumn();
                    GHUI::Text("Some other contents");
                    GHUI::TableNextColumn();
                    GHUI::Text("123456");
                }
                GHUI::EndTable();
            }
            GHUI::TreePop();
        }

        GHUI_DEMO_MARKER("Widgets/Selectables/Grid");
        if (GHUI::TreeNode("Grid"))
        {
            static char selected[4][4] = { { 1, 0, 0, 0 }, { 0, 1, 0, 0 }, { 0, 0, 1, 0 }, { 0, 0, 0, 1 } };

            // Add in a bit of silly fun...
            const float time = (float)GHUI::GetTime();
            const bool winning_state = memchr(selected, 0, sizeof(selected)) == NULL; // If all cells are selected...
            if (winning_state)
                GHUI::PushStyleVar(GHUIStyleVar_SelectableTextAlign, GHVec2(0.5f + 0.5f * cosf(time * 2.0f), 0.5f + 0.5f * sinf(time * 3.0f)));

            for (int y = 0; y < 4; y++)
                for (int x = 0; x < 4; x++)
                {
                    if (x > 0)
                        GHUI::SameLine();
                    GHUI::PushID(y * 4 + x);
                    if (GHUI::Selectable("Sailor", selected[y][x] != 0, 0, GHVec2(50, 50)))
                    {
                        // Toggle clicked cell + toggle neighbors
                        selected[y][x] ^= 1;
                        if (x > 0) { selected[y][x - 1] ^= 1; }
                        if (x < 3) { selected[y][x + 1] ^= 1; }
                        if (y > 0) { selected[y - 1][x] ^= 1; }
                        if (y < 3) { selected[y + 1][x] ^= 1; }
                    }
                    GHUI::PopID();
                }

            if (winning_state)
                GHUI::PopStyleVar();
            GHUI::TreePop();
        }
        GHUI_DEMO_MARKER("Widgets/Selectables/Alignment");
        if (GHUI::TreeNode("Alignment"))
        {
            HelpMarker(
                "By default, Selectables uses style.SelectableTextAlign but it can be overridden on a per-item "
                "basis using PushStyleVar(). You'll probably want to always keep your default situation to "
                "left-align otherwise it becomes difficult to layout multiple items on a same line");
            static bool selected[3 * 3] = { true, false, true, false, true, false, true, false, true };
            for (int y = 0; y < 3; y++)
            {
                for (int x = 0; x < 3; x++)
                {
                    GHVec2 alignment = GHVec2((float)x / 2.0f, (float)y / 2.0f);
                    char name[32];
                    sprintf(name, "(%.1f,%.1f)", alignment.x, alignment.y);
                    if (x > 0) GHUI::SameLine();
                    GHUI::PushStyleVar(GHUIStyleVar_SelectableTextAlign, alignment);
                    GHUI::Selectable(name, &selected[3 * y + x], GHUISelectableFlags_None, GHVec2(80, 80));
                    GHUI::PopStyleVar();
                }
            }
            GHUI::TreePop();
        }
        GHUI::TreePop();
    }

    // To wire InputText() with std::string or any other custom string type,
    // see the "Text Input > Resize Callback" section of this demo, and the misc/cpp/ghui_stdlib.h file.
    GHUI_DEMO_MARKER("Widgets/Text Input");
    if (GHUI::TreeNode("Text Input"))
    {
        GHUI_DEMO_MARKER("Widgets/Text Input/Multi-line Text Input");
        if (GHUI::TreeNode("Multi-line Text Input"))
        {
            // Note: we are using a fixed-sized buffer for simplicity here. See GHUIInputTextFlags_CallbackResize
            // and the code in misc/cpp/ghui_stdlib.h for how to setup InputText() for dynamically resizing strings.
            static char text[1024 * 16] =
                "/*\n"
                " The Pentium F00F bug, shorthand for F0 0F C7 C8,\n"
                " the hexadecimal encoding of one offending instruction,\n"
                " more formally, the invalid operand with locked CMPXCHG8B\n"
                " instruction bug, is a design flaw in the majority of\n"
                " Intel Pentium, Pentium MMX, and Pentium OverDrive\n"
                " processors (all in the P5 microarchitecture).\n"
                "*/\n\n"
                "label:\n"
                "\tlock cmpxchg8b eax\n";

            static GHUIInputTextFlags flags = GHUIInputTextFlags_AllowTabInput;
            HelpMarker("You can use the GHUIInputTextFlags_CallbackResize facility if you need to wire InputTextMultiline() to a dynamic string type. See misc/cpp/ghui_stdlib.h for an example. (This is not demonstrated in ghui_demo.cpp because we don't want to include <string> in here)");
            GHUI::CheckboxFlags("GHUIInputTextFlags_ReadOnly", &flags, GHUIInputTextFlags_ReadOnly);
            GHUI::CheckboxFlags("GHUIInputTextFlags_AllowTabInput", &flags, GHUIInputTextFlags_AllowTabInput);
            GHUI::CheckboxFlags("GHUIInputTextFlags_CtrlEnterForNewLine", &flags, GHUIInputTextFlags_CtrlEnterForNewLine);
            GHUI::InputTextMultiline("##source", text, GH_ARRAYSIZE(text), GHVec2(-FLT_MIN, GHUI::GetTextLineHeight() * 16), flags);
            GHUI::TreePop();
        }

        GHUI_DEMO_MARKER("Widgets/Text Input/Filtered Text Input");
        if (GHUI::TreeNode("Filtered Text Input"))
        {
            struct TextFilters
            {
                // Modify character input by altering 'data->Eventchar' (GHUIInputTextFlags_CallbackCharFilter callback)
                static int FilterCasingSwap(GHUIInputTextCallbackData* data)
                {
                    if (data->EventChar >= 'a' && data->EventChar <= 'z')       { data->EventChar -= 'a' - 'A'; } // Lowercase becomes uppercase
                    else if (data->EventChar >= 'A' && data->EventChar <= 'Z')  { data->EventChar += 'a' - 'A'; } // Uppercase becomes lowercase
                    return 0;
                }

                // Return 0 (pass) if the character is 'i' or 'm' or 'g' or 'u' or 'i', otherwise return 1 (filter out)
                static int FilterGHUILetters(GHUIInputTextCallbackData* data)
                {
                    if (data->EventChar < 256 && strchr("ghui", (char)data->EventChar))
                        return 0;
                    return 1;
                }
            };

            static char buf1[32] = ""; GHUI::InputText("default",     buf1, 32);
            static char buf2[32] = ""; GHUI::InputText("decimal",     buf2, 32, GHUIInputTextFlags_CharsDecimal);
            static char buf3[32] = ""; GHUI::InputText("hexadecimal", buf3, 32, GHUIInputTextFlags_CharsHexadecimal | GHUIInputTextFlags_CharsUppercase);
            static char buf4[32] = ""; GHUI::InputText("uppercase",   buf4, 32, GHUIInputTextFlags_CharsUppercase);
            static char buf5[32] = ""; GHUI::InputText("no blank",    buf5, 32, GHUIInputTextFlags_CharsNoBlank);
            static char buf6[32] = ""; GHUI::InputText("casing swap", buf6, 32, GHUIInputTextFlags_CallbackCharFilter, TextFilters::FilterCasingSwap); // Use CharFilter callback to replace characters.
            static char buf7[32] = ""; GHUI::InputText("\"ghui\"",   buf7, 32, GHUIInputTextFlags_CallbackCharFilter, TextFilters::FilterGHUILetters); // Use CharFilter callback to disable some characters.
            GHUI::TreePop();
        }

        GHUI_DEMO_MARKER("Widgets/Text Input/Password input");
        if (GHUI::TreeNode("Password Input"))
        {
            static char password[64] = "password123";
            GHUI::InputText("password", password, GH_ARRAYSIZE(password), GHUIInputTextFlags_Password);
            GHUI::SameLine(); HelpMarker("Display all characters as '*'.\nDisable clipboard cut and copy.\nDisable logging.\n");
            GHUI::InputTextWithHint("password (w/ hint)", "<password>", password, GH_ARRAYSIZE(password), GHUIInputTextFlags_Password);
            GHUI::InputText("password (clear)", password, GH_ARRAYSIZE(password));
            GHUI::TreePop();
        }

        GHUI_DEMO_MARKER("Widgets/Text Input/Completion, History, Edit Callbacks");
        if (GHUI::TreeNode("Completion, History, Edit Callbacks"))
        {
            struct Funcs
            {
                static int MyCallback(GHUIInputTextCallbackData* data)
                {
                    if (data->EventFlag == GHUIInputTextFlags_CallbackCompletion)
                    {
                        data->InsertChars(data->CursorPos, "..");
                    }
                    else if (data->EventFlag == GHUIInputTextFlags_CallbackHistory)
                    {
                        if (data->EventKey == GHUIKey_UpArrow)
                        {
                            data->DeleteChars(0, data->BufTextLen);
                            data->InsertChars(0, "Pressed Up!");
                            data->SelectAll();
                        }
                        else if (data->EventKey == GHUIKey_DownArrow)
                        {
                            data->DeleteChars(0, data->BufTextLen);
                            data->InsertChars(0, "Pressed Down!");
                            data->SelectAll();
                        }
                    }
                    else if (data->EventFlag == GHUIInputTextFlags_CallbackEdit)
                    {
                        // Toggle casing of first character
                        char c = data->Buf[0];
                        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) data->Buf[0] ^= 32;
                        data->BufDirty = true;

                        // Increment a counter
                        int* p_int = (int*)data->UserData;
                        *p_int = *p_int + 1;
                    }
                    return 0;
                }
            };
            static char buf1[64];
            GHUI::InputText("Completion", buf1, 64, GHUIInputTextFlags_CallbackCompletion, Funcs::MyCallback);
            GHUI::SameLine(); HelpMarker("Here we append \"..\" each time Tab is pressed. See 'Examples>Console' for a more meaningful demonstration of using this callback.");

            static char buf2[64];
            GHUI::InputText("History", buf2, 64, GHUIInputTextFlags_CallbackHistory, Funcs::MyCallback);
            GHUI::SameLine(); HelpMarker("Here we replace and select text each time Up/Down are pressed. See 'Examples>Console' for a more meaningful demonstration of using this callback.");

            static char buf3[64];
            static int edit_count = 0;
            GHUI::InputText("Edit", buf3, 64, GHUIInputTextFlags_CallbackEdit, Funcs::MyCallback, (void*)&edit_count);
            GHUI::SameLine(); HelpMarker("Here we toggle the casing of the first character on every edit + count edits.");
            GHUI::SameLine(); GHUI::Text("(%d)", edit_count);

            GHUI::TreePop();
        }

        GHUI_DEMO_MARKER("Widgets/Text Input/Resize Callback");
        if (GHUI::TreeNode("Resize Callback"))
        {
            // To wire InputText() with std::string or any other custom string type,
            // you can use the GHUIInputTextFlags_CallbackResize flag + create a custom GHUI::InputText() wrapper
            // using your preferred type. See misc/cpp/ghui_stdlib.h for an implementation of this using std::string.
            HelpMarker(
                "Using GHUIInputTextFlags_CallbackResize to wire your custom string type to InputText().\n\n"
                "See misc/cpp/ghui_stdlib.h for an implementation of this for std::string.");
            struct Funcs
            {
                static int MyResizeCallback(GHUIInputTextCallbackData* data)
                {
                    if (data->EventFlag == GHUIInputTextFlags_CallbackResize)
                    {
                        GHVector<char>* my_str = (GHVector<char>*)data->UserData;
                        GH_ASSERT(my_str->begin() == data->Buf);
                        my_str->resize(data->BufSize); // NB: On resizing calls, generally data->BufSize == data->BufTextLen + 1
                        data->Buf = my_str->begin();
                    }
                    return 0;
                }

                // Note: Because GHUI:: is a namespace you would typically add your own function into the namespace.
                // For example, you code may declare a function 'GHUI::InputText(const char* label, MyString* my_str)'
                static bool MyInputTextMultiline(const char* label, GHVector<char>* my_str, const GHVec2& size = GHVec2(0, 0), GHUIInputTextFlags flags = 0)
                {
                    GH_ASSERT((flags & GHUIInputTextFlags_CallbackResize) == 0);
                    return GHUI::InputTextMultiline(label, my_str->begin(), (size_t)my_str->size(), size, flags | GHUIInputTextFlags_CallbackResize, Funcs::MyResizeCallback, (void*)my_str);
                }
            };

            // For this demo we are using GHVector as a string container.
            // Note that because we need to store a terminating zero character, our size/capacity are 1 more
            // than usually reported by a typical string class.
            static GHVector<char> my_str;
            if (my_str.empty())
                my_str.push_back(0);
            Funcs::MyInputTextMultiline("##MyStr", &my_str, GHVec2(-FLT_MIN, GHUI::GetTextLineHeight() * 16));
            GHUI::Text("Data: %p\nSize: %d\nCapacity: %d", (void*)my_str.begin(), my_str.size(), my_str.capacity());
            GHUI::TreePop();
        }

        GHUI_DEMO_MARKER("Widgets/Text Input/Miscellaneous");
        if (GHUI::TreeNode("Miscellaneous"))
        {
            static char buf1[16];
            static GHUIInputTextFlags flags = GHUIInputTextFlags_EscapeClearsAll;
            GHUI::CheckboxFlags("GHUIInputTextFlags_EscapeClearsAll", &flags, GHUIInputTextFlags_EscapeClearsAll);
            GHUI::CheckboxFlags("GHUIInputTextFlags_ReadOnly", &flags, GHUIInputTextFlags_ReadOnly);
            GHUI::CheckboxFlags("GHUIInputTextFlags_NoUndoRedo", &flags, GHUIInputTextFlags_NoUndoRedo);
            GHUI::InputText("Hello", buf1, GH_ARRAYSIZE(buf1), flags);
            GHUI::TreePop();
        }

        GHUI::TreePop();
    }

    // Tabs
    GHUI_DEMO_MARKER("Widgets/Tabs");
    if (GHUI::TreeNode("Tabs"))
    {
        GHUI_DEMO_MARKER("Widgets/Tabs/Basic");
        if (GHUI::TreeNode("Basic"))
        {
            GHUITabBarFlags tab_bar_flags = GHUITabBarFlags_None;
            if (GHUI::BeginTabBar("MyTabBar", tab_bar_flags))
            {
                if (GHUI::BeginTabItem("Avocado"))
                {
                    GHUI::Text("This is the Avocado tab!\nblah blah blah blah blah");
                    GHUI::EndTabItem();
                }
                if (GHUI::BeginTabItem("Broccoli"))
                {
                    GHUI::Text("This is the Broccoli tab!\nblah blah blah blah blah");
                    GHUI::EndTabItem();
                }
                if (GHUI::BeginTabItem("Cucumber"))
                {
                    GHUI::Text("This is the Cucumber tab!\nblah blah blah blah blah");
                    GHUI::EndTabItem();
                }
                GHUI::EndTabBar();
            }
            GHUI::Separator();
            GHUI::TreePop();
        }

        GHUI_DEMO_MARKER("Widgets/Tabs/Advanced & Close Button");
        if (GHUI::TreeNode("Advanced & Close Button"))
        {
            // Expose a couple of the available flags. In most cases you may just call BeginTabBar() with no flags (0).
            static GHUITabBarFlags tab_bar_flags = GHUITabBarFlags_Reorderable;
            GHUI::CheckboxFlags("GHUITabBarFlags_Reorderable", &tab_bar_flags, GHUITabBarFlags_Reorderable);
            GHUI::CheckboxFlags("GHUITabBarFlags_AutoSelectNewTabs", &tab_bar_flags, GHUITabBarFlags_AutoSelectNewTabs);
            GHUI::CheckboxFlags("GHUITabBarFlags_TabListPopupButton", &tab_bar_flags, GHUITabBarFlags_TabListPopupButton);
            GHUI::CheckboxFlags("GHUITabBarFlags_NoCloseWithMiddleMouseButton", &tab_bar_flags, GHUITabBarFlags_NoCloseWithMiddleMouseButton);
            if ((tab_bar_flags & GHUITabBarFlags_FittingPolicyMask_) == 0)
                tab_bar_flags |= GHUITabBarFlags_FittingPolicyDefault_;
            if (GHUI::CheckboxFlags("GHUITabBarFlags_FittingPolicyResizeDown", &tab_bar_flags, GHUITabBarFlags_FittingPolicyResizeDown))
                tab_bar_flags &= ~(GHUITabBarFlags_FittingPolicyMask_ ^ GHUITabBarFlags_FittingPolicyResizeDown);
            if (GHUI::CheckboxFlags("GHUITabBarFlags_FittingPolicyScroll", &tab_bar_flags, GHUITabBarFlags_FittingPolicyScroll))
                tab_bar_flags &= ~(GHUITabBarFlags_FittingPolicyMask_ ^ GHUITabBarFlags_FittingPolicyScroll);

            // Tab Bar
            const char* names[4] = { "Artichoke", "Beetroot", "Celery", "Daikon" };
            static bool opened[4] = { true, true, true, true }; // Persistent user state
            for (int n = 0; n < GH_ARRAYSIZE(opened); n++)
            {
                if (n > 0) { GHUI::SameLine(); }
                GHUI::Checkbox(names[n], &opened[n]);
            }

            // Passing a bool* to BeginTabItem() is similar to passing one to Begin():
            // the underlying bool will be set to false when the tab is closed.
            if (GHUI::BeginTabBar("MyTabBar", tab_bar_flags))
            {
                for (int n = 0; n < GH_ARRAYSIZE(opened); n++)
                    if (opened[n] && GHUI::BeginTabItem(names[n], &opened[n], GHUITabItemFlags_None))
                    {
                        GHUI::Text("This is the %s tab!", names[n]);
                        if (n & 1)
                            GHUI::Text("I am an odd tab.");
                        GHUI::EndTabItem();
                    }
                GHUI::EndTabBar();
            }
            GHUI::Separator();
            GHUI::TreePop();
        }

        GHUI_DEMO_MARKER("Widgets/Tabs/TabItemButton & Leading-Trailing flags");
        if (GHUI::TreeNode("TabItemButton & Leading/Trailing flags"))
        {
            static GHVector<int> active_tabs;
            static int next_tab_id = 0;
            if (next_tab_id == 0) // Initialize with some default tabs
                for (int i = 0; i < 3; i++)
                    active_tabs.push_back(next_tab_id++);

            // TabItemButton() and Leading/Trailing flags are distinct features which we will demo together.
            // (It is possible to submit regular tabs with Leading/Trailing flags, or TabItemButton tabs without Leading/Trailing flags...
            // but they tend to make more sense together)
            static bool show_leading_button = true;
            static bool show_trailing_button = true;
            GHUI::Checkbox("Show Leading TabItemButton()", &show_leading_button);
            GHUI::Checkbox("Show Trailing TabItemButton()", &show_trailing_button);

            // Expose some other flags which are useful to showcase how they interact with Leading/Trailing tabs
            static GHUITabBarFlags tab_bar_flags = GHUITabBarFlags_AutoSelectNewTabs | GHUITabBarFlags_Reorderable | GHUITabBarFlags_FittingPolicyResizeDown;
            GHUI::CheckboxFlags("GHUITabBarFlags_TabListPopupButton", &tab_bar_flags, GHUITabBarFlags_TabListPopupButton);
            if (GHUI::CheckboxFlags("GHUITabBarFlags_FittingPolicyResizeDown", &tab_bar_flags, GHUITabBarFlags_FittingPolicyResizeDown))
                tab_bar_flags &= ~(GHUITabBarFlags_FittingPolicyMask_ ^ GHUITabBarFlags_FittingPolicyResizeDown);
            if (GHUI::CheckboxFlags("GHUITabBarFlags_FittingPolicyScroll", &tab_bar_flags, GHUITabBarFlags_FittingPolicyScroll))
                tab_bar_flags &= ~(GHUITabBarFlags_FittingPolicyMask_ ^ GHUITabBarFlags_FittingPolicyScroll);

            if (GHUI::BeginTabBar("MyTabBar", tab_bar_flags))
            {
                // Demo a Leading TabItemButton(): click the "?" button to open a menu
                if (show_leading_button)
                    if (GHUI::TabItemButton("?", GHUITabItemFlags_Leading | GHUITabItemFlags_NoTooltip))
                        GHUI::OpenPopup("MyHelpMenu");
                if (GHUI::BeginPopup("MyHelpMenu"))
                {
                    GHUI::Selectable("Hello!");
                    GHUI::EndPopup();
                }

                // Demo Trailing Tabs: click the "+" button to add a new tab (in your app you may want to use a font icon instead of the "+")
                // Note that we submit it before the regular tabs, but because of the GHUITabItemFlags_Trailing flag it will always appear at the end.
                if (show_trailing_button)
                    if (GHUI::TabItemButton("+", GHUITabItemFlags_Trailing | GHUITabItemFlags_NoTooltip))
                        active_tabs.push_back(next_tab_id++); // Add new tab

                // Submit our regular tabs
                for (int n = 0; n < active_tabs.Size; )
                {
                    bool open = true;
                    char name[16];
                    snprintf(name, GH_ARRAYSIZE(name), "%04d", active_tabs[n]);
                    if (GHUI::BeginTabItem(name, &open, GHUITabItemFlags_None))
                    {
                        GHUI::Text("This is the %s tab!", name);
                        GHUI::EndTabItem();
                    }

                    if (!open)
                        active_tabs.erase(active_tabs.Data + n);
                    else
                        n++;
                }

                GHUI::EndTabBar();
            }
            GHUI::Separator();
            GHUI::TreePop();
        }
        GHUI::TreePop();
    }

    // Plot/Graph widgets are not very good.
    // Consider using a third-party library such as GHPlot: https://github.com/epezent/implot
    // (see others https://github.com/ocornut/ghui/wiki/Useful-Extensions)
    GHUI_DEMO_MARKER("Widgets/Plotting");
    if (GHUI::TreeNode("Plotting"))
    {
        static bool animate = true;
        GHUI::Checkbox("Animate", &animate);

        // Plot as lines and plot as histogram
        GHUI_DEMO_MARKER("Widgets/Plotting/PlotLines, PlotHistogram");
        static float arr[] = { 0.6f, 0.1f, 1.0f, 0.5f, 0.92f, 0.1f, 0.2f };
        GHUI::PlotLines("Frame Times", arr, GH_ARRAYSIZE(arr));
        GHUI::PlotHistogram("Histogram", arr, GH_ARRAYSIZE(arr), 0, NULL, 0.0f, 1.0f, GHVec2(0, 80.0f));

        // Fill an array of contiguous float values to plot
        // Tip: If your float aren't contiguous but part of a structure, you can pass a pointer to your first float
        // and the sizeof() of your structure in the "stride" parameter.
        static float values[90] = {};
        static int values_offset = 0;
        static double refresh_time = 0.0;
        if (!animate || refresh_time == 0.0)
            refresh_time = GHUI::GetTime();
        while (refresh_time < GHUI::GetTime()) // Create data at fixed 60 Hz rate for the demo
        {
            static float phase = 0.0f;
            values[values_offset] = cosf(phase);
            values_offset = (values_offset + 1) % GH_ARRAYSIZE(values);
            phase += 0.10f * values_offset;
            refresh_time += 1.0f / 60.0f;
        }

        // Plots can display overlay texts
        // (in this example, we will display an average value)
        {
            float average = 0.0f;
            for (int n = 0; n < GH_ARRAYSIZE(values); n++)
                average += values[n];
            average /= (float)GH_ARRAYSIZE(values);
            char overlay[32];
            sprintf(overlay, "avg %f", average);
            GHUI::PlotLines("Lines", values, GH_ARRAYSIZE(values), values_offset, overlay, -1.0f, 1.0f, GHVec2(0, 80.0f));
        }

        // Use functions to generate output
        // FIXME: This is actually VERY awkward because current plot API only pass in indices.
        // We probably want an API passing floats and user provide sample rate/count.
        struct Funcs
        {
            static float Sin(void*, int i) { return sinf(i * 0.1f); }
            static float Saw(void*, int i) { return (i & 1) ? 1.0f : -1.0f; }
        };
        static int func_type = 0, display_count = 70;
        GHUI::SeparatorText("Functions");
        GHUI::SetNextItemWidth(GHUI::GetFontSize() * 8);
        GHUI::Combo("func", &func_type, "Sin\0Saw\0");
        GHUI::SameLine();
        GHUI::SliderInt("Sample count", &display_count, 1, 400);
        float (*func)(void*, int) = (func_type == 0) ? Funcs::Sin : Funcs::Saw;
        GHUI::PlotLines("Lines", func, NULL, display_count, 0, NULL, -1.0f, 1.0f, GHVec2(0, 80));
        GHUI::PlotHistogram("Histogram", func, NULL, display_count, 0, NULL, -1.0f, 1.0f, GHVec2(0, 80));
        GHUI::Separator();

        // Animate a simple progress bar
        GHUI_DEMO_MARKER("Widgets/Plotting/ProgressBar");
        static float progress = 0.0f, progress_dir = 1.0f;
        if (animate)
        {
            progress += progress_dir * 0.4f * GHUI::GetIO().DeltaTime;
            if (progress >= +1.1f) { progress = +1.1f; progress_dir *= -1.0f; }
            if (progress <= -0.1f) { progress = -0.1f; progress_dir *= -1.0f; }
        }

        // Typically we would use GHVec2(-1.0f,0.0f) or GHVec2(-FLT_MIN,0.0f) to use all available width,
        // or GHVec2(width,0.0f) for a specified width. GHVec2(0.0f,0.0f) uses ItemWidth.
        GHUI::ProgressBar(progress, GHVec2(0.0f, 0.0f));
        GHUI::SameLine(0.0f, GHUI::GetStyle().ItemInnerSpacing.x);
        GHUI::Text("Progress Bar");

        float progress_saturated = GH_CLAMP(progress, 0.0f, 1.0f);
        char buf[32];
        sprintf(buf, "%d/%d", (int)(progress_saturated * 1753), 1753);
        GHUI::ProgressBar(progress, GHVec2(0.f, 0.f), buf);
        GHUI::TreePop();
    }

    GHUI_DEMO_MARKER("Widgets/Color");
    if (GHUI::TreeNode("Color/Picker Widgets"))
    {
        static GHVec4 color = GHVec4(114.0f / 255.0f, 144.0f / 255.0f, 154.0f / 255.0f, 200.0f / 255.0f);

        static bool alpha_preview = true;
        static bool alpha_half_preview = false;
        static bool drag_and_drop = true;
        static bool options_menu = true;
        static bool hdr = false;
        GHUI::SeparatorText("Options");
        GHUI::Checkbox("With Alpha Preview", &alpha_preview);
        GHUI::Checkbox("With Half Alpha Preview", &alpha_half_preview);
        GHUI::Checkbox("With Drag and Drop", &drag_and_drop);
        GHUI::Checkbox("With Options Menu", &options_menu); GHUI::SameLine(); HelpMarker("Right-click on the individual color widget to show options.");
        GHUI::Checkbox("With HDR", &hdr); GHUI::SameLine(); HelpMarker("Currently all this does is to lift the 0..1 limits on dragging widgets.");
        GHUIColorEditFlags misc_flags = (hdr ? GHUIColorEditFlags_HDR : 0) | (drag_and_drop ? 0 : GHUIColorEditFlags_NoDragDrop) | (alpha_half_preview ? GHUIColorEditFlags_AlphaPreviewHalf : (alpha_preview ? GHUIColorEditFlags_AlphaPreview : 0)) | (options_menu ? 0 : GHUIColorEditFlags_NoOptions);

        GHUI_DEMO_MARKER("Widgets/Color/ColorEdit");
        GHUI::SeparatorText("Inline color editor");
        GHUI::Text("Color widget:");
        GHUI::SameLine(); HelpMarker(
            "Click on the color square to open a color picker.\n"
            "CTRL+click on individual component to input value.\n");
        GHUI::ColorEdit3("MyColor##1", (float*)&color, misc_flags);

        GHUI_DEMO_MARKER("Widgets/Color/ColorEdit (HSV, with Alpha)");
        GHUI::Text("Color widget HSV with Alpha:");
        GHUI::ColorEdit4("MyColor##2", (float*)&color, GHUIColorEditFlags_DisplayHSV | misc_flags);

        GHUI_DEMO_MARKER("Widgets/Color/ColorEdit (float display)");
        GHUI::Text("Color widget with Float Display:");
        GHUI::ColorEdit4("MyColor##2f", (float*)&color, GHUIColorEditFlags_Float | misc_flags);

        GHUI_DEMO_MARKER("Widgets/Color/ColorButton (with Picker)");
        GHUI::Text("Color button with Picker:");
        GHUI::SameLine(); HelpMarker(
            "With the GHUIColorEditFlags_NoInputs flag you can hide all the slider/text inputs.\n"
            "With the GHUIColorEditFlags_NoLabel flag you can pass a non-empty label which will only "
            "be used for the tooltip and picker popup.");
        GHUI::ColorEdit4("MyColor##3", (float*)&color, GHUIColorEditFlags_NoInputs | GHUIColorEditFlags_NoLabel | misc_flags);

        GHUI_DEMO_MARKER("Widgets/Color/ColorButton (with custom Picker popup)");
        GHUI::Text("Color button with Custom Picker Popup:");

        // Generate a default palette. The palette will persist and can be edited.
        static bool saved_palette_init = true;
        static GHVec4 saved_palette[32] = {};
        if (saved_palette_init)
        {
            for (int n = 0; n < GH_ARRAYSIZE(saved_palette); n++)
            {
                GHUI::ColorConvertHSVtoRGB(n / 31.0f, 0.8f, 0.8f,
                    saved_palette[n].x, saved_palette[n].y, saved_palette[n].z);
                saved_palette[n].w = 1.0f; // Alpha
            }
            saved_palette_init = false;
        }

        static GHVec4 backup_color;
        bool open_popup = GHUI::ColorButton("MyColor##3b", color, misc_flags);
        GHUI::SameLine(0, GHUI::GetStyle().ItemInnerSpacing.x);
        open_popup |= GHUI::Button("Palette");
        if (open_popup)
        {
            GHUI::OpenPopup("mypicker");
            backup_color = color;
        }
        if (GHUI::BeginPopup("mypicker"))
        {
            GHUI::Text("MY CUSTOM COLOR PICKER WITH AN AMAZING PALETTE!");
            GHUI::Separator();
            GHUI::ColorPicker4("##picker", (float*)&color, misc_flags | GHUIColorEditFlags_NoSidePreview | GHUIColorEditFlags_NoSmallPreview);
            GHUI::SameLine();

            GHUI::BeginGroup(); // Lock X position
            GHUI::Text("Current");
            GHUI::ColorButton("##current", color, GHUIColorEditFlags_NoPicker | GHUIColorEditFlags_AlphaPreviewHalf, GHVec2(60, 40));
            GHUI::Text("Previous");
            if (GHUI::ColorButton("##previous", backup_color, GHUIColorEditFlags_NoPicker | GHUIColorEditFlags_AlphaPreviewHalf, GHVec2(60, 40)))
                color = backup_color;
            GHUI::Separator();
            GHUI::Text("Palette");
            for (int n = 0; n < GH_ARRAYSIZE(saved_palette); n++)
            {
                GHUI::PushID(n);
                if ((n % 8) != 0)
                    GHUI::SameLine(0.0f, GHUI::GetStyle().ItemSpacing.y);

                GHUIColorEditFlags palette_button_flags = GHUIColorEditFlags_NoAlpha | GHUIColorEditFlags_NoPicker | GHUIColorEditFlags_NoTooltip;
                if (GHUI::ColorButton("##palette", saved_palette[n], palette_button_flags, GHVec2(20, 20)))
                    color = GHVec4(saved_palette[n].x, saved_palette[n].y, saved_palette[n].z, color.w); // Preserve alpha!

                // Allow user to drop colors into each palette entry. Note that ColorButton() is already a
                // drag source by default, unless specifying the GHUIColorEditFlags_NoDragDrop flag.
                if (GHUI::BeginDragDropTarget())
                {
                    if (const GHUIPayload* payload = GHUI::AcceptDragDropPayload(GHUI_PAYLOAD_TYPE_COLOR_3F))
                        memcpy((float*)&saved_palette[n], payload->Data, sizeof(float) * 3);
                    if (const GHUIPayload* payload = GHUI::AcceptDragDropPayload(GHUI_PAYLOAD_TYPE_COLOR_4F))
                        memcpy((float*)&saved_palette[n], payload->Data, sizeof(float) * 4);
                    GHUI::EndDragDropTarget();
                }

                GHUI::PopID();
            }
            GHUI::EndGroup();
            GHUI::EndPopup();
        }

        GHUI_DEMO_MARKER("Widgets/Color/ColorButton (simple)");
        GHUI::Text("Color button only:");
        static bool no_border = false;
        GHUI::Checkbox("GHUIColorEditFlags_NoBorder", &no_border);
        GHUI::ColorButton("MyColor##3c", *(GHVec4*)&color, misc_flags | (no_border ? GHUIColorEditFlags_NoBorder : 0), GHVec2(80, 80));

        GHUI_DEMO_MARKER("Widgets/Color/ColorPicker");
        GHUI::SeparatorText("Color picker");
        static bool alpha = true;
        static bool alpha_bar = true;
        static bool side_preview = true;
        static bool ref_color = false;
        static GHVec4 ref_color_v(1.0f, 0.0f, 1.0f, 0.5f);
        static int display_mode = 0;
        static int picker_mode = 0;
        GHUI::Checkbox("With Alpha", &alpha);
        GHUI::Checkbox("With Alpha Bar", &alpha_bar);
        GHUI::Checkbox("With Side Preview", &side_preview);
        if (side_preview)
        {
            GHUI::SameLine();
            GHUI::Checkbox("With Ref Color", &ref_color);
            if (ref_color)
            {
                GHUI::SameLine();
                GHUI::ColorEdit4("##RefColor", &ref_color_v.x, GHUIColorEditFlags_NoInputs | misc_flags);
            }
        }
        GHUI::Combo("Display Mode", &display_mode, "Auto/Current\0None\0RGB Only\0HSV Only\0Hex Only\0");
        GHUI::SameLine(); HelpMarker(
            "ColorEdit defaults to displaying RGB inputs if you don't specify a display mode, "
            "but the user can change it with a right-click on those inputs.\n\nColorPicker defaults to displaying RGB+HSV+Hex "
            "if you don't specify a display mode.\n\nYou can change the defaults using SetColorEditOptions().");
        GHUI::SameLine(); HelpMarker("When not specified explicitly (Auto/Current mode), user can right-click the picker to change mode.");
        GHUIColorEditFlags flags = misc_flags;
        if (!alpha)            flags |= GHUIColorEditFlags_NoAlpha;        // This is by default if you call ColorPicker3() instead of ColorPicker4()
        if (alpha_bar)         flags |= GHUIColorEditFlags_AlphaBar;
        if (!side_preview)     flags |= GHUIColorEditFlags_NoSidePreview;
        if (picker_mode == 1)  flags |= GHUIColorEditFlags_PickerHueBar;
        if (picker_mode == 2)  flags |= GHUIColorEditFlags_PickerHueWheel;
        if (display_mode == 1) flags |= GHUIColorEditFlags_NoInputs;       // Disable all RGB/HSV/Hex displays
        if (display_mode == 2) flags |= GHUIColorEditFlags_DisplayRGB;     // Override display mode
        if (display_mode == 3) flags |= GHUIColorEditFlags_DisplayHSV;
        if (display_mode == 4) flags |= GHUIColorEditFlags_DisplayHex;
        GHUI::ColorPicker4("MyColor##4", (float*)&color, flags, ref_color ? &ref_color_v.x : NULL);

        GHUI::Text("Set defaults in code:");
        GHUI::SameLine(); HelpMarker(
            "SetColorEditOptions() is designed to allow you to set boot-time default.\n"
            "We don't have Push/Pop functions because you can force options on a per-widget basis if needed,"
            "and the user can change non-forced ones with the options menu.\nWe don't have a getter to avoid"
            "encouraging you to persistently save values that aren't forward-compatible.");
        if (GHUI::Button("Default: Uint8 + HSV + Hue Bar"))
            GHUI::SetColorEditOptions(GHUIColorEditFlags_Uint8 | GHUIColorEditFlags_DisplayHSV | GHUIColorEditFlags_PickerHueBar);
        if (GHUI::Button("Default: Float + HDR + Hue Wheel"))
            GHUI::SetColorEditOptions(GHUIColorEditFlags_Float | GHUIColorEditFlags_HDR | GHUIColorEditFlags_PickerHueWheel);

        // Always both a small version of both types of pickers (to make it more visible in the demo to people who are skimming quickly through it)
        GHUI::Text("Both types:");
        float w = (GHUI::GetContentRegionAvail().x - GHUI::GetStyle().ItemSpacing.y) * 0.40f;
        GHUI::SetNextItemWidth(w);
        GHUI::ColorPicker3("##MyColor##5", (float*)&color, GHUIColorEditFlags_PickerHueBar | GHUIColorEditFlags_NoSidePreview | GHUIColorEditFlags_NoInputs | GHUIColorEditFlags_NoAlpha);
        GHUI::SameLine();
        GHUI::SetNextItemWidth(w);
        GHUI::ColorPicker3("##MyColor##6", (float*)&color, GHUIColorEditFlags_PickerHueWheel | GHUIColorEditFlags_NoSidePreview | GHUIColorEditFlags_NoInputs | GHUIColorEditFlags_NoAlpha);

        // HSV encoded support (to avoid RGB<>HSV round trips and singularities when S==0 or V==0)
        static GHVec4 color_hsv(0.23f, 1.0f, 1.0f, 1.0f); // Stored as HSV!
        GHUI::Spacing();
        GHUI::Text("HSV encoded colors");
        GHUI::SameLine(); HelpMarker(
            "By default, colors are given to ColorEdit and ColorPicker in RGB, but GHUIColorEditFlags_InputHSV"
            "allows you to store colors as HSV and pass them to ColorEdit and ColorPicker as HSV. This comes with the"
            "added benefit that you can manipulate hue values with the picker even when saturation or value are zero.");
        GHUI::Text("Color widget with InputHSV:");
        GHUI::ColorEdit4("HSV shown as RGB##1", (float*)&color_hsv, GHUIColorEditFlags_DisplayRGB | GHUIColorEditFlags_InputHSV | GHUIColorEditFlags_Float);
        GHUI::ColorEdit4("HSV shown as HSV##1", (float*)&color_hsv, GHUIColorEditFlags_DisplayHSV | GHUIColorEditFlags_InputHSV | GHUIColorEditFlags_Float);
        GHUI::DragFloat4("Raw HSV values", (float*)&color_hsv, 0.01f, 0.0f, 1.0f);

        GHUI::TreePop();
    }

    GHUI_DEMO_MARKER("Widgets/Drag and Slider Flags");
    if (GHUI::TreeNode("Drag/Slider Flags"))
    {
        // Demonstrate using advanced flags for DragXXX and SliderXXX functions. Note that the flags are the same!
        static GHUISliderFlags flags = GHUISliderFlags_None;
        GHUI::CheckboxFlags("GHUISliderFlags_AlwaysClamp", &flags, GHUISliderFlags_AlwaysClamp);
        GHUI::SameLine(); HelpMarker("Always clamp value to min/max bounds (if any) when input manually with CTRL+Click.");
        GHUI::CheckboxFlags("GHUISliderFlags_Logarithmic", &flags, GHUISliderFlags_Logarithmic);
        GHUI::SameLine(); HelpMarker("Enable logarithmic editing (more precision for small values).");
        GHUI::CheckboxFlags("GHUISliderFlags_NoRoundToFormat", &flags, GHUISliderFlags_NoRoundToFormat);
        GHUI::SameLine(); HelpMarker("Disable rounding underlying value to match precision of the format string (e.g. %.3f values are rounded to those 3 digits).");
        GHUI::CheckboxFlags("GHUISliderFlags_NoInput", &flags, GHUISliderFlags_NoInput);
        GHUI::SameLine(); HelpMarker("Disable CTRL+Click or Enter key allowing to input text directly into the widget.");

        // Drags
        static float drag_f = 0.5f;
        static int drag_i = 50;
        GHUI::Text("Underlying float value: %f", drag_f);
        GHUI::DragFloat("DragFloat (0 -> 1)", &drag_f, 0.005f, 0.0f, 1.0f, "%.3f", flags);
        GHUI::DragFloat("DragFloat (0 -> +inf)", &drag_f, 0.005f, 0.0f, FLT_MAX, "%.3f", flags);
        GHUI::DragFloat("DragFloat (-inf -> 1)", &drag_f, 0.005f, -FLT_MAX, 1.0f, "%.3f", flags);
        GHUI::DragFloat("DragFloat (-inf -> +inf)", &drag_f, 0.005f, -FLT_MAX, +FLT_MAX, "%.3f", flags);
        GHUI::DragInt("DragInt (0 -> 100)", &drag_i, 0.5f, 0, 100, "%d", flags);

        // Sliders
        static float slider_f = 0.5f;
        static int slider_i = 50;
        GHUI::Text("Underlying float value: %f", slider_f);
        GHUI::SliderFloat("SliderFloat (0 -> 1)", &slider_f, 0.0f, 1.0f, "%.3f", flags);
        GHUI::SliderInt("SliderInt (0 -> 100)", &slider_i, 0, 100, "%d", flags);

        GHUI::TreePop();
    }

    GHUI_DEMO_MARKER("Widgets/Range Widgets");
    if (GHUI::TreeNode("Range Widgets"))
    {
        static float begin = 10, end = 90;
        static int begin_i = 100, end_i = 1000;
        GHUI::DragFloatRange2("range float", &begin, &end, 0.25f, 0.0f, 100.0f, "Min: %.1f %%", "Max: %.1f %%", GHUISliderFlags_AlwaysClamp);
        GHUI::DragIntRange2("range int", &begin_i, &end_i, 5, 0, 1000, "Min: %d units", "Max: %d units");
        GHUI::DragIntRange2("range int (no bounds)", &begin_i, &end_i, 5, 0, 0, "Min: %d units", "Max: %d units");
        GHUI::TreePop();
    }

    GHUI_DEMO_MARKER("Widgets/Data Types");
    if (GHUI::TreeNode("Data Types"))
    {
        // DragScalar/InputScalar/SliderScalar functions allow various data types
        // - signed/unsigned
        // - 8/16/32/64-bits
        // - integer/float/double
        // To avoid polluting the public API with all possible combinations, we use the GHUIDataType enum
        // to pass the type, and passing all arguments by pointer.
        // This is the reason the test code below creates local variables to hold "zero" "one" etc. for each type.
        // In practice, if you frequently use a given type that is not covered by the normal API entry points,
        // you can wrap it yourself inside a 1 line function which can take typed argument as value instead of void*,
        // and then pass their address to the generic function. For example:
        //   bool MySliderU64(const char *label, u64* value, u64 min = 0, u64 max = 0, const char* format = "%lld")
        //   {
        //      return SliderScalar(label, GHUIDataType_U64, value, &min, &max, format);
        //   }

        // Setup limits (as helper variables so we can take their address, as explained above)
        // Note: SliderScalar() functions have a maximum usable range of half the natural type maximum, hence the /2.
        #ifndef LLONG_MIN
        GHS64 LLONG_MIN = -9223372036854775807LL - 1;
        GHS64 LLONG_MAX = 9223372036854775807LL;
        GHU64 ULLONG_MAX = (2ULL * 9223372036854775807LL + 1);
        #endif
        const char    s8_zero  = 0,   s8_one  = 1,   s8_fifty  = 50, s8_min  = -128,        s8_max = 127;
        const GHU8    u8_zero  = 0,   u8_one  = 1,   u8_fifty  = 50, u8_min  = 0,           u8_max = 255;
        const short   s16_zero = 0,   s16_one = 1,   s16_fifty = 50, s16_min = -32768,      s16_max = 32767;
        const GHU16   u16_zero = 0,   u16_one = 1,   u16_fifty = 50, u16_min = 0,           u16_max = 65535;
        const GHS32   s32_zero = 0,   s32_one = 1,   s32_fifty = 50, s32_min = INT_MIN/2,   s32_max = INT_MAX/2,    s32_hi_a = INT_MAX/2 - 100,    s32_hi_b = INT_MAX/2;
        const GHU32   u32_zero = 0,   u32_one = 1,   u32_fifty = 50, u32_min = 0,           u32_max = UINT_MAX/2,   u32_hi_a = UINT_MAX/2 - 100,   u32_hi_b = UINT_MAX/2;
        const GHS64   s64_zero = 0,   s64_one = 1,   s64_fifty = 50, s64_min = LLONG_MIN/2, s64_max = LLONG_MAX/2,  s64_hi_a = LLONG_MAX/2 - 100,  s64_hi_b = LLONG_MAX/2;
        const GHU64   u64_zero = 0,   u64_one = 1,   u64_fifty = 50, u64_min = 0,           u64_max = ULLONG_MAX/2, u64_hi_a = ULLONG_MAX/2 - 100, u64_hi_b = ULLONG_MAX/2;
        const float   f32_zero = 0.f, f32_one = 1.f, f32_lo_a = -10000000000.0f, f32_hi_a = +10000000000.0f;
        const double  f64_zero = 0.,  f64_one = 1.,  f64_lo_a = -1000000000000000.0, f64_hi_a = +1000000000000000.0;

        // State
        static char   s8_v  = 127;
        static GHU8   u8_v  = 255;
        static short  s16_v = 32767;
        static GHU16  u16_v = 65535;
        static GHS32  s32_v = -1;
        static GHU32  u32_v = (GHU32)-1;
        static GHS64  s64_v = -1;
        static GHU64  u64_v = (GHU64)-1;
        static float  f32_v = 0.123f;
        static double f64_v = 90000.01234567890123456789;

        const float drag_speed = 0.2f;
        static bool drag_clamp = false;
        GHUI_DEMO_MARKER("Widgets/Data Types/Drags");
        GHUI::SeparatorText("Drags");
        GHUI::Checkbox("Clamp integers to 0..50", &drag_clamp);
        GHUI::SameLine(); HelpMarker(
            "As with every widget in ghui, we never modify values unless there is a user interaction.\n"
            "You can override the clamping limits by using CTRL+Click to input a value.");
        GHUI::DragScalar("drag s8",        GHUIDataType_S8,     &s8_v,  drag_speed, drag_clamp ? &s8_zero  : NULL, drag_clamp ? &s8_fifty  : NULL);
        GHUI::DragScalar("drag u8",        GHUIDataType_U8,     &u8_v,  drag_speed, drag_clamp ? &u8_zero  : NULL, drag_clamp ? &u8_fifty  : NULL, "%u ms");
        GHUI::DragScalar("drag s16",       GHUIDataType_S16,    &s16_v, drag_speed, drag_clamp ? &s16_zero : NULL, drag_clamp ? &s16_fifty : NULL);
        GHUI::DragScalar("drag u16",       GHUIDataType_U16,    &u16_v, drag_speed, drag_clamp ? &u16_zero : NULL, drag_clamp ? &u16_fifty : NULL, "%u ms");
        GHUI::DragScalar("drag s32",       GHUIDataType_S32,    &s32_v, drag_speed, drag_clamp ? &s32_zero : NULL, drag_clamp ? &s32_fifty : NULL);
        GHUI::DragScalar("drag s32 hex",   GHUIDataType_S32,    &s32_v, drag_speed, drag_clamp ? &s32_zero : NULL, drag_clamp ? &s32_fifty : NULL, "0x%08X");
        GHUI::DragScalar("drag u32",       GHUIDataType_U32,    &u32_v, drag_speed, drag_clamp ? &u32_zero : NULL, drag_clamp ? &u32_fifty : NULL, "%u ms");
        GHUI::DragScalar("drag s64",       GHUIDataType_S64,    &s64_v, drag_speed, drag_clamp ? &s64_zero : NULL, drag_clamp ? &s64_fifty : NULL);
        GHUI::DragScalar("drag u64",       GHUIDataType_U64,    &u64_v, drag_speed, drag_clamp ? &u64_zero : NULL, drag_clamp ? &u64_fifty : NULL);
        GHUI::DragScalar("drag float",     GHUIDataType_Float,  &f32_v, 0.005f,  &f32_zero, &f32_one, "%f");
        GHUI::DragScalar("drag float log", GHUIDataType_Float,  &f32_v, 0.005f,  &f32_zero, &f32_one, "%f", GHUISliderFlags_Logarithmic);
        GHUI::DragScalar("drag double",    GHUIDataType_Double, &f64_v, 0.0005f, &f64_zero, NULL,     "%.10f grams");
        GHUI::DragScalar("drag double log",GHUIDataType_Double, &f64_v, 0.0005f, &f64_zero, &f64_one, "0 < %.10f < 1", GHUISliderFlags_Logarithmic);

        GHUI_DEMO_MARKER("Widgets/Data Types/Sliders");
        GHUI::SeparatorText("Sliders");
        GHUI::SliderScalar("slider s8 full",       GHUIDataType_S8,     &s8_v,  &s8_min,   &s8_max,   "%d");
        GHUI::SliderScalar("slider u8 full",       GHUIDataType_U8,     &u8_v,  &u8_min,   &u8_max,   "%u");
        GHUI::SliderScalar("slider s16 full",      GHUIDataType_S16,    &s16_v, &s16_min,  &s16_max,  "%d");
        GHUI::SliderScalar("slider u16 full",      GHUIDataType_U16,    &u16_v, &u16_min,  &u16_max,  "%u");
        GHUI::SliderScalar("slider s32 low",       GHUIDataType_S32,    &s32_v, &s32_zero, &s32_fifty,"%d");
        GHUI::SliderScalar("slider s32 high",      GHUIDataType_S32,    &s32_v, &s32_hi_a, &s32_hi_b, "%d");
        GHUI::SliderScalar("slider s32 full",      GHUIDataType_S32,    &s32_v, &s32_min,  &s32_max,  "%d");
        GHUI::SliderScalar("slider s32 hex",       GHUIDataType_S32,    &s32_v, &s32_zero, &s32_fifty, "0x%04X");
        GHUI::SliderScalar("slider u32 low",       GHUIDataType_U32,    &u32_v, &u32_zero, &u32_fifty,"%u");
        GHUI::SliderScalar("slider u32 high",      GHUIDataType_U32,    &u32_v, &u32_hi_a, &u32_hi_b, "%u");
        GHUI::SliderScalar("slider u32 full",      GHUIDataType_U32,    &u32_v, &u32_min,  &u32_max,  "%u");
        GHUI::SliderScalar("slider s64 low",       GHUIDataType_S64,    &s64_v, &s64_zero, &s64_fifty,"%" PRId64);
        GHUI::SliderScalar("slider s64 high",      GHUIDataType_S64,    &s64_v, &s64_hi_a, &s64_hi_b, "%" PRId64);
        GHUI::SliderScalar("slider s64 full",      GHUIDataType_S64,    &s64_v, &s64_min,  &s64_max,  "%" PRId64);
        GHUI::SliderScalar("slider u64 low",       GHUIDataType_U64,    &u64_v, &u64_zero, &u64_fifty,"%" PRIu64 " ms");
        GHUI::SliderScalar("slider u64 high",      GHUIDataType_U64,    &u64_v, &u64_hi_a, &u64_hi_b, "%" PRIu64 " ms");
        GHUI::SliderScalar("slider u64 full",      GHUIDataType_U64,    &u64_v, &u64_min,  &u64_max,  "%" PRIu64 " ms");
        GHUI::SliderScalar("slider float low",     GHUIDataType_Float,  &f32_v, &f32_zero, &f32_one);
        GHUI::SliderScalar("slider float low log", GHUIDataType_Float,  &f32_v, &f32_zero, &f32_one,  "%.10f", GHUISliderFlags_Logarithmic);
        GHUI::SliderScalar("slider float high",    GHUIDataType_Float,  &f32_v, &f32_lo_a, &f32_hi_a, "%e");
        GHUI::SliderScalar("slider double low",    GHUIDataType_Double, &f64_v, &f64_zero, &f64_one,  "%.10f grams");
        GHUI::SliderScalar("slider double low log",GHUIDataType_Double, &f64_v, &f64_zero, &f64_one,  "%.10f", GHUISliderFlags_Logarithmic);
        GHUI::SliderScalar("slider double high",   GHUIDataType_Double, &f64_v, &f64_lo_a, &f64_hi_a, "%e grams");

        GHUI::SeparatorText("Sliders (reverse)");
        GHUI::SliderScalar("slider s8 reverse",    GHUIDataType_S8,   &s8_v,  &s8_max,    &s8_min,   "%d");
        GHUI::SliderScalar("slider u8 reverse",    GHUIDataType_U8,   &u8_v,  &u8_max,    &u8_min,   "%u");
        GHUI::SliderScalar("slider s32 reverse",   GHUIDataType_S32,  &s32_v, &s32_fifty, &s32_zero, "%d");
        GHUI::SliderScalar("slider u32 reverse",   GHUIDataType_U32,  &u32_v, &u32_fifty, &u32_zero, "%u");
        GHUI::SliderScalar("slider s64 reverse",   GHUIDataType_S64,  &s64_v, &s64_fifty, &s64_zero, "%" PRId64);
        GHUI::SliderScalar("slider u64 reverse",   GHUIDataType_U64,  &u64_v, &u64_fifty, &u64_zero, "%" PRIu64 " ms");

        GHUI_DEMO_MARKER("Widgets/Data Types/Inputs");
        static bool inputs_step = true;
        GHUI::SeparatorText("Inputs");
        GHUI::Checkbox("Show step buttons", &inputs_step);
        GHUI::InputScalar("input s8",      GHUIDataType_S8,     &s8_v,  inputs_step ? &s8_one  : NULL, NULL, "%d");
        GHUI::InputScalar("input u8",      GHUIDataType_U8,     &u8_v,  inputs_step ? &u8_one  : NULL, NULL, "%u");
        GHUI::InputScalar("input s16",     GHUIDataType_S16,    &s16_v, inputs_step ? &s16_one : NULL, NULL, "%d");
        GHUI::InputScalar("input u16",     GHUIDataType_U16,    &u16_v, inputs_step ? &u16_one : NULL, NULL, "%u");
        GHUI::InputScalar("input s32",     GHUIDataType_S32,    &s32_v, inputs_step ? &s32_one : NULL, NULL, "%d");
        GHUI::InputScalar("input s32 hex", GHUIDataType_S32,    &s32_v, inputs_step ? &s32_one : NULL, NULL, "%04X");
        GHUI::InputScalar("input u32",     GHUIDataType_U32,    &u32_v, inputs_step ? &u32_one : NULL, NULL, "%u");
        GHUI::InputScalar("input u32 hex", GHUIDataType_U32,    &u32_v, inputs_step ? &u32_one : NULL, NULL, "%08X");
        GHUI::InputScalar("input s64",     GHUIDataType_S64,    &s64_v, inputs_step ? &s64_one : NULL);
        GHUI::InputScalar("input u64",     GHUIDataType_U64,    &u64_v, inputs_step ? &u64_one : NULL);
        GHUI::InputScalar("input float",   GHUIDataType_Float,  &f32_v, inputs_step ? &f32_one : NULL);
        GHUI::InputScalar("input double",  GHUIDataType_Double, &f64_v, inputs_step ? &f64_one : NULL);

        GHUI::TreePop();
    }

    GHUI_DEMO_MARKER("Widgets/Multi-component Widgets");
    if (GHUI::TreeNode("Multi-component Widgets"))
    {
        static float vec4f[4] = { 0.10f, 0.20f, 0.30f, 0.44f };
        static int vec4i[4] = { 1, 5, 100, 255 };

        GHUI::SeparatorText("2-wide");
        GHUI::InputFloat2("input float2", vec4f);
        GHUI::DragFloat2("drag float2", vec4f, 0.01f, 0.0f, 1.0f);
        GHUI::SliderFloat2("slider float2", vec4f, 0.0f, 1.0f);
        GHUI::InputInt2("input int2", vec4i);
        GHUI::DragInt2("drag int2", vec4i, 1, 0, 255);
        GHUI::SliderInt2("slider int2", vec4i, 0, 255);

        GHUI::SeparatorText("3-wide");
        GHUI::InputFloat3("input float3", vec4f);
        GHUI::DragFloat3("drag float3", vec4f, 0.01f, 0.0f, 1.0f);
        GHUI::SliderFloat3("slider float3", vec4f, 0.0f, 1.0f);
        GHUI::InputInt3("input int3", vec4i);
        GHUI::DragInt3("drag int3", vec4i, 1, 0, 255);
        GHUI::SliderInt3("slider int3", vec4i, 0, 255);

        GHUI::SeparatorText("4-wide");
        GHUI::InputFloat4("input float4", vec4f);
        GHUI::DragFloat4("drag float4", vec4f, 0.01f, 0.0f, 1.0f);
        GHUI::SliderFloat4("slider float4", vec4f, 0.0f, 1.0f);
        GHUI::InputInt4("input int4", vec4i);
        GHUI::DragInt4("drag int4", vec4i, 1, 0, 255);
        GHUI::SliderInt4("slider int4", vec4i, 0, 255);

        GHUI::TreePop();
    }

    GHUI_DEMO_MARKER("Widgets/Vertical Sliders");
    if (GHUI::TreeNode("Vertical Sliders"))
    {
        const float spacing = 4;
        GHUI::PushStyleVar(GHUIStyleVar_ItemSpacing, GHVec2(spacing, spacing));

        static int int_value = 0;
        GHUI::VSliderInt("##int", GHVec2(18, 160), &int_value, 0, 5);
        GHUI::SameLine();

        static float values[7] = { 0.0f, 0.60f, 0.35f, 0.9f, 0.70f, 0.20f, 0.0f };
        GHUI::PushID("set1");
        for (int i = 0; i < 7; i++)
        {
            if (i > 0) GHUI::SameLine();
            GHUI::PushID(i);
            GHUI::PushStyleColor(GHUICol_FrameBg, (GHVec4)GHColor::HSV(i / 7.0f, 0.5f, 0.5f));
            GHUI::PushStyleColor(GHUICol_FrameBgHovered, (GHVec4)GHColor::HSV(i / 7.0f, 0.6f, 0.5f));
            GHUI::PushStyleColor(GHUICol_FrameBgActive, (GHVec4)GHColor::HSV(i / 7.0f, 0.7f, 0.5f));
            GHUI::PushStyleColor(GHUICol_SliderGrab, (GHVec4)GHColor::HSV(i / 7.0f, 0.9f, 0.9f));
            GHUI::VSliderFloat("##v", GHVec2(18, 160), &values[i], 0.0f, 1.0f, "");
            if (GHUI::IsItemActive() || GHUI::IsItemHovered())
                GHUI::SetTooltip("%.3f", values[i]);
            GHUI::PopStyleColor(4);
            GHUI::PopID();
        }
        GHUI::PopID();

        GHUI::SameLine();
        GHUI::PushID("set2");
        static float values2[4] = { 0.20f, 0.80f, 0.40f, 0.25f };
        const int rows = 3;
        const GHVec2 small_slider_size(18, (float)(int)((160.0f - (rows - 1) * spacing) / rows));
        for (int nx = 0; nx < 4; nx++)
        {
            if (nx > 0) GHUI::SameLine();
            GHUI::BeginGroup();
            for (int ny = 0; ny < rows; ny++)
            {
                GHUI::PushID(nx * rows + ny);
                GHUI::VSliderFloat("##v", small_slider_size, &values2[nx], 0.0f, 1.0f, "");
                if (GHUI::IsItemActive() || GHUI::IsItemHovered())
                    GHUI::SetTooltip("%.3f", values2[nx]);
                GHUI::PopID();
            }
            GHUI::EndGroup();
        }
        GHUI::PopID();

        GHUI::SameLine();
        GHUI::PushID("set3");
        for (int i = 0; i < 4; i++)
        {
            if (i > 0) GHUI::SameLine();
            GHUI::PushID(i);
            GHUI::PushStyleVar(GHUIStyleVar_GrabMinSize, 40);
            GHUI::VSliderFloat("##v", GHVec2(40, 160), &values[i], 0.0f, 1.0f, "%.2f\nsec");
            GHUI::PopStyleVar();
            GHUI::PopID();
        }
        GHUI::PopID();
        GHUI::PopStyleVar();
        GHUI::TreePop();
    }

    GHUI_DEMO_MARKER("Widgets/Drag and drop");
    if (GHUI::TreeNode("Drag and Drop"))
    {
        GHUI_DEMO_MARKER("Widgets/Drag and drop/Standard widgets");
        if (GHUI::TreeNode("Drag and drop in standard widgets"))
        {
            // ColorEdit widgets automatically act as drag source and drag target.
            // They are using standardized payload strings GHUI_PAYLOAD_TYPE_COLOR_3F and GHUI_PAYLOAD_TYPE_COLOR_4F
            // to allow your own widgets to use colors in their drag and drop interaction.
            // Also see 'Demo->Widgets->Color/Picker Widgets->Palette' demo.
            HelpMarker("You can drag from the color squares.");
            static float col1[3] = { 1.0f, 0.0f, 0.2f };
            static float col2[4] = { 0.4f, 0.7f, 0.0f, 0.5f };
            GHUI::ColorEdit3("color 1", col1);
            GHUI::ColorEdit4("color 2", col2);
            GHUI::TreePop();
        }

        GHUI_DEMO_MARKER("Widgets/Drag and drop/Copy-swap items");
        if (GHUI::TreeNode("Drag and drop to copy/swap items"))
        {
            enum Mode
            {
                Mode_Copy,
                Mode_Move,
                Mode_Swap
            };
            static int mode = 0;
            if (GHUI::RadioButton("Copy", mode == Mode_Copy)) { mode = Mode_Copy; } GHUI::SameLine();
            if (GHUI::RadioButton("Move", mode == Mode_Move)) { mode = Mode_Move; } GHUI::SameLine();
            if (GHUI::RadioButton("Swap", mode == Mode_Swap)) { mode = Mode_Swap; }
            static const char* names[9] =
            {
                "Bobby", "Beatrice", "Betty",
                "Brianna", "Barry", "Bernard",
                "Bibi", "Blaine", "Bryn"
            };
            for (int n = 0; n < GH_ARRAYSIZE(names); n++)
            {
                GHUI::PushID(n);
                if ((n % 3) != 0)
                    GHUI::SameLine();
                GHUI::Button(names[n], GHVec2(60, 60));

                // Our buttons are both drag sources and drag targets here!
                if (GHUI::BeginDragDropSource(GHUIDragDropFlags_None))
                {
                    // Set payload to carry the index of our item (could be anything)
                    GHUI::SetDragDropPayload("DND_DEMO_CELL", &n, sizeof(int));

                    // Display preview (could be anything, e.g. when dragging an image we could decide to display
                    // the filename and a small preview of the image, etc.)
                    if (mode == Mode_Copy) { GHUI::Text("Copy %s", names[n]); }
                    if (mode == Mode_Move) { GHUI::Text("Move %s", names[n]); }
                    if (mode == Mode_Swap) { GHUI::Text("Swap %s", names[n]); }
                    GHUI::EndDragDropSource();
                }
                if (GHUI::BeginDragDropTarget())
                {
                    if (const GHUIPayload* payload = GHUI::AcceptDragDropPayload("DND_DEMO_CELL"))
                    {
                        GH_ASSERT(payload->DataSize == sizeof(int));
                        int payload_n = *(const int*)payload->Data;
                        if (mode == Mode_Copy)
                        {
                            names[n] = names[payload_n];
                        }
                        if (mode == Mode_Move)
                        {
                            names[n] = names[payload_n];
                            names[payload_n] = "";
                        }
                        if (mode == Mode_Swap)
                        {
                            const char* tmp = names[n];
                            names[n] = names[payload_n];
                            names[payload_n] = tmp;
                        }
                    }
                    GHUI::EndDragDropTarget();
                }
                GHUI::PopID();
            }
            GHUI::TreePop();
        }

        GHUI_DEMO_MARKER("Widgets/Drag and Drop/Drag to reorder items (simple)");
        if (GHUI::TreeNode("Drag to reorder items (simple)"))
        {
            // Simple reordering
            HelpMarker(
                "We don't use the drag and drop api at all here! "
                "Instead we query when the item is held but not hovered, and order items accordingly.");
            static const char* item_names[] = { "Item One", "Item Two", "Item Three", "Item Four", "Item Five" };
            for (int n = 0; n < GH_ARRAYSIZE(item_names); n++)
            {
                const char* item = item_names[n];
                GHUI::Selectable(item);

                if (GHUI::IsItemActive() && !GHUI::IsItemHovered())
                {
                    int n_next = n + (GHUI::GetMouseDragDelta(0).y < 0.f ? -1 : 1);
                    if (n_next >= 0 && n_next < GH_ARRAYSIZE(item_names))
                    {
                        item_names[n] = item_names[n_next];
                        item_names[n_next] = item;
                        GHUI::ResetMouseDragDelta();
                    }
                }
            }
            GHUI::TreePop();
        }

        GHUI_DEMO_MARKER("Widgets/Drag and Drop/Tooltip at target location");
        if (GHUI::TreeNode("Tooltip at target location"))
        {
            for (int n = 0; n < 2; n++)
            {
                // Drop targets
                GHUI::Button(n ? "drop here##1" : "drop here##0");
                if (GHUI::BeginDragDropTarget())
                {
                    GHUIDragDropFlags drop_target_flags = GHUIDragDropFlags_AcceptBeforeDelivery | GHUIDragDropFlags_AcceptNoPreviewTooltip;
                    if (const GHUIPayload* payload = GHUI::AcceptDragDropPayload(GHUI_PAYLOAD_TYPE_COLOR_4F, drop_target_flags))
                    {
                        GH_UNUSED(payload);
                        GHUI::SetMouseCursor(GHUIMouseCursor_NotAllowed);
                        GHUI::BeginTooltip();
                        GHUI::Text("Cannot drop here!");
                        GHUI::EndTooltip();
                    }
                    GHUI::EndDragDropTarget();
                }

                // Drop source
                static GHVec4 col4 = { 1.0f, 0.0f, 0.2f, 1.0f };
                if (n == 0)
                    GHUI::ColorButton("drag me", col4);

            }
            GHUI::TreePop();
        }

        GHUI::TreePop();
    }

    GHUI_DEMO_MARKER("Widgets/Querying Item Status (Edited,Active,Hovered etc.)");
    if (GHUI::TreeNode("Querying Item Status (Edited/Active/Hovered etc.)"))
    {
        // Select an item type
        const char* item_names[] =
        {
            "Text", "Button", "Button (w/ repeat)", "Checkbox", "SliderFloat", "InputText", "InputTextMultiline", "InputFloat",
            "InputFloat3", "ColorEdit4", "Selectable", "MenuItem", "TreeNode", "TreeNode (w/ double-click)", "Combo", "ListBox"
        };
        static int item_type = 4;
        static bool item_disabled = false;
        GHUI::Combo("Item Type", &item_type, item_names, GH_ARRAYSIZE(item_names), GH_ARRAYSIZE(item_names));
        GHUI::SameLine();
        HelpMarker("Testing how various types of items are interacting with the IsItemXXX functions. Note that the bool return value of most GHUI function is generally equivalent to calling GHUI::IsItemHovered().");
        GHUI::Checkbox("Item Disabled",  &item_disabled);

        // Submit selected items so we can query their status in the code following it.
        bool ret = false;
        static bool b = false;
        static float col4f[4] = { 1.0f, 0.5, 0.0f, 1.0f };
        static char str[16] = {};
        if (item_disabled)
            GHUI::BeginDisabled(true);
        if (item_type == 0) { GHUI::Text("ITEM: Text"); }                                              // Testing text items with no identifier/interaction
        if (item_type == 1) { ret = GHUI::Button("ITEM: Button"); }                                    // Testing button
        if (item_type == 2) { GHUI::PushButtonRepeat(true); ret = GHUI::Button("ITEM: Button"); GHUI::PopButtonRepeat(); } // Testing button (with repeater)
        if (item_type == 3) { ret = GHUI::Checkbox("ITEM: Checkbox", &b); }                            // Testing checkbox
        if (item_type == 4) { ret = GHUI::SliderFloat("ITEM: SliderFloat", &col4f[0], 0.0f, 1.0f); }   // Testing basic item
        if (item_type == 5) { ret = GHUI::InputText("ITEM: InputText", &str[0], GH_ARRAYSIZE(str)); }  // Testing input text (which handles tabbing)
        if (item_type == 6) { ret = GHUI::InputTextMultiline("ITEM: InputTextMultiline", &str[0], GH_ARRAYSIZE(str)); } // Testing input text (which uses a child form)
        if (item_type == 7) { ret = GHUI::InputFloat("ITEM: InputFloat", col4f, 1.0f); }               // Testing +/- buttons on scalar input
        if (item_type == 8) { ret = GHUI::InputFloat3("ITEM: InputFloat3", col4f); }                   // Testing multi-component items (IsItemXXX flags are reported merged)
        if (item_type == 9) { ret = GHUI::ColorEdit4("ITEM: ColorEdit4", col4f); }                     // Testing multi-component items (IsItemXXX flags are reported merged)
        if (item_type == 10){ ret = GHUI::Selectable("ITEM: Selectable"); }                            // Testing selectable item
        if (item_type == 11){ ret = GHUI::MenuItem("ITEM: MenuItem"); }                                // Testing menu item (they use GHUIButtonFlags_PressedOnRelease button policy)
        if (item_type == 12){ ret = GHUI::TreeNode("ITEM: TreeNode"); if (ret) GHUI::TreePop(); }     // Testing tree node
        if (item_type == 13){ ret = GHUI::TreeNodeEx("ITEM: TreeNode w/ GHUITreeNodeFlags_OpenOnDoubleClick", GHUITreeNodeFlags_OpenOnDoubleClick | GHUITreeNodeFlags_NoTreePushOnOpen); } // Testing tree node with GHUIButtonFlags_PressedOnDoubleClick button policy.
        if (item_type == 14){ const char* items[] = { "Apple", "Banana", "Cherry", "Kiwi" }; static int current = 1; ret = GHUI::Combo("ITEM: Combo", &current, items, GH_ARRAYSIZE(items)); }
        if (item_type == 15){ const char* items[] = { "Apple", "Banana", "Cherry", "Kiwi" }; static int current = 1; ret = GHUI::ListBox("ITEM: ListBox", &current, items, GH_ARRAYSIZE(items), GH_ARRAYSIZE(items)); }

        bool hovered_delay_none = GHUI::IsItemHovered();
        bool hovered_delay_stationary = GHUI::IsItemHovered(GHUIHoveredFlags_Stationary);
        bool hovered_delay_short = GHUI::IsItemHovered(GHUIHoveredFlags_DelayShort);
        bool hovered_delay_normal = GHUI::IsItemHovered(GHUIHoveredFlags_DelayNormal);
        bool hovered_delay_tooltip = GHUI::IsItemHovered(GHUIHoveredFlags_ForTooltip); // = Normal + Stationary

        // Display the values of IsItemHovered() and other common item state functions.
        // Note that the GHUIHoveredFlags_XXX flags can be combined.
        // Because BulletText is an item itself and that would affect the output of IsItemXXX functions,
        // we query every state in a single call to avoid storing them and to simplify the code.
        GHUI::BulletText(
            "Return value = %d\n"
            "IsItemFocused() = %d\n"
            "IsItemHovered() = %d\n"
            "IsItemHovered(_AllowWhenBlockedByPopup) = %d\n"
            "IsItemHovered(_AllowWhenBlockedByActiveItem) = %d\n"
            "IsItemHovered(_AllowWhenOverlappedByItem) = %d\n"
            "IsItemHovered(_AllowWhenOverlappedByForm) = %d\n"
            "IsItemHovered(_AllowWhenDisabled) = %d\n"
            "IsItemHovered(_RectOnly) = %d\n"
            "IsItemActive() = %d\n"
            "IsItemEdited() = %d\n"
            "IsItemActivated() = %d\n"
            "IsItemDeactivated() = %d\n"
            "IsItemDeactivatedAfterEdit() = %d\n"
            "IsItemVisible() = %d\n"
            "IsItemClicked() = %d\n"
            "IsItemToggledOpen() = %d\n"
            "GetItemRectMin() = (%.1f, %.1f)\n"
            "GetItemRectMax() = (%.1f, %.1f)\n"
            "GetItemRectSize() = (%.1f, %.1f)",
            ret,
            GHUI::IsItemFocused(),
            GHUI::IsItemHovered(),
            GHUI::IsItemHovered(GHUIHoveredFlags_AllowWhenBlockedByPopup),
            GHUI::IsItemHovered(GHUIHoveredFlags_AllowWhenBlockedByActiveItem),
            GHUI::IsItemHovered(GHUIHoveredFlags_AllowWhenOverlappedByItem),
            GHUI::IsItemHovered(GHUIHoveredFlags_AllowWhenOverlappedByForm),
            GHUI::IsItemHovered(GHUIHoveredFlags_AllowWhenDisabled),
            GHUI::IsItemHovered(GHUIHoveredFlags_RectOnly),
            GHUI::IsItemActive(),
            GHUI::IsItemEdited(),
            GHUI::IsItemActivated(),
            GHUI::IsItemDeactivated(),
            GHUI::IsItemDeactivatedAfterEdit(),
            GHUI::IsItemVisible(),
            GHUI::IsItemClicked(),
            GHUI::IsItemToggledOpen(),
            GHUI::GetItemRectMin().x, GHUI::GetItemRectMin().y,
            GHUI::GetItemRectMax().x, GHUI::GetItemRectMax().y,
            GHUI::GetItemRectSize().x, GHUI::GetItemRectSize().y
        );
        GHUI::BulletText(
            "with Hovering Delay or Stationary test:\n"
            "IsItemHovered() = = %d\n"
            "IsItemHovered(_Stationary) = %d\n"
            "IsItemHovered(_DelayShort) = %d\n"
            "IsItemHovered(_DelayNormal) = %d\n"
            "IsItemHovered(_Tooltip) = %d",
            hovered_delay_none, hovered_delay_stationary, hovered_delay_short, hovered_delay_normal, hovered_delay_tooltip);

        if (item_disabled)
            GHUI::EndDisabled();

        char buf[1] = "";
        GHUI::InputText("unused", buf, GH_ARRAYSIZE(buf), GHUIInputTextFlags_ReadOnly);
        GHUI::SameLine();
        HelpMarker("This widget is only here to be able to tab-out of the widgets above and see e.g. Deactivated() status.");

        GHUI::TreePop();
    }

    GHUI_DEMO_MARKER("Widgets/Querying Form Status (Focused,Hovered etc.)");
    if (GHUI::TreeNode("Querying Form Status (Focused/Hovered etc.)"))
    {
        static bool embed_all_inside_a_child_form = false;
        GHUI::Checkbox("Embed everything inside a child form for testing _RootForm flag.", &embed_all_inside_a_child_form);
        if (embed_all_inside_a_child_form)
            GHUI::BeginChild("outer_child", GHVec2(0, GHUI::GetFontSize() * 20.0f), GHUIChildFlags_Border);

        // Testing IsFormFocused() function with its various flags.
        GHUI::BulletText(
            "IsFormFocused() = %d\n"
            "IsFormFocused(_ChildForms) = %d\n"
            "IsFormFocused(_ChildForms|_NoPopupHierarchy) = %d\n"
            "IsFormFocused(_ChildForms|_RootForm) = %d\n"
            "IsFormFocused(_ChildForms|_RootForm|_NoPopupHierarchy) = %d\n"
            "IsFormFocused(_RootForm) = %d\n"
            "IsFormFocused(_RootForm|_NoPopupHierarchy) = %d\n"
            "IsFormFocused(_AnyForm) = %d\n",
            GHUI::IsFormFocused(),
            GHUI::IsFormFocused(GHUIFocusedFlags_ChildForms),
            GHUI::IsFormFocused(GHUIFocusedFlags_ChildForms | GHUIFocusedFlags_NoPopupHierarchy),
            GHUI::IsFormFocused(GHUIFocusedFlags_ChildForms | GHUIFocusedFlags_RootForm),
            GHUI::IsFormFocused(GHUIFocusedFlags_ChildForms | GHUIFocusedFlags_RootForm | GHUIFocusedFlags_NoPopupHierarchy),
            GHUI::IsFormFocused(GHUIFocusedFlags_RootForm),
            GHUI::IsFormFocused(GHUIFocusedFlags_RootForm | GHUIFocusedFlags_NoPopupHierarchy),
            GHUI::IsFormFocused(GHUIFocusedFlags_AnyForm));

        // Testing IsFormHovered() function with its various flags.
        GHUI::BulletText(
            "IsFormHovered() = %d\n"
            "IsFormHovered(_AllowWhenBlockedByPopup) = %d\n"
            "IsFormHovered(_AllowWhenBlockedByActiveItem) = %d\n"
            "IsFormHovered(_ChildForms) = %d\n"
            "IsFormHovered(_ChildForms|_NoPopupHierarchy) = %d\n"
            "IsFormHovered(_ChildForms|_RootForm) = %d\n"
            "IsFormHovered(_ChildForms|_RootForm|_NoPopupHierarchy) = %d\n"
            "IsFormHovered(_RootForm) = %d\n"
            "IsFormHovered(_RootForm|_NoPopupHierarchy) = %d\n"
            "IsFormHovered(_ChildForms|_AllowWhenBlockedByPopup) = %d\n"
            "IsFormHovered(_AnyForm) = %d\n"
            "IsFormHovered(_Stationary) = %d\n",
            GHUI::IsFormHovered(),
            GHUI::IsFormHovered(GHUIHoveredFlags_AllowWhenBlockedByPopup),
            GHUI::IsFormHovered(GHUIHoveredFlags_AllowWhenBlockedByActiveItem),
            GHUI::IsFormHovered(GHUIHoveredFlags_ChildForms),
            GHUI::IsFormHovered(GHUIHoveredFlags_ChildForms | GHUIHoveredFlags_NoPopupHierarchy),
            GHUI::IsFormHovered(GHUIHoveredFlags_ChildForms | GHUIHoveredFlags_RootForm),
            GHUI::IsFormHovered(GHUIHoveredFlags_ChildForms | GHUIHoveredFlags_RootForm | GHUIHoveredFlags_NoPopupHierarchy),
            GHUI::IsFormHovered(GHUIHoveredFlags_RootForm),
            GHUI::IsFormHovered(GHUIHoveredFlags_RootForm | GHUIHoveredFlags_NoPopupHierarchy),
            GHUI::IsFormHovered(GHUIHoveredFlags_ChildForms | GHUIHoveredFlags_AllowWhenBlockedByPopup),
            GHUI::IsFormHovered(GHUIHoveredFlags_AnyForm),
            GHUI::IsFormHovered(GHUIHoveredFlags_Stationary));

        GHUI::BeginChild("child", GHVec2(0, 50), GHUIChildFlags_Border);
        GHUI::Text("This is another child form for testing the _ChildForms flag.");
        GHUI::EndChild();
        if (embed_all_inside_a_child_form)
            GHUI::EndChild();

        // Calling IsItemHovered() after begin returns the hovered status of the title bar.
        // This is useful in particular if you want to create a context menu associated to the title bar of a form.
        static bool test_form = false;
        GHUI::Checkbox("Hovered/Active tests after Begin() for title bar testing", &test_form);
        if (test_form)
        {
            GHUI::Begin("Title bar Hovered/Active tests", &test_form);
            if (GHUI::BeginPopupContextItem()) // <-- This is using IsItemHovered()
            {
                if (GHUI::MenuItem("Close")) { test_form = false; }
                GHUI::EndPopup();
            }
            GHUI::Text(
                "IsItemHovered() after begin = %d (== is title bar hovered)\n"
                "IsItemActive() after begin = %d (== is form being clicked/moved)\n",
                GHUI::IsItemHovered(), GHUI::IsItemActive());
            GHUI::End();
        }

        GHUI::TreePop();
    }

    // Demonstrate BeginDisabled/EndDisabled using a checkbox located at the bottom of the section (which is a bit odd:
    // logically we'd have this checkbox at the top of the section, but we don't want this feature to steal that space)
    if (disable_all)
        GHUI::EndDisabled();

    GHUI_DEMO_MARKER("Widgets/Disable Block");
    if (GHUI::TreeNode("Disable block"))
    {
        GHUI::Checkbox("Disable entire section above", &disable_all);
        GHUI::SameLine(); HelpMarker("Demonstrate using BeginDisabled()/EndDisabled() across this section.");
        GHUI::TreePop();
    }

    GHUI_DEMO_MARKER("Widgets/Text Filter");
    if (GHUI::TreeNode("Text Filter"))
    {
        // Helper class to easy setup a text filter.
        // You may want to implement a more feature-full filtering scheme in your own application.
        HelpMarker("Not a widget per-se, but GHUITextFilter is a helper to perform simple filtering on text strings.");
        static GHUITextFilter filter;
        GHUI::Text("Filter usage:\n"
            "  \"\"         display all lines\n"
            "  \"xxx\"      display lines containing \"xxx\"\n"
            "  \"xxx,yyy\"  display lines containing \"xxx\" or \"yyy\"\n"
            "  \"-xxx\"     hide lines containing \"xxx\"");
        filter.Draw();
        const char* lines[] = { "aaa1.c", "bbb1.c", "ccc1.c", "aaa2.cpp", "bbb2.cpp", "ccc2.cpp", "abc.h", "hello, world" };
        for (int i = 0; i < GH_ARRAYSIZE(lines); i++)
            if (filter.PassFilter(lines[i]))
                GHUI::BulletText("%s", lines[i]);
        GHUI::TreePop();
    }
}

static void ShowDemoFormLayout()
{
    GHUI_DEMO_MARKER("Layout");
    if (!GHUI::CollapsingHeader("Layout & Scrolling"))
        return;

    GHUI_DEMO_MARKER("Layout/Child forms");
    if (GHUI::TreeNode("Child forms"))
    {
        GHUI::SeparatorText("Child forms");

        HelpMarker("Use child forms to begin into a self-contained independent scrolling/clipping regions within a host form.");
        static bool disable_mouse_wheel = false;
        static bool disable_menu = false;
        GHUI::Checkbox("Disable Mouse Wheel", &disable_mouse_wheel);
        GHUI::Checkbox("Disable Menu", &disable_menu);

        // Child 1: no border, enable horizontal scrollbar
        {
            GHUIFormFlags form_flags = GHUIFormFlags_HorizontalScrollbar;
            if (disable_mouse_wheel)
                form_flags |= GHUIFormFlags_NoScrollWithMouse;
            GHUI::BeginChild("ChildL", GHVec2(GHUI::GetContentRegionAvail().x * 0.5f, 260), GHUIChildFlags_None, form_flags);
            for (int i = 0; i < 100; i++)
                GHUI::Text("%04d: scrollable region", i);
            GHUI::EndChild();
        }

        GHUI::SameLine();

        // Child 2: rounded border
        {
            GHUIFormFlags form_flags = GHUIFormFlags_None;
            if (disable_mouse_wheel)
                form_flags |= GHUIFormFlags_NoScrollWithMouse;
            if (!disable_menu)
                form_flags |= GHUIFormFlags_MenuBar;
            GHUI::PushStyleVar(GHUIStyleVar_ChildRounding, 5.0f);
            GHUI::BeginChild("ChildR", GHVec2(0, 260), GHUIChildFlags_Border, form_flags);
            if (!disable_menu && GHUI::BeginMenuBar())
            {
                if (GHUI::BeginMenu("Menu"))
                {
                    ShowExampleMenuFile();
                    GHUI::EndMenu();
                }
                GHUI::EndMenuBar();
            }
            if (GHUI::BeginTable("split", 2, GHUITableFlags_Resizable | GHUITableFlags_NoSavedSettings))
            {
                for (int i = 0; i < 100; i++)
                {
                    char buf[32];
                    sprintf(buf, "%03d", i);
                    GHUI::TableNextColumn();
                    GHUI::Button(buf, GHVec2(-FLT_MIN, 0.0f));
                }
                GHUI::EndTable();
            }
            GHUI::EndChild();
            GHUI::PopStyleVar();
        }

        // Child 3: manual-resize
        GHUI::SeparatorText("Manual-resize");
        {
            HelpMarker("Drag bottom border to resize. Double-click bottom border to auto-fit to vertical contents.");
            GHUI::PushStyleColor(GHUICol_ChildBg, GHUI::GetStyleColorVec4(GHUICol_FrameBg));
            if (GHUI::BeginChild("ResizableChild", GHVec2(-FLT_MIN, GHUI::GetTextLineHeightWithSpacing() * 8), GHUIChildFlags_Border | GHUIChildFlags_ResizeY))
                for (int n = 0; n < 10; n++)
                    GHUI::Text("Line %04d", n);
            GHUI::PopStyleColor();
            GHUI::EndChild();
        }

        // Child 4: auto-resizing height with a limit
        GHUI::SeparatorText("Auto-resize with constraints");
        {
            static int draw_lines = 3;
            static int max_height_in_lines = 10;
            GHUI::SetNextItemWidth(GHUI::GetFontSize() * 8);
            GHUI::DragInt("Lines Count", &draw_lines, 0.2f);
            GHUI::SetNextItemWidth(GHUI::GetFontSize() * 8);
            GHUI::DragInt("Max Height (in Lines)", &max_height_in_lines, 0.2f);

            GHUI::SetNextFormSizeConstraints(GHVec2(0.0f, GHUI::GetTextLineHeightWithSpacing() * 1), GHVec2(FLT_MAX, GHUI::GetTextLineHeightWithSpacing() * max_height_in_lines));
            if (GHUI::BeginChild("ConstrainedChild", GHVec2(-FLT_MIN, 0.0f), GHUIChildFlags_Border | GHUIChildFlags_AutoResizeY))
                for (int n = 0; n < draw_lines; n++)
                    GHUI::Text("Line %04d", n);
            GHUI::EndChild();
        }

        GHUI::SeparatorText("Misc/Advanced");

        // Demonstrate a few extra things
        // - Changing GHUICol_ChildBg (which is transparent black in default styles)
        // - Using SetCursorPos() to position child form (the child form is an item from the POV of parent form)
        //   You can also call SetNextFormPos() to position the child form. The parent form will effectively
        //   layout from this position.
        // - Using GHUI::GetItemRectMin/Max() to query the "item" state (because the child form is an item from
        //   the POV of the parent form). See 'Demo->Querying Status (Edited/Active/Hovered etc.)' for details.
        {
            static int offset_x = 0;
            static bool override_bg_color = true;
            static GHUIChildFlags child_flags = GHUIChildFlags_Border | GHUIChildFlags_ResizeX | GHUIChildFlags_ResizeY;
            GHUI::SetNextItemWidth(GHUI::GetFontSize() * 8);
            GHUI::DragInt("Offset X", &offset_x, 1.0f, -1000, 1000);
            GHUI::Checkbox("Override ChildBg color", &override_bg_color);
            GHUI::CheckboxFlags("GHUIChildFlags_Border", &child_flags, GHUIChildFlags_Border);
            GHUI::CheckboxFlags("GHUIChildFlags_AlwaysUseFormPadding", &child_flags, GHUIChildFlags_AlwaysUseFormPadding);
            GHUI::CheckboxFlags("GHUIChildFlags_ResizeX", &child_flags, GHUIChildFlags_ResizeX);
            GHUI::CheckboxFlags("GHUIChildFlags_ResizeY", &child_flags, GHUIChildFlags_ResizeY);
            GHUI::CheckboxFlags("GHUIChildFlags_FrameStyle", &child_flags, GHUIChildFlags_FrameStyle);
            GHUI::SameLine(); HelpMarker("Style the child form like a framed item: use FrameBg, FrameRounding, FrameBorderSize, FramePadding instead of ChildBg, ChildRounding, ChildBorderSize, FormPadding.");
            if (child_flags & GHUIChildFlags_FrameStyle)
                override_bg_color = false;

            GHUI::SetCursorPosX(GHUI::GetCursorPosX() + (float)offset_x);
            if (override_bg_color)
                GHUI::PushStyleColor(GHUICol_ChildBg, GH_COL32(255, 0, 0, 100));
            GHUI::BeginChild("Red", GHVec2(200, 100), child_flags, GHUIFormFlags_None);
            if (override_bg_color)
                GHUI::PopStyleColor();

            for (int n = 0; n < 50; n++)
                GHUI::Text("Some test %d", n);
            GHUI::EndChild();
            bool child_is_hovered = GHUI::IsItemHovered();
            GHVec2 child_rect_min = GHUI::GetItemRectMin();
            GHVec2 child_rect_max = GHUI::GetItemRectMax();
            GHUI::Text("Hovered: %d", child_is_hovered);
            GHUI::Text("Rect of child form is: (%.0f,%.0f) (%.0f,%.0f)", child_rect_min.x, child_rect_min.y, child_rect_max.x, child_rect_max.y);
        }

        GHUI::TreePop();
    }

    GHUI_DEMO_MARKER("Layout/Widgets Width");
    if (GHUI::TreeNode("Widgets Width"))
    {
        static float f = 0.0f;
        static bool show_indented_items = true;
        GHUI::Checkbox("Show indented items", &show_indented_items);

        // Use SetNextItemWidth() to set the width of a single upcoming item.
        // Use PushItemWidth()/PopItemWidth() to set the width of a group of items.
        // In real code use you'll probably want to choose width values that are proportional to your font size
        // e.g. Using '20.0f * GetFontSize()' as width instead of '200.0f', etc.

        GHUI::Text("SetNextItemWidth/PushItemWidth(100)");
        GHUI::SameLine(); HelpMarker("Fixed width.");
        GHUI::PushItemWidth(100);
        GHUI::DragFloat("float##1b", &f);
        if (show_indented_items)
        {
            GHUI::Indent();
            GHUI::DragFloat("float (indented)##1b", &f);
            GHUI::Unindent();
        }
        GHUI::PopItemWidth();

        GHUI::Text("SetNextItemWidth/PushItemWidth(-100)");
        GHUI::SameLine(); HelpMarker("Align to right edge minus 100");
        GHUI::PushItemWidth(-100);
        GHUI::DragFloat("float##2a", &f);
        if (show_indented_items)
        {
            GHUI::Indent();
            GHUI::DragFloat("float (indented)##2b", &f);
            GHUI::Unindent();
        }
        GHUI::PopItemWidth();

        GHUI::Text("SetNextItemWidth/PushItemWidth(GetContentRegionAvail().x * 0.5f)");
        GHUI::SameLine(); HelpMarker("Half of available width.\n(~ right-cursor_pos)\n(works within a column set)");
        GHUI::PushItemWidth(GHUI::GetContentRegionAvail().x * 0.5f);
        GHUI::DragFloat("float##3a", &f);
        if (show_indented_items)
        {
            GHUI::Indent();
            GHUI::DragFloat("float (indented)##3b", &f);
            GHUI::Unindent();
        }
        GHUI::PopItemWidth();

        GHUI::Text("SetNextItemWidth/PushItemWidth(-GetContentRegionAvail().x * 0.5f)");
        GHUI::SameLine(); HelpMarker("Align to right edge minus half");
        GHUI::PushItemWidth(-GHUI::GetContentRegionAvail().x * 0.5f);
        GHUI::DragFloat("float##4a", &f);
        if (show_indented_items)
        {
            GHUI::Indent();
            GHUI::DragFloat("float (indented)##4b", &f);
            GHUI::Unindent();
        }
        GHUI::PopItemWidth();

        // Demonstrate using PushItemWidth to surround three items.
        // Calling SetNextItemWidth() before each of them would have the same effect.
        GHUI::Text("SetNextItemWidth/PushItemWidth(-FLT_MIN)");
        GHUI::SameLine(); HelpMarker("Align to right edge");
        GHUI::PushItemWidth(-FLT_MIN);
        GHUI::DragFloat("##float5a", &f);
        if (show_indented_items)
        {
            GHUI::Indent();
            GHUI::DragFloat("float (indented)##5b", &f);
            GHUI::Unindent();
        }
        GHUI::PopItemWidth();

        GHUI::TreePop();
    }

    GHUI_DEMO_MARKER("Layout/Basic Horizontal Layout");
    if (GHUI::TreeNode("Basic Horizontal Layout"))
    {
        GHUI::TextWrapped("(Use GHUI::SameLine() to keep adding items to the right of the preceding item)");

        // Text
        GHUI_DEMO_MARKER("Layout/Basic Horizontal Layout/SameLine");
        GHUI::Text("Two items: Hello"); GHUI::SameLine();
        GHUI::TextColored(GHVec4(1, 1, 0, 1), "Sailor");

        // Adjust spacing
        GHUI::Text("More spacing: Hello"); GHUI::SameLine(0, 20);
        GHUI::TextColored(GHVec4(1, 1, 0, 1), "Sailor");

        // Button
        GHUI::AlignTextToFramePadding();
        GHUI::Text("Normal buttons"); GHUI::SameLine();
        GHUI::Button("Banana"); GHUI::SameLine();
        GHUI::Button("Apple"); GHUI::SameLine();
        GHUI::Button("Corniflower");

        // Button
        GHUI::Text("Small buttons"); GHUI::SameLine();
        GHUI::SmallButton("Like this one"); GHUI::SameLine();
        GHUI::Text("can fit within a text block.");

        // Aligned to arbitrary position. Easy/cheap column.
        GHUI_DEMO_MARKER("Layout/Basic Horizontal Layout/SameLine (with offset)");
        GHUI::Text("Aligned");
        GHUI::SameLine(150); GHUI::Text("x=150");
        GHUI::SameLine(300); GHUI::Text("x=300");
        GHUI::Text("Aligned");
        GHUI::SameLine(150); GHUI::SmallButton("x=150");
        GHUI::SameLine(300); GHUI::SmallButton("x=300");

        // Checkbox
        GHUI_DEMO_MARKER("Layout/Basic Horizontal Layout/SameLine (more)");
        static bool c1 = false, c2 = false, c3 = false, c4 = false;
        GHUI::Checkbox("My", &c1); GHUI::SameLine();
        GHUI::Checkbox("Tailor", &c2); GHUI::SameLine();
        GHUI::Checkbox("Is", &c3); GHUI::SameLine();
        GHUI::Checkbox("Rich", &c4);

        // Various
        static float f0 = 1.0f, f1 = 2.0f, f2 = 3.0f;
        GHUI::PushItemWidth(80);
        const char* items[] = { "AAAA", "BBBB", "CCCC", "DDDD" };
        static int item = -1;
        GHUI::Combo("Combo", &item, items, GH_ARRAYSIZE(items)); GHUI::SameLine();
        GHUI::SliderFloat("X", &f0, 0.0f, 5.0f); GHUI::SameLine();
        GHUI::SliderFloat("Y", &f1, 0.0f, 5.0f); GHUI::SameLine();
        GHUI::SliderFloat("Z", &f2, 0.0f, 5.0f);
        GHUI::PopItemWidth();

        GHUI::PushItemWidth(80);
        GHUI::Text("Lists:");
        static int selection[4] = { 0, 1, 2, 3 };
        for (int i = 0; i < 4; i++)
        {
            if (i > 0) GHUI::SameLine();
            GHUI::PushID(i);
            GHUI::ListBox("", &selection[i], items, GH_ARRAYSIZE(items));
            GHUI::PopID();
            //GHUI::SetItemTooltip("ListBox %d hovered", i);
        }
        GHUI::PopItemWidth();

        // Dummy
        GHUI_DEMO_MARKER("Layout/Basic Horizontal Layout/Dummy");
        GHVec2 button_sz(40, 40);
        GHUI::Button("A", button_sz); GHUI::SameLine();
        GHUI::Dummy(button_sz); GHUI::SameLine();
        GHUI::Button("B", button_sz);

        // Manually wrapping
        // (we should eventually provide this as an automatic layout feature, but for now you can do it manually)
        GHUI_DEMO_MARKER("Layout/Basic Horizontal Layout/Manual wrapping");
        GHUI::Text("Manual wrapping:");
        GHUIStyle& style = GHUI::GetStyle();
        int buttons_count = 20;
        float form_visible_x2 = GHUI::GetFormPos().x + GHUI::GetFormContentRegionMax().x;
        for (int n = 0; n < buttons_count; n++)
        {
            GHUI::PushID(n);
            GHUI::Button("Box", button_sz);
            float last_button_x2 = GHUI::GetItemRectMax().x;
            float next_button_x2 = last_button_x2 + style.ItemSpacing.x + button_sz.x; // Expected position if next button was on same line
            if (n + 1 < buttons_count && next_button_x2 < form_visible_x2)
                GHUI::SameLine();
            GHUI::PopID();
        }

        GHUI::TreePop();
    }

    GHUI_DEMO_MARKER("Layout/Groups");
    if (GHUI::TreeNode("Groups"))
    {
        HelpMarker(
            "BeginGroup() basically locks the horizontal position for new line. "
            "EndGroup() bundles the whole group so that you can use \"item\" functions such as "
            "IsItemHovered()/IsItemActive() or SameLine() etc. on the whole group.");
        GHUI::BeginGroup();
        {
            GHUI::BeginGroup();
            GHUI::Button("AAA");
            GHUI::SameLine();
            GHUI::Button("BBB");
            GHUI::SameLine();
            GHUI::BeginGroup();
            GHUI::Button("CCC");
            GHUI::Button("DDD");
            GHUI::EndGroup();
            GHUI::SameLine();
            GHUI::Button("EEE");
            GHUI::EndGroup();
            GHUI::SetItemTooltip("First group hovered");
        }
        // Capture the group size and create widgets using the same size
        GHVec2 size = GHUI::GetItemRectSize();
        const float values[5] = { 0.5f, 0.20f, 0.80f, 0.60f, 0.25f };
        GHUI::PlotHistogram("##values", values, GH_ARRAYSIZE(values), 0, NULL, 0.0f, 1.0f, size);

        GHUI::Button("ACTION", GHVec2((size.x - GHUI::GetStyle().ItemSpacing.x) * 0.5f, size.y));
        GHUI::SameLine();
        GHUI::Button("REACTION", GHVec2((size.x - GHUI::GetStyle().ItemSpacing.x) * 0.5f, size.y));
        GHUI::EndGroup();
        GHUI::SameLine();

        GHUI::Button("LEVERAGE\nBUZZWORD", size);
        GHUI::SameLine();

        if (GHUI::BeginListBox("List", size))
        {
            GHUI::Selectable("Selected", true);
            GHUI::Selectable("Not Selected", false);
            GHUI::EndListBox();
        }

        GHUI::TreePop();
    }

    GHUI_DEMO_MARKER("Layout/Text Baseline Alignment");
    if (GHUI::TreeNode("Text Baseline Alignment"))
    {
        {
            GHUI::BulletText("Text baseline:");
            GHUI::SameLine(); HelpMarker(
                "This is testing the vertical alignment that gets applied on text to keep it aligned with widgets. "
                "Lines only composed of text or \"small\" widgets use less vertical space than lines with framed widgets.");
            GHUI::Indent();

            GHUI::Text("KO Blahblah"); GHUI::SameLine();
            GHUI::Button("Some framed item"); GHUI::SameLine();
            HelpMarker("Baseline of button will look misaligned with text..");

            // If your line starts with text, call AlignTextToFramePadding() to align text to upcoming widgets.
            // (because we don't know what's coming after the Text() statement, we need to move the text baseline
            // down by FramePadding.y ahead of time)
            GHUI::AlignTextToFramePadding();
            GHUI::Text("OK Blahblah"); GHUI::SameLine();
            GHUI::Button("Some framed item"); GHUI::SameLine();
            HelpMarker("We call AlignTextToFramePadding() to vertically align the text baseline by +FramePadding.y");

            // SmallButton() uses the same vertical padding as Text
            GHUI::Button("TEST##1"); GHUI::SameLine();
            GHUI::Text("TEST"); GHUI::SameLine();
            GHUI::SmallButton("TEST##2");

            // If your line starts with text, call AlignTextToFramePadding() to align text to upcoming widgets.
            GHUI::AlignTextToFramePadding();
            GHUI::Text("Text aligned to framed item"); GHUI::SameLine();
            GHUI::Button("Item##1"); GHUI::SameLine();
            GHUI::Text("Item"); GHUI::SameLine();
            GHUI::SmallButton("Item##2"); GHUI::SameLine();
            GHUI::Button("Item##3");

            GHUI::Unindent();
        }

        GHUI::Spacing();

        {
            GHUI::BulletText("Multi-line text:");
            GHUI::Indent();
            GHUI::Text("One\nTwo\nThree"); GHUI::SameLine();
            GHUI::Text("Hello\nWorld"); GHUI::SameLine();
            GHUI::Text("Banana");

            GHUI::Text("Banana"); GHUI::SameLine();
            GHUI::Text("Hello\nWorld"); GHUI::SameLine();
            GHUI::Text("One\nTwo\nThree");

            GHUI::Button("HOP##1"); GHUI::SameLine();
            GHUI::Text("Banana"); GHUI::SameLine();
            GHUI::Text("Hello\nWorld"); GHUI::SameLine();
            GHUI::Text("Banana");

            GHUI::Button("HOP##2"); GHUI::SameLine();
            GHUI::Text("Hello\nWorld"); GHUI::SameLine();
            GHUI::Text("Banana");
            GHUI::Unindent();
        }

        GHUI::Spacing();

        {
            GHUI::BulletText("Misc items:");
            GHUI::Indent();

            // SmallButton() sets FramePadding to zero. Text baseline is aligned to match baseline of previous Button.
            GHUI::Button("80x80", GHVec2(80, 80));
            GHUI::SameLine();
            GHUI::Button("50x50", GHVec2(50, 50));
            GHUI::SameLine();
            GHUI::Button("Button()");
            GHUI::SameLine();
            GHUI::SmallButton("SmallButton()");

            // Tree
            const float spacing = GHUI::GetStyle().ItemInnerSpacing.x;
            GHUI::Button("Button##1");
            GHUI::SameLine(0.0f, spacing);
            if (GHUI::TreeNode("Node##1"))
            {
                // Placeholder tree data
                for (int i = 0; i < 6; i++)
                    GHUI::BulletText("Item %d..", i);
                GHUI::TreePop();
            }

            // Vertically align text node a bit lower so it'll be vertically centered with upcoming widget.
            // Otherwise you can use SmallButton() (smaller fit).
            GHUI::AlignTextToFramePadding();

            // Common mistake to avoid: if we want to SameLine after TreeNode we need to do it before we add
            // other contents below the node.
            bool node_open = GHUI::TreeNode("Node##2");
            GHUI::SameLine(0.0f, spacing); GHUI::Button("Button##2");
            if (node_open)
            {
                // Placeholder tree data
                for (int i = 0; i < 6; i++)
                    GHUI::BulletText("Item %d..", i);
                GHUI::TreePop();
            }

            // Bullet
            GHUI::Button("Button##3");
            GHUI::SameLine(0.0f, spacing);
            GHUI::BulletText("Bullet text");

            GHUI::AlignTextToFramePadding();
            GHUI::BulletText("Node");
            GHUI::SameLine(0.0f, spacing); GHUI::Button("Button##4");
            GHUI::Unindent();
        }

        GHUI::TreePop();
    }

    GHUI_DEMO_MARKER("Layout/Scrolling");
    if (GHUI::TreeNode("Scrolling"))
    {
        // Vertical scroll functions
        GHUI_DEMO_MARKER("Layout/Scrolling/Vertical");
        HelpMarker("Use SetScrollHereY() or SetScrollFromPosY() to scroll to a given vertical position.");

        static int track_item = 50;
        static bool enable_track = true;
        static bool enable_extra_decorations = false;
        static float scroll_to_off_px = 0.0f;
        static float scroll_to_pos_px = 200.0f;

        GHUI::Checkbox("Decoration", &enable_extra_decorations);

        GHUI::Checkbox("Track", &enable_track);
        GHUI::PushItemWidth(100);
        GHUI::SameLine(140); enable_track |= GHUI::DragInt("##item", &track_item, 0.25f, 0, 99, "Item = %d");

        bool scroll_to_off = GHUI::Button("Scroll Offset");
        GHUI::SameLine(140); scroll_to_off |= GHUI::DragFloat("##off", &scroll_to_off_px, 1.00f, 0, FLT_MAX, "+%.0f px");

        bool scroll_to_pos = GHUI::Button("Scroll To Pos");
        GHUI::SameLine(140); scroll_to_pos |= GHUI::DragFloat("##pos", &scroll_to_pos_px, 1.00f, -10, FLT_MAX, "X/Y = %.0f px");
        GHUI::PopItemWidth();

        if (scroll_to_off || scroll_to_pos)
            enable_track = false;

        GHUIStyle& style = GHUI::GetStyle();
        float child_w = (GHUI::GetContentRegionAvail().x - 4 * style.ItemSpacing.x) / 5;
        if (child_w < 1.0f)
            child_w = 1.0f;
        GHUI::PushID("##VerticalScrolling");
        for (int i = 0; i < 5; i++)
        {
            if (i > 0) GHUI::SameLine();
            GHUI::BeginGroup();
            const char* names[] = { "Top", "25%", "Center", "75%", "Bottom" };
            GHUI::TextUnformatted(names[i]);

            const GHUIFormFlags child_flags = enable_extra_decorations ? GHUIFormFlags_MenuBar : 0;
            const GHUIID child_id = GHUI::GetID((void*)(intptr_t)i);
            const bool child_is_visible = GHUI::BeginChild(child_id, GHVec2(child_w, 200.0f), GHUIChildFlags_Border, child_flags);
            if (GHUI::BeginMenuBar())
            {
                GHUI::TextUnformatted("abc");
                GHUI::EndMenuBar();
            }
            if (scroll_to_off)
                GHUI::SetScrollY(scroll_to_off_px);
            if (scroll_to_pos)
                GHUI::SetScrollFromPosY(GHUI::GetCursorStartPos().y + scroll_to_pos_px, i * 0.25f);
            if (child_is_visible) // Avoid calling SetScrollHereY when running with culled items
            {
                for (int item = 0; item < 100; item++)
                {
                    if (enable_track && item == track_item)
                    {
                        GHUI::TextColored(GHVec4(1, 1, 0, 1), "Item %d", item);
                        GHUI::SetScrollHereY(i * 0.25f); // 0.0f:top, 0.5f:center, 1.0f:bottom
                    }
                    else
                    {
                        GHUI::Text("Item %d", item);
                    }
                }
            }
            float scroll_y = GHUI::GetScrollY();
            float scroll_max_y = GHUI::GetScrollMaxY();
            GHUI::EndChild();
            GHUI::Text("%.0f/%.0f", scroll_y, scroll_max_y);
            GHUI::EndGroup();
        }
        GHUI::PopID();

        // Horizontal scroll functions
        GHUI_DEMO_MARKER("Layout/Scrolling/Horizontal");
        GHUI::Spacing();
        HelpMarker(
            "Use SetScrollHereX() or SetScrollFromPosX() to scroll to a given horizontal position.\n\n"
            "Because the clipping rectangle of most form hides half worth of FormPadding on the "
            "left/right, using SetScrollFromPosX(+1) will usually result in clipped text whereas the "
            "equivalent SetScrollFromPosY(+1) wouldn't.");
        GHUI::PushID("##HorizontalScrolling");
        for (int i = 0; i < 5; i++)
        {
            float child_height = GHUI::GetTextLineHeight() + style.ScrollbarSize + style.FormPadding.y * 2.0f;
            GHUIFormFlags child_flags = GHUIFormFlags_HorizontalScrollbar | (enable_extra_decorations ? GHUIFormFlags_AlwaysVerticalScrollbar : 0);
            GHUIID child_id = GHUI::GetID((void*)(intptr_t)i);
            bool child_is_visible = GHUI::BeginChild(child_id, GHVec2(-100, child_height), GHUIChildFlags_Border, child_flags);
            if (scroll_to_off)
                GHUI::SetScrollX(scroll_to_off_px);
            if (scroll_to_pos)
                GHUI::SetScrollFromPosX(GHUI::GetCursorStartPos().x + scroll_to_pos_px, i * 0.25f);
            if (child_is_visible) // Avoid calling SetScrollHereY when running with culled items
            {
                for (int item = 0; item < 100; item++)
                {
                    if (item > 0)
                        GHUI::SameLine();
                    if (enable_track && item == track_item)
                    {
                        GHUI::TextColored(GHVec4(1, 1, 0, 1), "Item %d", item);
                        GHUI::SetScrollHereX(i * 0.25f); // 0.0f:left, 0.5f:center, 1.0f:right
                    }
                    else
                    {
                        GHUI::Text("Item %d", item);
                    }
                }
            }
            float scroll_x = GHUI::GetScrollX();
            float scroll_max_x = GHUI::GetScrollMaxX();
            GHUI::EndChild();
            GHUI::SameLine();
            const char* names[] = { "Left", "25%", "Center", "75%", "Right" };
            GHUI::Text("%s\n%.0f/%.0f", names[i], scroll_x, scroll_max_x);
            GHUI::Spacing();
        }
        GHUI::PopID();

        // Miscellaneous Horizontal Scrolling Demo
        GHUI_DEMO_MARKER("Layout/Scrolling/Horizontal (more)");
        HelpMarker(
            "Horizontal scrolling for a form is enabled via the GHUIFormFlags_HorizontalScrollbar flag.\n\n"
            "You may want to also explicitly specify content width by using SetNextFormContentWidth() before Begin().");
        static int lines = 7;
        GHUI::SliderInt("Lines", &lines, 1, 15);
        GHUI::PushStyleVar(GHUIStyleVar_FrameRounding, 3.0f);
        GHUI::PushStyleVar(GHUIStyleVar_FramePadding, GHVec2(2.0f, 1.0f));
        GHVec2 scrolling_child_size = GHVec2(0, GHUI::GetFrameHeightWithSpacing() * 7 + 30);
        GHUI::BeginChild("scrolling", scrolling_child_size, GHUIChildFlags_Border, GHUIFormFlags_HorizontalScrollbar);
        for (int line = 0; line < lines; line++)
        {
            // Display random stuff. For the sake of this trivial demo we are using basic Button() + SameLine()
            // If you want to create your own time line for a real application you may be better off manipulating
            // the cursor position yourself, aka using SetCursorPos/SetCursorScreenPos to position the widgets
            // yourself. You may also want to use the lower-level GHDrawList API.
            int num_buttons = 10 + ((line & 1) ? line * 9 : line * 3);
            for (int n = 0; n < num_buttons; n++)
            {
                if (n > 0) GHUI::SameLine();
                GHUI::PushID(n + line * 1000);
                char num_buf[16];
                sprintf(num_buf, "%d", n);
                const char* label = (!(n % 15)) ? "FizzBuzz" : (!(n % 3)) ? "Fizz" : (!(n % 5)) ? "Buzz" : num_buf;
                float hue = n * 0.05f;
                GHUI::PushStyleColor(GHUICol_Button, (GHVec4)GHColor::HSV(hue, 0.6f, 0.6f));
                GHUI::PushStyleColor(GHUICol_ButtonHovered, (GHVec4)GHColor::HSV(hue, 0.7f, 0.7f));
                GHUI::PushStyleColor(GHUICol_ButtonActive, (GHVec4)GHColor::HSV(hue, 0.8f, 0.8f));
                GHUI::Button(label, GHVec2(40.0f + sinf((float)(line + n)) * 20.0f, 0.0f));
                GHUI::PopStyleColor(3);
                GHUI::PopID();
            }
        }
        float scroll_x = GHUI::GetScrollX();
        float scroll_max_x = GHUI::GetScrollMaxX();
        GHUI::EndChild();
        GHUI::PopStyleVar(2);
        float scroll_x_delta = 0.0f;
        GHUI::SmallButton("<<");
        if (GHUI::IsItemActive())
            scroll_x_delta = -GHUI::GetIO().DeltaTime * 1000.0f;
        GHUI::SameLine();
        GHUI::Text("Scroll from code"); GHUI::SameLine();
        GHUI::SmallButton(">>");
        if (GHUI::IsItemActive())
            scroll_x_delta = +GHUI::GetIO().DeltaTime * 1000.0f;
        GHUI::SameLine();
        GHUI::Text("%.0f/%.0f", scroll_x, scroll_max_x);
        if (scroll_x_delta != 0.0f)
        {
            // Demonstrate a trick: you can use Begin to set yourself in the context of another form
            // (here we are already out of your child form)
            GHUI::BeginChild("scrolling");
            GHUI::SetScrollX(GHUI::GetScrollX() + scroll_x_delta);
            GHUI::EndChild();
        }
        GHUI::Spacing();

        static bool show_horizontal_contents_size_demo_form = false;
        GHUI::Checkbox("Show Horizontal contents size demo form", &show_horizontal_contents_size_demo_form);

        if (show_horizontal_contents_size_demo_form)
        {
            static bool show_h_scrollbar = true;
            static bool show_button = true;
            static bool show_tree_nodes = true;
            static bool show_text_wrapped = false;
            static bool show_columns = true;
            static bool show_tab_bar = true;
            static bool show_child = false;
            static bool explicit_content_size = false;
            static float contents_size_x = 300.0f;
            if (explicit_content_size)
                GHUI::SetNextFormContentSize(GHVec2(contents_size_x, 0.0f));
            GHUI::Begin("Horizontal contents size demo form", &show_horizontal_contents_size_demo_form, show_h_scrollbar ? GHUIFormFlags_HorizontalScrollbar : 0);
            GHUI_DEMO_MARKER("Layout/Scrolling/Horizontal contents size demo form");
            GHUI::PushStyleVar(GHUIStyleVar_ItemSpacing, GHVec2(2, 0));
            GHUI::PushStyleVar(GHUIStyleVar_FramePadding, GHVec2(2, 0));
            HelpMarker("Test of different widgets react and impact the work rectangle growing when horizontal scrolling is enabled.\n\nUse 'Metrics->Tools->Show forms rectangles' to visualize rectangles.");
            GHUI::Checkbox("H-scrollbar", &show_h_scrollbar);
            GHUI::Checkbox("Button", &show_button);            // Will grow contents size (unless explicitly overwritten)
            GHUI::Checkbox("Tree nodes", &show_tree_nodes);    // Will grow contents size and display highlight over full width
            GHUI::Checkbox("Text wrapped", &show_text_wrapped);// Will grow and use contents size
            GHUI::Checkbox("Columns", &show_columns);          // Will use contents size
            GHUI::Checkbox("Tab bar", &show_tab_bar);          // Will use contents size
            GHUI::Checkbox("Child", &show_child);              // Will grow and use contents size
            GHUI::Checkbox("Explicit content size", &explicit_content_size);
            GHUI::Text("Scroll %.1f/%.1f %.1f/%.1f", GHUI::GetScrollX(), GHUI::GetScrollMaxX(), GHUI::GetScrollY(), GHUI::GetScrollMaxY());
            if (explicit_content_size)
            {
                GHUI::SameLine();
                GHUI::SetNextItemWidth(100);
                GHUI::DragFloat("##csx", &contents_size_x);
                GHVec2 p = GHUI::GetCursorScreenPos();
                GHUI::GetFormDrawList()->AddRectFilled(p, GHVec2(p.x + 10, p.y + 10), GH_COL32_WHITE);
                GHUI::GetFormDrawList()->AddRectFilled(GHVec2(p.x + contents_size_x - 10, p.y), GHVec2(p.x + contents_size_x, p.y + 10), GH_COL32_WHITE);
                GHUI::Dummy(GHVec2(0, 10));
            }
            GHUI::PopStyleVar(2);
            GHUI::Separator();
            if (show_button)
            {
                GHUI::Button("this is a 300-wide button", GHVec2(300, 0));
            }
            if (show_tree_nodes)
            {
                bool open = true;
                if (GHUI::TreeNode("this is a tree node"))
                {
                    if (GHUI::TreeNode("another one of those tree node..."))
                    {
                        GHUI::Text("Some tree contents");
                        GHUI::TreePop();
                    }
                    GHUI::TreePop();
                }
                GHUI::CollapsingHeader("CollapsingHeader", &open);
            }
            if (show_text_wrapped)
            {
                GHUI::TextWrapped("This text should automatically wrap on the edge of the work rectangle.");
            }
            if (show_columns)
            {
                GHUI::Text("Tables:");
                if (GHUI::BeginTable("table", 4, GHUITableFlags_Borders))
                {
                    for (int n = 0; n < 4; n++)
                    {
                        GHUI::TableNextColumn();
                        GHUI::Text("Width %.2f", GHUI::GetContentRegionAvail().x);
                    }
                    GHUI::EndTable();
                }
                GHUI::Text("Columns:");
                GHUI::Columns(4);
                for (int n = 0; n < 4; n++)
                {
                    GHUI::Text("Width %.2f", GHUI::GetColumnWidth());
                    GHUI::NextColumn();
                }
                GHUI::Columns(1);
            }
            if (show_tab_bar && GHUI::BeginTabBar("Hello"))
            {
                if (GHUI::BeginTabItem("OneOneOne")) { GHUI::EndTabItem(); }
                if (GHUI::BeginTabItem("TwoTwoTwo")) { GHUI::EndTabItem(); }
                if (GHUI::BeginTabItem("ThreeThreeThree")) { GHUI::EndTabItem(); }
                if (GHUI::BeginTabItem("FourFourFour")) { GHUI::EndTabItem(); }
                GHUI::EndTabBar();
            }
            if (show_child)
            {
                GHUI::BeginChild("child", GHVec2(0, 0), GHUIChildFlags_Border);
                GHUI::EndChild();
            }
            GHUI::End();
        }

        GHUI::TreePop();
    }

    GHUI_DEMO_MARKER("Layout/Clipping");
    if (GHUI::TreeNode("Clipping"))
    {
        static GHVec2 size(100.0f, 100.0f);
        static GHVec2 offset(30.0f, 30.0f);
        GHUI::DragFloat2("size", (float*)&size, 0.5f, 1.0f, 200.0f, "%.0f");
        GHUI::TextWrapped("(Click and drag to scroll)");

        HelpMarker(
            "(Left) Using GHUI::PushClipRect():\n"
            "Will alter GHUI hit-testing logic + GHDrawList rendering.\n"
            "(use this if you want your clipping rectangle to affect interactions)\n\n"
            "(Center) Using GHDrawList::PushClipRect():\n"
            "Will alter GHDrawList rendering only.\n"
            "(use this as a shortcut if you are only using GHDrawList calls)\n\n"
            "(Right) Using GHDrawList::AddText() with a fine ClipRect:\n"
            "Will alter only this specific GHDrawList::AddText() rendering.\n"
            "This is often used internally to avoid altering the clipping rectangle and minimize draw calls.");

        for (int n = 0; n < 3; n++)
        {
            if (n > 0)
                GHUI::SameLine();

            GHUI::PushID(n);
            GHUI::InvisibleButton("##canvas", size);
            if (GHUI::IsItemActive() && GHUI::IsMouseDragging(GHUIMouseButton_Left))
            {
                offset.x += GHUI::GetIO().MouseDelta.x;
                offset.y += GHUI::GetIO().MouseDelta.y;
            }
            GHUI::PopID();
            if (!GHUI::IsItemVisible()) // Skip rendering as GHDrawList elements are not clipped.
                continue;

            const GHVec2 p0 = GHUI::GetItemRectMin();
            const GHVec2 p1 = GHUI::GetItemRectMax();
            const char* text_str = "Line 1 hello\nLine 2 clip me!";
            const GHVec2 text_pos = GHVec2(p0.x + offset.x, p0.y + offset.y);
            GHDrawList* draw_list = GHUI::GetFormDrawList();
            switch (n)
            {
            case 0:
                GHUI::PushClipRect(p0, p1, true);
                draw_list->AddRectFilled(p0, p1, GH_COL32(90, 90, 120, 255));
                draw_list->AddText(text_pos, GH_COL32_WHITE, text_str);
                GHUI::PopClipRect();
                break;
            case 1:
                draw_list->PushClipRect(p0, p1, true);
                draw_list->AddRectFilled(p0, p1, GH_COL32(90, 90, 120, 255));
                draw_list->AddText(text_pos, GH_COL32_WHITE, text_str);
                draw_list->PopClipRect();
                break;
            case 2:
                GHVec4 clip_rect(p0.x, p0.y, p1.x, p1.y); // AddText() takes a GHVec4* here so let's convert.
                draw_list->AddRectFilled(p0, p1, GH_COL32(90, 90, 120, 255));
                draw_list->AddText(GHUI::GetFont(), GHUI::GetFontSize(), text_pos, GH_COL32_WHITE, text_str, NULL, 0.0f, &clip_rect);
                break;
            }
        }

        GHUI::TreePop();
    }

    GHUI_DEMO_MARKER("Layout/Overlap Mode");
    if (GHUI::TreeNode("Overlap Mode"))
    {
        static bool enable_allow_overlap = true;

        HelpMarker(
            "Hit-testing is by default performed in item submission order, which generally is perceived as 'back-to-front'.\n\n"
            "By using SetNextItemAllowOverlap() you can notify that an item may be overlapped by another. Doing so alters the hovering logic: items using AllowOverlap mode requires an extra frame to accept hovered state.");
        GHUI::Checkbox("Enable AllowOverlap", &enable_allow_overlap);

        GHVec2 button1_pos = GHUI::GetCursorScreenPos();
        GHVec2 button2_pos = GHVec2(button1_pos.x + 50.0f, button1_pos.y + 50.0f);
        if (enable_allow_overlap)
            GHUI::SetNextItemAllowOverlap();
        GHUI::Button("Button 1", GHVec2(80, 80));
        GHUI::SetCursorScreenPos(button2_pos);
        GHUI::Button("Button 2", GHVec2(80, 80));

        // This is typically used with width-spanning items.
        // (note that Selectable() has a dedicated flag GHUISelectableFlags_AllowOverlap, which is a shortcut
        // for using SetNextItemAllowOverlap(). For demo purpose we use SetNextItemAllowOverlap() here.)
        if (enable_allow_overlap)
            GHUI::SetNextItemAllowOverlap();
        GHUI::Selectable("Some Selectable", false);
        GHUI::SameLine();
        GHUI::SmallButton("++");

        GHUI::TreePop();
    }
}

static void ShowDemoFormPopups()
{
    GHUI_DEMO_MARKER("Popups");
    if (!GHUI::CollapsingHeader("Popups & Modal forms"))
        return;

    // The properties of popups forms are:
    // - They block normal mouse hovering detection outside them. (*)
    // - Unless modal, they can be closed by clicking anywhere outside them, or by pressing ESCAPE.
    // - Their visibility state (~bool) is held internally by GHUI instead of being held by the programmer as
    //   we are used to with regular Begin() calls. User can manipulate the visibility state by calling OpenPopup().
    // (*) One can use IsItemHovered(GHUIHoveredFlags_AllowWhenBlockedByPopup) to bypass it and detect hovering even
    //     when normally blocked by a popup.
    // Those three properties are connected. The library needs to hold their visibility state BECAUSE it can close
    // popups at any time.

    // Typical use for regular forms:
    //   bool my_tool_is_active = false; if (GHUI::Button("Open")) my_tool_is_active = true; [...] if (my_tool_is_active) Begin("My Tool", &my_tool_is_active) { [...] } End();
    // Typical use for popups:
    //   if (GHUI::Button("Open")) GHUI::OpenPopup("MyPopup"); if (GHUI::BeginPopup("MyPopup") { [...] EndPopup(); }

    // With popups we have to go through a library call (here OpenPopup) to manipulate the visibility state.
    // This may be a bit confusing at first but it should quickly make sense. Follow on the examples below.

    GHUI_DEMO_MARKER("Popups/Popups");
    if (GHUI::TreeNode("Popups"))
    {
        GHUI::TextWrapped(
            "When a popup is active, it inhibits interacting with forms that are behind the popup. "
            "Clicking outside the popup closes it.");

        static int selected_fish = -1;
        const char* names[] = { "Bream", "Haddock", "Mackerel", "Pollock", "Tilefish" };
        static bool toggles[] = { true, false, false, false, false };

        // Simple selection popup (if you want to show the current selection inside the Button itself,
        // you may want to build a string using the "###" operator to preserve a constant ID with a variable label)
        if (GHUI::Button("Select.."))
            GHUI::OpenPopup("my_select_popup");
        GHUI::SameLine();
        GHUI::TextUnformatted(selected_fish == -1 ? "<None>" : names[selected_fish]);
        if (GHUI::BeginPopup("my_select_popup"))
        {
            GHUI::SeparatorText("Aquarium");
            for (int i = 0; i < GH_ARRAYSIZE(names); i++)
                if (GHUI::Selectable(names[i]))
                    selected_fish = i;
            GHUI::EndPopup();
        }

        // Showing a menu with toggles
        if (GHUI::Button("Toggle.."))
            GHUI::OpenPopup("my_toggle_popup");
        if (GHUI::BeginPopup("my_toggle_popup"))
        {
            for (int i = 0; i < GH_ARRAYSIZE(names); i++)
                GHUI::MenuItem(names[i], "", &toggles[i]);
            if (GHUI::BeginMenu("Sub-menu"))
            {
                GHUI::MenuItem("Click me");
                GHUI::EndMenu();
            }

            GHUI::Separator();
            GHUI::Text("Tooltip here");
            GHUI::SetItemTooltip("I am a tooltip over a popup");

            if (GHUI::Button("Stacked Popup"))
                GHUI::OpenPopup("another popup");
            if (GHUI::BeginPopup("another popup"))
            {
                for (int i = 0; i < GH_ARRAYSIZE(names); i++)
                    GHUI::MenuItem(names[i], "", &toggles[i]);
                if (GHUI::BeginMenu("Sub-menu"))
                {
                    GHUI::MenuItem("Click me");
                    if (GHUI::Button("Stacked Popup"))
                        GHUI::OpenPopup("another popup");
                    if (GHUI::BeginPopup("another popup"))
                    {
                        GHUI::Text("I am the last one here.");
                        GHUI::EndPopup();
                    }
                    GHUI::EndMenu();
                }
                GHUI::EndPopup();
            }
            GHUI::EndPopup();
        }

        // Call the more complete ShowExampleMenuFile which we use in various places of this demo
        if (GHUI::Button("With a menu.."))
            GHUI::OpenPopup("my_file_popup");
        if (GHUI::BeginPopup("my_file_popup", GHUIFormFlags_MenuBar))
        {
            if (GHUI::BeginMenuBar())
            {
                if (GHUI::BeginMenu("File"))
                {
                    ShowExampleMenuFile();
                    GHUI::EndMenu();
                }
                if (GHUI::BeginMenu("Edit"))
                {
                    GHUI::MenuItem("Dummy");
                    GHUI::EndMenu();
                }
                GHUI::EndMenuBar();
            }
            GHUI::Text("Hello from popup!");
            GHUI::Button("This is a dummy button..");
            GHUI::EndPopup();
        }

        GHUI::TreePop();
    }

    GHUI_DEMO_MARKER("Popups/Context menus");
    if (GHUI::TreeNode("Context menus"))
    {
        HelpMarker("\"Context\" functions are simple helpers to associate a Popup to a given Item or Form identifier.");

        // BeginPopupContextItem() is a helper to provide common/simple popup behavior of essentially doing:
        //     if (id == 0)
        //         id = GetItemID(); // Use last item id
        //     if (IsItemHovered() && IsMouseReleased(GHUIMouseButton_Right))
        //         OpenPopup(id);
        //     return BeginPopup(id);
        // For advanced uses you may want to replicate and customize this code.
        // See more details in BeginPopupContextItem().

        // Example 1
        // When used after an item that has an ID (e.g. Button), we can skip providing an ID to BeginPopupContextItem(),
        // and BeginPopupContextItem() will use the last item ID as the popup ID.
        {
            const char* names[5] = { "Label1", "Label2", "Label3", "Label4", "Label5" };
            static int selected = -1;
            for (int n = 0; n < 5; n++)
            {
                if (GHUI::Selectable(names[n], selected == n))
                    selected = n;
                if (GHUI::BeginPopupContextItem()) // <-- use last item id as popup id
                {
                    selected = n;
                    GHUI::Text("This a popup for \"%s\"!", names[n]);
                    if (GHUI::Button("Close"))
                        GHUI::CloseCurrentPopup();
                    GHUI::EndPopup();
                }
                GHUI::SetItemTooltip("Right-click to open popup");
            }
        }

        // Example 2
        // Popup on a Text() element which doesn't have an identifier: we need to provide an identifier to BeginPopupContextItem().
        // Using an explicit identifier is also convenient if you want to activate the popups from different locations.
        {
            HelpMarker("Text() elements don't have stable identifiers so we need to provide one.");
            static float value = 0.5f;
            GHUI::Text("Value = %.3f <-- (1) right-click this text", value);
            if (GHUI::BeginPopupContextItem("my popup"))
            {
                if (GHUI::Selectable("Set to zero")) value = 0.0f;
                if (GHUI::Selectable("Set to PI")) value = 3.1415f;
                GHUI::SetNextItemWidth(-FLT_MIN);
                GHUI::DragFloat("##Value", &value, 0.1f, 0.0f, 0.0f);
                GHUI::EndPopup();
            }

            // We can also use OpenPopupOnItemClick() to toggle the visibility of a given popup.
            // Here we make it that right-clicking this other text element opens the same popup as above.
            // The popup itself will be submitted by the code above.
            GHUI::Text("(2) Or right-click this text");
            GHUI::OpenPopupOnItemClick("my popup", GHUIPopupFlags_MouseButtonRight);

            // Back to square one: manually open the same popup.
            if (GHUI::Button("(3) Or click this button"))
                GHUI::OpenPopup("my popup");
        }

        // Example 3
        // When using BeginPopupContextItem() with an implicit identifier (NULL == use last item ID),
        // we need to make sure your item identifier is stable.
        // In this example we showcase altering the item label while preserving its identifier, using the ### operator (see FAQ).
        {
            HelpMarker("Showcase using a popup ID linked to item ID, with the item having a changing label + stable ID using the ### operator.");
            static char name[32] = "Label1";
            char buf[64];
            sprintf(buf, "Button: %s###Button", name); // ### operator override ID ignoring the preceding label
            GHUI::Button(buf);
            if (GHUI::BeginPopupContextItem())
            {
                GHUI::Text("Edit name:");
                GHUI::InputText("##edit", name, GH_ARRAYSIZE(name));
                if (GHUI::Button("Close"))
                    GHUI::CloseCurrentPopup();
                GHUI::EndPopup();
            }
            GHUI::SameLine(); GHUI::Text("(<-- right-click here)");
        }

        GHUI::TreePop();
    }

    GHUI_DEMO_MARKER("Popups/Modals");
    if (GHUI::TreeNode("Modals"))
    {
        GHUI::TextWrapped("Modal forms are like popups but the user cannot close them by clicking outside.");

        if (GHUI::Button("Delete.."))
            GHUI::OpenPopup("Delete?");

        // Always center this form when appearing
        GHVec2 center = GHUI::GetMainViewport()->GetCenter();
        GHUI::SetNextFormPos(center, GHUICond_Appearing, GHVec2(0.5f, 0.5f));

        if (GHUI::BeginPopupModal("Delete?", NULL, GHUIFormFlags_AlwaysAutoResize))
        {
            GHUI::Text("All those beautiful files will be deleted.\nThis operation cannot be undone!");
            GHUI::Separator();

            //static int unused_i = 0;
            //GHUI::Combo("Combo", &unused_i, "Delete\0Delete harder\0");

            static bool dont_ask_me_next_time = false;
            GHUI::PushStyleVar(GHUIStyleVar_FramePadding, GHVec2(0, 0));
            GHUI::Checkbox("Don't ask me next time", &dont_ask_me_next_time);
            GHUI::PopStyleVar();

            if (GHUI::Button("OK", GHVec2(120, 0))) { GHUI::CloseCurrentPopup(); }
            GHUI::SetItemDefaultFocus();
            GHUI::SameLine();
            if (GHUI::Button("Cancel", GHVec2(120, 0))) { GHUI::CloseCurrentPopup(); }
            GHUI::EndPopup();
        }

        if (GHUI::Button("Stacked modals.."))
            GHUI::OpenPopup("Stacked 1");
        if (GHUI::BeginPopupModal("Stacked 1", NULL, GHUIFormFlags_MenuBar))
        {
            if (GHUI::BeginMenuBar())
            {
                if (GHUI::BeginMenu("File"))
                {
                    if (GHUI::MenuItem("Some menu item")) {}
                    GHUI::EndMenu();
                }
                GHUI::EndMenuBar();
            }
            GHUI::Text("Hello from Stacked The First\nUsing style.Colors[GHUICol_ModalFormDimBg] behind it.");

            // Testing behavior of widgets stacking their own regular popups over the modal.
            static int item = 1;
            static float color[4] = { 0.4f, 0.7f, 0.0f, 0.5f };
            GHUI::Combo("Combo", &item, "aaaa\0bbbb\0cccc\0dddd\0eeee\0\0");
            GHUI::ColorEdit4("color", color);

            if (GHUI::Button("Add another modal.."))
                GHUI::OpenPopup("Stacked 2");

            // Also demonstrate passing a bool* to BeginPopupModal(), this will create a regular close button which
            // will close the popup. Note that the visibility state of popups is owned by ghui, so the input value
            // of the bool actually doesn't matter here.
            bool unused_open = true;
            if (GHUI::BeginPopupModal("Stacked 2", &unused_open))
            {
                GHUI::Text("Hello from Stacked The Second!");
                if (GHUI::Button("Close"))
                    GHUI::CloseCurrentPopup();
                GHUI::EndPopup();
            }

            if (GHUI::Button("Close"))
                GHUI::CloseCurrentPopup();
            GHUI::EndPopup();
        }

        GHUI::TreePop();
    }

    GHUI_DEMO_MARKER("Popups/Menus inside a regular form");
    if (GHUI::TreeNode("Menus inside a regular form"))
    {
        GHUI::TextWrapped("Below we are testing adding menu items to a regular form. It's rather unusual but should work!");
        GHUI::Separator();

        GHUI::MenuItem("Menu item", "CTRL+M");
        if (GHUI::BeginMenu("Menu inside a regular form"))
        {
            ShowExampleMenuFile();
            GHUI::EndMenu();
        }
        GHUI::Separator();
        GHUI::TreePop();
    }
}

// Dummy data structure that we use for the Table demo.
// (pre-C++11 doesn't allow us to instantiate GHVector<MyItem> template if this structure is defined inside the demo function)
namespace
{
// We are passing our own identifier to TableSetupColumn() to facilitate identifying columns in the sorting code.
// This identifier will be passed down into GHUITableSortSpec::ColumnUserID.
// But it is possible to omit the user id parameter of TableSetupColumn() and just use the column index instead! (GHUITableSortSpec::ColumnIndex)
// If you don't use sorting, you will generally never care about giving column an ID!
enum MyItemColumnID
{
    MyItemColumnID_ID,
    MyItemColumnID_Name,
    MyItemColumnID_Action,
    MyItemColumnID_Quantity,
    MyItemColumnID_Description
};

struct MyItem
{
    int         ID;
    const char* Name;
    int         Quantity;

    // We have a problem which is affecting _only this demo_ and should not affect your code:
    // As we don't rely on std:: or other third-party library to compile ghui, we only have reliable access to qsort(),
    // however qsort doesn't allow passing user data to comparing function.
    // As a workaround, we are storing the sort specs in a static/global for the comparing function to access.
    // In your own use case you would probably pass the sort specs to your sorting/comparing functions directly and not use a global.
    // We could technically call GHUI::TableGetSortSpecs() in CompareWithSortSpecs(), but considering that this function is called
    // very often by the sorting algorithm it would be a little wasteful.
    static const GHUITableSortSpecs* s_current_sort_specs;

    static void SortWithSortSpecs(GHUITableSortSpecs* sort_specs, MyItem* items, int items_count)
    {
        s_current_sort_specs = sort_specs; // Store in variable accessible by the sort function.
        if (items_count > 1)
            qsort(items, (size_t)items_count, sizeof(items[0]), MyItem::CompareWithSortSpecs);
        s_current_sort_specs = NULL;
    }

    // Compare function to be used by qsort()
    static int GHUI_CDECL CompareWithSortSpecs(const void* lhs, const void* rhs)
    {
        const MyItem* a = (const MyItem*)lhs;
        const MyItem* b = (const MyItem*)rhs;
        for (int n = 0; n < s_current_sort_specs->SpecsCount; n++)
        {
            // Here we identify columns using the ColumnUserID value that we ourselves passed to TableSetupColumn()
            // We could also choose to identify columns based on their index (sort_spec->ColumnIndex), which is simpler!
            const GHUITableColumnSortSpecs* sort_spec = &s_current_sort_specs->Specs[n];
            int delta = 0;
            switch (sort_spec->ColumnUserID)
            {
            case MyItemColumnID_ID:             delta = (a->ID - b->ID);                break;
            case MyItemColumnID_Name:           delta = (strcmp(a->Name, b->Name));     break;
            case MyItemColumnID_Quantity:       delta = (a->Quantity - b->Quantity);    break;
            case MyItemColumnID_Description:    delta = (strcmp(a->Name, b->Name));     break;
            default: GH_ASSERT(0); break;
            }
            if (delta > 0)
                return (sort_spec->SortDirection == GHUISortDirection_Ascending) ? +1 : -1;
            if (delta < 0)
                return (sort_spec->SortDirection == GHUISortDirection_Ascending) ? -1 : +1;
        }

        // qsort() is instable so always return a way to differenciate items.
        // Your own compare function may want to avoid fallback on implicit sort specs e.g. a Name compare if it wasn't already part of the sort specs.
        return (a->ID - b->ID);
    }
};
const GHUITableSortSpecs* MyItem::s_current_sort_specs = NULL;
}

// Make the UI compact because there are so many fields
static void PushStyleCompact()
{
    GHUIStyle& style = GHUI::GetStyle();
    GHUI::PushStyleVar(GHUIStyleVar_FramePadding, GHVec2(style.FramePadding.x, (float)(int)(style.FramePadding.y * 0.60f)));
    GHUI::PushStyleVar(GHUIStyleVar_ItemSpacing, GHVec2(style.ItemSpacing.x, (float)(int)(style.ItemSpacing.y * 0.60f)));
}

static void PopStyleCompact()
{
    GHUI::PopStyleVar(2);
}

// Show a combo box with a choice of sizing policies
static void EditTableSizingFlags(GHUITableFlags* p_flags)
{
    struct EnumDesc { GHUITableFlags Value; const char* Name; const char* Tooltip; };
    static const EnumDesc policies[] =
    {
        { GHUITableFlags_None,               "Default",                            "Use default sizing policy:\n- GHUITableFlags_SizingFixedFit if ScrollX is on or if host form has GHUIFormFlags_AlwaysAutoResize.\n- GHUITableFlags_SizingStretchSame otherwise." },
        { GHUITableFlags_SizingFixedFit,     "GHUITableFlags_SizingFixedFit",     "Columns default to _WidthFixed (if resizable) or _WidthAuto (if not resizable), matching contents width." },
        { GHUITableFlags_SizingFixedSame,    "GHUITableFlags_SizingFixedSame",    "Columns are all the same width, matching the maximum contents width.\nImplicitly disable GHUITableFlags_Resizable and enable GHUITableFlags_NoKeepColumnsVisible." },
        { GHUITableFlags_SizingStretchProp,  "GHUITableFlags_SizingStretchProp",  "Columns default to _WidthStretch with weights proportional to their widths." },
        { GHUITableFlags_SizingStretchSame,  "GHUITableFlags_SizingStretchSame",  "Columns default to _WidthStretch with same weights." }
    };
    int idx;
    for (idx = 0; idx < GH_ARRAYSIZE(policies); idx++)
        if (policies[idx].Value == (*p_flags & GHUITableFlags_SizingMask_))
            break;
    const char* preview_text = (idx < GH_ARRAYSIZE(policies)) ? policies[idx].Name + (idx > 0 ? strlen("GHUITableFlags") : 0) : "";
    if (GHUI::BeginCombo("Sizing Policy", preview_text))
    {
        for (int n = 0; n < GH_ARRAYSIZE(policies); n++)
            if (GHUI::Selectable(policies[n].Name, idx == n))
                *p_flags = (*p_flags & ~GHUITableFlags_SizingMask_) | policies[n].Value;
        GHUI::EndCombo();
    }
    GHUI::SameLine();
    GHUI::TextDisabled("(?)");
    if (GHUI::BeginItemTooltip())
    {
        GHUI::PushTextWrapPos(GHUI::GetFontSize() * 50.0f);
        for (int m = 0; m < GH_ARRAYSIZE(policies); m++)
        {
            GHUI::Separator();
            GHUI::Text("%s:", policies[m].Name);
            GHUI::Separator();
            GHUI::SetCursorPosX(GHUI::GetCursorPosX() + GHUI::GetStyle().IndentSpacing * 0.5f);
            GHUI::TextUnformatted(policies[m].Tooltip);
        }
        GHUI::PopTextWrapPos();
        GHUI::EndTooltip();
    }
}

static void EditTableColumnsFlags(GHUITableColumnFlags* p_flags)
{
    GHUI::CheckboxFlags("_Disabled", p_flags, GHUITableColumnFlags_Disabled); GHUI::SameLine(); HelpMarker("Master disable flag (also hide from context menu)");
    GHUI::CheckboxFlags("_DefaultHide", p_flags, GHUITableColumnFlags_DefaultHide);
    GHUI::CheckboxFlags("_DefaultSort", p_flags, GHUITableColumnFlags_DefaultSort);
    if (GHUI::CheckboxFlags("_WidthStretch", p_flags, GHUITableColumnFlags_WidthStretch))
        *p_flags &= ~(GHUITableColumnFlags_WidthMask_ ^ GHUITableColumnFlags_WidthStretch);
    if (GHUI::CheckboxFlags("_WidthFixed", p_flags, GHUITableColumnFlags_WidthFixed))
        *p_flags &= ~(GHUITableColumnFlags_WidthMask_ ^ GHUITableColumnFlags_WidthFixed);
    GHUI::CheckboxFlags("_NoResize", p_flags, GHUITableColumnFlags_NoResize);
    GHUI::CheckboxFlags("_NoReorder", p_flags, GHUITableColumnFlags_NoReorder);
    GHUI::CheckboxFlags("_NoHide", p_flags, GHUITableColumnFlags_NoHide);
    GHUI::CheckboxFlags("_NoClip", p_flags, GHUITableColumnFlags_NoClip);
    GHUI::CheckboxFlags("_NoSort", p_flags, GHUITableColumnFlags_NoSort);
    GHUI::CheckboxFlags("_NoSortAscending", p_flags, GHUITableColumnFlags_NoSortAscending);
    GHUI::CheckboxFlags("_NoSortDescending", p_flags, GHUITableColumnFlags_NoSortDescending);
    GHUI::CheckboxFlags("_NoHeaderLabel", p_flags, GHUITableColumnFlags_NoHeaderLabel);
    GHUI::CheckboxFlags("_NoHeaderWidth", p_flags, GHUITableColumnFlags_NoHeaderWidth);
    GHUI::CheckboxFlags("_PreferSortAscending", p_flags, GHUITableColumnFlags_PreferSortAscending);
    GHUI::CheckboxFlags("_PreferSortDescending", p_flags, GHUITableColumnFlags_PreferSortDescending);
    GHUI::CheckboxFlags("_IndentEnable", p_flags, GHUITableColumnFlags_IndentEnable); GHUI::SameLine(); HelpMarker("Default for column 0");
    GHUI::CheckboxFlags("_IndentDisable", p_flags, GHUITableColumnFlags_IndentDisable); GHUI::SameLine(); HelpMarker("Default for column >0");
    GHUI::CheckboxFlags("_AngledHeader", p_flags, GHUITableColumnFlags_AngledHeader);
}

static void ShowTableColumnsStatusFlags(GHUITableColumnFlags flags)
{
    GHUI::CheckboxFlags("_IsEnabled", &flags, GHUITableColumnFlags_IsEnabled);
    GHUI::CheckboxFlags("_IsVisible", &flags, GHUITableColumnFlags_IsVisible);
    GHUI::CheckboxFlags("_IsSorted", &flags, GHUITableColumnFlags_IsSorted);
    GHUI::CheckboxFlags("_IsHovered", &flags, GHUITableColumnFlags_IsHovered);
}

static void ShowDemoFormTables()
{
    //GHUI::SetNextItemOpen(true, GHUICond_Once);
    GHUI_DEMO_MARKER("Tables");
    if (!GHUI::CollapsingHeader("Tables & Columns"))
        return;

    // Using those as a base value to create width/height that are factor of the size of our font
    const float TEXT_BASE_WIDTH = GHUI::CalcTextSize("A").x;
    const float TEXT_BASE_HEIGHT = GHUI::GetTextLineHeightWithSpacing();

    GHUI::PushID("Tables");

    int open_action = -1;
    if (GHUI::Button("Expand all"))
        open_action = 1;
    GHUI::SameLine();
    if (GHUI::Button("Collapse all"))
        open_action = 0;
    GHUI::SameLine();

    // Options
    static bool disable_indent = false;
    GHUI::Checkbox("Disable tree indentation", &disable_indent);
    GHUI::SameLine();
    HelpMarker("Disable the indenting of tree nodes so demo tables can use the full form width.");
    GHUI::Separator();
    if (disable_indent)
        GHUI::PushStyleVar(GHUIStyleVar_IndentSpacing, 0.0f);

    // About Styling of tables
    // Most settings are configured on a per-table basis via the flags passed to BeginTable() and TableSetupColumns APIs.
    // There are however a few settings that a shared and part of the GHUIStyle structure:
    //   style.CellPadding                          // Padding within each cell
    //   style.Colors[GHUICol_TableHeaderBg]       // Table header background
    //   style.Colors[GHUICol_TableBorderStrong]   // Table outer and header borders
    //   style.Colors[GHUICol_TableBorderLight]    // Table inner borders
    //   style.Colors[GHUICol_TableRowBg]          // Table row background when GHUITableFlags_RowBg is enabled (even rows)
    //   style.Colors[GHUICol_TableRowBgAlt]       // Table row background when GHUITableFlags_RowBg is enabled (odds rows)

    // Demos
    if (open_action != -1)
        GHUI::SetNextItemOpen(open_action != 0);
    GHUI_DEMO_MARKER("Tables/Basic");
    if (GHUI::TreeNode("Basic"))
    {
        // Here we will showcase three different ways to output a table.
        // They are very simple variations of a same thing!

        // [Method 1] Using TableNextRow() to create a new row, and TableSetColumnIndex() to select the column.
        // In many situations, this is the most flexible and easy to use pattern.
        HelpMarker("Using TableNextRow() + calling TableSetColumnIndex() _before_ each cell, in a loop.");
        if (GHUI::BeginTable("table1", 3))
        {
            for (int row = 0; row < 4; row++)
            {
                GHUI::TableNextRow();
                for (int column = 0; column < 3; column++)
                {
                    GHUI::TableSetColumnIndex(column);
                    GHUI::Text("Row %d Column %d", row, column);
                }
            }
            GHUI::EndTable();
        }

        // [Method 2] Using TableNextColumn() called multiple times, instead of using a for loop + TableSetColumnIndex().
        // This is generally more convenient when you have code manually submitting the contents of each column.
        HelpMarker("Using TableNextRow() + calling TableNextColumn() _before_ each cell, manually.");
        if (GHUI::BeginTable("table2", 3))
        {
            for (int row = 0; row < 4; row++)
            {
                GHUI::TableNextRow();
                GHUI::TableNextColumn();
                GHUI::Text("Row %d", row);
                GHUI::TableNextColumn();
                GHUI::Text("Some contents");
                GHUI::TableNextColumn();
                GHUI::Text("123.456");
            }
            GHUI::EndTable();
        }

        // [Method 3] We call TableNextColumn() _before_ each cell. We never call TableNextRow(),
        // as TableNextColumn() will automatically wrap around and create new rows as needed.
        // This is generally more convenient when your cells all contains the same type of data.
        HelpMarker(
            "Only using TableNextColumn(), which tends to be convenient for tables where every cell contains the same type of contents.\n"
            "This is also more similar to the old NextColumn() function of the Columns API, and provided to facilitate the Columns->Tables API transition.");
        if (GHUI::BeginTable("table3", 3))
        {
            for (int item = 0; item < 14; item++)
            {
                GHUI::TableNextColumn();
                GHUI::Text("Item %d", item);
            }
            GHUI::EndTable();
        }

        GHUI::TreePop();
    }

    if (open_action != -1)
        GHUI::SetNextItemOpen(open_action != 0);
    GHUI_DEMO_MARKER("Tables/Borders, background");
    if (GHUI::TreeNode("Borders, background"))
    {
        // Expose a few Borders related flags interactively
        enum ContentsType { CT_Text, CT_FillButton };
        static GHUITableFlags flags = GHUITableFlags_Borders | GHUITableFlags_RowBg;
        static bool display_headers = false;
        static int contents_type = CT_Text;

        PushStyleCompact();
        GHUI::CheckboxFlags("GHUITableFlags_RowBg", &flags, GHUITableFlags_RowBg);
        GHUI::CheckboxFlags("GHUITableFlags_Borders", &flags, GHUITableFlags_Borders);
        GHUI::SameLine(); HelpMarker("GHUITableFlags_Borders\n = GHUITableFlags_BordersInnerV\n | GHUITableFlags_BordersOuterV\n | GHUITableFlags_BordersInnerV\n | GHUITableFlags_BordersOuterH");
        GHUI::Indent();

        GHUI::CheckboxFlags("GHUITableFlags_BordersH", &flags, GHUITableFlags_BordersH);
        GHUI::Indent();
        GHUI::CheckboxFlags("GHUITableFlags_BordersOuterH", &flags, GHUITableFlags_BordersOuterH);
        GHUI::CheckboxFlags("GHUITableFlags_BordersInnerH", &flags, GHUITableFlags_BordersInnerH);
        GHUI::Unindent();

        GHUI::CheckboxFlags("GHUITableFlags_BordersV", &flags, GHUITableFlags_BordersV);
        GHUI::Indent();
        GHUI::CheckboxFlags("GHUITableFlags_BordersOuterV", &flags, GHUITableFlags_BordersOuterV);
        GHUI::CheckboxFlags("GHUITableFlags_BordersInnerV", &flags, GHUITableFlags_BordersInnerV);
        GHUI::Unindent();

        GHUI::CheckboxFlags("GHUITableFlags_BordersOuter", &flags, GHUITableFlags_BordersOuter);
        GHUI::CheckboxFlags("GHUITableFlags_BordersInner", &flags, GHUITableFlags_BordersInner);
        GHUI::Unindent();

        GHUI::AlignTextToFramePadding(); GHUI::Text("Cell contents:");
        GHUI::SameLine(); GHUI::RadioButton("Text", &contents_type, CT_Text);
        GHUI::SameLine(); GHUI::RadioButton("FillButton", &contents_type, CT_FillButton);
        GHUI::Checkbox("Display headers", &display_headers);
        GHUI::CheckboxFlags("GHUITableFlags_NoBordersInBody", &flags, GHUITableFlags_NoBordersInBody); GHUI::SameLine(); HelpMarker("Disable vertical borders in columns Body (borders will always appear in Headers");
        PopStyleCompact();

        if (GHUI::BeginTable("table1", 3, flags))
        {
            // Display headers so we can inspect their interaction with borders.
            // (Headers are not the main purpose of this section of the demo, so we are not elaborating on them too much. See other sections for details)
            if (display_headers)
            {
                GHUI::TableSetupColumn("One");
                GHUI::TableSetupColumn("Two");
                GHUI::TableSetupColumn("Three");
                GHUI::TableHeadersRow();
            }

            for (int row = 0; row < 5; row++)
            {
                GHUI::TableNextRow();
                for (int column = 0; column < 3; column++)
                {
                    GHUI::TableSetColumnIndex(column);
                    char buf[32];
                    sprintf(buf, "Hello %d,%d", column, row);
                    if (contents_type == CT_Text)
                        GHUI::TextUnformatted(buf);
                    else if (contents_type == CT_FillButton)
                        GHUI::Button(buf, GHVec2(-FLT_MIN, 0.0f));
                }
            }
            GHUI::EndTable();
        }
        GHUI::TreePop();
    }

    if (open_action != -1)
        GHUI::SetNextItemOpen(open_action != 0);
    GHUI_DEMO_MARKER("Tables/Resizable, stretch");
    if (GHUI::TreeNode("Resizable, stretch"))
    {
        // By default, if we don't enable ScrollX the sizing policy for each column is "Stretch"
        // All columns maintain a sizing weight, and they will occupy all available width.
        static GHUITableFlags flags = GHUITableFlags_SizingStretchSame | GHUITableFlags_Resizable | GHUITableFlags_BordersOuter | GHUITableFlags_BordersV | GHUITableFlags_ContextMenuInBody;
        PushStyleCompact();
        GHUI::CheckboxFlags("GHUITableFlags_Resizable", &flags, GHUITableFlags_Resizable);
        GHUI::CheckboxFlags("GHUITableFlags_BordersV", &flags, GHUITableFlags_BordersV);
        GHUI::SameLine(); HelpMarker("Using the _Resizable flag automatically enables the _BordersInnerV flag as well, this is why the resize borders are still showing when unchecking this.");
        PopStyleCompact();

        if (GHUI::BeginTable("table1", 3, flags))
        {
            for (int row = 0; row < 5; row++)
            {
                GHUI::TableNextRow();
                for (int column = 0; column < 3; column++)
                {
                    GHUI::TableSetColumnIndex(column);
                    GHUI::Text("Hello %d,%d", column, row);
                }
            }
            GHUI::EndTable();
        }
        GHUI::TreePop();
    }

    if (open_action != -1)
        GHUI::SetNextItemOpen(open_action != 0);
    GHUI_DEMO_MARKER("Tables/Resizable, fixed");
    if (GHUI::TreeNode("Resizable, fixed"))
    {
        // Here we use GHUITableFlags_SizingFixedFit (even though _ScrollX is not set)
        // So columns will adopt the "Fixed" policy and will maintain a fixed width regardless of the whole available width (unless table is small)
        // If there is not enough available width to fit all columns, they will however be resized down.
        // FIXME-TABLE: Providing a stretch-on-init would make sense especially for tables which don't have saved settings
        HelpMarker(
            "Using _Resizable + _SizingFixedFit flags.\n"
            "Fixed-width columns generally makes more sense if you want to use horizontal scrolling.\n\n"
            "Double-click a column border to auto-fit the column to its contents.");
        PushStyleCompact();
        static GHUITableFlags flags = GHUITableFlags_SizingFixedFit | GHUITableFlags_Resizable | GHUITableFlags_BordersOuter | GHUITableFlags_BordersV | GHUITableFlags_ContextMenuInBody;
        GHUI::CheckboxFlags("GHUITableFlags_NoHostExtendX", &flags, GHUITableFlags_NoHostExtendX);
        PopStyleCompact();

        if (GHUI::BeginTable("table1", 3, flags))
        {
            for (int row = 0; row < 5; row++)
            {
                GHUI::TableNextRow();
                for (int column = 0; column < 3; column++)
                {
                    GHUI::TableSetColumnIndex(column);
                    GHUI::Text("Hello %d,%d", column, row);
                }
            }
            GHUI::EndTable();
        }
        GHUI::TreePop();
    }

    if (open_action != -1)
        GHUI::SetNextItemOpen(open_action != 0);
    GHUI_DEMO_MARKER("Tables/Resizable, mixed");
    if (GHUI::TreeNode("Resizable, mixed"))
    {
        HelpMarker(
            "Using TableSetupColumn() to alter resizing policy on a per-column basis.\n\n"
            "When combining Fixed and Stretch columns, generally you only want one, maybe two trailing columns to use _WidthStretch.");
        static GHUITableFlags flags = GHUITableFlags_SizingFixedFit | GHUITableFlags_RowBg | GHUITableFlags_Borders | GHUITableFlags_Resizable | GHUITableFlags_Reorderable | GHUITableFlags_Hideable;

        if (GHUI::BeginTable("table1", 3, flags))
        {
            GHUI::TableSetupColumn("AAA", GHUITableColumnFlags_WidthFixed);
            GHUI::TableSetupColumn("BBB", GHUITableColumnFlags_WidthFixed);
            GHUI::TableSetupColumn("CCC", GHUITableColumnFlags_WidthStretch);
            GHUI::TableHeadersRow();
            for (int row = 0; row < 5; row++)
            {
                GHUI::TableNextRow();
                for (int column = 0; column < 3; column++)
                {
                    GHUI::TableSetColumnIndex(column);
                    GHUI::Text("%s %d,%d", (column == 2) ? "Stretch" : "Fixed", column, row);
                }
            }
            GHUI::EndTable();
        }
        if (GHUI::BeginTable("table2", 6, flags))
        {
            GHUI::TableSetupColumn("AAA", GHUITableColumnFlags_WidthFixed);
            GHUI::TableSetupColumn("BBB", GHUITableColumnFlags_WidthFixed);
            GHUI::TableSetupColumn("CCC", GHUITableColumnFlags_WidthFixed | GHUITableColumnFlags_DefaultHide);
            GHUI::TableSetupColumn("DDD", GHUITableColumnFlags_WidthStretch);
            GHUI::TableSetupColumn("EEE", GHUITableColumnFlags_WidthStretch);
            GHUI::TableSetupColumn("FFF", GHUITableColumnFlags_WidthStretch | GHUITableColumnFlags_DefaultHide);
            GHUI::TableHeadersRow();
            for (int row = 0; row < 5; row++)
            {
                GHUI::TableNextRow();
                for (int column = 0; column < 6; column++)
                {
                    GHUI::TableSetColumnIndex(column);
                    GHUI::Text("%s %d,%d", (column >= 3) ? "Stretch" : "Fixed", column, row);
                }
            }
            GHUI::EndTable();
        }
        GHUI::TreePop();
    }

    if (open_action != -1)
        GHUI::SetNextItemOpen(open_action != 0);
    GHUI_DEMO_MARKER("Tables/Reorderable, hideable, with headers");
    if (GHUI::TreeNode("Reorderable, hideable, with headers"))
    {
        HelpMarker(
            "Click and drag column headers to reorder columns.\n\n"
            "Right-click on a header to open a context menu.");
        static GHUITableFlags flags = GHUITableFlags_Resizable | GHUITableFlags_Reorderable | GHUITableFlags_Hideable | GHUITableFlags_BordersOuter | GHUITableFlags_BordersV;
        PushStyleCompact();
        GHUI::CheckboxFlags("GHUITableFlags_Resizable", &flags, GHUITableFlags_Resizable);
        GHUI::CheckboxFlags("GHUITableFlags_Reorderable", &flags, GHUITableFlags_Reorderable);
        GHUI::CheckboxFlags("GHUITableFlags_Hideable", &flags, GHUITableFlags_Hideable);
        GHUI::CheckboxFlags("GHUITableFlags_NoBordersInBody", &flags, GHUITableFlags_NoBordersInBody);
        GHUI::CheckboxFlags("GHUITableFlags_NoBordersInBodyUntilResize", &flags, GHUITableFlags_NoBordersInBodyUntilResize); GHUI::SameLine(); HelpMarker("Disable vertical borders in columns Body until hovered for resize (borders will always appear in Headers)");
        GHUI::CheckboxFlags("GHUITableFlags_HighlightHoveredColumn", &flags, GHUITableFlags_HighlightHoveredColumn);
        PopStyleCompact();

        if (GHUI::BeginTable("table1", 3, flags))
        {
            // Submit columns name with TableSetupColumn() and call TableHeadersRow() to create a row with a header in each column.
            // (Later we will show how TableSetupColumn() has other uses, optional flags, sizing weight etc.)
            GHUI::TableSetupColumn("One");
            GHUI::TableSetupColumn("Two");
            GHUI::TableSetupColumn("Three");
            GHUI::TableHeadersRow();
            for (int row = 0; row < 6; row++)
            {
                GHUI::TableNextRow();
                for (int column = 0; column < 3; column++)
                {
                    GHUI::TableSetColumnIndex(column);
                    GHUI::Text("Hello %d,%d", column, row);
                }
            }
            GHUI::EndTable();
        }

        // Use outer_size.x == 0.0f instead of default to make the table as tight as possible (only valid when no scrolling and no stretch column)
        if (GHUI::BeginTable("table2", 3, flags | GHUITableFlags_SizingFixedFit, GHVec2(0.0f, 0.0f)))
        {
            GHUI::TableSetupColumn("One");
            GHUI::TableSetupColumn("Two");
            GHUI::TableSetupColumn("Three");
            GHUI::TableHeadersRow();
            for (int row = 0; row < 6; row++)
            {
                GHUI::TableNextRow();
                for (int column = 0; column < 3; column++)
                {
                    GHUI::TableSetColumnIndex(column);
                    GHUI::Text("Fixed %d,%d", column, row);
                }
            }
            GHUI::EndTable();
        }
        GHUI::TreePop();
    }

    if (open_action != -1)
        GHUI::SetNextItemOpen(open_action != 0);
    GHUI_DEMO_MARKER("Tables/Padding");
    if (GHUI::TreeNode("Padding"))
    {
        // First example: showcase use of padding flags and effect of BorderOuterV/BorderInnerV on X padding.
        // We don't expose BorderOuterH/BorderInnerH here because they have no effect on X padding.
        HelpMarker(
            "We often want outer padding activated when any using features which makes the edges of a column visible:\n"
            "e.g.:\n"
            "- BorderOuterV\n"
            "- any form of row selection\n"
            "Because of this, activating BorderOuterV sets the default to PadOuterX. Using PadOuterX or NoPadOuterX you can override the default.\n\n"
            "Actual padding values are using style.CellPadding.\n\n"
            "In this demo we don't show horizontal borders to emphasize how they don't affect default horizontal padding.");

        static GHUITableFlags flags1 = GHUITableFlags_BordersV;
        PushStyleCompact();
        GHUI::CheckboxFlags("GHUITableFlags_PadOuterX", &flags1, GHUITableFlags_PadOuterX);
        GHUI::SameLine(); HelpMarker("Enable outer-most padding (default if GHUITableFlags_BordersOuterV is set)");
        GHUI::CheckboxFlags("GHUITableFlags_NoPadOuterX", &flags1, GHUITableFlags_NoPadOuterX);
        GHUI::SameLine(); HelpMarker("Disable outer-most padding (default if GHUITableFlags_BordersOuterV is not set)");
        GHUI::CheckboxFlags("GHUITableFlags_NoPadInnerX", &flags1, GHUITableFlags_NoPadInnerX);
        GHUI::SameLine(); HelpMarker("Disable inner padding between columns (double inner padding if BordersOuterV is on, single inner padding if BordersOuterV is off)");
        GHUI::CheckboxFlags("GHUITableFlags_BordersOuterV", &flags1, GHUITableFlags_BordersOuterV);
        GHUI::CheckboxFlags("GHUITableFlags_BordersInnerV", &flags1, GHUITableFlags_BordersInnerV);
        static bool show_headers = false;
        GHUI::Checkbox("show_headers", &show_headers);
        PopStyleCompact();

        if (GHUI::BeginTable("table_padding", 3, flags1))
        {
            if (show_headers)
            {
                GHUI::TableSetupColumn("One");
                GHUI::TableSetupColumn("Two");
                GHUI::TableSetupColumn("Three");
                GHUI::TableHeadersRow();
            }

            for (int row = 0; row < 5; row++)
            {
                GHUI::TableNextRow();
                for (int column = 0; column < 3; column++)
                {
                    GHUI::TableSetColumnIndex(column);
                    if (row == 0)
                    {
                        GHUI::Text("Avail %.2f", GHUI::GetContentRegionAvail().x);
                    }
                    else
                    {
                        char buf[32];
                        sprintf(buf, "Hello %d,%d", column, row);
                        GHUI::Button(buf, GHVec2(-FLT_MIN, 0.0f));
                    }
                    //if (GHUI::TableGetColumnFlags() & GHUITableColumnFlags_IsHovered)
                    //    GHUI::TableSetBgColor(GHUITableBgTarget_CellBg, GH_COL32(0, 100, 0, 255));
                }
            }
            GHUI::EndTable();
        }

        // Second example: set style.CellPadding to (0.0) or a custom value.
        // FIXME-TABLE: Vertical border effectively not displayed the same way as horizontal one...
        HelpMarker("Setting style.CellPadding to (0,0) or a custom value.");
        static GHUITableFlags flags2 = GHUITableFlags_Borders | GHUITableFlags_RowBg;
        static GHVec2 cell_padding(0.0f, 0.0f);
        static bool show_widget_frame_bg = true;

        PushStyleCompact();
        GHUI::CheckboxFlags("GHUITableFlags_Borders", &flags2, GHUITableFlags_Borders);
        GHUI::CheckboxFlags("GHUITableFlags_BordersH", &flags2, GHUITableFlags_BordersH);
        GHUI::CheckboxFlags("GHUITableFlags_BordersV", &flags2, GHUITableFlags_BordersV);
        GHUI::CheckboxFlags("GHUITableFlags_BordersInner", &flags2, GHUITableFlags_BordersInner);
        GHUI::CheckboxFlags("GHUITableFlags_BordersOuter", &flags2, GHUITableFlags_BordersOuter);
        GHUI::CheckboxFlags("GHUITableFlags_RowBg", &flags2, GHUITableFlags_RowBg);
        GHUI::CheckboxFlags("GHUITableFlags_Resizable", &flags2, GHUITableFlags_Resizable);
        GHUI::Checkbox("show_widget_frame_bg", &show_widget_frame_bg);
        GHUI::SliderFloat2("CellPadding", &cell_padding.x, 0.0f, 10.0f, "%.0f");
        PopStyleCompact();

        GHUI::PushStyleVar(GHUIStyleVar_CellPadding, cell_padding);
        if (GHUI::BeginTable("table_padding_2", 3, flags2))
        {
            static char text_bufs[3 * 5][16]; // Mini text storage for 3x5 cells
            static bool init = true;
            if (!show_widget_frame_bg)
                GHUI::PushStyleColor(GHUICol_FrameBg, 0);
            for (int cell = 0; cell < 3 * 5; cell++)
            {
                GHUI::TableNextColumn();
                if (init)
                    strcpy(text_bufs[cell], "edit me");
                GHUI::SetNextItemWidth(-FLT_MIN);
                GHUI::PushID(cell);
                GHUI::InputText("##cell", text_bufs[cell], GH_ARRAYSIZE(text_bufs[cell]));
                GHUI::PopID();
            }
            if (!show_widget_frame_bg)
                GHUI::PopStyleColor();
            init = false;
            GHUI::EndTable();
        }
        GHUI::PopStyleVar();

        GHUI::TreePop();
    }

    if (open_action != -1)
        GHUI::SetNextItemOpen(open_action != 0);
    GHUI_DEMO_MARKER("Tables/Explicit widths");
    if (GHUI::TreeNode("Sizing policies"))
    {
        static GHUITableFlags flags1 = GHUITableFlags_BordersV | GHUITableFlags_BordersOuterH | GHUITableFlags_RowBg | GHUITableFlags_ContextMenuInBody;
        PushStyleCompact();
        GHUI::CheckboxFlags("GHUITableFlags_Resizable", &flags1, GHUITableFlags_Resizable);
        GHUI::CheckboxFlags("GHUITableFlags_NoHostExtendX", &flags1, GHUITableFlags_NoHostExtendX);
        PopStyleCompact();

        static GHUITableFlags sizing_policy_flags[4] = { GHUITableFlags_SizingFixedFit, GHUITableFlags_SizingFixedSame, GHUITableFlags_SizingStretchProp, GHUITableFlags_SizingStretchSame };
        for (int table_n = 0; table_n < 4; table_n++)
        {
            GHUI::PushID(table_n);
            GHUI::SetNextItemWidth(TEXT_BASE_WIDTH * 30);
            EditTableSizingFlags(&sizing_policy_flags[table_n]);

            // To make it easier to understand the different sizing policy,
            // For each policy: we display one table where the columns have equal contents width, and one where the columns have different contents width.
            if (GHUI::BeginTable("table1", 3, sizing_policy_flags[table_n] | flags1))
            {
                for (int row = 0; row < 3; row++)
                {
                    GHUI::TableNextRow();
                    GHUI::TableNextColumn(); GHUI::Text("Oh ");
                    GHUI::TableNextColumn(); GHUI::Text("Oh ");
                    GHUI::TableNextColumn(); GHUI::Text("Oh ");
                }
                GHUI::EndTable();
            }
            if (GHUI::BeginTable("table2", 3, sizing_policy_flags[table_n] | flags1))
            {
                for (int row = 0; row < 3; row++)
                {
                    GHUI::TableNextRow();
                    GHUI::TableNextColumn(); GHUI::Text("AAAA");
                    GHUI::TableNextColumn(); GHUI::Text("BBBBBBBB");
                    GHUI::TableNextColumn(); GHUI::Text("CCCCCCCCCCCC");
                }
                GHUI::EndTable();
            }
            GHUI::PopID();
        }

        GHUI::Spacing();
        GHUI::TextUnformatted("Advanced");
        GHUI::SameLine();
        HelpMarker("This section allows you to interact and see the effect of various sizing policies depending on whether Scroll is enabled and the contents of your columns.");

        enum ContentsType { CT_ShowWidth, CT_ShortText, CT_LongText, CT_Button, CT_FillButton, CT_InputText };
        static GHUITableFlags flags = GHUITableFlags_ScrollY | GHUITableFlags_Borders | GHUITableFlags_RowBg | GHUITableFlags_Resizable;
        static int contents_type = CT_ShowWidth;
        static int column_count = 3;

        PushStyleCompact();
        GHUI::PushID("Advanced");
        GHUI::PushItemWidth(TEXT_BASE_WIDTH * 30);
        EditTableSizingFlags(&flags);
        GHUI::Combo("Contents", &contents_type, "Show width\0Short Text\0Long Text\0Button\0Fill Button\0InputText\0");
        if (contents_type == CT_FillButton)
        {
            GHUI::SameLine();
            HelpMarker("Be mindful that using right-alignment (e.g. size.x = -FLT_MIN) creates a feedback loop where contents width can feed into auto-column width can feed into contents width.");
        }
        GHUI::DragInt("Columns", &column_count, 0.1f, 1, 64, "%d", GHUISliderFlags_AlwaysClamp);
        GHUI::CheckboxFlags("GHUITableFlags_Resizable", &flags, GHUITableFlags_Resizable);
        GHUI::CheckboxFlags("GHUITableFlags_PreciseWidths", &flags, GHUITableFlags_PreciseWidths);
        GHUI::SameLine(); HelpMarker("Disable distributing remainder width to stretched columns (width allocation on a 100-wide table with 3 columns: Without this flag: 33,33,34. With this flag: 33,33,33). With larger number of columns, resizing will appear to be less smooth.");
        GHUI::CheckboxFlags("GHUITableFlags_ScrollX", &flags, GHUITableFlags_ScrollX);
        GHUI::CheckboxFlags("GHUITableFlags_ScrollY", &flags, GHUITableFlags_ScrollY);
        GHUI::CheckboxFlags("GHUITableFlags_NoClip", &flags, GHUITableFlags_NoClip);
        GHUI::PopItemWidth();
        GHUI::PopID();
        PopStyleCompact();

        if (GHUI::BeginTable("table2", column_count, flags, GHVec2(0.0f, TEXT_BASE_HEIGHT * 7)))
        {
            for (int cell = 0; cell < 10 * column_count; cell++)
            {
                GHUI::TableNextColumn();
                int column = GHUI::TableGetColumnIndex();
                int row = GHUI::TableGetRowIndex();

                GHUI::PushID(cell);
                char label[32];
                static char text_buf[32] = "";
                sprintf(label, "Hello %d,%d", column, row);
                switch (contents_type)
                {
                case CT_ShortText:  GHUI::TextUnformatted(label); break;
                case CT_LongText:   GHUI::Text("Some %s text %d,%d\nOver two lines..", column == 0 ? "long" : "longeeer", column, row); break;
                case CT_ShowWidth:  GHUI::Text("W: %.1f", GHUI::GetContentRegionAvail().x); break;
                case CT_Button:     GHUI::Button(label); break;
                case CT_FillButton: GHUI::Button(label, GHVec2(-FLT_MIN, 0.0f)); break;
                case CT_InputText:  GHUI::SetNextItemWidth(-FLT_MIN); GHUI::InputText("##", text_buf, GH_ARRAYSIZE(text_buf)); break;
                }
                GHUI::PopID();
            }
            GHUI::EndTable();
        }
        GHUI::TreePop();
    }

    if (open_action != -1)
        GHUI::SetNextItemOpen(open_action != 0);
    GHUI_DEMO_MARKER("Tables/Vertical scrolling, with clipping");
    if (GHUI::TreeNode("Vertical scrolling, with clipping"))
    {
        HelpMarker("Here we activate ScrollY, which will create a child form container to allow hosting scrollable contents.\n\nWe also demonstrate using GHUIListClipper to virtualize the submission of many items.");
        static GHUITableFlags flags = GHUITableFlags_ScrollY | GHUITableFlags_RowBg | GHUITableFlags_BordersOuter | GHUITableFlags_BordersV | GHUITableFlags_Resizable | GHUITableFlags_Reorderable | GHUITableFlags_Hideable;

        PushStyleCompact();
        GHUI::CheckboxFlags("GHUITableFlags_ScrollY", &flags, GHUITableFlags_ScrollY);
        PopStyleCompact();

        // When using ScrollX or ScrollY we need to specify a size for our table container!
        // Otherwise by default the table will fit all available space, like a BeginChild() call.
        GHVec2 outer_size = GHVec2(0.0f, TEXT_BASE_HEIGHT * 8);
        if (GHUI::BeginTable("table_scrolly", 3, flags, outer_size))
        {
            GHUI::TableSetupScrollFreeze(0, 1); // Make top row always visible
            GHUI::TableSetupColumn("One", GHUITableColumnFlags_None);
            GHUI::TableSetupColumn("Two", GHUITableColumnFlags_None);
            GHUI::TableSetupColumn("Three", GHUITableColumnFlags_None);
            GHUI::TableHeadersRow();

            // Demonstrate using clipper for large vertical lists
            GHUIListClipper clipper;
            clipper.Begin(1000);
            while (clipper.Step())
            {
                for (int row = clipper.DisplayStart; row < clipper.DisplayEnd; row++)
                {
                    GHUI::TableNextRow();
                    for (int column = 0; column < 3; column++)
                    {
                        GHUI::TableSetColumnIndex(column);
                        GHUI::Text("Hello %d,%d", column, row);
                    }
                }
            }
            GHUI::EndTable();
        }
        GHUI::TreePop();
    }

    if (open_action != -1)
        GHUI::SetNextItemOpen(open_action != 0);
    GHUI_DEMO_MARKER("Tables/Horizontal scrolling");
    if (GHUI::TreeNode("Horizontal scrolling"))
    {
        HelpMarker(
            "When ScrollX is enabled, the default sizing policy becomes GHUITableFlags_SizingFixedFit, "
            "as automatically stretching columns doesn't make much sense with horizontal scrolling.\n\n"
            "Also note that as of the current version, you will almost always want to enable ScrollY along with ScrollX,"
            "because the container form won't automatically extend vertically to fix contents (this may be improved in future versions).");
        static GHUITableFlags flags = GHUITableFlags_ScrollX | GHUITableFlags_ScrollY | GHUITableFlags_RowBg | GHUITableFlags_BordersOuter | GHUITableFlags_BordersV | GHUITableFlags_Resizable | GHUITableFlags_Reorderable | GHUITableFlags_Hideable;
        static int freeze_cols = 1;
        static int freeze_rows = 1;

        PushStyleCompact();
        GHUI::CheckboxFlags("GHUITableFlags_Resizable", &flags, GHUITableFlags_Resizable);
        GHUI::CheckboxFlags("GHUITableFlags_ScrollX", &flags, GHUITableFlags_ScrollX);
        GHUI::CheckboxFlags("GHUITableFlags_ScrollY", &flags, GHUITableFlags_ScrollY);
        GHUI::SetNextItemWidth(GHUI::GetFrameHeight());
        GHUI::DragInt("freeze_cols", &freeze_cols, 0.2f, 0, 9, NULL, GHUISliderFlags_NoInput);
        GHUI::SetNextItemWidth(GHUI::GetFrameHeight());
        GHUI::DragInt("freeze_rows", &freeze_rows, 0.2f, 0, 9, NULL, GHUISliderFlags_NoInput);
        PopStyleCompact();

        // When using ScrollX or ScrollY we need to specify a size for our table container!
        // Otherwise by default the table will fit all available space, like a BeginChild() call.
        GHVec2 outer_size = GHVec2(0.0f, TEXT_BASE_HEIGHT * 8);
        if (GHUI::BeginTable("table_scrollx", 7, flags, outer_size))
        {
            GHUI::TableSetupScrollFreeze(freeze_cols, freeze_rows);
            GHUI::TableSetupColumn("Line #", GHUITableColumnFlags_NoHide); // Make the first column not hideable to match our use of TableSetupScrollFreeze()
            GHUI::TableSetupColumn("One");
            GHUI::TableSetupColumn("Two");
            GHUI::TableSetupColumn("Three");
            GHUI::TableSetupColumn("Four");
            GHUI::TableSetupColumn("Five");
            GHUI::TableSetupColumn("Six");
            GHUI::TableHeadersRow();
            for (int row = 0; row < 20; row++)
            {
                GHUI::TableNextRow();
                for (int column = 0; column < 7; column++)
                {
                    // Both TableNextColumn() and TableSetColumnIndex() return true when a column is visible or performing width measurement.
                    // Because here we know that:
                    // - A) all our columns are contributing the same to row height
                    // - B) column 0 is always visible,
                    // We only always submit this one column and can skip others.
                    // More advanced per-column clipping behaviors may benefit from polling the status flags via TableGetColumnFlags().
                    if (!GHUI::TableSetColumnIndex(column) && column > 0)
                        continue;
                    if (column == 0)
                        GHUI::Text("Line %d", row);
                    else
                        GHUI::Text("Hello world %d,%d", column, row);
                }
            }
            GHUI::EndTable();
        }

        GHUI::Spacing();
        GHUI::TextUnformatted("Stretch + ScrollX");
        GHUI::SameLine();
        HelpMarker(
            "Showcase using Stretch columns + ScrollX together: "
            "this is rather unusual and only makes sense when specifying an 'inner_width' for the table!\n"
            "Without an explicit value, inner_width is == outer_size.x and therefore using Stretch columns + ScrollX together doesn't make sense.");
        static GHUITableFlags flags2 = GHUITableFlags_SizingStretchSame | GHUITableFlags_ScrollX | GHUITableFlags_ScrollY | GHUITableFlags_BordersOuter | GHUITableFlags_RowBg | GHUITableFlags_ContextMenuInBody;
        static float inner_width = 1000.0f;
        PushStyleCompact();
        GHUI::PushID("flags3");
        GHUI::PushItemWidth(TEXT_BASE_WIDTH * 30);
        GHUI::CheckboxFlags("GHUITableFlags_ScrollX", &flags2, GHUITableFlags_ScrollX);
        GHUI::DragFloat("inner_width", &inner_width, 1.0f, 0.0f, FLT_MAX, "%.1f");
        GHUI::PopItemWidth();
        GHUI::PopID();
        PopStyleCompact();
        if (GHUI::BeginTable("table2", 7, flags2, outer_size, inner_width))
        {
            for (int cell = 0; cell < 20 * 7; cell++)
            {
                GHUI::TableNextColumn();
                GHUI::Text("Hello world %d,%d", GHUI::TableGetColumnIndex(), GHUI::TableGetRowIndex());
            }
            GHUI::EndTable();
        }
        GHUI::TreePop();
    }

    if (open_action != -1)
        GHUI::SetNextItemOpen(open_action != 0);
    GHUI_DEMO_MARKER("Tables/Columns flags");
    if (GHUI::TreeNode("Columns flags"))
    {
        // Create a first table just to show all the options/flags we want to make visible in our example!
        const int column_count = 3;
        const char* column_names[column_count] = { "One", "Two", "Three" };
        static GHUITableColumnFlags column_flags[column_count] = { GHUITableColumnFlags_DefaultSort, GHUITableColumnFlags_None, GHUITableColumnFlags_DefaultHide };
        static GHUITableColumnFlags column_flags_out[column_count] = { 0, 0, 0 }; // Output from TableGetColumnFlags()

        if (GHUI::BeginTable("table_columns_flags_checkboxes", column_count, GHUITableFlags_None))
        {
            PushStyleCompact();
            for (int column = 0; column < column_count; column++)
            {
                GHUI::TableNextColumn();
                GHUI::PushID(column);
                GHUI::AlignTextToFramePadding(); // FIXME-TABLE: Workaround for wrong text baseline propagation across columns
                GHUI::Text("'%s'", column_names[column]);
                GHUI::Spacing();
                GHUI::Text("Input flags:");
                EditTableColumnsFlags(&column_flags[column]);
                GHUI::Spacing();
                GHUI::Text("Output flags:");
                GHUI::BeginDisabled();
                ShowTableColumnsStatusFlags(column_flags_out[column]);
                GHUI::EndDisabled();
                GHUI::PopID();
            }
            PopStyleCompact();
            GHUI::EndTable();
        }

        // Create the real table we care about for the example!
        // We use a scrolling table to be able to showcase the difference between the _IsEnabled and _IsVisible flags above, otherwise in
        // a non-scrolling table columns are always visible (unless using GHUITableFlags_NoKeepColumnsVisible + resizing the parent form down)
        const GHUITableFlags flags
            = GHUITableFlags_SizingFixedFit | GHUITableFlags_ScrollX | GHUITableFlags_ScrollY
            | GHUITableFlags_RowBg | GHUITableFlags_BordersOuter | GHUITableFlags_BordersV
            | GHUITableFlags_Resizable | GHUITableFlags_Reorderable | GHUITableFlags_Hideable | GHUITableFlags_Sortable;
        GHVec2 outer_size = GHVec2(0.0f, TEXT_BASE_HEIGHT * 9);
        if (GHUI::BeginTable("table_columns_flags", column_count, flags, outer_size))
        {
            bool has_angled_header = false;
            for (int column = 0; column < column_count; column++)
            {
                has_angled_header |= (column_flags[column] & GHUITableColumnFlags_AngledHeader) != 0;
                GHUI::TableSetupColumn(column_names[column], column_flags[column]);
            }
            if (has_angled_header)
                GHUI::TableAngledHeadersRow();
            GHUI::TableHeadersRow();
            for (int column = 0; column < column_count; column++)
                column_flags_out[column] = GHUI::TableGetColumnFlags(column);
            float indent_step = (float)((int)TEXT_BASE_WIDTH / 2);
            for (int row = 0; row < 8; row++)
            {
                GHUI::Indent(indent_step); // Add some indentation to demonstrate usage of per-column IndentEnable/IndentDisable flags.
                GHUI::TableNextRow();
                for (int column = 0; column < column_count; column++)
                {
                    GHUI::TableSetColumnIndex(column);
                    GHUI::Text("%s %s", (column == 0) ? "Indented" : "Hello", GHUI::TableGetColumnName(column));
                }
            }
            GHUI::Unindent(indent_step * 8.0f);

            GHUI::EndTable();
        }
        GHUI::TreePop();
    }

    if (open_action != -1)
        GHUI::SetNextItemOpen(open_action != 0);
    GHUI_DEMO_MARKER("Tables/Columns widths");
    if (GHUI::TreeNode("Columns widths"))
    {
        HelpMarker("Using TableSetupColumn() to setup default width.");

        static GHUITableFlags flags1 = GHUITableFlags_Borders | GHUITableFlags_NoBordersInBodyUntilResize;
        PushStyleCompact();
        GHUI::CheckboxFlags("GHUITableFlags_Resizable", &flags1, GHUITableFlags_Resizable);
        GHUI::CheckboxFlags("GHUITableFlags_NoBordersInBodyUntilResize", &flags1, GHUITableFlags_NoBordersInBodyUntilResize);
        PopStyleCompact();
        if (GHUI::BeginTable("table1", 3, flags1))
        {
            // We could also set GHUITableFlags_SizingFixedFit on the table and all columns will default to GHUITableColumnFlags_WidthFixed.
            GHUI::TableSetupColumn("one", GHUITableColumnFlags_WidthFixed, 100.0f); // Default to 100.0f
            GHUI::TableSetupColumn("two", GHUITableColumnFlags_WidthFixed, 200.0f); // Default to 200.0f
            GHUI::TableSetupColumn("three", GHUITableColumnFlags_WidthFixed);       // Default to auto
            GHUI::TableHeadersRow();
            for (int row = 0; row < 4; row++)
            {
                GHUI::TableNextRow();
                for (int column = 0; column < 3; column++)
                {
                    GHUI::TableSetColumnIndex(column);
                    if (row == 0)
                        GHUI::Text("(w: %5.1f)", GHUI::GetContentRegionAvail().x);
                    else
                        GHUI::Text("Hello %d,%d", column, row);
                }
            }
            GHUI::EndTable();
        }

        HelpMarker("Using TableSetupColumn() to setup explicit width.\n\nUnless _NoKeepColumnsVisible is set, fixed columns with set width may still be shrunk down if there's not enough space in the host.");

        static GHUITableFlags flags2 = GHUITableFlags_None;
        PushStyleCompact();
        GHUI::CheckboxFlags("GHUITableFlags_NoKeepColumnsVisible", &flags2, GHUITableFlags_NoKeepColumnsVisible);
        GHUI::CheckboxFlags("GHUITableFlags_BordersInnerV", &flags2, GHUITableFlags_BordersInnerV);
        GHUI::CheckboxFlags("GHUITableFlags_BordersOuterV", &flags2, GHUITableFlags_BordersOuterV);
        PopStyleCompact();
        if (GHUI::BeginTable("table2", 4, flags2))
        {
            // We could also set GHUITableFlags_SizingFixedFit on the table and all columns will default to GHUITableColumnFlags_WidthFixed.
            GHUI::TableSetupColumn("", GHUITableColumnFlags_WidthFixed, 100.0f);
            GHUI::TableSetupColumn("", GHUITableColumnFlags_WidthFixed, TEXT_BASE_WIDTH * 15.0f);
            GHUI::TableSetupColumn("", GHUITableColumnFlags_WidthFixed, TEXT_BASE_WIDTH * 30.0f);
            GHUI::TableSetupColumn("", GHUITableColumnFlags_WidthFixed, TEXT_BASE_WIDTH * 15.0f);
            for (int row = 0; row < 5; row++)
            {
                GHUI::TableNextRow();
                for (int column = 0; column < 4; column++)
                {
                    GHUI::TableSetColumnIndex(column);
                    if (row == 0)
                        GHUI::Text("(w: %5.1f)", GHUI::GetContentRegionAvail().x);
                    else
                        GHUI::Text("Hello %d,%d", column, row);
                }
            }
            GHUI::EndTable();
        }
        GHUI::TreePop();
    }

    if (open_action != -1)
        GHUI::SetNextItemOpen(open_action != 0);
    GHUI_DEMO_MARKER("Tables/Nested tables");
    if (GHUI::TreeNode("Nested tables"))
    {
        HelpMarker("This demonstrates embedding a table into another table cell.");

        if (GHUI::BeginTable("table_nested1", 2, GHUITableFlags_Borders | GHUITableFlags_Resizable | GHUITableFlags_Reorderable | GHUITableFlags_Hideable))
        {
            GHUI::TableSetupColumn("A0");
            GHUI::TableSetupColumn("A1");
            GHUI::TableHeadersRow();

            GHUI::TableNextColumn();
            GHUI::Text("A0 Row 0");
            {
                float rows_height = TEXT_BASE_HEIGHT * 2;
                if (GHUI::BeginTable("table_nested2", 2, GHUITableFlags_Borders | GHUITableFlags_Resizable | GHUITableFlags_Reorderable | GHUITableFlags_Hideable))
                {
                    GHUI::TableSetupColumn("B0");
                    GHUI::TableSetupColumn("B1");
                    GHUI::TableHeadersRow();

                    GHUI::TableNextRow(GHUITableRowFlags_None, rows_height);
                    GHUI::TableNextColumn();
                    GHUI::Text("B0 Row 0");
                    GHUI::TableNextColumn();
                    GHUI::Text("B1 Row 0");
                    GHUI::TableNextRow(GHUITableRowFlags_None, rows_height);
                    GHUI::TableNextColumn();
                    GHUI::Text("B0 Row 1");
                    GHUI::TableNextColumn();
                    GHUI::Text("B1 Row 1");

                    GHUI::EndTable();
                }
            }
            GHUI::TableNextColumn(); GHUI::Text("A1 Row 0");
            GHUI::TableNextColumn(); GHUI::Text("A0 Row 1");
            GHUI::TableNextColumn(); GHUI::Text("A1 Row 1");
            GHUI::EndTable();
        }
        GHUI::TreePop();
    }

    if (open_action != -1)
        GHUI::SetNextItemOpen(open_action != 0);
    GHUI_DEMO_MARKER("Tables/Row height");
    if (GHUI::TreeNode("Row height"))
    {
        HelpMarker("You can pass a 'min_row_height' to TableNextRow().\n\nRows are padded with 'style.CellPadding.y' on top and bottom, so effectively the minimum row height will always be >= 'style.CellPadding.y * 2.0f'.\n\nWe cannot honor a _maximum_ row height as that would require a unique clipping rectangle per row.");
        if (GHUI::BeginTable("table_row_height", 1, GHUITableFlags_Borders))
        {
            for (int row = 0; row < 8; row++)
            {
                float min_row_height = (float)(int)(TEXT_BASE_HEIGHT * 0.30f * row);
                GHUI::TableNextRow(GHUITableRowFlags_None, min_row_height);
                GHUI::TableNextColumn();
                GHUI::Text("min_row_height = %.2f", min_row_height);
            }
            GHUI::EndTable();
        }

        HelpMarker("Showcase using SameLine(0,0) to share Current Line Height between cells.\n\nPlease note that Tables Row Height is not the same thing as Current Line Height, as a table cell may contains multiple lines.");
        if (GHUI::BeginTable("table_share_lineheight", 2, GHUITableFlags_Borders))
        {
            GHUI::TableNextRow();
            GHUI::TableNextColumn();
            GHUI::ColorButton("##1", GHVec4(0.13f, 0.26f, 0.40f, 1.0f), GHUIColorEditFlags_None, GHVec2(40, 40));
            GHUI::TableNextColumn();
            GHUI::Text("Line 1");
            GHUI::Text("Line 2");

            GHUI::TableNextRow();
            GHUI::TableNextColumn();
            GHUI::ColorButton("##2", GHVec4(0.13f, 0.26f, 0.40f, 1.0f), GHUIColorEditFlags_None, GHVec2(40, 40));
            GHUI::TableNextColumn();
            GHUI::SameLine(0.0f, 0.0f); // Reuse line height from previous column
            GHUI::Text("Line 1, with SameLine(0,0)");
            GHUI::Text("Line 2");

            GHUI::EndTable();
        }

        HelpMarker("Showcase altering CellPadding.y between rows. Note that CellPadding.x is locked for the entire table.");
        if (GHUI::BeginTable("table_changing_cellpadding_y", 1, GHUITableFlags_Borders))
        {
            GHUIStyle& style = GHUI::GetStyle();
            for (int row = 0; row < 8; row++)
            {
                if ((row % 3) == 2)
                    GHUI::PushStyleVar(GHUIStyleVar_CellPadding, GHVec2(style.CellPadding.x, 20.0f));
                GHUI::TableNextRow(GHUITableRowFlags_None);
                GHUI::TableNextColumn();
                GHUI::Text("CellPadding.y = %.2f", style.CellPadding.y);
                if ((row % 3) == 2)
                    GHUI::PopStyleVar();
            }
            GHUI::EndTable();
        }

        GHUI::TreePop();
    }

    if (open_action != -1)
        GHUI::SetNextItemOpen(open_action != 0);
    GHUI_DEMO_MARKER("Tables/Outer size");
    if (GHUI::TreeNode("Outer size"))
    {
        // Showcasing use of GHUITableFlags_NoHostExtendX and GHUITableFlags_NoHostExtendY
        // Important to that note how the two flags have slightly different behaviors!
        GHUI::Text("Using NoHostExtendX and NoHostExtendY:");
        PushStyleCompact();
        static GHUITableFlags flags = GHUITableFlags_Borders | GHUITableFlags_Resizable | GHUITableFlags_ContextMenuInBody | GHUITableFlags_RowBg | GHUITableFlags_SizingFixedFit | GHUITableFlags_NoHostExtendX;
        GHUI::CheckboxFlags("GHUITableFlags_NoHostExtendX", &flags, GHUITableFlags_NoHostExtendX);
        GHUI::SameLine(); HelpMarker("Make outer width auto-fit to columns, overriding outer_size.x value.\n\nOnly available when ScrollX/ScrollY are disabled and Stretch columns are not used.");
        GHUI::CheckboxFlags("GHUITableFlags_NoHostExtendY", &flags, GHUITableFlags_NoHostExtendY);
        GHUI::SameLine(); HelpMarker("Make outer height stop exactly at outer_size.y (prevent auto-extending table past the limit).\n\nOnly available when ScrollX/ScrollY are disabled. Data below the limit will be clipped and not visible.");
        PopStyleCompact();

        GHVec2 outer_size = GHVec2(0.0f, TEXT_BASE_HEIGHT * 5.5f);
        if (GHUI::BeginTable("table1", 3, flags, outer_size))
        {
            for (int row = 0; row < 10; row++)
            {
                GHUI::TableNextRow();
                for (int column = 0; column < 3; column++)
                {
                    GHUI::TableNextColumn();
                    GHUI::Text("Cell %d,%d", column, row);
                }
            }
            GHUI::EndTable();
        }
        GHUI::SameLine();
        GHUI::Text("Hello!");

        GHUI::Spacing();

        GHUI::Text("Using explicit size:");
        if (GHUI::BeginTable("table2", 3, GHUITableFlags_Borders | GHUITableFlags_RowBg, GHVec2(TEXT_BASE_WIDTH * 30, 0.0f)))
        {
            for (int row = 0; row < 5; row++)
            {
                GHUI::TableNextRow();
                for (int column = 0; column < 3; column++)
                {
                    GHUI::TableNextColumn();
                    GHUI::Text("Cell %d,%d", column, row);
                }
            }
            GHUI::EndTable();
        }
        GHUI::SameLine();
        if (GHUI::BeginTable("table3", 3, GHUITableFlags_Borders | GHUITableFlags_RowBg, GHVec2(TEXT_BASE_WIDTH * 30, 0.0f)))
        {
            for (int row = 0; row < 3; row++)
            {
                GHUI::TableNextRow(0, TEXT_BASE_HEIGHT * 1.5f);
                for (int column = 0; column < 3; column++)
                {
                    GHUI::TableNextColumn();
                    GHUI::Text("Cell %d,%d", column, row);
                }
            }
            GHUI::EndTable();
        }

        GHUI::TreePop();
    }

    if (open_action != -1)
        GHUI::SetNextItemOpen(open_action != 0);
    GHUI_DEMO_MARKER("Tables/Background color");
    if (GHUI::TreeNode("Background color"))
    {
        static GHUITableFlags flags = GHUITableFlags_RowBg;
        static int row_bg_type = 1;
        static int row_bg_target = 1;
        static int cell_bg_type = 1;

        PushStyleCompact();
        GHUI::CheckboxFlags("GHUITableFlags_Borders", &flags, GHUITableFlags_Borders);
        GHUI::CheckboxFlags("GHUITableFlags_RowBg", &flags, GHUITableFlags_RowBg);
        GHUI::SameLine(); HelpMarker("GHUITableFlags_RowBg automatically sets RowBg0 to alternative colors pulled from the Style.");
        GHUI::Combo("row bg type", (int*)&row_bg_type, "None\0Red\0Gradient\0");
        GHUI::Combo("row bg target", (int*)&row_bg_target, "RowBg0\0RowBg1\0"); GHUI::SameLine(); HelpMarker("Target RowBg0 to override the alternating odd/even colors,\nTarget RowBg1 to blend with them.");
        GHUI::Combo("cell bg type", (int*)&cell_bg_type, "None\0Blue\0"); GHUI::SameLine(); HelpMarker("We are colorizing cells to B1->C2 here.");
        GH_ASSERT(row_bg_type >= 0 && row_bg_type <= 2);
        GH_ASSERT(row_bg_target >= 0 && row_bg_target <= 1);
        GH_ASSERT(cell_bg_type >= 0 && cell_bg_type <= 1);
        PopStyleCompact();

        if (GHUI::BeginTable("table1", 5, flags))
        {
            for (int row = 0; row < 6; row++)
            {
                GHUI::TableNextRow();

                // Demonstrate setting a row background color with 'GHUI::TableSetBgColor(GHUITableBgTarget_RowBgX, ...)'
                // We use a transparent color so we can see the one behind in case our target is RowBg1 and RowBg0 was already targeted by the GHUITableFlags_RowBg flag.
                if (row_bg_type != 0)
                {
                    GHU32 row_bg_color = GHUI::GetColorU32(row_bg_type == 1 ? GHVec4(0.7f, 0.3f, 0.3f, 0.65f) : GHVec4(0.2f + row * 0.1f, 0.2f, 0.2f, 0.65f)); // Flat or Gradient?
                    GHUI::TableSetBgColor(GHUITableBgTarget_RowBg0 + row_bg_target, row_bg_color);
                }

                // Fill cells
                for (int column = 0; column < 5; column++)
                {
                    GHUI::TableSetColumnIndex(column);
                    GHUI::Text("%c%c", 'A' + row, '0' + column);

                    // Change background of Cells B1->C2
                    // Demonstrate setting a cell background color with 'GHUI::TableSetBgColor(GHUITableBgTarget_CellBg, ...)'
                    // (the CellBg color will be blended over the RowBg and ColumnBg colors)
                    // We can also pass a column number as a third parameter to TableSetBgColor() and do this outside the column loop.
                    if (row >= 1 && row <= 2 && column >= 1 && column <= 2 && cell_bg_type == 1)
                    {
                        GHU32 cell_bg_color = GHUI::GetColorU32(GHVec4(0.3f, 0.3f, 0.7f, 0.65f));
                        GHUI::TableSetBgColor(GHUITableBgTarget_CellBg, cell_bg_color);
                    }
                }
            }
            GHUI::EndTable();
        }
        GHUI::TreePop();
    }

    if (open_action != -1)
        GHUI::SetNextItemOpen(open_action != 0);
    GHUI_DEMO_MARKER("Tables/Tree view");
    if (GHUI::TreeNode("Tree view"))
    {
        static GHUITableFlags flags = GHUITableFlags_BordersV | GHUITableFlags_BordersOuterH | GHUITableFlags_Resizable | GHUITableFlags_RowBg | GHUITableFlags_NoBordersInBody;

        static GHUITreeNodeFlags tree_node_flags = GHUITreeNodeFlags_SpanAllColumns;
        GHUI::CheckboxFlags("GHUITreeNodeFlags_SpanFullWidth", &tree_node_flags, GHUITreeNodeFlags_SpanFullWidth);
        GHUI::CheckboxFlags("GHUITreeNodeFlags_SpanAllColumns", &tree_node_flags, GHUITreeNodeFlags_SpanAllColumns);

        HelpMarker("See \"Columns flags\" section to configure how indentation is applied to individual columns.");
        if (GHUI::BeginTable("3ways", 3, flags))
        {
            // The first column will use the default _WidthStretch when ScrollX is Off and _WidthFixed when ScrollX is On
            GHUI::TableSetupColumn("Name", GHUITableColumnFlags_NoHide);
            GHUI::TableSetupColumn("Size", GHUITableColumnFlags_WidthFixed, TEXT_BASE_WIDTH * 12.0f);
            GHUI::TableSetupColumn("Type", GHUITableColumnFlags_WidthFixed, TEXT_BASE_WIDTH * 18.0f);
            GHUI::TableHeadersRow();

            // Simple storage to output a dummy file-system.
            struct MyTreeNode
            {
                const char*     Name;
                const char*     Type;
                int             Size;
                int             ChildIdx;
                int             ChildCount;
                static void DisplayNode(const MyTreeNode* node, const MyTreeNode* all_nodes)
                {
                    GHUI::TableNextRow();
                    GHUI::TableNextColumn();
                    const bool is_folder = (node->ChildCount > 0);
                    if (is_folder)
                    {
                        bool open = GHUI::TreeNodeEx(node->Name, tree_node_flags);
                        GHUI::TableNextColumn();
                        GHUI::TextDisabled("--");
                        GHUI::TableNextColumn();
                        GHUI::TextUnformatted(node->Type);
                        if (open)
                        {
                            for (int child_n = 0; child_n < node->ChildCount; child_n++)
                                DisplayNode(&all_nodes[node->ChildIdx + child_n], all_nodes);
                            GHUI::TreePop();
                        }
                    }
                    else
                    {
                        GHUI::TreeNodeEx(node->Name, tree_node_flags | GHUITreeNodeFlags_Leaf | GHUITreeNodeFlags_Bullet | GHUITreeNodeFlags_NoTreePushOnOpen);
                        GHUI::TableNextColumn();
                        GHUI::Text("%d", node->Size);
                        GHUI::TableNextColumn();
                        GHUI::TextUnformatted(node->Type);
                    }
                }
            };
            static const MyTreeNode nodes[] =
            {
                { "Root",                         "Folder",       -1,       1, 3    }, // 0
                { "Music",                        "Folder",       -1,       4, 2    }, // 1
                { "Textures",                     "Folder",       -1,       6, 3    }, // 2
                { "desktop.ini",                  "System file",  1024,    -1,-1    }, // 3
                { "File1_a.wav",                  "Audio file",   123000,  -1,-1    }, // 4
                { "File1_b.wav",                  "Audio file",   456000,  -1,-1    }, // 5
                { "Image001.png",                 "Image file",   203128,  -1,-1    }, // 6
                { "Copy of Image001.png",         "Image file",   203256,  -1,-1    }, // 7
                { "Copy of Image001 (Final2).png","Image file",   203512,  -1,-1    }, // 8
            };

            MyTreeNode::DisplayNode(&nodes[0], nodes);

            GHUI::EndTable();
        }
        GHUI::TreePop();
    }

    if (open_action != -1)
        GHUI::SetNextItemOpen(open_action != 0);
    GHUI_DEMO_MARKER("Tables/Item width");
    if (GHUI::TreeNode("Item width"))
    {
        HelpMarker(
            "Showcase using PushItemWidth() and how it is preserved on a per-column basis.\n\n"
            "Note that on auto-resizing non-resizable fixed columns, querying the content width for e.g. right-alignment doesn't make sense.");
        if (GHUI::BeginTable("table_item_width", 3, GHUITableFlags_Borders))
        {
            GHUI::TableSetupColumn("small");
            GHUI::TableSetupColumn("half");
            GHUI::TableSetupColumn("right-align");
            GHUI::TableHeadersRow();

            for (int row = 0; row < 3; row++)
            {
                GHUI::TableNextRow();
                if (row == 0)
                {
                    // Setup ItemWidth once (instead of setting up every time, which is also possible but less efficient)
                    GHUI::TableSetColumnIndex(0);
                    GHUI::PushItemWidth(TEXT_BASE_WIDTH * 3.0f); // Small
                    GHUI::TableSetColumnIndex(1);
                    GHUI::PushItemWidth(-GHUI::GetContentRegionAvail().x * 0.5f);
                    GHUI::TableSetColumnIndex(2);
                    GHUI::PushItemWidth(-FLT_MIN); // Right-aligned
                }

                // Draw our contents
                static float dummy_f = 0.0f;
                GHUI::PushID(row);
                GHUI::TableSetColumnIndex(0);
                GHUI::SliderFloat("float0", &dummy_f, 0.0f, 1.0f);
                GHUI::TableSetColumnIndex(1);
                GHUI::SliderFloat("float1", &dummy_f, 0.0f, 1.0f);
                GHUI::TableSetColumnIndex(2);
                GHUI::SliderFloat("##float2", &dummy_f, 0.0f, 1.0f); // No visible label since right-aligned
                GHUI::PopID();
            }
            GHUI::EndTable();
        }
        GHUI::TreePop();
    }

    // Demonstrate using TableHeader() calls instead of TableHeadersRow()
    if (open_action != -1)
        GHUI::SetNextItemOpen(open_action != 0);
    GHUI_DEMO_MARKER("Tables/Custom headers");
    if (GHUI::TreeNode("Custom headers"))
    {
        const int COLUMNS_COUNT = 3;
        if (GHUI::BeginTable("table_custom_headers", COLUMNS_COUNT, GHUITableFlags_Borders | GHUITableFlags_Reorderable | GHUITableFlags_Hideable))
        {
            GHUI::TableSetupColumn("Apricot");
            GHUI::TableSetupColumn("Banana");
            GHUI::TableSetupColumn("Cherry");

            // Dummy entire-column selection storage
            // FIXME: It would be nice to actually demonstrate full-featured selection using those checkbox.
            static bool column_selected[3] = {};

            // Instead of calling TableHeadersRow() we'll submit custom headers ourselves
            GHUI::TableNextRow(GHUITableRowFlags_Headers);
            for (int column = 0; column < COLUMNS_COUNT; column++)
            {
                GHUI::TableSetColumnIndex(column);
                const char* column_name = GHUI::TableGetColumnName(column); // Retrieve name passed to TableSetupColumn()
                GHUI::PushID(column);
                GHUI::PushStyleVar(GHUIStyleVar_FramePadding, GHVec2(0, 0));
                GHUI::Checkbox("##checkall", &column_selected[column]);
                GHUI::PopStyleVar();
                GHUI::SameLine(0.0f, GHUI::GetStyle().ItemInnerSpacing.x);
                GHUI::TableHeader(column_name);
                GHUI::PopID();
            }

            for (int row = 0; row < 5; row++)
            {
                GHUI::TableNextRow();
                for (int column = 0; column < 3; column++)
                {
                    char buf[32];
                    sprintf(buf, "Cell %d,%d", column, row);
                    GHUI::TableSetColumnIndex(column);
                    GHUI::Selectable(buf, column_selected[column]);
                }
            }
            GHUI::EndTable();
        }
        GHUI::TreePop();
    }

    // Demonstrate using GHUITableColumnFlags_AngledHeader flag to create angled headers
    if (open_action != -1)
        GHUI::SetNextItemOpen(open_action != 0);
    GHUI_DEMO_MARKER("Tables/Angled headers");
    if (GHUI::TreeNode("Angled headers"))
    {
        const char* column_names[] = { "Track", "cabasa", "ride", "smash", "tom-hi", "tom-mid", "tom-low", "hihat-o", "hihat-c", "snare-s", "snare-c", "clap", "rim", "kick" };
        const int columns_count = GH_ARRAYSIZE(column_names);
        const int rows_count = 12;

        static GHUITableFlags table_flags = GHUITableFlags_SizingFixedFit | GHUITableFlags_ScrollX | GHUITableFlags_ScrollY | GHUITableFlags_BordersOuter | GHUITableFlags_BordersInnerH | GHUITableFlags_Hideable | GHUITableFlags_Resizable | GHUITableFlags_Reorderable | GHUITableFlags_HighlightHoveredColumn;
        static bool bools[columns_count * rows_count] = {}; // Dummy storage selection storage
        static int frozen_cols = 1;
        static int frozen_rows = 2;
        GHUI::CheckboxFlags("_ScrollX", &table_flags, GHUITableFlags_ScrollX);
        GHUI::CheckboxFlags("_ScrollY", &table_flags, GHUITableFlags_ScrollY);
        GHUI::CheckboxFlags("_NoBordersInBody", &table_flags, GHUITableFlags_NoBordersInBody);
        GHUI::CheckboxFlags("_HighlightHoveredColumn", &table_flags, GHUITableFlags_HighlightHoveredColumn);
        GHUI::SetNextItemWidth(GHUI::GetFontSize() * 8);
        GHUI::SliderInt("Frozen columns", &frozen_cols, 0, 2);
        GHUI::SetNextItemWidth(GHUI::GetFontSize() * 8);
        GHUI::SliderInt("Frozen rows", &frozen_rows, 0, 2);

        if (GHUI::BeginTable("table_angled_headers", columns_count, table_flags, GHVec2(0.0f, TEXT_BASE_HEIGHT * 12)))
        {
            GHUI::TableSetupColumn(column_names[0], GHUITableColumnFlags_NoHide | GHUITableColumnFlags_NoReorder);
            for (int n = 1; n < columns_count; n++)
                GHUI::TableSetupColumn(column_names[n], GHUITableColumnFlags_AngledHeader | GHUITableColumnFlags_WidthFixed);
            GHUI::TableSetupScrollFreeze(frozen_cols, frozen_rows);

            GHUI::TableAngledHeadersRow(); // Draw angled headers for all columns with the GHUITableColumnFlags_AngledHeader flag.
            GHUI::TableHeadersRow();       // Draw remaining headers and allow access to context-menu and other functions.
            for (int row = 0; row < rows_count; row++)
            {
                GHUI::PushID(row);
                GHUI::TableNextRow();
                GHUI::TableSetColumnIndex(0);
                GHUI::AlignTextToFramePadding();
                GHUI::Text("Track %d", row);
                for (int column = 1; column < columns_count; column++)
                    if (GHUI::TableSetColumnIndex(column))
                    {
                        GHUI::PushID(column);
                        GHUI::Checkbox("", &bools[row * columns_count + column]);
                        GHUI::PopID();
                    }
                GHUI::PopID();
            }
            GHUI::EndTable();
        }
        GHUI::TreePop();
    }

    // Demonstrate creating custom context menus inside columns, while playing it nice with context menus provided by TableHeadersRow()/TableHeader()
    if (open_action != -1)
        GHUI::SetNextItemOpen(open_action != 0);
    GHUI_DEMO_MARKER("Tables/Context menus");
    if (GHUI::TreeNode("Context menus"))
    {
        HelpMarker("By default, right-clicking over a TableHeadersRow()/TableHeader() line will open the default context-menu.\nUsing GHUITableFlags_ContextMenuInBody we also allow right-clicking over columns body.");
        static GHUITableFlags flags1 = GHUITableFlags_Resizable | GHUITableFlags_Reorderable | GHUITableFlags_Hideable | GHUITableFlags_Borders | GHUITableFlags_ContextMenuInBody;

        PushStyleCompact();
        GHUI::CheckboxFlags("GHUITableFlags_ContextMenuInBody", &flags1, GHUITableFlags_ContextMenuInBody);
        PopStyleCompact();

        // Context Menus: first example
        // [1.1] Right-click on the TableHeadersRow() line to open the default table context menu.
        // [1.2] Right-click in columns also open the default table context menu (if GHUITableFlags_ContextMenuInBody is set)
        const int COLUMNS_COUNT = 3;
        if (GHUI::BeginTable("table_context_menu", COLUMNS_COUNT, flags1))
        {
            GHUI::TableSetupColumn("One");
            GHUI::TableSetupColumn("Two");
            GHUI::TableSetupColumn("Three");

            // [1.1]] Right-click on the TableHeadersRow() line to open the default table context menu.
            GHUI::TableHeadersRow();

            // Submit dummy contents
            for (int row = 0; row < 4; row++)
            {
                GHUI::TableNextRow();
                for (int column = 0; column < COLUMNS_COUNT; column++)
                {
                    GHUI::TableSetColumnIndex(column);
                    GHUI::Text("Cell %d,%d", column, row);
                }
            }
            GHUI::EndTable();
        }

        // Context Menus: second example
        // [2.1] Right-click on the TableHeadersRow() line to open the default table context menu.
        // [2.2] Right-click on the ".." to open a custom popup
        // [2.3] Right-click in columns to open another custom popup
        HelpMarker("Demonstrate mixing table context menu (over header), item context button (over button) and custom per-colum context menu (over column body).");
        GHUITableFlags flags2 = GHUITableFlags_Resizable | GHUITableFlags_SizingFixedFit | GHUITableFlags_Reorderable | GHUITableFlags_Hideable | GHUITableFlags_Borders;
        if (GHUI::BeginTable("table_context_menu_2", COLUMNS_COUNT, flags2))
        {
            GHUI::TableSetupColumn("One");
            GHUI::TableSetupColumn("Two");
            GHUI::TableSetupColumn("Three");

            // [2.1] Right-click on the TableHeadersRow() line to open the default table context menu.
            GHUI::TableHeadersRow();
            for (int row = 0; row < 4; row++)
            {
                GHUI::TableNextRow();
                for (int column = 0; column < COLUMNS_COUNT; column++)
                {
                    // Submit dummy contents
                    GHUI::TableSetColumnIndex(column);
                    GHUI::Text("Cell %d,%d", column, row);
                    GHUI::SameLine();

                    // [2.2] Right-click on the ".." to open a custom popup
                    GHUI::PushID(row * COLUMNS_COUNT + column);
                    GHUI::SmallButton("..");
                    if (GHUI::BeginPopupContextItem())
                    {
                        GHUI::Text("This is the popup for Button(\"..\") in Cell %d,%d", column, row);
                        if (GHUI::Button("Close"))
                            GHUI::CloseCurrentPopup();
                        GHUI::EndPopup();
                    }
                    GHUI::PopID();
                }
            }

            // [2.3] Right-click anywhere in columns to open another custom popup
            // (instead of testing for !IsAnyItemHovered() we could also call OpenPopup() with GHUIPopupFlags_NoOpenOverExistingPopup
            // to manage popup priority as the popups triggers, here "are we hovering a column" are overlapping)
            int hovered_column = -1;
            for (int column = 0; column < COLUMNS_COUNT + 1; column++)
            {
                GHUI::PushID(column);
                if (GHUI::TableGetColumnFlags(column) & GHUITableColumnFlags_IsHovered)
                    hovered_column = column;
                if (hovered_column == column && !GHUI::IsAnyItemHovered() && GHUI::IsMouseReleased(1))
                    GHUI::OpenPopup("MyPopup");
                if (GHUI::BeginPopup("MyPopup"))
                {
                    if (column == COLUMNS_COUNT)
                        GHUI::Text("This is a custom popup for unused space after the last column.");
                    else
                        GHUI::Text("This is a custom popup for Column %d", column);
                    if (GHUI::Button("Close"))
                        GHUI::CloseCurrentPopup();
                    GHUI::EndPopup();
                }
                GHUI::PopID();
            }

            GHUI::EndTable();
            GHUI::Text("Hovered column: %d", hovered_column);
        }
        GHUI::TreePop();
    }

    // Demonstrate creating multiple tables with the same ID
    if (open_action != -1)
        GHUI::SetNextItemOpen(open_action != 0);
    GHUI_DEMO_MARKER("Tables/Synced instances");
    if (GHUI::TreeNode("Synced instances"))
    {
        HelpMarker("Multiple tables with the same identifier will share their settings, width, visibility, order etc.");

        static GHUITableFlags flags = GHUITableFlags_Resizable | GHUITableFlags_Reorderable | GHUITableFlags_Hideable | GHUITableFlags_Borders | GHUITableFlags_SizingFixedFit | GHUITableFlags_NoSavedSettings;
        GHUI::CheckboxFlags("GHUITableFlags_ScrollY", &flags, GHUITableFlags_ScrollY);
        GHUI::CheckboxFlags("GHUITableFlags_SizingFixedFit", &flags, GHUITableFlags_SizingFixedFit);
        GHUI::CheckboxFlags("GHUITableFlags_HighlightHoveredColumn", &flags, GHUITableFlags_HighlightHoveredColumn);
        for (int n = 0; n < 3; n++)
        {
            char buf[32];
            sprintf(buf, "Synced Table %d", n);
            bool open = GHUI::CollapsingHeader(buf, GHUITreeNodeFlags_DefaultOpen);
            if (open && GHUI::BeginTable("Table", 3, flags, GHVec2(0.0f, GHUI::GetTextLineHeightWithSpacing() * 5)))
            {
                GHUI::TableSetupColumn("One");
                GHUI::TableSetupColumn("Two");
                GHUI::TableSetupColumn("Three");
                GHUI::TableHeadersRow();
                const int cell_count = (n == 1) ? 27 : 9; // Make second table have a scrollbar to verify that additional decoration is not affecting column positions.
                for (int cell = 0; cell < cell_count; cell++)
                {
                    GHUI::TableNextColumn();
                    GHUI::Text("this cell %d", cell);
                }
                GHUI::EndTable();
            }
        }
        GHUI::TreePop();
    }

    // Demonstrate using Sorting facilities
    // This is a simplified version of the "Advanced" example, where we mostly focus on the code necessary to handle sorting.
    // Note that the "Advanced" example also showcase manually triggering a sort (e.g. if item quantities have been modified)
    static const char* template_items_names[] =
    {
        "Banana", "Apple", "Cherry", "Watermelon", "Grapefruit", "Strawberry", "Mango",
        "Kiwi", "Orange", "Pineapple", "Blueberry", "Plum", "Coconut", "Pear", "Apricot"
    };
    if (open_action != -1)
        GHUI::SetNextItemOpen(open_action != 0);
    GHUI_DEMO_MARKER("Tables/Sorting");
    if (GHUI::TreeNode("Sorting"))
    {
        // Create item list
        static GHVector<MyItem> items;
        if (items.Size == 0)
        {
            items.resize(50, MyItem());
            for (int n = 0; n < items.Size; n++)
            {
                const int template_n = n % GH_ARRAYSIZE(template_items_names);
                MyItem& item = items[n];
                item.ID = n;
                item.Name = template_items_names[template_n];
                item.Quantity = (n * n - n) % 20; // Assign default quantities
            }
        }

        // Options
        static GHUITableFlags flags =
            GHUITableFlags_Resizable | GHUITableFlags_Reorderable | GHUITableFlags_Hideable | GHUITableFlags_Sortable | GHUITableFlags_SortMulti
            | GHUITableFlags_RowBg | GHUITableFlags_BordersOuter | GHUITableFlags_BordersV | GHUITableFlags_NoBordersInBody
            | GHUITableFlags_ScrollY;
        PushStyleCompact();
        GHUI::CheckboxFlags("GHUITableFlags_SortMulti", &flags, GHUITableFlags_SortMulti);
        GHUI::SameLine(); HelpMarker("When sorting is enabled: hold shift when clicking headers to sort on multiple column. TableGetSortSpecs() may return specs where (SpecsCount > 1).");
        GHUI::CheckboxFlags("GHUITableFlags_SortTristate", &flags, GHUITableFlags_SortTristate);
        GHUI::SameLine(); HelpMarker("When sorting is enabled: allow no sorting, disable default sorting. TableGetSortSpecs() may return specs where (SpecsCount == 0).");
        PopStyleCompact();

        if (GHUI::BeginTable("table_sorting", 4, flags, GHVec2(0.0f, TEXT_BASE_HEIGHT * 15), 0.0f))
        {
            // Declare columns
            // We use the "user_id" parameter of TableSetupColumn() to specify a user id that will be stored in the sort specifications.
            // This is so our sort function can identify a column given our own identifier. We could also identify them based on their index!
            // Demonstrate using a mixture of flags among available sort-related flags:
            // - GHUITableColumnFlags_DefaultSort
            // - GHUITableColumnFlags_NoSort / GHUITableColumnFlags_NoSortAscending / GHUITableColumnFlags_NoSortDescending
            // - GHUITableColumnFlags_PreferSortAscending / GHUITableColumnFlags_PreferSortDescending
            GHUI::TableSetupColumn("ID",       GHUITableColumnFlags_DefaultSort          | GHUITableColumnFlags_WidthFixed,   0.0f, MyItemColumnID_ID);
            GHUI::TableSetupColumn("Name",                                                  GHUITableColumnFlags_WidthFixed,   0.0f, MyItemColumnID_Name);
            GHUI::TableSetupColumn("Action",   GHUITableColumnFlags_NoSort               | GHUITableColumnFlags_WidthFixed,   0.0f, MyItemColumnID_Action);
            GHUI::TableSetupColumn("Quantity", GHUITableColumnFlags_PreferSortDescending | GHUITableColumnFlags_WidthStretch, 0.0f, MyItemColumnID_Quantity);
            GHUI::TableSetupScrollFreeze(0, 1); // Make row always visible
            GHUI::TableHeadersRow();

            // Sort our data if sort specs have been changed!
            if (GHUITableSortSpecs* sort_specs = GHUI::TableGetSortSpecs())
                if (sort_specs->SpecsDirty)
                {
                    MyItem::SortWithSortSpecs(sort_specs, items.Data, items.Size);
                    sort_specs->SpecsDirty = false;
                }

            // Demonstrate using clipper for large vertical lists
            GHUIListClipper clipper;
            clipper.Begin(items.Size);
            while (clipper.Step())
                for (int row_n = clipper.DisplayStart; row_n < clipper.DisplayEnd; row_n++)
                {
                    // Display a data item
                    MyItem* item = &items[row_n];
                    GHUI::PushID(item->ID);
                    GHUI::TableNextRow();
                    GHUI::TableNextColumn();
                    GHUI::Text("%04d", item->ID);
                    GHUI::TableNextColumn();
                    GHUI::TextUnformatted(item->Name);
                    GHUI::TableNextColumn();
                    GHUI::SmallButton("None");
                    GHUI::TableNextColumn();
                    GHUI::Text("%d", item->Quantity);
                    GHUI::PopID();
                }
            GHUI::EndTable();
        }
        GHUI::TreePop();
    }

    // In this example we'll expose most table flags and settings.
    // For specific flags and settings refer to the corresponding section for more detailed explanation.
    // This section is mostly useful to experiment with combining certain flags or settings with each others.
    //GHUI::SetNextItemOpen(true, GHUICond_Once); // [DEBUG]
    if (open_action != -1)
        GHUI::SetNextItemOpen(open_action != 0);
    GHUI_DEMO_MARKER("Tables/Advanced");
    if (GHUI::TreeNode("Advanced"))
    {
        static GHUITableFlags flags =
            GHUITableFlags_Resizable | GHUITableFlags_Reorderable | GHUITableFlags_Hideable
            | GHUITableFlags_Sortable | GHUITableFlags_SortMulti
            | GHUITableFlags_RowBg | GHUITableFlags_Borders | GHUITableFlags_NoBordersInBody
            | GHUITableFlags_ScrollX | GHUITableFlags_ScrollY
            | GHUITableFlags_SizingFixedFit;
        static GHUITableColumnFlags columns_base_flags = GHUITableColumnFlags_None;

        enum ContentsType { CT_Text, CT_Button, CT_SmallButton, CT_FillButton, CT_Selectable, CT_SelectableSpanRow };
        static int contents_type = CT_SelectableSpanRow;
        const char* contents_type_names[] = { "Text", "Button", "SmallButton", "FillButton", "Selectable", "Selectable (span row)" };
        static int freeze_cols = 1;
        static int freeze_rows = 1;
        static int items_count = GH_ARRAYSIZE(template_items_names) * 2;
        static GHVec2 outer_size_value = GHVec2(0.0f, TEXT_BASE_HEIGHT * 12);
        static float row_min_height = 0.0f; // Auto
        static float inner_width_with_scroll = 0.0f; // Auto-extend
        static bool outer_size_enabled = true;
        static bool show_headers = true;
        static bool show_wrapped_text = false;
        //static GHUITextFilter filter;
        //GHUI::SetNextItemOpen(true, GHUICond_Once); // FIXME-TABLE: Enabling this results in initial clipped first pass on table which tend to affect column sizing
        if (GHUI::TreeNode("Options"))
        {
            // Make the UI compact because there are so many fields
            PushStyleCompact();
            GHUI::PushItemWidth(TEXT_BASE_WIDTH * 28.0f);

            if (GHUI::TreeNodeEx("Features:", GHUITreeNodeFlags_DefaultOpen))
            {
                GHUI::CheckboxFlags("GHUITableFlags_Resizable", &flags, GHUITableFlags_Resizable);
                GHUI::CheckboxFlags("GHUITableFlags_Reorderable", &flags, GHUITableFlags_Reorderable);
                GHUI::CheckboxFlags("GHUITableFlags_Hideable", &flags, GHUITableFlags_Hideable);
                GHUI::CheckboxFlags("GHUITableFlags_Sortable", &flags, GHUITableFlags_Sortable);
                GHUI::CheckboxFlags("GHUITableFlags_NoSavedSettings", &flags, GHUITableFlags_NoSavedSettings);
                GHUI::CheckboxFlags("GHUITableFlags_ContextMenuInBody", &flags, GHUITableFlags_ContextMenuInBody);
                GHUI::TreePop();
            }

            if (GHUI::TreeNodeEx("Decorations:", GHUITreeNodeFlags_DefaultOpen))
            {
                GHUI::CheckboxFlags("GHUITableFlags_RowBg", &flags, GHUITableFlags_RowBg);
                GHUI::CheckboxFlags("GHUITableFlags_BordersV", &flags, GHUITableFlags_BordersV);
                GHUI::CheckboxFlags("GHUITableFlags_BordersOuterV", &flags, GHUITableFlags_BordersOuterV);
                GHUI::CheckboxFlags("GHUITableFlags_BordersInnerV", &flags, GHUITableFlags_BordersInnerV);
                GHUI::CheckboxFlags("GHUITableFlags_BordersH", &flags, GHUITableFlags_BordersH);
                GHUI::CheckboxFlags("GHUITableFlags_BordersOuterH", &flags, GHUITableFlags_BordersOuterH);
                GHUI::CheckboxFlags("GHUITableFlags_BordersInnerH", &flags, GHUITableFlags_BordersInnerH);
                GHUI::CheckboxFlags("GHUITableFlags_NoBordersInBody", &flags, GHUITableFlags_NoBordersInBody); GHUI::SameLine(); HelpMarker("Disable vertical borders in columns Body (borders will always appear in Headers");
                GHUI::CheckboxFlags("GHUITableFlags_NoBordersInBodyUntilResize", &flags, GHUITableFlags_NoBordersInBodyUntilResize); GHUI::SameLine(); HelpMarker("Disable vertical borders in columns Body until hovered for resize (borders will always appear in Headers)");
                GHUI::TreePop();
            }

            if (GHUI::TreeNodeEx("Sizing:", GHUITreeNodeFlags_DefaultOpen))
            {
                EditTableSizingFlags(&flags);
                GHUI::SameLine(); HelpMarker("In the Advanced demo we override the policy of each column so those table-wide settings have less effect that typical.");
                GHUI::CheckboxFlags("GHUITableFlags_NoHostExtendX", &flags, GHUITableFlags_NoHostExtendX);
                GHUI::SameLine(); HelpMarker("Make outer width auto-fit to columns, overriding outer_size.x value.\n\nOnly available when ScrollX/ScrollY are disabled and Stretch columns are not used.");
                GHUI::CheckboxFlags("GHUITableFlags_NoHostExtendY", &flags, GHUITableFlags_NoHostExtendY);
                GHUI::SameLine(); HelpMarker("Make outer height stop exactly at outer_size.y (prevent auto-extending table past the limit).\n\nOnly available when ScrollX/ScrollY are disabled. Data below the limit will be clipped and not visible.");
                GHUI::CheckboxFlags("GHUITableFlags_NoKeepColumnsVisible", &flags, GHUITableFlags_NoKeepColumnsVisible);
                GHUI::SameLine(); HelpMarker("Only available if ScrollX is disabled.");
                GHUI::CheckboxFlags("GHUITableFlags_PreciseWidths", &flags, GHUITableFlags_PreciseWidths);
                GHUI::SameLine(); HelpMarker("Disable distributing remainder width to stretched columns (width allocation on a 100-wide table with 3 columns: Without this flag: 33,33,34. With this flag: 33,33,33). With larger number of columns, resizing will appear to be less smooth.");
                GHUI::CheckboxFlags("GHUITableFlags_NoClip", &flags, GHUITableFlags_NoClip);
                GHUI::SameLine(); HelpMarker("Disable clipping rectangle for every individual columns (reduce draw command count, items will be able to overflow into other columns). Generally incompatible with ScrollFreeze options.");
                GHUI::TreePop();
            }

            if (GHUI::TreeNodeEx("Padding:", GHUITreeNodeFlags_DefaultOpen))
            {
                GHUI::CheckboxFlags("GHUITableFlags_PadOuterX", &flags, GHUITableFlags_PadOuterX);
                GHUI::CheckboxFlags("GHUITableFlags_NoPadOuterX", &flags, GHUITableFlags_NoPadOuterX);
                GHUI::CheckboxFlags("GHUITableFlags_NoPadInnerX", &flags, GHUITableFlags_NoPadInnerX);
                GHUI::TreePop();
            }

            if (GHUI::TreeNodeEx("Scrolling:", GHUITreeNodeFlags_DefaultOpen))
            {
                GHUI::CheckboxFlags("GHUITableFlags_ScrollX", &flags, GHUITableFlags_ScrollX);
                GHUI::SameLine();
                GHUI::SetNextItemWidth(GHUI::GetFrameHeight());
                GHUI::DragInt("freeze_cols", &freeze_cols, 0.2f, 0, 9, NULL, GHUISliderFlags_NoInput);
                GHUI::CheckboxFlags("GHUITableFlags_ScrollY", &flags, GHUITableFlags_ScrollY);
                GHUI::SameLine();
                GHUI::SetNextItemWidth(GHUI::GetFrameHeight());
                GHUI::DragInt("freeze_rows", &freeze_rows, 0.2f, 0, 9, NULL, GHUISliderFlags_NoInput);
                GHUI::TreePop();
            }

            if (GHUI::TreeNodeEx("Sorting:", GHUITreeNodeFlags_DefaultOpen))
            {
                GHUI::CheckboxFlags("GHUITableFlags_SortMulti", &flags, GHUITableFlags_SortMulti);
                GHUI::SameLine(); HelpMarker("When sorting is enabled: hold shift when clicking headers to sort on multiple column. TableGetSortSpecs() may return specs where (SpecsCount > 1).");
                GHUI::CheckboxFlags("GHUITableFlags_SortTristate", &flags, GHUITableFlags_SortTristate);
                GHUI::SameLine(); HelpMarker("When sorting is enabled: allow no sorting, disable default sorting. TableGetSortSpecs() may return specs where (SpecsCount == 0).");
                GHUI::TreePop();
            }

            if (GHUI::TreeNodeEx("Headers:", GHUITreeNodeFlags_DefaultOpen))
            {
                GHUI::Checkbox("show_headers", &show_headers);
                GHUI::CheckboxFlags("GHUITableFlags_HighlightHoveredColumn", &flags, GHUITableFlags_HighlightHoveredColumn);
                GHUI::CheckboxFlags("GHUITableColumnFlags_AngledHeader", &columns_base_flags, GHUITableColumnFlags_AngledHeader);
                GHUI::SameLine(); HelpMarker("Enable AngledHeader on all columns. Best enabled on selected narrow columns (see \"Angled headers\" section of the demo).");
                GHUI::TreePop();
            }

            if (GHUI::TreeNodeEx("Other:", GHUITreeNodeFlags_DefaultOpen))
            {
                GHUI::Checkbox("show_wrapped_text", &show_wrapped_text);

                GHUI::DragFloat2("##OuterSize", &outer_size_value.x);
                GHUI::SameLine(0.0f, GHUI::GetStyle().ItemInnerSpacing.x);
                GHUI::Checkbox("outer_size", &outer_size_enabled);
                GHUI::SameLine();
                HelpMarker("If scrolling is disabled (ScrollX and ScrollY not set):\n"
                    "- The table is output directly in the parent form.\n"
                    "- OuterSize.x < 0.0f will right-align the table.\n"
                    "- OuterSize.x = 0.0f will narrow fit the table unless there are any Stretch columns.\n"
                    "- OuterSize.y then becomes the minimum size for the table, which will extend vertically if there are more rows (unless NoHostExtendY is set).");

                // From a user point of view we will tend to use 'inner_width' differently depending on whether our table is embedding scrolling.
                // To facilitate toying with this demo we will actually pass 0.0f to the BeginTable() when ScrollX is disabled.
                GHUI::DragFloat("inner_width (when ScrollX active)", &inner_width_with_scroll, 1.0f, 0.0f, FLT_MAX);

                GHUI::DragFloat("row_min_height", &row_min_height, 1.0f, 0.0f, FLT_MAX);
                GHUI::SameLine(); HelpMarker("Specify height of the Selectable item.");

                GHUI::DragInt("items_count", &items_count, 0.1f, 0, 9999);
                GHUI::Combo("items_type (first column)", &contents_type, contents_type_names, GH_ARRAYSIZE(contents_type_names));
                //filter.Draw("filter");
                GHUI::TreePop();
            }

            GHUI::PopItemWidth();
            PopStyleCompact();
            GHUI::Spacing();
            GHUI::TreePop();
        }

        // Update item list if we changed the number of items
        static GHVector<MyItem> items;
        static GHVector<int> selection;
        static bool items_need_sort = false;
        if (items.Size != items_count)
        {
            items.resize(items_count, MyItem());
            for (int n = 0; n < items_count; n++)
            {
                const int template_n = n % GH_ARRAYSIZE(template_items_names);
                MyItem& item = items[n];
                item.ID = n;
                item.Name = template_items_names[template_n];
                item.Quantity = (template_n == 3) ? 10 : (template_n == 4) ? 20 : 0; // Assign default quantities
            }
        }

        const GHDrawList* parent_draw_list = GHUI::GetFormDrawList();
        const int parent_draw_list_draw_cmd_count = parent_draw_list->CmdBuffer.Size;
        GHVec2 table_scroll_cur, table_scroll_max; // For debug display
        const GHDrawList* table_draw_list = NULL;  // "

        // Submit table
        const float inner_width_to_use = (flags & GHUITableFlags_ScrollX) ? inner_width_with_scroll : 0.0f;
        if (GHUI::BeginTable("table_advanced", 6, flags, outer_size_enabled ? outer_size_value : GHVec2(0, 0), inner_width_to_use))
        {
            // Declare columns
            // We use the "user_id" parameter of TableSetupColumn() to specify a user id that will be stored in the sort specifications.
            // This is so our sort function can identify a column given our own identifier. We could also identify them based on their index!
            GHUI::TableSetupColumn("ID",           columns_base_flags | GHUITableColumnFlags_DefaultSort | GHUITableColumnFlags_WidthFixed | GHUITableColumnFlags_NoHide, 0.0f, MyItemColumnID_ID);
            GHUI::TableSetupColumn("Name",         columns_base_flags | GHUITableColumnFlags_WidthFixed, 0.0f, MyItemColumnID_Name);
            GHUI::TableSetupColumn("Action",       columns_base_flags | GHUITableColumnFlags_NoSort | GHUITableColumnFlags_WidthFixed, 0.0f, MyItemColumnID_Action);
            GHUI::TableSetupColumn("Quantity",     columns_base_flags | GHUITableColumnFlags_PreferSortDescending, 0.0f, MyItemColumnID_Quantity);
            GHUI::TableSetupColumn("Description",  columns_base_flags | ((flags & GHUITableFlags_NoHostExtendX) ? 0 : GHUITableColumnFlags_WidthStretch), 0.0f, MyItemColumnID_Description);
            GHUI::TableSetupColumn("Hidden",       columns_base_flags |  GHUITableColumnFlags_DefaultHide | GHUITableColumnFlags_NoSort);
            GHUI::TableSetupScrollFreeze(freeze_cols, freeze_rows);

            // Sort our data if sort specs have been changed!
            GHUITableSortSpecs* sort_specs = GHUI::TableGetSortSpecs();
            if (sort_specs && sort_specs->SpecsDirty)
                items_need_sort = true;
            if (sort_specs && items_need_sort && items.Size > 1)
            {
                MyItem::SortWithSortSpecs(sort_specs, items.Data, items.Size);
                sort_specs->SpecsDirty = false;
            }
            items_need_sort = false;

            // Take note of whether we are currently sorting based on the Quantity field,
            // we will use this to trigger sorting when we know the data of this column has been modified.
            const bool sorts_specs_using_quantity = (GHUI::TableGetColumnFlags(3) & GHUITableColumnFlags_IsSorted) != 0;

            // Show headers
            if (show_headers && (columns_base_flags & GHUITableColumnFlags_AngledHeader) != 0)
                GHUI::TableAngledHeadersRow();
            if (show_headers)
                GHUI::TableHeadersRow();

            // Show data
            // FIXME-TABLE FIXME-NAV: How we can get decent up/down even though we have the buttons here?
            GHUI::PushButtonRepeat(true);
#if 1
            // Demonstrate using clipper for large vertical lists
            GHUIListClipper clipper;
            clipper.Begin(items.Size);
            while (clipper.Step())
            {
                for (int row_n = clipper.DisplayStart; row_n < clipper.DisplayEnd; row_n++)
#else
            // Without clipper
            {
                for (int row_n = 0; row_n < items.Size; row_n++)
#endif
                {
                    MyItem* item = &items[row_n];
                    //if (!filter.PassFilter(item->Name))
                    //    continue;

                    const bool item_is_selected = selection.contains(item->ID);
                    GHUI::PushID(item->ID);
                    GHUI::TableNextRow(GHUITableRowFlags_None, row_min_height);

                    // For the demo purpose we can select among different type of items submitted in the first column
                    GHUI::TableSetColumnIndex(0);
                    char label[32];
                    sprintf(label, "%04d", item->ID);
                    if (contents_type == CT_Text)
                        GHUI::TextUnformatted(label);
                    else if (contents_type == CT_Button)
                        GHUI::Button(label);
                    else if (contents_type == CT_SmallButton)
                        GHUI::SmallButton(label);
                    else if (contents_type == CT_FillButton)
                        GHUI::Button(label, GHVec2(-FLT_MIN, 0.0f));
                    else if (contents_type == CT_Selectable || contents_type == CT_SelectableSpanRow)
                    {
                        GHUISelectableFlags selectable_flags = (contents_type == CT_SelectableSpanRow) ? GHUISelectableFlags_SpanAllColumns | GHUISelectableFlags_AllowOverlap : GHUISelectableFlags_None;
                        if (GHUI::Selectable(label, item_is_selected, selectable_flags, GHVec2(0, row_min_height)))
                        {
                            if (GHUI::GetIO().KeyCtrl)
                            {
                                if (item_is_selected)
                                    selection.find_erase_unsorted(item->ID);
                                else
                                    selection.push_back(item->ID);
                            }
                            else
                            {
                                selection.clear();
                                selection.push_back(item->ID);
                            }
                        }
                    }

                    if (GHUI::TableSetColumnIndex(1))
                        GHUI::TextUnformatted(item->Name);

                    // Here we demonstrate marking our data set as needing to be sorted again if we modified a quantity,
                    // and we are currently sorting on the column showing the Quantity.
                    // To avoid triggering a sort while holding the button, we only trigger it when the button has been released.
                    // You will probably need a more advanced system in your code if you want to automatically sort when a specific entry changes.
                    if (GHUI::TableSetColumnIndex(2))
                    {
                        if (GHUI::SmallButton("Chop")) { item->Quantity += 1; }
                        if (sorts_specs_using_quantity && GHUI::IsItemDeactivated()) { items_need_sort = true; }
                        GHUI::SameLine();
                        if (GHUI::SmallButton("Eat")) { item->Quantity -= 1; }
                        if (sorts_specs_using_quantity && GHUI::IsItemDeactivated()) { items_need_sort = true; }
                    }

                    if (GHUI::TableSetColumnIndex(3))
                        GHUI::Text("%d", item->Quantity);

                    GHUI::TableSetColumnIndex(4);
                    if (show_wrapped_text)
                        GHUI::TextWrapped("Lorem ipsum dolor sit amet");
                    else
                        GHUI::Text("Lorem ipsum dolor sit amet");

                    if (GHUI::TableSetColumnIndex(5))
                        GHUI::Text("1234");

                    GHUI::PopID();
                }
            }
            GHUI::PopButtonRepeat();

            // Store some info to display debug details below
            table_scroll_cur = GHVec2(GHUI::GetScrollX(), GHUI::GetScrollY());
            table_scroll_max = GHVec2(GHUI::GetScrollMaxX(), GHUI::GetScrollMaxY());
            table_draw_list = GHUI::GetFormDrawList();
            GHUI::EndTable();
        }
        static bool show_debug_details = false;
        GHUI::Checkbox("Debug details", &show_debug_details);
        if (show_debug_details && table_draw_list)
        {
            GHUI::SameLine(0.0f, 0.0f);
            const int table_draw_list_draw_cmd_count = table_draw_list->CmdBuffer.Size;
            if (table_draw_list == parent_draw_list)
                GHUI::Text(": DrawCmd: +%d (in same form)",
                    table_draw_list_draw_cmd_count - parent_draw_list_draw_cmd_count);
            else
                GHUI::Text(": DrawCmd: +%d (in child form), Scroll: (%.f/%.f) (%.f/%.f)",
                    table_draw_list_draw_cmd_count - 1, table_scroll_cur.x, table_scroll_max.x, table_scroll_cur.y, table_scroll_max.y);
        }
        GHUI::TreePop();
    }

    GHUI::PopID();

    ShowDemoFormColumns();

    if (disable_indent)
        GHUI::PopStyleVar();
}

// Demonstrate old/legacy Columns API!
// [2020: Columns are under-featured and not maintained. Prefer using the more flexible and powerful BeginTable() API!]
static void ShowDemoFormColumns()
{
    GHUI_DEMO_MARKER("Columns (legacy API)");
    bool open = GHUI::TreeNode("Legacy Columns API");
    GHUI::SameLine();
    HelpMarker("Columns() is an old API! Prefer using the more flexible and powerful BeginTable() API!");
    if (!open)
        return;

    // Basic columns
    GHUI_DEMO_MARKER("Columns (legacy API)/Basic");
    if (GHUI::TreeNode("Basic"))
    {
        GHUI::Text("Without border:");
        GHUI::Columns(3, "mycolumns3", false);  // 3-ways, no border
        GHUI::Separator();
        for (int n = 0; n < 14; n++)
        {
            char label[32];
            sprintf(label, "Item %d", n);
            if (GHUI::Selectable(label)) {}
            //if (GHUI::Button(label, GHVec2(-FLT_MIN,0.0f))) {}
            GHUI::NextColumn();
        }
        GHUI::Columns(1);
        GHUI::Separator();

        GHUI::Text("With border:");
        GHUI::Columns(4, "mycolumns"); // 4-ways, with border
        GHUI::Separator();
        GHUI::Text("ID"); GHUI::NextColumn();
        GHUI::Text("Name"); GHUI::NextColumn();
        GHUI::Text("Path"); GHUI::NextColumn();
        GHUI::Text("Hovered"); GHUI::NextColumn();
        GHUI::Separator();
        const char* names[3] = { "One", "Two", "Three" };
        const char* paths[3] = { "/path/one", "/path/two", "/path/three" };
        static int selected = -1;
        for (int i = 0; i < 3; i++)
        {
            char label[32];
            sprintf(label, "%04d", i);
            if (GHUI::Selectable(label, selected == i, GHUISelectableFlags_SpanAllColumns))
                selected = i;
            bool hovered = GHUI::IsItemHovered();
            GHUI::NextColumn();
            GHUI::Text(names[i]); GHUI::NextColumn();
            GHUI::Text(paths[i]); GHUI::NextColumn();
            GHUI::Text("%d", hovered); GHUI::NextColumn();
        }
        GHUI::Columns(1);
        GHUI::Separator();
        GHUI::TreePop();
    }

    GHUI_DEMO_MARKER("Columns (legacy API)/Borders");
    if (GHUI::TreeNode("Borders"))
    {
        // NB: Future columns API should allow automatic horizontal borders.
        static bool h_borders = true;
        static bool v_borders = true;
        static int columns_count = 4;
        const int lines_count = 3;
        GHUI::SetNextItemWidth(GHUI::GetFontSize() * 8);
        GHUI::DragInt("##columns_count", &columns_count, 0.1f, 2, 10, "%d columns");
        if (columns_count < 2)
            columns_count = 2;
        GHUI::SameLine();
        GHUI::Checkbox("horizontal", &h_borders);
        GHUI::SameLine();
        GHUI::Checkbox("vertical", &v_borders);
        GHUI::Columns(columns_count, NULL, v_borders);
        for (int i = 0; i < columns_count * lines_count; i++)
        {
            if (h_borders && GHUI::GetColumnIndex() == 0)
                GHUI::Separator();
            GHUI::Text("%c%c%c", 'a' + i, 'a' + i, 'a' + i);
            GHUI::Text("Width %.2f", GHUI::GetColumnWidth());
            GHUI::Text("Avail %.2f", GHUI::GetContentRegionAvail().x);
            GHUI::Text("Offset %.2f", GHUI::GetColumnOffset());
            GHUI::Text("Long text that is likely to clip");
            GHUI::Button("Button", GHVec2(-FLT_MIN, 0.0f));
            GHUI::NextColumn();
        }
        GHUI::Columns(1);
        if (h_borders)
            GHUI::Separator();
        GHUI::TreePop();
    }

    // Create multiple items in a same cell before switching to next column
    GHUI_DEMO_MARKER("Columns (legacy API)/Mixed items");
    if (GHUI::TreeNode("Mixed items"))
    {
        GHUI::Columns(3, "mixed");
        GHUI::Separator();

        GHUI::Text("Hello");
        GHUI::Button("Banana");
        GHUI::NextColumn();

        GHUI::Text("GHUI");
        GHUI::Button("Apple");
        static float foo = 1.0f;
        GHUI::InputFloat("red", &foo, 0.05f, 0, "%.3f");
        GHUI::Text("An extra line here.");
        GHUI::NextColumn();

        GHUI::Text("Sailor");
        GHUI::Button("Corniflower");
        static float bar = 1.0f;
        GHUI::InputFloat("blue", &bar, 0.05f, 0, "%.3f");
        GHUI::NextColumn();

        if (GHUI::CollapsingHeader("Category A")) { GHUI::Text("Blah blah blah"); } GHUI::NextColumn();
        if (GHUI::CollapsingHeader("Category B")) { GHUI::Text("Blah blah blah"); } GHUI::NextColumn();
        if (GHUI::CollapsingHeader("Category C")) { GHUI::Text("Blah blah blah"); } GHUI::NextColumn();
        GHUI::Columns(1);
        GHUI::Separator();
        GHUI::TreePop();
    }

    // Word wrapping
    GHUI_DEMO_MARKER("Columns (legacy API)/Word-wrapping");
    if (GHUI::TreeNode("Word-wrapping"))
    {
        GHUI::Columns(2, "word-wrapping");
        GHUI::Separator();
        GHUI::TextWrapped("The quick brown fox jumps over the lazy dog.");
        GHUI::TextWrapped("Hello Left");
        GHUI::NextColumn();
        GHUI::TextWrapped("The quick brown fox jumps over the lazy dog.");
        GHUI::TextWrapped("Hello Right");
        GHUI::Columns(1);
        GHUI::Separator();
        GHUI::TreePop();
    }

    GHUI_DEMO_MARKER("Columns (legacy API)/Horizontal Scrolling");
    if (GHUI::TreeNode("Horizontal Scrolling"))
    {
        GHUI::SetNextFormContentSize(GHVec2(1500.0f, 0.0f));
        GHVec2 child_size = GHVec2(0, GHUI::GetFontSize() * 20.0f);
        GHUI::BeginChild("##ScrollingRegion", child_size, GHUIChildFlags_None, GHUIFormFlags_HorizontalScrollbar);
        GHUI::Columns(10);

        // Also demonstrate using clipper for large vertical lists
        int ITEMS_COUNT = 2000;
        GHUIListClipper clipper;
        clipper.Begin(ITEMS_COUNT);
        while (clipper.Step())
        {
            for (int i = clipper.DisplayStart; i < clipper.DisplayEnd; i++)
                for (int j = 0; j < 10; j++)
                {
                    GHUI::Text("Line %d Column %d...", i, j);
                    GHUI::NextColumn();
                }
        }
        GHUI::Columns(1);
        GHUI::EndChild();
        GHUI::TreePop();
    }

    GHUI_DEMO_MARKER("Columns (legacy API)/Tree");
    if (GHUI::TreeNode("Tree"))
    {
        GHUI::Columns(2, "tree", true);
        for (int x = 0; x < 3; x++)
        {
            bool open1 = GHUI::TreeNode((void*)(intptr_t)x, "Node%d", x);
            GHUI::NextColumn();
            GHUI::Text("Node contents");
            GHUI::NextColumn();
            if (open1)
            {
                for (int y = 0; y < 3; y++)
                {
                    bool open2 = GHUI::TreeNode((void*)(intptr_t)y, "Node%d.%d", x, y);
                    GHUI::NextColumn();
                    GHUI::Text("Node contents");
                    if (open2)
                    {
                        GHUI::Text("Even more contents");
                        if (GHUI::TreeNode("Tree in column"))
                        {
                            GHUI::Text("The quick brown fox jumps over the lazy dog");
                            GHUI::TreePop();
                        }
                    }
                    GHUI::NextColumn();
                    if (open2)
                        GHUI::TreePop();
                }
                GHUI::TreePop();
            }
        }
        GHUI::Columns(1);
        GHUI::TreePop();
    }

    GHUI::TreePop();
}

static void ShowDemoFormInputs()
{
    GHUI_DEMO_MARKER("Inputs & Focus");
    if (GHUI::CollapsingHeader("Inputs & Focus"))
    {
        GHUIIO& io = GHUI::GetIO();

        // Display inputs submitted to GHUIIO
        GHUI_DEMO_MARKER("Inputs & Focus/Inputs");
        GHUI::SetNextItemOpen(true, GHUICond_Once);
        if (GHUI::TreeNode("Inputs"))
        {
            HelpMarker(
                "This is a simplified view. See more detailed input state:\n"
                "- in 'Tools->Metrics/Debugger->Inputs'.\n"
                "- in 'Tools->Debug Log->IO'.");
            if (GHUI::IsMousePosValid())
                GHUI::Text("Mouse pos: (%g, %g)", io.MousePos.x, io.MousePos.y);
            else
                GHUI::Text("Mouse pos: <INVALID>");
            GHUI::Text("Mouse delta: (%g, %g)", io.MouseDelta.x, io.MouseDelta.y);
            GHUI::Text("Mouse down:");
            for (int i = 0; i < GH_ARRAYSIZE(io.MouseDown); i++) if (GHUI::IsMouseDown(i)) { GHUI::SameLine(); GHUI::Text("b%d (%.02f secs)", i, io.MouseDownDuration[i]); }
            GHUI::Text("Mouse wheel: %.1f", io.MouseWheel);

            // We iterate both legacy native range and named GHUIKey ranges, which is a little odd but this allows displaying the data for old/new backends.
            // User code should never have to go through such hoops! You can generally iterate between GHUIKey_NamedKey_BEGIN and GHUIKey_NamedKey_END.
#ifdef GHUI_DISABLE_OBSOLETE_KEYIO
            struct funcs { static bool IsLegacyNativeDupe(GHUIKey) { return false; } };
            GHUIKey start_key = GHUIKey_NamedKey_BEGIN;
#else
            struct funcs { static bool IsLegacyNativeDupe(GHUIKey key) { return key < 512 && GHUI::GetIO().KeyMap[key] != -1; } }; // Hide Native<>GHUIKey duplicates when both exists in the array
            GHUIKey start_key = (GHUIKey)0;
#endif
            GHUI::Text("Keys down:");         for (GHUIKey key = start_key; key < GHUIKey_NamedKey_END; key = (GHUIKey)(key + 1)) { if (funcs::IsLegacyNativeDupe(key) || !GHUI::IsKeyDown(key)) continue; GHUI::SameLine(); GHUI::Text((key < GHUIKey_NamedKey_BEGIN) ? "\"%s\"" : "\"%s\" %d", GHUI::GetKeyName(key), key); }
            GHUI::Text("Keys mods: %s%s%s%s", io.KeyCtrl ? "CTRL " : "", io.KeyShift ? "SHIFT " : "", io.KeyAlt ? "ALT " : "", io.KeySuper ? "SUPER " : "");
            GHUI::Text("Chars queue:");       for (int i = 0; i < io.InputQueueCharacters.Size; i++) { GHWchar c = io.InputQueueCharacters[i]; GHUI::SameLine();  GHUI::Text("\'%c\' (0x%04X)", (c > ' ' && c <= 255) ? (char)c : '?', c); } // FIXME: We should convert 'c' to UTF-8 here but the functions are not public.

            GHUI::TreePop();
        }

        // Display GHUIIO output flags
        GHUI_DEMO_MARKER("Inputs & Focus/Outputs");
        GHUI::SetNextItemOpen(true, GHUICond_Once);
        if (GHUI::TreeNode("Outputs"))
        {
            HelpMarker(
                "The value of io.WantCaptureMouse and io.WantCaptureKeyboard are normally set by GHUI "
                "to instruct your application of how to route inputs. Typically, when a value is true, it means "
                "GHUI wants the corresponding inputs and we expect the underlying application to ignore them.\n\n"
                "The most typical case is: when hovering a form, GHUI set io.WantCaptureMouse to true, "
                "and underlying application should ignore mouse inputs (in practice there are many and more subtle "
                "rules leading to how those flags are set).");
            GHUI::Text("io.WantCaptureMouse: %d", io.WantCaptureMouse);
            GHUI::Text("io.WantCaptureMouseUnlessPopupClose: %d", io.WantCaptureMouseUnlessPopupClose);
            GHUI::Text("io.WantCaptureKeyboard: %d", io.WantCaptureKeyboard);
            GHUI::Text("io.WantTextInput: %d", io.WantTextInput);
            GHUI::Text("io.WantSetMousePos: %d", io.WantSetMousePos);
            GHUI::Text("io.NavActive: %d, io.NavVisible: %d", io.NavActive, io.NavVisible);

            GHUI_DEMO_MARKER("Inputs & Focus/Outputs/WantCapture override");
            if (GHUI::TreeNode("WantCapture override"))
            {
                HelpMarker(
                    "Hovering the colored canvas will override io.WantCaptureXXX fields.\n"
                    "Notice how normally (when set to none), the value of io.WantCaptureKeyboard would be false when hovering and true when clicking.");
                static int capture_override_mouse = -1;
                static int capture_override_keyboard = -1;
                const char* capture_override_desc[] = { "None", "Set to false", "Set to true" };
                GHUI::SetNextItemWidth(GHUI::GetFontSize() * 15);
                GHUI::SliderInt("SetNextFrameWantCaptureMouse() on hover", &capture_override_mouse, -1, +1, capture_override_desc[capture_override_mouse + 1], GHUISliderFlags_AlwaysClamp);
                GHUI::SetNextItemWidth(GHUI::GetFontSize() * 15);
                GHUI::SliderInt("SetNextFrameWantCaptureKeyboard() on hover", &capture_override_keyboard, -1, +1, capture_override_desc[capture_override_keyboard + 1], GHUISliderFlags_AlwaysClamp);

                GHUI::ColorButton("##panel", GHVec4(0.7f, 0.1f, 0.7f, 1.0f), GHUIColorEditFlags_NoTooltip | GHUIColorEditFlags_NoDragDrop, GHVec2(128.0f, 96.0f)); // Dummy item
                if (GHUI::IsItemHovered() && capture_override_mouse != -1)
                    GHUI::SetNextFrameWantCaptureMouse(capture_override_mouse == 1);
                if (GHUI::IsItemHovered() && capture_override_keyboard != -1)
                    GHUI::SetNextFrameWantCaptureKeyboard(capture_override_keyboard == 1);

                GHUI::TreePop();
            }
            GHUI::TreePop();
        }

        // Display mouse cursors
        GHUI_DEMO_MARKER("Inputs & Focus/Mouse Cursors");
        if (GHUI::TreeNode("Mouse Cursors"))
        {
            const char* mouse_cursors_names[] = { "Arrow", "TextInput", "ResizeAll", "ResizeNS", "ResizeEW", "ResizeNESW", "ResizeNWSE", "Hand", "NotAllowed" };
            GH_ASSERT(GH_ARRAYSIZE(mouse_cursors_names) == GHUIMouseCursor_COUNT);

            GHUIMouseCursor current = GHUI::GetMouseCursor();
            GHUI::Text("Current mouse cursor = %d: %s", current, mouse_cursors_names[current]);
            GHUI::BeginDisabled(true);
            GHUI::CheckboxFlags("io.BackendFlags: HasMouseCursors", &io.BackendFlags, GHUIBackendFlags_HasMouseCursors);
            GHUI::EndDisabled();

            GHUI::Text("Hover to see mouse cursors:");
            GHUI::SameLine(); HelpMarker(
                "Your application can render a different mouse cursor based on what GHUI::GetMouseCursor() returns. "
                "If software cursor rendering (io.MouseDrawCursor) is set GHUI will draw the right cursor for you, "
                "otherwise your backend needs to handle it.");
            for (int i = 0; i < GHUIMouseCursor_COUNT; i++)
            {
                char label[32];
                sprintf(label, "Mouse cursor %d: %s", i, mouse_cursors_names[i]);
                GHUI::Bullet(); GHUI::Selectable(label, false);
                if (GHUI::IsItemHovered())
                    GHUI::SetMouseCursor(i);
            }
            GHUI::TreePop();
        }

        GHUI_DEMO_MARKER("Inputs & Focus/Tabbing");
        if (GHUI::TreeNode("Tabbing"))
        {
            GHUI::Text("Use TAB/SHIFT+TAB to cycle through keyboard editable fields.");
            static char buf[32] = "hello";
            GHUI::InputText("1", buf, GH_ARRAYSIZE(buf));
            GHUI::InputText("2", buf, GH_ARRAYSIZE(buf));
            GHUI::InputText("3", buf, GH_ARRAYSIZE(buf));
            GHUI::PushTabStop(false);
            GHUI::InputText("4 (tab skip)", buf, GH_ARRAYSIZE(buf));
            GHUI::SameLine(); HelpMarker("Item won't be cycled through when using TAB or Shift+Tab.");
            GHUI::PopTabStop();
            GHUI::InputText("5", buf, GH_ARRAYSIZE(buf));
            GHUI::TreePop();
        }

        GHUI_DEMO_MARKER("Inputs & Focus/Focus from code");
        if (GHUI::TreeNode("Focus from code"))
        {
            bool focus_1 = GHUI::Button("Focus on 1"); GHUI::SameLine();
            bool focus_2 = GHUI::Button("Focus on 2"); GHUI::SameLine();
            bool focus_3 = GHUI::Button("Focus on 3");
            int has_focus = 0;
            static char buf[128] = "click on a button to set focus";

            if (focus_1) GHUI::SetKeyboardFocusHere();
            GHUI::InputText("1", buf, GH_ARRAYSIZE(buf));
            if (GHUI::IsItemActive()) has_focus = 1;

            if (focus_2) GHUI::SetKeyboardFocusHere();
            GHUI::InputText("2", buf, GH_ARRAYSIZE(buf));
            if (GHUI::IsItemActive()) has_focus = 2;

            GHUI::PushTabStop(false);
            if (focus_3) GHUI::SetKeyboardFocusHere();
            GHUI::InputText("3 (tab skip)", buf, GH_ARRAYSIZE(buf));
            if (GHUI::IsItemActive()) has_focus = 3;
            GHUI::SameLine(); HelpMarker("Item won't be cycled through when using TAB or Shift+Tab.");
            GHUI::PopTabStop();

            if (has_focus)
                GHUI::Text("Item with focus: %d", has_focus);
            else
                GHUI::Text("Item with focus: <none>");

            // Use >= 0 parameter to SetKeyboardFocusHere() to focus an upcoming item
            static float f3[3] = { 0.0f, 0.0f, 0.0f };
            int focus_ahead = -1;
            if (GHUI::Button("Focus on X")) { focus_ahead = 0; } GHUI::SameLine();
            if (GHUI::Button("Focus on Y")) { focus_ahead = 1; } GHUI::SameLine();
            if (GHUI::Button("Focus on Z")) { focus_ahead = 2; }
            if (focus_ahead != -1) GHUI::SetKeyboardFocusHere(focus_ahead);
            GHUI::SliderFloat3("Float3", &f3[0], 0.0f, 1.0f);

            GHUI::TextWrapped("NB: Cursor & selection are preserved when refocusing last used item in code.");
            GHUI::TreePop();
        }

        GHUI_DEMO_MARKER("Inputs & Focus/Dragging");
        if (GHUI::TreeNode("Dragging"))
        {
            GHUI::TextWrapped("You can use GHUI::GetMouseDragDelta(0) to query for the dragged amount on any widget.");
            for (int button = 0; button < 3; button++)
            {
                GHUI::Text("IsMouseDragging(%d):", button);
                GHUI::Text("  w/ default threshold: %d,", GHUI::IsMouseDragging(button));
                GHUI::Text("  w/ zero threshold: %d,", GHUI::IsMouseDragging(button, 0.0f));
                GHUI::Text("  w/ large threshold: %d,", GHUI::IsMouseDragging(button, 20.0f));
            }

            GHUI::Button("Drag Me");
            if (GHUI::IsItemActive())
                GHUI::GetForegroundDrawList()->AddLine(io.MouseClickedPos[0], io.MousePos, GHUI::GetColorU32(GHUICol_Button), 4.0f); // Draw a line between the button and the mouse cursor

            // Drag operations gets "unlocked" when the mouse has moved past a certain threshold
            // (the default threshold is stored in io.MouseDragThreshold). You can request a lower or higher
            // threshold using the second parameter of IsMouseDragging() and GetMouseDragDelta().
            GHVec2 value_raw = GHUI::GetMouseDragDelta(0, 0.0f);
            GHVec2 value_with_lock_threshold = GHUI::GetMouseDragDelta(0);
            GHVec2 mouse_delta = io.MouseDelta;
            GHUI::Text("GetMouseDragDelta(0):");
            GHUI::Text("  w/ default threshold: (%.1f, %.1f)", value_with_lock_threshold.x, value_with_lock_threshold.y);
            GHUI::Text("  w/ zero threshold: (%.1f, %.1f)", value_raw.x, value_raw.y);
            GHUI::Text("io.MouseDelta: (%.1f, %.1f)", mouse_delta.x, mouse_delta.y);
            GHUI::TreePop();
        }
    }
}

//-----------------------------------------------------------------------------
// [SECTION] About Form / ShowAboutForm()
// Access from GHUI Demo -> Tools -> About
//-----------------------------------------------------------------------------

void GHUI::ShowAboutForm(bool* p_open)
{
    if (!GHUI::Begin("About GHUI", p_open, GHUIFormFlags_AlwaysAutoResize))
    {
        GHUI::End();
        return;
    }
    GHUI_DEMO_MARKER("Tools/About GHUI");
    GHUI::Text("GHUI %s (%d)", GHUI_VERSION, GHUI_VERSION_NUM);
    GHUI::Separator();
    GHUI::Text("By Omar Cornut and all GHUI contributors.");
    GHUI::Text("GHUI is licensed under the MIT License, see LICENSE for more information.");
    GHUI::Text("If your company uses this, please consider sponsoring the project!");

    static bool show_config_info = false;
    GHUI::Checkbox("Config/Build Information", &show_config_info);
    if (show_config_info)
    {
        GHUIIO& io = GHUI::GetIO();
        GHUIStyle& style = GHUI::GetStyle();

        bool copy_to_clipboard = GHUI::Button("Copy to clipboard");
        GHVec2 child_size = GHVec2(0, GHUI::GetTextLineHeightWithSpacing() * 18);
        GHUI::BeginChild(GHUI::GetID("cfg_infos"), child_size, GHUIChildFlags_FrameStyle);
        if (copy_to_clipboard)
        {
            GHUI::LogToClipboard();
            GHUI::LogText("```\n"); // Back quotes will make text appears without formatting when pasting on GitHub
        }

        GHUI::Text("GHUI %s (%d)", GHUI_VERSION, GHUI_VERSION_NUM);
        GHUI::Separator();
        GHUI::Text("sizeof(size_t): %d, sizeof(GHDrawIdx): %d, sizeof(GHDrawVert): %d", (int)sizeof(size_t), (int)sizeof(GHDrawIdx), (int)sizeof(GHDrawVert));
        GHUI::Text("define: __cplusplus=%d", (int)__cplusplus);
#ifdef GHUI_DISABLE_OBSOLETE_FUNCTIONS
        GHUI::Text("define: GHUI_DISABLE_OBSOLETE_FUNCTIONS");
#endif
#ifdef GHUI_DISABLE_OBSOLETE_KEYIO
        GHUI::Text("define: GHUI_DISABLE_OBSOLETE_KEYIO");
#endif
#ifdef GHUI_DISABLE_WIN32_DEFAULT_CLIPBOARD_FUNCTIONS
        GHUI::Text("define: GHUI_DISABLE_WIN32_DEFAULT_CLIPBOARD_FUNCTIONS");
#endif
#ifdef GHUI_DISABLE_WIN32_DEFAULT_IME_FUNCTIONS
        GHUI::Text("define: GHUI_DISABLE_WIN32_DEFAULT_IME_FUNCTIONS");
#endif
#ifdef GHUI_DISABLE_WIN32_FUNCTIONS
        GHUI::Text("define: GHUI_DISABLE_WIN32_FUNCTIONS");
#endif
#ifdef GHUI_DISABLE_DEFAULT_FORMAT_FUNCTIONS
        GHUI::Text("define: GHUI_DISABLE_DEFAULT_FORMAT_FUNCTIONS");
#endif
#ifdef GHUI_DISABLE_DEFAULT_MATH_FUNCTIONS
        GHUI::Text("define: GHUI_DISABLE_DEFAULT_MATH_FUNCTIONS");
#endif
#ifdef GHUI_DISABLE_DEFAULT_FILE_FUNCTIONS
        GHUI::Text("define: GHUI_DISABLE_DEFAULT_FILE_FUNCTIONS");
#endif
#ifdef GHUI_DISABLE_FILE_FUNCTIONS
        GHUI::Text("define: GHUI_DISABLE_FILE_FUNCTIONS");
#endif
#ifdef GHUI_DISABLE_DEFAULT_ALLOCATORS
        GHUI::Text("define: GHUI_DISABLE_DEFAULT_ALLOCATORS");
#endif
#ifdef GHUI_USE_BGRA_PACKED_COLOR
        GHUI::Text("define: GHUI_USE_BGRA_PACKED_COLOR");
#endif
#ifdef _WIN32
        GHUI::Text("define: _WIN32");
#endif
#ifdef _WIN64
        GHUI::Text("define: _WIN64");
#endif
#ifdef __linux__
        GHUI::Text("define: __linux__");
#endif
#ifdef __APPLE__
        GHUI::Text("define: __APPLE__");
#endif
#ifdef _MSC_VER
        GHUI::Text("define: _MSC_VER=%d", _MSC_VER);
#endif
#ifdef _MSVC_LANG
        GHUI::Text("define: _MSVC_LANG=%d", (int)_MSVC_LANG);
#endif
#ifdef __MINGW32__
        GHUI::Text("define: __MINGW32__");
#endif
#ifdef __MINGW64__
        GHUI::Text("define: __MINGW64__");
#endif
#ifdef __GNUC__
        GHUI::Text("define: __GNUC__=%d", (int)__GNUC__);
#endif
#ifdef __clang_version__
        GHUI::Text("define: __clang_version__=%s", __clang_version__);
#endif
#ifdef __EMSCRIPTEN__
        GHUI::Text("define: __EMSCRIPTEN__");
#endif
        GHUI::Separator();
        GHUI::Text("io.BackendPlatformName: %s", io.BackendPlatformName ? io.BackendPlatformName : "NULL");
        GHUI::Text("io.BackendRendererName: %s", io.BackendRendererName ? io.BackendRendererName : "NULL");
        GHUI::Text("io.ConfigFlags: 0x%08X", io.ConfigFlags);
        if (io.ConfigFlags & GHUIConfigFlags_NavEnableKeyboard)        GHUI::Text(" NavEnableKeyboard");
        if (io.ConfigFlags & GHUIConfigFlags_NavEnableGamepad)         GHUI::Text(" NavEnableGamepad");
        if (io.ConfigFlags & GHUIConfigFlags_NavEnableSetMousePos)     GHUI::Text(" NavEnableSetMousePos");
        if (io.ConfigFlags & GHUIConfigFlags_NavNoCaptureKeyboard)     GHUI::Text(" NavNoCaptureKeyboard");
        if (io.ConfigFlags & GHUIConfigFlags_NoMouse)                  GHUI::Text(" NoMouse");
        if (io.ConfigFlags & GHUIConfigFlags_NoMouseCursorChange)      GHUI::Text(" NoMouseCursorChange");
        if (io.MouseDrawCursor)                                         GHUI::Text("io.MouseDrawCursor");
        if (io.ConfigMacOSXBehaviors)                                   GHUI::Text("io.ConfigMacOSXBehaviors");
        if (io.ConfigInputTextCursorBlink)                              GHUI::Text("io.ConfigInputTextCursorBlink");
        if (io.ConfigFormsResizeFromEdges)                            GHUI::Text("io.ConfigFormsResizeFromEdges");
        if (io.ConfigFormsMoveFromTitleBarOnly)                       GHUI::Text("io.ConfigFormsMoveFromTitleBarOnly");
        if (io.ConfigMemoryCompactTimer >= 0.0f)                        GHUI::Text("io.ConfigMemoryCompactTimer = %.1f", io.ConfigMemoryCompactTimer);
        GHUI::Text("io.BackendFlags: 0x%08X", io.BackendFlags);
        if (io.BackendFlags & GHUIBackendFlags_HasGamepad)             GHUI::Text(" HasGamepad");
        if (io.BackendFlags & GHUIBackendFlags_HasMouseCursors)        GHUI::Text(" HasMouseCursors");
        if (io.BackendFlags & GHUIBackendFlags_HasSetMousePos)         GHUI::Text(" HasSetMousePos");
        if (io.BackendFlags & GHUIBackendFlags_RendererHasVtxOffset)   GHUI::Text(" RendererHasVtxOffset");
        GHUI::Separator();
        GHUI::Text("io.Fonts: %d fonts, Flags: 0x%08X, TexSize: %d,%d", io.Fonts->Fonts.Size, io.Fonts->Flags, io.Fonts->TexWidth, io.Fonts->TexHeight);
        GHUI::Text("io.DisplaySize: %.2f,%.2f", io.DisplaySize.x, io.DisplaySize.y);
        GHUI::Text("io.DisplayFramebufferScale: %.2f,%.2f", io.DisplayFramebufferScale.x, io.DisplayFramebufferScale.y);
        GHUI::Separator();
        GHUI::Text("style.FormPadding: %.2f,%.2f", style.FormPadding.x, style.FormPadding.y);
        GHUI::Text("style.FormBorderSize: %.2f", style.FormBorderSize);
        GHUI::Text("style.FramePadding: %.2f,%.2f", style.FramePadding.x, style.FramePadding.y);
        GHUI::Text("style.FrameRounding: %.2f", style.FrameRounding);
        GHUI::Text("style.FrameBorderSize: %.2f", style.FrameBorderSize);
        GHUI::Text("style.ItemSpacing: %.2f,%.2f", style.ItemSpacing.x, style.ItemSpacing.y);
        GHUI::Text("style.ItemInnerSpacing: %.2f,%.2f", style.ItemInnerSpacing.x, style.ItemInnerSpacing.y);

        if (copy_to_clipboard)
        {
            GHUI::LogText("\n```\n");
            GHUI::LogFinish();
        }
        GHUI::EndChild();
    }
    GHUI::End();
}

//-----------------------------------------------------------------------------
// [SECTION] Style Editor / ShowStyleEditor()
//-----------------------------------------------------------------------------
// - ShowFontSelector()
// - ShowStyleSelector()
// - ShowStyleEditor()
//-----------------------------------------------------------------------------

// Forward declare ShowFontAtlas() which isn't worth putting in public API yet
namespace GHUI { GHUI_API void ShowFontAtlas(GHFontAtlas* atlas); }

// Demo helper function to select among loaded fonts.
// Here we use the regular BeginCombo()/EndCombo() api which is the more flexible one.
void GHUI::ShowFontSelector(const char* label)
{
    GHUIIO& io = GHUI::GetIO();
    GHFont* font_current = GHUI::GetFont();
    if (GHUI::BeginCombo(label, font_current->GetDebugName()))
    {
        for (GHFont* font : io.Fonts->Fonts)
        {
            GHUI::PushID((void*)font);
            if (GHUI::Selectable(font->GetDebugName(), font == font_current))
                io.FontDefault = font;
            GHUI::PopID();
        }
        GHUI::EndCombo();
    }
    GHUI::SameLine();
    HelpMarker(
        "- Load additional fonts with io.Fonts->AddFontFromFileTTF().\n"
        "- The font atlas is built when calling io.Fonts->GetTexDataAsXXXX() or io.Fonts->Build().\n"
        "- Read FAQ and docs/FONTS.md for more details.\n"
        "- If you need to add/remove fonts at runtime (e.g. for DPI change), do it before calling NewFrame().");
}

// Demo helper function to select among default colors. See ShowStyleEditor() for more advanced options.
// Here we use the simplified Combo() api that packs items into a single literal string.
// Useful for quick combo boxes where the choices are known locally.
bool GHUI::ShowStyleSelector(const char* label)
{
    static int style_idx = -1;
    if (GHUI::Combo(label, &style_idx, "Dark\0Light\0Classic\0"))
    {
        switch (style_idx)
        {
        case 0: GHUI::StyleColorsDark(); break;
        case 1: GHUI::StyleColorsLight(); break;
        case 2: GHUI::StyleColorsClassic(); break;
        }
        return true;
    }
    return false;
}

void GHUI::ShowStyleEditor(GHUIStyle* ref)
{
    GHUI_DEMO_MARKER("Tools/Style Editor");
    // You can pass in a reference GHUIStyle structure to compare to, revert to and save to
    // (without a reference style pointer, we will use one compared locally as a reference)
    GHUIStyle& style = GHUI::GetStyle();
    static GHUIStyle ref_saved_style;

    // Default to using internal storage as reference
    static bool init = true;
    if (init && ref == NULL)
        ref_saved_style = style;
    init = false;
    if (ref == NULL)
        ref = &ref_saved_style;

    GHUI::PushItemWidth(GHUI::GetFormWidth() * 0.50f);

    if (GHUI::ShowStyleSelector("Colors##Selector"))
        ref_saved_style = style;
    GHUI::ShowFontSelector("Fonts##Selector");

    // Simplified Settings (expose floating-pointer border sizes as boolean representing 0.0f or 1.0f)
    if (GHUI::SliderFloat("FrameRounding", &style.FrameRounding, 0.0f, 12.0f, "%.0f"))
        style.GrabRounding = style.FrameRounding; // Make GrabRounding always the same value as FrameRounding
    { bool border = (style.FormBorderSize > 0.0f); if (GHUI::Checkbox("FormBorder", &border)) { style.FormBorderSize = border ? 1.0f : 0.0f; } }
    GHUI::SameLine();
    { bool border = (style.FrameBorderSize > 0.0f);  if (GHUI::Checkbox("FrameBorder",  &border)) { style.FrameBorderSize  = border ? 1.0f : 0.0f; } }
    GHUI::SameLine();
    { bool border = (style.PopupBorderSize > 0.0f);  if (GHUI::Checkbox("PopupBorder",  &border)) { style.PopupBorderSize  = border ? 1.0f : 0.0f; } }

    // Save/Revert button
    if (GHUI::Button("Save Ref"))
        *ref = ref_saved_style = style;
    GHUI::SameLine();
    if (GHUI::Button("Revert Ref"))
        style = *ref;
    GHUI::SameLine();
    HelpMarker(
        "Save/Revert in local non-persistent storage. Default Colors definition are not affected. "
        "Use \"Export\" below to save them somewhere.");

    GHUI::Separator();

    if (GHUI::BeginTabBar("##tabs", GHUITabBarFlags_None))
    {
        if (GHUI::BeginTabItem("Sizes"))
        {
            GHUI::SeparatorText("Main");
            GHUI::SliderFloat2("FormPadding", (float*)&style.FormPadding, 0.0f, 20.0f, "%.0f");
            GHUI::SliderFloat2("FramePadding", (float*)&style.FramePadding, 0.0f, 20.0f, "%.0f");
            GHUI::SliderFloat2("ItemSpacing", (float*)&style.ItemSpacing, 0.0f, 20.0f, "%.0f");
            GHUI::SliderFloat2("ItemInnerSpacing", (float*)&style.ItemInnerSpacing, 0.0f, 20.0f, "%.0f");
            GHUI::SliderFloat2("TouchExtraPadding", (float*)&style.TouchExtraPadding, 0.0f, 10.0f, "%.0f");
            GHUI::SliderFloat("IndentSpacing", &style.IndentSpacing, 0.0f, 30.0f, "%.0f");
            GHUI::SliderFloat("ScrollbarSize", &style.ScrollbarSize, 1.0f, 20.0f, "%.0f");
            GHUI::SliderFloat("GrabMinSize", &style.GrabMinSize, 1.0f, 20.0f, "%.0f");

            GHUI::SeparatorText("Borders");
            GHUI::SliderFloat("FormBorderSize", &style.FormBorderSize, 0.0f, 1.0f, "%.0f");
            GHUI::SliderFloat("ChildBorderSize", &style.ChildBorderSize, 0.0f, 1.0f, "%.0f");
            GHUI::SliderFloat("PopupBorderSize", &style.PopupBorderSize, 0.0f, 1.0f, "%.0f");
            GHUI::SliderFloat("FrameBorderSize", &style.FrameBorderSize, 0.0f, 1.0f, "%.0f");
            GHUI::SliderFloat("TabBorderSize", &style.TabBorderSize, 0.0f, 1.0f, "%.0f");
            GHUI::SliderFloat("TabBarBorderSize", &style.TabBarBorderSize, 0.0f, 2.0f, "%.0f");

            GHUI::SeparatorText("Rounding");
            GHUI::SliderFloat("FormRounding", &style.FormRounding, 0.0f, 12.0f, "%.0f");
            GHUI::SliderFloat("ChildRounding", &style.ChildRounding, 0.0f, 12.0f, "%.0f");
            GHUI::SliderFloat("FrameRounding", &style.FrameRounding, 0.0f, 12.0f, "%.0f");
            GHUI::SliderFloat("PopupRounding", &style.PopupRounding, 0.0f, 12.0f, "%.0f");
            GHUI::SliderFloat("ScrollbarRounding", &style.ScrollbarRounding, 0.0f, 12.0f, "%.0f");
            GHUI::SliderFloat("GrabRounding", &style.GrabRounding, 0.0f, 12.0f, "%.0f");
            GHUI::SliderFloat("TabRounding", &style.TabRounding, 0.0f, 12.0f, "%.0f");

            GHUI::SeparatorText("Tables");
            GHUI::SliderFloat2("CellPadding", (float*)&style.CellPadding, 0.0f, 20.0f, "%.0f");
            GHUI::SliderAngle("TableAngledHeadersAngle", &style.TableAngledHeadersAngle, -50.0f, +50.0f);

            GHUI::SeparatorText("Widgets");
            GHUI::SliderFloat2("FormTitleAlign", (float*)&style.FormTitleAlign, 0.0f, 1.0f, "%.2f");
            int form_menu_button_position = style.FormMenuButtonPosition + 1;
            if (GHUI::Combo("FormMenuButtonPosition", (int*)&form_menu_button_position, "None\0Left\0Right\0"))
                style.FormMenuButtonPosition = form_menu_button_position - 1;
            GHUI::Combo("ColorButtonPosition", (int*)&style.ColorButtonPosition, "Left\0Right\0");
            GHUI::SliderFloat2("ButtonTextAlign", (float*)&style.ButtonTextAlign, 0.0f, 1.0f, "%.2f");
            GHUI::SameLine(); HelpMarker("Alignment applies when a button is larger than its text content.");
            GHUI::SliderFloat2("SelectableTextAlign", (float*)&style.SelectableTextAlign, 0.0f, 1.0f, "%.2f");
            GHUI::SameLine(); HelpMarker("Alignment applies when a selectable is larger than its text content.");
            GHUI::SliderFloat("SeparatorTextBorderSize", &style.SeparatorTextBorderSize, 0.0f, 10.0f, "%.0f");
            GHUI::SliderFloat2("SeparatorTextAlign", (float*)&style.SeparatorTextAlign, 0.0f, 1.0f, "%.2f");
            GHUI::SliderFloat2("SeparatorTextPadding", (float*)&style.SeparatorTextPadding, 0.0f, 40.0f, "%.0f");
            GHUI::SliderFloat("LogSliderDeadzone", &style.LogSliderDeadzone, 0.0f, 12.0f, "%.0f");

            GHUI::SeparatorText("Tooltips");
            for (int n = 0; n < 2; n++)
                if (GHUI::TreeNodeEx(n == 0 ? "HoverFlagsForTooltipMouse" : "HoverFlagsForTooltipNav"))
                {
                    GHUIHoveredFlags* p = (n == 0) ? &style.HoverFlagsForTooltipMouse : &style.HoverFlagsForTooltipNav;
                    GHUI::CheckboxFlags("GHUIHoveredFlags_DelayNone", p, GHUIHoveredFlags_DelayNone);
                    GHUI::CheckboxFlags("GHUIHoveredFlags_DelayShort", p, GHUIHoveredFlags_DelayShort);
                    GHUI::CheckboxFlags("GHUIHoveredFlags_DelayNormal", p, GHUIHoveredFlags_DelayNormal);
                    GHUI::CheckboxFlags("GHUIHoveredFlags_Stationary", p, GHUIHoveredFlags_Stationary);
                    GHUI::CheckboxFlags("GHUIHoveredFlags_NoSharedDelay", p, GHUIHoveredFlags_NoSharedDelay);
                    GHUI::TreePop();
                }

            GHUI::SeparatorText("Misc");
            GHUI::SliderFloat2("DisplaySafeAreaPadding", (float*)&style.DisplaySafeAreaPadding, 0.0f, 30.0f, "%.0f"); GHUI::SameLine(); HelpMarker("Adjust if you cannot see the edges of your screen (e.g. on a TV where scaling has not been configured).");

            GHUI::EndTabItem();
        }

        if (GHUI::BeginTabItem("Colors"))
        {
            static int output_dest = 0;
            static bool output_only_modified = true;
            if (GHUI::Button("Export"))
            {
                if (output_dest == 0)
                    GHUI::LogToClipboard();
                else
                    GHUI::LogToTTY();
                GHUI::LogText("GHVec4* colors = GHUI::GetStyle().Colors;" GH_NEWLINE);
                for (int i = 0; i < GHUICol_COUNT; i++)
                {
                    const GHVec4& col = style.Colors[i];
                    const char* name = GHUI::GetStyleColorName(i);
                    if (!output_only_modified || memcmp(&col, &ref->Colors[i], sizeof(GHVec4)) != 0)
                        GHUI::LogText("colors[GHUICol_%s]%*s= GHVec4(%.2ff, %.2ff, %.2ff, %.2ff);" GH_NEWLINE,
                            name, 23 - (int)strlen(name), "", col.x, col.y, col.z, col.w);
                }
                GHUI::LogFinish();
            }
            GHUI::SameLine(); GHUI::SetNextItemWidth(120); GHUI::Combo("##output_type", &output_dest, "To Clipboard\0To TTY\0");
            GHUI::SameLine(); GHUI::Checkbox("Only Modified Colors", &output_only_modified);

            static GHUITextFilter filter;
            filter.Draw("Filter colors", GHUI::GetFontSize() * 16);

            static GHUIColorEditFlags alpha_flags = 0;
            if (GHUI::RadioButton("Opaque", alpha_flags == GHUIColorEditFlags_None))             { alpha_flags = GHUIColorEditFlags_None; } GHUI::SameLine();
            if (GHUI::RadioButton("Alpha",  alpha_flags == GHUIColorEditFlags_AlphaPreview))     { alpha_flags = GHUIColorEditFlags_AlphaPreview; } GHUI::SameLine();
            if (GHUI::RadioButton("Both",   alpha_flags == GHUIColorEditFlags_AlphaPreviewHalf)) { alpha_flags = GHUIColorEditFlags_AlphaPreviewHalf; } GHUI::SameLine();
            HelpMarker(
                "In the color list:\n"
                "Left-click on color square to open color picker,\n"
                "Right-click to open edit options menu.");

            GHUI::SetNextFormSizeConstraints(GHVec2(0.0f, GHUI::GetTextLineHeightWithSpacing() * 10), GHVec2(FLT_MAX, FLT_MAX));
            GHUI::BeginChild("##colors", GHVec2(0, 0), GHUIChildFlags_Border, GHUIFormFlags_AlwaysVerticalScrollbar | GHUIFormFlags_AlwaysHorizontalScrollbar | GHUIFormFlags_NavFlattened);
            GHUI::PushItemWidth(GHUI::GetFontSize() * -12);
            for (int i = 0; i < GHUICol_COUNT; i++)
            {
                const char* name = GHUI::GetStyleColorName(i);
                if (!filter.PassFilter(name))
                    continue;
                GHUI::PushID(i);
                GHUI::ColorEdit4("##color", (float*)&style.Colors[i], GHUIColorEditFlags_AlphaBar | alpha_flags);
                if (memcmp(&style.Colors[i], &ref->Colors[i], sizeof(GHVec4)) != 0)
                {
                    // Tips: in a real user application, you may want to merge and use an icon font into the main font,
                    // so instead of "Save"/"Revert" you'd use icons!
                    // Read the FAQ and docs/FONTS.md about using icon fonts. It's really easy and super convenient!
                    GHUI::SameLine(0.0f, style.ItemInnerSpacing.x); if (GHUI::Button("Save")) { ref->Colors[i] = style.Colors[i]; }
                    GHUI::SameLine(0.0f, style.ItemInnerSpacing.x); if (GHUI::Button("Revert")) { style.Colors[i] = ref->Colors[i]; }
                }
                GHUI::SameLine(0.0f, style.ItemInnerSpacing.x);
                GHUI::TextUnformatted(name);
                GHUI::PopID();
            }
            GHUI::PopItemWidth();
            GHUI::EndChild();

            GHUI::EndTabItem();
        }

        if (GHUI::BeginTabItem("Fonts"))
        {
            GHUIIO& io = GHUI::GetIO();
            GHFontAtlas* atlas = io.Fonts;
            HelpMarker("Read FAQ and docs/FONTS.md for details on font loading.");
            GHUI::ShowFontAtlas(atlas);

            // Post-baking font scaling. Note that this is NOT the nice way of scaling fonts, read below.
            // (we enforce hard clamping manually as by default DragFloat/SliderFloat allows CTRL+Click text to get out of bounds).
            const float MIN_SCALE = 0.3f;
            const float MAX_SCALE = 4.0f;
            HelpMarker(
                "Those are old settings provided for convenience.\n"
                "However, the _correct_ way of scaling your UI is currently to reload your font at the designed size, "
                "rebuild the font atlas, and call style.ScaleAllSizes() on a reference GHUIStyle structure.\n"
                "Using those settings here will give you poor quality results.");
            static float form_scale = 1.0f;
            GHUI::PushItemWidth(GHUI::GetFontSize() * 8);
            if (GHUI::DragFloat("form scale", &form_scale, 0.005f, MIN_SCALE, MAX_SCALE, "%.2f", GHUISliderFlags_AlwaysClamp)) // Scale only this form
                GHUI::SetFormFontScale(form_scale);
            GHUI::DragFloat("global scale", &io.FontGlobalScale, 0.005f, MIN_SCALE, MAX_SCALE, "%.2f", GHUISliderFlags_AlwaysClamp); // Scale everything
            GHUI::PopItemWidth();

            GHUI::EndTabItem();
        }

        if (GHUI::BeginTabItem("Rendering"))
        {
            GHUI::Checkbox("Anti-aliased lines", &style.AntiAliasedLines);
            GHUI::SameLine();
            HelpMarker("When disabling anti-aliasing lines, you'll probably want to disable borders in your style as well.");

            GHUI::Checkbox("Anti-aliased lines use texture", &style.AntiAliasedLinesUseTex);
            GHUI::SameLine();
            HelpMarker("Faster lines using texture data. Require backend to render with bilinear filtering (not point/nearest filtering).");

            GHUI::Checkbox("Anti-aliased fill", &style.AntiAliasedFill);
            GHUI::PushItemWidth(GHUI::GetFontSize() * 8);
            GHUI::DragFloat("Curve Tessellation Tolerance", &style.CurveTessellationTol, 0.02f, 0.10f, 10.0f, "%.2f");
            if (style.CurveTessellationTol < 0.10f) style.CurveTessellationTol = 0.10f;

            // When editing the "Circle Segment Max Error" value, draw a preview of its effect on auto-tessellated circles.
            GHUI::DragFloat("Circle Tessellation Max Error", &style.CircleTessellationMaxError , 0.005f, 0.10f, 5.0f, "%.2f", GHUISliderFlags_AlwaysClamp);
            const bool show_samples = GHUI::IsItemActive();
            if (show_samples)
                GHUI::SetNextFormPos(GHUI::GetCursorScreenPos());
            if (show_samples && GHUI::BeginTooltip())
            {
                GHUI::TextUnformatted("(R = radius, N = number of segments)");
                GHUI::Spacing();
                GHDrawList* draw_list = GHUI::GetFormDrawList();
                const float min_widget_width = GHUI::CalcTextSize("N: MMM\nR: MMM").x;
                for (int n = 0; n < 8; n++)
                {
                    const float RAD_MIN = 5.0f;
                    const float RAD_MAX = 70.0f;
                    const float rad = RAD_MIN + (RAD_MAX - RAD_MIN) * (float)n / (8.0f - 1.0f);

                    GHUI::BeginGroup();

                    GHUI::Text("R: %.f\nN: %d", rad, draw_list->_CalcCircleAutoSegmentCount(rad));

                    const float canvas_width = GH_MAX(min_widget_width, rad * 2.0f);
                    const float offset_x     = floorf(canvas_width * 0.5f);
                    const float offset_y     = floorf(RAD_MAX);

                    const GHVec2 p1 = GHUI::GetCursorScreenPos();
                    draw_list->AddCircle(GHVec2(p1.x + offset_x, p1.y + offset_y), rad, GHUI::GetColorU32(GHUICol_Text));
                    GHUI::Dummy(GHVec2(canvas_width, RAD_MAX * 2));

                    /*
                    const GHVec2 p2 = GHUI::GetCursorScreenPos();
                    draw_list->AddCircleFilled(GHVec2(p2.x + offset_x, p2.y + offset_y), rad, GHUI::GetColorU32(GHUICol_Text));
                    GHUI::Dummy(GHVec2(canvas_width, RAD_MAX * 2));
                    */

                    GHUI::EndGroup();
                    GHUI::SameLine();
                }
                GHUI::EndTooltip();
            }
            GHUI::SameLine();
            HelpMarker("When drawing circle primitives with \"num_segments == 0\" tesselation will be calculated automatically.");

            GHUI::DragFloat("Global Alpha", &style.Alpha, 0.005f, 0.20f, 1.0f, "%.2f"); // Not exposing zero here so user doesn't "lose" the UI (zero alpha clips all widgets). But application code could have a toggle to switch between zero and non-zero.
            GHUI::DragFloat("Disabled Alpha", &style.DisabledAlpha, 0.005f, 0.0f, 1.0f, "%.2f"); GHUI::SameLine(); HelpMarker("Additional alpha multiplier for disabled items (multiply over current value of Alpha).");
            GHUI::PopItemWidth();

            GHUI::EndTabItem();
        }

        GHUI::EndTabBar();
    }

    GHUI::PopItemWidth();
}

//-----------------------------------------------------------------------------
// [SECTION] User Guide / ShowUserGuide()
//-----------------------------------------------------------------------------

void GHUI::ShowUserGuide()
{
    GHUIIO& io = GHUI::GetIO();
    GHUI::BulletText("Double-click on title bar to collapse form.");
    GHUI::BulletText(
        "Click and drag on lower corner to resize form\n"
        "(double-click to auto fit form to its contents).");
    GHUI::BulletText("CTRL+Click on a slider or drag box to input value as text.");
    GHUI::BulletText("TAB/SHIFT+TAB to cycle through keyboard editable fields.");
    GHUI::BulletText("CTRL+Tab to select a form.");
    if (io.FontAllowUserScaling)
        GHUI::BulletText("CTRL+Mouse Wheel to zoom form contents.");
    GHUI::BulletText("While inputing text:\n");
    GHUI::Indent();
    GHUI::BulletText("CTRL+Left/Right to word jump.");
    GHUI::BulletText("CTRL+A or double-click to select all.");
    GHUI::BulletText("CTRL+X/C/V to use clipboard cut/copy/paste.");
    GHUI::BulletText("CTRL+Z,CTRL+Y to undo/redo.");
    GHUI::BulletText("ESCAPE to revert.");
    GHUI::Unindent();
    GHUI::BulletText("With keyboard navigation enabled:");
    GHUI::Indent();
    GHUI::BulletText("Arrow keys to navigate.");
    GHUI::BulletText("Space to activate a widget.");
    GHUI::BulletText("Return to input text into a widget.");
    GHUI::BulletText("Escape to deactivate a widget, close popup, exit child form.");
    GHUI::BulletText("Alt to jump to the menu layer of a form.");
    GHUI::Unindent();
}

//-----------------------------------------------------------------------------
// [SECTION] Example App: Main Menu Bar / ShowExampleAppMainMenuBar()
//-----------------------------------------------------------------------------
// - ShowExampleAppMainMenuBar()
// - ShowExampleMenuFile()
//-----------------------------------------------------------------------------

// Demonstrate creating a "main" fullscreen menu bar and populating it.
// Note the difference between BeginMainMenuBar() and BeginMenuBar():
// - BeginMenuBar() = menu-bar inside current form (which needs the GHUIFormFlags_MenuBar flag!)
// - BeginMainMenuBar() = helper to create menu-bar-sized form at the top of the main viewport + call BeginMenuBar() into it.
static void ShowExampleAppMainMenuBar()
{
    if (GHUI::BeginMainMenuBar())
    {
        if (GHUI::BeginMenu("File"))
        {
            ShowExampleMenuFile();
            GHUI::EndMenu();
        }
        if (GHUI::BeginMenu("Edit"))
        {
            if (GHUI::MenuItem("Undo", "CTRL+Z")) {}
            if (GHUI::MenuItem("Redo", "CTRL+Y", false, false)) {}  // Disabled item
            GHUI::Separator();
            if (GHUI::MenuItem("Cut", "CTRL+X")) {}
            if (GHUI::MenuItem("Copy", "CTRL+C")) {}
            if (GHUI::MenuItem("Paste", "CTRL+V")) {}
            GHUI::EndMenu();
        }
        GHUI::EndMainMenuBar();
    }
}

// Note that shortcuts are currently provided for display only
// (future version will add explicit flags to BeginMenu() to request processing shortcuts)
static void ShowExampleMenuFile()
{
    GHUI_DEMO_MARKER("Examples/Menu");
    GHUI::MenuItem("(demo menu)", NULL, false, false);
    if (GHUI::MenuItem("New")) {}
    if (GHUI::MenuItem("Open", "Ctrl+O")) {}
    if (GHUI::BeginMenu("Open Recent"))
    {
        GHUI::MenuItem("fish_hat.c");
        GHUI::MenuItem("fish_hat.inl");
        GHUI::MenuItem("fish_hat.h");
        if (GHUI::BeginMenu("More.."))
        {
            GHUI::MenuItem("Hello");
            GHUI::MenuItem("Sailor");
            if (GHUI::BeginMenu("Recurse.."))
            {
                ShowExampleMenuFile();
                GHUI::EndMenu();
            }
            GHUI::EndMenu();
        }
        GHUI::EndMenu();
    }
    if (GHUI::MenuItem("Save", "Ctrl+S")) {}
    if (GHUI::MenuItem("Save As..")) {}

    GHUI::Separator();
    GHUI_DEMO_MARKER("Examples/Menu/Options");
    if (GHUI::BeginMenu("Options"))
    {
        static bool enabled = true;
        GHUI::MenuItem("Enabled", "", &enabled);
        GHUI::BeginChild("child", GHVec2(0, 60), GHUIChildFlags_Border);
        for (int i = 0; i < 10; i++)
            GHUI::Text("Scrolling Text %d", i);
        GHUI::EndChild();
        static float f = 0.5f;
        static int n = 0;
        GHUI::SliderFloat("Value", &f, 0.0f, 1.0f);
        GHUI::InputFloat("Input", &f, 0.1f);
        GHUI::Combo("Combo", &n, "Yes\0No\0Maybe\0\0");
        GHUI::EndMenu();
    }

    GHUI_DEMO_MARKER("Examples/Menu/Colors");
    if (GHUI::BeginMenu("Colors"))
    {
        float sz = GHUI::GetTextLineHeight();
        for (int i = 0; i < GHUICol_COUNT; i++)
        {
            const char* name = GHUI::GetStyleColorName((GHUICol)i);
            GHVec2 p = GHUI::GetCursorScreenPos();
            GHUI::GetFormDrawList()->AddRectFilled(p, GHVec2(p.x + sz, p.y + sz), GHUI::GetColorU32((GHUICol)i));
            GHUI::Dummy(GHVec2(sz, sz));
            GHUI::SameLine();
            GHUI::MenuItem(name);
        }
        GHUI::EndMenu();
    }

    // Here we demonstrate appending again to the "Options" menu (which we already created above)
    // Of course in this demo it is a little bit silly that this function calls BeginMenu("Options") twice.
    // In a real code-base using it would make senses to use this feature from very different code locations.
    if (GHUI::BeginMenu("Options")) // <-- Append!
    {
        GHUI_DEMO_MARKER("Examples/Menu/Append to an existing menu");
        static bool b = true;
        GHUI::Checkbox("SomeOption", &b);
        GHUI::EndMenu();
    }

    if (GHUI::BeginMenu("Disabled", false)) // Disabled
    {
        GH_ASSERT(0);
    }
    if (GHUI::MenuItem("Checked", NULL, true)) {}
    GHUI::Separator();
    if (GHUI::MenuItem("Quit", "Alt+F4")) {}
}

//-----------------------------------------------------------------------------
// [SECTION] Example App: Debug Console / ShowExampleAppConsole()
//-----------------------------------------------------------------------------

// Demonstrate creating a simple console form, with scrolling, filtering, completion and history.
// For the console example, we are using a more C++ like approach of declaring a class to hold both data and functions.
struct ExampleAppConsole
{
    char                  InputBuf[256];
    GHVector<char*>       Items;
    GHVector<const char*> Commands;
    GHVector<char*>       History;
    int                   HistoryPos;    // -1: new line, 0..History.Size-1 browsing history.
    GHUITextFilter       Filter;
    bool                  AutoScroll;
    bool                  ScrollToBottom;

    ExampleAppConsole()
    {
        GHUI_DEMO_MARKER("Examples/Console");
        ClearLog();
        memset(InputBuf, 0, sizeof(InputBuf));
        HistoryPos = -1;

        // "CLASSIFY" is here to provide the test case where "C"+[tab] completes to "CL" and display multiple matches.
        Commands.push_back("HELP");
        Commands.push_back("HISTORY");
        Commands.push_back("CLEAR");
        Commands.push_back("CLASSIFY");
        AutoScroll = true;
        ScrollToBottom = false;
        AddLog("Welcome to GHUI!");
    }
    ~ExampleAppConsole()
    {
        ClearLog();
        for (int i = 0; i < History.Size; i++)
            free(History[i]);
    }

    // Portable helpers
    static int   Stricmp(const char* s1, const char* s2)         { int d; while ((d = toupper(*s2) - toupper(*s1)) == 0 && *s1) { s1++; s2++; } return d; }
    static int   Strnicmp(const char* s1, const char* s2, int n) { int d = 0; while (n > 0 && (d = toupper(*s2) - toupper(*s1)) == 0 && *s1) { s1++; s2++; n--; } return d; }
    static char* Strdup(const char* s)                           { GH_ASSERT(s); size_t len = strlen(s) + 1; void* buf = malloc(len); GH_ASSERT(buf); return (char*)memcpy(buf, (const void*)s, len); }
    static void  Strtrim(char* s)                                { char* str_end = s + strlen(s); while (str_end > s && str_end[-1] == ' ') str_end--; *str_end = 0; }

    void    ClearLog()
    {
        for (int i = 0; i < Items.Size; i++)
            free(Items[i]);
        Items.clear();
    }

    void    AddLog(const char* fmt, ...) GH_FMTARGS(2)
    {
        // FIXME-OPT
        char buf[1024];
        va_list args;
        va_start(args, fmt);
        vsnprintf(buf, GH_ARRAYSIZE(buf), fmt, args);
        buf[GH_ARRAYSIZE(buf)-1] = 0;
        va_end(args);
        Items.push_back(Strdup(buf));
    }

    void    Draw(const char* title, bool* p_open)
    {
        GHUI::SetNextFormSize(GHVec2(520, 600), GHUICond_FirstUseEver);
        if (!GHUI::Begin(title, p_open))
        {
            GHUI::End();
            return;
        }

        // As a specific feature guaranteed by the library, after calling Begin() the last Item represent the title bar.
        // So e.g. IsItemHovered() will return true when hovering the title bar.
        // Here we create a context menu only available from the title bar.
        if (GHUI::BeginPopupContextItem())
        {
            if (GHUI::MenuItem("Close Console"))
                *p_open = false;
            GHUI::EndPopup();
        }

        GHUI::TextWrapped(
            "This example implements a console with basic coloring, completion (TAB key) and history (Up/Down keys). A more elaborate "
            "implementation may want to store entries along with extra data such as timestamp, emitter, etc.");
        GHUI::TextWrapped("Enter 'HELP' for help.");

        // TODO: display items starting from the bottom

        if (GHUI::SmallButton("Add Debug Text"))  { AddLog("%d some text", Items.Size); AddLog("some more text"); AddLog("display very important message here!"); }
        GHUI::SameLine();
        if (GHUI::SmallButton("Add Debug Error")) { AddLog("[error] something went wrong"); }
        GHUI::SameLine();
        if (GHUI::SmallButton("Clear"))           { ClearLog(); }
        GHUI::SameLine();
        bool copy_to_clipboard = GHUI::SmallButton("Copy");
        //static float t = 0.0f; if (GHUI::GetTime() - t > 0.02f) { t = GHUI::GetTime(); AddLog("Spam %f", t); }

        GHUI::Separator();

        // Options menu
        if (GHUI::BeginPopup("Options"))
        {
            GHUI::Checkbox("Auto-scroll", &AutoScroll);
            GHUI::EndPopup();
        }

        // Options, Filter
        if (GHUI::Button("Options"))
            GHUI::OpenPopup("Options");
        GHUI::SameLine();
        Filter.Draw("Filter (\"incl,-excl\") (\"error\")", 180);
        GHUI::Separator();

        // Reserve enough left-over height for 1 separator + 1 input text
        const float footer_height_to_reserve = GHUI::GetStyle().ItemSpacing.y + GHUI::GetFrameHeightWithSpacing();
        if (GHUI::BeginChild("ScrollingRegion", GHVec2(0, -footer_height_to_reserve), GHUIChildFlags_None, GHUIFormFlags_HorizontalScrollbar))
        {
            if (GHUI::BeginPopupContextForm())
            {
                if (GHUI::Selectable("Clear")) ClearLog();
                GHUI::EndPopup();
            }

            // Display every line as a separate entry so we can change their color or add custom widgets.
            // If you only want raw text you can use GHUI::TextUnformatted(log.begin(), log.end());
            // NB- if you have thousands of entries this approach may be too inefficient and may require user-side clipping
            // to only process visible items. The clipper will automatically measure the height of your first item and then
            // "seek" to display only items in the visible area.
            // To use the clipper we can replace your standard loop:
            //      for (int i = 0; i < Items.Size; i++)
            //   With:
            //      GHUIListClipper clipper;
            //      clipper.Begin(Items.Size);
            //      while (clipper.Step())
            //         for (int i = clipper.DisplayStart; i < clipper.DisplayEnd; i++)
            // - That your items are evenly spaced (same height)
            // - That you have cheap random access to your elements (you can access them given their index,
            //   without processing all the ones before)
            // You cannot this code as-is if a filter is active because it breaks the 'cheap random-access' property.
            // We would need random-access on the post-filtered list.
            // A typical application wanting coarse clipping and filtering may want to pre-compute an array of indices
            // or offsets of items that passed the filtering test, recomputing this array when user changes the filter,
            // and appending newly elements as they are inserted. This is left as a task to the user until we can manage
            // to improve this example code!
            // If your items are of variable height:
            // - Split them into same height items would be simpler and facilitate random-seeking into your list.
            // - Consider using manual call to IsRectVisible() and skipping extraneous decoration from your items.
            GHUI::PushStyleVar(GHUIStyleVar_ItemSpacing, GHVec2(4, 1)); // Tighten spacing
            if (copy_to_clipboard)
                GHUI::LogToClipboard();
            for (const char* item : Items)
            {
                if (!Filter.PassFilter(item))
                    continue;

                // Normally you would store more information in your item than just a string.
                // (e.g. make Items[] an array of structure, store color/type etc.)
                GHVec4 color;
                bool has_color = false;
                if (strstr(item, "[error]")) { color = GHVec4(1.0f, 0.4f, 0.4f, 1.0f); has_color = true; }
                else if (strncmp(item, "# ", 2) == 0) { color = GHVec4(1.0f, 0.8f, 0.6f, 1.0f); has_color = true; }
                if (has_color)
                    GHUI::PushStyleColor(GHUICol_Text, color);
                GHUI::TextUnformatted(item);
                if (has_color)
                    GHUI::PopStyleColor();
            }
            if (copy_to_clipboard)
                GHUI::LogFinish();

            // Keep up at the bottom of the scroll region if we were already at the bottom at the beginning of the frame.
            // Using a scrollbar or mouse-wheel will take away from the bottom edge.
            if (ScrollToBottom || (AutoScroll && GHUI::GetScrollY() >= GHUI::GetScrollMaxY()))
                GHUI::SetScrollHereY(1.0f);
            ScrollToBottom = false;

            GHUI::PopStyleVar();
        }
        GHUI::EndChild();
        GHUI::Separator();

        // Command-line
        bool reclaim_focus = false;
        GHUIInputTextFlags input_text_flags = GHUIInputTextFlags_EnterReturnsTrue | GHUIInputTextFlags_EscapeClearsAll | GHUIInputTextFlags_CallbackCompletion | GHUIInputTextFlags_CallbackHistory;
        if (GHUI::InputText("Input", InputBuf, GH_ARRAYSIZE(InputBuf), input_text_flags, &TextEditCallbackStub, (void*)this))
        {
            char* s = InputBuf;
            Strtrim(s);
            if (s[0])
                ExecCommand(s);
            strcpy(s, "");
            reclaim_focus = true;
        }

        // Auto-focus on form apparition
        GHUI::SetItemDefaultFocus();
        if (reclaim_focus)
            GHUI::SetKeyboardFocusHere(-1); // Auto focus previous widget

        GHUI::End();
    }

    void    ExecCommand(const char* command_line)
    {
        AddLog("# %s\n", command_line);

        // Insert into history. First find match and delete it so it can be pushed to the back.
        // This isn't trying to be smart or optimal.
        HistoryPos = -1;
        for (int i = History.Size - 1; i >= 0; i--)
            if (Stricmp(History[i], command_line) == 0)
            {
                free(History[i]);
                History.erase(History.begin() + i);
                break;
            }
        History.push_back(Strdup(command_line));

        // Process command
        if (Stricmp(command_line, "CLEAR") == 0)
        {
            ClearLog();
        }
        else if (Stricmp(command_line, "HELP") == 0)
        {
            AddLog("Commands:");
            for (int i = 0; i < Commands.Size; i++)
                AddLog("- %s", Commands[i]);
        }
        else if (Stricmp(command_line, "HISTORY") == 0)
        {
            int first = History.Size - 10;
            for (int i = first > 0 ? first : 0; i < History.Size; i++)
                AddLog("%3d: %s\n", i, History[i]);
        }
        else
        {
            AddLog("Unknown command: '%s'\n", command_line);
        }

        // On command input, we scroll to bottom even if AutoScroll==false
        ScrollToBottom = true;
    }

    // In C++11 you'd be better off using lambdas for this sort of forwarding callbacks
    static int TextEditCallbackStub(GHUIInputTextCallbackData* data)
    {
        ExampleAppConsole* console = (ExampleAppConsole*)data->UserData;
        return console->TextEditCallback(data);
    }

    int     TextEditCallback(GHUIInputTextCallbackData* data)
    {
        //AddLog("cursor: %d, selection: %d-%d", data->CursorPos, data->SelectionStart, data->SelectionEnd);
        switch (data->EventFlag)
        {
        case GHUIInputTextFlags_CallbackCompletion:
            {
                // Example of TEXT COMPLETION

                // Locate beginning of current word
                const char* word_end = data->Buf + data->CursorPos;
                const char* word_start = word_end;
                while (word_start > data->Buf)
                {
                    const char c = word_start[-1];
                    if (c == ' ' || c == '\t' || c == ',' || c == ';')
                        break;
                    word_start--;
                }

                // Build a list of candidates
                GHVector<const char*> candidates;
                for (int i = 0; i < Commands.Size; i++)
                    if (Strnicmp(Commands[i], word_start, (int)(word_end - word_start)) == 0)
                        candidates.push_back(Commands[i]);

                if (candidates.Size == 0)
                {
                    // No match
                    AddLog("No match for \"%.*s\"!\n", (int)(word_end - word_start), word_start);
                }
                else if (candidates.Size == 1)
                {
                    // Single match. Delete the beginning of the word and replace it entirely so we've got nice casing.
                    data->DeleteChars((int)(word_start - data->Buf), (int)(word_end - word_start));
                    data->InsertChars(data->CursorPos, candidates[0]);
                    data->InsertChars(data->CursorPos, " ");
                }
                else
                {
                    // Multiple matches. Complete as much as we can..
                    // So inputing "C"+Tab will complete to "CL" then display "CLEAR" and "CLASSIFY" as matches.
                    int match_len = (int)(word_end - word_start);
                    for (;;)
                    {
                        int c = 0;
                        bool all_candidates_matches = true;
                        for (int i = 0; i < candidates.Size && all_candidates_matches; i++)
                            if (i == 0)
                                c = toupper(candidates[i][match_len]);
                            else if (c == 0 || c != toupper(candidates[i][match_len]))
                                all_candidates_matches = false;
                        if (!all_candidates_matches)
                            break;
                        match_len++;
                    }

                    if (match_len > 0)
                    {
                        data->DeleteChars((int)(word_start - data->Buf), (int)(word_end - word_start));
                        data->InsertChars(data->CursorPos, candidates[0], candidates[0] + match_len);
                    }

                    // List matches
                    AddLog("Possible matches:\n");
                    for (int i = 0; i < candidates.Size; i++)
                        AddLog("- %s\n", candidates[i]);
                }

                break;
            }
        case GHUIInputTextFlags_CallbackHistory:
            {
                // Example of HISTORY
                const int prev_history_pos = HistoryPos;
                if (data->EventKey == GHUIKey_UpArrow)
                {
                    if (HistoryPos == -1)
                        HistoryPos = History.Size - 1;
                    else if (HistoryPos > 0)
                        HistoryPos--;
                }
                else if (data->EventKey == GHUIKey_DownArrow)
                {
                    if (HistoryPos != -1)
                        if (++HistoryPos >= History.Size)
                            HistoryPos = -1;
                }

                // A better implementation would preserve the data on the current input line along with cursor position.
                if (prev_history_pos != HistoryPos)
                {
                    const char* history_str = (HistoryPos >= 0) ? History[HistoryPos] : "";
                    data->DeleteChars(0, data->BufTextLen);
                    data->InsertChars(0, history_str);
                }
            }
        }
        return 0;
    }
};

static void ShowExampleAppConsole(bool* p_open)
{
    static ExampleAppConsole console;
    console.Draw("Example: Console", p_open);
}

//-----------------------------------------------------------------------------
// [SECTION] Example App: Debug Log / ShowExampleAppLog()
//-----------------------------------------------------------------------------

// Usage:
//  static ExampleAppLog my_log;
//  my_log.AddLog("Hello %d world\n", 123);
//  my_log.Draw("title");
struct ExampleAppLog
{
    GHUITextBuffer     Buf;
    GHUITextFilter     Filter;
    GHVector<int>       LineOffsets; // Index to lines offset. We maintain this with AddLog() calls.
    bool                AutoScroll;  // Keep scrolling if already at the bottom.

    ExampleAppLog()
    {
        AutoScroll = true;
        Clear();
    }

    void    Clear()
    {
        Buf.clear();
        LineOffsets.clear();
        LineOffsets.push_back(0);
    }

    void    AddLog(const char* fmt, ...) GH_FMTARGS(2)
    {
        int old_size = Buf.size();
        va_list args;
        va_start(args, fmt);
        Buf.appendfv(fmt, args);
        va_end(args);
        for (int new_size = Buf.size(); old_size < new_size; old_size++)
            if (Buf[old_size] == '\n')
                LineOffsets.push_back(old_size + 1);
    }

    void    Draw(const char* title, bool* p_open = NULL)
    {
        if (!GHUI::Begin(title, p_open))
        {
            GHUI::End();
            return;
        }

        // Options menu
        if (GHUI::BeginPopup("Options"))
        {
            GHUI::Checkbox("Auto-scroll", &AutoScroll);
            GHUI::EndPopup();
        }

        // Main form
        if (GHUI::Button("Options"))
            GHUI::OpenPopup("Options");
        GHUI::SameLine();
        bool clear = GHUI::Button("Clear");
        GHUI::SameLine();
        bool copy = GHUI::Button("Copy");
        GHUI::SameLine();
        Filter.Draw("Filter", -100.0f);

        GHUI::Separator();

        if (GHUI::BeginChild("scrolling", GHVec2(0, 0), GHUIChildFlags_None, GHUIFormFlags_HorizontalScrollbar))
        {
            if (clear)
                Clear();
            if (copy)
                GHUI::LogToClipboard();

            GHUI::PushStyleVar(GHUIStyleVar_ItemSpacing, GHVec2(0, 0));
            const char* buf = Buf.begin();
            const char* buf_end = Buf.end();
            if (Filter.IsActive())
            {
                // In this example we don't use the clipper when Filter is enabled.
                // This is because we don't have random access to the result of our filter.
                // A real application processing logs with ten of thousands of entries may want to store the result of
                // search/filter.. especially if the filtering function is not trivial (e.g. reg-exp).
                for (int line_no = 0; line_no < LineOffsets.Size; line_no++)
                {
                    const char* line_start = buf + LineOffsets[line_no];
                    const char* line_end = (line_no + 1 < LineOffsets.Size) ? (buf + LineOffsets[line_no + 1] - 1) : buf_end;
                    if (Filter.PassFilter(line_start, line_end))
                        GHUI::TextUnformatted(line_start, line_end);
                }
            }
            else
            {
                // The simplest and easy way to display the entire buffer:
                //   GHUI::TextUnformatted(buf_begin, buf_end);
                // And it'll just work. TextUnformatted() has specialization for large blob of text and will fast-forward
                // to skip non-visible lines. Here we instead demonstrate using the clipper to only process lines that are
                // within the visible area.
                // If you have tens of thousands of items and their processing cost is non-negligible, coarse clipping them
                // on your side is recommended. Using GHUIListClipper requires
                // - A) random access into your data
                // - B) items all being the  same height,
                // both of which we can handle since we have an array pointing to the beginning of each line of text.
                // When using the filter (in the block of code above) we don't have random access into the data to display
                // anymore, which is why we don't use the clipper. Storing or skimming through the search result would make
                // it possible (and would be recommended if you want to search through tens of thousands of entries).
                GHUIListClipper clipper;
                clipper.Begin(LineOffsets.Size);
                while (clipper.Step())
                {
                    for (int line_no = clipper.DisplayStart; line_no < clipper.DisplayEnd; line_no++)
                    {
                        const char* line_start = buf + LineOffsets[line_no];
                        const char* line_end = (line_no + 1 < LineOffsets.Size) ? (buf + LineOffsets[line_no + 1] - 1) : buf_end;
                        GHUI::TextUnformatted(line_start, line_end);
                    }
                }
                clipper.End();
            }
            GHUI::PopStyleVar();

            // Keep up at the bottom of the scroll region if we were already at the bottom at the beginning of the frame.
            // Using a scrollbar or mouse-wheel will take away from the bottom edge.
            if (AutoScroll && GHUI::GetScrollY() >= GHUI::GetScrollMaxY())
                GHUI::SetScrollHereY(1.0f);
        }
        GHUI::EndChild();
        GHUI::End();
    }
};

// Demonstrate creating a simple log form with basic filtering.
static void ShowExampleAppLog(bool* p_open)
{
    static ExampleAppLog log;

    // For the demo: add a debug button _BEFORE_ the normal log form contents
    // We take advantage of a rarely used feature: multiple calls to Begin()/End() are appending to the _same_ form.
    // Most of the contents of the form will be added by the log.Draw() call.
    GHUI::SetNextFormSize(GHVec2(500, 400), GHUICond_FirstUseEver);
    GHUI::Begin("Example: Log", p_open);
    GHUI_DEMO_MARKER("Examples/Log");
    if (GHUI::SmallButton("[Debug] Add 5 entries"))
    {
        static int counter = 0;
        const char* categories[3] = { "info", "warn", "error" };
        const char* words[] = { "Bumfuzzled", "Cattywampus", "Snickersnee", "Abibliophobia", "Absquatulate", "Nincompoop", "Pauciloquent" };
        for (int n = 0; n < 5; n++)
        {
            const char* category = categories[counter % GH_ARRAYSIZE(categories)];
            const char* word = words[counter % GH_ARRAYSIZE(words)];
            log.AddLog("[%05d] [%s] Hello, current time is %.1f, here's a word: '%s'\n",
                GHUI::GetFrameCount(), category, GHUI::GetTime(), word);
            counter++;
        }
    }
    GHUI::End();

    // Actually call in the regular Log helper (which will Begin() into the same form as we just did)
    log.Draw("Example: Log", p_open);
}

//-----------------------------------------------------------------------------
// [SECTION] Example App: Simple Layout / ShowExampleAppLayout()
//-----------------------------------------------------------------------------

// Demonstrate create a form with multiple child forms.
static void ShowExampleAppLayout(bool* p_open)
{
    GHUI::SetNextFormSize(GHVec2(500, 440), GHUICond_FirstUseEver);
    if (GHUI::Begin("Example: Simple layout", p_open, GHUIFormFlags_MenuBar))
    {
        GHUI_DEMO_MARKER("Examples/Simple layout");
        if (GHUI::BeginMenuBar())
        {
            if (GHUI::BeginMenu("File"))
            {
                if (GHUI::MenuItem("Close", "Ctrl+W")) { *p_open = false; }
                GHUI::EndMenu();
            }
            GHUI::EndMenuBar();
        }

        // Left
        static int selected = 0;
        {
            GHUI::BeginChild("left pane", GHVec2(150, 0), GHUIChildFlags_Border | GHUIChildFlags_ResizeX);
            for (int i = 0; i < 100; i++)
            {
                // FIXME: Good candidate to use GHUISelectableFlags_SelectOnNav
                char label[128];
                sprintf(label, "MyObject %d", i);
                if (GHUI::Selectable(label, selected == i))
                    selected = i;
            }
            GHUI::EndChild();
        }
        GHUI::SameLine();

        // Right
        {
            GHUI::BeginGroup();
            GHUI::BeginChild("item view", GHVec2(0, -GHUI::GetFrameHeightWithSpacing())); // Leave room for 1 line below us
            GHUI::Text("MyObject: %d", selected);
            GHUI::Separator();
            if (GHUI::BeginTabBar("##Tabs", GHUITabBarFlags_None))
            {
                if (GHUI::BeginTabItem("Description"))
                {
                    GHUI::TextWrapped("Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. ");
                    GHUI::EndTabItem();
                }
                if (GHUI::BeginTabItem("Details"))
                {
                    GHUI::Text("ID: 0123456789");
                    GHUI::EndTabItem();
                }
                GHUI::EndTabBar();
            }
            GHUI::EndChild();
            if (GHUI::Button("Revert")) {}
            GHUI::SameLine();
            if (GHUI::Button("Save")) {}
            GHUI::EndGroup();
        }
    }
    GHUI::End();
}

//-----------------------------------------------------------------------------
// [SECTION] Example App: Property Editor / ShowExampleAppPropertyEditor()
//-----------------------------------------------------------------------------

static void ShowPlaceholderObject(const char* prefix, int uid)
{
    // Use object uid as identifier. Most commonly you could also use the object pointer as a base ID.
    GHUI::PushID(uid);

    // Text and Tree nodes are less high than framed widgets, using AlignTextToFramePadding() we add vertical spacing to make the tree lines equal high.
    GHUI::TableNextRow();
    GHUI::TableSetColumnIndex(0);
    GHUI::AlignTextToFramePadding();
    bool node_open = GHUI::TreeNode("Object", "%s_%u", prefix, uid);
    GHUI::TableSetColumnIndex(1);
    GHUI::Text("my sailor is rich");

    if (node_open)
    {
        static float placeholder_members[8] = { 0.0f, 0.0f, 1.0f, 3.1416f, 100.0f, 999.0f };
        for (int i = 0; i < 8; i++)
        {
            GHUI::PushID(i); // Use field index as identifier.
            if (i < 2)
            {
                ShowPlaceholderObject("Child", 424242);
            }
            else
            {
                // Here we use a TreeNode to highlight on hover (we could use e.g. Selectable as well)
                GHUI::TableNextRow();
                GHUI::TableSetColumnIndex(0);
                GHUI::AlignTextToFramePadding();
                GHUITreeNodeFlags flags = GHUITreeNodeFlags_Leaf | GHUITreeNodeFlags_NoTreePushOnOpen | GHUITreeNodeFlags_Bullet;
                GHUI::TreeNodeEx("Field", flags, "Field_%d", i);

                GHUI::TableSetColumnIndex(1);
                GHUI::SetNextItemWidth(-FLT_MIN);
                if (i >= 5)
                    GHUI::InputFloat("##value", &placeholder_members[i], 1.0f);
                else
                    GHUI::DragFloat("##value", &placeholder_members[i], 0.01f);
                GHUI::NextColumn();
            }
            GHUI::PopID();
        }
        GHUI::TreePop();
    }
    GHUI::PopID();
}

// Demonstrate create a simple property editor.
// This demo is a bit lackluster nowadays, would be nice to improve.
static void ShowExampleAppPropertyEditor(bool* p_open)
{
    GHUI::SetNextFormSize(GHVec2(430, 450), GHUICond_FirstUseEver);
    if (!GHUI::Begin("Example: Property editor", p_open))
    {
        GHUI::End();
        return;
    }

    GHUI_DEMO_MARKER("Examples/Property Editor");
    HelpMarker(
        "This example shows how you may implement a property editor using two columns.\n"
        "All objects/fields data are dummies here.\n");

    GHUI::PushStyleVar(GHUIStyleVar_FramePadding, GHVec2(2, 2));
    if (GHUI::BeginTable("##split", 2, GHUITableFlags_BordersOuter | GHUITableFlags_Resizable | GHUITableFlags_ScrollY))
    {
        GHUI::TableSetupScrollFreeze(0, 1);
        GHUI::TableSetupColumn("Object");
        GHUI::TableSetupColumn("Contents");
        GHUI::TableHeadersRow();

        // Iterate placeholder objects (all the same data)
        for (int obj_i = 0; obj_i < 4; obj_i++)
            ShowPlaceholderObject("Object", obj_i);

        GHUI::EndTable();
    }
    GHUI::PopStyleVar();
    GHUI::End();
}

//-----------------------------------------------------------------------------
// [SECTION] Example App: Long Text / ShowExampleAppLongText()
//-----------------------------------------------------------------------------

// Demonstrate/test rendering huge amount of text, and the incidence of clipping.
static void ShowExampleAppLongText(bool* p_open)
{
    GHUI::SetNextFormSize(GHVec2(520, 600), GHUICond_FirstUseEver);
    if (!GHUI::Begin("Example: Long text display", p_open))
    {
        GHUI::End();
        return;
    }
    GHUI_DEMO_MARKER("Examples/Long text display");

    static int test_type = 0;
    static GHUITextBuffer log;
    static int lines = 0;
    GHUI::Text("Printing unusually long amount of text.");
    GHUI::Combo("Test type", &test_type,
        "Single call to TextUnformatted()\0"
        "Multiple calls to Text(), clipped\0"
        "Multiple calls to Text(), not clipped (slow)\0");
    GHUI::Text("Buffer contents: %d lines, %d bytes", lines, log.size());
    if (GHUI::Button("Clear")) { log.clear(); lines = 0; }
    GHUI::SameLine();
    if (GHUI::Button("Add 1000 lines"))
    {
        for (int i = 0; i < 1000; i++)
            log.appendf("%i The quick brown fox jumps over the lazy dog\n", lines + i);
        lines += 1000;
    }
    GHUI::BeginChild("Log");
    switch (test_type)
    {
    case 0:
        // Single call to TextUnformatted() with a big buffer
        GHUI::TextUnformatted(log.begin(), log.end());
        break;
    case 1:
        {
            // Multiple calls to Text(), manually coarsely clipped - demonstrate how to use the GHUIListClipper helper.
            GHUI::PushStyleVar(GHUIStyleVar_ItemSpacing, GHVec2(0, 0));
            GHUIListClipper clipper;
            clipper.Begin(lines);
            while (clipper.Step())
                for (int i = clipper.DisplayStart; i < clipper.DisplayEnd; i++)
                    GHUI::Text("%i The quick brown fox jumps over the lazy dog", i);
            GHUI::PopStyleVar();
            break;
        }
    case 2:
        // Multiple calls to Text(), not clipped (slow)
        GHUI::PushStyleVar(GHUIStyleVar_ItemSpacing, GHVec2(0, 0));
        for (int i = 0; i < lines; i++)
            GHUI::Text("%i The quick brown fox jumps over the lazy dog", i);
        GHUI::PopStyleVar();
        break;
    }
    GHUI::EndChild();
    GHUI::End();
}

//-----------------------------------------------------------------------------
// [SECTION] Example App: Auto Resize / ShowExampleAppAutoResize()
//-----------------------------------------------------------------------------

// Demonstrate creating a form which gets auto-resized according to its content.
static void ShowExampleAppAutoResize(bool* p_open)
{
    if (!GHUI::Begin("Example: Auto-resizing form", p_open, GHUIFormFlags_AlwaysAutoResize))
    {
        GHUI::End();
        return;
    }
    GHUI_DEMO_MARKER("Examples/Auto-resizing form");

    static int lines = 10;
    GHUI::TextUnformatted(
        "Form will resize every-frame to the size of its content.\n"
        "Note that you probably don't want to query the form size to\n"
        "output your content because that would create a feedback loop.");
    GHUI::SliderInt("Number of lines", &lines, 1, 20);
    for (int i = 0; i < lines; i++)
        GHUI::Text("%*sThis is line %d", i * 4, "", i); // Pad with space to extend size horizontally
    GHUI::End();
}

//-----------------------------------------------------------------------------
// [SECTION] Example App: Constrained Resize / ShowExampleAppConstrainedResize()
//-----------------------------------------------------------------------------

// Demonstrate creating a form with custom resize constraints.
// Note that size constraints currently don't work on a docked form (when in 'docking' branch)
static void ShowExampleAppConstrainedResize(bool* p_open)
{
    struct CustomConstraints
    {
        // Helper functions to demonstrate programmatic constraints
        // FIXME: This doesn't take account of decoration size (e.g. title bar), library should make this easier.
        // FIXME: None of the three demos works consistently when resizing from borders.
        static void AspectRatio(GHUISizeCallbackData* data)
        {
            float aspect_ratio = *(float*)data->UserData;
            data->DesiredSize.y = (float)(int)(data->DesiredSize.x / aspect_ratio);
        }
        static void Square(GHUISizeCallbackData* data)
        {
            data->DesiredSize.x = data->DesiredSize.y = GH_MAX(data->DesiredSize.x, data->DesiredSize.y);
        }
        static void Step(GHUISizeCallbackData* data)
        {
            float step = *(float*)data->UserData;
            data->DesiredSize = GHVec2((int)(data->DesiredSize.x / step + 0.5f) * step, (int)(data->DesiredSize.y / step + 0.5f) * step);
        }
    };

    const char* test_desc[] =
    {
        "Between 100x100 and 500x500",
        "At least 100x100",
        "Resize vertical + lock current width",
        "Resize horizontal + lock current height",
        "Width Between 400 and 500",
        "Height at least 400",
        "Custom: Aspect Ratio 16:9",
        "Custom: Always Square",
        "Custom: Fixed Steps (100)",
    };

    // Options
    static bool auto_resize = false;
    static bool form_padding = true;
    static int type = 6; // Aspect Ratio
    static int display_lines = 10;

    // Submit constraint
    float aspect_ratio = 16.0f / 9.0f;
    float fixed_step = 100.0f;
    if (type == 0) GHUI::SetNextFormSizeConstraints(GHVec2(100, 100), GHVec2(500, 500));         // Between 100x100 and 500x500
    if (type == 1) GHUI::SetNextFormSizeConstraints(GHVec2(100, 100), GHVec2(FLT_MAX, FLT_MAX)); // Width > 100, Height > 100
    if (type == 2) GHUI::SetNextFormSizeConstraints(GHVec2(-1, 0),    GHVec2(-1, FLT_MAX));      // Resize vertical + lock current width
    if (type == 3) GHUI::SetNextFormSizeConstraints(GHVec2(0, -1),    GHVec2(FLT_MAX, -1));      // Resize horizontal + lock current height
    if (type == 4) GHUI::SetNextFormSizeConstraints(GHVec2(400, -1),  GHVec2(500, -1));          // Width Between and 400 and 500
    if (type == 5) GHUI::SetNextFormSizeConstraints(GHVec2(-1, 500),  GHVec2(-1, FLT_MAX));      // Height at least 400
    if (type == 6) GHUI::SetNextFormSizeConstraints(GHVec2(0, 0),     GHVec2(FLT_MAX, FLT_MAX), CustomConstraints::AspectRatio, (void*)&aspect_ratio);   // Aspect ratio
    if (type == 7) GHUI::SetNextFormSizeConstraints(GHVec2(0, 0),     GHVec2(FLT_MAX, FLT_MAX), CustomConstraints::Square);                              // Always Square
    if (type == 8) GHUI::SetNextFormSizeConstraints(GHVec2(0, 0),     GHVec2(FLT_MAX, FLT_MAX), CustomConstraints::Step, (void*)&fixed_step);            // Fixed Step

    // Submit form
    if (!form_padding)
        GHUI::PushStyleVar(GHUIStyleVar_FormPadding, GHVec2(0.0f, 0.0f));
    const GHUIFormFlags form_flags = auto_resize ? GHUIFormFlags_AlwaysAutoResize : 0;
    const bool form_open = GHUI::Begin("Example: Constrained Resize", p_open, form_flags);
    if (!form_padding)
        GHUI::PopStyleVar();
    if (form_open)
    {
        GHUI_DEMO_MARKER("Examples/Constrained Resizing form");
        if (GHUI::GetIO().KeyShift)
        {
            // Display a dummy viewport (in your real app you would likely use ImageButton() to display a texture.
            GHVec2 avail_size = GHUI::GetContentRegionAvail();
            GHVec2 pos = GHUI::GetCursorScreenPos();
            GHUI::ColorButton("viewport", GHVec4(0.5f, 0.2f, 0.5f, 1.0f), GHUIColorEditFlags_NoTooltip | GHUIColorEditFlags_NoDragDrop, avail_size);
            GHUI::SetCursorScreenPos(GHVec2(pos.x + 10, pos.y + 10));
            GHUI::Text("%.2f x %.2f", avail_size.x, avail_size.y);
        }
        else
        {
            GHUI::Text("(Hold SHIFT to display a dummy viewport)");
            if (GHUI::Button("Set 200x200")) { GHUI::SetFormSize(GHVec2(200, 200)); } GHUI::SameLine();
            if (GHUI::Button("Set 500x500")) { GHUI::SetFormSize(GHVec2(500, 500)); } GHUI::SameLine();
            if (GHUI::Button("Set 800x200")) { GHUI::SetFormSize(GHVec2(800, 200)); }
            GHUI::SetNextItemWidth(GHUI::GetFontSize() * 20);
            GHUI::Combo("Constraint", &type, test_desc, GH_ARRAYSIZE(test_desc));
            GHUI::SetNextItemWidth(GHUI::GetFontSize() * 20);
            GHUI::DragInt("Lines", &display_lines, 0.2f, 1, 100);
            GHUI::Checkbox("Auto-resize", &auto_resize);
            GHUI::Checkbox("Form padding", &form_padding);
            for (int i = 0; i < display_lines; i++)
                GHUI::Text("%*sHello, sailor! Making this line long enough for the example.", i * 4, "");
        }
    }
    GHUI::End();
}

//-----------------------------------------------------------------------------
// [SECTION] Example App: Simple overlay / ShowExampleAppSimpleOverlay()
//-----------------------------------------------------------------------------

// Demonstrate creating a simple static form with no decoration
// + a context-menu to choose which corner of the screen to use.
static void ShowExampleAppSimpleOverlay(bool* p_open)
{
    static int location = 0;
    GHUIIO& io = GHUI::GetIO();
    GHUIFormFlags form_flags = GHUIFormFlags_NoDecoration | GHUIFormFlags_AlwaysAutoResize | GHUIFormFlags_NoSavedSettings | GHUIFormFlags_NoFocusOnAppearing | GHUIFormFlags_NoNav;
    if (location >= 0)
    {
        const float PAD = 10.0f;
        const GHUIViewport* viewport = GHUI::GetMainViewport();
        GHVec2 work_pos = viewport->WorkPos; // Use work area to avoid menu-bar/task-bar, if any!
        GHVec2 work_size = viewport->WorkSize;
        GHVec2 form_pos, form_pos_pivot;
        form_pos.x = (location & 1) ? (work_pos.x + work_size.x - PAD) : (work_pos.x + PAD);
        form_pos.y = (location & 2) ? (work_pos.y + work_size.y - PAD) : (work_pos.y + PAD);
        form_pos_pivot.x = (location & 1) ? 1.0f : 0.0f;
        form_pos_pivot.y = (location & 2) ? 1.0f : 0.0f;
        GHUI::SetNextFormPos(form_pos, GHUICond_Always, form_pos_pivot);
        form_flags |= GHUIFormFlags_NoMove;
    }
    else if (location == -2)
    {
        // Center form
        GHUI::SetNextFormPos(GHUI::GetMainViewport()->GetCenter(), GHUICond_Always, GHVec2(0.5f, 0.5f));
        form_flags |= GHUIFormFlags_NoMove;
    }
    GHUI::SetNextFormBgAlpha(0.35f); // Transparent background
    if (GHUI::Begin("Example: Simple overlay", p_open, form_flags))
    {
        GHUI_DEMO_MARKER("Examples/Simple Overlay");
        GHUI::Text("Simple overlay\n" "(right-click to change position)");
        GHUI::Separator();
        if (GHUI::IsMousePosValid())
            GHUI::Text("Mouse Position: (%.1f,%.1f)", io.MousePos.x, io.MousePos.y);
        else
            GHUI::Text("Mouse Position: <invalid>");
        if (GHUI::BeginPopupContextForm())
        {
            if (GHUI::MenuItem("Custom",       NULL, location == -1)) location = -1;
            if (GHUI::MenuItem("Center",       NULL, location == -2)) location = -2;
            if (GHUI::MenuItem("Top-left",     NULL, location == 0)) location = 0;
            if (GHUI::MenuItem("Top-right",    NULL, location == 1)) location = 1;
            if (GHUI::MenuItem("Bottom-left",  NULL, location == 2)) location = 2;
            if (GHUI::MenuItem("Bottom-right", NULL, location == 3)) location = 3;
            if (p_open && GHUI::MenuItem("Close")) *p_open = false;
            GHUI::EndPopup();
        }
    }
    GHUI::End();
}

//-----------------------------------------------------------------------------
// [SECTION] Example App: Fullscreen form / ShowExampleAppFullscreen()
//-----------------------------------------------------------------------------

// Demonstrate creating a form covering the entire screen/viewport
static void ShowExampleAppFullscreen(bool* p_open)
{
    static bool use_work_area = true;
    static GHUIFormFlags flags = GHUIFormFlags_NoDecoration | GHUIFormFlags_NoMove | GHUIFormFlags_NoSavedSettings;

    // We demonstrate using the full viewport area or the work area (without menu-bars, task-bars etc.)
    // Based on your use case you may want one or the other.
    const GHUIViewport* viewport = GHUI::GetMainViewport();
    GHUI::SetNextFormPos(use_work_area ? viewport->WorkPos : viewport->Pos);
    GHUI::SetNextFormSize(use_work_area ? viewport->WorkSize : viewport->Size);

    if (GHUI::Begin("Example: Fullscreen form", p_open, flags))
    {
        GHUI::Checkbox("Use work area instead of main area", &use_work_area);
        GHUI::SameLine();
        HelpMarker("Main Area = entire viewport,\nWork Area = entire viewport minus sections used by the main menu bars, task bars etc.\n\nEnable the main-menu bar in Examples menu to see the difference.");

        GHUI::CheckboxFlags("GHUIFormFlags_NoBackground", &flags, GHUIFormFlags_NoBackground);
        GHUI::CheckboxFlags("GHUIFormFlags_NoDecoration", &flags, GHUIFormFlags_NoDecoration);
        GHUI::Indent();
        GHUI::CheckboxFlags("GHUIFormFlags_NoTitleBar", &flags, GHUIFormFlags_NoTitleBar);
        GHUI::CheckboxFlags("GHUIFormFlags_NoMinimization", &flags, GHUIFormFlags_NoMinimization);
        GHUI::CheckboxFlags("GHUIFormFlags_NoScrollbar", &flags, GHUIFormFlags_NoScrollbar);
        GHUI::Unindent();

        if (p_open && GHUI::Button("Close this form"))
            *p_open = false;
    }
    GHUI::End();
}

//-----------------------------------------------------------------------------
// [SECTION] Example App: Manipulating Form Titles / ShowExampleAppFormTitles()
//-----------------------------------------------------------------------------

// Demonstrate the use of "##" and "###" in identifiers to manipulate ID generation.
// This applies to all regular items as well.
// Read FAQ section "How can I have multiple widgets with the same label?" for details.
static void ShowExampleAppFormTitles(bool*)
{
    const GHUIViewport* viewport = GHUI::GetMainViewport();
    const GHVec2 base_pos = viewport->Pos;

    // By default, Forms are uniquely identified by their title.
    // You can use the "##" and "###" markers to manipulate the display/ID.

    // Using "##" to display same title but have unique identifier.
    GHUI::SetNextFormPos(GHVec2(base_pos.x + 100, base_pos.y + 100), GHUICond_FirstUseEver);
    GHUI::Begin("Same title as another form##1");
    GHUI_DEMO_MARKER("Examples/Manipulating form titles");
    GHUI::Text("This is form 1.\nMy title is the same as form 2, but my identifier is unique.");
    GHUI::End();

    GHUI::SetNextFormPos(GHVec2(base_pos.x + 100, base_pos.y + 200), GHUICond_FirstUseEver);
    GHUI::Begin("Same title as another form##2");
    GHUI::Text("This is form 2.\nMy title is the same as form 1, but my identifier is unique.");
    GHUI::End();

    // Using "###" to display a changing title but keep a static identifier "AnimatedTitle"
    char buf[128];
    sprintf(buf, "Animated title %c %d###AnimatedTitle", "|/-\\"[(int)(GHUI::GetTime() / 0.25f) & 3], GHUI::GetFrameCount());
    GHUI::SetNextFormPos(GHVec2(base_pos.x + 100, base_pos.y + 300), GHUICond_FirstUseEver);
    GHUI::Begin(buf);
    GHUI::Text("This form has a changing title.");
    GHUI::End();
}

//-----------------------------------------------------------------------------
// [SECTION] Example App: Custom Rendering using GHDrawList API / ShowExampleAppCustomRendering()
//-----------------------------------------------------------------------------

// Demonstrate using the low-level GHDrawList to draw custom shapes.
static void ShowExampleAppCustomRendering(bool* p_open)
{
    if (!GHUI::Begin("Example: Custom rendering", p_open))
    {
        GHUI::End();
        return;
    }
    GHUI_DEMO_MARKER("Examples/Custom Rendering");

    // Tip: If you do a lot of custom rendering, you probably want to use your own geometrical types and benefit of
    // overloaded operators, etc. Define GH_VEC2_CLASS_EXTRA in ghconfig.h to create implicit conversions between your
    // types and GHVec2/GHVec4. GHUI defines overloaded operators but they are internal to ghui.cpp and not
    // exposed outside (to avoid messing with your types) In this example we are not using the maths operators!

    if (GHUI::BeginTabBar("##TabBar"))
    {
        if (GHUI::BeginTabItem("Primitives"))
        {
            GHUI::PushItemWidth(-GHUI::GetFontSize() * 15);
            GHDrawList* draw_list = GHUI::GetFormDrawList();

            // Draw gradients
            // (note that those are currently exacerbating our sRGB/Linear issues)
            // Calling GHUI::GetColorU32() multiplies the given colors by the current Style Alpha, but you may pass the GH_COL32() directly as well..
            GHUI::Text("Gradients");
            GHVec2 gradient_size = GHVec2(GHUI::CalcItemWidth(), GHUI::GetFrameHeight());
            {
                GHVec2 p0 = GHUI::GetCursorScreenPos();
                GHVec2 p1 = GHVec2(p0.x + gradient_size.x, p0.y + gradient_size.y);
                GHU32 col_a = GHUI::GetColorU32(GH_COL32(0, 0, 0, 255));
                GHU32 col_b = GHUI::GetColorU32(GH_COL32(255, 255, 255, 255));
                draw_list->AddRectFilledMultiColor(p0, p1, col_a, col_b, col_b, col_a);
                GHUI::InvisibleButton("##gradient1", gradient_size);
            }
            {
                GHVec2 p0 = GHUI::GetCursorScreenPos();
                GHVec2 p1 = GHVec2(p0.x + gradient_size.x, p0.y + gradient_size.y);
                GHU32 col_a = GHUI::GetColorU32(GH_COL32(0, 255, 0, 255));
                GHU32 col_b = GHUI::GetColorU32(GH_COL32(255, 0, 0, 255));
                draw_list->AddRectFilledMultiColor(p0, p1, col_a, col_b, col_b, col_a);
                GHUI::InvisibleButton("##gradient2", gradient_size);
            }

            // Draw a bunch of primitives
            GHUI::Text("All primitives");
            static float sz = 36.0f;
            static float thickness = 3.0f;
            static int ngon_sides = 6;
            static bool circle_segments_override = false;
            static int circle_segments_override_v = 12;
            static bool curve_segments_override = false;
            static int curve_segments_override_v = 8;
            static GHVec4 colf = GHVec4(1.0f, 1.0f, 0.4f, 1.0f);
            GHUI::DragFloat("Size", &sz, 0.2f, 2.0f, 100.0f, "%.0f");
            GHUI::DragFloat("Thickness", &thickness, 0.05f, 1.0f, 8.0f, "%.02f");
            GHUI::SliderInt("N-gon sides", &ngon_sides, 3, 12);
            GHUI::Checkbox("##circlesegmentoverride", &circle_segments_override);
            GHUI::SameLine(0.0f, GHUI::GetStyle().ItemInnerSpacing.x);
            circle_segments_override |= GHUI::SliderInt("Circle segments override", &circle_segments_override_v, 3, 40);
            GHUI::Checkbox("##curvessegmentoverride", &curve_segments_override);
            GHUI::SameLine(0.0f, GHUI::GetStyle().ItemInnerSpacing.x);
            curve_segments_override |= GHUI::SliderInt("Curves segments override", &curve_segments_override_v, 3, 40);
            GHUI::ColorEdit4("Color", &colf.x);

            const GHVec2 p = GHUI::GetCursorScreenPos();
            const GHU32 col = GHColor(colf);
            const float spacing = 10.0f;
            const GHDrawFlags corners_tl_br = GHDrawFlags_RoundCornersTopLeft | GHDrawFlags_RoundCornersBottomRight;
            const float rounding = sz / 5.0f;
            const int circle_segments = circle_segments_override ? circle_segments_override_v : 0;
            const int curve_segments = curve_segments_override ? curve_segments_override_v : 0;
            float x = p.x + 4.0f;
            float y = p.y + 4.0f;
            for (int n = 0; n < 2; n++)
            {
                // First line uses a thickness of 1.0f, second line uses the configurable thickness
                float th = (n == 0) ? 1.0f : thickness;
                draw_list->AddNgon(GHVec2(x + sz*0.5f, y + sz*0.5f), sz*0.5f, col, ngon_sides, th);                 x += sz + spacing;  // N-gon
                draw_list->AddCircle(GHVec2(x + sz*0.5f, y + sz*0.5f), sz*0.5f, col, circle_segments, th);          x += sz + spacing;  // Circle
                draw_list->AddEllipse(GHVec2(x + sz*0.5f, y + sz*0.5f), sz*0.5f, sz*0.3f, col, -0.3f, circle_segments, th); x += sz + spacing;	// Ellipse
                draw_list->AddRect(GHVec2(x, y), GHVec2(x + sz, y + sz), col, 0.0f, GHDrawFlags_None, th);          x += sz + spacing;  // Square
                draw_list->AddRect(GHVec2(x, y), GHVec2(x + sz, y + sz), col, rounding, GHDrawFlags_None, th);      x += sz + spacing;  // Square with all rounded corners
                draw_list->AddRect(GHVec2(x, y), GHVec2(x + sz, y + sz), col, rounding, corners_tl_br, th);         x += sz + spacing;  // Square with two rounded corners
                draw_list->AddTriangle(GHVec2(x+sz*0.5f,y), GHVec2(x+sz, y+sz-0.5f), GHVec2(x, y+sz-0.5f), col, th);x += sz + spacing;  // Triangle
                //draw_list->AddTriangle(GHVec2(x+sz*0.2f,y), GHVec2(x, y+sz-0.5f), GHVec2(x+sz*0.4f, y+sz-0.5f), col, th);x+= sz*0.4f + spacing; // Thin triangle
                draw_list->AddLine(GHVec2(x, y), GHVec2(x + sz, y), col, th);                                       x += sz + spacing;  // Horizontal line (note: drawing a filled rectangle will be faster!)
                draw_list->AddLine(GHVec2(x, y), GHVec2(x, y + sz), col, th);                                       x += spacing;       // Vertical line (note: drawing a filled rectangle will be faster!)
                draw_list->AddLine(GHVec2(x, y), GHVec2(x + sz, y + sz), col, th);                                  x += sz + spacing;  // Diagonal line

                // Quadratic Bezier Curve (3 control points)
                GHVec2 cp3[3] = { GHVec2(x, y + sz * 0.6f), GHVec2(x + sz * 0.5f, y - sz * 0.4f), GHVec2(x + sz, y + sz) };
                draw_list->AddBezierQuadratic(cp3[0], cp3[1], cp3[2], col, th, curve_segments); x += sz + spacing;

                // Cubic Bezier Curve (4 control points)
                GHVec2 cp4[4] = { GHVec2(x, y), GHVec2(x + sz * 1.3f, y + sz * 0.3f), GHVec2(x + sz - sz * 1.3f, y + sz - sz * 0.3f), GHVec2(x + sz, y + sz) };
                draw_list->AddBezierCubic(cp4[0], cp4[1], cp4[2], cp4[3], col, th, curve_segments);

                x = p.x + 4;
                y += sz + spacing;
            }
            draw_list->AddNgonFilled(GHVec2(x + sz * 0.5f, y + sz * 0.5f), sz * 0.5f, col, ngon_sides);             x += sz + spacing;  // N-gon
            draw_list->AddCircleFilled(GHVec2(x + sz * 0.5f, y + sz * 0.5f), sz * 0.5f, col, circle_segments);      x += sz + spacing;  // Circle
            draw_list->AddEllipseFilled(GHVec2(x + sz * 0.5f, y + sz * 0.5f), sz * 0.5f, sz * 0.3f, col, -0.3f, circle_segments); x += sz + spacing;// Ellipse
            draw_list->AddRectFilled(GHVec2(x, y), GHVec2(x + sz, y + sz), col);                                    x += sz + spacing;  // Square
            draw_list->AddRectFilled(GHVec2(x, y), GHVec2(x + sz, y + sz), col, 10.0f);                             x += sz + spacing;  // Square with all rounded corners
            draw_list->AddRectFilled(GHVec2(x, y), GHVec2(x + sz, y + sz), col, 10.0f, corners_tl_br);              x += sz + spacing;  // Square with two rounded corners
            draw_list->AddTriangleFilled(GHVec2(x+sz*0.5f,y), GHVec2(x+sz, y+sz-0.5f), GHVec2(x, y+sz-0.5f), col);  x += sz + spacing;  // Triangle
            //draw_list->AddTriangleFilled(GHVec2(x+sz*0.2f,y), GHVec2(x, y+sz-0.5f), GHVec2(x+sz*0.4f, y+sz-0.5f), col); x += sz*0.4f + spacing; // Thin triangle
            draw_list->AddRectFilled(GHVec2(x, y), GHVec2(x + sz, y + thickness), col);                             x += sz + spacing;  // Horizontal line (faster than AddLine, but only handle integer thickness)
            draw_list->AddRectFilled(GHVec2(x, y), GHVec2(x + thickness, y + sz), col);                             x += spacing * 2.0f;// Vertical line (faster than AddLine, but only handle integer thickness)
            draw_list->AddRectFilled(GHVec2(x, y), GHVec2(x + 1, y + 1), col);                                      x += sz;            // Pixel (faster than AddLine)
            draw_list->AddRectFilledMultiColor(GHVec2(x, y), GHVec2(x + sz, y + sz), GH_COL32(0, 0, 0, 255), GH_COL32(255, 0, 0, 255), GH_COL32(255, 255, 0, 255), GH_COL32(0, 255, 0, 255));

            GHUI::Dummy(GHVec2((sz + spacing) * 11.2f, (sz + spacing) * 3.0f));
            GHUI::PopItemWidth();
            GHUI::EndTabItem();
        }

        if (GHUI::BeginTabItem("Canvas"))
        {
            static GHVector<GHVec2> points;
            static GHVec2 scrolling(0.0f, 0.0f);
            static bool opt_enable_grid = true;
            static bool opt_enable_context_menu = true;
            static bool adding_line = false;

            GHUI::Checkbox("Enable grid", &opt_enable_grid);
            GHUI::Checkbox("Enable context menu", &opt_enable_context_menu);
            GHUI::Text("Mouse Left: drag to add lines,\nMouse Right: drag to scroll, click for context menu.");

            // Typically you would use a BeginChild()/EndChild() pair to benefit from a clipping region + own scrolling.
            // Here we demonstrate that this can be replaced by simple offsetting + custom drawing + PushClipRect/PopClipRect() calls.
            // To use a child form instead we could use, e.g:
            //      GHUI::PushStyleVar(GHUIStyleVar_FormPadding, GHVec2(0, 0));      // Disable padding
            //      GHUI::PushStyleColor(GHUICol_ChildBg, GH_COL32(50, 50, 50, 255));  // Set a background color
            //      GHUI::BeginChild("canvas", GHVec2(0.0f, 0.0f), GHUIChildFlags_Border, GHUIFormFlags_NoMove);
            //      GHUI::PopStyleColor();
            //      GHUI::PopStyleVar();
            //      [...]
            //      GHUI::EndChild();

            // Using InvisibleButton() as a convenience 1) it will advance the layout cursor and 2) allows us to use IsItemHovered()/IsItemActive()
            GHVec2 canvas_p0 = GHUI::GetCursorScreenPos();      // GHDrawList API uses screen coordinates!
            GHVec2 canvas_sz = GHUI::GetContentRegionAvail();   // Resize canvas to what's available
            if (canvas_sz.x < 50.0f) canvas_sz.x = 50.0f;
            if (canvas_sz.y < 50.0f) canvas_sz.y = 50.0f;
            GHVec2 canvas_p1 = GHVec2(canvas_p0.x + canvas_sz.x, canvas_p0.y + canvas_sz.y);

            // Draw border and background color
            GHUIIO& io = GHUI::GetIO();
            GHDrawList* draw_list = GHUI::GetFormDrawList();
            draw_list->AddRectFilled(canvas_p0, canvas_p1, GH_COL32(50, 50, 50, 255));
            draw_list->AddRect(canvas_p0, canvas_p1, GH_COL32(255, 255, 255, 255));

            // This will catch our interactions
            GHUI::InvisibleButton("canvas", canvas_sz, GHUIButtonFlags_MouseButtonLeft | GHUIButtonFlags_MouseButtonRight);
            const bool is_hovered = GHUI::IsItemHovered(); // Hovered
            const bool is_active = GHUI::IsItemActive();   // Held
            const GHVec2 origin(canvas_p0.x + scrolling.x, canvas_p0.y + scrolling.y); // Lock scrolled origin
            const GHVec2 mouse_pos_in_canvas(io.MousePos.x - origin.x, io.MousePos.y - origin.y);

            // Add first and second point
            if (is_hovered && !adding_line && GHUI::IsMouseClicked(GHUIMouseButton_Left))
            {
                points.push_back(mouse_pos_in_canvas);
                points.push_back(mouse_pos_in_canvas);
                adding_line = true;
            }
            if (adding_line)
            {
                points.back() = mouse_pos_in_canvas;
                if (!GHUI::IsMouseDown(GHUIMouseButton_Left))
                    adding_line = false;
            }

            // Pan (we use a zero mouse threshold when there's no context menu)
            // You may decide to make that threshold dynamic based on whether the mouse is hovering something etc.
            const float mouse_threshold_for_pan = opt_enable_context_menu ? -1.0f : 0.0f;
            if (is_active && GHUI::IsMouseDragging(GHUIMouseButton_Right, mouse_threshold_for_pan))
            {
                scrolling.x += io.MouseDelta.x;
                scrolling.y += io.MouseDelta.y;
            }

            // Context menu (under default mouse threshold)
            GHVec2 drag_delta = GHUI::GetMouseDragDelta(GHUIMouseButton_Right);
            if (opt_enable_context_menu && drag_delta.x == 0.0f && drag_delta.y == 0.0f)
                GHUI::OpenPopupOnItemClick("context", GHUIPopupFlags_MouseButtonRight);
            if (GHUI::BeginPopup("context"))
            {
                if (adding_line)
                    points.resize(points.size() - 2);
                adding_line = false;
                if (GHUI::MenuItem("Remove one", NULL, false, points.Size > 0)) { points.resize(points.size() - 2); }
                if (GHUI::MenuItem("Remove all", NULL, false, points.Size > 0)) { points.clear(); }
                GHUI::EndPopup();
            }

            // Draw grid + all lines in the canvas
            draw_list->PushClipRect(canvas_p0, canvas_p1, true);
            if (opt_enable_grid)
            {
                const float GRID_STEP = 64.0f;
                for (float x = fmodf(scrolling.x, GRID_STEP); x < canvas_sz.x; x += GRID_STEP)
                    draw_list->AddLine(GHVec2(canvas_p0.x + x, canvas_p0.y), GHVec2(canvas_p0.x + x, canvas_p1.y), GH_COL32(200, 200, 200, 40));
                for (float y = fmodf(scrolling.y, GRID_STEP); y < canvas_sz.y; y += GRID_STEP)
                    draw_list->AddLine(GHVec2(canvas_p0.x, canvas_p0.y + y), GHVec2(canvas_p1.x, canvas_p0.y + y), GH_COL32(200, 200, 200, 40));
            }
            for (int n = 0; n < points.Size; n += 2)
                draw_list->AddLine(GHVec2(origin.x + points[n].x, origin.y + points[n].y), GHVec2(origin.x + points[n + 1].x, origin.y + points[n + 1].y), GH_COL32(255, 255, 0, 255), 2.0f);
            draw_list->PopClipRect();

            GHUI::EndTabItem();
        }

        if (GHUI::BeginTabItem("BG/FG draw lists"))
        {
            static bool draw_bg = true;
            static bool draw_fg = true;
            GHUI::Checkbox("Draw in Background draw list", &draw_bg);
            GHUI::SameLine(); HelpMarker("The Background draw list will be rendered below every GHUI forms.");
            GHUI::Checkbox("Draw in Foreground draw list", &draw_fg);
            GHUI::SameLine(); HelpMarker("The Foreground draw list will be rendered over every GHUI forms.");
            GHVec2 form_pos = GHUI::GetFormPos();
            GHVec2 form_size = GHUI::GetFormSize();
            GHVec2 form_center = GHVec2(form_pos.x + form_size.x * 0.5f, form_pos.y + form_size.y * 0.5f);
            if (draw_bg)
                GHUI::GetBackgroundDrawList()->AddCircle(form_center, form_size.x * 0.6f, GH_COL32(255, 0, 0, 200), 0, 10 + 4);
            if (draw_fg)
                GHUI::GetForegroundDrawList()->AddCircle(form_center, form_size.y * 0.6f, GH_COL32(0, 255, 0, 200), 0, 10);
            GHUI::EndTabItem();
        }

        // Demonstrate out-of-order rendering via channels splitting
        // We use functions in GHDrawList as each draw list contains a convenience splitter,
        // but you can also instantiate your own GHDrawListSplitter if you need to nest them.
        if (GHUI::BeginTabItem("Draw Channels"))
        {
            GHDrawList* draw_list = GHUI::GetFormDrawList();
            {
                GHUI::Text("Blue shape is drawn first: appears in back");
                GHUI::Text("Red shape is drawn after: appears in front");
                GHVec2 p0 = GHUI::GetCursorScreenPos();
                draw_list->AddRectFilled(GHVec2(p0.x, p0.y), GHVec2(p0.x + 50, p0.y + 50), GH_COL32(0, 0, 255, 255)); // Blue
                draw_list->AddRectFilled(GHVec2(p0.x + 25, p0.y + 25), GHVec2(p0.x + 75, p0.y + 75), GH_COL32(255, 0, 0, 255)); // Red
                GHUI::Dummy(GHVec2(75, 75));
            }
            GHUI::Separator();
            {
                GHUI::Text("Blue shape is drawn first, into channel 1: appears in front");
                GHUI::Text("Red shape is drawn after, into channel 0: appears in back");
                GHVec2 p1 = GHUI::GetCursorScreenPos();

                // Create 2 channels and draw a Blue shape THEN a Red shape.
                // You can create any number of channels. Tables API use 1 channel per column in order to better batch draw calls.
                draw_list->ChannelsSplit(2);
                draw_list->ChannelsSetCurrent(1);
                draw_list->AddRectFilled(GHVec2(p1.x, p1.y), GHVec2(p1.x + 50, p1.y + 50), GH_COL32(0, 0, 255, 255)); // Blue
                draw_list->ChannelsSetCurrent(0);
                draw_list->AddRectFilled(GHVec2(p1.x + 25, p1.y + 25), GHVec2(p1.x + 75, p1.y + 75), GH_COL32(255, 0, 0, 255)); // Red

                // Flatten/reorder channels. Red shape is in channel 0 and it appears below the Blue shape in channel 1.
                // This works by copying draw indices only (vertices are not copied).
                draw_list->ChannelsMerge();
                GHUI::Dummy(GHVec2(75, 75));
                GHUI::Text("After reordering, contents of channel 0 appears below channel 1.");
            }
            GHUI::EndTabItem();
        }

        GHUI::EndTabBar();
    }

    GHUI::End();
}

//-----------------------------------------------------------------------------
// [SECTION] Example App: Documents Handling / ShowExampleAppDocuments()
//-----------------------------------------------------------------------------

// Simplified structure to mimic a Document model
struct MyDocument
{
    const char* Name;       // Document title
    bool        Open;       // Set when open (we keep an array of all available documents to simplify demo code!)
    bool        OpenPrev;   // Copy of Open from last update.
    bool        Dirty;      // Set when the document has been modified
    bool        WantClose;  // Set when the document
    GHVec4      Color;      // An arbitrary variable associated to the document

    MyDocument(const char* name, bool open = true, const GHVec4& color = GHVec4(1.0f, 1.0f, 1.0f, 1.0f))
    {
        Name = name;
        Open = OpenPrev = open;
        Dirty = false;
        WantClose = false;
        Color = color;
    }
    void DoOpen()       { Open = true; }
    void DoQueueClose() { WantClose = true; }
    void DoForceClose() { Open = false; Dirty = false; }
    void DoSave()       { Dirty = false; }

    // Display placeholder contents for the Document
    static void DisplayContents(MyDocument* doc)
    {
        GHUI::PushID(doc);
        GHUI::Text("Document \"%s\"", doc->Name);
        GHUI::PushStyleColor(GHUICol_Text, doc->Color);
        GHUI::TextWrapped("Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua.");
        GHUI::PopStyleColor();
        if (GHUI::Button("Modify", GHVec2(100, 0)))
            doc->Dirty = true;
        GHUI::SameLine();
        if (GHUI::Button("Save", GHVec2(100, 0)))
            doc->DoSave();
        GHUI::ColorEdit3("color", &doc->Color.x);  // Useful to test drag and drop and hold-dragged-to-open-tab behavior.
        GHUI::PopID();
    }

    // Display context menu for the Document
    static void DisplayContextMenu(MyDocument* doc)
    {
        if (!GHUI::BeginPopupContextItem())
            return;

        char buf[256];
        sprintf(buf, "Save %s", doc->Name);
        if (GHUI::MenuItem(buf, "CTRL+S", false, doc->Open))
            doc->DoSave();
        if (GHUI::MenuItem("Close", "CTRL+W", false, doc->Open))
            doc->DoQueueClose();
        GHUI::EndPopup();
    }
};

struct ExampleAppDocuments
{
    GHVector<MyDocument> Documents;

    ExampleAppDocuments()
    {
        Documents.push_back(MyDocument("Lettuce",             true,  GHVec4(0.4f, 0.8f, 0.4f, 1.0f)));
        Documents.push_back(MyDocument("Eggplant",            true,  GHVec4(0.8f, 0.5f, 1.0f, 1.0f)));
        Documents.push_back(MyDocument("Carrot",              true,  GHVec4(1.0f, 0.8f, 0.5f, 1.0f)));
        Documents.push_back(MyDocument("Tomato",              false, GHVec4(1.0f, 0.3f, 0.4f, 1.0f)));
        Documents.push_back(MyDocument("A Rather Long Title", false));
        Documents.push_back(MyDocument("Some Document",       false));
    }
};

// [Optional] Notify the system of Tabs/Forms closure that happened outside the regular tab interface.
// If a tab has been closed programmatically (aka closed from another source such as the Checkbox() in the demo,
// as opposed to clicking on the regular tab closing button) and stops being submitted, it will take a frame for
// the tab bar to notice its absence. During this frame there will be a gap in the tab bar, and if the tab that has
// disappeared was the selected one, the tab bar will report no selected tab during the frame. This will effectively
// give the impression of a flicker for one frame.
// We call SetTabItemClosed() to manually notify the Tab Bar or Docking system of removed tabs to avoid this glitch.
// Note that this completely optional, and only affect tab bars with the GHUITabBarFlags_Reorderable flag.
static void NotifyOfDocumentsClosedElsewhere(ExampleAppDocuments& app)
{
    for (MyDocument& doc : app.Documents)
    {
        if (!doc.Open && doc.OpenPrev)
            GHUI::SetTabItemClosed(doc.Name);
        doc.OpenPrev = doc.Open;
    }
}

void ShowExampleAppDocuments(bool* p_open)
{
    static ExampleAppDocuments app;

    // Options
    static bool opt_reorderable = true;
    static GHUITabBarFlags opt_fitting_flags = GHUITabBarFlags_FittingPolicyDefault_;

    bool form_contents_visible = GHUI::Begin("Example: Documents", p_open, GHUIFormFlags_MenuBar);
    if (!form_contents_visible)
    {
        GHUI::End();
        return;
    }

    // Menu
    if (GHUI::BeginMenuBar())
    {
        if (GHUI::BeginMenu("File"))
        {
            int open_count = 0;
            for (MyDocument& doc : app.Documents)
                open_count += doc.Open ? 1 : 0;

            if (GHUI::BeginMenu("Open", open_count < app.Documents.Size))
            {
                for (MyDocument& doc : app.Documents)
                    if (!doc.Open && GHUI::MenuItem(doc.Name))
                        doc.DoOpen();
                GHUI::EndMenu();
            }
            if (GHUI::MenuItem("Close All Documents", NULL, false, open_count > 0))
                for (MyDocument& doc : app.Documents)
                    doc.DoQueueClose();
            if (GHUI::MenuItem("Exit", "Ctrl+F4") && p_open)
                *p_open = false;
            GHUI::EndMenu();
        }
        GHUI::EndMenuBar();
    }

    // [Debug] List documents with one checkbox for each
    for (int doc_n = 0; doc_n < app.Documents.Size; doc_n++)
    {
        MyDocument& doc = app.Documents[doc_n];
        if (doc_n > 0)
            GHUI::SameLine();
        GHUI::PushID(&doc);
        if (GHUI::Checkbox(doc.Name, &doc.Open))
            if (!doc.Open)
                doc.DoForceClose();
        GHUI::PopID();
    }

    GHUI::Separator();

    // About the GHUIFormFlags_UnsavedDocument / GHUITabItemFlags_UnsavedDocument flags.
    // They have multiple effects:
    // - Display a dot next to the title.
    // - Tab is selected when clicking the X close button.
    // - Closure is not assumed (will wait for user to stop submitting the tab).
    //   Otherwise closure is assumed when pressing the X, so if you keep submitting the tab may reappear at end of tab bar.
    //   We need to assume closure by default otherwise waiting for "lack of submission" on the next frame would leave an empty
    //   hole for one-frame, both in the tab-bar and in tab-contents when closing a tab/form.
    //   The rarely used SetTabItemClosed() function is a way to notify of programmatic closure to avoid the one-frame hole.

    // Submit Tab Bar and Tabs
    {
        GHUITabBarFlags tab_bar_flags = (opt_fitting_flags) | (opt_reorderable ? GHUITabBarFlags_Reorderable : 0);
        if (GHUI::BeginTabBar("##tabs", tab_bar_flags))
        {
            if (opt_reorderable)
                NotifyOfDocumentsClosedElsewhere(app);

            // [DEBUG] Stress tests
            //if ((GHUI::GetFrameCount() % 30) == 0) docs[1].Open ^= 1;            // [DEBUG] Automatically show/hide a tab. Test various interactions e.g. dragging with this on.
            //if (GHUI::GetIO().KeyCtrl) GHUI::SetTabItemSelected(docs[1].Name);  // [DEBUG] Test SetTabItemSelected(), probably not very useful as-is anyway..

            // Submit Tabs
            for (MyDocument& doc : app.Documents)
            {
                if (!doc.Open)
                    continue;

                GHUITabItemFlags tab_flags = (doc.Dirty ? GHUITabItemFlags_UnsavedDocument : 0);
                bool visible = GHUI::BeginTabItem(doc.Name, &doc.Open, tab_flags);

                // Cancel attempt to close when unsaved add to save queue so we can display a popup.
                if (!doc.Open && doc.Dirty)
                {
                    doc.Open = true;
                    doc.DoQueueClose();
                }

                MyDocument::DisplayContextMenu(&doc);
                if (visible)
                {
                    MyDocument::DisplayContents(&doc);
                    GHUI::EndTabItem();
                }
            }

            GHUI::EndTabBar();
        }
    }

    // Update closing queue
    static GHVector<MyDocument*> close_queue;
    if (close_queue.empty())
    {
        // Close queue is locked once we started a popup
        for (MyDocument& doc : app.Documents)
            if (doc.WantClose)
            {
                doc.WantClose = false;
                close_queue.push_back(&doc);
            }
    }

    // Display closing confirmation UI
    if (!close_queue.empty())
    {
        int close_queue_unsaved_documents = 0;
        for (int n = 0; n < close_queue.Size; n++)
            if (close_queue[n]->Dirty)
                close_queue_unsaved_documents++;

        if (close_queue_unsaved_documents == 0)
        {
            // Close documents when all are unsaved
            for (int n = 0; n < close_queue.Size; n++)
                close_queue[n]->DoForceClose();
            close_queue.clear();
        }
        else
        {
            if (!GHUI::IsPopupOpen("Save?"))
                GHUI::OpenPopup("Save?");
            if (GHUI::BeginPopupModal("Save?", NULL, GHUIFormFlags_AlwaysAutoResize))
            {
                GHUI::Text("Save change to the following items?");
                float item_height = GHUI::GetTextLineHeightWithSpacing();
                if (GHUI::BeginChild(GHUI::GetID("frame"), GHVec2(-FLT_MIN, 6.25f * item_height), GHUIChildFlags_FrameStyle))
                {
                    for (int n = 0; n < close_queue.Size; n++)
                        if (close_queue[n]->Dirty)
                            GHUI::Text("%s", close_queue[n]->Name);
                }
                GHUI::EndChild();

                GHVec2 button_size(GHUI::GetFontSize() * 7.0f, 0.0f);
                if (GHUI::Button("Yes", button_size))
                {
                    for (int n = 0; n < close_queue.Size; n++)
                    {
                        if (close_queue[n]->Dirty)
                            close_queue[n]->DoSave();
                        close_queue[n]->DoForceClose();
                    }
                    close_queue.clear();
                    GHUI::CloseCurrentPopup();
                }
                GHUI::SameLine();
                if (GHUI::Button("No", button_size))
                {
                    for (int n = 0; n < close_queue.Size; n++)
                        close_queue[n]->DoForceClose();
                    close_queue.clear();
                    GHUI::CloseCurrentPopup();
                }
                GHUI::SameLine();
                if (GHUI::Button("Cancel", button_size))
                {
                    close_queue.clear();
                    GHUI::CloseCurrentPopup();
                }
                GHUI::EndPopup();
            }
        }
    }

    GHUI::End();
}

// End of Demo code
#else

void GHUI::ShowAboutForm(bool*) {}
void GHUI::ShowDemoForm(bool*) {}
void GHUI::ShowUserGuide() {}
void GHUI::ShowStyleEditor(GHUIStyle*) {}

#endif

#endif // #ifndef GHUI_DISABLE
