// ghui, v1.90.1 WIP
// (widgets code)

/*

Index of this file:

// [SECTION] Forward Declarations
// [SECTION] Widgets: Text, etc.
// [SECTION] Widgets: Main (Button, Image, ToggleSwitch, Checkbox, RadioButton, Spinner, ProgressBar, Bullet, etc.)
// [SECTION] Widgets: Low-level Layout helpers (Spacing, Dummy, NewLine, Separator, etc.)
// [SECTION] Widgets: ComboBox
// [SECTION] Data Type and Data Formatting Helpers
// [SECTION] Widgets: DragScalar, DragFloat, DragInt, etc.
// [SECTION] Widgets: SliderScalar, SliderFloat, SliderInt, etc.
// [SECTION] Widgets: InputScalar, InputFloat, InputInt, etc.
// [SECTION] Widgets: InputText, InputTextMultiline
// [SECTION] Widgets: ColorEdit, ColorPicker, ColorButton, etc.
// [SECTION] Widgets: TreeNode, CollapsingHeader, etc.
// [SECTION] Widgets: Selectable
// [SECTION] Widgets: Typing-Select support
// [SECTION] Widgets: Multi-Select support
// [SECTION] Widgets: ListBox
// [SECTION] Widgets: PlotLines, PlotHistogram
// [SECTION] Widgets: Value helpers
// [SECTION] Widgets: MenuItem, BeginMenu, EndMenu, etc.
// [SECTION] Widgets: BeginTabBar, EndTabBar, etc.
// [SECTION] Widgets: BeginTabItem, EndTabItem, etc.
// [SECTION] Widgets: Columns, BeginColumns, EndColumns, etc.

*/

#if defined(_MSC_VER) && !defined(_CRT_SECURE_NO_WARNINGS)
#define _CRT_SECURE_NO_WARNINGS
#endif

#ifndef GHUI_DEFINE_MATH_OPERATORS
#define GHUI_DEFINE_MATH_OPERATORS
#endif

#include "ghui.h"
#ifndef GHUI_DISABLE
#include "ghui_internal.h"

// System includes
#include <stdint.h>     // intptr_t

//-------------------------------------------------------------------------
// Warnings
//-------------------------------------------------------------------------

// Visual Studio warnings
#ifdef _MSC_VER
#pragma warning (disable: 4127)     // condition expression is constant
#pragma warning (disable: 4996)     // 'This function or variable may be unsafe': strcpy, strdup, sprintf, vsnprintf, sscanf, fopen
#if defined(_MSC_VER) && _MSC_VER >= 1922 // MSVC 2019 16.2 or later
#pragma warning (disable: 5054)     // operator '|': deprecated between enumerations of different types
#endif
#pragma warning (disable: 26451)    // [Static Analyzer] Arithmetic overflow : Using operator 'xxx' on a 4 byte value and then casting the result to a 8 byte value. Cast the value to the wider type before calling operator 'xxx' to avoid overflow(io.2).
#pragma warning (disable: 26812)    // [Static Analyzer] The enum type 'xxx' is unscoped. Prefer 'enum class' over 'enum' (Enum.3).
#endif

// Clang/GCC warnings with -Weverything
#if defined(__clang__)
#if __has_warning("-Wunknown-warning-option")
#pragma clang diagnostic ignored "-Wunknown-warning-option"         // warning: unknown warning group 'xxx'                      // not all warnings are known by all Clang versions and they tend to be rename-happy.. so ignoring warnings triggers new warnings on some configuration. Great!
#endif
#pragma clang diagnostic ignored "-Wunknown-pragmas"                // warning: unknown warning group 'xxx'
#pragma clang diagnostic ignored "-Wold-style-cast"                 // warning: use of old-style cast                            // yes, they are more terse.
#pragma clang diagnostic ignored "-Wfloat-equal"                    // warning: comparing floating point with == or != is unsafe // storing and comparing against same constants (typically 0.0f) is ok.
#pragma clang diagnostic ignored "-Wformat-nonliteral"              // warning: format string is not a string literal            // passing non-literal to vsnformat(). yes, user passing incorrect format strings can crash the code.
#pragma clang diagnostic ignored "-Wsign-conversion"                // warning: implicit conversion changes signedness
#pragma clang diagnostic ignored "-Wzero-as-null-pointer-constant"  // warning: zero as null pointer constant                    // some standard header variations use #define NULL 0
#pragma clang diagnostic ignored "-Wdouble-promotion"               // warning: implicit conversion from 'float' to 'double' when passing argument to function  // using printf() is a misery with this as C++ va_arg ellipsis changes float to double.
#pragma clang diagnostic ignored "-Wenum-enum-conversion"           // warning: bitwise operation between different enumeration types ('XXXFlags_' and 'XXXFlagsPrivate_')
#pragma clang diagnostic ignored "-Wdeprecated-enum-enum-conversion"// warning: bitwise operation between different enumeration types ('XXXFlags_' and 'XXXFlagsPrivate_') is deprecated
#pragma clang diagnostic ignored "-Wimplicit-int-float-conversion"  // warning: implicit conversion from 'xxx' to 'float' may lose precision
#elif defined(__GNUC__)
#pragma GCC diagnostic ignored "-Wpragmas"                          // warning: unknown option after '#pragma GCC diagnostic' kind
#pragma GCC diagnostic ignored "-Wformat-nonliteral"                // warning: format not a string literal, format string not checked
#pragma GCC diagnostic ignored "-Wclass-memaccess"                  // [__GNUC__ >= 8] warning: 'memset/memcpy' clearing/writing an object of type 'xxxx' with no trivial copy-assignment; use assignment or value-initialization instead
#pragma GCC diagnostic ignored "-Wdeprecated-enum-enum-conversion"  // warning: bitwise operation between different enumeration types ('XXXFlags_' and 'XXXFlagsPrivate_') is deprecated
#endif

//-------------------------------------------------------------------------
// Data
//-------------------------------------------------------------------------

// Widgets
static const float          DRAGDROP_HOLD_TO_OPEN_TIMER = 0.70f;    // Time for drag-hold to activate items accepting the GHUIButtonFlags_PressedOnDragDropHold button behavior.
static const float          DRAG_MOUSE_THRESHOLD_FACTOR = 0.50f;    // Multiplier for the default value of io.MouseDragThreshold to make DragFloat/DragInt react faster to mouse drags.

// Those MIN/MAX values are not define because we need to point to them
static const signed char    GH_S8_MIN  = -128;
static const signed char    GH_S8_MAX  = 127;
static const unsigned char  GH_U8_MIN  = 0;
static const unsigned char  GH_U8_MAX  = 0xFF;
static const signed short   GH_S16_MIN = -32768;
static const signed short   GH_S16_MAX = 32767;
static const unsigned short GH_U16_MIN = 0;
static const unsigned short GH_U16_MAX = 0xFFFF;
static const GHS32          GH_S32_MIN = INT_MIN;    // (-2147483647 - 1), (0x80000000);
static const GHS32          GH_S32_MAX = INT_MAX;    // (2147483647), (0x7FFFFFFF)
static const GHU32          GH_U32_MIN = 0;
static const GHU32          GH_U32_MAX = UINT_MAX;   // (0xFFFFFFFF)
#ifdef LLONG_MIN
static const GHS64          GH_S64_MIN = LLONG_MIN;  // (-9223372036854775807ll - 1ll);
static const GHS64          GH_S64_MAX = LLONG_MAX;  // (9223372036854775807ll);
#else
static const GHS64          GH_S64_MIN = -9223372036854775807LL - 1;
static const GHS64          GH_S64_MAX = 9223372036854775807LL;
#endif
static const GHU64          GH_U64_MIN = 0;
#ifdef ULLONG_MAX
static const GHU64          GH_U64_MAX = ULLONG_MAX; // (0xFFFFFFFFFFFFFFFFull);
#else
static const GHU64          GH_U64_MAX = (2ULL * 9223372036854775807LL + 1);
#endif

//-------------------------------------------------------------------------
// [SECTION] Forward Declarations
//-------------------------------------------------------------------------

// For InputTextEx()
static bool             InputTextFilterCharacter(GHUIContext* ctx, unsigned int* p_char, GHUIInputTextFlags flags, GHUIInputTextCallback callback, void* user_data, GHUIInputSource input_source);
static int              InputTextCalcTextLenAndLineCount(const char* text_begin, const char** out_text_end);
static GHVec2           InputTextCalcTextSizeW(GHUIContext* ctx, const GHWchar* text_begin, const GHWchar* text_end, const GHWchar** remaining = NULL, GHVec2* out_offset = NULL, bool stop_on_new_line = false);

//-------------------------------------------------------------------------
// [SECTION] Widgets: Text, etc.
//-------------------------------------------------------------------------
// - TextEx() [Internal]
// - TextUnformatted()
// - Text()
// - TextV()
// - TextColored()
// - TextColoredV()
// - TextDisabled()
// - TextDisabledV()
// - TextWrapped()
// - TextWrappedV()
// - LabelText()
// - LabelTextV()
// - BulletText()
// - BulletTextV()
//-------------------------------------------------------------------------

void GHUI::TextEx(const char* text, const char* text_end, GHUITextFlags flags)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return;
    GHUIContext& g = *GGHUI;

    // Accept null ranges
    if (text == text_end)
        text = text_end = "";

    // Calculate length
    const char* text_begin = text;
    if (text_end == NULL)
        text_end = text + strlen(text); // FIXME-OPT

    const GHVec2 text_pos(form->DC.CursorPos.x, form->DC.CursorPos.y + form->DC.CurrLineTextBaseOffset);
    const float wrap_pos_x = form->DC.TextWrapPos;
    const bool wrap_enabled = (wrap_pos_x >= 0.0f);
    if (text_end - text <= 2000 || wrap_enabled)
    {
        // Common case
        const float wrap_width = wrap_enabled ? CalcWrapWidthForPos(form->DC.CursorPos, wrap_pos_x) : 0.0f;
        const GHVec2 text_size = CalcTextSize(text_begin, text_end, false, wrap_width);

        GHRect bb(text_pos, text_pos + text_size);
        ItemSize(text_size, 0.0f);
        if (!ItemAdd(bb, 0))
            return;

        // Render (we don't hide text after ## in this end-user function)
        RenderTextWrapped(bb.Min, text_begin, text_end, wrap_width);
    }
    else
    {
        // Long text!
        // Perform manual coarse clipping to optimize for long multi-line text
        // - From this point we will only compute the width of lines that are visible. Optimization only available when word-wrapping is disabled.
        // - We also don't vertically center the text within the line full height, which is unlikely to matter because we are likely the biggest and only item on the line.
        // - We use memchr(), pay attention that well optimized versions of those str/mem functions are much faster than a casually written loop.
        const char* line = text;
        const float line_height = GetTextLineHeight();
        GHVec2 text_size(0, 0);

        // Lines to skip (can't skip when logging text)
        GHVec2 pos = text_pos;
        if (!g.LogEnabled)
        {
            int lines_skippable = (int)((form->ClipRect.Min.y - text_pos.y) / line_height);
            if (lines_skippable > 0)
            {
                int lines_skipped = 0;
                while (line < text_end && lines_skipped < lines_skippable)
                {
                    const char* line_end = (const char*)memchr(line, '\n', text_end - line);
                    if (!line_end)
                        line_end = text_end;
                    if ((flags & GHUITextFlags_NoWidthForLargeClippedText) == 0)
                        text_size.x = GHMax(text_size.x, CalcTextSize(line, line_end).x);
                    line = line_end + 1;
                    lines_skipped++;
                }
                pos.y += lines_skipped * line_height;
            }
        }

        // Lines to render
        if (line < text_end)
        {
            GHRect line_rect(pos, pos + GHVec2(FLT_MAX, line_height));
            while (line < text_end)
            {
                if (IsClippedEx(line_rect, 0))
                    break;

                const char* line_end = (const char*)memchr(line, '\n', text_end - line);
                if (!line_end)
                    line_end = text_end;
                text_size.x = GHMax(text_size.x, CalcTextSize(line, line_end).x);
                RenderText(pos, line, line_end, false);
                line = line_end + 1;
                line_rect.Min.y += line_height;
                line_rect.Max.y += line_height;
                pos.y += line_height;
            }

            // Count remaining lines
            int lines_skipped = 0;
            while (line < text_end)
            {
                const char* line_end = (const char*)memchr(line, '\n', text_end - line);
                if (!line_end)
                    line_end = text_end;
                if ((flags & GHUITextFlags_NoWidthForLargeClippedText) == 0)
                    text_size.x = GHMax(text_size.x, CalcTextSize(line, line_end).x);
                line = line_end + 1;
                lines_skipped++;
            }
            pos.y += lines_skipped * line_height;
        }
        text_size.y = (pos - text_pos).y;

        GHRect bb(text_pos, text_pos + text_size);
        ItemSize(text_size, 0.0f);
        ItemAdd(bb, 0);
    }
}

void GHUI::TextUnformatted(const char* text, const char* text_end)
{
    TextEx(text, text_end, GHUITextFlags_NoWidthForLargeClippedText);
}

void GHUI::Text(const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    TextV(fmt, args);
    va_end(args);
}

void GHUI::TextV(const char* fmt, va_list args)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return;

    const char* text, *text_end;
    GHFormatStringToTempBufferV(&text, &text_end, fmt, args);
    TextEx(text, text_end, GHUITextFlags_NoWidthForLargeClippedText);
}

void GHUI::TextColored(const GHVec4& col, const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    TextColoredV(col, fmt, args);
    va_end(args);
}

void GHUI::TextColoredV(const GHVec4& col, const char* fmt, va_list args)
{
    PushStyleColor(GHUICol_Text, col);
    TextV(fmt, args);
    PopStyleColor();
}

void GHUI::TextDisabled(const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    TextDisabledV(fmt, args);
    va_end(args);
}

void GHUI::TextDisabledV(const char* fmt, va_list args)
{
    GHUIContext& g = *GGHUI;
    PushStyleColor(GHUICol_Text, g.Style.Colors[GHUICol_TextDisabled]);
    TextV(fmt, args);
    PopStyleColor();
}

void GHUI::TextWrapped(const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    TextWrappedV(fmt, args);
    va_end(args);
}

void GHUI::TextWrappedV(const char* fmt, va_list args)
{
    GHUIContext& g = *GGHUI;
    const bool need_backup = (g.CurrentForm->DC.TextWrapPos < 0.0f);  // Keep existing wrap position if one is already set
    if (need_backup)
        PushTextWrapPos(0.0f);
    TextV(fmt, args);
    if (need_backup)
        PopTextWrapPos();
}

void GHUI::LabelText(const char* label, const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    LabelTextV(label, fmt, args);
    va_end(args);
}

// Add a label+text combo aligned to other label+value widgets
void GHUI::LabelTextV(const char* label, const char* fmt, va_list args)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return;

    GHUIContext& g = *GGHUI;
    const GHUIStyle& style = g.Style;
    const float w = CalcItemWidth();

    const char* value_text_begin, *value_text_end;
    GHFormatStringToTempBufferV(&value_text_begin, &value_text_end, fmt, args);
    const GHVec2 value_size = CalcTextSize(value_text_begin, value_text_end, false);
    const GHVec2 label_size = CalcTextSize(label, NULL, true);

    const GHVec2 pos = form->DC.CursorPos;
    const GHRect value_bb(pos, pos + GHVec2(w, value_size.y + style.FramePadding.y * 2));
    const GHRect total_bb(pos, pos + GHVec2(w + (label_size.x > 0.0f ? style.ItemInnerSpacing.x + label_size.x : 0.0f), GHMax(value_size.y, label_size.y) + style.FramePadding.y * 2));
    ItemSize(total_bb, style.FramePadding.y);
    if (!ItemAdd(total_bb, 0))
        return;

    // Render
    RenderTextClipped(value_bb.Min + style.FramePadding, value_bb.Max, value_text_begin, value_text_end, &value_size, GHVec2(0.0f, 0.0f));
    if (label_size.x > 0.0f)
        RenderText(GHVec2(value_bb.Max.x + style.ItemInnerSpacing.x, value_bb.Min.y + style.FramePadding.y), label);
}

void GHUI::BulletText(const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    BulletTextV(fmt, args);
    va_end(args);
}

// Text with a little bullet aligned to the typical tree node.
void GHUI::BulletTextV(const char* fmt, va_list args)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return;

    GHUIContext& g = *GGHUI;
    const GHUIStyle& style = g.Style;

    const char* text_begin, *text_end;
    GHFormatStringToTempBufferV(&text_begin, &text_end, fmt, args);
    const GHVec2 label_size = CalcTextSize(text_begin, text_end, false);
    const GHVec2 total_size = GHVec2(g.FontSize + (label_size.x > 0.0f ? (label_size.x + style.FramePadding.x * 2) : 0.0f), label_size.y);  // Empty text doesn't add padding
    GHVec2 pos = form->DC.CursorPos;
    pos.y += form->DC.CurrLineTextBaseOffset;
    ItemSize(total_size, 0.0f);
    const GHRect bb(pos, pos + total_size);
    if (!ItemAdd(bb, 0))
        return;

    // Render
    GHU32 text_col = GetColorU32(GHUICol_Text);
    RenderBullet(form->DrawList, bb.Min + GHVec2(style.FramePadding.x + g.FontSize * 0.5f, g.FontSize * 0.5f), text_col);
    RenderText(bb.Min + GHVec2(g.FontSize + style.FramePadding.x * 2, 0.0f), text_begin, text_end, false);
}

void GHUI::BulletTextUnformatted(const char* text){
    BulletText("%s", text);
}

//-------------------------------------------------------------------------
// [SECTION] Widgets: Main
//-------------------------------------------------------------------------
// - ButtonBehavior() [Internal]
// - Button()
// - SmallButton()
// - InvisibleButton()
// - ArrowButton()
// - CloseButton() [Internal]
// - CollapseButton() [Internal]
// - GetFormScrollbarID() [Internal]
// - GetFormScrollbarRect() [Internal]
// - Scrollbar() [Internal]
// - ScrollbarEx() [Internal]
// - Image()
// - ImageButton()
// - ToggleSwitch()
// - Checkbox()
// - CheckboxFlagsT() [Internal]
// - CheckboxFlags()
// - RadioButton()
// - Spinner()
// - ProgressBar()
// - Bullet()
//-------------------------------------------------------------------------

// The ButtonBehavior() function is key to many interactions and used by many/most widgets.
// Because we handle so many cases (keyboard/gamepad navigation, drag and drop) and many specific behavior (via GHUIButtonFlags_),
// this code is a little complex.
// By far the most common path is interacting with the Mouse using the default GHUIButtonFlags_PressedOnClickRelease button behavior.
// See the series of events below and the corresponding state reported by ghui:
//------------------------------------------------------------------------------------------------------------------------------------------------
// with PressedOnClickRelease:             return-value  IsItemHovered()  IsItemActive()  IsItemActivated()  IsItemDeactivated()  IsItemClicked()
//   Frame N+0 (mouse is outside bb)        -             -                -               -                  -                    -
//   Frame N+1 (mouse moves inside bb)      -             true             -               -                  -                    -
//   Frame N+2 (mouse button is down)       -             true             true            true               -                    true
//   Frame N+3 (mouse button is down)       -             true             true            -                  -                    -
//   Frame N+4 (mouse moves outside bb)     -             -                true            -                  -                    -
//   Frame N+5 (mouse moves inside bb)      -             true             true            -                  -                    -
//   Frame N+6 (mouse button is released)   true          true             -               -                  true                 -
//   Frame N+7 (mouse button is released)   -             true             -               -                  -                    -
//   Frame N+8 (mouse moves outside bb)     -             -                -               -                  -                    -
//------------------------------------------------------------------------------------------------------------------------------------------------
// with PressedOnClick:                    return-value  IsItemHovered()  IsItemActive()  IsItemActivated()  IsItemDeactivated()  IsItemClicked()
//   Frame N+2 (mouse button is down)       true          true             true            true               -                    true
//   Frame N+3 (mouse button is down)       -             true             true            -                  -                    -
//   Frame N+6 (mouse button is released)   -             true             -               -                  true                 -
//   Frame N+7 (mouse button is released)   -             true             -               -                  -                    -
//------------------------------------------------------------------------------------------------------------------------------------------------
// with PressedOnRelease:                  return-value  IsItemHovered()  IsItemActive()  IsItemActivated()  IsItemDeactivated()  IsItemClicked()
//   Frame N+2 (mouse button is down)       -             true             -               -                  -                    true
//   Frame N+3 (mouse button is down)       -             true             -               -                  -                    -
//   Frame N+6 (mouse button is released)   true          true             -               -                  -                    -
//   Frame N+7 (mouse button is released)   -             true             -               -                  -                    -
//------------------------------------------------------------------------------------------------------------------------------------------------
// with PressedOnDoubleClick:              return-value  IsItemHovered()  IsItemActive()  IsItemActivated()  IsItemDeactivated()  IsItemClicked()
//   Frame N+0 (mouse button is down)       -             true             -               -                  -                    true
//   Frame N+1 (mouse button is down)       -             true             -               -                  -                    -
//   Frame N+2 (mouse button is released)   -             true             -               -                  -                    -
//   Frame N+3 (mouse button is released)   -             true             -               -                  -                    -
//   Frame N+4 (mouse button is down)       true          true             true            true               -                    true
//   Frame N+5 (mouse button is down)       -             true             true            -                  -                    -
//   Frame N+6 (mouse button is released)   -             true             -               -                  true                 -
//   Frame N+7 (mouse button is released)   -             true             -               -                  -                    -
//------------------------------------------------------------------------------------------------------------------------------------------------
// Note that some combinations are supported,
// - PressedOnDragDropHold can generally be associated with any flag.
// - PressedOnDoubleClick can be associated by PressedOnClickRelease/PressedOnRelease, in which case the second release event won't be reported.
//------------------------------------------------------------------------------------------------------------------------------------------------
// The behavior of the return-value changes when GHUIButtonFlags_Repeat is set:
//                                         Repeat+                  Repeat+           Repeat+             Repeat+
//                                         PressedOnClickRelease    PressedOnClick    PressedOnRelease    PressedOnDoubleClick
//-------------------------------------------------------------------------------------------------------------------------------------------------
//   Frame N+0 (mouse button is down)       -                        true              -                   true
//   ...                                    -                        -                 -                   -
//   Frame N + RepeatDelay                  true                     true              -                   true
//   ...                                    -                        -                 -                   -
//   Frame N + RepeatDelay + RepeatRate*N   true                     true              -                   true
//-------------------------------------------------------------------------------------------------------------------------------------------------

bool GHUI::ButtonBehavior(const GHRect& bb, GHUIID id, bool* out_hovered, bool* out_held, GHUIButtonFlags flags)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = GetCurrentForm();

    // Default only reacts to left mouse button
    if ((flags & GHUIButtonFlags_MouseButtonMask_) == 0)
        flags |= GHUIButtonFlags_MouseButtonDefault_;

    // Default behavior requires click + release inside bounding box
    if ((flags & GHUIButtonFlags_PressedOnMask_) == 0)
        flags |= GHUIButtonFlags_PressedOnDefault_;

    // Default behavior inherited from item flags
    // Note that _both_ ButtonFlags and ItemFlags are valid sources, so copy one into the item_flags and only check that.
    GHUIItemFlags item_flags = (g.LastItemData.ID == id ? g.LastItemData.InFlags : g.CurrentItemFlags);
    if (flags & GHUIButtonFlags_AllowOverlap)
        item_flags |= GHUIItemFlags_AllowOverlap;
    if (flags & GHUIButtonFlags_Repeat)
        item_flags |= GHUIItemFlags_ButtonRepeat;

    GHUIForm* backup_hovered_form = g.HoveredForm;
    const bool flatten_hovered_children = (flags & GHUIButtonFlags_FlattenChildren) && g.HoveredForm && g.HoveredForm->RootForm == form;
    if (flatten_hovered_children)
        g.HoveredForm = form;

#ifdef GHUI_ENABLE_TEST_ENGINE
    // Alternate registration spot, for when caller didn't use ItemAdd()
    if (id != 0 && g.LastItemData.ID != id)
        GHUI_TEST_ENGINE_ITEM_ADD(id, bb, NULL);
#endif

    bool pressed = false;
    bool hovered = ItemHoverable(bb, id, item_flags);

    // Special mode for Drag and Drop where holding button pressed for a long time while dragging another item triggers the button
    if (g.DragDropActive && (flags & GHUIButtonFlags_PressedOnDragDropHold) && !(g.DragDropSourceFlags & GHUIDragDropFlags_SourceNoHoldToOpenOthers))
        if (IsItemHovered(GHUIHoveredFlags_AllowWhenBlockedByActiveItem))
        {
            hovered = true;
            SetHoveredID(id);
            if (g.HoveredIdTimer - g.IO.DeltaTime <= DRAGDROP_HOLD_TO_OPEN_TIMER && g.HoveredIdTimer >= DRAGDROP_HOLD_TO_OPEN_TIMER)
            {
                pressed = true;
                g.DragDropHoldJustPressedId = id;
                FocusForm(form);
            }
        }

    if (flatten_hovered_children)
        g.HoveredForm = backup_hovered_form;

    // Mouse handling
    const GHUIID test_owner_id = (flags & GHUIButtonFlags_NoTestKeyOwner) ? GHUIKeyOwner_Any : id;
    if (hovered)
    {
        // Poll mouse buttons
        // - 'mouse_button_clicked' is generally carried into ActiveIdMouseButton when setting ActiveId.
        // - Technically we only need some values in one code path, but since this is gated by hovered test this is fine.
        int mouse_button_clicked = -1;
        int mouse_button_released = -1;
        for (int button = 0; button < 3; button++)
            if (flags & (GHUIButtonFlags_MouseButtonLeft << button)) // Handle GHUIButtonFlags_MouseButtonRight and GHUIButtonFlags_MouseButtonMiddle here.
            {
                if (IsMouseClicked(button, test_owner_id) && mouse_button_clicked == -1) { mouse_button_clicked = button; }
                if (IsMouseReleased(button, test_owner_id) && mouse_button_released == -1) { mouse_button_released = button; }
            }

        // Process initial action
        if (!(flags & GHUIButtonFlags_NoKeyModifiers) || (!g.IO.KeyCtrl && !g.IO.KeyShift && !g.IO.KeyAlt))
        {
            if (mouse_button_clicked != -1 && g.ActiveId != id)
            {
                if (!(flags & GHUIButtonFlags_NoSetKeyOwner))
                    SetKeyOwner(MouseButtonToKey(mouse_button_clicked), id);
                if (flags & (GHUIButtonFlags_PressedOnClickRelease | GHUIButtonFlags_PressedOnClickReleaseAnywhere))
                {
                    SetActiveID(id, form);
                    g.ActiveIdMouseButton = mouse_button_clicked;
                    if (!(flags & GHUIButtonFlags_NoNavFocus))
                        SetFocusID(id, form);
                    FocusForm(form);
                }
                if ((flags & GHUIButtonFlags_PressedOnClick) || ((flags & GHUIButtonFlags_PressedOnDoubleClick) && g.IO.MouseClickedCount[mouse_button_clicked] == 2))
                {
                    pressed = true;
                    if (flags & GHUIButtonFlags_NoHoldingActiveId)
                        ClearActiveID();
                    else
                        SetActiveID(id, form); // Hold on ID
                    if (!(flags & GHUIButtonFlags_NoNavFocus))
                        SetFocusID(id, form);
                    g.ActiveIdMouseButton = mouse_button_clicked;
                    FocusForm(form);
                }
            }
            if (flags & GHUIButtonFlags_PressedOnRelease)
            {
                if (mouse_button_released != -1)
                {
                    const bool has_repeated_at_least_once = (item_flags & GHUIItemFlags_ButtonRepeat) && g.IO.MouseDownDurationPrev[mouse_button_released] >= g.IO.KeyRepeatDelay; // Repeat mode trumps on release behavior
                    if (!has_repeated_at_least_once)
                        pressed = true;
                    if (!(flags & GHUIButtonFlags_NoNavFocus))
                        SetFocusID(id, form);
                    ClearActiveID();
                }
            }

            // 'Repeat' mode acts when held regardless of _PressedOn flags (see table above).
            // Relies on repeat logic of IsMouseClicked() but we may as well do it ourselves if we end up exposing finer RepeatDelay/RepeatRate settings.
            if (g.ActiveId == id && (item_flags & GHUIItemFlags_ButtonRepeat))
                if (g.IO.MouseDownDuration[g.ActiveIdMouseButton] > 0.0f && IsMouseClicked(g.ActiveIdMouseButton, test_owner_id, GHUIInputFlags_Repeat))
                    pressed = true;
        }

        if (pressed)
            g.NavDisableHighlight = true;
    }

    // Gamepad/Keyboard navigation
    // We report navigated item as hovered but we don't set g.HoveredId to not interfere with mouse.
    if (g.NavId == id && !g.NavDisableHighlight && g.NavDisableMouseHover && (g.ActiveId == 0 || g.ActiveId == id || g.ActiveId == form->MoveId))
        if (!(flags & GHUIButtonFlags_NoHoveredOnFocus))
            hovered = true;
    if (g.NavActivateDownId == id)
    {
        bool nav_activated_by_code = (g.NavActivateId == id);
        bool nav_activated_by_inputs = (g.NavActivatePressedId == id);
        if (!nav_activated_by_inputs && (item_flags & GHUIItemFlags_ButtonRepeat))
        {
            // Avoid pressing multiple keys from triggering excessive amount of repeat events
            const GHUIKeyData* key1 = GetKeyData(GHUIKey_Space);
            const GHUIKeyData* key2 = GetKeyData(GHUIKey_Enter);
            const GHUIKeyData* key3 = GetKeyData(GHUIKey_NavGamepadActivate);
            const float t1 = GHMax(GHMax(key1->DownDuration, key2->DownDuration), key3->DownDuration);
            nav_activated_by_inputs = CalcTypematicRepeatAmount(t1 - g.IO.DeltaTime, t1, g.IO.KeyRepeatDelay, g.IO.KeyRepeatRate) > 0;
        }
        if (nav_activated_by_code || nav_activated_by_inputs)
        {
            // Set active id so it can be queried by user via IsItemActive(), equivalent of holding the mouse button.
            pressed = true;
            SetActiveID(id, form);
            g.ActiveIdSource = g.NavInputSource;
            if (!(flags & GHUIButtonFlags_NoNavFocus))
                SetFocusID(id, form);
        }
    }

    // Process while held
    bool held = false;
    if (g.ActiveId == id)
    {
        if (g.ActiveIdSource == GHUIInputSource_Mouse)
        {
            if (g.ActiveIdIsJustActivated)
                g.ActiveIdClickOffset = g.IO.MousePos - bb.Min;

            const int mouse_button = g.ActiveIdMouseButton;
            if (mouse_button == -1)
            {
                // Fallback for the rare situation were g.ActiveId was set programmatically or from another widget (e.g. #6304).
                ClearActiveID();
            }
            else if (IsMouseDown(mouse_button, test_owner_id))
            {
                held = true;
            }
            else
            {
                bool release_in = hovered && (flags & GHUIButtonFlags_PressedOnClickRelease) != 0;
                bool release_anywhere = (flags & GHUIButtonFlags_PressedOnClickReleaseAnywhere) != 0;
                if ((release_in || release_anywhere) && !g.DragDropActive)
                {
                    // Report as pressed when releasing the mouse (this is the most common path)
                    bool is_double_click_release = (flags & GHUIButtonFlags_PressedOnDoubleClick) && g.IO.MouseReleased[mouse_button] && g.IO.MouseClickedLastCount[mouse_button] == 2;
                    bool is_repeating_already = (item_flags & GHUIItemFlags_ButtonRepeat) && g.IO.MouseDownDurationPrev[mouse_button] >= g.IO.KeyRepeatDelay; // Repeat mode trumps <on release>
                    bool is_button_avail_or_owned = TestKeyOwner(MouseButtonToKey(mouse_button), test_owner_id);
                    if (!is_double_click_release && !is_repeating_already && is_button_avail_or_owned)
                        pressed = true;
                }
                ClearActiveID();
            }
            if (!(flags & GHUIButtonFlags_NoNavFocus))
                g.NavDisableHighlight = true;
        }
        else if (g.ActiveIdSource == GHUIInputSource_Keyboard || g.ActiveIdSource == GHUIInputSource_Gamepad)
        {
            // When activated using Nav, we hold on the ActiveID until activation button is released
            if (g.NavActivateDownId != id)
                ClearActiveID();
        }
        if (pressed)
            g.ActiveIdHasBeenPressedBefore = true;
    }

    if (out_hovered) *out_hovered = hovered;
    if (out_held) *out_held = held;

    return pressed;
}

GHVec2 buttonLabelTextOffset = GHVec2(0.0f, 0.0f);

void GHUI::SetButtonLabelTextOffset(const GHVec2& offset){
    buttonLabelTextOffset = offset;
}

int GHUI::ButtonEx(const char* label, const GHVec2& size_arg, GHUIButtonFlags flags)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return false;

    GHUIContext& g = *GGHUI;
    const GHUIStyle& style = g.Style;
    const GHUIID id = form->GetID(label);
    const GHVec2 label_size = CalcTextSize(label, NULL, true);

    GHVec2 pos = form->DC.CursorPos;
    if ((flags & GHUIButtonFlags_AlignTextBaseLine) && style.FramePadding.y < form->DC.CurrLineTextBaseOffset) // Try to vertically align buttons that are smaller/have no padding so that text baseline matches (bit hacky, since it shouldn't be a flag)
        pos.y += form->DC.CurrLineTextBaseOffset - style.FramePadding.y;
    GHVec2 size = CalcItemSize(size_arg, label_size.x + style.FramePadding.x * 2.0f, label_size.y + style.FramePadding.y * 2.0f);

    const GHRect bb(pos, pos + size);
    ItemSize(size, style.FramePadding.y);
    if (!ItemAdd(bb, id))
        return false;

    bool hovered, held;
    bool pressed = ButtonBehavior(bb, id, &hovered, &held, flags);

    // Render
    const GHU32 col = GetColorU32((held && hovered) ? GHUICol_ButtonActive : hovered ? GHUICol_ButtonHovered : GHUICol_Button);
    RenderNavHighlight(bb, id);
    RenderFrame(bb.Min, bb.Max, col, true, style.FrameRounding);

    bool longPressed = false;

    if(flags & GHUIButtonFlags_EnableLongPress)
    {
        float ANIM_SPEED = 0.2f;
        float ANIM_START = 0.5f;
        float t_anim = GHSaturate(g.LastActiveIdTimer / ANIM_SPEED);

        if(*GHUI::GetIO().MouseDown && *GHUI::GetIO().MouseDownDuration + 1.0f > t_anim)
        {
            if (g.LastActiveId == id)
            {
                GHU32 color = GetColorU32(GHUICol_Text, (t_anim < ANIM_START ? 0.0f : (t_anim - ANIM_START)) * 0.5f);
                PushClipRect(bb.Min, bb.Max, false);
                if(t_anim < 1.0f)
                {
                    GetFormDrawList()->AddCircleFilled(*GetIO().MouseClickedPos, 
                        (size.x > size.y ? size.x : size.y) * (t_anim < ANIM_START ? 0.0f : (t_anim - ANIM_START) * (1.0f / (1.0f - ANIM_START))), color
                    );
                }
                else GetFormDrawList()->AddRectFilled(bb.Min, bb.Max, color, style.FrameRounding);
                PopClipRect();
            }
        }
        else
        {
            if(pressed && t_anim >= 1.0f && bb.Min.x < GetIO().MousePos.x && bb.Min.y < GetIO().MousePos.y && bb.Max.x > GetIO().MousePos.x && bb.Max.y > GetIO().MousePos.y)
            {
                longPressed = true;
            }
        }
    }

    if (g.LogEnabled)
        LogSetNextTextDecoration("[", "]");
    RenderTextClipped(
        bb.Min + style.FramePadding + buttonLabelTextOffset, bb.Max - style.FramePadding + buttonLabelTextOffset, label, NULL, &label_size, style.ButtonTextAlign, &bb
    );

    // Automatically close popups
    //if (pressed && !(flags & GHUIButtonFlags_DontClosePopups) && (form->Flags & GHUIFormFlags_Popup))
    //    CloseCurrentPopup();

    GHUI_TEST_ENGINE_ITEM_INFO(id, label, g.LastItemData.StatusFlags);
    if(longPressed) return GHUIButtonFlags_MouseButtonRight;
    else if(pressed) return GHUIButtonFlags_MouseButtonLeft;
    else return GHUIButtonFlags_None;
}

bool GHUI::Button(const char* label, const GHVec2& size_arg)
{
    return ButtonEx(label, size_arg, GHUIButtonFlags_None);
}

GHUIButtonFlags GHUI::LongPressButton(const char* label, const GHVec2& size_arg)
{
    return ButtonEx(label, size_arg, GHUIButtonFlags_EnableLongPress);
}

// Small buttons fits within text without additional vertical spacing.
bool GHUI::SmallButton(const char* label)
{
    GHUIContext& g = *GGHUI;
    float backup_padding_y = g.Style.FramePadding.y;
    g.Style.FramePadding.y = 0.0f;
    bool pressed = ButtonEx(label, GHVec2(0, 0), GHUIButtonFlags_AlignTextBaseLine);
    g.Style.FramePadding.y = backup_padding_y;
    return pressed;
}

// Tip: use GHUI::PushID()/PopID() to push indices or pointers in the ID stack.
// Then you can keep 'str_id' empty or the same for all your buttons (instead of creating a string based on a non-string id)
bool GHUI::InvisibleButton(const char* str_id, const GHVec2& size_arg, GHUIButtonFlags flags)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return false;

    // Cannot use zero-size for InvisibleButton(). Unlike Button() there is not way to fallback using the label size.
    GH_ASSERT(size_arg.x != 0.0f && size_arg.y != 0.0f);

    const GHUIID id = form->GetID(str_id);
    GHVec2 size = CalcItemSize(size_arg, 0.0f, 0.0f);
    const GHRect bb(form->DC.CursorPos, form->DC.CursorPos + size);
    ItemSize(size);
    if (!ItemAdd(bb, id))
        return false;

    bool hovered, held;
    bool pressed = ButtonBehavior(bb, id, &hovered, &held, flags);

    GHUI_TEST_ENGINE_ITEM_INFO(id, str_id, g.LastItemData.StatusFlags);
    return pressed;
}

bool GHUI::ArrowButtonEx(const char* str_id, GHUIDir dir, GHVec2 size, GHUIButtonFlags flags)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return false;

    const GHUIID id = form->GetID(str_id);
    const GHRect bb(form->DC.CursorPos, form->DC.CursorPos + size);
    const float default_size = GetFrameHeight();
    ItemSize(size, (size.y >= default_size) ? g.Style.FramePadding.y : -1.0f);
    if (!ItemAdd(bb, id))
        return false;

    bool hovered, held;
    bool pressed = ButtonBehavior(bb, id, &hovered, &held, flags);

    // Render
    const GHU32 bg_col = GetColorU32((held && hovered) ? GHUICol_ButtonActive : hovered ? GHUICol_ButtonHovered : GHUICol_Button);
    const GHU32 text_col = GetColorU32(GHUICol_Text);
    RenderNavHighlight(bb, id);
    RenderFrame(bb.Min, bb.Max, bg_col, true, g.Style.FrameRounding);
    RenderArrow(form->DrawList, bb.Min + GHVec2(GHMax(0.0f, (size.x - g.FontSize) * 0.5f), GHMax(0.0f, (size.y - g.FontSize) * 0.5f)), text_col, dir);

    GHUI_TEST_ENGINE_ITEM_INFO(id, str_id, g.LastItemData.StatusFlags);
    return pressed;
}

bool GHUI::ArrowButton(const char* str_id, GHUIDir dir)
{
    float sz = GetFrameHeight();
    return ArrowButtonEx(str_id, dir, GHVec2(sz, sz), GHUIButtonFlags_None);
}

// Button to close a form
bool GHUI::CloseButton(GHUIID id, const GHVec2& pos)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;

    // Tweak 1: Shrink hit-testing area if button covers an abnormally large proportion of the visible region. That's in order to facilitate moving the form away. (#3825)
    // This may better be applied as a general hit-rect reduction mechanism for all widgets to ensure the area to move form is always accessible?
    const GHRect bb(pos, pos + GHVec2(g.FontSize, g.FontSize));
    GHRect bb_interact = bb;
    const float area_to_visible_ratio = form->OuterRectClipped.GetArea() / bb.GetArea();
    if (area_to_visible_ratio < 1.5f)
        bb_interact.Expand(GHTrunc(bb_interact.GetSize() * -0.25f));

    // Tweak 2: We intentionally allow interaction when clipped so that a mechanical Alt,Right,Activate sequence can always close a form.
    // (this isn't the common behavior of buttons, but it doesn't affect the user because navigation tends to keep items visible in scrolling layer).
    bool is_clipped = !ItemAdd(bb_interact, id);

    bool hovered, held;
    bool pressed = ButtonBehavior(bb_interact, id, &hovered, &held);
    if (is_clipped)
        return pressed;

    // Render
    // FIXME: Clarify this mess
    GHU32 col = GetColorU32(held ? GHUICol_ButtonActive : GHUICol_ButtonHovered);
    GHVec2 center = bb.GetCenter();
    if (hovered)
        form->DrawList->AddCircleFilled(center, GHMax(2.0f, g.FontSize * 0.5f + 1.0f), col);

    float cross_extent = g.FontSize * 0.5f * 0.7071f - 1.0f;
    GHU32 cross_col = GetColorU32(GHUICol_Text);
    center -= GHVec2(0.5f, 0.5f);
    form->DrawList->AddLine(center + GHVec2(+cross_extent, +cross_extent), center + GHVec2(-cross_extent, -cross_extent), cross_col, 1.0f);
    form->DrawList->AddLine(center + GHVec2(+cross_extent, -cross_extent), center + GHVec2(-cross_extent, +cross_extent), cross_col, 1.0f);

    return pressed;
}

bool GHUI::CollapseButton(GHUIID id, const GHVec2& pos)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;

    GHRect bb(pos, pos + GHVec2(g.FontSize, g.FontSize));
    bool is_clipped = !ItemAdd(bb, id);
    bool hovered, held;
    bool pressed = ButtonBehavior(bb, id, &hovered, &held, GHUIButtonFlags_None);
    if (is_clipped)
        return pressed;

    // Render
    GHU32 bg_col = GetColorU32((held && hovered) ? GHUICol_ButtonActive : hovered ? GHUICol_ButtonHovered : GHUICol_Button);
    GHU32 text_col = GetColorU32(GHUICol_Text);
    if (hovered || held)
        form->DrawList->AddCircleFilled(bb.GetCenter() + GHVec2(0.0f, -0.5f), g.FontSize * 0.5f + 1.0f, bg_col);
    RenderArrow(form->DrawList, bb.Min, text_col, form->Collapsed ? GHUIDir_Right : GHUIDir_Down, 1.0f);

    // Switch to moving the form after mouse is moved beyond the initial drag threshold
    if (IsItemActive() && IsMouseDragging(0))
        StartMouseMovingForm(form);

    return pressed;
}

GHUIID GHUI::GetFormScrollbarID(GHUIForm* form, GHUIAxis axis)
{
    return form->GetID(axis == GHUIAxis_X ? "#SCROLLX" : "#SCROLLY");
}

// Return scrollbar rectangle, must only be called for corresponding axis if form->ScrollbarX/Y is set.
GHRect GHUI::GetFormScrollbarRect(GHUIForm* form, GHUIAxis axis)
{
    const GHRect outer_rect = form->Rect();
    const GHRect inner_rect = form->InnerRect;
    const float border_size = form->FormBorderSize;
    const float scrollbar_size = form->ScrollbarSizes[axis ^ 1]; // (ScrollbarSizes.x = width of Y scrollbar; ScrollbarSizes.y = height of X scrollbar)
    GH_ASSERT(scrollbar_size > 0.0f);
    if (axis == GHUIAxis_X)
        return GHRect(inner_rect.Min.x, GHMax(outer_rect.Min.y, outer_rect.Max.y - border_size - scrollbar_size), inner_rect.Max.x - border_size, outer_rect.Max.y - border_size);
    else
        return GHRect(GHMax(outer_rect.Min.x, outer_rect.Max.x - border_size - scrollbar_size), inner_rect.Min.y, outer_rect.Max.x - border_size, inner_rect.Max.y - border_size);
}

void GHUI::Scrollbar(GHUIAxis axis)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    const GHUIID id = GetFormScrollbarID(form, axis);

    // Calculate scrollbar bounding box
    GHRect bb = GetFormScrollbarRect(form, axis);
    GHDrawFlags rounding_corners = GHDrawFlags_RoundCornersNone;
    if (axis == GHUIAxis_X)
    {
        rounding_corners |= GHDrawFlags_RoundCornersBottomLeft;
        if (!form->ScrollbarY)
            rounding_corners |= GHDrawFlags_RoundCornersBottomRight;
    }
    else
    {
        if ((form->Flags & GHUIFormFlags_NoTitleBar) && !(form->Flags & GHUIFormFlags_MenuBar))
            rounding_corners |= GHDrawFlags_RoundCornersTopRight;
        if (!form->ScrollbarX)
            rounding_corners |= GHDrawFlags_RoundCornersBottomRight;
    }
    float size_avail = form->InnerRect.Max[axis] - form->InnerRect.Min[axis];
    float size_contents = form->ContentSize[axis] + form->FormPadding[axis] * 2.0f;
    GHS64 scroll = (GHS64)form->Scroll[axis];
    ScrollbarEx(bb, id, axis, &scroll, (GHS64)size_avail, (GHS64)size_contents, rounding_corners);
    form->Scroll[axis] = (float)scroll;
}

// Vertical/Horizontal scrollbar
// The entire piece of code below is rather confusing because:
// - We handle absolute seeking (when first clicking outside the grab) and relative manipulation (afterward or when clicking inside the grab)
// - We store values as normalized ratio and in a form that allows the form content to change while we are holding on a scrollbar
// - We handle both horizontal and vertical scrollbars, which makes the terminology not ideal.
// Still, the code should probably be made simpler..
bool GHUI::ScrollbarEx(const GHRect& bb_frame, GHUIID id, GHUIAxis axis, GHS64* p_scroll_v, GHS64 size_avail_v, GHS64 size_contents_v, GHDrawFlags flags)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    if (form->SkipItems)
        return false;

    const float bb_frame_width = bb_frame.GetWidth();
    const float bb_frame_height = bb_frame.GetHeight();
    if (bb_frame_width <= 0.0f || bb_frame_height <= 0.0f)
        return false;

    // When we are too small, start hiding and disabling the grab (this reduce visual noise on very small form and facilitate using the form resize grab)
    float alpha = 1.0f;
    if ((axis == GHUIAxis_Y) && bb_frame_height < g.FontSize + g.Style.FramePadding.y * 2.0f)
        alpha = GHSaturate((bb_frame_height - g.FontSize) / (g.Style.FramePadding.y * 2.0f));
    if (alpha <= 0.0f)
        return false;

    const GHUIStyle& style = g.Style;
    const bool allow_interaction = (alpha >= 1.0f);

    GHRect bb = bb_frame;
    bb.Expand(GHVec2(-GHClamp(GH_TRUNC((bb_frame_width - 2.0f) * 0.5f), 0.0f, 3.0f), -GHClamp(GH_TRUNC((bb_frame_height - 2.0f) * 0.5f), 0.0f, 3.0f)));

    // V denote the main, longer axis of the scrollbar (= height for a vertical scrollbar)
    const float scrollbar_size_v = (axis == GHUIAxis_X) ? bb.GetWidth() : bb.GetHeight();

    // Calculate the height of our grabbable box. It generally represent the amount visible (vs the total scrollable amount)
    // But we maintain a minimum size in pixel to allow for the user to still aim inside.
    GH_ASSERT(GHMax(size_contents_v, size_avail_v) > 0.0f); // Adding this assert to check if the GHMax(XXX,1.0f) is still needed. PLEASE CONTACT ME if this triggers.
    const GHS64 win_size_v = GHMax(GHMax(size_contents_v, size_avail_v), (GHS64)1);
    const float grab_h_pixels = GHClamp(scrollbar_size_v * ((float)size_avail_v / (float)win_size_v), style.GrabMinSize, scrollbar_size_v);
    const float grab_h_norm = grab_h_pixels / scrollbar_size_v;

    // Handle input right away. None of the code of Begin() is relying on scrolling position before calling Scrollbar().
    bool held = false;
    bool hovered = false;
    ItemAdd(bb_frame, id, NULL, GHUIItemFlags_NoNav);
    ButtonBehavior(bb, id, &hovered, &held, GHUIButtonFlags_NoNavFocus);

    const GHS64 scroll_max = GHMax((GHS64)1, size_contents_v - size_avail_v);
    float scroll_ratio = GHSaturate((float)*p_scroll_v / (float)scroll_max);
    float grab_v_norm = scroll_ratio * (scrollbar_size_v - grab_h_pixels) / scrollbar_size_v; // Grab position in normalized space
    if (held && allow_interaction && grab_h_norm < 1.0f)
    {
        const float scrollbar_pos_v = bb.Min[axis];
        const float mouse_pos_v = g.IO.MousePos[axis];

        // Click position in scrollbar normalized space (0.0f->1.0f)
        const float clicked_v_norm = GHSaturate((mouse_pos_v - scrollbar_pos_v) / scrollbar_size_v);
        SetHoveredID(id);

        bool seek_absolute = false;
        if (g.ActiveIdIsJustActivated)
        {
            // On initial click calculate the distance between mouse and the center of the grab
            seek_absolute = (clicked_v_norm < grab_v_norm || clicked_v_norm > grab_v_norm + grab_h_norm);
            if (seek_absolute)
                g.ScrollbarClickDeltaToGrabCenter = 0.0f;
            else
                g.ScrollbarClickDeltaToGrabCenter = clicked_v_norm - grab_v_norm - grab_h_norm * 0.5f;
        }

        // Apply scroll (p_scroll_v will generally point on one member of form->Scroll)
        // It is ok to modify Scroll here because we are being called in Begin() after the calculation of ContentSize and before setting up our starting position
        const float scroll_v_norm = GHSaturate((clicked_v_norm - g.ScrollbarClickDeltaToGrabCenter - grab_h_norm * 0.5f) / (1.0f - grab_h_norm));
        *p_scroll_v = (GHS64)(scroll_v_norm * scroll_max);

        // Update values for rendering
        scroll_ratio = GHSaturate((float)*p_scroll_v / (float)scroll_max);
        grab_v_norm = scroll_ratio * (scrollbar_size_v - grab_h_pixels) / scrollbar_size_v;

        // Update distance to grab now that we have seeked and saturated
        if (seek_absolute)
            g.ScrollbarClickDeltaToGrabCenter = clicked_v_norm - grab_v_norm - grab_h_norm * 0.5f;
    }

    // Render
    const GHU32 bg_col = GetColorU32(GHUICol_ScrollbarBg);
    const GHU32 grab_col = GetColorU32(held ? GHUICol_ScrollbarGrabActive : hovered ? GHUICol_ScrollbarGrabHovered : GHUICol_ScrollbarGrab, alpha);
    form->DrawList->AddRectFilled(bb_frame.Min, bb_frame.Max, bg_col, form->FormRounding, flags);
    GHRect grab_rect;
    if (axis == GHUIAxis_X)
        grab_rect = GHRect(GHLerp(bb.Min.x, bb.Max.x, grab_v_norm), bb.Min.y, GHLerp(bb.Min.x, bb.Max.x, grab_v_norm) + grab_h_pixels, bb.Max.y);
    else
        grab_rect = GHRect(bb.Min.x, GHLerp(bb.Min.y, bb.Max.y, grab_v_norm), bb.Max.x, GHLerp(bb.Min.y, bb.Max.y, grab_v_norm) + grab_h_pixels);
    form->DrawList->AddRectFilled(grab_rect.Min, grab_rect.Max, grab_col, style.ScrollbarRounding);

    return held;
}

void GHUI::Image(GHTextureID user_texture_id, const GHVec2& size, const GHVec2& uv0, const GHVec2& uv1, const GHVec4& tint_col, const GHVec4& border_col)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return;

    GHRect bb(form->DC.CursorPos, form->DC.CursorPos + size);
    if (border_col.w > 0.0f)
        bb.Max += GHVec2(2, 2);
    ItemSize(bb);
    if (!ItemAdd(bb, 0))
        return;

    if (border_col.w > 0.0f)
    {
        form->DrawList->AddRect(bb.Min, bb.Max, GetColorU32(border_col), 0.0f);
        form->DrawList->AddImage(user_texture_id, bb.Min + GHVec2(1, 1), bb.Max - GHVec2(1, 1), uv0, uv1, GetColorU32(tint_col));
    }
    else
    {
        form->DrawList->AddImage(user_texture_id, bb.Min, bb.Max, uv0, uv1, GetColorU32(tint_col));
    }
}

// ImageButton() is flawed as 'id' is always derived from 'texture_id' (see #2464 #1390)
// We provide this internal helper to write your own variant while we figure out how to redesign the public ImageButton() API.
bool GHUI::ImageButtonEx(GHUIID id, GHTextureID texture_id, const GHVec2& image_size, const GHVec2& uv0, const GHVec2& uv1, const GHVec4& bg_col, const GHVec4& tint_col, GHUIButtonFlags flags)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return false;

    const GHVec2 padding = g.Style.FramePadding;
    const GHRect bb(form->DC.CursorPos, form->DC.CursorPos + image_size + padding * 2.0f);
    ItemSize(bb);
    if (!ItemAdd(bb, id))
        return false;

    bool hovered, held;
    bool pressed = ButtonBehavior(bb, id, &hovered, &held, flags);

    // Render
    const GHU32 col = GetColorU32((held && hovered) ? GHUICol_ButtonActive : hovered ? GHUICol_ButtonHovered : GHUICol_Button);
    RenderNavHighlight(bb, id);
    RenderFrame(bb.Min, bb.Max, col, true, GHClamp((float)GHMin(padding.x, padding.y), 0.0f, g.Style.FrameRounding));
    if (bg_col.w > 0.0f)
        form->DrawList->AddRectFilled(bb.Min + padding, bb.Max - padding, GetColorU32(bg_col));
    form->DrawList->AddImage(texture_id, bb.Min + padding, bb.Max - padding, uv0, uv1, GetColorU32(tint_col));

    return pressed;
}

// Note that ImageButton() adds style.FramePadding*2.0f to provided size. This is in order to facilitate fitting an image in a button.
bool GHUI::ImageButton(const char* str_id, GHTextureID user_texture_id, const GHVec2& image_size, const GHVec2& uv0, const GHVec2& uv1, const GHVec4& bg_col, const GHVec4& tint_col)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    if (form->SkipItems)
        return false;

    return ImageButtonEx(form->GetID(str_id), user_texture_id, image_size, uv0, uv1, bg_col, tint_col);
}

#ifndef GHUI_DISABLE_OBSOLETE_FUNCTIONS
// Legacy API obsoleted in 1.89. Two differences with new ImageButton()
// - new ImageButton() requires an explicit 'const char* str_id'    Old ImageButton() used opaque imTextureId (created issue with: multiple buttons with same image, transient texture id values, opaque computation of ID)
// - new ImageButton() always use style.FramePadding                Old ImageButton() had an override argument.
// If you need to change padding with new ImageButton() you can use PushStyleVar(GHUIStyleVar_FramePadding, value), consistent with other Button functions.
bool GHUI::ImageButton(GHTextureID user_texture_id, const GHVec2& size, const GHVec2& uv0, const GHVec2& uv1, int frame_padding, const GHVec4& bg_col, const GHVec4& tint_col)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    if (form->SkipItems)
        return false;

    // Default to using texture ID as ID. User can still push string/integer prefixes.
    PushID((void*)(intptr_t)user_texture_id);
    const GHUIID id = form->GetID("#image");
    PopID();

    if (frame_padding >= 0)
        PushStyleVar(GHUIStyleVar_FramePadding, GHVec2((float)frame_padding, (float)frame_padding));
    bool ret = ImageButtonEx(id, user_texture_id, size, uv0, uv1, bg_col, tint_col);
    if (frame_padding >= 0)
        PopStyleVar();
    return ret;
}
#endif // #ifndef GHUI_DISABLE_OBSOLETE_FUNCTIONS

bool GHUI::ToggleSwitch(const char* label, bool* v)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return false;

    GHUIContext& g = *GGHUI;
    const GHUIStyle& style = g.Style;
    const GHUIID id = form->GetID(label);

    const char* label_display_end = label;
    while (*label_display_end != '\0' && !(label_display_end[0] == '#' && label_display_end[1] == '#'))
        label_display_end++;

    const float height = GetFrameHeight();
    const float width = height * 1.8f;
    const GHVec2 pos = form->DC.CursorPos;
    const GHVec2 text_size = CalcTextSize(label, label_display_end, false, 0.0f);

    float bb_height = std::max(height, text_size.y);
    GHRect box_bb(pos, pos + GHVec2(width, bb_height));
    GHRect clickable_bb(pos, pos + GHVec2(width + style.ItemInnerSpacing.x + text_size.x, bb_height));

    ItemSize(clickable_bb, style.FramePadding.y);
    if (!ItemAdd(clickable_bb, id))
        return false;

    RenderNavHighlight(clickable_bb, id);

    bool hovered, held;
    bool pressed = ButtonBehavior(clickable_bb, id, &hovered, &held);

    if (IsItemFocused() && (IsKeyPressed(GHUIKey_Space) || IsKeyPressed(GHUIKey_Enter)))
        pressed = true;

    if (pressed)
    {
        *v = !(*v);
        MarkItemEdited(id);
    }

    GHUIStorage* storage = GHUI::GetStateStorage();
    float anim_t = storage->GetFloat(id, *v ? 1.0f : 0.0f);
    float target = *v ? 1.0f : 0.0f;
    anim_t = anim_t + (target - anim_t) * 0.4f;
    storage->SetFloat(id, anim_t);

    GHVec4 col_on  = GGHUI->Style.Colors[GHUICol_CheckMark];
    GHVec4 col_off = GHVec4(47/255.0f, 46/255.0f, 50/255.0f, 1.0f);
    GHVec4 bg      = GHVec4(
        col_off.x + (col_on.x - col_off.x) * anim_t,
        col_off.y + (col_on.y - col_off.y) * anim_t,
        col_off.z + (col_on.z - col_off.z) * anim_t,
        1.0f
    );

    float alpha = 150.0f + 105.0f * anim_t;
    GHU32 bg_col = GH_COL32((int)(bg.x*255), (int)(bg.y*255), (int)(bg.z*255), (int)alpha);
    form->DrawList->AddRectFilled(box_bb.Min, box_bb.Max, bg_col, height * 0.5f);

    float knob_radius = height * 0.45f;
    float knob_x = (box_bb.Min.x + knob_radius + 2) + ((box_bb.Max.x - knob_radius - 2) - (box_bb.Min.x + knob_radius + 2)) * anim_t;
    GHVec2 knob_center(knob_x, pos.y + height * 0.5f);

    float deform = sin(anim_t * 3.1415f) * 0.2f;
    float radius_x = knob_radius * (1.0f + deform);
    float radius_y = knob_radius * (1.0f - deform);

    form->DrawList->AddEllipseFilled(knob_center, radius_x, radius_y, GetColorU32(GHUICol_Text));

    if (label != label_display_end)
    {
        GHVec2 label_pos(box_bb.Max.x + style.ItemInnerSpacing.x, pos.y + (bb_height - text_size.y) * 0.5f);
        RenderText(label_pos, label, label_display_end);
    }

    return pressed;
}

bool GHUI::Checkbox(const char* label, bool* v)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return false;

    GHUIContext& g = *GGHUI;
    const GHUIStyle& style = g.Style;
    const GHUIID id = form->GetID(label);
    const GHVec2 label_size = CalcTextSize(label, NULL, true);

    const float square_sz = GetFrameHeight();
    const GHVec2 pos = form->DC.CursorPos;
    const GHRect total_bb(pos, pos + GHVec2(square_sz + (label_size.x > 0.0f ? style.ItemInnerSpacing.x + label_size.x : 0.0f), label_size.y + style.FramePadding.y * 2.0f));
    ItemSize(total_bb, style.FramePadding.y);
    if (!ItemAdd(total_bb, id))
    {
        GHUI_TEST_ENGINE_ITEM_INFO(id, label, g.LastItemData.StatusFlags | GHUIItemStatusFlags_Checkable | (*v ? GHUIItemStatusFlags_Checked : 0));
        return false;
    }

    bool hovered, held;
    bool pressed = ButtonBehavior(total_bb, id, &hovered, &held);
    if (pressed)
    {
        *v = !(*v);
        MarkItemEdited(id);
    }

    const GHRect check_bb(pos, pos + GHVec2(square_sz, square_sz));
    RenderNavHighlight(total_bb, id);
    RenderFrame(check_bb.Min, check_bb.Max, GetColorU32((held && hovered) ? GHUICol_FrameBgActive : hovered ? GHUICol_FrameBgHovered : GHUICol_FrameBg), true, style.FrameRounding);
    GHU32 check_col = GetColorU32(GHUICol_CheckMark);
    bool mixed_value = (g.LastItemData.InFlags & GHUIItemFlags_MixedValue) != 0;
    if (mixed_value)
    {
        // Undocumented tristate/mixed/indeterminate checkbox (#2644)
        // This may seem awkwardly designed because the aim is to make GHUIItemFlags_MixedValue supported by all widgets (not just checkbox)
        GHVec2 pad(GHMax(1.0f, GH_TRUNC(square_sz / 3.6f)), GHMax(1.0f, GH_TRUNC(square_sz / 3.6f)));
        form->DrawList->AddRectFilled(check_bb.Min + pad, check_bb.Max - pad, check_col, style.FrameRounding);
    }
    else if (*v)
    {
        const float pad = GHMax(1.0f, GH_TRUNC(square_sz / 6.0f));
        RenderCheckMark(form->DrawList, check_bb.Min + GHVec2(pad, pad), check_col, square_sz - pad * 2.0f);
    }

    GHVec2 label_pos = GHVec2(check_bb.Max.x + style.ItemInnerSpacing.x, check_bb.Min.y + style.FramePadding.y);
    if (g.LogEnabled)
        LogRenderedText(&label_pos, mixed_value ? "[~]" : *v ? "[x]" : "[ ]");
    if (label_size.x > 0.0f)
        RenderText(label_pos, label);

    GHUI_TEST_ENGINE_ITEM_INFO(id, label, g.LastItemData.StatusFlags | GHUIItemStatusFlags_Checkable | (*v ? GHUIItemStatusFlags_Checked : 0));
    return pressed;
}

template<typename T>
bool GHUI::CheckboxFlagsT(const char* label, T* flags, T flags_value)
{
    bool all_on = (*flags & flags_value) == flags_value;
    bool any_on = (*flags & flags_value) != 0;
    bool pressed;
    if (!all_on && any_on)
    {
        GHUIContext& g = *GGHUI;
        g.NextItemData.ItemFlags |= GHUIItemFlags_MixedValue;
        pressed = Checkbox(label, &all_on);
    }
    else
    {
        pressed = Checkbox(label, &all_on);

    }
    if (pressed)
    {
        if (all_on)
            *flags |= flags_value;
        else
            *flags &= ~flags_value;
    }
    return pressed;
}

bool GHUI::CheckboxFlags(const char* label, int* flags, int flags_value)
{
    return CheckboxFlagsT(label, flags, flags_value);
}

bool GHUI::CheckboxFlags(const char* label, unsigned int* flags, unsigned int flags_value)
{
    return CheckboxFlagsT(label, flags, flags_value);
}

bool GHUI::CheckboxFlags(const char* label, GHS64* flags, GHS64 flags_value)
{
    return CheckboxFlagsT(label, flags, flags_value);
}

bool GHUI::CheckboxFlags(const char* label, GHU64* flags, GHU64 flags_value)
{
    return CheckboxFlagsT(label, flags, flags_value);
}

bool GHUI::RadioButton(const char* label, bool active)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return false;

    GHUIContext& g = *GGHUI;
    const GHUIStyle& style = g.Style;
    const GHUIID id = form->GetID(label);
    const GHVec2 label_size = CalcTextSize(label, NULL, true);

    const float square_sz = GetFrameHeight();
    const GHVec2 pos = form->DC.CursorPos;
    const GHRect check_bb(pos, pos + GHVec2(square_sz, square_sz));
    const GHRect total_bb(pos, pos + GHVec2(square_sz + (label_size.x > 0.0f ? style.ItemInnerSpacing.x + label_size.x : 0.0f), label_size.y + style.FramePadding.y * 2.0f));
    ItemSize(total_bb, style.FramePadding.y);
    if (!ItemAdd(total_bb, id))
        return false;

    GHVec2 center = check_bb.GetCenter();
    center.x = GH_ROUND(center.x);
    center.y = GH_ROUND(center.y);
    const float radius = (square_sz - 1.0f) * 0.5f;

    bool hovered, held;
    bool pressed = ButtonBehavior(total_bb, id, &hovered, &held);
    if (pressed)
        MarkItemEdited(id);

    RenderNavHighlight(total_bb, id);
    const int num_segment = form->DrawList->_CalcCircleAutoSegmentCount(radius);
    form->DrawList->AddCircleFilled(center, radius, GetColorU32((held && hovered) ? GHUICol_FrameBgActive : hovered ? GHUICol_FrameBgHovered : GHUICol_FrameBg), num_segment);
    if (active)
    {
        const float pad = GHMax(1.0f, GH_TRUNC(square_sz / 6.0f));
        form->DrawList->AddCircleFilled(center, radius - pad, GetColorU32(GHUICol_CheckMark));
    }

    if (style.FrameBorderSize > 0.0f)
    {
        form->DrawList->AddCircle(center + GHVec2(1, 1), radius, GetColorU32(GHUICol_BorderShadow), num_segment, style.FrameBorderSize);
        form->DrawList->AddCircle(center, radius, GetColorU32(GHUICol_Border), num_segment, style.FrameBorderSize);
    }

    GHVec2 label_pos = GHVec2(check_bb.Max.x + style.ItemInnerSpacing.x, check_bb.Min.y + style.FramePadding.y);
    if (g.LogEnabled)
        LogRenderedText(&label_pos, active ? "(x)" : "( )");
    if (label_size.x > 0.0f)
        RenderText(label_pos, label);

    GHUI_TEST_ENGINE_ITEM_INFO(id, label, g.LastItemData.StatusFlags);
    return pressed;
}

// FIXME: This would work nicely if it was a public template, e.g. 'template<T> RadioButton(const char* label, T* v, T v_button)', but I'm not sure how we would expose it..
bool GHUI::RadioButton(const char* label, int* v, int v_button)
{
    const bool pressed = RadioButton(label, *v == v_button);
    if (pressed)
        *v = v_button;
    return pressed;
}

bool GHUI::Spinner(const GHU32& color)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return false;

    GHUIContext& g = *GGHUI;
    const GHUIStyle& style = g.Style;

    constexpr float radius = 10.0f;
    constexpr int thickness = 5;

    GHVec2 pos = form->DC.CursorPos;
    GHVec2 size((radius * 2.0f) + style.FramePadding.x * 2.0f,
                (radius * 2.0f) + style.FramePadding.y * 2.0f);

    const GHRect bb(pos, {pos.x + size.x, pos.y + size.y});
    ItemSize(bb);
    if (!ItemAdd(bb, 0))
        return false;

    const GHVec2 center = {
        pos.x + style.FramePadding.x + radius,
        pos.y + style.FramePadding.y + radius
    };

    const float start_angle = -GH_PI / 2.0f;
    const int num_detents = 5;
    const int skip_detents = 3;
    const float period = 5.0f;
    const float t = GHFmod(g.Time, period) / period;

    auto easeInOutSine = [](float x) {
        return -(cos(GH_PI * x) - 1.0f) * 0.5f;
    };

    auto lerp = [](float x0, float x1, float t) {
        return (1.0f - t) * x0 + t * x1;
    };

    auto interval = [&](float T0, float T1, auto tween) {
        return [=](float t){
            return t < T0 ? 0.0f : t > T1 ? 1.0f : tween((t - T0) / (T1 - T0));
        };
    };

    auto sawtooth = [](int T, float t) {
        return GHFmod((float)T * t, 1.0f);
    };

    auto stroke_head_tween = [&](float t) {
        t = sawtooth(num_detents, t);
        return interval(0.0f, 0.5f, easeInOutSine)(t);
    };

    auto stroke_tail_tween = [&](float t) {
        t = sawtooth(num_detents, t);
        return interval(0.5f, 1.0f, easeInOutSine)(t);
    };

    auto step_tween = [&](float t) {
        return floor(lerp(0.0f, (float)num_detents, t));
    };

    auto rotation_tween = [&](float t) {
        return sawtooth(num_detents, t);
    };

    const float head_value = stroke_head_tween(t);
    const float tail_value = stroke_tail_tween(t);
    const float step_value = step_tween(t);
    const float rotation_value = rotation_tween(t);

    const float min_arc =  30.0f / 360.0f * 2.0f * GH_PI;
    const float max_arc = 270.0f / 360.0f * 2.0f * GH_PI;
    const float step_offset = skip_detents * 2.0f * GH_PI / num_detents;
    const float rotation_compensation = GHFmod(4.0f * GH_PI - step_offset - max_arc, 2.0f * GH_PI);

    const float a_min = start_angle + tail_value * max_arc + rotation_value * rotation_compensation - step_value * step_offset;
    const float a_max = a_min + (head_value - tail_value) * max_arc + min_arc;

    form->DrawList->PathClear();

    int num_segments = 24;
    for (int i = 0; i < num_segments; i++)
    {
        const float a = a_min + ((float)i / (float)num_segments) * (a_max - a_min);
        form->DrawList->PathLineTo({center.x + GHCos(a) * radius,
                                    center.y + GHSin(a) * radius});
    }

    form->DrawList->PathStroke(color, false, thickness);

    return true;
}

// size_arg (for each axis) < 0.0f: align to end, 0.0f: auto, > 0.0f: specified size
void GHUI::ProgressBar(float fraction, const GHVec2& size_arg, const char* overlay)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return;

    GHUIContext& g = *GGHUI;
    const GHUIStyle& style = g.Style;

    GHVec2 pos = form->DC.CursorPos;
    GHVec2 size = CalcItemSize(size_arg, CalcItemWidth(), g.FontSize + style.FramePadding.y * 2.0f);
    GHRect bb(pos, pos + size);
    ItemSize(size, style.FramePadding.y);
    if (!ItemAdd(bb, 0))
        return;

    // Render
    fraction = GHSaturate(fraction);
    RenderFrame(bb.Min, bb.Max, GetColorU32(GHUICol_FrameBg), true, style.FrameRounding);
    bb.Expand(GHVec2(-style.FrameBorderSize, -style.FrameBorderSize));
    const GHVec2 fill_br = GHVec2(GHLerp(bb.Min.x, bb.Max.x, fraction), bb.Max.y);
    RenderRectFilledRangeH(form->DrawList, bb, GetColorU32(GHUICol_PlotHistogram), 0.0f, fraction, style.FrameRounding);

    // Default displaying the fraction as percentage string, but user can override it
    char overlay_buf[32];
    if (!overlay)
    {
        GHFormatString(overlay_buf, GH_ARRAYSIZE(overlay_buf), "%.0f%%", fraction * 100 + 0.01f);
        overlay = overlay_buf;
    }

    GHVec2 overlay_size = CalcTextSize(overlay, NULL);
    if (overlay_size.x > 0.0f)
        RenderTextClipped(GHVec2(GHClamp(fill_br.x + style.ItemSpacing.x, bb.Min.x, bb.Max.x - overlay_size.x - style.ItemInnerSpacing.x), bb.Min.y), bb.Max, overlay, NULL, &overlay_size, GHVec2(0.0f, 0.5f), &bb);
}

void GHUI::Bullet()
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return;

    GHUIContext& g = *GGHUI;
    const GHUIStyle& style = g.Style;
    const float line_height = GHMax(GHMin(form->DC.CurrLineSize.y, g.FontSize + style.FramePadding.y * 2), g.FontSize);
    const GHRect bb(form->DC.CursorPos, form->DC.CursorPos + GHVec2(g.FontSize, line_height));
    ItemSize(bb);
    if (!ItemAdd(bb, 0))
    {
        SameLine(0, style.FramePadding.x * 2);
        return;
    }

    // Render and stay on same line
    GHU32 text_col = GetColorU32(GHUICol_Text);
    RenderBullet(form->DrawList, bb.Min + GHVec2(style.FramePadding.x + g.FontSize * 0.5f, line_height * 0.5f), text_col);
    SameLine(0, style.FramePadding.x * 2.0f);
}

//-------------------------------------------------------------------------
// [SECTION] Widgets: Low-level Layout helpers
//-------------------------------------------------------------------------
// - Spacing()
// - Dummy()
// - NewLine()
// - AlignTextToFramePadding()
// - SeparatorEx() [Internal]
// - Separator()
// - SplitterBehavior() [Internal]
// - ShrinkWidths() [Internal]
//-------------------------------------------------------------------------

void GHUI::Spacing()
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return;
    ItemSize(GHVec2(0, 0));
}

void GHUI::Dummy(const GHVec2& size)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return;

    const GHRect bb(form->DC.CursorPos, form->DC.CursorPos + size);
    ItemSize(size);
    ItemAdd(bb, 0);
}

void GHUI::NewLine()
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return;

    GHUIContext& g = *GGHUI;
    const GHUILayoutType backup_layout_type = form->DC.LayoutType;
    form->DC.LayoutType = GHUILayoutType_Vertical;
    form->DC.IsSameLine = false;
    if (form->DC.CurrLineSize.y > 0.0f)     // In the event that we are on a line with items that is smaller that FontSize high, we will preserve its height.
        ItemSize(GHVec2(0, 0));
    else
        ItemSize(GHVec2(0.0f, g.FontSize));
    form->DC.LayoutType = backup_layout_type;
}

void GHUI::AlignTextToFramePadding()
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return;

    GHUIContext& g = *GGHUI;
    form->DC.CurrLineSize.y = GHMax(form->DC.CurrLineSize.y, g.FontSize + g.Style.FramePadding.y * 2);
    form->DC.CurrLineTextBaseOffset = GHMax(form->DC.CurrLineTextBaseOffset, g.Style.FramePadding.y);
}

// Horizontal/vertical separating line
// FIXME: Surprisingly, this seemingly trivial widget is a victim of many different legacy/tricky layout issues.
// Note how thickness == 1.0f is handled specifically as not moving CursorPos by 'thickness', but other values are.
void GHUI::SeparatorEx(GHUISeparatorFlags flags, float thickness)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return;

    GHUIContext& g = *GGHUI;
    GH_ASSERT(GHIsPowerOfTwo(flags & (GHUISeparatorFlags_Horizontal | GHUISeparatorFlags_Vertical)));   // Check that only 1 option is selected
    GH_ASSERT(thickness > 0.0f);

    if (flags & GHUISeparatorFlags_Vertical)
    {
        // Vertical separator, for menu bars (use current line height).
        float y1 = form->DC.CursorPos.y;
        float y2 = form->DC.CursorPos.y + form->DC.CurrLineSize.y;
        const GHRect bb(GHVec2(form->DC.CursorPos.x, y1), GHVec2(form->DC.CursorPos.x + thickness, y2));
        ItemSize(GHVec2(thickness, 0.0f));
        if (!ItemAdd(bb, 0))
            return;

        // Draw
        form->DrawList->AddRectFilled(bb.Min, bb.Max, GetColorU32(GHUICol_Separator));
        if (g.LogEnabled)
            LogText(" |");
    }
    else if (flags & GHUISeparatorFlags_Horizontal)
    {
        // Horizontal Separator
        float x1 = form->DC.CursorPos.x;
        float x2 = form->WorkRect.Max.x;

        // Preserve legacy behavior inside Columns()
        // Before Tables API happened, we relied on Separator() to span all columns of a Columns() set.
        // We currently don't need to provide the same feature for tables because tables naturally have border features.
        GHUIOldColumns* columns = (flags & GHUISeparatorFlags_SpanAllColumns) ? form->DC.CurrentColumns : NULL;
        if (columns)
        {
            x1 = form->Pos.x + form->DC.Indent.x; // Used to be Pos.x before 2023/10/03
            x2 = form->Pos.x + form->Size.x;
            PushColumnsBackground();
        }

        // We don't provide our width to the layout so that it doesn't get feed back into AutoFit
        // FIXME: This prevents ->CursorMaxPos based bounding box evaluation from working (e.g. TableEndCell)
        const float thickness_for_layout = (thickness == 1.0f) ? 0.0f : thickness; // FIXME: See 1.70/1.71 Separator() change: makes legacy 1-px separator not affect layout yet. Should change.
        const GHRect bb(GHVec2(x1, form->DC.CursorPos.y), GHVec2(x2, form->DC.CursorPos.y + thickness));
        ItemSize(GHVec2(0.0f, thickness_for_layout));

        if (ItemAdd(bb, 0))
        {
            // Draw
            form->DrawList->AddRectFilled(bb.Min, bb.Max, GetColorU32(GHUICol_Separator));
            if (g.LogEnabled)
                LogRenderedText(&bb.Min, "--------------------------------\n");

        }
        if (columns)
        {
            PopColumnsBackground();
            columns->LineMinY = form->DC.CursorPos.y;
        }
    }
}

void GHUI::Separator()
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    if (form->SkipItems)
        return;

    // Those flags should eventually be configurable by the user
    // FIXME: We cannot g.Style.SeparatorTextBorderSize for thickness as it relates to SeparatorText() which is a decorated separator, not defaulting to 1.0f.
    GHUISeparatorFlags flags = (form->DC.LayoutType == GHUILayoutType_Horizontal) ? GHUISeparatorFlags_Vertical : GHUISeparatorFlags_Horizontal;

    // Only applies to legacy Columns() api as they relied on Separator() a lot.
    if (form->DC.CurrentColumns)
        flags |= GHUISeparatorFlags_SpanAllColumns;

    SeparatorEx(flags, 1.0f);
}

void GHUI::SeparatorTextEx(GHUIID id, const char* label, const char* label_end, float extra_w)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    GHUIStyle& style = g.Style;

    const GHVec2 label_size = CalcTextSize(label, label_end, false);
    const GHVec2 pos = form->DC.CursorPos;
    const GHVec2 padding = style.SeparatorTextPadding;

    const float separator_thickness = style.SeparatorTextBorderSize;
    const GHVec2 min_size(label_size.x + extra_w + padding.x * 2.0f, GHMax(label_size.y + padding.y * 2.0f, separator_thickness));
    const GHRect bb(pos, GHVec2(form->WorkRect.Max.x, pos.y + min_size.y));
    const float text_baseline_y = GHTrunc((bb.GetHeight() - label_size.y) * style.SeparatorTextAlign.y + 0.99999f); //GHMax(padding.y, GHFloor((style.SeparatorTextSize - label_size.y) * 0.5f));
    ItemSize(min_size, text_baseline_y);
    if (!ItemAdd(bb, id))
        return;

    const float sep1_x1 = pos.x;
    const float sep2_x2 = bb.Max.x;
    const float seps_y = GHTrunc((bb.Min.y + bb.Max.y) * 0.5f + 0.99999f);

    const float label_avail_w = GHMax(0.0f, sep2_x2 - sep1_x1 - padding.x * 2.0f);
    const GHVec2 label_pos(pos.x + padding.x + GHMax(0.0f, (label_avail_w - label_size.x - extra_w) * style.SeparatorTextAlign.x), pos.y + text_baseline_y); // FIXME-ALIGN

    // This allows using SameLine() to position something in the 'extra_w'
    form->DC.CursorPosPrevLine.x = label_pos.x + label_size.x;

    const GHU32 separator_col = GetColorU32(GHUICol_Separator);
    if (label_size.x > 0.0f)
    {
        const float sep1_x2 = label_pos.x - style.ItemSpacing.x;
        const float sep2_x1 = label_pos.x + label_size.x + extra_w + style.ItemSpacing.x;
        if (sep1_x2 > sep1_x1 && separator_thickness > 0.0f)
            form->DrawList->AddLine(GHVec2(sep1_x1, seps_y), GHVec2(sep1_x2, seps_y), separator_col, separator_thickness);
        if (sep2_x2 > sep2_x1 && separator_thickness > 0.0f)
            form->DrawList->AddLine(GHVec2(sep2_x1, seps_y), GHVec2(sep2_x2, seps_y), separator_col, separator_thickness);
        if (g.LogEnabled)
            LogSetNextTextDecoration("---", NULL);
        RenderTextEllipsis(form->DrawList, label_pos, GHVec2(bb.Max.x, bb.Max.y + style.ItemSpacing.y), bb.Max.x, bb.Max.x, label, label_end, &label_size);
    }
    else
    {
        if (g.LogEnabled)
            LogText("---");
        if (separator_thickness > 0.0f)
            form->DrawList->AddLine(GHVec2(sep1_x1, seps_y), GHVec2(sep2_x2, seps_y), separator_col, separator_thickness);
    }
}

void GHUI::SeparatorText(const char* label)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return;

    // The SeparatorText() vs SeparatorTextEx() distinction is designed to be considerate that we may want:
    // - allow separator-text to be draggable items (would require a stable ID + a noticeable highlight)
    // - this high-level entry point to allow formatting? (which in turns may require ID separate from formatted string)
    // - because of this we probably can't turn 'const char* label' into 'const char* fmt, ...'
    // Otherwise, we can decide that users wanting to drag this would layout a dedicated drag-item,
    // and then we can turn this into a format function.
    SeparatorTextEx(0, label, FindRenderedTextEnd(label), 0.0f);
}

// Using 'hover_visibility_delay' allows us to hide the highlight and mouse cursor for a short time, which can be convenient to reduce visual noise.
bool GHUI::SplitterBehavior(const GHRect& bb, GHUIID id, GHUIAxis axis, float* size1, float* size2, float min_size1, float min_size2, float hover_extend, float hover_visibility_delay, GHU32 bg_col)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;

    if (!ItemAdd(bb, id, NULL, GHUIItemFlags_NoNav))
        return false;

    // FIXME: AFAIK the only leftover reason for passing GHUIButtonFlags_AllowOverlap here is
    // to allow caller of SplitterBehavior() to call SetItemAllowOverlap() after the item.
    // Nowadays we would instead want to use SetNextItemAllowOverlap() before the item.
    GHUIButtonFlags button_flags = GHUIButtonFlags_FlattenChildren;
#ifndef GHUI_DISABLE_OBSOLETE_FUNCTIONS
    button_flags |= GHUIButtonFlags_AllowOverlap;
#endif

    bool hovered, held;
    GHRect bb_interact = bb;
    bb_interact.Expand(axis == GHUIAxis_Y ? GHVec2(0.0f, hover_extend) : GHVec2(hover_extend, 0.0f));
    ButtonBehavior(bb_interact, id, &hovered, &held, button_flags);
    if (hovered)
        g.LastItemData.StatusFlags |= GHUIItemStatusFlags_HoveredRect; // for IsItemHovered(), because bb_interact is larger than bb

    if (held || (hovered && g.HoveredIdPreviousFrame == id && g.HoveredIdTimer >= hover_visibility_delay))
        SetMouseCursor(axis == GHUIAxis_Y ? GHUIMouseCursor_ResizeNS : GHUIMouseCursor_ResizeEW);

    GHRect bb_render = bb;
    if (held)
    {
        float mouse_delta = (g.IO.MousePos - g.ActiveIdClickOffset - bb_interact.Min)[axis];

        // Minimum pane size
        float size_1_maximum_delta = GHMax(0.0f, *size1 - min_size1);
        float size_2_maximum_delta = GHMax(0.0f, *size2 - min_size2);
        if (mouse_delta < -size_1_maximum_delta)
            mouse_delta = -size_1_maximum_delta;
        if (mouse_delta > size_2_maximum_delta)
            mouse_delta = size_2_maximum_delta;

        // Apply resize
        if (mouse_delta != 0.0f)
        {
            *size1 = GHMax(*size1 + mouse_delta, min_size1);
            *size2 = GHMax(*size2 - mouse_delta, min_size2);
            bb_render.Translate((axis == GHUIAxis_X) ? GHVec2(mouse_delta, 0.0f) : GHVec2(0.0f, mouse_delta));
            MarkItemEdited(id);
        }
    }

    // Render at new position
    if (bg_col & GH_COL32_A_MASK)
        form->DrawList->AddRectFilled(bb_render.Min, bb_render.Max, bg_col, 0.0f);
    const GHU32 col = GetColorU32(held ? GHUICol_SeparatorActive : (hovered && g.HoveredIdTimer >= hover_visibility_delay) ? GHUICol_SeparatorHovered : GHUICol_Separator);
    form->DrawList->AddRectFilled(bb_render.Min, bb_render.Max, col, 0.0f);

    return held;
}

static int GHUI_CDECL ShrinkWidthItemComparer(const void* lhs, const void* rhs)
{
    const GHUIShrinkWidthItem* a = (const GHUIShrinkWidthItem*)lhs;
    const GHUIShrinkWidthItem* b = (const GHUIShrinkWidthItem*)rhs;
    if (int d = (int)(b->Width - a->Width))
        return d;
    return (b->Index - a->Index);
}

// Shrink excess width from a set of item, by removing width from the larger items first.
// Set items Width to -1.0f to disable shrinking this item.
void GHUI::ShrinkWidths(GHUIShrinkWidthItem* items, int count, float width_excess)
{
    if (count == 1)
    {
        if (items[0].Width >= 0.0f)
            items[0].Width = GHMax(items[0].Width - width_excess, 1.0f);
        return;
    }
    GHQsort(items, (size_t)count, sizeof(GHUIShrinkWidthItem), ShrinkWidthItemComparer);
    int count_same_width = 1;
    while (width_excess > 0.0f && count_same_width < count)
    {
        while (count_same_width < count && items[0].Width <= items[count_same_width].Width)
            count_same_width++;
        float max_width_to_remove_per_item = (count_same_width < count && items[count_same_width].Width >= 0.0f) ? (items[0].Width - items[count_same_width].Width) : (items[0].Width - 1.0f);
        if (max_width_to_remove_per_item <= 0.0f)
            break;
        float width_to_remove_per_item = GHMin(width_excess / count_same_width, max_width_to_remove_per_item);
        for (int item_n = 0; item_n < count_same_width; item_n++)
            items[item_n].Width -= width_to_remove_per_item;
        width_excess -= width_to_remove_per_item * count_same_width;
    }

    // Round width and redistribute remainder
    // Ensure that e.g. the right-most tab of a shrunk tab-bar always reaches exactly at the same distance from the right-most edge of the tab bar separator.
    width_excess = 0.0f;
    for (int n = 0; n < count; n++)
    {
        float width_rounded = GHTrunc(items[n].Width);
        width_excess += items[n].Width - width_rounded;
        items[n].Width = width_rounded;
    }
    while (width_excess > 0.0f)
        for (int n = 0; n < count && width_excess > 0.0f; n++)
        {
            float width_to_add = GHMin(items[n].InitialWidth - items[n].Width, 1.0f);
            items[n].Width += width_to_add;
            width_excess -= width_to_add;
        }
}

//-------------------------------------------------------------------------
// [SECTION] Widgets: ComboBox
//-------------------------------------------------------------------------
// - CalcMaxPopupHeightFromItemCount() [Internal]
// - BeginCombo()
// - BeginComboPopup() [Internal]
// - EndCombo()
// - BeginComboPreview() [Internal]
// - EndComboPreview() [Internal]
// - Combo()
//-------------------------------------------------------------------------

static float CalcMaxPopupHeightFromItemCount(int items_count)
{
    GHUIContext& g = *GGHUI;
    if (items_count <= 0)
        return FLT_MAX;
    return (g.FontSize + g.Style.ItemSpacing.y) * items_count - g.Style.ItemSpacing.y + (g.Style.FormPadding.y * 2);
}

bool GHUI::BeginCombo(const char* label, const char* preview_value, GHUIComboFlags flags)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = GetCurrentForm();

    GHUINextFormDataFlags backup_next_form_data_flags = g.NextFormData.Flags;
    g.NextFormData.ClearFlags(); // We behave like Begin() and need to consume those values
    if (form->SkipItems)
        return false;

    const GHUIStyle& style = g.Style;
    const GHUIID id = form->GetID(label);
    GH_ASSERT((flags & (GHUIComboFlags_NoArrowButton | GHUIComboFlags_NoPreview)) != (GHUIComboFlags_NoArrowButton | GHUIComboFlags_NoPreview)); // Can't use both flags together
    if (flags & GHUIComboFlags_WidthFitPreview)
        GH_ASSERT((flags & (GHUIComboFlags_NoPreview | GHUIComboFlags_CustomPreview)) == 0);

    const float arrow_size = (flags & GHUIComboFlags_NoArrowButton) ? 0.0f : GetFrameHeight();
    const GHVec2 label_size = CalcTextSize(label, NULL, true);
    const float preview_width = ((flags & GHUIComboFlags_WidthFitPreview) && (preview_value != NULL)) ? CalcTextSize(preview_value, NULL, true).x : 0.0f;
    const float w = (flags & GHUIComboFlags_NoPreview) ? arrow_size : ((flags & GHUIComboFlags_WidthFitPreview) ? (arrow_size + preview_width + style.FramePadding.x * 2.0f) : CalcItemWidth());
    const GHRect bb(form->DC.CursorPos, form->DC.CursorPos + GHVec2(w, label_size.y + style.FramePadding.y * 2.0f));
    const GHRect total_bb(bb.Min, bb.Max + GHVec2(label_size.x > 0.0f ? style.ItemInnerSpacing.x + label_size.x : 0.0f, 0.0f));
    ItemSize(total_bb, style.FramePadding.y);
    if (!ItemAdd(total_bb, id, &bb))
        return false;

    // Open on click
    bool hovered, held;
    bool pressed = ButtonBehavior(bb, id, &hovered, &held);
    const GHUIID popup_id = GHHashStr("##ComboPopup", 0, id);
    bool popup_open = IsPopupOpen(popup_id, GHUIPopupFlags_None);
    if (pressed && !popup_open)
    {
        OpenPopupEx(popup_id, GHUIPopupFlags_None);
        popup_open = true;
    }

    // Render shape
    const GHU32 frame_col = GetColorU32(hovered ? GHUICol_FrameBgHovered : GHUICol_FrameBg);
    const float value_x2 = GHMax(bb.Min.x, bb.Max.x - arrow_size);
    RenderNavHighlight(bb, id);
    if (!(flags & GHUIComboFlags_NoPreview))
        form->DrawList->AddRectFilled(bb.Min, GHVec2(value_x2, bb.Max.y), frame_col, style.FrameRounding, (flags & GHUIComboFlags_NoArrowButton) ? GHDrawFlags_RoundCornersAll : GHDrawFlags_RoundCornersLeft);
    if (!(flags & GHUIComboFlags_NoArrowButton))
    {
        GHU32 bg_col = GetColorU32((popup_open || hovered) ? GHUICol_ButtonHovered : GHUICol_Button);
        GHU32 text_col = GetColorU32(GHUICol_Text);
        form->DrawList->AddRectFilled(GHVec2(value_x2, bb.Min.y), bb.Max, bg_col, style.FrameRounding, (w <= arrow_size) ? GHDrawFlags_RoundCornersAll : GHDrawFlags_RoundCornersRight);
        if (value_x2 + arrow_size - style.FramePadding.x <= bb.Max.x)
            RenderArrow(form->DrawList, GHVec2(value_x2 + style.FramePadding.y, bb.Min.y + style.FramePadding.y), text_col, GHUIDir_Down, 1.0f);
    }
    RenderFrameBorder(bb.Min, bb.Max, style.FrameRounding);

    // Custom preview
    if (flags & GHUIComboFlags_CustomPreview)
    {
        g.ComboPreviewData.PreviewRect = GHRect(bb.Min.x, bb.Min.y, value_x2, bb.Max.y);
        GH_ASSERT(preview_value == NULL || preview_value[0] == 0);
        preview_value = NULL;
    }

    // Render preview and label
    if (preview_value != NULL && !(flags & GHUIComboFlags_NoPreview))
    {
        if (g.LogEnabled)
            LogSetNextTextDecoration("{", "}");
        RenderTextClipped(bb.Min + style.FramePadding, GHVec2(value_x2, bb.Max.y), preview_value, NULL, NULL);
    }
    if (label_size.x > 0)
        RenderText(GHVec2(bb.Max.x + style.ItemInnerSpacing.x, bb.Min.y + style.FramePadding.y), label);

    if (!popup_open)
        return false;

    g.NextFormData.Flags = backup_next_form_data_flags;
    return BeginComboPopup(popup_id, bb, flags);
}

bool GHUI::BeginComboPopup(GHUIID popup_id, const GHRect& bb, GHUIComboFlags flags)
{
    GHUIContext& g = *GGHUI;
    if (!IsPopupOpen(popup_id, GHUIPopupFlags_None))
    {
        g.NextFormData.ClearFlags();
        return false;
    }

    // Set popup size
    float w = bb.GetWidth();
    if (g.NextFormData.Flags & GHUINextFormDataFlags_HasSizeConstraint)
    {
        g.NextFormData.SizeConstraintRect.Min.x = GHMax(g.NextFormData.SizeConstraintRect.Min.x, w);
    }
    else
    {
        if ((flags & GHUIComboFlags_HeightMask_) == 0)
            flags |= GHUIComboFlags_HeightRegular;
        GH_ASSERT(GHIsPowerOfTwo(flags & GHUIComboFlags_HeightMask_)); // Only one
        int popup_max_height_in_items = -1;
        if (flags & GHUIComboFlags_HeightRegular)     popup_max_height_in_items = 8;
        else if (flags & GHUIComboFlags_HeightSmall)  popup_max_height_in_items = 4;
        else if (flags & GHUIComboFlags_HeightLarge)  popup_max_height_in_items = 20;
        GHVec2 constraint_min(0.0f, 0.0f), constraint_max(FLT_MAX, FLT_MAX);
        if ((g.NextFormData.Flags & GHUINextFormDataFlags_HasSize) == 0 || g.NextFormData.SizeVal.x <= 0.0f) // Don't apply constraints if user specified a size
            constraint_min.x = w;
        if ((g.NextFormData.Flags & GHUINextFormDataFlags_HasSize) == 0 || g.NextFormData.SizeVal.y <= 0.0f)
            constraint_max.y = CalcMaxPopupHeightFromItemCount(popup_max_height_in_items);
        SetNextFormSizeConstraints(constraint_min, constraint_max);
    }

    // This is essentially a specialized version of BeginPopupEx()
    char name[16];
    GHFormatString(name, GH_ARRAYSIZE(name), "##Combo_%02d", g.BeginPopupStack.Size); // Recycle forms based on depth

    // Set position given a custom constraint (peak into expected form size so we can position it)
    // FIXME: This might be easier to express with an hypothetical SetNextFormPosConstraints() function?
    // FIXME: This might be moved to Begin() or at least around the same spot where Tooltips and other Popups are calling FindBestFormPosForPopupEx()?
    if (GHUIForm* popup_form = FindFormByName(name))
        if (popup_form->WasActive)
        {
            // Always override 'AutoPosLastDirection' to not leave a chance for a past value to affect us.
            GHVec2 size_expected = CalcFormNextAutoFitSize(popup_form);
            popup_form->AutoPosLastDirection = (flags & GHUIComboFlags_PopupAlignLeft) ? GHUIDir_Left : GHUIDir_Down; // Left = "Below, Toward Left", Down = "Below, Toward Right (default)"
            GHRect r_outer = GetPopupAllowedExtentRect(popup_form);
            GHVec2 pos = FindBestFormPosForPopupEx(bb.GetBL(), size_expected, &popup_form->AutoPosLastDirection, r_outer, bb, GHUIPopupPositionPolicy_ComboBox);
            SetNextFormPos(pos);
        }

    // We don't use BeginPopupEx() solely because we have a custom name string, which we could make an argument to BeginPopupEx()
    GHUIFormFlags form_flags = GHUIFormFlags_AlwaysAutoResize | GHUIFormFlags_Popup | GHUIFormFlags_NoTitleBar | GHUIFormFlags_NoResize | GHUIFormFlags_NoSavedSettings | GHUIFormFlags_NoMove;
    PushStyleVar(GHUIStyleVar_FormPadding, GHVec2(g.Style.FramePadding.x, g.Style.FormPadding.y)); // Horizontally align ourselves with the framed text
    bool ret = Begin(name, NULL, form_flags);
    PopStyleVar();
    if (!ret)
    {
        EndPopup();
        GH_ASSERT(0);   // This should never happen as we tested for IsPopupOpen() above
        return false;
    }
    return true;
}

void GHUI::EndCombo()
{
    EndPopup();
}

// Call directly after the BeginCombo/EndCombo block. The preview is designed to only host non-interactive elements
// (Experimental, see GitHub issues: #1658, #4168)
bool GHUI::BeginComboPreview()
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    GHUIComboPreviewData* preview_data = &g.ComboPreviewData;

    if (form->SkipItems || !(g.LastItemData.StatusFlags & GHUIItemStatusFlags_Visible))
        return false;
    GH_ASSERT(g.LastItemData.Rect.Min.x == preview_data->PreviewRect.Min.x && g.LastItemData.Rect.Min.y == preview_data->PreviewRect.Min.y); // Didn't call after BeginCombo/EndCombo block or forgot to pass GHUIComboFlags_CustomPreview flag?
    if (!form->ClipRect.Overlaps(preview_data->PreviewRect)) // Narrower test (optional)
        return false;

    // FIXME: This could be contained in a PushWorkRect() api
    preview_data->BackupCursorPos = form->DC.CursorPos;
    preview_data->BackupCursorMaxPos = form->DC.CursorMaxPos;
    preview_data->BackupCursorPosPrevLine = form->DC.CursorPosPrevLine;
    preview_data->BackupPrevLineTextBaseOffset = form->DC.PrevLineTextBaseOffset;
    preview_data->BackupLayout = form->DC.LayoutType;
    form->DC.CursorPos = preview_data->PreviewRect.Min + g.Style.FramePadding;
    form->DC.CursorMaxPos = form->DC.CursorPos;
    form->DC.LayoutType = GHUILayoutType_Horizontal;
    form->DC.IsSameLine = false;
    PushClipRect(preview_data->PreviewRect.Min, preview_data->PreviewRect.Max, true);

    return true;
}

void GHUI::EndComboPreview()
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    GHUIComboPreviewData* preview_data = &g.ComboPreviewData;

    // FIXME: Using CursorMaxPos approximation instead of correct AABB which we will store in GHDrawCmd in the future
    GHDrawList* draw_list = form->DrawList;
    if (form->DC.CursorMaxPos.x < preview_data->PreviewRect.Max.x && form->DC.CursorMaxPos.y < preview_data->PreviewRect.Max.y)
        if (draw_list->CmdBuffer.Size > 1) // Unlikely case that the PushClipRect() didn't create a command
        {
            draw_list->_CmdHeader.ClipRect = draw_list->CmdBuffer[draw_list->CmdBuffer.Size - 1].ClipRect = draw_list->CmdBuffer[draw_list->CmdBuffer.Size - 2].ClipRect;
            draw_list->_TryMergeDrawCmds();
        }
    PopClipRect();
    form->DC.CursorPos = preview_data->BackupCursorPos;
    form->DC.CursorMaxPos = GHMax(form->DC.CursorMaxPos, preview_data->BackupCursorMaxPos);
    form->DC.CursorPosPrevLine = preview_data->BackupCursorPosPrevLine;
    form->DC.PrevLineTextBaseOffset = preview_data->BackupPrevLineTextBaseOffset;
    form->DC.LayoutType = preview_data->BackupLayout;
    form->DC.IsSameLine = false;
    preview_data->PreviewRect = GHRect();
}

// Getter for the old Combo() API: const char*[]
static const char* Items_ArrayGetter(void* data, int idx)
{
    const char* const* items = (const char* const*)data;
    return items[idx];
}

// Getter for the old Combo() API: "item1\0item2\0item3\0"
static const char* Items_SingleStringGetter(void* data, int idx)
{
    const char* items_separated_by_zeros = (const char*)data;
    int items_count = 0;
    const char* p = items_separated_by_zeros;
    while (*p)
    {
        if (idx == items_count)
            break;
        p += strlen(p) + 1;
        items_count++;
    }
    return *p ? p : NULL;
}

// Old API, prefer using BeginCombo() nowadays if you can.
bool GHUI::Combo(const char* label, int* current_item, const char* (*getter)(void* user_data, int idx), void* user_data, int items_count, int popup_max_height_in_items)
{
    GHUIContext& g = *GGHUI;

    // Call the getter to obtain the preview string which is a parameter to BeginCombo()
    const char* preview_value = NULL;
    if (*current_item >= 0 && *current_item < items_count)
        preview_value = getter(user_data, *current_item);

    // The old Combo() API exposed "popup_max_height_in_items". The new more general BeginCombo() API doesn't have/need it, but we emulate it here.
    if (popup_max_height_in_items != -1 && !(g.NextFormData.Flags & GHUINextFormDataFlags_HasSizeConstraint))
        SetNextFormSizeConstraints(GHVec2(0, 0), GHVec2(FLT_MAX, CalcMaxPopupHeightFromItemCount(popup_max_height_in_items)));

    if (!BeginCombo(label, preview_value, GHUIComboFlags_None))
        return false;

    // Display items
    // FIXME-OPT: Use clipper (but we need to disable it on the appearing frame to make sure our call to SetItemDefaultFocus() is processed)
    bool value_changed = false;
    for (int i = 0; i < items_count; i++)
    {
        const char* item_text = getter(user_data, i);
        if (item_text == NULL)
            item_text = "*Unknown item*";

        PushID(i);
        const bool item_selected = (i == *current_item);
        if (Selectable(item_text, item_selected) && *current_item != i)
        {
            value_changed = true;
            *current_item = i;
        }
        if (item_selected)
            SetItemDefaultFocus();
        PopID();
    }

    EndCombo();

    if (value_changed)
        MarkItemEdited(g.LastItemData.ID);

    return value_changed;
}

// Combo box helper allowing to pass an array of strings.
bool GHUI::Combo(const char* label, int* current_item, const char* const items[], int items_count, int height_in_items)
{
    const bool value_changed = Combo(label, current_item, Items_ArrayGetter, (void*)items, items_count, height_in_items);
    return value_changed;
}

// Combo box helper allowing to pass all items in a single string literal holding multiple zero-terminated items "item1\0item2\0"
bool GHUI::Combo(const char* label, int* current_item, const char* items_separated_by_zeros, int height_in_items)
{
    int items_count = 0;
    const char* p = items_separated_by_zeros;       // FIXME-OPT: Avoid computing this, or at least only when combo is open
    while (*p)
    {
        p += strlen(p) + 1;
        items_count++;
    }
    bool value_changed = Combo(label, current_item, Items_SingleStringGetter, (void*)items_separated_by_zeros, items_count, height_in_items);
    return value_changed;
}

#ifndef GHUI_DISABLE_OBSOLETE_FUNCTIONS

struct GHUIGetNameFromIndexOldToNewCallbackData { void* UserData; bool (*OldCallback)(void*, int, const char**); };
static const char* GHUIGetNameFromIndexOldToNewCallback(void* user_data, int idx)
{
    GHUIGetNameFromIndexOldToNewCallbackData* data = (GHUIGetNameFromIndexOldToNewCallbackData*)user_data;
    const char* s = NULL;
    data->OldCallback(data->UserData, idx, &s);
    return s;
}

bool GHUI::ListBox(const char* label, int* current_item, bool (*old_getter)(void*, int, const char**), void* user_data, int items_count, int height_in_items)
{
    GHUIGetNameFromIndexOldToNewCallbackData old_to_new_data = { user_data, old_getter };
    return ListBox(label, current_item, GHUIGetNameFromIndexOldToNewCallback, &old_to_new_data, items_count, height_in_items);
}
bool GHUI::Combo(const char* label, int* current_item, bool (*old_getter)(void*, int, const char**), void* user_data, int items_count, int popup_max_height_in_items)
{
    GHUIGetNameFromIndexOldToNewCallbackData old_to_new_data = { user_data, old_getter };
    return Combo(label, current_item, GHUIGetNameFromIndexOldToNewCallback, &old_to_new_data, items_count, popup_max_height_in_items);
}

#endif

//-------------------------------------------------------------------------
// [SECTION] Data Type and Data Formatting Helpers [Internal]
//-------------------------------------------------------------------------
// - DataTypeGetInfo()
// - DataTypeFormatString()
// - DataTypeApplyOp()
// - DataTypeApplyOpFromText()
// - DataTypeCompare()
// - DataTypeClamp()
// - GetMinimumStepAtDecimalPrecision
// - RoundScalarWithFormat<>()
//-------------------------------------------------------------------------

static const GHUIDataTypeInfo GDataTypeInfo[] =
{
    { sizeof(char),             "S8",   "%d",   "%d"    },  // GHUIDataType_S8
    { sizeof(unsigned char),    "U8",   "%u",   "%u"    },
    { sizeof(short),            "S16",  "%d",   "%d"    },  // GHUIDataType_S16
    { sizeof(unsigned short),   "U16",  "%u",   "%u"    },
    { sizeof(int),              "S32",  "%d",   "%d"    },  // GHUIDataType_S32
    { sizeof(unsigned int),     "U32",  "%u",   "%u"    },
#ifdef _MSC_VER
    { sizeof(GHS64),            "S64",  "%I64d","%I64d" },  // GHUIDataType_S64
    { sizeof(GHU64),            "U64",  "%I64u","%I64u" },
#else
    { sizeof(GHS64),            "S64",  "%lld", "%lld"  },  // GHUIDataType_S64
    { sizeof(GHU64),            "U64",  "%llu", "%llu"  },
#endif
    { sizeof(float),            "float", "%.3f","%f"    },  // GHUIDataType_Float (float are promoted to double in va_arg)
    { sizeof(double),           "double","%f",  "%lf"   },  // GHUIDataType_Double
};
GH_STATIC_ASSERT(GH_ARRAYSIZE(GDataTypeInfo) == GHUIDataType_COUNT);

const GHUIDataTypeInfo* GHUI::DataTypeGetInfo(GHUIDataType data_type)
{
    GH_ASSERT(data_type >= 0 && data_type < GHUIDataType_COUNT);
    return &GDataTypeInfo[data_type];
}

int GHUI::DataTypeFormatString(char* buf, int buf_size, GHUIDataType data_type, const void* p_data, const char* format)
{
    // Signedness doesn't matter when pushing integer arguments
    if (data_type == GHUIDataType_S32 || data_type == GHUIDataType_U32)
        return GHFormatString(buf, buf_size, format, *(const GHU32*)p_data);
    if (data_type == GHUIDataType_S64 || data_type == GHUIDataType_U64)
        return GHFormatString(buf, buf_size, format, *(const GHU64*)p_data);
    if (data_type == GHUIDataType_Float)
        return GHFormatString(buf, buf_size, format, *(const float*)p_data);
    if (data_type == GHUIDataType_Double)
        return GHFormatString(buf, buf_size, format, *(const double*)p_data);
    if (data_type == GHUIDataType_S8)
        return GHFormatString(buf, buf_size, format, *(const GHS8*)p_data);
    if (data_type == GHUIDataType_U8)
        return GHFormatString(buf, buf_size, format, *(const GHU8*)p_data);
    if (data_type == GHUIDataType_S16)
        return GHFormatString(buf, buf_size, format, *(const GHS16*)p_data);
    if (data_type == GHUIDataType_U16)
        return GHFormatString(buf, buf_size, format, *(const GHU16*)p_data);
    GH_ASSERT(0);
    return 0;
}

void GHUI::DataTypeApplyOp(GHUIDataType data_type, int op, void* output, const void* arg1, const void* arg2)
{
    GH_ASSERT(op == '+' || op == '-');
    switch (data_type)
    {
        case GHUIDataType_S8:
            if (op == '+') { *(GHS8*)output  = GHAddClampOverflow(*(const GHS8*)arg1,  *(const GHS8*)arg2,  GH_S8_MIN,  GH_S8_MAX); }
            if (op == '-') { *(GHS8*)output  = GHSubClampOverflow(*(const GHS8*)arg1,  *(const GHS8*)arg2,  GH_S8_MIN,  GH_S8_MAX); }
            return;
        case GHUIDataType_U8:
            if (op == '+') { *(GHU8*)output  = GHAddClampOverflow(*(const GHU8*)arg1,  *(const GHU8*)arg2,  GH_U8_MIN,  GH_U8_MAX); }
            if (op == '-') { *(GHU8*)output  = GHSubClampOverflow(*(const GHU8*)arg1,  *(const GHU8*)arg2,  GH_U8_MIN,  GH_U8_MAX); }
            return;
        case GHUIDataType_S16:
            if (op == '+') { *(GHS16*)output = GHAddClampOverflow(*(const GHS16*)arg1, *(const GHS16*)arg2, GH_S16_MIN, GH_S16_MAX); }
            if (op == '-') { *(GHS16*)output = GHSubClampOverflow(*(const GHS16*)arg1, *(const GHS16*)arg2, GH_S16_MIN, GH_S16_MAX); }
            return;
        case GHUIDataType_U16:
            if (op == '+') { *(GHU16*)output = GHAddClampOverflow(*(const GHU16*)arg1, *(const GHU16*)arg2, GH_U16_MIN, GH_U16_MAX); }
            if (op == '-') { *(GHU16*)output = GHSubClampOverflow(*(const GHU16*)arg1, *(const GHU16*)arg2, GH_U16_MIN, GH_U16_MAX); }
            return;
        case GHUIDataType_S32:
            if (op == '+') { *(GHS32*)output = GHAddClampOverflow(*(const GHS32*)arg1, *(const GHS32*)arg2, GH_S32_MIN, GH_S32_MAX); }
            if (op == '-') { *(GHS32*)output = GHSubClampOverflow(*(const GHS32*)arg1, *(const GHS32*)arg2, GH_S32_MIN, GH_S32_MAX); }
            return;
        case GHUIDataType_U32:
            if (op == '+') { *(GHU32*)output = GHAddClampOverflow(*(const GHU32*)arg1, *(const GHU32*)arg2, GH_U32_MIN, GH_U32_MAX); }
            if (op == '-') { *(GHU32*)output = GHSubClampOverflow(*(const GHU32*)arg1, *(const GHU32*)arg2, GH_U32_MIN, GH_U32_MAX); }
            return;
        case GHUIDataType_S64:
            if (op == '+') { *(GHS64*)output = GHAddClampOverflow(*(const GHS64*)arg1, *(const GHS64*)arg2, GH_S64_MIN, GH_S64_MAX); }
            if (op == '-') { *(GHS64*)output = GHSubClampOverflow(*(const GHS64*)arg1, *(const GHS64*)arg2, GH_S64_MIN, GH_S64_MAX); }
            return;
        case GHUIDataType_U64:
            if (op == '+') { *(GHU64*)output = GHAddClampOverflow(*(const GHU64*)arg1, *(const GHU64*)arg2, GH_U64_MIN, GH_U64_MAX); }
            if (op == '-') { *(GHU64*)output = GHSubClampOverflow(*(const GHU64*)arg1, *(const GHU64*)arg2, GH_U64_MIN, GH_U64_MAX); }
            return;
        case GHUIDataType_Float:
            if (op == '+') { *(float*)output = *(const float*)arg1 + *(const float*)arg2; }
            if (op == '-') { *(float*)output = *(const float*)arg1 - *(const float*)arg2; }
            return;
        case GHUIDataType_Double:
            if (op == '+') { *(double*)output = *(const double*)arg1 + *(const double*)arg2; }
            if (op == '-') { *(double*)output = *(const double*)arg1 - *(const double*)arg2; }
            return;
        case GHUIDataType_COUNT: break;
    }
    GH_ASSERT(0);
}

// User can input math operators (e.g. +100) to edit a numerical values.
// NB: This is _not_ a full expression evaluator. We should probably add one and replace this dumb mess..
bool GHUI::DataTypeApplyFromText(const char* buf, GHUIDataType data_type, void* p_data, const char* format)
{
    while (GHCharIsBlankA(*buf))
        buf++;
    if (!buf[0])
        return false;

    if (data_type < 0 || data_type >= GHUIDataType_COUNT)
        return false;

    // Copy the value in an opaque buffer so we can compare at the end of the function if it changed at all.
    const GHUIDataTypeInfo* type_info = DataTypeGetInfo(data_type);
    GHUIDataTypeTempStorage data_backup;
    memcpy(&data_backup, p_data, type_info->Size);

    // Sanitize format
    // - For float/double we have to ignore format with precision (e.g. "%.2f") because sscanf doesn't take them in, so force them into %f and %lf
    // - In theory could treat empty format as using default, but this would only cover rare/bizarre case of using InputScalar() + integer + format string without %.
    char format_sanitized[32];
    if (data_type == GHUIDataType_Float || data_type == GHUIDataType_Double)
        format = type_info->ScanFmt;
    else
        format = GHParseFormatSanitizeForScanning(format, format_sanitized, GH_ARRAYSIZE(format_sanitized));

    // Small types need a 32-bit buffer to receive the result from scanf()
    int v32 = 0;
    if (sscanf(buf, format, type_info->Size >= 4 ? p_data : &v32) < 1)
        return false;
    if (type_info->Size < 4)
    {
        if (data_type == GHUIDataType_S8)
            *(GHS8*)p_data = (GHS8)GHClamp(v32, (int)GH_S8_MIN, (int)GH_S8_MAX);
        else if (data_type == GHUIDataType_U8)
            *(GHU8*)p_data = (GHU8)GHClamp(v32, (int)GH_U8_MIN, (int)GH_U8_MAX);
        else if (data_type == GHUIDataType_S16)
            *(GHS16*)p_data = (GHS16)GHClamp(v32, (int)GH_S16_MIN, (int)GH_S16_MAX);
        else if (data_type == GHUIDataType_U16)
            *(GHU16*)p_data = (GHU16)GHClamp(v32, (int)GH_U16_MIN, (int)GH_U16_MAX);
        else
            GH_ASSERT(0);
    }

    return memcmp(&data_backup, p_data, type_info->Size) != 0;
}

template<typename T>
static int DataTypeCompareT(const T* lhs, const T* rhs)
{
    if (*lhs < *rhs) return -1;
    if (*lhs > *rhs) return +1;
    return 0;
}

int GHUI::DataTypeCompare(GHUIDataType data_type, const void* arg_1, const void* arg_2)
{
    switch (data_type)
    {
    case GHUIDataType_S8:     return DataTypeCompareT<GHS8  >((const GHS8*  )arg_1, (const GHS8*  )arg_2);
    case GHUIDataType_U8:     return DataTypeCompareT<GHU8  >((const GHU8*  )arg_1, (const GHU8*  )arg_2);
    case GHUIDataType_S16:    return DataTypeCompareT<GHS16 >((const GHS16* )arg_1, (const GHS16* )arg_2);
    case GHUIDataType_U16:    return DataTypeCompareT<GHU16 >((const GHU16* )arg_1, (const GHU16* )arg_2);
    case GHUIDataType_S32:    return DataTypeCompareT<GHS32 >((const GHS32* )arg_1, (const GHS32* )arg_2);
    case GHUIDataType_U32:    return DataTypeCompareT<GHU32 >((const GHU32* )arg_1, (const GHU32* )arg_2);
    case GHUIDataType_S64:    return DataTypeCompareT<GHS64 >((const GHS64* )arg_1, (const GHS64* )arg_2);
    case GHUIDataType_U64:    return DataTypeCompareT<GHU64 >((const GHU64* )arg_1, (const GHU64* )arg_2);
    case GHUIDataType_Float:  return DataTypeCompareT<float >((const float* )arg_1, (const float* )arg_2);
    case GHUIDataType_Double: return DataTypeCompareT<double>((const double*)arg_1, (const double*)arg_2);
    case GHUIDataType_COUNT:  break;
    }
    GH_ASSERT(0);
    return 0;
}

template<typename T>
static bool DataTypeClampT(T* v, const T* v_min, const T* v_max)
{
    // Clamp, both sides are optional, return true if modified
    if (v_min && *v < *v_min) { *v = *v_min; return true; }
    if (v_max && *v > *v_max) { *v = *v_max; return true; }
    return false;
}

bool GHUI::DataTypeClamp(GHUIDataType data_type, void* p_data, const void* p_min, const void* p_max)
{
    switch (data_type)
    {
    case GHUIDataType_S8:     return DataTypeClampT<GHS8  >((GHS8*  )p_data, (const GHS8*  )p_min, (const GHS8*  )p_max);
    case GHUIDataType_U8:     return DataTypeClampT<GHU8  >((GHU8*  )p_data, (const GHU8*  )p_min, (const GHU8*  )p_max);
    case GHUIDataType_S16:    return DataTypeClampT<GHS16 >((GHS16* )p_data, (const GHS16* )p_min, (const GHS16* )p_max);
    case GHUIDataType_U16:    return DataTypeClampT<GHU16 >((GHU16* )p_data, (const GHU16* )p_min, (const GHU16* )p_max);
    case GHUIDataType_S32:    return DataTypeClampT<GHS32 >((GHS32* )p_data, (const GHS32* )p_min, (const GHS32* )p_max);
    case GHUIDataType_U32:    return DataTypeClampT<GHU32 >((GHU32* )p_data, (const GHU32* )p_min, (const GHU32* )p_max);
    case GHUIDataType_S64:    return DataTypeClampT<GHS64 >((GHS64* )p_data, (const GHS64* )p_min, (const GHS64* )p_max);
    case GHUIDataType_U64:    return DataTypeClampT<GHU64 >((GHU64* )p_data, (const GHU64* )p_min, (const GHU64* )p_max);
    case GHUIDataType_Float:  return DataTypeClampT<float >((float* )p_data, (const float* )p_min, (const float* )p_max);
    case GHUIDataType_Double: return DataTypeClampT<double>((double*)p_data, (const double*)p_min, (const double*)p_max);
    case GHUIDataType_COUNT:  break;
    }
    GH_ASSERT(0);
    return false;
}

static float GetMinimumStepAtDecimalPrecision(int decimal_precision)
{
    static const float min_steps[10] = { 1.0f, 0.1f, 0.01f, 0.001f, 0.0001f, 0.00001f, 0.000001f, 0.0000001f, 0.00000001f, 0.000000001f };
    if (decimal_precision < 0)
        return FLT_MIN;
    return (decimal_precision < GH_ARRAYSIZE(min_steps)) ? min_steps[decimal_precision] : GHPow(10.0f, (float)-decimal_precision);
}

template<typename TYPE>
TYPE GHUI::RoundScalarWithFormatT(const char* format, GHUIDataType data_type, TYPE v)
{
    GH_UNUSED(data_type);
    GH_ASSERT(data_type == GHUIDataType_Float || data_type == GHUIDataType_Double);
    const char* fmt_start = GHParseFormatFindStart(format);
    if (fmt_start[0] != '%' || fmt_start[1] == '%') // Don't apply if the value is not visible in the format string
        return v;

    // Sanitize format
    char fmt_sanitized[32];
    GHParseFormatSanitizeForPrinting(fmt_start, fmt_sanitized, GH_ARRAYSIZE(fmt_sanitized));
    fmt_start = fmt_sanitized;

    // Format value with our rounding, and read back
    char v_str[64];
    GHFormatString(v_str, GH_ARRAYSIZE(v_str), fmt_start, v);
    const char* p = v_str;
    while (*p == ' ')
        p++;
    v = (TYPE)GHAtof(p);

    return v;
}

//-------------------------------------------------------------------------
// [SECTION] Widgets: DragScalar, DragFloat, DragInt, etc.
//-------------------------------------------------------------------------
// - DragBehaviorT<>() [Internal]
// - DragBehavior() [Internal]
// - DragScalar()
// - DragScalarN()
// - DragFloat()
// - DragFloat2()
// - DragFloat3()
// - DragFloat4()
// - DragFloatRange2()
// - DragInt()
// - DragInt2()
// - DragInt3()
// - DragInt4()
// - DragIntRange2()
//-------------------------------------------------------------------------

// This is called by DragBehavior() when the widget is active (held by mouse or being manipulated with Nav controls)
template<typename TYPE, typename SIGNEDTYPE, typename FLOATTYPE>
bool GHUI::DragBehaviorT(GHUIDataType data_type, TYPE* v, float v_speed, const TYPE v_min, const TYPE v_max, const char* format, GHUISliderFlags flags)
{
    GHUIContext& g = *GGHUI;
    const GHUIAxis axis = (flags & GHUISliderFlags_Vertical) ? GHUIAxis_Y : GHUIAxis_X;
    const bool is_clamped = (v_min < v_max);
    const bool is_logarithmic = (flags & GHUISliderFlags_Logarithmic) != 0;
    const bool is_floating_point = (data_type == GHUIDataType_Float) || (data_type == GHUIDataType_Double);

    // Default tweak speed
    if (v_speed == 0.0f && is_clamped && (v_max - v_min < FLT_MAX))
        v_speed = (float)((v_max - v_min) * g.DragSpeedDefaultRatio);

    // Inputs accumulates into g.DragCurrentAccum, which is flushed into the current value as soon as it makes a difference with our precision settings
    float adjust_delta = 0.0f;
    if (g.ActiveIdSource == GHUIInputSource_Mouse && IsMousePosValid() && IsMouseDragPastThreshold(0, g.IO.MouseDragThreshold * DRAG_MOUSE_THRESHOLD_FACTOR))
    {
        adjust_delta = g.IO.MouseDelta[axis];
        if (g.IO.KeyAlt)
            adjust_delta *= 1.0f / 100.0f;
        if (g.IO.KeyShift)
            adjust_delta *= 10.0f;
    }
    else if (g.ActiveIdSource == GHUIInputSource_Keyboard || g.ActiveIdSource == GHUIInputSource_Gamepad)
    {
        const int decimal_precision = is_floating_point ? GHParseFormatPrecision(format, 3) : 0;
        const bool tweak_slow = IsKeyDown((g.NavInputSource == GHUIInputSource_Gamepad) ? GHUIKey_NavGamepadTweakSlow : GHUIKey_NavKeyboardTweakSlow);
        const bool tweak_fast = IsKeyDown((g.NavInputSource == GHUIInputSource_Gamepad) ? GHUIKey_NavGamepadTweakFast : GHUIKey_NavKeyboardTweakFast);
        const float tweak_factor = tweak_slow ? 1.0f / 1.0f : tweak_fast ? 10.0f : 1.0f;
        adjust_delta = GetNavTweakPressedAmount(axis) * tweak_factor;
        v_speed = GHMax(v_speed, GetMinimumStepAtDecimalPrecision(decimal_precision));
    }
    adjust_delta *= v_speed;

    // For vertical drag we currently assume that Up=higher value (like we do with vertical sliders). This may become a parameter.
    if (axis == GHUIAxis_Y)
        adjust_delta = -adjust_delta;

    // For logarithmic use our range is effectively 0..1 so scale the delta into that range
    if (is_logarithmic && (v_max - v_min < FLT_MAX) && ((v_max - v_min) > 0.000001f)) // Epsilon to avoid /0
        adjust_delta /= (float)(v_max - v_min);

    // Clear current value on activation
    // Avoid altering values and clamping when we are _already_ past the limits and heading in the same direction, so e.g. if range is 0..255, current value is 300 and we are pushing to the right side, keep the 300.
    bool is_just_activated = g.ActiveIdIsJustActivated;
    bool is_already_past_limits_and_pushing_outward = is_clamped && ((*v >= v_max && adjust_delta > 0.0f) || (*v <= v_min && adjust_delta < 0.0f));
    if (is_just_activated || is_already_past_limits_and_pushing_outward)
    {
        g.DragCurrentAccum = 0.0f;
        g.DragCurrentAccumDirty = false;
    }
    else if (adjust_delta != 0.0f)
    {
        g.DragCurrentAccum += adjust_delta;
        g.DragCurrentAccumDirty = true;
    }

    if (!g.DragCurrentAccumDirty)
        return false;

    TYPE v_cur = *v;
    FLOATTYPE v_old_ref_for_accum_remainder = (FLOATTYPE)0.0f;

    float logarithmic_zero_epsilon = 0.0f; // Only valid when is_logarithmic is true
    const float zero_deadzone_halfsize = 0.0f; // Drag widgets have no deadzone (as it doesn't make sense)
    if (is_logarithmic)
    {
        // When using logarithmic sliders, we need to clamp to avoid hitting zero, but our choice of clamp value greatly affects slider precision. We attempt to use the specified precision to estimate a good lower bound.
        const int decimal_precision = is_floating_point ? GHParseFormatPrecision(format, 3) : 1;
        logarithmic_zero_epsilon = GHPow(0.1f, (float)decimal_precision);

        // Convert to parametric space, apply delta, convert back
        float v_old_parametric = ScaleRatioFromValueT<TYPE, SIGNEDTYPE, FLOATTYPE>(data_type, v_cur, v_min, v_max, is_logarithmic, logarithmic_zero_epsilon, zero_deadzone_halfsize);
        float v_new_parametric = v_old_parametric + g.DragCurrentAccum;
        v_cur = ScaleValueFromRatioT<TYPE, SIGNEDTYPE, FLOATTYPE>(data_type, v_new_parametric, v_min, v_max, is_logarithmic, logarithmic_zero_epsilon, zero_deadzone_halfsize);
        v_old_ref_for_accum_remainder = v_old_parametric;
    }
    else
    {
        v_cur += (SIGNEDTYPE)g.DragCurrentAccum;
    }

    // Round to user desired precision based on format string
    if (is_floating_point && !(flags & GHUISliderFlags_NoRoundToFormat))
        v_cur = RoundScalarWithFormatT<TYPE>(format, data_type, v_cur);

    // Preserve remainder after rounding has been applied. This also allow slow tweaking of values.
    g.DragCurrentAccumDirty = false;
    if (is_logarithmic)
    {
        // Convert to parametric space, apply delta, convert back
        float v_new_parametric = ScaleRatioFromValueT<TYPE, SIGNEDTYPE, FLOATTYPE>(data_type, v_cur, v_min, v_max, is_logarithmic, logarithmic_zero_epsilon, zero_deadzone_halfsize);
        g.DragCurrentAccum -= (float)(v_new_parametric - v_old_ref_for_accum_remainder);
    }
    else
    {
        g.DragCurrentAccum -= (float)((SIGNEDTYPE)v_cur - (SIGNEDTYPE)*v);
    }

    // Lose zero sign for float/double
    if (v_cur == (TYPE)-0)
        v_cur = (TYPE)0;

    // Clamp values (+ handle overflow/wrap-around for integer types)
    if (*v != v_cur && is_clamped)
    {
        if (v_cur < v_min || (v_cur > *v && adjust_delta < 0.0f && !is_floating_point))
            v_cur = v_min;
        if (v_cur > v_max || (v_cur < *v && adjust_delta > 0.0f && !is_floating_point))
            v_cur = v_max;
    }

    // Apply result
    if (*v == v_cur)
        return false;
    *v = v_cur;
    return true;
}

bool GHUI::DragBehavior(GHUIID id, GHUIDataType data_type, void* p_v, float v_speed, const void* p_min, const void* p_max, const char* format, GHUISliderFlags flags)
{
    // Read ghui.cpp "API BREAKING CHANGES" section for 1.78 if you hit this assert.
    GH_ASSERT((flags == 1 || (flags & GHUISliderFlags_InvalidMask_) == 0) && "Invalid GHUISliderFlags flags! Has the 'float power' argument been mistakenly cast to flags? Call function with GHUISliderFlags_Logarithmic flags instead.");

    GHUIContext& g = *GGHUI;
    if (g.ActiveId == id)
    {
        // Those are the things we can do easily outside the DragBehaviorT<> template, saves code generation.
        if (g.ActiveIdSource == GHUIInputSource_Mouse && !g.IO.MouseDown[0])
            ClearActiveID();
        else if ((g.ActiveIdSource == GHUIInputSource_Keyboard || g.ActiveIdSource == GHUIInputSource_Gamepad) && g.NavActivatePressedId == id && !g.ActiveIdIsJustActivated)
            ClearActiveID();
    }
    if (g.ActiveId != id)
        return false;
    if ((g.LastItemData.InFlags & GHUIItemFlags_ReadOnly) || (flags & GHUISliderFlags_ReadOnly))
        return false;

    switch (data_type)
    {
    case GHUIDataType_S8:     { GHS32 v32 = (GHS32)*(GHS8*)p_v;  bool r = DragBehaviorT<GHS32, GHS32, float>(GHUIDataType_S32, &v32, v_speed, p_min ? *(const GHS8*) p_min : GH_S8_MIN,  p_max ? *(const GHS8*)p_max  : GH_S8_MAX,  format, flags); if (r) *(GHS8*)p_v = (GHS8)v32; return r; }
    case GHUIDataType_U8:     { GHU32 v32 = (GHU32)*(GHU8*)p_v;  bool r = DragBehaviorT<GHU32, GHS32, float>(GHUIDataType_U32, &v32, v_speed, p_min ? *(const GHU8*) p_min : GH_U8_MIN,  p_max ? *(const GHU8*)p_max  : GH_U8_MAX,  format, flags); if (r) *(GHU8*)p_v = (GHU8)v32; return r; }
    case GHUIDataType_S16:    { GHS32 v32 = (GHS32)*(GHS16*)p_v; bool r = DragBehaviorT<GHS32, GHS32, float>(GHUIDataType_S32, &v32, v_speed, p_min ? *(const GHS16*)p_min : GH_S16_MIN, p_max ? *(const GHS16*)p_max : GH_S16_MAX, format, flags); if (r) *(GHS16*)p_v = (GHS16)v32; return r; }
    case GHUIDataType_U16:    { GHU32 v32 = (GHU32)*(GHU16*)p_v; bool r = DragBehaviorT<GHU32, GHS32, float>(GHUIDataType_U32, &v32, v_speed, p_min ? *(const GHU16*)p_min : GH_U16_MIN, p_max ? *(const GHU16*)p_max : GH_U16_MAX, format, flags); if (r) *(GHU16*)p_v = (GHU16)v32; return r; }
    case GHUIDataType_S32:    return DragBehaviorT<GHS32, GHS32, float >(data_type, (GHS32*)p_v,  v_speed, p_min ? *(const GHS32* )p_min : GH_S32_MIN, p_max ? *(const GHS32* )p_max : GH_S32_MAX, format, flags);
    case GHUIDataType_U32:    return DragBehaviorT<GHU32, GHS32, float >(data_type, (GHU32*)p_v,  v_speed, p_min ? *(const GHU32* )p_min : GH_U32_MIN, p_max ? *(const GHU32* )p_max : GH_U32_MAX, format, flags);
    case GHUIDataType_S64:    return DragBehaviorT<GHS64, GHS64, double>(data_type, (GHS64*)p_v,  v_speed, p_min ? *(const GHS64* )p_min : GH_S64_MIN, p_max ? *(const GHS64* )p_max : GH_S64_MAX, format, flags);
    case GHUIDataType_U64:    return DragBehaviorT<GHU64, GHS64, double>(data_type, (GHU64*)p_v,  v_speed, p_min ? *(const GHU64* )p_min : GH_U64_MIN, p_max ? *(const GHU64* )p_max : GH_U64_MAX, format, flags);
    case GHUIDataType_Float:  return DragBehaviorT<float, float, float >(data_type, (float*)p_v,  v_speed, p_min ? *(const float* )p_min : -FLT_MAX,   p_max ? *(const float* )p_max : FLT_MAX,    format, flags);
    case GHUIDataType_Double: return DragBehaviorT<double,double,double>(data_type, (double*)p_v, v_speed, p_min ? *(const double*)p_min : -DBL_MAX,   p_max ? *(const double*)p_max : DBL_MAX,    format, flags);
    case GHUIDataType_COUNT:  break;
    }
    GH_ASSERT(0);
    return false;
}

// Note: p_data, p_min and p_max are _pointers_ to a memory address holding the data. For a Drag widget, p_min and p_max are optional.
// Read code of e.g. DragFloat(), DragInt() etc. or examples in 'Demo->Widgets->Data Types' to understand how to use this function directly.
bool GHUI::DragScalar(const char* label, GHUIDataType data_type, void* p_data, float v_speed, const void* p_min, const void* p_max, const char* format, GHUISliderFlags flags)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return false;

    GHUIContext& g = *GGHUI;
    const GHUIStyle& style = g.Style;
    const GHUIID id = form->GetID(label);
    const float w = CalcItemWidth();

    const GHVec2 label_size = CalcTextSize(label, NULL, true);
    const GHRect frame_bb(form->DC.CursorPos, form->DC.CursorPos + GHVec2(w, label_size.y + style.FramePadding.y * 2.0f));
    const GHRect total_bb(frame_bb.Min, frame_bb.Max + GHVec2(label_size.x > 0.0f ? style.ItemInnerSpacing.x + label_size.x : 0.0f, 0.0f));

    const bool temp_input_allowed = (flags & GHUISliderFlags_NoInput) == 0;
    ItemSize(total_bb, style.FramePadding.y);
    if (!ItemAdd(total_bb, id, &frame_bb, temp_input_allowed ? GHUIItemFlags_Inputable : 0))
        return false;

    // Default format string when passing NULL
    if (format == NULL)
        format = DataTypeGetInfo(data_type)->PrintFmt;

    const bool hovered = ItemHoverable(frame_bb, id, g.LastItemData.InFlags);
    bool temp_input_is_active = temp_input_allowed && TempInputIsActive(id);
    if (!temp_input_is_active)
    {
        // Tabbing or CTRL-clicking on Drag turns it into an InputText
        const bool input_requested_by_tabbing = temp_input_allowed && (g.LastItemData.StatusFlags & GHUIItemStatusFlags_FocusedByTabbing) != 0;
        const bool clicked = hovered && IsMouseClicked(0, id);
        const bool double_clicked = (hovered && g.IO.MouseClickedCount[0] == 2 && TestKeyOwner(GHUIKey_MouseLeft, id));
        const bool make_active = (input_requested_by_tabbing || clicked || double_clicked || g.NavActivateId == id);
        if (make_active && (clicked || double_clicked))
            SetKeyOwner(GHUIKey_MouseLeft, id);
        if (make_active && temp_input_allowed)
            if (input_requested_by_tabbing || (clicked && g.IO.KeyCtrl) || double_clicked || (g.NavActivateId == id && (g.NavActivateFlags & GHUIActivateFlags_PreferInput)))
                temp_input_is_active = true;

        // (Optional) simple click (without moving) turns Drag into an InputText
        if (g.IO.ConfigDragClickToInputText && temp_input_allowed && !temp_input_is_active)
            if (g.ActiveId == id && hovered && g.IO.MouseReleased[0] && !IsMouseDragPastThreshold(0, g.IO.MouseDragThreshold * DRAG_MOUSE_THRESHOLD_FACTOR))
            {
                g.NavActivateId = id;
                g.NavActivateFlags = GHUIActivateFlags_PreferInput;
                temp_input_is_active = true;
            }

        if (make_active && !temp_input_is_active)
        {
            SetActiveID(id, form);
            SetFocusID(id, form);
            FocusForm(form);
            g.ActiveIdUsingNavDirMask = (1 << GHUIDir_Left) | (1 << GHUIDir_Right);
        }
    }

    if (temp_input_is_active)
    {
        // Only clamp CTRL+Click input when GHUISliderFlags_AlwaysClamp is set
        const bool is_clamp_input = (flags & GHUISliderFlags_AlwaysClamp) != 0 && (p_min == NULL || p_max == NULL || DataTypeCompare(data_type, p_min, p_max) < 0);
        return TempInputScalar(frame_bb, id, label, data_type, p_data, format, is_clamp_input ? p_min : NULL, is_clamp_input ? p_max : NULL);
    }

    // Draw frame
    const GHU32 frame_col = GetColorU32(g.ActiveId == id ? GHUICol_FrameBgActive : hovered ? GHUICol_FrameBgHovered : GHUICol_FrameBg);
    RenderNavHighlight(frame_bb, id);
    RenderFrame(frame_bb.Min, frame_bb.Max, frame_col, true, style.FrameRounding);

    // Drag behavior
    const bool value_changed = DragBehavior(id, data_type, p_data, v_speed, p_min, p_max, format, flags);
    if (value_changed)
        MarkItemEdited(id);

    // Display value using user-provided display format so user can add prefix/suffix/decorations to the value.
    char value_buf[64];
    const char* value_buf_end = value_buf + DataTypeFormatString(value_buf, GH_ARRAYSIZE(value_buf), data_type, p_data, format);
    if (g.LogEnabled)
        LogSetNextTextDecoration("{", "}");
    RenderTextClipped(frame_bb.Min, frame_bb.Max, value_buf, value_buf_end, NULL, GHVec2(0.5f, 0.5f));

    if (label_size.x > 0.0f)
        RenderText(GHVec2(frame_bb.Max.x + style.ItemInnerSpacing.x, frame_bb.Min.y + style.FramePadding.y), label);

    GHUI_TEST_ENGINE_ITEM_INFO(id, label, g.LastItemData.StatusFlags | (temp_input_allowed ? GHUIItemStatusFlags_Inputable : 0));
    return value_changed;
}

bool GHUI::DragScalarN(const char* label, GHUIDataType data_type, void* p_data, int components, float v_speed, const void* p_min, const void* p_max, const char* format, GHUISliderFlags flags)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return false;

    GHUIContext& g = *GGHUI;
    bool value_changed = false;
    BeginGroup();
    PushID(label);
    PushMultiItemsWidths(components, CalcItemWidth());
    size_t type_size = GDataTypeInfo[data_type].Size;
    for (int i = 0; i < components; i++)
    {
        PushID(i);
        if (i > 0)
            SameLine(0, g.Style.ItemInnerSpacing.x);
        value_changed |= DragScalar("", data_type, p_data, v_speed, p_min, p_max, format, flags);
        PopID();
        PopItemWidth();
        p_data = (void*)((char*)p_data + type_size);
    }
    PopID();

    const char* label_end = FindRenderedTextEnd(label);
    if (label != label_end)
    {
        SameLine(0, g.Style.ItemInnerSpacing.x);
        TextEx(label, label_end);
    }

    EndGroup();
    return value_changed;
}

bool GHUI::DragFloat(const char* label, float* v, float v_speed, float v_min, float v_max, const char* format, GHUISliderFlags flags)
{
    return DragScalar(label, GHUIDataType_Float, v, v_speed, &v_min, &v_max, format, flags);
}

bool GHUI::DragFloat2(const char* label, float v[2], float v_speed, float v_min, float v_max, const char* format, GHUISliderFlags flags)
{
    return DragScalarN(label, GHUIDataType_Float, v, 2, v_speed, &v_min, &v_max, format, flags);
}

bool GHUI::DragFloat3(const char* label, float v[3], float v_speed, float v_min, float v_max, const char* format, GHUISliderFlags flags)
{
    return DragScalarN(label, GHUIDataType_Float, v, 3, v_speed, &v_min, &v_max, format, flags);
}

bool GHUI::DragFloat4(const char* label, float v[4], float v_speed, float v_min, float v_max, const char* format, GHUISliderFlags flags)
{
    return DragScalarN(label, GHUIDataType_Float, v, 4, v_speed, &v_min, &v_max, format, flags);
}

// NB: You likely want to specify the GHUISliderFlags_AlwaysClamp when using this.
bool GHUI::DragFloatRange2(const char* label, float* v_current_min, float* v_current_max, float v_speed, float v_min, float v_max, const char* format, const char* format_max, GHUISliderFlags flags)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return false;

    GHUIContext& g = *GGHUI;
    PushID(label);
    BeginGroup();
    PushMultiItemsWidths(2, CalcItemWidth());

    float min_min = (v_min >= v_max) ? -FLT_MAX : v_min;
    float min_max = (v_min >= v_max) ? *v_current_max : GHMin(v_max, *v_current_max);
    GHUISliderFlags min_flags = flags | ((min_min == min_max) ? GHUISliderFlags_ReadOnly : 0);
    bool value_changed = DragScalar("##min", GHUIDataType_Float, v_current_min, v_speed, &min_min, &min_max, format, min_flags);
    PopItemWidth();
    SameLine(0, g.Style.ItemInnerSpacing.x);

    float max_min = (v_min >= v_max) ? *v_current_min : GHMax(v_min, *v_current_min);
    float max_max = (v_min >= v_max) ? FLT_MAX : v_max;
    GHUISliderFlags max_flags = flags | ((max_min == max_max) ? GHUISliderFlags_ReadOnly : 0);
    value_changed |= DragScalar("##max", GHUIDataType_Float, v_current_max, v_speed, &max_min, &max_max, format_max ? format_max : format, max_flags);
    PopItemWidth();
    SameLine(0, g.Style.ItemInnerSpacing.x);

    TextEx(label, FindRenderedTextEnd(label));
    EndGroup();
    PopID();

    return value_changed;
}

// NB: v_speed is float to allow adjusting the drag speed with more precision
bool GHUI::DragInt(const char* label, int* v, float v_speed, int v_min, int v_max, const char* format, GHUISliderFlags flags)
{
    return DragScalar(label, GHUIDataType_S32, v, v_speed, &v_min, &v_max, format, flags);
}

bool GHUI::DragInt2(const char* label, int v[2], float v_speed, int v_min, int v_max, const char* format, GHUISliderFlags flags)
{
    return DragScalarN(label, GHUIDataType_S32, v, 2, v_speed, &v_min, &v_max, format, flags);
}

bool GHUI::DragInt3(const char* label, int v[3], float v_speed, int v_min, int v_max, const char* format, GHUISliderFlags flags)
{
    return DragScalarN(label, GHUIDataType_S32, v, 3, v_speed, &v_min, &v_max, format, flags);
}

bool GHUI::DragInt4(const char* label, int v[4], float v_speed, int v_min, int v_max, const char* format, GHUISliderFlags flags)
{
    return DragScalarN(label, GHUIDataType_S32, v, 4, v_speed, &v_min, &v_max, format, flags);
}

// NB: You likely want to specify the GHUISliderFlags_AlwaysClamp when using this.
bool GHUI::DragIntRange2(const char* label, int* v_current_min, int* v_current_max, float v_speed, int v_min, int v_max, const char* format, const char* format_max, GHUISliderFlags flags)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return false;

    GHUIContext& g = *GGHUI;
    PushID(label);
    BeginGroup();
    PushMultiItemsWidths(2, CalcItemWidth());

    int min_min = (v_min >= v_max) ? INT_MIN : v_min;
    int min_max = (v_min >= v_max) ? *v_current_max : GHMin(v_max, *v_current_max);
    GHUISliderFlags min_flags = flags | ((min_min == min_max) ? GHUISliderFlags_ReadOnly : 0);
    bool value_changed = DragInt("##min", v_current_min, v_speed, min_min, min_max, format, min_flags);
    PopItemWidth();
    SameLine(0, g.Style.ItemInnerSpacing.x);

    int max_min = (v_min >= v_max) ? *v_current_min : GHMax(v_min, *v_current_min);
    int max_max = (v_min >= v_max) ? INT_MAX : v_max;
    GHUISliderFlags max_flags = flags | ((max_min == max_max) ? GHUISliderFlags_ReadOnly : 0);
    value_changed |= DragInt("##max", v_current_max, v_speed, max_min, max_max, format_max ? format_max : format, max_flags);
    PopItemWidth();
    SameLine(0, g.Style.ItemInnerSpacing.x);

    TextEx(label, FindRenderedTextEnd(label));
    EndGroup();
    PopID();

    return value_changed;
}

//-------------------------------------------------------------------------
// [SECTION] Widgets: SliderScalar, SliderFloat, SliderInt, etc.
//-------------------------------------------------------------------------
// - ScaleRatioFromValueT<> [Internal]
// - ScaleValueFromRatioT<> [Internal]
// - SliderBehaviorT<>() [Internal]
// - SliderBehavior() [Internal]
// - SliderScalar()
// - SliderScalarN()
// - SliderFloat()
// - SliderFloat2()
// - SliderFloat3()
// - SliderFloat4()
// - SliderAngle()
// - SliderInt()
// - SliderInt2()
// - SliderInt3()
// - SliderInt4()
// - VSliderScalar()
// - VSliderFloat()
// - VSliderInt()
//-------------------------------------------------------------------------

// Convert a value v in the output space of a slider into a parametric position on the slider itself (the logical opposite of ScaleValueFromRatioT)
template<typename TYPE, typename SIGNEDTYPE, typename FLOATTYPE>
float GHUI::ScaleRatioFromValueT(GHUIDataType data_type, TYPE v, TYPE v_min, TYPE v_max, bool is_logarithmic, float logarithmic_zero_epsilon, float zero_deadzone_halfsize)
{
    if (v_min == v_max)
        return 0.0f;
    GH_UNUSED(data_type);

    const TYPE v_clamped = (v_min < v_max) ? GHClamp(v, v_min, v_max) : GHClamp(v, v_max, v_min);
    if (is_logarithmic)
    {
        bool flipped = v_max < v_min;

        if (flipped) // Handle the case where the range is backwards
            GHSwap(v_min, v_max);

        // Fudge min/max to avoid getting close to log(0)
        FLOATTYPE v_min_fudged = (GHAbs((FLOATTYPE)v_min) < logarithmic_zero_epsilon) ? ((v_min < 0.0f) ? -logarithmic_zero_epsilon : logarithmic_zero_epsilon) : (FLOATTYPE)v_min;
        FLOATTYPE v_max_fudged = (GHAbs((FLOATTYPE)v_max) < logarithmic_zero_epsilon) ? ((v_max < 0.0f) ? -logarithmic_zero_epsilon : logarithmic_zero_epsilon) : (FLOATTYPE)v_max;

        // Awkward special cases - we need ranges of the form (-100 .. 0) to convert to (-100 .. -epsilon), not (-100 .. epsilon)
        if ((v_min == 0.0f) && (v_max < 0.0f))
            v_min_fudged = -logarithmic_zero_epsilon;
        else if ((v_max == 0.0f) && (v_min < 0.0f))
            v_max_fudged = -logarithmic_zero_epsilon;

        float result;
        if (v_clamped <= v_min_fudged)
            result = 0.0f; // Workaround for values that are in-range but below our fudge
        else if (v_clamped >= v_max_fudged)
            result = 1.0f; // Workaround for values that are in-range but above our fudge
        else if ((v_min * v_max) < 0.0f) // Range crosses zero, so split into two portions
        {
            float zero_point_center = (-(float)v_min) / ((float)v_max - (float)v_min); // The zero point in parametric space.  There's an argument we should take the logarithmic nature into account when calculating this, but for now this should do (and the most common case of a symmetrical range works fine)
            float zero_point_snap_L = zero_point_center - zero_deadzone_halfsize;
            float zero_point_snap_R = zero_point_center + zero_deadzone_halfsize;
            if (v == 0.0f)
                result = zero_point_center; // Special case for exactly zero
            else if (v < 0.0f)
                result = (1.0f - (float)(GHLog(-(FLOATTYPE)v_clamped / logarithmic_zero_epsilon) / GHLog(-v_min_fudged / logarithmic_zero_epsilon))) * zero_point_snap_L;
            else
                result = zero_point_snap_R + ((float)(GHLog((FLOATTYPE)v_clamped / logarithmic_zero_epsilon) / GHLog(v_max_fudged / logarithmic_zero_epsilon)) * (1.0f - zero_point_snap_R));
        }
        else if ((v_min < 0.0f) || (v_max < 0.0f)) // Entirely negative slider
            result = 1.0f - (float)(GHLog(-(FLOATTYPE)v_clamped / -v_max_fudged) / GHLog(-v_min_fudged / -v_max_fudged));
        else
            result = (float)(GHLog((FLOATTYPE)v_clamped / v_min_fudged) / GHLog(v_max_fudged / v_min_fudged));

        return flipped ? (1.0f - result) : result;
    }
    else
    {
        // Linear slider
        return (float)((FLOATTYPE)(SIGNEDTYPE)(v_clamped - v_min) / (FLOATTYPE)(SIGNEDTYPE)(v_max - v_min));
    }
}

// Convert a parametric position on a slider into a value v in the output space (the logical opposite of ScaleRatioFromValueT)
template<typename TYPE, typename SIGNEDTYPE, typename FLOATTYPE>
TYPE GHUI::ScaleValueFromRatioT(GHUIDataType data_type, float t, TYPE v_min, TYPE v_max, bool is_logarithmic, float logarithmic_zero_epsilon, float zero_deadzone_halfsize)
{
    // We special-case the extents because otherwise our logarithmic fudging can lead to "mathematically correct"
    // but non-intuitive behaviors like a fully-left slider not actually reaching the minimum value. Also generally simpler.
    if (t <= 0.0f || v_min == v_max)
        return v_min;
    if (t >= 1.0f)
        return v_max;

    TYPE result = (TYPE)0;
    if (is_logarithmic)
    {
        // Fudge min/max to avoid getting silly results close to zero
        FLOATTYPE v_min_fudged = (GHAbs((FLOATTYPE)v_min) < logarithmic_zero_epsilon) ? ((v_min < 0.0f) ? -logarithmic_zero_epsilon : logarithmic_zero_epsilon) : (FLOATTYPE)v_min;
        FLOATTYPE v_max_fudged = (GHAbs((FLOATTYPE)v_max) < logarithmic_zero_epsilon) ? ((v_max < 0.0f) ? -logarithmic_zero_epsilon : logarithmic_zero_epsilon) : (FLOATTYPE)v_max;

        const bool flipped = v_max < v_min; // Check if range is "backwards"
        if (flipped)
            GHSwap(v_min_fudged, v_max_fudged);

        // Awkward special case - we need ranges of the form (-100 .. 0) to convert to (-100 .. -epsilon), not (-100 .. epsilon)
        if ((v_max == 0.0f) && (v_min < 0.0f))
            v_max_fudged = -logarithmic_zero_epsilon;

        float t_with_flip = flipped ? (1.0f - t) : t; // t, but flipped if necessary to account for us flipping the range

        if ((v_min * v_max) < 0.0f) // Range crosses zero, so we have to do this in two parts
        {
            float zero_point_center = (-(float)GHMin(v_min, v_max)) / GHAbs((float)v_max - (float)v_min); // The zero point in parametric space
            float zero_point_snap_L = zero_point_center - zero_deadzone_halfsize;
            float zero_point_snap_R = zero_point_center + zero_deadzone_halfsize;
            if (t_with_flip >= zero_point_snap_L && t_with_flip <= zero_point_snap_R)
                result = (TYPE)0.0f; // Special case to make getting exactly zero possible (the epsilon prevents it otherwise)
            else if (t_with_flip < zero_point_center)
                result = (TYPE)-(logarithmic_zero_epsilon * GHPow(-v_min_fudged / logarithmic_zero_epsilon, (FLOATTYPE)(1.0f - (t_with_flip / zero_point_snap_L))));
            else
                result = (TYPE)(logarithmic_zero_epsilon * GHPow(v_max_fudged / logarithmic_zero_epsilon, (FLOATTYPE)((t_with_flip - zero_point_snap_R) / (1.0f - zero_point_snap_R))));
        }
        else if ((v_min < 0.0f) || (v_max < 0.0f)) // Entirely negative slider
            result = (TYPE)-(-v_max_fudged * GHPow(-v_min_fudged / -v_max_fudged, (FLOATTYPE)(1.0f - t_with_flip)));
        else
            result = (TYPE)(v_min_fudged * GHPow(v_max_fudged / v_min_fudged, (FLOATTYPE)t_with_flip));
    }
    else
    {
        // Linear slider
        const bool is_floating_point = (data_type == GHUIDataType_Float) || (data_type == GHUIDataType_Double);
        if (is_floating_point)
        {
            result = GHLerp(v_min, v_max, t);
        }
        else if (t < 1.0)
        {
            // - For integer values we want the clicking position to match the grab box so we round above
            //   This code is carefully tuned to work with large values (e.g. high ranges of U64) while preserving this property..
            // - Not doing a *1.0 multiply at the end of a range as it tends to be lossy. While absolute aiming at a large s64/u64
            //   range is going to be imprecise anyway, with this check we at least make the edge values matches expected limits.
            FLOATTYPE v_new_off_f = (SIGNEDTYPE)(v_max - v_min) * t;
            result = (TYPE)((SIGNEDTYPE)v_min + (SIGNEDTYPE)(v_new_off_f + (FLOATTYPE)(v_min > v_max ? -0.5 : 0.5)));
        }
    }

    return result;
}

// FIXME: Try to move more of the code into shared SliderBehavior()
template<typename TYPE, typename SIGNEDTYPE, typename FLOATTYPE>
bool GHUI::SliderBehaviorT(const GHRect& bb, GHUIID id, GHUIDataType data_type, TYPE* v, const TYPE v_min, const TYPE v_max, const char* format, GHUISliderFlags flags, GHRect* out_grab_bb)
{
    GHUIContext& g = *GGHUI;
    const GHUIStyle& style = g.Style;

    const GHUIAxis axis = (flags & GHUISliderFlags_Vertical) ? GHUIAxis_Y : GHUIAxis_X;
    const bool is_logarithmic = (flags & GHUISliderFlags_Logarithmic) != 0;
    const bool is_floating_point = (data_type == GHUIDataType_Float) || (data_type == GHUIDataType_Double);
    const float v_range_f = (float)(v_min < v_max ? v_max - v_min : v_min - v_max); // We don't need high precision for what we do with it.

    // Calculate bounds
    const float grab_padding = 2.0f; // FIXME: Should be part of style.
    const float slider_sz = (bb.Max[axis] - bb.Min[axis]) - grab_padding * 2.0f;
    float grab_sz = style.GrabMinSize;
    if (!is_floating_point && v_range_f >= 0.0f)                         // v_range_f < 0 may happen on integer overflows
        grab_sz = GHMax(slider_sz / (v_range_f + 1), style.GrabMinSize); // For integer sliders: if possible have the grab size represent 1 unit
    grab_sz = GHMin(grab_sz, slider_sz);
    const float slider_usable_sz = slider_sz - grab_sz;
    const float slider_usable_pos_min = bb.Min[axis] + grab_padding + grab_sz * 0.5f;
    const float slider_usable_pos_max = bb.Max[axis] - grab_padding - grab_sz * 0.5f;

    float logarithmic_zero_epsilon = 0.0f; // Only valid when is_logarithmic is true
    float zero_deadzone_halfsize = 0.0f; // Only valid when is_logarithmic is true
    if (is_logarithmic)
    {
        // When using logarithmic sliders, we need to clamp to avoid hitting zero, but our choice of clamp value greatly affects slider precision. We attempt to use the specified precision to estimate a good lower bound.
        const int decimal_precision = is_floating_point ? GHParseFormatPrecision(format, 3) : 1;
        logarithmic_zero_epsilon = GHPow(0.1f, (float)decimal_precision);
        zero_deadzone_halfsize = (style.LogSliderDeadzone * 0.5f) / GHMax(slider_usable_sz, 1.0f);
    }

    // Process interacting with the slider
    bool value_changed = false;
    if (g.ActiveId == id)
    {
        bool set_new_value = false;
        float clicked_t = 0.0f;
        if (g.ActiveIdSource == GHUIInputSource_Mouse)
        {
            if (!g.IO.MouseDown[0])
            {
                ClearActiveID();
            }
            else
            {
                const float mouse_abs_pos = g.IO.MousePos[axis];
                if (g.ActiveIdIsJustActivated)
                {
                    float grab_t = ScaleRatioFromValueT<TYPE, SIGNEDTYPE, FLOATTYPE>(data_type, *v, v_min, v_max, is_logarithmic, logarithmic_zero_epsilon, zero_deadzone_halfsize);
                    if (axis == GHUIAxis_Y)
                        grab_t = 1.0f - grab_t;
                    const float grab_pos = GHLerp(slider_usable_pos_min, slider_usable_pos_max, grab_t);
                    const bool clicked_around_grab = (mouse_abs_pos >= grab_pos - grab_sz * 0.5f - 1.0f) && (mouse_abs_pos <= grab_pos + grab_sz * 0.5f + 1.0f); // No harm being extra generous here.
                    g.SliderGrabClickOffset = (clicked_around_grab && is_floating_point) ? mouse_abs_pos - grab_pos : 0.0f;
                }
                if (slider_usable_sz > 0.0f)
                    clicked_t = GHSaturate((mouse_abs_pos - g.SliderGrabClickOffset - slider_usable_pos_min) / slider_usable_sz);
                if (axis == GHUIAxis_Y)
                    clicked_t = 1.0f - clicked_t;
                set_new_value = true;
            }
        }
        else if (g.ActiveIdSource == GHUIInputSource_Keyboard || g.ActiveIdSource == GHUIInputSource_Gamepad)
        {
            if (g.ActiveIdIsJustActivated)
            {
                g.SliderCurrentAccum = 0.0f; // Reset any stored nav delta upon activation
                g.SliderCurrentAccumDirty = false;
            }

            float input_delta = (axis == GHUIAxis_X) ? GetNavTweakPressedAmount(axis) : -GetNavTweakPressedAmount(axis);
            if (input_delta != 0.0f)
            {
                const bool tweak_slow = IsKeyDown((g.NavInputSource == GHUIInputSource_Gamepad) ? GHUIKey_NavGamepadTweakSlow : GHUIKey_NavKeyboardTweakSlow);
                const bool tweak_fast = IsKeyDown((g.NavInputSource == GHUIInputSource_Gamepad) ? GHUIKey_NavGamepadTweakFast : GHUIKey_NavKeyboardTweakFast);
                const int decimal_precision = is_floating_point ? GHParseFormatPrecision(format, 3) : 0;
                if (decimal_precision > 0)
                {
                    input_delta /= 100.0f;    // Gamepad/keyboard tweak speeds in % of slider bounds
                    if (tweak_slow)
                        input_delta /= 10.0f;
                }
                else
                {
                    if ((v_range_f >= -100.0f && v_range_f <= 100.0f && v_range_f != 0.0f) || tweak_slow)
                        input_delta = ((input_delta < 0.0f) ? -1.0f : +1.0f) / v_range_f; // Gamepad/keyboard tweak speeds in integer steps
                    else
                        input_delta /= 100.0f;
                }
                if (tweak_fast)
                    input_delta *= 10.0f;

                g.SliderCurrentAccum += input_delta;
                g.SliderCurrentAccumDirty = true;
            }

            float delta = g.SliderCurrentAccum;
            if (g.NavActivatePressedId == id && !g.ActiveIdIsJustActivated)
            {
                ClearActiveID();
            }
            else if (g.SliderCurrentAccumDirty)
            {
                clicked_t = ScaleRatioFromValueT<TYPE, SIGNEDTYPE, FLOATTYPE>(data_type, *v, v_min, v_max, is_logarithmic, logarithmic_zero_epsilon, zero_deadzone_halfsize);

                if ((clicked_t >= 1.0f && delta > 0.0f) || (clicked_t <= 0.0f && delta < 0.0f)) // This is to avoid applying the saturation when already past the limits
                {
                    set_new_value = false;
                    g.SliderCurrentAccum = 0.0f; // If pushing up against the limits, don't continue to accumulate
                }
                else
                {
                    set_new_value = true;
                    float old_clicked_t = clicked_t;
                    clicked_t = GHSaturate(clicked_t + delta);

                    // Calculate what our "new" clicked_t will be, and thus how far we actually moved the slider, and subtract this from the accumulator
                    TYPE v_new = ScaleValueFromRatioT<TYPE, SIGNEDTYPE, FLOATTYPE>(data_type, clicked_t, v_min, v_max, is_logarithmic, logarithmic_zero_epsilon, zero_deadzone_halfsize);
                    if (is_floating_point && !(flags & GHUISliderFlags_NoRoundToFormat))
                        v_new = RoundScalarWithFormatT<TYPE>(format, data_type, v_new);
                    float new_clicked_t = ScaleRatioFromValueT<TYPE, SIGNEDTYPE, FLOATTYPE>(data_type, v_new, v_min, v_max, is_logarithmic, logarithmic_zero_epsilon, zero_deadzone_halfsize);

                    if (delta > 0)
                        g.SliderCurrentAccum -= GHMin(new_clicked_t - old_clicked_t, delta);
                    else
                        g.SliderCurrentAccum -= GHMax(new_clicked_t - old_clicked_t, delta);
                }

                g.SliderCurrentAccumDirty = false;
            }
        }

        if (set_new_value)
            if ((g.LastItemData.InFlags & GHUIItemFlags_ReadOnly) || (flags & GHUISliderFlags_ReadOnly))
                set_new_value = false;

        if (set_new_value)
        {
            TYPE v_new = ScaleValueFromRatioT<TYPE, SIGNEDTYPE, FLOATTYPE>(data_type, clicked_t, v_min, v_max, is_logarithmic, logarithmic_zero_epsilon, zero_deadzone_halfsize);

            // Round to user desired precision based on format string
            if (is_floating_point && !(flags & GHUISliderFlags_NoRoundToFormat))
                v_new = RoundScalarWithFormatT<TYPE>(format, data_type, v_new);

            // Apply result
            if (*v != v_new)
            {
                *v = v_new;
                value_changed = true;
            }
        }
    }

    if (slider_sz < 1.0f)
    {
        *out_grab_bb = GHRect(bb.Min, bb.Min);
    }
    else
    {
        // Output grab position so it can be displayed by the caller
        float grab_t = ScaleRatioFromValueT<TYPE, SIGNEDTYPE, FLOATTYPE>(data_type, *v, v_min, v_max, is_logarithmic, logarithmic_zero_epsilon, zero_deadzone_halfsize);
        if (axis == GHUIAxis_Y)
            grab_t = 1.0f - grab_t;
        const float grab_pos = GHLerp(slider_usable_pos_min, slider_usable_pos_max, grab_t);
        if (axis == GHUIAxis_X)
            *out_grab_bb = GHRect(grab_pos - grab_sz * 0.5f, bb.Min.y + grab_padding, grab_pos + grab_sz * 0.5f, bb.Max.y - grab_padding);
        else
            *out_grab_bb = GHRect(bb.Min.x + grab_padding, grab_pos - grab_sz * 0.5f, bb.Max.x - grab_padding, grab_pos + grab_sz * 0.5f);
    }

    return value_changed;
}

// For 32-bit and larger types, slider bounds are limited to half the natural type range.
// So e.g. an integer Slider between INT_MAX-10 and INT_MAX will fail, but an integer Slider between INT_MAX/2-10 and INT_MAX/2 will be ok.
// It would be possible to lift that limitation with some work but it doesn't seem to be worth it for sliders.
bool GHUI::SliderBehavior(const GHRect& bb, GHUIID id, GHUIDataType data_type, void* p_v, const void* p_min, const void* p_max, const char* format, GHUISliderFlags flags, GHRect* out_grab_bb)
{
    // Read ghui.cpp "API BREAKING CHANGES" section for 1.78 if you hit this assert.
    GH_ASSERT((flags == 1 || (flags & GHUISliderFlags_InvalidMask_) == 0) && "Invalid GHUISliderFlags flag!  Has the 'float power' argument been mistakenly cast to flags? Call function with GHUISliderFlags_Logarithmic flags instead.");

    switch (data_type)
    {
    case GHUIDataType_S8:  { GHS32 v32 = (GHS32)*(GHS8*)p_v;  bool r = SliderBehaviorT<GHS32, GHS32, float>(bb, id, GHUIDataType_S32, &v32, *(const GHS8*)p_min,  *(const GHS8*)p_max,  format, flags, out_grab_bb); if (r) *(GHS8*)p_v  = (GHS8)v32;  return r; }
    case GHUIDataType_U8:  { GHU32 v32 = (GHU32)*(GHU8*)p_v;  bool r = SliderBehaviorT<GHU32, GHS32, float>(bb, id, GHUIDataType_U32, &v32, *(const GHU8*)p_min,  *(const GHU8*)p_max,  format, flags, out_grab_bb); if (r) *(GHU8*)p_v  = (GHU8)v32;  return r; }
    case GHUIDataType_S16: { GHS32 v32 = (GHS32)*(GHS16*)p_v; bool r = SliderBehaviorT<GHS32, GHS32, float>(bb, id, GHUIDataType_S32, &v32, *(const GHS16*)p_min, *(const GHS16*)p_max, format, flags, out_grab_bb); if (r) *(GHS16*)p_v = (GHS16)v32; return r; }
    case GHUIDataType_U16: { GHU32 v32 = (GHU32)*(GHU16*)p_v; bool r = SliderBehaviorT<GHU32, GHS32, float>(bb, id, GHUIDataType_U32, &v32, *(const GHU16*)p_min, *(const GHU16*)p_max, format, flags, out_grab_bb); if (r) *(GHU16*)p_v = (GHU16)v32; return r; }
    case GHUIDataType_S32:
        GH_ASSERT(*(const GHS32*)p_min >= GH_S32_MIN / 2 && *(const GHS32*)p_max <= GH_S32_MAX / 2);
        return SliderBehaviorT<GHS32, GHS32, float >(bb, id, data_type, (GHS32*)p_v,  *(const GHS32*)p_min,  *(const GHS32*)p_max,  format, flags, out_grab_bb);
    case GHUIDataType_U32:
        GH_ASSERT(*(const GHU32*)p_max <= GH_U32_MAX / 2);
        return SliderBehaviorT<GHU32, GHS32, float >(bb, id, data_type, (GHU32*)p_v,  *(const GHU32*)p_min,  *(const GHU32*)p_max,  format, flags, out_grab_bb);
    case GHUIDataType_S64:
        GH_ASSERT(*(const GHS64*)p_min >= GH_S64_MIN / 2 && *(const GHS64*)p_max <= GH_S64_MAX / 2);
        return SliderBehaviorT<GHS64, GHS64, double>(bb, id, data_type, (GHS64*)p_v,  *(const GHS64*)p_min,  *(const GHS64*)p_max,  format, flags, out_grab_bb);
    case GHUIDataType_U64:
        GH_ASSERT(*(const GHU64*)p_max <= GH_U64_MAX / 2);
        return SliderBehaviorT<GHU64, GHS64, double>(bb, id, data_type, (GHU64*)p_v,  *(const GHU64*)p_min,  *(const GHU64*)p_max,  format, flags, out_grab_bb);
    case GHUIDataType_Float:
        GH_ASSERT(*(const float*)p_min >= -FLT_MAX / 2.0f && *(const float*)p_max <= FLT_MAX / 2.0f);
        return SliderBehaviorT<float, float, float >(bb, id, data_type, (float*)p_v,  *(const float*)p_min,  *(const float*)p_max,  format, flags, out_grab_bb);
    case GHUIDataType_Double:
        GH_ASSERT(*(const double*)p_min >= -DBL_MAX / 2.0f && *(const double*)p_max <= DBL_MAX / 2.0f);
        return SliderBehaviorT<double, double, double>(bb, id, data_type, (double*)p_v, *(const double*)p_min, *(const double*)p_max, format, flags, out_grab_bb);
    case GHUIDataType_COUNT: break;
    }
    GH_ASSERT(0);
    return false;
}

// Note: p_data, p_min and p_max are _pointers_ to a memory address holding the data. For a slider, they are all required.
// Read code of e.g. SliderFloat(), SliderInt() etc. or examples in 'Demo->Widgets->Data Types' to understand how to use this function directly.
bool GHUI::SliderScalar(const char* label, GHUIDataType data_type, void* p_data, const void* p_min, const void* p_max, const char* format, GHUISliderFlags flags)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return false;

    GHUIContext& g = *GGHUI;
    const GHUIStyle& style = g.Style;
    const GHUIID id = form->GetID(label);
    const float w = CalcItemWidth();

    const GHVec2 label_size = CalcTextSize(label, NULL, true);
    const GHRect frame_bb(form->DC.CursorPos, form->DC.CursorPos + GHVec2(w, label_size.y + style.FramePadding.y * 2.0f));
    const GHRect total_bb(frame_bb.Min, frame_bb.Max + GHVec2(label_size.x > 0.0f ? style.ItemInnerSpacing.x + label_size.x : 0.0f, 0.0f));

    const bool temp_input_allowed = (flags & GHUISliderFlags_NoInput) == 0;
    ItemSize(total_bb, style.FramePadding.y);
    if (!ItemAdd(total_bb, id, &frame_bb, temp_input_allowed ? GHUIItemFlags_Inputable : 0))
        return false;

    // Default format string when passing NULL
    if (format == NULL)
        format = DataTypeGetInfo(data_type)->PrintFmt;

    const bool hovered = ItemHoverable(frame_bb, id, g.LastItemData.InFlags);
    bool temp_input_is_active = temp_input_allowed && TempInputIsActive(id);
    if (!temp_input_is_active)
    {
        // Tabbing or CTRL-clicking on Slider turns it into an input box
        const bool input_requested_by_tabbing = temp_input_allowed && (g.LastItemData.StatusFlags & GHUIItemStatusFlags_FocusedByTabbing) != 0;
        const bool clicked = hovered && IsMouseClicked(0, id);
        const bool make_active = (input_requested_by_tabbing || clicked || g.NavActivateId == id);
        if (make_active && clicked)
            SetKeyOwner(GHUIKey_MouseLeft, id);
        if (make_active && temp_input_allowed)
            if (input_requested_by_tabbing || (clicked && g.IO.KeyCtrl) || (g.NavActivateId == id && (g.NavActivateFlags & GHUIActivateFlags_PreferInput)))
                temp_input_is_active = true;

        if (make_active && !temp_input_is_active)
        {
            SetActiveID(id, form);
            SetFocusID(id, form);
            FocusForm(form);
            g.ActiveIdUsingNavDirMask |= (1 << GHUIDir_Left) | (1 << GHUIDir_Right);
        }
    }

    if (temp_input_is_active)
    {
        // Only clamp CTRL+Click input when GHUISliderFlags_AlwaysClamp is set
        const bool is_clamp_input = (flags & GHUISliderFlags_AlwaysClamp) != 0;
        return TempInputScalar(frame_bb, id, label, data_type, p_data, format, is_clamp_input ? p_min : NULL, is_clamp_input ? p_max : NULL);
    }

    // Draw frame
    const GHU32 frame_col = GetColorU32(g.ActiveId == id ? GHUICol_FrameBgActive : hovered ? GHUICol_FrameBgHovered : GHUICol_FrameBg);
    RenderNavHighlight(frame_bb, id);
    RenderFrame(frame_bb.Min, frame_bb.Max, frame_col, true, g.Style.FrameRounding);

    // Slider behavior
    GHRect grab_bb;
    const bool value_changed = SliderBehavior(frame_bb, id, data_type, p_data, p_min, p_max, format, flags, &grab_bb);
    if (value_changed)
        MarkItemEdited(id);

    // Render grab
    if (grab_bb.Max.x > grab_bb.Min.x)
    {
        GHUIStorage* storage = GHUI::GetStateStorage();
        const GHUIID grab_id = id;

        float target = g.ActiveId == id ? 1.0f : 0.0f;
        float anim_t = storage->GetFloat(grab_id, target);
        anim_t = anim_t + (target - anim_t) * 0.25f;
        storage->SetFloat(grab_id, anim_t);

        float grab_width  = grab_bb.Max.x - grab_bb.Min.x;
        float grab_height = grab_bb.Max.y - grab_bb.Min.y;

        float target_width = grab_width + (grab_height - grab_width) * anim_t;
        float half_width = target_width * 0.5f;
        GHVec2 grab_center = (grab_bb.Min + grab_bb.Max) * 0.5f;

        float min_x = grab_center.x - half_width;
        float max_x = grab_center.x + half_width;
        if (min_x < frame_bb.Min.x) { min_x = frame_bb.Min.x; max_x = min_x + target_width; }
        if (max_x > frame_bb.Max.x) { max_x = frame_bb.Max.x; min_x = max_x - target_width; }

        GHVec2 new_min(min_x, grab_bb.Min.y);
        GHVec2 new_max(max_x, grab_bb.Max.y);

        GHU32 grab_col = GetColorU32(g.ActiveId == id ? GHUICol_SliderGrabActive : GHUICol_SliderGrab);
        form->DrawList->AddRectFilled(new_min, new_max, grab_col, style.GrabRounding);
    }

    // Display value using user-provided display format so user can add prefix/suffix/decorations to the value.
    char value_buf[64];
    const char* value_buf_end = value_buf + DataTypeFormatString(value_buf, GH_ARRAYSIZE(value_buf), data_type, p_data, format);
    if (g.LogEnabled)
        LogSetNextTextDecoration("{", "}");
    RenderTextClipped(frame_bb.Min, frame_bb.Max, value_buf, value_buf_end, NULL, GHVec2(0.5f, 0.5f));

    if (label_size.x > 0.0f)
        RenderText(GHVec2(frame_bb.Max.x + style.ItemInnerSpacing.x, frame_bb.Min.y + style.FramePadding.y), label);

    GHUI_TEST_ENGINE_ITEM_INFO(id, label, g.LastItemData.StatusFlags | (temp_input_allowed ? GHUIItemStatusFlags_Inputable : 0));
    return value_changed;
}

// Add multiple sliders on 1 line for compact edition of multiple components
bool GHUI::SliderScalarN(const char* label, GHUIDataType data_type, void* v, int components, const void* v_min, const void* v_max, const char* format, GHUISliderFlags flags)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return false;

    GHUIContext& g = *GGHUI;
    bool value_changed = false;
    BeginGroup();
    PushID(label);
    PushMultiItemsWidths(components, CalcItemWidth());
    size_t type_size = GDataTypeInfo[data_type].Size;
    for (int i = 0; i < components; i++)
    {
        PushID(i);
        if (i > 0)
            SameLine(0, g.Style.ItemInnerSpacing.x);
        value_changed |= SliderScalar("", data_type, v, v_min, v_max, format, flags);
        PopID();
        PopItemWidth();
        v = (void*)((char*)v + type_size);
    }
    PopID();

    const char* label_end = FindRenderedTextEnd(label);
    if (label != label_end)
    {
        SameLine(0, g.Style.ItemInnerSpacing.x);
        TextEx(label, label_end);
    }

    EndGroup();
    return value_changed;
}

bool GHUI::SliderFloat(const char* label, float* v, float v_min, float v_max, const char* format, GHUISliderFlags flags)
{
    return SliderScalar(label, GHUIDataType_Float, v, &v_min, &v_max, format, flags);
}

bool GHUI::SliderFloat2(const char* label, float v[2], float v_min, float v_max, const char* format, GHUISliderFlags flags)
{
    return SliderScalarN(label, GHUIDataType_Float, v, 2, &v_min, &v_max, format, flags);
}

bool GHUI::SliderFloat3(const char* label, float v[3], float v_min, float v_max, const char* format, GHUISliderFlags flags)
{
    return SliderScalarN(label, GHUIDataType_Float, v, 3, &v_min, &v_max, format, flags);
}

bool GHUI::SliderFloat4(const char* label, float v[4], float v_min, float v_max, const char* format, GHUISliderFlags flags)
{
    return SliderScalarN(label, GHUIDataType_Float, v, 4, &v_min, &v_max, format, flags);
}

bool GHUI::SliderDouble(const char* label, double* v, double v_min, double v_max, const char* format, GHUISliderFlags flags)
{
    return SliderScalar(label, GHUIDataType_Double, v, &v_min, &v_max, format, flags);
}

bool GHUI::SliderDouble2(const char* label, double v[2], double v_min, double v_max, const char* format, GHUISliderFlags flags)
{
    return SliderScalarN(label, GHUIDataType_Double, v, 2, &v_min, &v_max, format, flags);
}

bool GHUI::SliderDouble3(const char* label, double v[3], double v_min, double v_max, const char* format, GHUISliderFlags flags)
{
    return SliderScalarN(label, GHUIDataType_Double, v, 3, &v_min, &v_max, format, flags);
}

bool GHUI::SliderDouble4(const char* label, double v[4], double v_min, double v_max, const char* format, GHUISliderFlags flags)
{
    return SliderScalarN(label, GHUIDataType_Double, v, 4, &v_min, &v_max, format, flags);
}

bool GHUI::SliderAngle(const char* label, float* v_rad, float v_degrees_min, float v_degrees_max, const char* format, GHUISliderFlags flags)
{
    if (format == NULL)
        format = "%.0f deg";
    float v_deg = (*v_rad) * 360.0f / (2 * GH_PI);
    bool value_changed = SliderFloat(label, &v_deg, v_degrees_min, v_degrees_max, format, flags);
    *v_rad = v_deg * (2 * GH_PI) / 360.0f;
    return value_changed;
}

bool GHUI::SliderInt(const char* label, int* v, int v_min, int v_max, const char* format, GHUISliderFlags flags)
{
    return SliderScalar(label, GHUIDataType_S32, v, &v_min, &v_max, format, flags);
}

bool GHUI::SliderInt2(const char* label, int v[2], int v_min, int v_max, const char* format, GHUISliderFlags flags)
{
    return SliderScalarN(label, GHUIDataType_S32, v, 2, &v_min, &v_max, format, flags);
}

bool GHUI::SliderInt3(const char* label, int v[3], int v_min, int v_max, const char* format, GHUISliderFlags flags)
{
    return SliderScalarN(label, GHUIDataType_S32, v, 3, &v_min, &v_max, format, flags);
}

bool GHUI::SliderInt4(const char* label, int v[4], int v_min, int v_max, const char* format, GHUISliderFlags flags)
{
    return SliderScalarN(label, GHUIDataType_S32, v, 4, &v_min, &v_max, format, flags);
}

bool GHUI::VSliderScalar(const char* label, const GHVec2& size, GHUIDataType data_type, void* p_data, const void* p_min, const void* p_max, const char* format, GHUISliderFlags flags)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return false;

    GHUIContext& g = *GGHUI;
    const GHUIStyle& style = g.Style;
    const GHUIID id = form->GetID(label);

    const GHVec2 label_size = CalcTextSize(label, NULL, true);
    const GHRect frame_bb(form->DC.CursorPos, form->DC.CursorPos + size);
    const GHRect bb(frame_bb.Min, frame_bb.Max + GHVec2(label_size.x > 0.0f ? style.ItemInnerSpacing.x + label_size.x : 0.0f, 0.0f));

    ItemSize(bb, style.FramePadding.y);
    if (!ItemAdd(frame_bb, id))
        return false;

    // Default format string when passing NULL
    if (format == NULL)
        format = DataTypeGetInfo(data_type)->PrintFmt;

    const bool hovered = ItemHoverable(frame_bb, id, g.LastItemData.InFlags);
    const bool clicked = hovered && IsMouseClicked(0, id);
    if (clicked || g.NavActivateId == id)
    {
        if (clicked)
            SetKeyOwner(GHUIKey_MouseLeft, id);
        SetActiveID(id, form);
        SetFocusID(id, form);
        FocusForm(form);
        g.ActiveIdUsingNavDirMask |= (1 << GHUIDir_Up) | (1 << GHUIDir_Down);
    }

    // Draw frame
    const GHU32 frame_col = GetColorU32(g.ActiveId == id ? GHUICol_FrameBgActive : hovered ? GHUICol_FrameBgHovered : GHUICol_FrameBg);
    RenderNavHighlight(frame_bb, id);
    RenderFrame(frame_bb.Min, frame_bb.Max, frame_col, true, g.Style.FrameRounding);

    // Slider behavior
    GHRect grab_bb;
    const bool value_changed = SliderBehavior(frame_bb, id, data_type, p_data, p_min, p_max, format, flags | GHUISliderFlags_Vertical, &grab_bb);
    if (value_changed)
        MarkItemEdited(id);

    // Render grab
    if (grab_bb.Max.y > grab_bb.Min.y)
        form->DrawList->AddRectFilled(grab_bb.Min, grab_bb.Max, GetColorU32(g.ActiveId == id ? GHUICol_SliderGrabActive : GHUICol_SliderGrab), style.GrabRounding);

    // Display value using user-provided display format so user can add prefix/suffix/decorations to the value.
    // For the vertical slider we allow centered text to overlap the frame padding
    char value_buf[64];
    const char* value_buf_end = value_buf + DataTypeFormatString(value_buf, GH_ARRAYSIZE(value_buf), data_type, p_data, format);
    RenderTextClipped(GHVec2(frame_bb.Min.x, frame_bb.Min.y + style.FramePadding.y), frame_bb.Max, value_buf, value_buf_end, NULL, GHVec2(0.5f, 0.0f));
    if (label_size.x > 0.0f)
        RenderText(GHVec2(frame_bb.Max.x + style.ItemInnerSpacing.x, frame_bb.Min.y + style.FramePadding.y), label);

    return value_changed;
}

bool GHUI::VSliderFloat(const char* label, const GHVec2& size, float* v, float v_min, float v_max, const char* format, GHUISliderFlags flags)
{
    return VSliderScalar(label, size, GHUIDataType_Float, v, &v_min, &v_max, format, flags);
}

bool GHUI::VSliderInt(const char* label, const GHVec2& size, int* v, int v_min, int v_max, const char* format, GHUISliderFlags flags)
{
    return VSliderScalar(label, size, GHUIDataType_S32, v, &v_min, &v_max, format, flags);
}

//-------------------------------------------------------------------------
// [SECTION] Widgets: InputScalar, InputFloat, InputInt, etc.
//-------------------------------------------------------------------------
// - GHParseFormatFindStart() [Internal]
// - GHParseFormatFindEnd() [Internal]
// - GHParseFormatTrimDecorations() [Internal]
// - GHParseFormatSanitizeForPrinting() [Internal]
// - GHParseFormatSanitizeForScanning() [Internal]
// - GHParseFormatPrecision() [Internal]
// - TempInputTextScalar() [Internal]
// - InputScalar()
// - InputScalarN()
// - InputFloat()
// - InputFloat2()
// - InputFloat3()
// - InputFloat4()
// - InputInt()
// - InputInt2()
// - InputInt3()
// - InputInt4()
// - InputDouble()
//-------------------------------------------------------------------------

// We don't use strchr() because our strings are usually very short and often start with '%'
const char* GHParseFormatFindStart(const char* fmt)
{
    while (char c = fmt[0])
    {
        if (c == '%' && fmt[1] != '%')
            return fmt;
        else if (c == '%')
            fmt++;
        fmt++;
    }
    return fmt;
}

const char* GHParseFormatFindEnd(const char* fmt)
{
    // Printf/scanf types modifiers: I/L/h/j/l/t/w/z. Other uppercase letters qualify as types aka end of the format.
    if (fmt[0] != '%')
        return fmt;
    const unsigned int ignored_uppercase_mask = (1 << ('I'-'A')) | (1 << ('L'-'A'));
    const unsigned int ignored_lowercase_mask = (1 << ('h'-'a')) | (1 << ('j'-'a')) | (1 << ('l'-'a')) | (1 << ('t'-'a')) | (1 << ('w'-'a')) | (1 << ('z'-'a'));
    for (char c; (c = *fmt) != 0; fmt++)
    {
        if (c >= 'A' && c <= 'Z' && ((1 << (c - 'A')) & ignored_uppercase_mask) == 0)
            return fmt + 1;
        if (c >= 'a' && c <= 'z' && ((1 << (c - 'a')) & ignored_lowercase_mask) == 0)
            return fmt + 1;
    }
    return fmt;
}

// Extract the format out of a format string with leading or trailing decorations
//  fmt = "blah blah"  -> return ""
//  fmt = "%.3f"       -> return fmt
//  fmt = "hello %.3f" -> return fmt + 6
//  fmt = "%.3f hello" -> return buf written with "%.3f"
const char* GHParseFormatTrimDecorations(const char* fmt, char* buf, size_t buf_size)
{
    const char* fmt_start = GHParseFormatFindStart(fmt);
    if (fmt_start[0] != '%')
        return "";
    const char* fmt_end = GHParseFormatFindEnd(fmt_start);
    if (fmt_end[0] == 0) // If we only have leading decoration, we don't need to copy the data.
        return fmt_start;
    GHStrncpy(buf, fmt_start, GHMin((size_t)(fmt_end - fmt_start) + 1, buf_size));
    return buf;
}

// Sanitize format
// - Zero terminate so extra characters after format (e.g. "%f123") don't confuse atof/atoi
// - stb_sprintf.h supports several new modifiers which format numbers in a way that also makes them incompatible atof/atoi.
void GHParseFormatSanitizeForPrinting(const char* fmt_in, char* fmt_out, size_t fmt_out_size)
{
    const char* fmt_end = GHParseFormatFindEnd(fmt_in);
    GH_UNUSED(fmt_out_size);
    GH_ASSERT((size_t)(fmt_end - fmt_in + 1) < fmt_out_size); // Format is too long, let us know if this happens to you!
    while (fmt_in < fmt_end)
    {
        char c = *fmt_in++;
        if (c != '\'' && c != '$' && c != '_') // Custom flags provided by stb_sprintf.h. POSIX 2008 also supports '.
            *(fmt_out++) = c;
    }
    *fmt_out = 0; // Zero-terminate
}

// - For scanning we need to remove all width and precision fields and flags "%+3.7f" -> "%f". BUT don't strip types like "%I64d" which includes digits. ! "%07I64d" -> "%I64d"
const char* GHParseFormatSanitizeForScanning(const char* fmt_in, char* fmt_out, size_t fmt_out_size)
{
    const char* fmt_end = GHParseFormatFindEnd(fmt_in);
    const char* fmt_out_begin = fmt_out;
    GH_UNUSED(fmt_out_size);
    GH_ASSERT((size_t)(fmt_end - fmt_in + 1) < fmt_out_size); // Format is too long, let us know if this happens to you!
    bool has_type = false;
    while (fmt_in < fmt_end)
    {
        char c = *fmt_in++;
        if (!has_type && ((c >= '0' && c <= '9') || c == '.' || c == '+' || c == '#'))
            continue;
        has_type |= ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')); // Stop skipping digits
        if (c != '\'' && c != '$' && c != '_') // Custom flags provided by stb_sprintf.h. POSIX 2008 also supports '.
            *(fmt_out++) = c;
    }
    *fmt_out = 0; // Zero-terminate
    return fmt_out_begin;
}

template<typename TYPE>
static const char* GHAtoi(const char* src, TYPE* output)
{
    int negative = 0;
    if (*src == '-') { negative = 1; src++; }
    if (*src == '+') { src++; }
    TYPE v = 0;
    while (*src >= '0' && *src <= '9')
        v = (v * 10) + (*src++ - '0');
    *output = negative ? -v : v;
    return src;
}

// Parse display precision back from the display format string
// FIXME: This is still used by some navigation code path to infer a minimum tweak step, but we should aim to rework widgets so it isn't needed.
int GHParseFormatPrecision(const char* fmt, int default_precision)
{
    fmt = GHParseFormatFindStart(fmt);
    if (fmt[0] != '%')
        return default_precision;
    fmt++;
    while (*fmt >= '0' && *fmt <= '9')
        fmt++;
    int precision = INT_MAX;
    if (*fmt == '.')
    {
        fmt = GHAtoi<int>(fmt + 1, &precision);
        if (precision < 0 || precision > 99)
            precision = default_precision;
    }
    if (*fmt == 'e' || *fmt == 'E') // Maximum precision with scientific notation
        precision = -1;
    if ((*fmt == 'g' || *fmt == 'G') && precision == INT_MAX)
        precision = -1;
    return (precision == INT_MAX) ? default_precision : precision;
}

// Create text input in place of another active widget (e.g. used when doing a CTRL+Click on drag/slider widgets)
// FIXME: Facilitate using this in variety of other situations.
bool GHUI::TempInputText(const GHRect& bb, GHUIID id, const char* label, char* buf, int buf_size, GHUIInputTextFlags flags)
{
    // On the first frame, g.TempInputTextId == 0, then on subsequent frames it becomes == id.
    // We clear ActiveID on the first frame to allow the InputText() taking it back.
    GHUIContext& g = *GGHUI;
    const bool init = (g.TempInputId != id);
    if (init)
        ClearActiveID();

    g.CurrentForm->DC.CursorPos = bb.Min;
    bool value_changed = InputTextEx(label, NULL, buf, buf_size, bb.GetSize(), flags | GHUIInputTextFlags_MergedItem);
    if (init)
    {
        // First frame we started displaying the InputText widget, we expect it to take the active id.
        GH_ASSERT(g.ActiveId == id);
        g.TempInputId = g.ActiveId;
    }
    return value_changed;
}

static inline GHUIInputTextFlags InputScalar_DefaultCharsFilter(GHUIDataType data_type, const char* format)
{
    if (data_type == GHUIDataType_Float || data_type == GHUIDataType_Double)
        return GHUIInputTextFlags_CharsScientific;
    const char format_last_char = format[0] ? format[strlen(format) - 1] : 0;
    return (format_last_char == 'x' || format_last_char == 'X') ? GHUIInputTextFlags_CharsHexadecimal : GHUIInputTextFlags_CharsDecimal;
}

// Note that Drag/Slider functions are only forwarding the min/max values clamping values if the GHUISliderFlags_AlwaysClamp flag is set!
// This is intended: this way we allow CTRL+Click manual input to set a value out of bounds, for maximum flexibility.
// However this may not be ideal for all uses, as some user code may break on out of bound values.
bool GHUI::TempInputScalar(const GHRect& bb, GHUIID id, const char* label, GHUIDataType data_type, void* p_data, const char* format, const void* p_clamp_min, const void* p_clamp_max)
{
    // FIXME: May need to clarify display behavior if format doesn't contain %.
    // "%d" -> "%d" / "There are %d items" -> "%d" / "items" -> "%d" (fallback). Also see #6405
    const GHUIDataTypeInfo* type_info = DataTypeGetInfo(data_type);
    char fmt_buf[32];
    char data_buf[32];
    format = GHParseFormatTrimDecorations(format, fmt_buf, GH_ARRAYSIZE(fmt_buf));
    if (format[0] == 0)
        format = type_info->PrintFmt;
    DataTypeFormatString(data_buf, GH_ARRAYSIZE(data_buf), data_type, p_data, format);
    GHStrTrimBlanks(data_buf);

    GHUIInputTextFlags flags = GHUIInputTextFlags_AutoSelectAll | GHUIInputTextFlags_NoMarkEdited;
    flags |= InputScalar_DefaultCharsFilter(data_type, format);

    bool value_changed = false;
    if (TempInputText(bb, id, label, data_buf, GH_ARRAYSIZE(data_buf), flags))
    {
        // Backup old value
        size_t data_type_size = type_info->Size;
        GHUIDataTypeTempStorage data_backup;
        memcpy(&data_backup, p_data, data_type_size);

        // Apply new value (or operations) then clamp
        DataTypeApplyFromText(data_buf, data_type, p_data, format);
        if (p_clamp_min || p_clamp_max)
        {
            if (p_clamp_min && p_clamp_max && DataTypeCompare(data_type, p_clamp_min, p_clamp_max) > 0)
                GHSwap(p_clamp_min, p_clamp_max);
            DataTypeClamp(data_type, p_data, p_clamp_min, p_clamp_max);
        }

        // Only mark as edited if new value is different
        value_changed = memcmp(&data_backup, p_data, data_type_size) != 0;
        if (value_changed)
            MarkItemEdited(id);
    }
    return value_changed;
}

// Note: p_data, p_step, p_step_fast are _pointers_ to a memory address holding the data. For an Input widget, p_step and p_step_fast are optional.
// Read code of e.g. InputFloat(), InputInt() etc. or examples in 'Demo->Widgets->Data Types' to understand how to use this function directly.
bool GHUI::InputScalar(const char* label, GHUIDataType data_type, void* p_data, const void* p_step, const void* p_step_fast, const char* format, GHUIInputTextFlags flags)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return false;

    GHUIContext& g = *GGHUI;
    GHUIStyle& style = g.Style;

    if (format == NULL)
        format = DataTypeGetInfo(data_type)->PrintFmt;

    char buf[64];
    DataTypeFormatString(buf, GH_ARRAYSIZE(buf), data_type, p_data, format);

    // Testing ActiveId as a minor optimization as filtering is not needed until active
    if (g.ActiveId == 0 && (flags & (GHUIInputTextFlags_CharsDecimal | GHUIInputTextFlags_CharsHexadecimal | GHUIInputTextFlags_CharsScientific)) == 0)
        flags |= InputScalar_DefaultCharsFilter(data_type, format);
    flags |= GHUIInputTextFlags_AutoSelectAll | GHUIInputTextFlags_NoMarkEdited; // We call MarkItemEdited() ourselves by comparing the actual data rather than the string.

    bool value_changed = false;
    if (p_step == NULL)
    {
        if (InputText(label, buf, GH_ARRAYSIZE(buf), flags))
            value_changed = DataTypeApplyFromText(buf, data_type, p_data, format);
    }
    else
    {
        const float button_size = GetFrameHeight();

        BeginGroup(); // The only purpose of the group here is to allow the caller to query item data e.g. IsItemActive()
        PushID(label);
        SetNextItemWidth(GHMax(1.0f, CalcItemWidth() - (button_size + style.ItemInnerSpacing.x) * 2));
        if (InputText("", buf, GH_ARRAYSIZE(buf), flags)) // PushId(label) + "" gives us the expected ID from outside point of view
            value_changed = DataTypeApplyFromText(buf, data_type, p_data, format);
        GHUI_TEST_ENGINE_ITEM_INFO(g.LastItemData.ID, label, g.LastItemData.StatusFlags | GHUIItemStatusFlags_Inputable);

        // Step buttons
        const GHVec2 backup_frame_padding = style.FramePadding;
        style.FramePadding.x = style.FramePadding.y;
        GHUIButtonFlags button_flags = GHUIButtonFlags_Repeat | GHUIButtonFlags_DontClosePopups;
        if (flags & GHUIInputTextFlags_ReadOnly)
            BeginDisabled();
        SameLine(0, style.ItemInnerSpacing.x);
        if (ButtonEx("-", GHVec2(button_size, button_size), button_flags))
        {
            DataTypeApplyOp(data_type, '-', p_data, p_data, g.IO.KeyCtrl && p_step_fast ? p_step_fast : p_step);
            value_changed = true;
        }
        SameLine(0, style.ItemInnerSpacing.x);
        if (ButtonEx("+", GHVec2(button_size, button_size), button_flags))
        {
            DataTypeApplyOp(data_type, '+', p_data, p_data, g.IO.KeyCtrl && p_step_fast ? p_step_fast : p_step);
            value_changed = true;
        }
        if (flags & GHUIInputTextFlags_ReadOnly)
            EndDisabled();

        const char* label_end = FindRenderedTextEnd(label);
        if (label != label_end)
        {
            SameLine(0, style.ItemInnerSpacing.x);
            TextEx(label, label_end);
        }
        style.FramePadding = backup_frame_padding;

        PopID();
        EndGroup();
    }
    if (value_changed)
        MarkItemEdited(g.LastItemData.ID);

    return value_changed;
}

bool GHUI::InputScalarN(const char* label, GHUIDataType data_type, void* p_data, int components, const void* p_step, const void* p_step_fast, const char* format, GHUIInputTextFlags flags)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return false;

    GHUIContext& g = *GGHUI;
    bool value_changed = false;
    BeginGroup();
    PushID(label);
    PushMultiItemsWidths(components, CalcItemWidth());
    size_t type_size = GDataTypeInfo[data_type].Size;
    for (int i = 0; i < components; i++)
    {
        PushID(i);
        if (i > 0)
            SameLine(0, g.Style.ItemInnerSpacing.x);
        value_changed |= InputScalar("", data_type, p_data, p_step, p_step_fast, format, flags);
        PopID();
        PopItemWidth();
        p_data = (void*)((char*)p_data + type_size);
    }
    PopID();

    const char* label_end = FindRenderedTextEnd(label);
    if (label != label_end)
    {
        SameLine(0.0f, g.Style.ItemInnerSpacing.x);
        TextEx(label, label_end);
    }

    EndGroup();
    return value_changed;
}

bool GHUI::InputFloat(const char* label, float* v, float step, float step_fast, const char* format, GHUIInputTextFlags flags)
{
    flags |= GHUIInputTextFlags_CharsScientific;
    return InputScalar(label, GHUIDataType_Float, (void*)v, (void*)(step > 0.0f ? &step : NULL), (void*)(step_fast > 0.0f ? &step_fast : NULL), format, flags);
}

bool GHUI::InputFloat2(const char* label, float v[2], const char* format, GHUIInputTextFlags flags)
{
    return InputScalarN(label, GHUIDataType_Float, v, 2, NULL, NULL, format, flags);
}

bool GHUI::InputFloat3(const char* label, float v[3], const char* format, GHUIInputTextFlags flags)
{
    return InputScalarN(label, GHUIDataType_Float, v, 3, NULL, NULL, format, flags);
}

bool GHUI::InputFloat4(const char* label, float v[4], const char* format, GHUIInputTextFlags flags)
{
    return InputScalarN(label, GHUIDataType_Float, v, 4, NULL, NULL, format, flags);
}

bool GHUI::InputInt(const char* label, int* v, int step, int step_fast, GHUIInputTextFlags flags)
{
    // Hexadecimal input provided as a convenience but the flag name is awkward. Typically you'd use InputText() to parse your own data, if you want to handle prefixes.
    const char* format = (flags & GHUIInputTextFlags_CharsHexadecimal) ? "%08X" : "%d";
    return InputScalar(label, GHUIDataType_S32, (void*)v, (void*)(step > 0 ? &step : NULL), (void*)(step_fast > 0 ? &step_fast : NULL), format, flags);
}

bool GHUI::InputInt2(const char* label, int v[2], GHUIInputTextFlags flags)
{
    return InputScalarN(label, GHUIDataType_S32, v, 2, NULL, NULL, "%d", flags);
}

bool GHUI::InputInt3(const char* label, int v[3], GHUIInputTextFlags flags)
{
    return InputScalarN(label, GHUIDataType_S32, v, 3, NULL, NULL, "%d", flags);
}

bool GHUI::InputInt4(const char* label, int v[4], GHUIInputTextFlags flags)
{
    return InputScalarN(label, GHUIDataType_S32, v, 4, NULL, NULL, "%d", flags);
}

bool GHUI::InputDouble(const char* label, double* v, double step, double step_fast, const char* format, GHUIInputTextFlags flags)
{
    flags |= GHUIInputTextFlags_CharsScientific;
    return InputScalar(label, GHUIDataType_Double, (void*)v, (void*)(step > 0.0 ? &step : NULL), (void*)(step_fast > 0.0 ? &step_fast : NULL), format, flags);
}

//-------------------------------------------------------------------------
// [SECTION] Widgets: InputText, InputTextMultiline, InputTextWithHint
//-------------------------------------------------------------------------
// - InputText()
// - InputTextWithHint()
// - InputTextMultiline()
// - InputTextGetCharInfo() [Internal]
// - InputTextReindexLines() [Internal]
// - InputTextReindexLinesRange() [Internal]
// - InputTextEx() [Internal]
// - DebugNodeInputTextState() [Internal]
//-------------------------------------------------------------------------

bool GHUI::InputText(const char* label, char* buf, size_t buf_size, GHUIInputTextFlags flags, GHUIInputTextCallback callback, void* user_data)
{
    GH_ASSERT(!(flags & GHUIInputTextFlags_Multiline)); // call InputTextMultiline()
    return InputTextEx(label, NULL, buf, (int)buf_size, GHVec2(0, 0), flags, callback, user_data);
}

bool GHUI::InputTextMultiline(const char* label, char* buf, size_t buf_size, const GHVec2& size, GHUIInputTextFlags flags, GHUIInputTextCallback callback, void* user_data)
{
    return InputTextEx(label, NULL, buf, (int)buf_size, size, flags | GHUIInputTextFlags_Multiline, callback, user_data);
}

bool GHUI::InputTextWithHint(const char* label, const char* hint, char* buf, size_t buf_size, GHUIInputTextFlags flags, GHUIInputTextCallback callback, void* user_data)
{
    GH_ASSERT(!(flags & GHUIInputTextFlags_Multiline)); // call InputTextMultiline() or  InputTextEx() manually if you need multi-line + hint.
    return InputTextEx(label, hint, buf, (int)buf_size, GHVec2(0, 0), flags, callback, user_data);
}

static int InputTextCalcTextLenAndLineCount(const char* text_begin, const char** out_text_end)
{
    int line_count = 0;
    const char* s = text_begin;
    while (char c = *s++) // We are only matching for \n so we can ignore UTF-8 decoding
        if (c == '\n')
            line_count++;
    s--;
    if (s[0] != '\n' && s[0] != '\r')
        line_count++;
    *out_text_end = s;
    return line_count;
}

static GHVec2 InputTextCalcTextSizeW(GHUIContext* ctx, const GHWchar* text_begin, const GHWchar* text_end, const GHWchar** remaining, GHVec2* out_offset, bool stop_on_new_line)
{
    GHUIContext& g = *ctx;
    GHFont* font = g.Font;
    const float line_height = g.FontSize;
    const float scale = line_height / font->FontSize;

    GHVec2 text_size = GHVec2(0, 0);
    float line_width = 0.0f;

    const GHWchar* s = text_begin;
    while (s < text_end)
    {
        unsigned int c = (unsigned int)(*s++);
        if (c == '\n')
        {
            text_size.x = GHMax(text_size.x, line_width);
            text_size.y += line_height;
            line_width = 0.0f;
            if (stop_on_new_line)
                break;
            continue;
        }
        if (c == '\r')
            continue;

        const float char_width = font->GetCharAdvance((GHWchar)c) * scale;
        line_width += char_width;
    }

    if (text_size.x < line_width)
        text_size.x = line_width;

    if (out_offset)
        *out_offset = GHVec2(line_width, text_size.y + line_height);  // offset allow for the possibility of sitting after a trailing \n

    if (line_width > 0 || text_size.y == 0.0f)                        // whereas size.y will ignore the trailing \n
        text_size.y += line_height;

    if (remaining)
        *remaining = s;

    return text_size;
}

// Wrapper for stb_textedit.h to edit text (our wrapper is for: statically sized buffer, single-line, wchar characters. InputText converts between UTF-8 and wchar)
namespace GHStb
{

static int     STB_TEXTEDIT_STRINGLEN(const GHUIInputTextState* obj)                             { return obj->CurLenW; }
static GHWchar STB_TEXTEDIT_GETCHAR(const GHUIInputTextState* obj, int idx)                      { GH_ASSERT(idx <= obj->CurLenW); return obj->TextW[idx]; }
static float   STB_TEXTEDIT_GETWIDTH(GHUIInputTextState* obj, int line_start_idx, int char_idx)  { GHWchar c = obj->TextW[line_start_idx + char_idx]; if (c == '\n') return GHSTB_TEXTEDIT_GETWIDTH_NEWLINE; GHUIContext& g = *obj->Ctx; return g.Font->GetCharAdvance(c) * (g.FontSize / g.Font->FontSize); }
static int     STB_TEXTEDIT_KEYTOTEXT(int key)                                                    { return key >= 0x200000 ? 0 : key; }
static GHWchar STB_TEXTEDIT_NEWLINE = '\n';
static void    STB_TEXTEDIT_LAYOUTROW(StbTexteditRow* r, GHUIInputTextState* obj, int line_start_idx)
{
    const GHWchar* text = obj->TextW.Data;
    const GHWchar* text_remaining = NULL;
    const GHVec2 size = InputTextCalcTextSizeW(obj->Ctx, text + line_start_idx, text + obj->CurLenW, &text_remaining, NULL, true);
    r->x0 = 0.0f;
    r->x1 = size.x;
    r->baseline_y_delta = size.y;
    r->ymin = 0.0f;
    r->ymax = size.y;
    r->num_chars = (int)(text_remaining - (text + line_start_idx));
}

static bool is_separator(unsigned int c)
{
    return c==',' || c==';' || c=='(' || c==')' || c=='{' || c=='}' || c=='[' || c==']' || c=='|' || c=='\n' || c=='\r' || c=='.' || c=='!';
}

static int is_word_boundary_from_right(GHUIInputTextState* obj, int idx)
{
    // When GHUIInputTextFlags_Password is set, we don't want actions such as CTRL+Arrow to leak the fact that underlying data are blanks or separators.
    if ((obj->Flags & GHUIInputTextFlags_Password) || idx <= 0)
        return 0;

    bool prev_white = GHCharIsBlankW(obj->TextW[idx - 1]);
    bool prev_separ = is_separator(obj->TextW[idx - 1]);
    bool curr_white = GHCharIsBlankW(obj->TextW[idx]);
    bool curr_separ = is_separator(obj->TextW[idx]);
    return ((prev_white || prev_separ) && !(curr_separ || curr_white)) || (curr_separ && !prev_separ);
}
static int is_word_boundary_from_left(GHUIInputTextState* obj, int idx)
{
    if ((obj->Flags & GHUIInputTextFlags_Password) || idx <= 0)
        return 0;

    bool prev_white = GHCharIsBlankW(obj->TextW[idx]);
    bool prev_separ = is_separator(obj->TextW[idx]);
    bool curr_white = GHCharIsBlankW(obj->TextW[idx - 1]);
    bool curr_separ = is_separator(obj->TextW[idx - 1]);
    return ((prev_white) && !(curr_separ || curr_white)) || (curr_separ && !prev_separ);
}
static int  STB_TEXTEDIT_MOVEWORDLEFT_IMPL(GHUIInputTextState* obj, int idx)   { idx--; while (idx >= 0 && !is_word_boundary_from_right(obj, idx)) idx--; return idx < 0 ? 0 : idx; }
static int  STB_TEXTEDIT_MOVEWORDRIGHT_MAC(GHUIInputTextState* obj, int idx)   { idx++; int len = obj->CurLenW; while (idx < len && !is_word_boundary_from_left(obj, idx)) idx++; return idx > len ? len : idx; }
static int  STB_TEXTEDIT_MOVEWORDRIGHT_WIN(GHUIInputTextState* obj, int idx)   { idx++; int len = obj->CurLenW; while (idx < len && !is_word_boundary_from_right(obj, idx)) idx++; return idx > len ? len : idx; }
static int  STB_TEXTEDIT_MOVEWORDRIGHT_IMPL(GHUIInputTextState* obj, int idx)  { GHUIContext& g = *obj->Ctx; if (g.IO.ConfigMacOSXBehaviors) return STB_TEXTEDIT_MOVEWORDRIGHT_MAC(obj, idx); else return STB_TEXTEDIT_MOVEWORDRIGHT_WIN(obj, idx); }
#define STB_TEXTEDIT_MOVEWORDLEFT   STB_TEXTEDIT_MOVEWORDLEFT_IMPL  // They need to be #define for stb_textedit.h
#define STB_TEXTEDIT_MOVEWORDRIGHT  STB_TEXTEDIT_MOVEWORDRIGHT_IMPL

static void STB_TEXTEDIT_DELETECHARS(GHUIInputTextState* obj, int pos, int n)
{
    GHWchar* dst = obj->TextW.Data + pos;

    // We maintain our buffer length in both UTF-8 and wchar formats
    obj->Edited = true;
    obj->CurLenA -= GHTextCountUtf8BytesFromStr(dst, dst + n);
    obj->CurLenW -= n;

    // Offset remaining text (FIXME-OPT: Use memmove)
    const GHWchar* src = obj->TextW.Data + pos + n;
    while (GHWchar c = *src++)
        *dst++ = c;
    *dst = '\0';
}

static bool STB_TEXTEDIT_INSERTCHARS(GHUIInputTextState* obj, int pos, const GHWchar* new_text, int new_text_len)
{
    const bool is_resizable = (obj->Flags & GHUIInputTextFlags_CallbackResize) != 0;
    const int text_len = obj->CurLenW;
    GH_ASSERT(pos <= text_len);

    const int new_text_len_utf8 = GHTextCountUtf8BytesFromStr(new_text, new_text + new_text_len);
    if (!is_resizable && (new_text_len_utf8 + obj->CurLenA + 1 > obj->BufCapacityA))
        return false;

    // Grow internal buffer if needed
    if (new_text_len + text_len + 1 > obj->TextW.Size)
    {
        if (!is_resizable)
            return false;
        GH_ASSERT(text_len < obj->TextW.Size);
        obj->TextW.resize(text_len + GHClamp(new_text_len * 4, 32, GHMax(256, new_text_len)) + 1);
    }

    GHWchar* text = obj->TextW.Data;
    if (pos != text_len)
        memmove(text + pos + new_text_len, text + pos, (size_t)(text_len - pos) * sizeof(GHWchar));
    memcpy(text + pos, new_text, (size_t)new_text_len * sizeof(GHWchar));

    obj->Edited = true;
    obj->CurLenW += new_text_len;
    obj->CurLenA += new_text_len_utf8;
    obj->TextW[obj->CurLenW] = '\0';

    return true;
}

// We don't use an enum so we can build even with conflicting symbols (if another user of stb_textedit.h leak their STB_TEXTEDIT_K_* symbols)
#define STB_TEXTEDIT_K_LEFT         0x200000 // keyboard input to move cursor left
#define STB_TEXTEDIT_K_RIGHT        0x200001 // keyboard input to move cursor right
#define STB_TEXTEDIT_K_UP           0x200002 // keyboard input to move cursor up
#define STB_TEXTEDIT_K_DOWN         0x200003 // keyboard input to move cursor down
#define STB_TEXTEDIT_K_LINESTART    0x200004 // keyboard input to move cursor to start of line
#define STB_TEXTEDIT_K_LINEEND      0x200005 // keyboard input to move cursor to end of line
#define STB_TEXTEDIT_K_TEXTSTART    0x200006 // keyboard input to move cursor to start of text
#define STB_TEXTEDIT_K_TEXTEND      0x200007 // keyboard input to move cursor to end of text
#define STB_TEXTEDIT_K_DELETE       0x200008 // keyboard input to delete selection or character under cursor
#define STB_TEXTEDIT_K_BACKSPACE    0x200009 // keyboard input to delete selection or character left of cursor
#define STB_TEXTEDIT_K_UNDO         0x20000A // keyboard input to perform undo
#define STB_TEXTEDIT_K_REDO         0x20000B // keyboard input to perform redo
#define STB_TEXTEDIT_K_WORDLEFT     0x20000C // keyboard input to move cursor left one word
#define STB_TEXTEDIT_K_WORDRIGHT    0x20000D // keyboard input to move cursor right one word
#define STB_TEXTEDIT_K_PGUP         0x20000E // keyboard input to move cursor up a page
#define STB_TEXTEDIT_K_PGDOWN       0x20000F // keyboard input to move cursor down a page
#define STB_TEXTEDIT_K_SHIFT        0x400000

#define GHSTB_TEXTEDIT_IMPLEMENTATION
#define GHSTB_TEXTEDIT_memmove memmove
#include "ghstb_textedit.h"

// stb_textedit internally allows for a single undo record to do addition and deletion, but somehow, calling
// the stb_textedit_paste() function creates two separate records, so we perform it manually. (FIXME: Report to nothings/stb?)
static void stb_textedit_replace(GHUIInputTextState* str, STB_TexteditState* state, const GHSTB_TEXTEDIT_CHARTYPE* text, int text_len)
{
    stb_text_makeundo_replace(str, state, 0, str->CurLenW, text_len);
    GHStb::STB_TEXTEDIT_DELETECHARS(str, 0, str->CurLenW);
    state->cursor = state->select_start = state->select_end = 0;
    if (text_len <= 0)
        return;
    if (GHStb::STB_TEXTEDIT_INSERTCHARS(str, 0, text, text_len))
    {
        state->cursor = state->select_start = state->select_end = text_len;
        state->has_preferred_x = 0;
        return;
    }
    GH_ASSERT(0); // Failed to insert character, normally shouldn't happen because of how we currently use stb_textedit_replace()
}

} // namespace GHStb

void GHUIInputTextState::OnKeyPressed(int key)
{
    stb_textedit_key(this, &Stb, key);
    CursorFollow = true;
    CursorAnimReset();
}

GHUIInputTextCallbackData::GHUIInputTextCallbackData()
{
    memset(this, 0, sizeof(*this));
}

// Public API to manipulate UTF-8 text
// We expose UTF-8 to the user (unlike the STB_TEXTEDIT_* functions which are manipulating wchar)
// FIXME: The existence of this rarely exercised code path is a bit of a nuisance.
void GHUIInputTextCallbackData::DeleteChars(int pos, int bytes_count)
{
    GH_ASSERT(pos + bytes_count <= BufTextLen);
    char* dst = Buf + pos;
    const char* src = Buf + pos + bytes_count;
    while (char c = *src++)
        *dst++ = c;
    *dst = '\0';

    if (CursorPos >= pos + bytes_count)
        CursorPos -= bytes_count;
    else if (CursorPos >= pos)
        CursorPos = pos;
    SelectionStart = SelectionEnd = CursorPos;
    BufDirty = true;
    BufTextLen -= bytes_count;
}

void GHUIInputTextCallbackData::InsertChars(int pos, const char* new_text, const char* new_text_end)
{
    // Accept null ranges
    if (new_text == new_text_end)
        return;

    const bool is_resizable = (Flags & GHUIInputTextFlags_CallbackResize) != 0;
    const int new_text_len = new_text_end ? (int)(new_text_end - new_text) : (int)strlen(new_text);
    if (new_text_len + BufTextLen >= BufSize)
    {
        if (!is_resizable)
            return;

        // Contrary to STB_TEXTEDIT_INSERTCHARS() this is working in the UTF8 buffer, hence the mildly similar code (until we remove the U16 buffer altogether!)
        GHUIContext& g = *Ctx;
        GHUIInputTextState* edit_state = &g.InputTextState;
        GH_ASSERT(edit_state->ID != 0 && g.ActiveId == edit_state->ID);
        GH_ASSERT(Buf == edit_state->TextA.Data);
        int new_buf_size = BufTextLen + GHClamp(new_text_len * 4, 32, GHMax(256, new_text_len)) + 1;
        edit_state->TextA.reserve(new_buf_size + 1);
        Buf = edit_state->TextA.Data;
        BufSize = edit_state->BufCapacityA = new_buf_size;
    }

    if (BufTextLen != pos)
        memmove(Buf + pos + new_text_len, Buf + pos, (size_t)(BufTextLen - pos));
    memcpy(Buf + pos, new_text, (size_t)new_text_len * sizeof(char));
    Buf[BufTextLen + new_text_len] = '\0';

    if (CursorPos >= pos)
        CursorPos += new_text_len;
    SelectionStart = SelectionEnd = CursorPos;
    BufDirty = true;
    BufTextLen += new_text_len;
}

// Return false to discard a character.
static bool InputTextFilterCharacter(GHUIContext* ctx, unsigned int* p_char, GHUIInputTextFlags flags, GHUIInputTextCallback callback, void* user_data, GHUIInputSource input_source)
{
    GH_ASSERT(input_source == GHUIInputSource_Keyboard || input_source == GHUIInputSource_Clipboard);
    unsigned int c = *p_char;

    // Filter non-printable (NB: isprint is unreliable! see #2467)
    bool apply_named_filters = true;
    if (c < 0x20)
    {
        bool pass = false;
        pass |= (c == '\n' && (flags & GHUIInputTextFlags_Multiline)); // Note that an Enter KEY will emit \r and be ignored (we poll for KEY in InputText() code)
        pass |= (c == '\t' && (flags & GHUIInputTextFlags_AllowTabInput));
        if (!pass)
            return false;
        apply_named_filters = false; // Override named filters below so newline and tabs can still be inserted.
    }

    if (input_source != GHUIInputSource_Clipboard)
    {
        // We ignore Ascii representation of delete (emitted from Backspace on OSX, see #2578, #2817)
        if (c == 127)
            return false;

        // Filter private Unicode range. GLFW on OSX seems to send private characters for special keys like arrow keys (FIXME)
        if (c >= 0xE000 && c <= 0xF8FF)
            return false;
    }

    // Filter Unicode ranges we are not handling in this build
    if (c > GH_UNICODE_CODEPOINT_MAX)
        return false;

    // Generic named filters
    if (apply_named_filters && (flags & (GHUIInputTextFlags_CharsDecimal | GHUIInputTextFlags_CharsHexadecimal | GHUIInputTextFlags_CharsUppercase | GHUIInputTextFlags_CharsNoBlank | GHUIInputTextFlags_CharsScientific)))
    {
        // The libc allows overriding locale, with e.g. 'setlocale(LC_NUMERIC, "de_DE.UTF-8");' which affect the output/input of printf/scanf to use e.g. ',' instead of '.'.
        // The standard mandate that programs starts in the "C" locale where the decimal point is '.'.
        // We don't really intend to provide widespread support for it, but out of empathy for people stuck with using odd API, we support the bare minimum aka overriding the decimal point.
        // Change the default decimal_point with:
        //   GHUI::GetIO()->PlatformLocaleDecimalPoint = *localeconv()->decimal_point;
        // Users of non-default decimal point (in particular ',') may be affected by word-selection logic (is_word_boundary_from_right/is_word_boundary_from_left) functions.
        GHUIContext& g = *ctx;
        const unsigned c_decimal_point = (unsigned int)g.IO.PlatformLocaleDecimalPoint;
        if (flags & (GHUIInputTextFlags_CharsDecimal | GHUIInputTextFlags_CharsScientific))
            if (c == '.' || c == ',')
                c = c_decimal_point;

        // Full-width -> half-width conversion for numeric fields (https://en.wikipedia.org/wiki/Halfwidth_and_Fullwidth_Forms_(Unicode_block)
        // While this is mostly convenient, this has the side-effect for uninformed users accidentally inputting full-width characters that they may
        // scratch their head as to why it works in numerical fields vs in generic text fields it would require support in the font.
        if (flags & (GHUIInputTextFlags_CharsDecimal | GHUIInputTextFlags_CharsScientific | GHUIInputTextFlags_CharsHexadecimal))
            if (c >= 0xFF01 && c <= 0xFF5E)
                c = c - 0xFF01 + 0x21;

        // Allow 0-9 . - + * /
        if (flags & GHUIInputTextFlags_CharsDecimal)
            if (!(c >= '0' && c <= '9') && (c != c_decimal_point) && (c != '-') && (c != '+') && (c != '*') && (c != '/'))
                return false;

        // Allow 0-9 . - + * / e E
        if (flags & GHUIInputTextFlags_CharsScientific)
            if (!(c >= '0' && c <= '9') && (c != c_decimal_point) && (c != '-') && (c != '+') && (c != '*') && (c != '/') && (c != 'e') && (c != 'E'))
                return false;

        // Allow 0-9 a-F A-F
        if (flags & GHUIInputTextFlags_CharsHexadecimal)
            if (!(c >= '0' && c <= '9') && !(c >= 'a' && c <= 'f') && !(c >= 'A' && c <= 'F'))
                return false;

        // Turn a-z into A-Z
        if (flags & GHUIInputTextFlags_CharsUppercase)
            if (c >= 'a' && c <= 'z')
                c += (unsigned int)('A' - 'a');

        if (flags & GHUIInputTextFlags_CharsNoBlank)
            if (GHCharIsBlankW(c))
                return false;

        *p_char = c;
    }

    // Custom callback filter
    if (flags & GHUIInputTextFlags_CallbackCharFilter)
    {
        GHUIContext& g = *GGHUI;
        GHUIInputTextCallbackData callback_data;
        callback_data.Ctx = &g;
        callback_data.EventFlag = GHUIInputTextFlags_CallbackCharFilter;
        callback_data.EventChar = (GHWchar)c;
        callback_data.Flags = flags;
        callback_data.UserData = user_data;
        if (callback(&callback_data) != 0)
            return false;
        *p_char = callback_data.EventChar;
        if (!callback_data.EventChar)
            return false;
    }

    return true;
}

// Find the shortest single replacement we can make to get the new text from the old text.
// Important: needs to be run before TextW is rewritten with the new characters because calling STB_TEXTEDIT_GETCHAR() at the end.
// FIXME: Ideally we should transition toward (1) making InsertChars()/DeleteChars() update undo-stack (2) discourage (and keep reconcile) or obsolete (and remove reconcile) accessing buffer directly.
static void InputTextReconcileUndoStateAfterUserCallback(GHUIInputTextState* state, const char* new_buf_a, int new_length_a)
{
    GHUIContext& g = *GGHUI;
    const GHWchar* old_buf = state->TextW.Data;
    const int old_length = state->CurLenW;
    const int new_length = GHTextCountCharsFromUtf8(new_buf_a, new_buf_a + new_length_a);
    g.TempBuffer.reserve_discard((new_length + 1) * sizeof(GHWchar));
    GHWchar* new_buf = (GHWchar*)(void*)g.TempBuffer.Data;
    GHTextStrFromUtf8(new_buf, new_length + 1, new_buf_a, new_buf_a + new_length_a);

    const int shorter_length = GHMin(old_length, new_length);
    int first_diff;
    for (first_diff = 0; first_diff < shorter_length; first_diff++)
        if (old_buf[first_diff] != new_buf[first_diff])
            break;
    if (first_diff == old_length && first_diff == new_length)
        return;

    int old_last_diff = old_length - 1;
    int new_last_diff = new_length - 1;
    for (; old_last_diff >= first_diff && new_last_diff >= first_diff; old_last_diff--, new_last_diff--)
        if (old_buf[old_last_diff] != new_buf[new_last_diff])
            break;

    const int insert_len = new_last_diff - first_diff + 1;
    const int delete_len = old_last_diff - first_diff + 1;
    if (insert_len > 0 || delete_len > 0)
        if (GHSTB_TEXTEDIT_CHARTYPE* p = stb_text_createundo(&state->Stb.undostate, first_diff, delete_len, insert_len))
            for (int i = 0; i < delete_len; i++)
                p[i] = GHStb::STB_TEXTEDIT_GETCHAR(state, first_diff + i);
}

// As InputText() retain textual data and we currently provide a path for user to not retain it (via local variables)
// we need some form of hook to reapply data back to user buffer on deactivation frame. (#4714)
// It would be more desirable that we discourage users from taking advantage of the "user not retaining data" trick,
// but that more likely be attractive when we do have _NoLiveEdit flag available.
void GHUI::InputTextDeactivateHook(GHUIID id)
{
    GHUIContext& g = *GGHUI;
    GHUIInputTextState* state = &g.InputTextState;
    if (id == 0 || state->ID != id)
        return;
    g.InputTextDeactivatedState.ID = state->ID;
    if (state->Flags & GHUIInputTextFlags_ReadOnly)
    {
        g.InputTextDeactivatedState.TextA.resize(0); // In theory this data won't be used, but clear to be neat.
    }
    else
    {
        GH_ASSERT(state->TextA.Data != 0);
        g.InputTextDeactivatedState.TextA.resize(state->CurLenA + 1);
        memcpy(g.InputTextDeactivatedState.TextA.Data, state->TextA.Data, state->CurLenA + 1);
    }
}

float InputTextWidthPadding = 0.0f;

void GHUI::SetInputTextWidthPadding(float widthPadding){
    InputTextWidthPadding = widthPadding;
}

// Edit a string of text
// - buf_size account for the zero-terminator, so a buf_size of 6 can hold "Hello" but not "Hello!".
//   This is so we can easily call InputText() on static arrays using ARRAYSIZE() and to match
//   Note that in std::string world, capacity() would omit 1 byte used by the zero-terminator.
// - When active, hold on a privately held copy of the text (and apply back to 'buf'). So changing 'buf' while the InputText is active has no effect.
// - If you want to use GHUI::InputText() with std::string, see misc/cpp/ghui_stdlib.h
// (FIXME: Rather confusing and messy function, among the worse part of our codebase, expecting to rewrite a V2 at some point.. Partly because we are
//  doing UTF8 > U16 > UTF8 conversions on the go to easily interface with stb_textedit. Ideally should stay in UTF-8 all the time. See https://github.com/nothings/stb/issues/188)
bool GHUI::InputTextEx(const char* label, const char* hint, char* buf, int buf_size, const GHVec2& size_arg, GHUIInputTextFlags flags, GHUIInputTextCallback callback, void* callback_user_data)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return false;

    GH_ASSERT(buf != NULL && buf_size >= 0);
    GH_ASSERT(!((flags & GHUIInputTextFlags_CallbackHistory) && (flags & GHUIInputTextFlags_Multiline)));        // Can't use both together (they both use up/down keys)
    GH_ASSERT(!((flags & GHUIInputTextFlags_CallbackCompletion) && (flags & GHUIInputTextFlags_AllowTabInput))); // Can't use both together (they both use tab key)

    GHUIContext& g = *GGHUI;
    GHUIIO& io = g.IO;
    const GHUIStyle& style = g.Style;

    const bool RENDER_SELECTION_WHEN_INACTIVE = false;
    const bool is_multiline = (flags & GHUIInputTextFlags_Multiline) != 0;
    const bool is_readonly = (flags & GHUIInputTextFlags_ReadOnly) != 0;
    const bool is_password = (flags & GHUIInputTextFlags_Password) != 0;
    const bool is_undoable = (flags & GHUIInputTextFlags_NoUndoRedo) == 0;
    const bool is_resizable = (flags & GHUIInputTextFlags_CallbackResize) != 0;
    if (is_resizable)
        GH_ASSERT(callback != NULL); // Must provide a callback if you set the GHUIInputTextFlags_CallbackResize flag!

    if (is_multiline) // Open group before calling GetID() because groups tracks id created within their scope (including the scrollbar)
        BeginGroup();
    const GHUIID id = form->GetID(label);
    const GHVec2 label_size = CalcTextSize(label, NULL, true);
    const GHVec2 frame_size = CalcItemSize(size_arg, CalcItemWidth(), (is_multiline ? g.FontSize * 8.0f : label_size.y) + style.FramePadding.y * 2.0f); // Arbitrary default of 8 lines high for multi-line
    const GHVec2 total_size = GHVec2(frame_size.x + ((!(flags & GHUIInputTextFlags_NoLabelText) ? label_size.x : 0.0f) > 0.0f ? style.ItemInnerSpacing.x + (!(flags & GHUIInputTextFlags_NoLabelText) ? label_size.x : 0.0f) : 0.0f), frame_size.y);

    const GHRect frame_bb(form->DC.CursorPos, form->DC.CursorPos + frame_size);
    const GHRect total_bb(frame_bb.Min, frame_bb.Min + total_size);

    GHUIForm* draw_form = form;
    GHVec2 inner_size = frame_size - GHVec2(InputTextWidthPadding, 0.0f);
    GHUIItemStatusFlags item_status_flags = 0;
    GHUILastItemData item_data_backup;
    if (is_multiline)
    {
        GHVec2 backup_pos = form->DC.CursorPos;
        ItemSize(total_bb, style.FramePadding.y);
        if (!ItemAdd(total_bb, id, &frame_bb, GHUIItemFlags_Inputable))
        {
            EndGroup();
            return false;
        }
        item_status_flags = g.LastItemData.StatusFlags;
        item_data_backup = g.LastItemData;
        form->DC.CursorPos = backup_pos;

        // Prevent NavActivate reactivating in BeginChild().
        const GHUIID backup_activate_id = g.NavActivateId;
        if (g.ActiveId == id) // Prevent reactivation
            g.NavActivateId = 0;

        // We reproduce the contents of BeginChildFrame() in order to provide 'label' so our form internal data are easier to read/debug.
        PushStyleColor(GHUICol_ChildBg, style.Colors[GHUICol_FrameBg]);
        PushStyleVar(GHUIStyleVar_ChildRounding, style.FrameRounding);
        PushStyleVar(GHUIStyleVar_ChildBorderSize, style.FrameBorderSize);
        PushStyleVar(GHUIStyleVar_FormPadding, GHVec2(0, 0)); // Ensure no clip rect so mouse hover can reach FramePadding edges
        bool child_visible = BeginChildEx(label, id, frame_bb.GetSize(), true, GHUIFormFlags_NoMove);
        g.NavActivateId = backup_activate_id;
        PopStyleVar(3);
        PopStyleColor();
        if (!child_visible)
        {
            EndChild();
            EndGroup();
            return false;
        }
        draw_form = g.CurrentForm; // Child form
        draw_form->DC.NavLayersActiveMaskNext |= (1 << draw_form->DC.NavLayerCurrent); // This is to ensure that EndChild() will display a navigation highlight so we can "enter" into it.
        draw_form->DC.CursorPos += style.FramePadding;
        inner_size.x -= draw_form->ScrollbarSizes.x;
    }
    else
    {
        // Support for internal GHUIInputTextFlags_MergedItem flag, which could be redesigned as an ItemFlags if needed (with test performed in ItemAdd)
        ItemSize(total_bb, style.FramePadding.y);
        if (!(flags & GHUIInputTextFlags_MergedItem))
            if (!ItemAdd(total_bb, id, &frame_bb, GHUIItemFlags_Inputable))
                return false;
        item_status_flags = g.LastItemData.StatusFlags;
    }
    const bool hovered = ItemHoverable(frame_bb, id, g.LastItemData.InFlags);
    if (hovered)
        g.MouseCursor = GHUIMouseCursor_TextInput;

    // We are only allowed to access the state if we are already the active widget.
    GHUIInputTextState* state = GetInputTextState(id);

    const bool input_requested_by_tabbing = (item_status_flags & GHUIItemStatusFlags_FocusedByTabbing) != 0;
    const bool input_requested_by_nav = (g.ActiveId != id) && ((g.NavActivateId == id) && ((g.NavActivateFlags & GHUIActivateFlags_PreferInput) || (g.NavInputSource == GHUIInputSource_Keyboard)));

    const bool user_clicked = hovered && io.MouseClicked[0];
    const bool user_scroll_finish = is_multiline && state != NULL && g.ActiveId == 0 && g.ActiveIdPreviousFrame == GetFormScrollbarID(draw_form, GHUIAxis_Y);
    const bool user_scroll_active = is_multiline && state != NULL && g.ActiveId == GetFormScrollbarID(draw_form, GHUIAxis_Y);
    bool clear_active_id = false;
    bool select_all = false;

    float scroll_y = is_multiline ? draw_form->Scroll.y : FLT_MAX;

    const bool init_changed_specs = (state != NULL && state->Stb.single_line != !is_multiline); // state != NULL means its our state.
    const bool init_make_active = (user_clicked || user_scroll_finish || input_requested_by_nav || input_requested_by_tabbing);
    const bool init_state = (init_make_active || user_scroll_active);
    if ((init_state && g.ActiveId != id) || init_changed_specs)
    {
        // Access state even if we don't own it yet.
        state = &g.InputTextState;
        state->CursorAnimReset();

        // Backup state of deactivating item so they'll have a chance to do a write to output buffer on the same frame they report IsItemDeactivatedAfterEdit (#4714)
        InputTextDeactivateHook(state->ID);

        // Take a copy of the initial buffer value (both in original UTF-8 format and converted to wchar)
        // From the moment we focused we are ignoring the content of 'buf' (unless we are in read-only mode)
        const int buf_len = (int)strlen(buf);
        state->InitialTextA.resize(buf_len + 1);    // UTF-8. we use +1 to make sure that .Data is always pointing to at least an empty string.
        memcpy(state->InitialTextA.Data, buf, buf_len + 1);

        // Preserve cursor position and undo/redo stack if we come back to same widget
        // FIXME: Since we reworked this on 2022/06, may want to differenciate recycle_cursor vs recycle_undostate?
        bool recycle_state = (state->ID == id && !init_changed_specs);
        if (recycle_state && (state->CurLenA != buf_len || (state->TextAIsValid && strncmp(state->TextA.Data, buf, buf_len) != 0)))
            recycle_state = false;

        // Start edition
        const char* buf_end = NULL;
        state->ID = id;
        state->TextW.resize(buf_size + 1);          // wchar count <= UTF-8 count. we use +1 to make sure that .Data is always pointing to at least an empty string.
        state->TextA.resize(0);
        state->TextAIsValid = false;                // TextA is not valid yet (we will display buf until then)
        state->CurLenW = GHTextStrFromUtf8(state->TextW.Data, buf_size, buf, NULL, &buf_end);
        state->CurLenA = (int)(buf_end - buf);      // We can't get the result from GHStrncpy() above because it is not UTF-8 aware. Here we'll cut off malformed UTF-8.

        if (recycle_state)
        {
            // Recycle existing cursor/selection/undo stack but clamp position
            // Note a single mouse click will override the cursor/position immediately by calling stb_textedit_click handler.
            state->CursorClamp();
        }
        else
        {
            state->ScrollX = 0.0f;
            stb_textedit_initialize_state(&state->Stb, !is_multiline);
        }

        if (!is_multiline)
        {
            if (flags & GHUIInputTextFlags_AutoSelectAll)
                select_all = true;
            if (input_requested_by_nav && (!recycle_state || !(g.NavActivateFlags & GHUIActivateFlags_TryToPreserveState)))
                select_all = true;
            if (input_requested_by_tabbing || (user_clicked && io.KeyCtrl))
                select_all = true;
        }

        if (flags & GHUIInputTextFlags_AlwaysOverwrite)
            state->Stb.insert_mode = 1; // stb field name is indeed incorrect (see #2863)
    }

    const bool is_osx = io.ConfigMacOSXBehaviors;
    if (g.ActiveId != id && init_make_active)
    {
        GH_ASSERT(state && state->ID == id);
        SetActiveID(id, form);
        SetFocusID(id, form);
        FocusForm(form);
    }
    if (g.ActiveId == id)
    {
        // Declare some inputs, the other are registered and polled via Shortcut() routing system.
        if (user_clicked)
            SetKeyOwner(GHUIKey_MouseLeft, id);
        g.ActiveIdUsingNavDirMask |= (1 << GHUIDir_Left) | (1 << GHUIDir_Right);
        if (is_multiline || (flags & GHUIInputTextFlags_CallbackHistory))
            g.ActiveIdUsingNavDirMask |= (1 << GHUIDir_Up) | (1 << GHUIDir_Down);
        SetKeyOwner(GHUIKey_Home, id);
        SetKeyOwner(GHUIKey_End, id);
        if (is_multiline)
        {
            SetKeyOwner(GHUIKey_PageUp, id);
            SetKeyOwner(GHUIKey_PageDown, id);
        }
        if (is_osx)
            SetKeyOwner(GHUIMod_Alt, id);
        if (flags & (GHUIInputTextFlags_CallbackCompletion | GHUIInputTextFlags_AllowTabInput)) // Disable keyboard tabbing out as we will use the \t character.
            SetShortcutRouting(GHUIKey_Tab, id);
    }

    // We have an edge case if ActiveId was set through another widget (e.g. widget being swapped), clear id immediately (don't wait until the end of the function)
    if (g.ActiveId == id && state == NULL)
        ClearActiveID();

    // Release focus when we click outside
    if (g.ActiveId == id && io.MouseClicked[0] && !init_state && !init_make_active) //-V560
        clear_active_id = true;

    // Lock the decision of whether we are going to take the path displaying the cursor or selection
    bool render_cursor = (g.ActiveId == id) || (state && user_scroll_active);
    bool render_selection = state && (state->HasSelection() || select_all) && (RENDER_SELECTION_WHEN_INACTIVE || render_cursor);
    bool value_changed = false;
    bool validated = false;

    // When read-only we always use the live data passed to the function
    // FIXME-OPT: Because our selection/cursor code currently needs the wide text we need to convert it when active, which is not ideal :(
    if (is_readonly && state != NULL && (render_cursor || render_selection))
    {
        const char* buf_end = NULL;
        state->TextW.resize(buf_size + 1);
        state->CurLenW = GHTextStrFromUtf8(state->TextW.Data, state->TextW.Size, buf, NULL, &buf_end);
        state->CurLenA = (int)(buf_end - buf);
        state->CursorClamp();
        render_selection &= state->HasSelection();
    }

    // Select the buffer to render.
    const bool buf_display_from_state = (render_cursor || render_selection || g.ActiveId == id) && !is_readonly && state && state->TextAIsValid;
    const bool is_displaying_hint = (hint != NULL && (buf_display_from_state ? state->TextA.Data : buf)[0] == 0);

    // Password pushes a temporary font with only a fallback glyph
    if (is_password && !is_displaying_hint)
    {
        const GHFontGlyph* glyph = g.Font->FindGlyph('*');
        GHFont* password_font = &g.InputTextPasswordFont;
        password_font->FontSize = g.Font->FontSize;
        password_font->Scale = g.Font->Scale;
        password_font->Ascent = g.Font->Ascent;
        password_font->Descent = g.Font->Descent;
        password_font->ContainerAtlas = g.Font->ContainerAtlas;
        password_font->FallbackGlyph = glyph;
        password_font->FallbackAdvanceX = glyph->AdvanceX;
        GH_ASSERT(password_font->Glyphs.empty() && password_font->IndexAdvanceX.empty() && password_font->IndexLookup.empty());
        PushFont(password_font);
    }

    // Process mouse inputs and character inputs
    int backup_current_text_length = 0;
    if (g.ActiveId == id)
    {
        GH_ASSERT(state != NULL);
        backup_current_text_length = state->CurLenA;
        state->Edited = false;
        state->BufCapacityA = buf_size;
        state->Flags = flags;

        // Although we are active we don't prevent mouse from hovering other elements unless we are interacting right now with the widget.
        // Down the line we should have a cleaner library-wide concept of Selected vs Active.
        g.ActiveIdAllowOverlap = !io.MouseDown[0];

        // Edit in progress
        const float mouse_x = (io.MousePos.x - frame_bb.Min.x - style.FramePadding.x) + state->ScrollX;
        const float mouse_y = (is_multiline ? (io.MousePos.y - draw_form->DC.CursorPos.y) : (g.FontSize * 0.5f));

        if (select_all)
        {
            state->SelectAll();
            state->SelectedAllMouseLock = true;
        }
        else if (hovered && io.MouseClickedCount[0] >= 2 && !io.KeyShift)
        {
            stb_textedit_click(state, &state->Stb, mouse_x, mouse_y);
            const int multiclick_count = (io.MouseClickedCount[0] - 2);
            if ((multiclick_count % 2) == 0)
            {
                // Double-click: Select word
                // We always use the "Mac" word advance for double-click select vs CTRL+Right which use the platform dependent variant:
                // FIXME: There are likely many ways to improve this behavior, but there's no "right" behavior (depends on use-case, software, OS)
                const bool is_bol = (state->Stb.cursor == 0) || GHStb::STB_TEXTEDIT_GETCHAR(state, state->Stb.cursor - 1) == '\n';
                if (STB_TEXT_HAS_SELECTION(&state->Stb) || !is_bol)
                    state->OnKeyPressed(STB_TEXTEDIT_K_WORDLEFT);
                //state->OnKeyPressed(STB_TEXTEDIT_K_WORDRIGHT | STB_TEXTEDIT_K_SHIFT);
                if (!STB_TEXT_HAS_SELECTION(&state->Stb))
                    GHStb::stb_textedit_prep_selection_at_cursor(&state->Stb);
                state->Stb.cursor = GHStb::STB_TEXTEDIT_MOVEWORDRIGHT_MAC(state, state->Stb.cursor);
                state->Stb.select_end = state->Stb.cursor;
                GHStb::stb_textedit_clamp(state, &state->Stb);
            }
            else
            {
                // Triple-click: Select line
                const bool is_eol = GHStb::STB_TEXTEDIT_GETCHAR(state, state->Stb.cursor) == '\n';
                state->OnKeyPressed(STB_TEXTEDIT_K_LINESTART);
                state->OnKeyPressed(STB_TEXTEDIT_K_LINEEND | STB_TEXTEDIT_K_SHIFT);
                state->OnKeyPressed(STB_TEXTEDIT_K_RIGHT | STB_TEXTEDIT_K_SHIFT);
                if (!is_eol && is_multiline)
                {
                    GHSwap(state->Stb.select_start, state->Stb.select_end);
                    state->Stb.cursor = state->Stb.select_end;
                }
                state->CursorFollow = false;
            }
            state->CursorAnimReset();
        }
        else if (io.MouseClicked[0] && !state->SelectedAllMouseLock)
        {
            if (hovered)
            {
                if (io.KeyShift)
                    stb_textedit_drag(state, &state->Stb, mouse_x, mouse_y);
                else
                    stb_textedit_click(state, &state->Stb, mouse_x, mouse_y);
                state->CursorAnimReset();
            }
        }
        else if (io.MouseDown[0] && !state->SelectedAllMouseLock && (io.MouseDelta.x != 0.0f || io.MouseDelta.y != 0.0f))
        {
            stb_textedit_drag(state, &state->Stb, mouse_x, mouse_y);
            state->CursorAnimReset();
            state->CursorFollow = true;
        }
        if (state->SelectedAllMouseLock && !io.MouseDown[0])
            state->SelectedAllMouseLock = false;

        // We expect backends to emit a Tab key but some also emit a Tab character which we ignore (#2467, #1336)
        // (For Tab and Enter: Win32/SFML/Allegro are sending both keys and chars, GLFW and SDL are only sending keys. For Space they all send all threes)
        if ((flags & GHUIInputTextFlags_AllowTabInput) && Shortcut(GHUIKey_Tab, id) && !is_readonly)
        {
            unsigned int c = '\t'; // Insert TAB
            if (InputTextFilterCharacter(&g, &c, flags, callback, callback_user_data, GHUIInputSource_Keyboard))
                state->OnKeyPressed((int)c);
        }

        // Process regular text input (before we check for Return because using some IME will effectively send a Return?)
        // We ignore CTRL inputs, but need to allow ALT+CTRL as some keyboards (e.g. German) use AltGR (which _is_ Alt+Ctrl) to input certain characters.
        const bool ignore_char_inputs = (io.KeyCtrl && !io.KeyAlt) || (is_osx && io.KeySuper);
        if (io.InputQueueCharacters.Size > 0)
        {
            if (!ignore_char_inputs && !is_readonly && !input_requested_by_nav)
                for (int n = 0; n < io.InputQueueCharacters.Size; n++)
                {
                    // Insert character if they pass filtering
                    unsigned int c = (unsigned int)io.InputQueueCharacters[n];
                    if (c == '\t') // Skip Tab, see above.
                        continue;
                    if (InputTextFilterCharacter(&g, &c, flags, callback, callback_user_data, GHUIInputSource_Keyboard))
                        state->OnKeyPressed((int)c);
                }

            // Consume characters
            io.InputQueueCharacters.resize(0);
        }
    }

    // Process other shortcuts/key-presses
    bool revert_edit = false;
    if (g.ActiveId == id && !g.ActiveIdIsJustActivated && !clear_active_id)
    {
        GH_ASSERT(state != NULL);

        const int row_count_per_page = GHMax((int)((inner_size.y - style.FramePadding.y) / g.FontSize), 1);
        state->Stb.row_count_per_page = row_count_per_page;

        const int k_mask = (io.KeyShift ? STB_TEXTEDIT_K_SHIFT : 0);
        const bool is_wordmove_key_down = is_osx ? io.KeyAlt : io.KeyCtrl;                     // OS X style: Text editing cursor movement using Alt instead of Ctrl
        const bool is_startend_key_down = is_osx && io.KeySuper && !io.KeyCtrl && !io.KeyAlt;  // OS X style: Line/Text Start and End using Cmd+Arrows instead of Home/End

        // Using Shortcut() with GHUIInputFlags_RouteFocused (default policy) to allow routing operations for other code (e.g. calling form trying to use CTRL+A and CTRL+B: formet would be handled by InputText)
        // Otherwise we could simply assume that we own the keys as we are active.
        const GHUIInputFlags f_repeat = GHUIInputFlags_Repeat;
        const bool is_cut   = (Shortcut(GHUIMod_Shortcut | GHUIKey_X, id, f_repeat) || Shortcut(GHUIMod_Shift | GHUIKey_Delete, id, f_repeat)) && !is_readonly && !is_password && (!is_multiline || state->HasSelection());
        const bool is_copy  = (Shortcut(GHUIMod_Shortcut | GHUIKey_C, id) || Shortcut(GHUIMod_Ctrl | GHUIKey_Insert, id))  && !is_password && (!is_multiline || state->HasSelection());
        const bool is_paste = (Shortcut(GHUIMod_Shortcut | GHUIKey_V, id, f_repeat) || Shortcut(GHUIMod_Shift | GHUIKey_Insert, id, f_repeat)) && !is_readonly;
        const bool is_undo  = (Shortcut(GHUIMod_Shortcut | GHUIKey_Z, id, f_repeat)) && !is_readonly && is_undoable;
        const bool is_redo =  (Shortcut(GHUIMod_Shortcut | GHUIKey_Y, id, f_repeat) || (is_osx && Shortcut(GHUIMod_Shortcut | GHUIMod_Shift | GHUIKey_Z, id, f_repeat))) && !is_readonly && is_undoable;
        const bool is_select_all = Shortcut(GHUIMod_Shortcut | GHUIKey_A, id);

        // We allow validate/cancel with Nav source (gamepad) to makes it easier to undo an accidental NavInput press with no keyboard wired, but otherwise it isn't very useful.
        const bool nav_gamepad_active = (io.ConfigFlags & GHUIConfigFlags_NavEnableGamepad) != 0 && (io.BackendFlags & GHUIBackendFlags_HasGamepad) != 0;
        const bool is_enter_pressed = IsKeyPressed(GHUIKey_Enter, true) || IsKeyPressed(GHUIKey_KeypadEnter, true);
        const bool is_gamepad_validate = nav_gamepad_active && (IsKeyPressed(GHUIKey_NavGamepadActivate, false) || IsKeyPressed(GHUIKey_NavGamepadInput, false));
        const bool is_cancel = Shortcut(GHUIKey_Escape, id, f_repeat) || (nav_gamepad_active && Shortcut(GHUIKey_NavGamepadCancel, id, f_repeat));

        // FIXME: Should use more Shortcut() and reduce IsKeyPressed()+SetKeyOwner(), but requires modifiers combination to be taken account of.
        if (IsKeyPressed(GHUIKey_LeftArrow))                        { state->OnKeyPressed((is_startend_key_down ? STB_TEXTEDIT_K_LINESTART : is_wordmove_key_down ? STB_TEXTEDIT_K_WORDLEFT : STB_TEXTEDIT_K_LEFT) | k_mask); }
        else if (IsKeyPressed(GHUIKey_RightArrow))                  { state->OnKeyPressed((is_startend_key_down ? STB_TEXTEDIT_K_LINEEND : is_wordmove_key_down ? STB_TEXTEDIT_K_WORDRIGHT : STB_TEXTEDIT_K_RIGHT) | k_mask); }
        else if (IsKeyPressed(GHUIKey_UpArrow) && is_multiline)     { if (io.KeyCtrl) SetScrollY(draw_form, GHMax(draw_form->Scroll.y - g.FontSize, 0.0f)); else state->OnKeyPressed((is_startend_key_down ? STB_TEXTEDIT_K_TEXTSTART : STB_TEXTEDIT_K_UP) | k_mask); }
        else if (IsKeyPressed(GHUIKey_DownArrow) && is_multiline)   { if (io.KeyCtrl) SetScrollY(draw_form, GHMin(draw_form->Scroll.y + g.FontSize, GetScrollMaxY())); else state->OnKeyPressed((is_startend_key_down ? STB_TEXTEDIT_K_TEXTEND : STB_TEXTEDIT_K_DOWN) | k_mask); }
        else if (IsKeyPressed(GHUIKey_PageUp) && is_multiline)      { state->OnKeyPressed(STB_TEXTEDIT_K_PGUP | k_mask); scroll_y -= row_count_per_page * g.FontSize; }
        else if (IsKeyPressed(GHUIKey_PageDown) && is_multiline)    { state->OnKeyPressed(STB_TEXTEDIT_K_PGDOWN | k_mask); scroll_y += row_count_per_page * g.FontSize; }
        else if (IsKeyPressed(GHUIKey_Home))                        { state->OnKeyPressed(io.KeyCtrl ? STB_TEXTEDIT_K_TEXTSTART | k_mask : STB_TEXTEDIT_K_LINESTART | k_mask); }
        else if (IsKeyPressed(GHUIKey_End))                         { state->OnKeyPressed(io.KeyCtrl ? STB_TEXTEDIT_K_TEXTEND | k_mask : STB_TEXTEDIT_K_LINEEND | k_mask); }
        else if (IsKeyPressed(GHUIKey_Delete) && !is_readonly && !is_cut)
        {
            if (!state->HasSelection())
            {
                // OSX doesn't seem to have Super+Delete to delete until end-of-line, so we don't emulate that (as opposed to Super+Backspace)
                if (is_wordmove_key_down)
                    state->OnKeyPressed(STB_TEXTEDIT_K_WORDRIGHT | STB_TEXTEDIT_K_SHIFT);
            }
            state->OnKeyPressed(STB_TEXTEDIT_K_DELETE | k_mask);
        }
        else if (IsKeyPressed(GHUIKey_Backspace) && !is_readonly)
        {
            if (!state->HasSelection())
            {
                if (is_wordmove_key_down)
                    state->OnKeyPressed(STB_TEXTEDIT_K_WORDLEFT | STB_TEXTEDIT_K_SHIFT);
                else if (is_osx && io.KeySuper && !io.KeyAlt && !io.KeyCtrl)
                    state->OnKeyPressed(STB_TEXTEDIT_K_LINESTART | STB_TEXTEDIT_K_SHIFT);
            }
            state->OnKeyPressed(STB_TEXTEDIT_K_BACKSPACE | k_mask);
        }
        else if (is_enter_pressed || is_gamepad_validate)
        {
            // Determine if we turn Enter into a \n character
            bool ctrl_enter_for_new_line = (flags & GHUIInputTextFlags_CtrlEnterForNewLine) != 0;
            if (!is_multiline || is_gamepad_validate || (ctrl_enter_for_new_line && !io.KeyCtrl) || (!ctrl_enter_for_new_line && io.KeyCtrl))
            {
                validated = true;
                if (io.ConfigInputTextEnterKeepActive && !is_multiline)
                    state->SelectAll(); // No need to scroll
                else
                    clear_active_id = true;
            }
            else if (!is_readonly)
            {
                unsigned int c = '\n'; // Insert new line
                if (InputTextFilterCharacter(&g, &c, flags, callback, callback_user_data, GHUIInputSource_Keyboard))
                    state->OnKeyPressed((int)c);
            }
        }
        else if (is_cancel)
        {
            if (flags & GHUIInputTextFlags_EscapeClearsAll)
            {
                if (buf[0] != 0)
                {
                    revert_edit = true;
                }
                else
                {
                    render_cursor = render_selection = false;
                    clear_active_id = true;
                }
            }
            else
            {
                clear_active_id = revert_edit = true;
                render_cursor = render_selection = false;
            }
        }
        else if (is_undo || is_redo)
        {
            state->OnKeyPressed(is_undo ? STB_TEXTEDIT_K_UNDO : STB_TEXTEDIT_K_REDO);
            state->ClearSelection();
        }
        else if (is_select_all)
        {
            state->SelectAll();
            state->CursorFollow = true;
        }
        else if (is_cut || is_copy)
        {
            // Cut, Copy
            if (io.SetClipboardTextFn)
            {
                const int ib = state->HasSelection() ? GHMin(state->Stb.select_start, state->Stb.select_end) : 0;
                const int ie = state->HasSelection() ? GHMax(state->Stb.select_start, state->Stb.select_end) : state->CurLenW;
                const int clipboard_data_len = GHTextCountUtf8BytesFromStr(state->TextW.Data + ib, state->TextW.Data + ie) + 1;
                char* clipboard_data = (char*)GH_ALLOC(clipboard_data_len * sizeof(char));
                GHTextStrToUtf8(clipboard_data, clipboard_data_len, state->TextW.Data + ib, state->TextW.Data + ie);
                SetClipboardText(clipboard_data);
                MemFree(clipboard_data);
            }
            if (is_cut)
            {
                if (!state->HasSelection())
                    state->SelectAll();
                state->CursorFollow = true;
                stb_textedit_cut(state, &state->Stb);
            }
        }
        else if (is_paste)
        {
            if (const char* clipboard = GetClipboardText())
            {
                // Filter pasted buffer
                const int clipboard_len = (int)strlen(clipboard);
                GHWchar* clipboard_filtered = (GHWchar*)GH_ALLOC((clipboard_len + 1) * sizeof(GHWchar));
                int clipboard_filtered_len = 0;
                for (const char* s = clipboard; *s != 0; )
                {
                    unsigned int c;
                    s += GHTextCharFromUtf8(&c, s, NULL);
                    if (!InputTextFilterCharacter(&g, &c, flags, callback, callback_user_data, GHUIInputSource_Clipboard))
                        continue;
                    clipboard_filtered[clipboard_filtered_len++] = (GHWchar)c;
                }
                clipboard_filtered[clipboard_filtered_len] = 0;
                if (clipboard_filtered_len > 0) // If everything was filtered, ignore the pasting operation
                {
                    stb_textedit_paste(state, &state->Stb, clipboard_filtered, clipboard_filtered_len);
                    state->CursorFollow = true;
                }
                MemFree(clipboard_filtered);
            }
        }

        // Update render selection flag after events have been handled, so selection highlight can be displayed during the same frame.
        render_selection |= state->HasSelection() && (RENDER_SELECTION_WHEN_INACTIVE || render_cursor);
    }

    // Process callbacks and apply result back to user's buffer.
    const char* apply_new_text = NULL;
    int apply_new_text_length = 0;
    if (g.ActiveId == id)
    {
        GH_ASSERT(state != NULL);
        if (revert_edit && !is_readonly)
        {
            if (flags & GHUIInputTextFlags_EscapeClearsAll)
            {
                // Clear input
                GH_ASSERT(buf[0] != 0);
                apply_new_text = "";
                apply_new_text_length = 0;
                value_changed = true;
                GHSTB_TEXTEDIT_CHARTYPE empty_string;
                stb_textedit_replace(state, &state->Stb, &empty_string, 0);
            }
            else if (strcmp(buf, state->InitialTextA.Data) != 0)
            {
                // Restore initial value. Only return true if restoring to the initial value changes the current buffer contents.
                // Push records into the undo stack so we can CTRL+Z the revert operation itself
                apply_new_text = state->InitialTextA.Data;
                apply_new_text_length = state->InitialTextA.Size - 1;
                value_changed = true;
                GHVector<GHWchar> w_text;
                if (apply_new_text_length > 0)
                {
                    w_text.resize(GHTextCountCharsFromUtf8(apply_new_text, apply_new_text + apply_new_text_length) + 1);
                    GHTextStrFromUtf8(w_text.Data, w_text.Size, apply_new_text, apply_new_text + apply_new_text_length);
                }
                stb_textedit_replace(state, &state->Stb, w_text.Data, (apply_new_text_length > 0) ? (w_text.Size - 1) : 0);
            }
        }

        // Apply ASCII value
        if (!is_readonly)
        {
            state->TextAIsValid = true;
            state->TextA.resize(state->TextW.Size * 4 + 1);
            GHTextStrToUtf8(state->TextA.Data, state->TextA.Size, state->TextW.Data, NULL);
        }

        // When using 'GHUIInputTextFlags_EnterReturnsTrue' as a special case we reapply the live buffer back to the input buffer
        // before clearing ActiveId, even though strictly speaking it wasn't modified on this frame.
        // If we didn't do that, code like InputInt() with GHUIInputTextFlags_EnterReturnsTrue would fail.
        // This also allows the user to use InputText() with GHUIInputTextFlags_EnterReturnsTrue without maintaining any user-side storage
        // (please note that if you use this property along GHUIInputTextFlags_CallbackResize you can end up with your temporary string object
        // unnecessarily allocating once a frame, either store your string data, either if you don't then don't use GHUIInputTextFlags_CallbackResize).
        const bool apply_edit_back_to_user_buffer = !revert_edit || (validated && (flags & GHUIInputTextFlags_EnterReturnsTrue) != 0);
        if (apply_edit_back_to_user_buffer)
        {
            // Apply new value immediately - copy modified buffer back
            // Note that as soon as the input box is active, the in-widget value gets priority over any underlying modification of the input buffer
            // FIXME: We actually always render 'buf' when calling DrawList->AddText, making the comment above incorrect.
            // FIXME-OPT: CPU waste to do this every time the widget is active, should mark dirty state from the stb_textedit callbacks.

            // User callback
            if ((flags & (GHUIInputTextFlags_CallbackCompletion | GHUIInputTextFlags_CallbackHistory | GHUIInputTextFlags_CallbackEdit | GHUIInputTextFlags_CallbackAlways)) != 0)
            {
                GH_ASSERT(callback != NULL);

                // The reason we specify the usage semantic (Completion/History) is that Completion needs to disable keyboard TABBING at the moment.
                GHUIInputTextFlags event_flag = 0;
                GHUIKey event_key = GHUIKey_None;
                if ((flags & GHUIInputTextFlags_CallbackCompletion) != 0 && Shortcut(GHUIKey_Tab, id))
                {
                    event_flag = GHUIInputTextFlags_CallbackCompletion;
                    event_key = GHUIKey_Tab;
                }
                else if ((flags & GHUIInputTextFlags_CallbackHistory) != 0 && IsKeyPressed(GHUIKey_UpArrow))
                {
                    event_flag = GHUIInputTextFlags_CallbackHistory;
                    event_key = GHUIKey_UpArrow;
                }
                else if ((flags & GHUIInputTextFlags_CallbackHistory) != 0 && IsKeyPressed(GHUIKey_DownArrow))
                {
                    event_flag = GHUIInputTextFlags_CallbackHistory;
                    event_key = GHUIKey_DownArrow;
                }
                else if ((flags & GHUIInputTextFlags_CallbackEdit) && state->Edited)
                {
                    event_flag = GHUIInputTextFlags_CallbackEdit;
                }
                else if (flags & GHUIInputTextFlags_CallbackAlways)
                {
                    event_flag = GHUIInputTextFlags_CallbackAlways;
                }

                if (event_flag)
                {
                    GHUIInputTextCallbackData callback_data;
                    callback_data.Ctx = &g;
                    callback_data.EventFlag = event_flag;
                    callback_data.Flags = flags;
                    callback_data.UserData = callback_user_data;

                    char* callback_buf = is_readonly ? buf : state->TextA.Data;
                    callback_data.EventKey = event_key;
                    callback_data.Buf = callback_buf;
                    callback_data.BufTextLen = state->CurLenA;
                    callback_data.BufSize = state->BufCapacityA;
                    callback_data.BufDirty = false;

                    // We have to convert from wchar-positions to UTF-8-positions, which can be pretty slow (an incentive to ditch the GHWchar buffer, see https://github.com/nothings/stb/issues/188)
                    GHWchar* text = state->TextW.Data;
                    const int utf8_cursor_pos = callback_data.CursorPos = GHTextCountUtf8BytesFromStr(text, text + state->Stb.cursor);
                    const int utf8_selection_start = callback_data.SelectionStart = GHTextCountUtf8BytesFromStr(text, text + state->Stb.select_start);
                    const int utf8_selection_end = callback_data.SelectionEnd = GHTextCountUtf8BytesFromStr(text, text + state->Stb.select_end);

                    // Call user code
                    callback(&callback_data);

                    // Read back what user may have modified
                    callback_buf = is_readonly ? buf : state->TextA.Data; // Pointer may have been invalidated by a resize callback
                    GH_ASSERT(callback_data.Buf == callback_buf);         // Invalid to modify those fields
                    GH_ASSERT(callback_data.BufSize == state->BufCapacityA);
                    GH_ASSERT(callback_data.Flags == flags);
                    const bool buf_dirty = callback_data.BufDirty;
                    if (callback_data.CursorPos != utf8_cursor_pos || buf_dirty)            { state->Stb.cursor = GHTextCountCharsFromUtf8(callback_data.Buf, callback_data.Buf + callback_data.CursorPos); state->CursorFollow = true; }
                    if (callback_data.SelectionStart != utf8_selection_start || buf_dirty)  { state->Stb.select_start = (callback_data.SelectionStart == callback_data.CursorPos) ? state->Stb.cursor : GHTextCountCharsFromUtf8(callback_data.Buf, callback_data.Buf + callback_data.SelectionStart); }
                    if (callback_data.SelectionEnd != utf8_selection_end || buf_dirty)      { state->Stb.select_end = (callback_data.SelectionEnd == callback_data.SelectionStart) ? state->Stb.select_start : GHTextCountCharsFromUtf8(callback_data.Buf, callback_data.Buf + callback_data.SelectionEnd); }
                    if (buf_dirty)
                    {
                        GH_ASSERT((flags & GHUIInputTextFlags_ReadOnly) == 0);
                        GH_ASSERT(callback_data.BufTextLen == (int)strlen(callback_data.Buf)); // You need to maintain BufTextLen if you change the text!
                        InputTextReconcileUndoStateAfterUserCallback(state, callback_data.Buf, callback_data.BufTextLen); // FIXME: Move the rest of this block inside function and rename to InputTextReconcileStateAfterUserCallback() ?
                        if (callback_data.BufTextLen > backup_current_text_length && is_resizable)
                            state->TextW.resize(state->TextW.Size + (callback_data.BufTextLen - backup_current_text_length)); // Worse case scenario resize
                        state->CurLenW = GHTextStrFromUtf8(state->TextW.Data, state->TextW.Size, callback_data.Buf, NULL);
                        state->CurLenA = callback_data.BufTextLen;  // Assume correct length and valid UTF-8 from user, saves us an extra strlen()
                        state->CursorAnimReset();
                    }
                }
            }

            // Will copy result string if modified
            if (!is_readonly && strcmp(state->TextA.Data, buf) != 0)
            {
                apply_new_text = state->TextA.Data;
                apply_new_text_length = state->CurLenA;
                value_changed = true;
            }
        }
    }

    // Handle reapplying final data on deactivation (see InputTextDeactivateHook() for details)
    if (g.InputTextDeactivatedState.ID == id)
    {
        if (g.ActiveId != id && IsItemDeactivatedAfterEdit() && !is_readonly && strcmp(g.InputTextDeactivatedState.TextA.Data, buf) != 0)
        {
            apply_new_text = g.InputTextDeactivatedState.TextA.Data;
            apply_new_text_length = g.InputTextDeactivatedState.TextA.Size - 1;
            value_changed = true;
            //GHUI_DEBUG_LOG("InputText(): apply Deactivated data for 0x%08X: \"%.*s\".\n", id, apply_new_text_length, apply_new_text);
        }
        g.InputTextDeactivatedState.ID = 0;
    }

    // Copy result to user buffer. This can currently only happen when (g.ActiveId == id)
    if (apply_new_text != NULL)
    {
        // We cannot test for 'backup_current_text_length != apply_new_text_length' here because we have no guarantee that the size
        // of our owned buffer matches the size of the string object held by the user, and by design we allow InputText() to be used
        // without any storage on user's side.
        GH_ASSERT(apply_new_text_length >= 0);
        if (is_resizable)
        {
            GHUIInputTextCallbackData callback_data;
            callback_data.Ctx = &g;
            callback_data.EventFlag = GHUIInputTextFlags_CallbackResize;
            callback_data.Flags = flags;
            callback_data.Buf = buf;
            callback_data.BufTextLen = apply_new_text_length;
            callback_data.BufSize = GHMax(buf_size, apply_new_text_length + 1);
            callback_data.UserData = callback_user_data;
            callback(&callback_data);
            buf = callback_data.Buf;
            buf_size = callback_data.BufSize;
            apply_new_text_length = GHMin(callback_data.BufTextLen, buf_size - 1);
            GH_ASSERT(apply_new_text_length <= buf_size);
        }
        //GHUI_DEBUG_PRINT("InputText(\"%s\"): apply_new_text length %d\n", label, apply_new_text_length);

        // If the underlying buffer resize was denied or not carried to the next frame, apply_new_text_length+1 may be >= buf_size.
        GHStrncpy(buf, apply_new_text, GHMin(apply_new_text_length + 1, buf_size));
    }

    // Release active ID at the end of the function (so e.g. pressing Return still does a final application of the value)
    // Otherwise request text input ahead for next frame.
    if (g.ActiveId == id && clear_active_id)
        ClearActiveID();
    else if (g.ActiveId == id)
        g.WantTextInputNextFrame = 1;

    // Render frame
    if (!is_multiline)
    {
        RenderNavHighlight(frame_bb, id);
        RenderFrame(frame_bb.Min, frame_bb.Max, GetColorU32(GHUICol_FrameBg), true, style.FrameRounding);
    }

    const GHVec4 clip_rect(frame_bb.Min.x + InputTextWidthPadding, frame_bb.Min.y, frame_bb.Min.x + inner_size.x, frame_bb.Min.y + inner_size.y); // Not using frame_bb.Max because we have adjusted size
    GHVec2 draw_pos = (is_multiline ? draw_form->DC.CursorPos : frame_bb.Min + style.FramePadding) + GHVec2(InputTextWidthPadding, 0.0f);
    GHVec2 text_size(0.0f, 0.0f);

    // Set upper limit of single-line InputTextEx() at 2 million characters strings. The current pathological worst case is a long line
    // without any carriage return, which would makes GHFont::RenderText() reserve too many vertices and probably crash. Avoid it altogether.
    // Note that we only use this limit on single-line InputText(), so a pathologically large line on a InputTextMultiline() would still crash.
    const int buf_display_max_length = 2 * 1024 * 1024;
    const char* buf_display = buf_display_from_state ? state->TextA.Data : buf; //-V595
    const char* buf_display_end = NULL; // We have specialized paths below for setting the length
    if (is_displaying_hint)
    {
        buf_display = hint;
        buf_display_end = hint + strlen(hint);
    }

    // Render text. We currently only render selection when the widget is active or while scrolling.
    // FIXME: We could remove the '&& render_cursor' to keep rendering selection when inactive.
    if (render_cursor || render_selection)
    {
        GH_ASSERT(state != NULL);
        if (!is_displaying_hint)
            buf_display_end = buf_display + state->CurLenA;

        // Render text (with cursor and selection)
        // This is going to be messy. We need to:
        // - Display the text (this alone can be more easily clipped)
        // - Handle scrolling, highlight selection, display cursor (those all requires some form of 1d->2d cursor position calculation)
        // - Measure text height (for scrollbar)
        // We are attempting to do most of that in **one main pass** to minimize the computation cost (non-negligible for large amount of text) + 2nd pass for selection rendering (we could merge them by an extra refactoring effort)
        // FIXME: This should occur on buf_display but we'd need to maintain cursor/select_start/select_end for UTF-8.
        const GHWchar* text_begin = state->TextW.Data;
        GHVec2 cursor_offset, select_start_offset;

        {
            // Find lines numbers straddling 'cursor' (slot 0) and 'select_start' (slot 1) positions.
            const GHWchar* searches_input_ptr[2] = { NULL, NULL };
            int searches_result_line_no[2] = { -1000, -1000 };
            int searches_remaining = 0;
            if (render_cursor)
            {
                searches_input_ptr[0] = text_begin + state->Stb.cursor;
                searches_result_line_no[0] = -1;
                searches_remaining++;
            }
            if (render_selection)
            {
                searches_input_ptr[1] = text_begin + GHMin(state->Stb.select_start, state->Stb.select_end);
                searches_result_line_no[1] = -1;
                searches_remaining++;
            }

            // Iterate all lines to find our line numbers
            // In multi-line mode, we never exit the loop until all lines are counted, so add one extra to the searches_remaining counter.
            searches_remaining += is_multiline ? 1 : 0;
            int line_count = 0;
            //for (const GHWchar* s = text_begin; (s = (const GHWchar*)wcschr((const wchar_t*)s, (wchar_t)'\n')) != NULL; s++)  // FIXME-OPT: Could use this when wchar_t are 16-bit
            for (const GHWchar* s = text_begin; *s != 0; s++)
                if (*s == '\n')
                {
                    line_count++;
                    if (searches_result_line_no[0] == -1 && s >= searches_input_ptr[0]) { searches_result_line_no[0] = line_count; if (--searches_remaining <= 0) break; }
                    if (searches_result_line_no[1] == -1 && s >= searches_input_ptr[1]) { searches_result_line_no[1] = line_count; if (--searches_remaining <= 0) break; }
                }
            line_count++;
            if (searches_result_line_no[0] == -1)
                searches_result_line_no[0] = line_count;
            if (searches_result_line_no[1] == -1)
                searches_result_line_no[1] = line_count;

            // Calculate 2d position by finding the beginning of the line and measuring distance
            cursor_offset.x = InputTextCalcTextSizeW(&g, GHStrbolW(searches_input_ptr[0], text_begin), searches_input_ptr[0]).x;
            cursor_offset.y = searches_result_line_no[0] * g.FontSize;
            if (searches_result_line_no[1] >= 0)
            {
                select_start_offset.x = InputTextCalcTextSizeW(&g, GHStrbolW(searches_input_ptr[1], text_begin), searches_input_ptr[1]).x;
                select_start_offset.y = searches_result_line_no[1] * g.FontSize;
            }

            // Store text height (note that we haven't calculated text width at all, see GitHub issues #383, #1224)
            if (is_multiline)
                text_size = GHVec2(inner_size.x, line_count * g.FontSize);
        }

        // Scroll
        if (render_cursor && state->CursorFollow)
        {
            // Horizontal scroll in chunks of quarter width
            if (!(flags & GHUIInputTextFlags_NoHorizontalScroll))
            {
                const float scroll_increment_x = inner_size.x * 0.25f;
                const float visible_width = inner_size.x - style.FramePadding.x;
                if (cursor_offset.x < state->ScrollX)
                    state->ScrollX = GH_TRUNC(GHMax(0.0f, cursor_offset.x - scroll_increment_x));
                else if (cursor_offset.x - visible_width >= state->ScrollX)
                    state->ScrollX = GH_TRUNC(cursor_offset.x - visible_width + scroll_increment_x);
            }
            else
            {
                state->ScrollX = 0.0f;
            }

            // Vertical scroll
            if (is_multiline)
            {
                // Test if cursor is vertically visible
                if (cursor_offset.y - g.FontSize < scroll_y)
                    scroll_y = GHMax(0.0f, cursor_offset.y - g.FontSize);
                else if (cursor_offset.y - (inner_size.y - style.FramePadding.y * 2.0f) >= scroll_y)
                    scroll_y = cursor_offset.y - inner_size.y + style.FramePadding.y * 2.0f;
                const float scroll_max_y = GHMax((text_size.y + style.FramePadding.y * 2.0f) - inner_size.y, 0.0f);
                scroll_y = GHClamp(scroll_y, 0.0f, scroll_max_y);
                draw_pos.y += (draw_form->Scroll.y - scroll_y);   // Manipulate cursor pos immediately avoid a frame of lag
                draw_form->Scroll.y = scroll_y;
            }

            state->CursorFollow = false;
        }

        // Draw selection
        const GHVec2 draw_scroll = GHVec2(state->ScrollX, 0.0f);
        if (render_selection)
        {
            const GHWchar* text_selected_begin = text_begin + GHMin(state->Stb.select_start, state->Stb.select_end);
            const GHWchar* text_selected_end = text_begin + GHMax(state->Stb.select_start, state->Stb.select_end);

            GHU32 bg_color = GetColorU32(GHUICol_TextSelectedBg, render_cursor ? 1.0f : 0.6f); // FIXME: current code flow mandate that render_cursor is always true here, we are leaving the transparent one for tests.
            float bg_offy_up = is_multiline ? 0.0f : -1.0f;    // FIXME: those offsets should be part of the style? they don't play so well with multi-line selection.
            float bg_offy_dn = is_multiline ? 0.0f : 2.0f;
            GHVec2 rect_pos = draw_pos + select_start_offset - draw_scroll;
            for (const GHWchar* p = text_selected_begin; p < text_selected_end; )
            {
                if (rect_pos.y > clip_rect.w + g.FontSize)
                    break;
                if (rect_pos.y < clip_rect.y)
                {
                    //p = (const GHWchar*)wmemchr((const wchar_t*)p, '\n', text_selected_end - p);  // FIXME-OPT: Could use this when wchar_t are 16-bit
                    //p = p ? p + 1 : text_selected_end;
                    while (p < text_selected_end)
                        if (*p++ == '\n')
                            break;
                }
                else
                {
                    GHVec2 rect_size = InputTextCalcTextSizeW(&g, p, text_selected_end, &p, NULL, true);
                    if (rect_size.x <= 0.0f) rect_size.x = GH_TRUNC(g.Font->GetCharAdvance((GHWchar)' ') * 0.50f); // So we can see selected empty lines
                    GHRect rect(rect_pos + GHVec2(0.0f, bg_offy_up - g.FontSize), rect_pos + GHVec2(rect_size.x, bg_offy_dn));
                    rect.ClipWith(clip_rect);
                    if (rect.Overlaps(clip_rect))
                        draw_form->DrawList->AddRectFilled(rect.Min, rect.Max, bg_color);
                }
                rect_pos.x = draw_pos.x - draw_scroll.x;
                rect_pos.y += g.FontSize;
            }
        }

        // We test for 'buf_display_max_length' as a way to avoid some pathological cases (e.g. single-line 1 MB string) which would make GHDrawList crash.
        if (is_multiline || (buf_display_end - buf_display) < buf_display_max_length)
        {
            GHU32 col = GetColorU32(is_displaying_hint ? GHUICol_TextDisabled : GHUICol_Text);
            draw_form->DrawList->AddText(g.Font, g.FontSize, draw_pos - draw_scroll, col, buf_display, buf_display_end, 0.0f, is_multiline ? NULL : &clip_rect);
        }

        // Draw blinking cursor
        if (render_cursor)
        {
            state->CursorAnim += io.DeltaTime;
            bool cursor_is_visible = (!g.IO.ConfigInputTextCursorBlink) || (state->CursorAnim <= 0.0f) || GHFmod(state->CursorAnim, 1.20f) <= 0.80f;
            GHVec2 cursor_screen_pos = GHTrunc(draw_pos + cursor_offset - draw_scroll);
            GHRect cursor_screen_rect(cursor_screen_pos.x, cursor_screen_pos.y - g.FontSize + 0.5f, cursor_screen_pos.x + 1.0f, cursor_screen_pos.y - 1.5f);
            if (cursor_is_visible && cursor_screen_rect.Overlaps(clip_rect))
                draw_form->DrawList->AddLine(cursor_screen_rect.Min, cursor_screen_rect.GetBL(), GetColorU32(GHUICol_Text));

            // Notify OS of text input position for advanced IME (-1 x offset so that Forms IME can cover our cursor. Bit of an extra nicety.)
            if (!is_readonly)
            {
                g.PlatformImeData.WantVisible = true;
                g.PlatformImeData.InputPos = GHVec2(cursor_screen_pos.x - 1.0f, cursor_screen_pos.y - g.FontSize);
                g.PlatformImeData.InputLineHeight = g.FontSize;
            }
        }
    }
    else
    {
        // Render text only (no selection, no cursor)
        if (is_multiline)
            text_size = GHVec2(inner_size.x, InputTextCalcTextLenAndLineCount(buf_display, &buf_display_end) * g.FontSize); // We don't need width
        else if (!is_displaying_hint && g.ActiveId == id)
            buf_display_end = buf_display + state->CurLenA;
        else if (!is_displaying_hint)
            buf_display_end = buf_display + strlen(buf_display);

        if (is_multiline || (buf_display_end - buf_display) < buf_display_max_length)
        {
            GHU32 col = GetColorU32(is_displaying_hint ? GHUICol_TextDisabled : GHUICol_Text);
            draw_form->DrawList->AddText(g.Font, g.FontSize, draw_pos, col, buf_display, buf_display_end, 0.0f, is_multiline ? NULL : &clip_rect);
        }
    }

    if (is_password && !is_displaying_hint)
        PopFont();

    if (is_multiline)
    {
        // For focus requests to work on our multiline we need to ensure our child ItemAdd() call specifies the GHUIItemFlags_Inputable (ref issue #4761)...
        Dummy(GHVec2(text_size.x, text_size.y + style.FramePadding.y));
        g.NextItemData.ItemFlags |= GHUIItemFlags_Inputable | GHUIItemFlags_NoTabStop;
        EndChild();
        item_data_backup.StatusFlags |= (g.LastItemData.StatusFlags & GHUIItemStatusFlags_HoveredForm);

        // ...and then we need to undo the group overriding last item data, which gets a bit messy as EndGroup() tries to forward scrollbar being active...
        // FIXME: This quite messy/tricky, should attempt to get rid of the child form.
        EndGroup();
        if (g.LastItemData.ID == 0)
        {
            g.LastItemData.ID = id;
            g.LastItemData.InFlags = item_data_backup.InFlags;
            g.LastItemData.StatusFlags = item_data_backup.StatusFlags;
        }
    }

    // Log as text
    if (g.LogEnabled && (!is_password || is_displaying_hint))
    {
        LogSetNextTextDecoration("{", "}");
        LogRenderedText(&draw_pos, buf_display, buf_display_end);
    }

    if (label_size.x > 0 && !(flags & GHUIInputTextFlags_NoLabelText))
        RenderText(GHVec2(frame_bb.Max.x + style.ItemInnerSpacing.x, frame_bb.Min.y + style.FramePadding.y), label);

    if (value_changed && !(flags & GHUIInputTextFlags_NoMarkEdited))
        MarkItemEdited(id);

    GHUI_TEST_ENGINE_ITEM_INFO(id, label, g.LastItemData.StatusFlags | GHUIItemStatusFlags_Inputable);
    if ((flags & GHUIInputTextFlags_EnterReturnsTrue) != 0)
        return validated;
    else
        return value_changed;
}

void GHUI::DebugNodeInputTextState(GHUIInputTextState* state)
{
#ifndef GHUI_DISABLE_DEBUG_TOOLS
    GHUIContext& g = *GGHUI;
    GHStb::STB_TexteditState* stb_state = &state->Stb;
    GHStb::StbUndoState* undo_state = &stb_state->undostate;
    Text("ID: 0x%08X, ActiveID: 0x%08X", state->ID, g.ActiveId);
    DebugLocateItemOnHover(state->ID);
    Text("CurLenW: %d, CurLenA: %d, Cursor: %d, Selection: %d..%d", state->CurLenW, state->CurLenA, stb_state->cursor, stb_state->select_start, stb_state->select_end);
    Text("has_preferred_x: %d (%.2f)", stb_state->has_preferred_x, stb_state->preferred_x);
    Text("undo_point: %d, redo_point: %d, undo_char_point: %d, redo_char_point: %d", undo_state->undo_point, undo_state->redo_point, undo_state->undo_char_point, undo_state->redo_char_point);
    if (BeginChild("undopoints", GHVec2(0.0f, GetTextLineHeight() * 15), GHUIChildFlags_Border)) // Visualize undo state
    {
        PushStyleVar(GHUIStyleVar_ItemSpacing, GHVec2(0, 0));
        for (int n = 0; n < GHSTB_TEXTEDIT_UNDOSTATECOUNT; n++)
        {
            GHStb::StbUndoRecord* undo_rec = &undo_state->undo_rec[n];
            const char undo_rec_type = (n < undo_state->undo_point) ? 'u' : (n >= undo_state->redo_point) ? 'r' : ' ';
            if (undo_rec_type == ' ')
                BeginDisabled();
            char buf[64] = "";
            if (undo_rec_type != ' ' && undo_rec->char_storage != -1)
                GHTextStrToUtf8(buf, GH_ARRAYSIZE(buf), undo_state->undo_char + undo_rec->char_storage, undo_state->undo_char + undo_rec->char_storage + undo_rec->insert_length);
            Text("%c [%02d] where %03d, insert %03d, delete %03d, char_storage %03d \"%s\"",
                undo_rec_type, n, undo_rec->where, undo_rec->insert_length, undo_rec->delete_length, undo_rec->char_storage, buf);
            if (undo_rec_type == ' ')
                EndDisabled();
        }
        PopStyleVar();
    }
    EndChild();
#else
    GH_UNUSED(state);
#endif
}

//-------------------------------------------------------------------------
// [SECTION] Widgets: ColorEdit, ColorPicker, ColorButton, etc.
//-------------------------------------------------------------------------
// - ColorEdit3()
// - ColorEdit4()
// - ColorPicker3()
// - RenderColorRectWithAlphaCheckerboard() [Internal]
// - ColorPicker4()
// - ColorButton()
// - SetColorEditOptions()
// - ColorTooltip() [Internal]
// - ColorEditOptionsPopup() [Internal]
// - ColorPickerOptionsPopup() [Internal]
//-------------------------------------------------------------------------

bool GHUI::ColorEdit3(const char* label, float col[3], GHUIColorEditFlags flags)
{
    return ColorEdit4(label, col, flags | GHUIColorEditFlags_NoAlpha);
}

static void ColorEditRestoreH(const float* col, float* H)
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(g.ColorEditCurrentID != 0);
    if (g.ColorEditSavedID != g.ColorEditCurrentID || g.ColorEditSavedColor != GHUI::ColorConvertFloat4ToU32(GHVec4(col[0], col[1], col[2], 0)))
        return;
    *H = g.ColorEditSavedHue;
}

// ColorEdit supports RGB and HSV inputs. In case of RGB input resulting color may have undefined hue and/or saturation.
// Since widget displays both RGB and HSV values we must preserve hue and saturation to prevent these values resetting.
static void ColorEditRestoreHS(const float* col, float* H, float* S, float* V)
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(g.ColorEditCurrentID != 0);
    if (g.ColorEditSavedID != g.ColorEditCurrentID || g.ColorEditSavedColor != GHUI::ColorConvertFloat4ToU32(GHVec4(col[0], col[1], col[2], 0)))
        return;

    // When S == 0, H is undefined.
    // When H == 1 it wraps around to 0.
    if (*S == 0.0f || (*H == 0.0f && g.ColorEditSavedHue == 1))
        *H = g.ColorEditSavedHue;

    // When V == 0, S is undefined.
    if (*V == 0.0f)
        *S = g.ColorEditSavedSat;
}

// Edit colors components (each component in 0.0f..1.0f range).
// See enum GHUIColorEditFlags_ for available options. e.g. Only access 3 floats if GHUIColorEditFlags_NoAlpha flag is set.
// With typical options: Left-click on color square to open color picker. Right-click to open option menu. CTRL-Click over input fields to edit them and TAB to go to next item.
bool GHUI::ColorEdit4(const char* label, float col[4], GHUIColorEditFlags flags)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return false;

    GHUIContext& g = *GGHUI;
    const GHUIStyle& style = g.Style;
    const float square_sz = GetFrameHeight();
    const float w_full = CalcItemWidth();
    const float w_button = (flags & GHUIColorEditFlags_NoSmallPreview) ? 0.0f : (square_sz + style.ItemInnerSpacing.x);
    const float w_inputs = w_full - w_button;
    const char* label_display_end = FindRenderedTextEnd(label);
    g.NextItemData.ClearFlags();

    BeginGroup();
    PushID(label);
    const bool set_current_color_edit_id = (g.ColorEditCurrentID == 0);
    if (set_current_color_edit_id)
        g.ColorEditCurrentID = form->IDStack.back();

    // If we're not showing any slider there's no point in doing any HSV conversions
    const GHUIColorEditFlags flags_untouched = flags;
    if (flags & GHUIColorEditFlags_NoInputs)
        flags = (flags & (~GHUIColorEditFlags_DisplayMask_)) | GHUIColorEditFlags_DisplayRGB | GHUIColorEditFlags_NoOptions;

    // Context menu: display and modify options (before defaults are applied)
    if (!(flags & GHUIColorEditFlags_NoOptions))
        ColorEditOptionsPopup(col, flags);

    // Read stored options
    if (!(flags & GHUIColorEditFlags_DisplayMask_))
        flags |= (g.ColorEditOptions & GHUIColorEditFlags_DisplayMask_);
    if (!(flags & GHUIColorEditFlags_DataTypeMask_))
        flags |= (g.ColorEditOptions & GHUIColorEditFlags_DataTypeMask_);
    if (!(flags & GHUIColorEditFlags_PickerMask_))
        flags |= (g.ColorEditOptions & GHUIColorEditFlags_PickerMask_);
    if (!(flags & GHUIColorEditFlags_InputMask_))
        flags |= (g.ColorEditOptions & GHUIColorEditFlags_InputMask_);
    flags |= (g.ColorEditOptions & ~(GHUIColorEditFlags_DisplayMask_ | GHUIColorEditFlags_DataTypeMask_ | GHUIColorEditFlags_PickerMask_ | GHUIColorEditFlags_InputMask_));
    GH_ASSERT(GHIsPowerOfTwo(flags & GHUIColorEditFlags_DisplayMask_)); // Check that only 1 is selected
    GH_ASSERT(GHIsPowerOfTwo(flags & GHUIColorEditFlags_InputMask_));   // Check that only 1 is selected

    const bool alpha = (flags & GHUIColorEditFlags_NoAlpha) == 0;
    const bool hdr = (flags & GHUIColorEditFlags_HDR) != 0;
    const int components = alpha ? 4 : 3;

    // Convert to the formats we need
    float f[4] = { col[0], col[1], col[2], alpha ? col[3] : 1.0f };
    if ((flags & GHUIColorEditFlags_InputHSV) && (flags & GHUIColorEditFlags_DisplayRGB))
        ColorConvertHSVtoRGB(f[0], f[1], f[2], f[0], f[1], f[2]);
    else if ((flags & GHUIColorEditFlags_InputRGB) && (flags & GHUIColorEditFlags_DisplayHSV))
    {
        // Hue is lost when converting from grayscale rgb (saturation=0). Restore it.
        ColorConvertRGBtoHSV(f[0], f[1], f[2], f[0], f[1], f[2]);
        ColorEditRestoreHS(col, &f[0], &f[1], &f[2]);
    }
    int i[4] = { GH_F32_TO_INT8_UNBOUND(f[0]), GH_F32_TO_INT8_UNBOUND(f[1]), GH_F32_TO_INT8_UNBOUND(f[2]), GH_F32_TO_INT8_UNBOUND(f[3]) };

    bool value_changed = false;
    bool value_changed_as_float = false;

    const GHVec2 pos = form->DC.CursorPos;
    const float inputs_offset_x = (style.ColorButtonPosition == GHUIDir_Left) ? w_button : 0.0f;
    form->DC.CursorPos.x = pos.x + inputs_offset_x;

    if ((flags & (GHUIColorEditFlags_DisplayRGB | GHUIColorEditFlags_DisplayHSV)) != 0 && (flags & GHUIColorEditFlags_NoInputs) == 0)
    {
        // RGB/HSV 0..255 Sliders
        const float w_item_one  = GHMax(1.0f, GH_TRUNC((w_inputs - (style.ItemInnerSpacing.x) * (components - 1)) / (float)components));
        const float w_item_last = GHMax(1.0f, GH_TRUNC(w_inputs - (w_item_one + style.ItemInnerSpacing.x) * (components - 1)));

        const bool hide_prefix = (w_item_one <= CalcTextSize((flags & GHUIColorEditFlags_Float) ? "M:0.000" : "M:000").x);
        static const char* ids[4] = { "##X", "##Y", "##Z", "##W" };
        static const char* fmt_table_int[3][4] =
        {
            {   "%3d",   "%3d",   "%3d",   "%3d" }, // Short display
            { "R:%3d", "G:%3d", "B:%3d", "A:%3d" }, // Long display for RGBA
            { "H:%3d", "S:%3d", "V:%3d", "A:%3d" }  // Long display for HSVA
        };
        static const char* fmt_table_float[3][4] =
        {
            {   "%0.3f",   "%0.3f",   "%0.3f",   "%0.3f" }, // Short display
            { "R:%0.3f", "G:%0.3f", "B:%0.3f", "A:%0.3f" }, // Long display for RGBA
            { "H:%0.3f", "S:%0.3f", "V:%0.3f", "A:%0.3f" }  // Long display for HSVA
        };
        const int fmt_idx = hide_prefix ? 0 : (flags & GHUIColorEditFlags_DisplayHSV) ? 2 : 1;

        for (int n = 0; n < components; n++)
        {
            if (n > 0)
                SameLine(0, style.ItemInnerSpacing.x);
            SetNextItemWidth((n + 1 < components) ? w_item_one : w_item_last);

            // FIXME: When GHUIColorEditFlags_HDR flag is passed HS values snap in weird ways when SV values go below 0.
            if (flags & GHUIColorEditFlags_Float)
            {
                value_changed |= DragFloat(ids[n], &f[n], 1.0f / 255.0f, 0.0f, hdr ? 0.0f : 1.0f, fmt_table_float[fmt_idx][n]);
                value_changed_as_float |= value_changed;
            }
            else
            {
                value_changed |= DragInt(ids[n], &i[n], 1.0f, 0, hdr ? 0 : 255, fmt_table_int[fmt_idx][n]);
            }
            if (!(flags & GHUIColorEditFlags_NoOptions))
                OpenPopupOnItemClick("context", GHUIPopupFlags_MouseButtonRight);
        }
    }
    else if ((flags & GHUIColorEditFlags_DisplayHex) != 0 && (flags & GHUIColorEditFlags_NoInputs) == 0)
    {
        // RGB Hexadecimal Input
        char buf[64];
        if (alpha)
            GHFormatString(buf, GH_ARRAYSIZE(buf), "#%02X%02X%02X%02X", GHClamp(i[0], 0, 255), GHClamp(i[1], 0, 255), GHClamp(i[2], 0, 255), GHClamp(i[3], 0, 255));
        else
            GHFormatString(buf, GH_ARRAYSIZE(buf), "#%02X%02X%02X", GHClamp(i[0], 0, 255), GHClamp(i[1], 0, 255), GHClamp(i[2], 0, 255));
        SetNextItemWidth(w_inputs);
        if (InputText("##Text", buf, GH_ARRAYSIZE(buf), GHUIInputTextFlags_CharsHexadecimal | GHUIInputTextFlags_CharsUppercase))
        {
            value_changed = true;
            char* p = buf;
            while (*p == '#' || GHCharIsBlankA(*p))
                p++;
            i[0] = i[1] = i[2] = 0;
            i[3] = 0xFF; // alpha default to 255 is not parsed by scanf (e.g. inputting #FFFFFF omitting alpha)
            int r;
            if (alpha)
                r = sscanf(p, "%02X%02X%02X%02X", (unsigned int*)&i[0], (unsigned int*)&i[1], (unsigned int*)&i[2], (unsigned int*)&i[3]); // Treat at unsigned (%X is unsigned)
            else
                r = sscanf(p, "%02X%02X%02X", (unsigned int*)&i[0], (unsigned int*)&i[1], (unsigned int*)&i[2]);
            GH_UNUSED(r); // Fixes C6031: Return value ignored: 'sscanf'.
        }
        if (!(flags & GHUIColorEditFlags_NoOptions))
            OpenPopupOnItemClick("context", GHUIPopupFlags_MouseButtonRight);
    }

    GHUIForm* picker_active_form = NULL;
    if (!(flags & GHUIColorEditFlags_NoSmallPreview))
    {
        const float button_offset_x = ((flags & GHUIColorEditFlags_NoInputs) || (style.ColorButtonPosition == GHUIDir_Left)) ? 0.0f : w_inputs + style.ItemInnerSpacing.x;
        form->DC.CursorPos = GHVec2(pos.x + button_offset_x, pos.y);

        const GHVec4 col_v4(col[0], col[1], col[2], alpha ? col[3] : 1.0f);
        if (ColorButton("##ColorButton", col_v4, flags))
        {
            if (!(flags & GHUIColorEditFlags_NoPicker))
            {
                // Store current color and open a picker
                g.ColorPickerRef = col_v4;
                OpenPopup("picker");
                SetNextFormPos(g.LastItemData.Rect.GetBL() + GHVec2(0.0f, style.ItemSpacing.y));
            }
        }
        if (!(flags & GHUIColorEditFlags_NoOptions))
            OpenPopupOnItemClick("context", GHUIPopupFlags_MouseButtonRight);

        if (BeginPopup("picker"))
        {
            if (g.CurrentForm->BeginCount == 1)
            {
                picker_active_form = g.CurrentForm;
                if (label != label_display_end)
                {
                    TextEx(label, label_display_end);
                    Spacing();
                }
                GHUIColorEditFlags picker_flags_to_forward = GHUIColorEditFlags_DataTypeMask_ | GHUIColorEditFlags_PickerMask_ | GHUIColorEditFlags_InputMask_ | GHUIColorEditFlags_HDR | GHUIColorEditFlags_NoAlpha | GHUIColorEditFlags_AlphaBar;
                GHUIColorEditFlags picker_flags = (flags_untouched & picker_flags_to_forward) | GHUIColorEditFlags_DisplayMask_ | GHUIColorEditFlags_NoLabel | GHUIColorEditFlags_AlphaPreviewHalf;
                SetNextItemWidth(square_sz * 12.0f); // Use 256 + bar sizes?
                value_changed |= ColorPicker4("##picker", col, picker_flags, &g.ColorPickerRef.x);
            }
            EndPopup();
        }
    }

    if (label != label_display_end && !(flags & GHUIColorEditFlags_NoLabel))
    {
        // Position not necessarily next to last submitted button (e.g. if style.ColorButtonPosition == GHUIDir_Left),
        // but we need to use SameLine() to setup baseline correctly. Might want to refactor SameLine() to simplify this.
        SameLine(0.0f, style.ItemInnerSpacing.x);
        form->DC.CursorPos.x = pos.x + ((flags & GHUIColorEditFlags_NoInputs) ? w_button : w_full + style.ItemInnerSpacing.x);
        TextEx(label, label_display_end);
    }

    // Convert back
    if (value_changed && picker_active_form == NULL)
    {
        if (!value_changed_as_float)
            for (int n = 0; n < 4; n++)
                f[n] = i[n] / 255.0f;
        if ((flags & GHUIColorEditFlags_DisplayHSV) && (flags & GHUIColorEditFlags_InputRGB))
        {
            g.ColorEditSavedHue = f[0];
            g.ColorEditSavedSat = f[1];
            ColorConvertHSVtoRGB(f[0], f[1], f[2], f[0], f[1], f[2]);
            g.ColorEditSavedID = g.ColorEditCurrentID;
            g.ColorEditSavedColor = ColorConvertFloat4ToU32(GHVec4(f[0], f[1], f[2], 0));
        }
        if ((flags & GHUIColorEditFlags_DisplayRGB) && (flags & GHUIColorEditFlags_InputHSV))
            ColorConvertRGBtoHSV(f[0], f[1], f[2], f[0], f[1], f[2]);

        col[0] = f[0];
        col[1] = f[1];
        col[2] = f[2];
        if (alpha)
            col[3] = f[3];
    }

    if (set_current_color_edit_id)
        g.ColorEditCurrentID = 0;
    PopID();
    EndGroup();

    // Drag and Drop Target
    // NB: The flag test is merely an optional micro-optimization, BeginDragDropTarget() does the same test.
    if ((g.LastItemData.StatusFlags & GHUIItemStatusFlags_HoveredRect) && !(flags & GHUIColorEditFlags_NoDragDrop) && BeginDragDropTarget())
    {
        bool accepted_drag_drop = false;
        if (const GHUIPayload* payload = AcceptDragDropPayload(GHUI_PAYLOAD_TYPE_COLOR_3F))
        {
            memcpy((float*)col, payload->Data, sizeof(float) * 3); // Preserve alpha if any //-V512 //-V1086
            value_changed = accepted_drag_drop = true;
        }
        if (const GHUIPayload* payload = AcceptDragDropPayload(GHUI_PAYLOAD_TYPE_COLOR_4F))
        {
            memcpy((float*)col, payload->Data, sizeof(float) * components);
            value_changed = accepted_drag_drop = true;
        }

        // Drag-drop payloads are always RGB
        if (accepted_drag_drop && (flags & GHUIColorEditFlags_InputHSV))
            ColorConvertRGBtoHSV(col[0], col[1], col[2], col[0], col[1], col[2]);
        EndDragDropTarget();
    }

    // When picker is being actively used, use its active id so IsItemActive() will function on ColorEdit4().
    if (picker_active_form && g.ActiveId != 0 && g.ActiveIdForm == picker_active_form)
        g.LastItemData.ID = g.ActiveId;

    if (value_changed && g.LastItemData.ID != 0) // In case of ID collision, the second EndGroup() won't catch g.ActiveId
        MarkItemEdited(g.LastItemData.ID);

    return value_changed;
}

bool GHUI::ColorPicker3(const char* label, float col[3], GHUIColorEditFlags flags)
{
    float col4[4] = { col[0], col[1], col[2], 1.0f };
    if (!ColorPicker4(label, col4, flags | GHUIColorEditFlags_NoAlpha))
        return false;
    col[0] = col4[0]; col[1] = col4[1]; col[2] = col4[2];
    return true;
}

// Helper for ColorPicker4()
static void RenderArrowsForVerticalBar(GHDrawList* draw_list, GHVec2 pos, GHVec2 half_sz, float bar_w, float alpha)
{
    GHU32 alpha8 = GH_F32_TO_INT8_SAT(alpha);
    GHUI::RenderArrowPointingAt(draw_list, GHVec2(pos.x + half_sz.x + 1,         pos.y), GHVec2(half_sz.x + 2, half_sz.y + 1), GHUIDir_Right, GH_COL32(0,0,0,alpha8));
    GHUI::RenderArrowPointingAt(draw_list, GHVec2(pos.x + half_sz.x,             pos.y), half_sz,                              GHUIDir_Right, GH_COL32(255,255,255,alpha8));
    GHUI::RenderArrowPointingAt(draw_list, GHVec2(pos.x + bar_w - half_sz.x - 1, pos.y), GHVec2(half_sz.x + 2, half_sz.y + 1), GHUIDir_Left,  GH_COL32(0,0,0,alpha8));
    GHUI::RenderArrowPointingAt(draw_list, GHVec2(pos.x + bar_w - half_sz.x,     pos.y), half_sz,                              GHUIDir_Left,  GH_COL32(255,255,255,alpha8));
}

// Note: ColorPicker4() only accesses 3 floats if GHUIColorEditFlags_NoAlpha flag is set.
// (In C++ the 'float col[4]' notation for a function argument is equivalent to 'float* col', we only specify a size to facilitate understanding of the code.)
// FIXME: we adjust the big color square height based on item width, which may cause a flickering feedback loop (if automatic height makes a vertical scrollbar appears, affecting automatic width..)
// FIXME: this is trying to be aware of style.Alpha but not fully correct. Also, the color wheel will have overlapping glitches with (style.Alpha < 1.0)
bool GHUI::ColorPicker4(const char* label, float col[4], GHUIColorEditFlags flags, const float* ref_col)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return false;

    GHDrawList* draw_list = form->DrawList;
    GHUIStyle& style = g.Style;
    GHUIIO& io = g.IO;

    const float width = CalcItemWidth();
    g.NextItemData.ClearFlags();

    PushID(label);
    const bool set_current_color_edit_id = (g.ColorEditCurrentID == 0);
    if (set_current_color_edit_id)
        g.ColorEditCurrentID = form->IDStack.back();
    BeginGroup();

    if (!(flags & GHUIColorEditFlags_NoSidePreview))
        flags |= GHUIColorEditFlags_NoSmallPreview;

    // Context menu: display and store options.
    if (!(flags & GHUIColorEditFlags_NoOptions))
        ColorPickerOptionsPopup(col, flags);

    // Read stored options
    if (!(flags & GHUIColorEditFlags_PickerMask_))
        flags |= ((g.ColorEditOptions & GHUIColorEditFlags_PickerMask_) ? g.ColorEditOptions : GHUIColorEditFlags_DefaultOptions_) & GHUIColorEditFlags_PickerMask_;
    if (!(flags & GHUIColorEditFlags_InputMask_))
        flags |= ((g.ColorEditOptions & GHUIColorEditFlags_InputMask_) ? g.ColorEditOptions : GHUIColorEditFlags_DefaultOptions_) & GHUIColorEditFlags_InputMask_;
    GH_ASSERT(GHIsPowerOfTwo(flags & GHUIColorEditFlags_PickerMask_)); // Check that only 1 is selected
    GH_ASSERT(GHIsPowerOfTwo(flags & GHUIColorEditFlags_InputMask_));  // Check that only 1 is selected
    if (!(flags & GHUIColorEditFlags_NoOptions))
        flags |= (g.ColorEditOptions & GHUIColorEditFlags_AlphaBar);

    // Setup
    int components = (flags & GHUIColorEditFlags_NoAlpha) ? 3 : 4;
    bool alpha_bar = (flags & GHUIColorEditFlags_AlphaBar) && !(flags & GHUIColorEditFlags_NoAlpha);
    GHVec2 picker_pos = form->DC.CursorPos;
    float square_sz = GetFrameHeight();
    float bars_width = square_sz; // Arbitrary smallish width of Hue/Alpha picking bars
    float sv_picker_size = GHMax(bars_width * 1, width - (alpha_bar ? 2 : 1) * (bars_width + style.ItemInnerSpacing.x)); // Saturation/Value picking box
    float bar0_pos_x = picker_pos.x + sv_picker_size + style.ItemInnerSpacing.x;
    float bar1_pos_x = bar0_pos_x + bars_width + style.ItemInnerSpacing.x;
    float bars_triangles_half_sz = GH_TRUNC(bars_width * 0.20f);

    float backup_initial_col[4];
    memcpy(backup_initial_col, col, components * sizeof(float));

    float wheel_thickness = sv_picker_size * 0.08f;
    float wheel_r_outer = sv_picker_size * 0.50f;
    float wheel_r_inner = wheel_r_outer - wheel_thickness;
    GHVec2 wheel_center(picker_pos.x + (sv_picker_size + bars_width)*0.5f, picker_pos.y + sv_picker_size * 0.5f);

    // Note: the triangle is displayed rotated with triangle_pa pointing to Hue, but most coordinates stays unrotated for logic.
    float triangle_r = wheel_r_inner - (int)(sv_picker_size * 0.027f);
    GHVec2 triangle_pa = GHVec2(triangle_r, 0.0f); // Hue point.
    GHVec2 triangle_pb = GHVec2(triangle_r * -0.5f, triangle_r * -0.866025f); // Black point.
    GHVec2 triangle_pc = GHVec2(triangle_r * -0.5f, triangle_r * +0.866025f); // White point.

    float H = col[0], S = col[1], V = col[2];
    float R = col[0], G = col[1], B = col[2];
    if (flags & GHUIColorEditFlags_InputRGB)
    {
        // Hue is lost when converting from grayscale rgb (saturation=0). Restore it.
        ColorConvertRGBtoHSV(R, G, B, H, S, V);
        ColorEditRestoreHS(col, &H, &S, &V);
    }
    else if (flags & GHUIColorEditFlags_InputHSV)
    {
        ColorConvertHSVtoRGB(H, S, V, R, G, B);
    }

    bool value_changed = false, value_changed_h = false, value_changed_sv = false;

    PushItemFlag(GHUIItemFlags_NoNav, true);
    if (flags & GHUIColorEditFlags_PickerHueWheel)
    {
        // Hue wheel + SV triangle logic
        InvisibleButton("hsv", GHVec2(sv_picker_size + style.ItemInnerSpacing.x + bars_width, sv_picker_size));
        if (IsItemActive())
        {
            GHVec2 initial_off = g.IO.MouseClickedPos[0] - wheel_center;
            GHVec2 current_off = g.IO.MousePos - wheel_center;
            float initial_dist2 = GHLengthSqr(initial_off);
            if (initial_dist2 >= (wheel_r_inner - 1) * (wheel_r_inner - 1) && initial_dist2 <= (wheel_r_outer + 1) * (wheel_r_outer + 1))
            {
                // Interactive with Hue wheel
                H = GHAtan2(current_off.y, current_off.x) / GH_PI * 0.5f;
                if (H < 0.0f)
                    H += 1.0f;
                value_changed = value_changed_h = true;
            }
            float cos_hue_angle = GHCos(-H * 2.0f * GH_PI);
            float sin_hue_angle = GHSin(-H * 2.0f * GH_PI);
            if (GHTriangleContainsPoint(triangle_pa, triangle_pb, triangle_pc, GHRotate(initial_off, cos_hue_angle, sin_hue_angle)))
            {
                // Interacting with SV triangle
                GHVec2 current_off_unrotated = GHRotate(current_off, cos_hue_angle, sin_hue_angle);
                if (!GHTriangleContainsPoint(triangle_pa, triangle_pb, triangle_pc, current_off_unrotated))
                    current_off_unrotated = GHTriangleClosestPoint(triangle_pa, triangle_pb, triangle_pc, current_off_unrotated);
                float uu, vv, ww;
                GHTriangleBarycentricCoords(triangle_pa, triangle_pb, triangle_pc, current_off_unrotated, uu, vv, ww);
                V = GHClamp(1.0f - vv, 0.0001f, 1.0f);
                S = GHClamp(uu / V, 0.0001f, 1.0f);
                value_changed = value_changed_sv = true;
            }
        }
        if (!(flags & GHUIColorEditFlags_NoOptions))
            OpenPopupOnItemClick("context", GHUIPopupFlags_MouseButtonRight);
    }
    else if (flags & GHUIColorEditFlags_PickerHueBar)
    {
        // SV rectangle logic
        InvisibleButton("sv", GHVec2(sv_picker_size, sv_picker_size));
        if (IsItemActive())
        {
            S = GHSaturate((io.MousePos.x - picker_pos.x) / (sv_picker_size - 1));
            V = 1.0f - GHSaturate((io.MousePos.y - picker_pos.y) / (sv_picker_size - 1));
            ColorEditRestoreH(col, &H); // Greatly reduces hue jitter and reset to 0 when hue == 255 and color is rapidly modified using SV square.
            value_changed = value_changed_sv = true;
        }
        if (!(flags & GHUIColorEditFlags_NoOptions))
            OpenPopupOnItemClick("context", GHUIPopupFlags_MouseButtonRight);

        // Hue bar logic
        SetCursorScreenPos(GHVec2(bar0_pos_x, picker_pos.y));
        InvisibleButton("hue", GHVec2(bars_width, sv_picker_size));
        if (IsItemActive())
        {
            H = GHSaturate((io.MousePos.y - picker_pos.y) / (sv_picker_size - 1));
            value_changed = value_changed_h = true;
        }
    }

    // Alpha bar logic
    if (alpha_bar)
    {
        SetCursorScreenPos(GHVec2(bar1_pos_x, picker_pos.y));
        InvisibleButton("alpha", GHVec2(bars_width, sv_picker_size));
        if (IsItemActive())
        {
            col[3] = 1.0f - GHSaturate((io.MousePos.y - picker_pos.y) / (sv_picker_size - 1));
            value_changed = true;
        }
    }
    PopItemFlag(); // GHUIItemFlags_NoNav

    if (!(flags & GHUIColorEditFlags_NoSidePreview))
    {
        SameLine(0, style.ItemInnerSpacing.x);
        BeginGroup();
    }

    if (!(flags & GHUIColorEditFlags_NoLabel))
    {
        const char* label_display_end = FindRenderedTextEnd(label);
        if (label != label_display_end)
        {
            if ((flags & GHUIColorEditFlags_NoSidePreview))
                SameLine(0, style.ItemInnerSpacing.x);
            TextEx(label, label_display_end);
        }
    }

    if (!(flags & GHUIColorEditFlags_NoSidePreview))
    {
        PushItemFlag(GHUIItemFlags_NoNavDefaultFocus, true);
        GHVec4 col_v4(col[0], col[1], col[2], (flags & GHUIColorEditFlags_NoAlpha) ? 1.0f : col[3]);
        if ((flags & GHUIColorEditFlags_NoLabel))
            Text("Current");

        GHUIColorEditFlags sub_flags_to_forward = GHUIColorEditFlags_InputMask_ | GHUIColorEditFlags_HDR | GHUIColorEditFlags_AlphaPreview | GHUIColorEditFlags_AlphaPreviewHalf | GHUIColorEditFlags_NoTooltip;
        ColorButton("##current", col_v4, (flags & sub_flags_to_forward), GHVec2(square_sz * 3, square_sz * 2));
        if (ref_col != NULL)
        {
            Text("Original");
            GHVec4 ref_col_v4(ref_col[0], ref_col[1], ref_col[2], (flags & GHUIColorEditFlags_NoAlpha) ? 1.0f : ref_col[3]);
            if (ColorButton("##original", ref_col_v4, (flags & sub_flags_to_forward), GHVec2(square_sz * 3, square_sz * 2)))
            {
                memcpy(col, ref_col, components * sizeof(float));
                value_changed = true;
            }
        }
        PopItemFlag();
        EndGroup();
    }

    // Convert back color to RGB
    if (value_changed_h || value_changed_sv)
    {
        if (flags & GHUIColorEditFlags_InputRGB)
        {
            ColorConvertHSVtoRGB(H, S, V, col[0], col[1], col[2]);
            g.ColorEditSavedHue = H;
            g.ColorEditSavedSat = S;
            g.ColorEditSavedID = g.ColorEditCurrentID;
            g.ColorEditSavedColor = ColorConvertFloat4ToU32(GHVec4(col[0], col[1], col[2], 0));
        }
        else if (flags & GHUIColorEditFlags_InputHSV)
        {
            col[0] = H;
            col[1] = S;
            col[2] = V;
        }
    }

    // R,G,B and H,S,V slider color editor
    bool value_changed_fix_hue_wrap = false;
    if ((flags & GHUIColorEditFlags_NoInputs) == 0)
    {
        PushItemWidth((alpha_bar ? bar1_pos_x : bar0_pos_x) + bars_width - picker_pos.x);
        GHUIColorEditFlags sub_flags_to_forward = GHUIColorEditFlags_DataTypeMask_ | GHUIColorEditFlags_InputMask_ | GHUIColorEditFlags_HDR | GHUIColorEditFlags_NoAlpha | GHUIColorEditFlags_NoOptions | GHUIColorEditFlags_NoTooltip | GHUIColorEditFlags_NoSmallPreview | GHUIColorEditFlags_AlphaPreview | GHUIColorEditFlags_AlphaPreviewHalf;
        GHUIColorEditFlags sub_flags = (flags & sub_flags_to_forward) | GHUIColorEditFlags_NoPicker;
        if (flags & GHUIColorEditFlags_DisplayRGB || (flags & GHUIColorEditFlags_DisplayMask_) == 0)
            if (ColorEdit4("##rgb", col, sub_flags | GHUIColorEditFlags_DisplayRGB))
            {
                // FIXME: Hackily differentiating using the DragInt (ActiveId != 0 && !ActiveIdAllowOverlap) vs. using the InputText or DropTarget.
                // For the later we don't want to run the hue-wrap canceling code. If you are well versed in HSV picker please provide your input! (See #2050)
                value_changed_fix_hue_wrap = (g.ActiveId != 0 && !g.ActiveIdAllowOverlap);
                value_changed = true;
            }
        if (flags & GHUIColorEditFlags_DisplayHSV || (flags & GHUIColorEditFlags_DisplayMask_) == 0)
            value_changed |= ColorEdit4("##hsv", col, sub_flags | GHUIColorEditFlags_DisplayHSV);
        if (flags & GHUIColorEditFlags_DisplayHex || (flags & GHUIColorEditFlags_DisplayMask_) == 0)
            value_changed |= ColorEdit4("##hex", col, sub_flags | GHUIColorEditFlags_DisplayHex);
        PopItemWidth();
    }

    // Try to cancel hue wrap (after ColorEdit4 call), if any
    if (value_changed_fix_hue_wrap && (flags & GHUIColorEditFlags_InputRGB))
    {
        float new_H, new_S, new_V;
        ColorConvertRGBtoHSV(col[0], col[1], col[2], new_H, new_S, new_V);
        if (new_H <= 0 && H > 0)
        {
            if (new_V <= 0 && V != new_V)
                ColorConvertHSVtoRGB(H, S, new_V <= 0 ? V * 0.5f : new_V, col[0], col[1], col[2]);
            else if (new_S <= 0)
                ColorConvertHSVtoRGB(H, new_S <= 0 ? S * 0.5f : new_S, new_V, col[0], col[1], col[2]);
        }
    }

    if (value_changed)
    {
        if (flags & GHUIColorEditFlags_InputRGB)
        {
            R = col[0];
            G = col[1];
            B = col[2];
            ColorConvertRGBtoHSV(R, G, B, H, S, V);
            ColorEditRestoreHS(col, &H, &S, &V);   // Fix local Hue as display below will use it immediately.
        }
        else if (flags & GHUIColorEditFlags_InputHSV)
        {
            H = col[0];
            S = col[1];
            V = col[2];
            ColorConvertHSVtoRGB(H, S, V, R, G, B);
        }
    }

    const int style_alpha8 = GH_F32_TO_INT8_SAT(style.Alpha);
    const GHU32 col_black = GH_COL32(0,0,0,style_alpha8);
    const GHU32 col_white = GH_COL32(255,255,255,style_alpha8);
    const GHU32 col_midgrey = GH_COL32(128,128,128,style_alpha8);
    const GHU32 col_hues[6 + 1] = { GH_COL32(255,0,0,style_alpha8), GH_COL32(255,255,0,style_alpha8), GH_COL32(0,255,0,style_alpha8), GH_COL32(0,255,255,style_alpha8), GH_COL32(0,0,255,style_alpha8), GH_COL32(255,0,255,style_alpha8), GH_COL32(255,0,0,style_alpha8) };

    GHVec4 hue_color_f(1, 1, 1, style.Alpha); ColorConvertHSVtoRGB(H, 1, 1, hue_color_f.x, hue_color_f.y, hue_color_f.z);
    GHU32 hue_color32 = ColorConvertFloat4ToU32(hue_color_f);
    GHU32 user_col32_striped_of_alpha = ColorConvertFloat4ToU32(GHVec4(R, G, B, style.Alpha)); // Important: this is still including the main rendering/style alpha!!

    GHVec2 sv_cursor_pos;

    if (flags & GHUIColorEditFlags_PickerHueWheel)
    {
        // Render Hue Wheel
        const float aeps = 0.5f / wheel_r_outer; // Half a pixel arc length in radians (2pi cancels out).
        const int segment_per_arc = GHMax(4, (int)wheel_r_outer / 12);
        for (int n = 0; n < 6; n++)
        {
            const float a0 = (n)     /6.0f * 2.0f * GH_PI - aeps;
            const float a1 = (n+1.0f)/6.0f * 2.0f * GH_PI + aeps;
            const int vert_start_idx = draw_list->VtxBuffer.Size;
            draw_list->PathArcTo(wheel_center, (wheel_r_inner + wheel_r_outer)*0.5f, a0, a1, segment_per_arc);
            draw_list->PathStroke(col_white, 0, wheel_thickness);
            const int vert_end_idx = draw_list->VtxBuffer.Size;

            // Paint colors over existing vertices
            GHVec2 gradient_p0(wheel_center.x + GHCos(a0) * wheel_r_inner, wheel_center.y + GHSin(a0) * wheel_r_inner);
            GHVec2 gradient_p1(wheel_center.x + GHCos(a1) * wheel_r_inner, wheel_center.y + GHSin(a1) * wheel_r_inner);
            ShadeVertsLinearColorGradientKeepAlpha(draw_list, vert_start_idx, vert_end_idx, gradient_p0, gradient_p1, col_hues[n], col_hues[n + 1]);
        }

        // Render Cursor + preview on Hue Wheel
        float cos_hue_angle = GHCos(H * 2.0f * GH_PI);
        float sin_hue_angle = GHSin(H * 2.0f * GH_PI);
        GHVec2 hue_cursor_pos(wheel_center.x + cos_hue_angle * (wheel_r_inner + wheel_r_outer) * 0.5f, wheel_center.y + sin_hue_angle * (wheel_r_inner + wheel_r_outer) * 0.5f);
        float hue_cursor_rad = value_changed_h ? wheel_thickness * 0.65f : wheel_thickness * 0.55f;
        int hue_cursor_segments = draw_list->_CalcCircleAutoSegmentCount(hue_cursor_rad); // Lock segment count so the +1 one matches others.
        draw_list->AddCircleFilled(hue_cursor_pos, hue_cursor_rad, hue_color32, hue_cursor_segments);
        draw_list->AddCircle(hue_cursor_pos, hue_cursor_rad + 1, col_midgrey, hue_cursor_segments);
        draw_list->AddCircle(hue_cursor_pos, hue_cursor_rad, col_white, hue_cursor_segments);

        // Render SV triangle (rotated according to hue)
        GHVec2 tra = wheel_center + GHRotate(triangle_pa, cos_hue_angle, sin_hue_angle);
        GHVec2 trb = wheel_center + GHRotate(triangle_pb, cos_hue_angle, sin_hue_angle);
        GHVec2 trc = wheel_center + GHRotate(triangle_pc, cos_hue_angle, sin_hue_angle);
        GHVec2 uv_white = GetFontTexUvWhitePixel();
        draw_list->PrimReserve(3, 3);
        draw_list->PrimVtx(tra, uv_white, hue_color32);
        draw_list->PrimVtx(trb, uv_white, col_black);
        draw_list->PrimVtx(trc, uv_white, col_white);
        draw_list->AddTriangle(tra, trb, trc, col_midgrey, 1.5f);
        sv_cursor_pos = GHLerp(GHLerp(trc, tra, GHSaturate(S)), trb, GHSaturate(1 - V));
    }
    else if (flags & GHUIColorEditFlags_PickerHueBar)
    {
        // Render SV Square
        draw_list->AddRectFilledMultiColor(picker_pos, picker_pos + GHVec2(sv_picker_size, sv_picker_size), col_white, hue_color32, hue_color32, col_white);
        draw_list->AddRectFilledMultiColor(picker_pos, picker_pos + GHVec2(sv_picker_size, sv_picker_size), 0, 0, col_black, col_black);
        RenderFrameBorder(picker_pos, picker_pos + GHVec2(sv_picker_size, sv_picker_size), 0.0f);
        sv_cursor_pos.x = GHClamp(GH_ROUND(picker_pos.x + GHSaturate(S)     * sv_picker_size), picker_pos.x + 2, picker_pos.x + sv_picker_size - 2); // Sneakily prevent the circle to stick out too much
        sv_cursor_pos.y = GHClamp(GH_ROUND(picker_pos.y + GHSaturate(1 - V) * sv_picker_size), picker_pos.y + 2, picker_pos.y + sv_picker_size - 2);

        // Render Hue Bar
        for (int i = 0; i < 6; ++i)
            draw_list->AddRectFilledMultiColor(GHVec2(bar0_pos_x, picker_pos.y + i * (sv_picker_size / 6)), GHVec2(bar0_pos_x + bars_width, picker_pos.y + (i + 1) * (sv_picker_size / 6)), col_hues[i], col_hues[i], col_hues[i + 1], col_hues[i + 1]);
        float bar0_line_y = GH_ROUND(picker_pos.y + H * sv_picker_size);
        RenderFrameBorder(GHVec2(bar0_pos_x, picker_pos.y), GHVec2(bar0_pos_x + bars_width, picker_pos.y + sv_picker_size), 0.0f);
        RenderArrowsForVerticalBar(draw_list, GHVec2(bar0_pos_x - 1, bar0_line_y), GHVec2(bars_triangles_half_sz + 1, bars_triangles_half_sz), bars_width + 2.0f, style.Alpha);
    }

    // Render cursor/preview circle (clamp S/V within 0..1 range because floating points colors may lead HSV values to be out of range)
    float sv_cursor_rad = value_changed_sv ? 10.0f : 6.0f;
    int sv_cursor_segments = draw_list->_CalcCircleAutoSegmentCount(sv_cursor_rad); // Lock segment count so the +1 one matches others.
    draw_list->AddCircleFilled(sv_cursor_pos, sv_cursor_rad, user_col32_striped_of_alpha, sv_cursor_segments);
    draw_list->AddCircle(sv_cursor_pos, sv_cursor_rad + 1, col_midgrey, sv_cursor_segments);
    draw_list->AddCircle(sv_cursor_pos, sv_cursor_rad, col_white, sv_cursor_segments);

    // Render alpha bar
    if (alpha_bar)
    {
        float alpha = GHSaturate(col[3]);
        GHRect bar1_bb(bar1_pos_x, picker_pos.y, bar1_pos_x + bars_width, picker_pos.y + sv_picker_size);
        RenderColorRectWithAlphaCheckerboard(draw_list, bar1_bb.Min, bar1_bb.Max, 0, bar1_bb.GetWidth() / 2.0f, GHVec2(0.0f, 0.0f));
        draw_list->AddRectFilledMultiColor(bar1_bb.Min, bar1_bb.Max, user_col32_striped_of_alpha, user_col32_striped_of_alpha, user_col32_striped_of_alpha & ~GH_COL32_A_MASK, user_col32_striped_of_alpha & ~GH_COL32_A_MASK);
        float bar1_line_y = GH_ROUND(picker_pos.y + (1.0f - alpha) * sv_picker_size);
        RenderFrameBorder(bar1_bb.Min, bar1_bb.Max, 0.0f);
        RenderArrowsForVerticalBar(draw_list, GHVec2(bar1_pos_x - 1, bar1_line_y), GHVec2(bars_triangles_half_sz + 1, bars_triangles_half_sz), bars_width + 2.0f, style.Alpha);
    }

    EndGroup();

    if (value_changed && memcmp(backup_initial_col, col, components * sizeof(float)) == 0)
        value_changed = false;
    if (value_changed && g.LastItemData.ID != 0) // In case of ID collision, the second EndGroup() won't catch g.ActiveId
        MarkItemEdited(g.LastItemData.ID);

    if (set_current_color_edit_id)
        g.ColorEditCurrentID = 0;
    PopID();

    return value_changed;
}

// A little color square. Return true when clicked.
// FIXME: May want to display/ignore the alpha component in the color display? Yet show it in the tooltip.
// 'desc_id' is not called 'label' because we don't display it next to the button, but only in the tooltip.
// Note that 'col' may be encoded in HSV if GHUIColorEditFlags_InputHSV is set.
bool GHUI::ColorButton(const char* desc_id, const GHVec4& col, GHUIColorEditFlags flags, const GHVec2& size_arg)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return false;

    GHUIContext& g = *GGHUI;
    const GHUIID id = form->GetID(desc_id);
    const float default_size = GetFrameHeight();
    const GHVec2 size(size_arg.x == 0.0f ? default_size : size_arg.x, size_arg.y == 0.0f ? default_size : size_arg.y);
    const GHRect bb(form->DC.CursorPos, form->DC.CursorPos + size);
    ItemSize(bb, (size.y >= default_size) ? g.Style.FramePadding.y : 0.0f);
    if (!ItemAdd(bb, id))
        return false;

    bool hovered, held;
    bool pressed = ButtonBehavior(bb, id, &hovered, &held);

    if (flags & GHUIColorEditFlags_NoAlpha)
        flags &= ~(GHUIColorEditFlags_AlphaPreview | GHUIColorEditFlags_AlphaPreviewHalf);

    GHVec4 col_rgb = col;
    if (flags & GHUIColorEditFlags_InputHSV)
        ColorConvertHSVtoRGB(col_rgb.x, col_rgb.y, col_rgb.z, col_rgb.x, col_rgb.y, col_rgb.z);

    GHVec4 col_rgb_without_alpha(col_rgb.x, col_rgb.y, col_rgb.z, 1.0f);
    float grid_step = GHMin(size.x, size.y) / 2.99f;
    float rounding = GHMin(g.Style.FrameRounding, grid_step * 0.5f);
    GHRect bb_inner = bb;
    float off = 0.0f;
    if ((flags & GHUIColorEditFlags_NoBorder) == 0)
    {
        off = -0.75f; // The border (using Col_FrameBg) tends to look off when color is near-opaque and rounding is enabled. This offset seemed like a good middle ground to reduce those artifacts.
        bb_inner.Expand(off);
    }
    if ((flags & GHUIColorEditFlags_AlphaPreviewHalf) && col_rgb.w < 1.0f)
    {
        float mid_x = GH_ROUND((bb_inner.Min.x + bb_inner.Max.x) * 0.5f);
        RenderColorRectWithAlphaCheckerboard(form->DrawList, GHVec2(bb_inner.Min.x + grid_step, bb_inner.Min.y), bb_inner.Max, GetColorU32(col_rgb), grid_step, GHVec2(-grid_step + off, off), rounding, GHDrawFlags_RoundCornersRight);
        form->DrawList->AddRectFilled(bb_inner.Min, GHVec2(mid_x, bb_inner.Max.y), GetColorU32(col_rgb_without_alpha), rounding, GHDrawFlags_RoundCornersLeft);
    }
    else
    {
        // Because GetColorU32() multiplies by the global style Alpha and we don't want to display a checkerboard if the source code had no alpha
        GHVec4 col_source = (flags & GHUIColorEditFlags_AlphaPreview) ? col_rgb : col_rgb_without_alpha;
        if (col_source.w < 1.0f)
            RenderColorRectWithAlphaCheckerboard(form->DrawList, bb_inner.Min, bb_inner.Max, GetColorU32(col_source), grid_step, GHVec2(off, off), rounding);
        else
            form->DrawList->AddRectFilled(bb_inner.Min, bb_inner.Max, GetColorU32(col_source), rounding);
    }
    RenderNavHighlight(bb, id);
    if ((flags & GHUIColorEditFlags_NoBorder) == 0)
    {
        if (g.Style.FrameBorderSize > 0.0f)
            RenderFrameBorder(bb.Min, bb.Max, rounding);
        else
            form->DrawList->AddRect(bb.Min, bb.Max, GetColorU32(GHUICol_FrameBg), rounding); // Color button are often in need of some sort of border
    }

    // Drag and Drop Source
    // NB: The ActiveId test is merely an optional micro-optimization, BeginDragDropSource() does the same test.
    if (g.ActiveId == id && !(flags & GHUIColorEditFlags_NoDragDrop) && BeginDragDropSource())
    {
        if (flags & GHUIColorEditFlags_NoAlpha)
            SetDragDropPayload(GHUI_PAYLOAD_TYPE_COLOR_3F, &col_rgb, sizeof(float) * 3, GHUICond_Once);
        else
            SetDragDropPayload(GHUI_PAYLOAD_TYPE_COLOR_4F, &col_rgb, sizeof(float) * 4, GHUICond_Once);
        ColorButton(desc_id, col, flags);
        SameLine();
        TextEx("Color");
        EndDragDropSource();
    }

    // Tooltip
    if (!(flags & GHUIColorEditFlags_NoTooltip) && hovered && IsItemHovered(GHUIHoveredFlags_ForTooltip))
        ColorTooltip(desc_id, &col.x, flags & (GHUIColorEditFlags_InputMask_ | GHUIColorEditFlags_NoAlpha | GHUIColorEditFlags_AlphaPreview | GHUIColorEditFlags_AlphaPreviewHalf));

    return pressed;
}

// Initialize/override default color options
void GHUI::SetColorEditOptions(GHUIColorEditFlags flags)
{
    GHUIContext& g = *GGHUI;
    if ((flags & GHUIColorEditFlags_DisplayMask_) == 0)
        flags |= GHUIColorEditFlags_DefaultOptions_ & GHUIColorEditFlags_DisplayMask_;
    if ((flags & GHUIColorEditFlags_DataTypeMask_) == 0)
        flags |= GHUIColorEditFlags_DefaultOptions_ & GHUIColorEditFlags_DataTypeMask_;
    if ((flags & GHUIColorEditFlags_PickerMask_) == 0)
        flags |= GHUIColorEditFlags_DefaultOptions_ & GHUIColorEditFlags_PickerMask_;
    if ((flags & GHUIColorEditFlags_InputMask_) == 0)
        flags |= GHUIColorEditFlags_DefaultOptions_ & GHUIColorEditFlags_InputMask_;
    GH_ASSERT(GHIsPowerOfTwo(flags & GHUIColorEditFlags_DisplayMask_));    // Check only 1 option is selected
    GH_ASSERT(GHIsPowerOfTwo(flags & GHUIColorEditFlags_DataTypeMask_));   // Check only 1 option is selected
    GH_ASSERT(GHIsPowerOfTwo(flags & GHUIColorEditFlags_PickerMask_));     // Check only 1 option is selected
    GH_ASSERT(GHIsPowerOfTwo(flags & GHUIColorEditFlags_InputMask_));      // Check only 1 option is selected
    g.ColorEditOptions = flags;
}

// Note: only access 3 floats if GHUIColorEditFlags_NoAlpha flag is set.
void GHUI::ColorTooltip(const char* text, const float* col, GHUIColorEditFlags flags)
{
    GHUIContext& g = *GGHUI;

    if (!BeginTooltipEx(GHUITooltipFlags_OverridePrevious, GHUIFormFlags_None))
        return;
    const char* text_end = text ? FindRenderedTextEnd(text, NULL) : text;
    if (text_end > text)
    {
        TextEx(text, text_end);
        Separator();
    }

    GHVec2 sz(g.FontSize * 3 + g.Style.FramePadding.y * 2, g.FontSize * 3 + g.Style.FramePadding.y * 2);
    GHVec4 cf(col[0], col[1], col[2], (flags & GHUIColorEditFlags_NoAlpha) ? 1.0f : col[3]);
    int cr = GH_F32_TO_INT8_SAT(col[0]), cg = GH_F32_TO_INT8_SAT(col[1]), cb = GH_F32_TO_INT8_SAT(col[2]), ca = (flags & GHUIColorEditFlags_NoAlpha) ? 255 : GH_F32_TO_INT8_SAT(col[3]);
    ColorButton("##preview", cf, (flags & (GHUIColorEditFlags_InputMask_ | GHUIColorEditFlags_NoAlpha | GHUIColorEditFlags_AlphaPreview | GHUIColorEditFlags_AlphaPreviewHalf)) | GHUIColorEditFlags_NoTooltip, sz);
    SameLine();
    if ((flags & GHUIColorEditFlags_InputRGB) || !(flags & GHUIColorEditFlags_InputMask_))
    {
        if (flags & GHUIColorEditFlags_NoAlpha)
            Text("#%02X%02X%02X\nR: %d, G: %d, B: %d\n(%.3f, %.3f, %.3f)", cr, cg, cb, cr, cg, cb, col[0], col[1], col[2]);
        else
            Text("#%02X%02X%02X%02X\nR:%d, G:%d, B:%d, A:%d\n(%.3f, %.3f, %.3f, %.3f)", cr, cg, cb, ca, cr, cg, cb, ca, col[0], col[1], col[2], col[3]);
    }
    else if (flags & GHUIColorEditFlags_InputHSV)
    {
        if (flags & GHUIColorEditFlags_NoAlpha)
            Text("H: %.3f, S: %.3f, V: %.3f", col[0], col[1], col[2]);
        else
            Text("H: %.3f, S: %.3f, V: %.3f, A: %.3f", col[0], col[1], col[2], col[3]);
    }
    EndTooltip();
}

void GHUI::ColorEditOptionsPopup(const float* col, GHUIColorEditFlags flags)
{
    bool allow_opt_inputs = !(flags & GHUIColorEditFlags_DisplayMask_);
    bool allow_opt_datatype = !(flags & GHUIColorEditFlags_DataTypeMask_);
    if ((!allow_opt_inputs && !allow_opt_datatype) || !BeginPopup("context"))
        return;
    GHUIContext& g = *GGHUI;
    g.LockMarkEdited++;
    GHUIColorEditFlags opts = g.ColorEditOptions;
    if (allow_opt_inputs)
    {
        if (RadioButton("RGB", (opts & GHUIColorEditFlags_DisplayRGB) != 0)) opts = (opts & ~GHUIColorEditFlags_DisplayMask_) | GHUIColorEditFlags_DisplayRGB;
        if (RadioButton("HSV", (opts & GHUIColorEditFlags_DisplayHSV) != 0)) opts = (opts & ~GHUIColorEditFlags_DisplayMask_) | GHUIColorEditFlags_DisplayHSV;
        if (RadioButton("Hex", (opts & GHUIColorEditFlags_DisplayHex) != 0)) opts = (opts & ~GHUIColorEditFlags_DisplayMask_) | GHUIColorEditFlags_DisplayHex;
    }
    if (allow_opt_datatype)
    {
        if (allow_opt_inputs) Separator();
        if (RadioButton("0..255",     (opts & GHUIColorEditFlags_Uint8) != 0)) opts = (opts & ~GHUIColorEditFlags_DataTypeMask_) | GHUIColorEditFlags_Uint8;
        if (RadioButton("0.00..1.00", (opts & GHUIColorEditFlags_Float) != 0)) opts = (opts & ~GHUIColorEditFlags_DataTypeMask_) | GHUIColorEditFlags_Float;
    }

    if (allow_opt_inputs || allow_opt_datatype)
        Separator();
    if (Button("Copy as..", GHVec2(-1, 0)))
        OpenPopup("Copy");
    if (BeginPopup("Copy"))
    {
        int cr = GH_F32_TO_INT8_SAT(col[0]), cg = GH_F32_TO_INT8_SAT(col[1]), cb = GH_F32_TO_INT8_SAT(col[2]), ca = (flags & GHUIColorEditFlags_NoAlpha) ? 255 : GH_F32_TO_INT8_SAT(col[3]);
        char buf[64];
        GHFormatString(buf, GH_ARRAYSIZE(buf), "(%.3ff, %.3ff, %.3ff, %.3ff)", col[0], col[1], col[2], (flags & GHUIColorEditFlags_NoAlpha) ? 1.0f : col[3]);
        if (Selectable(buf))
            SetClipboardText(buf);
        GHFormatString(buf, GH_ARRAYSIZE(buf), "(%d,%d,%d,%d)", cr, cg, cb, ca);
        if (Selectable(buf))
            SetClipboardText(buf);
        GHFormatString(buf, GH_ARRAYSIZE(buf), "#%02X%02X%02X", cr, cg, cb);
        if (Selectable(buf))
            SetClipboardText(buf);
        if (!(flags & GHUIColorEditFlags_NoAlpha))
        {
            GHFormatString(buf, GH_ARRAYSIZE(buf), "#%02X%02X%02X%02X", cr, cg, cb, ca);
            if (Selectable(buf))
                SetClipboardText(buf);
        }
        EndPopup();
    }

    g.ColorEditOptions = opts;
    EndPopup();
    g.LockMarkEdited--;
}

void GHUI::ColorPickerOptionsPopup(const float* ref_col, GHUIColorEditFlags flags)
{
    bool allow_opt_picker = !(flags & GHUIColorEditFlags_PickerMask_);
    bool allow_opt_alpha_bar = !(flags & GHUIColorEditFlags_NoAlpha) && !(flags & GHUIColorEditFlags_AlphaBar);
    if ((!allow_opt_picker && !allow_opt_alpha_bar) || !BeginPopup("context"))
        return;
    GHUIContext& g = *GGHUI;
    g.LockMarkEdited++;
    if (allow_opt_picker)
    {
        GHVec2 picker_size(g.FontSize * 8, GHMax(g.FontSize * 8 - (GetFrameHeight() + g.Style.ItemInnerSpacing.x), 1.0f)); // FIXME: Picker size copied from main picker function
        PushItemWidth(picker_size.x);
        for (int picker_type = 0; picker_type < 2; picker_type++)
        {
            // Draw small/thumbnail version of each picker type (over an invisible button for selection)
            if (picker_type > 0) Separator();
            PushID(picker_type);
            GHUIColorEditFlags picker_flags = GHUIColorEditFlags_NoInputs | GHUIColorEditFlags_NoOptions | GHUIColorEditFlags_NoLabel | GHUIColorEditFlags_NoSidePreview | (flags & GHUIColorEditFlags_NoAlpha);
            if (picker_type == 0) picker_flags |= GHUIColorEditFlags_PickerHueBar;
            if (picker_type == 1) picker_flags |= GHUIColorEditFlags_PickerHueWheel;
            GHVec2 backup_pos = GetCursorScreenPos();
            if (Selectable("##selectable", false, 0, picker_size)) // By default, Selectable() is closing popup
                g.ColorEditOptions = (g.ColorEditOptions & ~GHUIColorEditFlags_PickerMask_) | (picker_flags & GHUIColorEditFlags_PickerMask_);
            SetCursorScreenPos(backup_pos);
            GHVec4 previewing_ref_col;
            memcpy(&previewing_ref_col, ref_col, sizeof(float) * ((picker_flags & GHUIColorEditFlags_NoAlpha) ? 3 : 4));
            ColorPicker4("##previewing_picker", &previewing_ref_col.x, picker_flags);
            PopID();
        }
        PopItemWidth();
    }
    if (allow_opt_alpha_bar)
    {
        if (allow_opt_picker) Separator();
        CheckboxFlags("Alpha Bar", &g.ColorEditOptions, GHUIColorEditFlags_AlphaBar);
    }
    EndPopup();
    g.LockMarkEdited--;
}

//-------------------------------------------------------------------------
// [SECTION] Widgets: TreeNode, CollapsingHeader, etc.
//-------------------------------------------------------------------------
// - TreeNode()
// - TreeNodeV()
// - TreeNodeEx()
// - TreeNodeExV()
// - TreeNodeBehavior() [Internal]
// - TreePush()
// - TreePop()
// - GetTreeNodeToLabelSpacing()
// - SetNextItemOpen()
// - CollapsingHeader()
//-------------------------------------------------------------------------

bool GHUI::TreeNode(const char* str_id, const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    bool is_open = TreeNodeExV(str_id, 0, fmt, args);
    va_end(args);
    return is_open;
}

bool GHUI::TreeNode(const void* ptr_id, const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    bool is_open = TreeNodeExV(ptr_id, 0, fmt, args);
    va_end(args);
    return is_open;
}

bool GHUI::TreeNode(const char* label)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return false;
    return TreeNodeBehavior(form->GetID(label), 0, label, NULL);
}

bool GHUI::TreeNodeV(const char* str_id, const char* fmt, va_list args)
{
    return TreeNodeExV(str_id, 0, fmt, args);
}

bool GHUI::TreeNodeV(const void* ptr_id, const char* fmt, va_list args)
{
    return TreeNodeExV(ptr_id, 0, fmt, args);
}

bool GHUI::TreeNodeEx(const char* label, GHUITreeNodeFlags flags)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return false;

    return TreeNodeBehavior(form->GetID(label), flags, label, NULL);
}

bool GHUI::TreeNodeEx(const char* str_id, GHUITreeNodeFlags flags, const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    bool is_open = TreeNodeExV(str_id, flags, fmt, args);
    va_end(args);
    return is_open;
}

bool GHUI::TreeNodeEx(const void* ptr_id, GHUITreeNodeFlags flags, const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    bool is_open = TreeNodeExV(ptr_id, flags, fmt, args);
    va_end(args);
    return is_open;
}

bool GHUI::TreeNodeExV(const char* str_id, GHUITreeNodeFlags flags, const char* fmt, va_list args)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return false;

    const char* label, *label_end;
    GHFormatStringToTempBufferV(&label, &label_end, fmt, args);
    return TreeNodeBehavior(form->GetID(str_id), flags, label, label_end);
}

bool GHUI::TreeNodeExV(const void* ptr_id, GHUITreeNodeFlags flags, const char* fmt, va_list args)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return false;

    const char* label, *label_end;
    GHFormatStringToTempBufferV(&label, &label_end, fmt, args);
    return TreeNodeBehavior(form->GetID(ptr_id), flags, label, label_end);
}

void GHUI::TreeNodeSetOpen(GHUIID id, bool open)
{
    GHUIContext& g = *GGHUI;
    GHUIStorage* storage = g.CurrentForm->DC.StateStorage;
    storage->SetInt(id, open ? 1 : 0);
}

bool GHUI::TreeNodeUpdateNextOpen(GHUIID id, GHUITreeNodeFlags flags)
{
    if (flags & GHUITreeNodeFlags_Leaf)
        return true;

    // We only write to the tree storage if the user clicks (or explicitly use the SetNextItemOpen function)
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    GHUIStorage* storage = form->DC.StateStorage;

    bool is_open;
    if (g.NextItemData.Flags & GHUINextItemDataFlags_HasOpen)
    {
        if (g.NextItemData.OpenCond & GHUICond_Always)
        {
            is_open = g.NextItemData.OpenVal;
            TreeNodeSetOpen(id, is_open);
        }
        else
        {
            // We treat GHUICond_Once and GHUICond_FirstUseEver the same because tree node state are not saved persistently.
            const int stored_value = storage->GetInt(id, -1);
            if (stored_value == -1)
            {
                is_open = g.NextItemData.OpenVal;
                TreeNodeSetOpen(id, is_open);
            }
            else
            {
                is_open = stored_value != 0;
            }
        }
    }
    else
    {
        is_open = storage->GetInt(id, (flags & GHUITreeNodeFlags_DefaultOpen) ? 1 : 0) != 0;
    }

    // When logging is enabled, we automatically expand tree nodes (but *NOT* collapsing headers.. seems like sensible behavior).
    // NB- If we are above max depth we still allow manually opened nodes to be logged.
    if (g.LogEnabled && !(flags & GHUITreeNodeFlags_NoAutoOpenOnLog) && (form->DC.TreeDepth - g.LogDepthRef) < g.LogDepthToExpand)
        is_open = true;

    return is_open;
}

bool GHUI::TreeNodeBehavior(GHUIID id, GHUITreeNodeFlags flags, const char* label, const char* label_end)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return false;

    GHUIContext& g = *GGHUI;
    const GHUIStyle& style = g.Style;
    const bool display_frame = (flags & GHUITreeNodeFlags_Framed) != 0;
    const GHVec2 padding = (display_frame || (flags & GHUITreeNodeFlags_FramePadding)) ? style.FramePadding : GHVec2(style.FramePadding.x, GHMin(form->DC.CurrLineTextBaseOffset, style.FramePadding.y));

    if (!label_end)
        label_end = FindRenderedTextEnd(label);
    const GHVec2 label_size = CalcTextSize(label, label_end, false);

    // We vertically grow up to current line height up the typical widget height.
    const float frame_height = GHMax(GHMin(form->DC.CurrLineSize.y, g.FontSize + style.FramePadding.y * 2), label_size.y + padding.y * 2);
    const bool span_all_columns = (flags & GHUITreeNodeFlags_SpanAllColumns) != 0 && (g.CurrentTable != NULL);
    GHRect frame_bb;
    frame_bb.Min.x = span_all_columns ? form->ParentWorkRect.Min.x : (flags & GHUITreeNodeFlags_SpanFullWidth) ? form->WorkRect.Min.x : form->DC.CursorPos.x;
    frame_bb.Min.y = form->DC.CursorPos.y;
    frame_bb.Max.x = span_all_columns ? form->ParentWorkRect.Max.x : form->WorkRect.Max.x;
    frame_bb.Max.y = form->DC.CursorPos.y + frame_height;
    if (display_frame)
    {
        // Framed header expand a little outside the default padding, to the edge of InnerClipRect
        // (FIXME: May remove this at some point and make InnerClipRect align with FormPadding.x instead of FormPadding.x*0.5f)
        frame_bb.Min.x -= GH_TRUNC(form->FormPadding.x * 0.5f - 1.0f);
        frame_bb.Max.x += GH_TRUNC(form->FormPadding.x * 0.5f);
    }

    const float text_offset_x = g.FontSize + (display_frame ? padding.x * 3 : padding.x * 2);           // Collapsing arrow width + Spacing
    const float text_offset_y = GHMax(padding.y, form->DC.CurrLineTextBaseOffset);                    // Latch before ItemSize changes it
    const float text_width = g.FontSize + (label_size.x > 0.0f ? label_size.x + padding.x * 2 : 0.0f);  // Include collapsing
    GHVec2 text_pos(form->DC.CursorPos.x + text_offset_x, form->DC.CursorPos.y + text_offset_y);
    ItemSize(GHVec2(text_width, frame_height), padding.y);

    // For regular tree nodes, we arbitrary allow to click past 2 worth of ItemSpacing
    GHRect interact_bb = frame_bb;
    if (!display_frame && (flags & (GHUITreeNodeFlags_SpanAvailWidth | GHUITreeNodeFlags_SpanFullWidth | GHUITreeNodeFlags_SpanAllColumns)) == 0)
        interact_bb.Max.x = frame_bb.Min.x + text_width + style.ItemSpacing.x * 2.0f;

    // Modify ClipRect for the ItemAdd(), faster than doing a PushColumnsBackground/PushTableBackgroundChannel for every Selectable..
    const float backup_clip_rect_min_x = form->ClipRect.Min.x;
    const float backup_clip_rect_max_x = form->ClipRect.Max.x;
    if (span_all_columns)
    {
        form->ClipRect.Min.x = form->ParentWorkRect.Min.x;
        form->ClipRect.Max.x = form->ParentWorkRect.Max.x;
    }

    // Compute open and multi-select states before ItemAdd() as it clear NextItem data.
    bool is_open = TreeNodeUpdateNextOpen(id, flags);
    bool item_add = ItemAdd(interact_bb, id);
    g.LastItemData.StatusFlags |= GHUIItemStatusFlags_HasDisplayRect;
    g.LastItemData.DisplayRect = frame_bb;

    if (span_all_columns)
    {
        form->ClipRect.Min.x = backup_clip_rect_min_x;
        form->ClipRect.Max.x = backup_clip_rect_max_x;
    }

    // If a NavLeft request is happening and GHUITreeNodeFlags_NavLeftJumpsBackHere enabled:
    // Store data for the current depth to allow returning to this node from any child item.
    // For this purpose we essentially compare if g.NavIdIsAlive went from 0 to 1 between TreeNode() and TreePop().
    // It will become tempting to enable GHUITreeNodeFlags_NavLeftJumpsBackHere by default or move it to GHUIStyle.
    // Currently only supports 32 level deep and we are fine with (1 << Depth) overflowing into a zero, easy to increase.
    if (is_open && !g.NavIdIsAlive && (flags & GHUITreeNodeFlags_NavLeftJumpsBackHere) && !(flags & GHUITreeNodeFlags_NoTreePushOnOpen))
        if (g.NavMoveDir == GHUIDir_Left && g.NavForm == form && NavMoveRequestButNoResultYet())
        {
            g.NavTreeNodeStack.resize(g.NavTreeNodeStack.Size + 1);
            GHUINavTreeNodeData* nav_tree_node_data = &g.NavTreeNodeStack.back();
            nav_tree_node_data->ID = id;
            nav_tree_node_data->InFlags = g.LastItemData.InFlags;
            nav_tree_node_data->NavRect = g.LastItemData.NavRect;
            form->DC.TreeJumpToParentOnPopMask |= (1 << form->DC.TreeDepth);
        }

    const bool is_leaf = (flags & GHUITreeNodeFlags_Leaf) != 0;
    if (!item_add)
    {
        if (is_open && !(flags & GHUITreeNodeFlags_NoTreePushOnOpen))
            TreePushOverrideID(id);
        GHUI_TEST_ENGINE_ITEM_INFO(g.LastItemData.ID, label, g.LastItemData.StatusFlags | (is_leaf ? 0 : GHUIItemStatusFlags_Openable) | (is_open ? GHUIItemStatusFlags_Opened : 0));
        return is_open;
    }

    if (span_all_columns)
    {
        TablePushBackgroundChannel();
        g.LastItemData.StatusFlags |= GHUIItemStatusFlags_HasClipRect;
        g.LastItemData.ClipRect = form->ClipRect;
    }

    GHUIButtonFlags button_flags = GHUITreeNodeFlags_None;
    if ((flags & GHUITreeNodeFlags_AllowOverlap) || (g.LastItemData.InFlags & GHUIItemFlags_AllowOverlap))
        button_flags |= GHUIButtonFlags_AllowOverlap;
    if (!is_leaf)
        button_flags |= GHUIButtonFlags_PressedOnDragDropHold;

    // We allow clicking on the arrow section with keyboard modifiers held, in order to easily
    // allow browsing a tree while preserving selection with code implementing multi-selection patterns.
    // When clicking on the rest of the tree node we always disallow keyboard modifiers.
    const float arrow_hit_x1 = (text_pos.x - text_offset_x) - style.TouchExtraPadding.x;
    const float arrow_hit_x2 = (text_pos.x - text_offset_x) + (g.FontSize + padding.x * 2.0f) + style.TouchExtraPadding.x;
    const bool is_mouse_x_over_arrow = (g.IO.MousePos.x >= arrow_hit_x1 && g.IO.MousePos.x < arrow_hit_x2);
    if (form != g.HoveredForm || !is_mouse_x_over_arrow)
        button_flags |= GHUIButtonFlags_NoKeyModifiers;

    // Open behaviors can be altered with the _OpenOnArrow and _OnOnDoubleClick flags.
    // Some alteration have subtle effects (e.g. toggle on MouseUp vs MouseDown events) due to requirements for multi-selection and drag and drop support.
    // - Single-click on label = Toggle on MouseUp (default, when _OpenOnArrow=0)
    // - Single-click on arrow = Toggle on MouseDown (when _OpenOnArrow=0)
    // - Single-click on arrow = Toggle on MouseDown (when _OpenOnArrow=1)
    // - Double-click on label = Toggle on MouseDoubleClick (when _OpenOnDoubleClick=1)
    // - Double-click on arrow = Toggle on MouseDoubleClick (when _OpenOnDoubleClick=1 and _OpenOnArrow=0)
    // It is rather standard that arrow click react on Down rather than Up.
    // We set GHUIButtonFlags_PressedOnClickRelease on OpenOnDoubleClick because we want the item to be active on the initial MouseDown in order for drag and drop to work.
    if (is_mouse_x_over_arrow)
        button_flags |= GHUIButtonFlags_PressedOnClick;
    else if (flags & GHUITreeNodeFlags_OpenOnDoubleClick)
        button_flags |= GHUIButtonFlags_PressedOnClickRelease | GHUIButtonFlags_PressedOnDoubleClick;
    else
        button_flags |= GHUIButtonFlags_PressedOnClickRelease;

    bool selected = (flags & GHUITreeNodeFlags_Selected) != 0;
    const bool was_selected = selected;

    bool hovered, held;
    bool pressed = ButtonBehavior(interact_bb, id, &hovered, &held, button_flags);
    bool toggled = false;
    if (!is_leaf)
    {
        if (pressed && g.DragDropHoldJustPressedId != id)
        {
            if ((flags & (GHUITreeNodeFlags_OpenOnArrow | GHUITreeNodeFlags_OpenOnDoubleClick)) == 0 || (g.NavActivateId == id))
                toggled = true;
            if (flags & GHUITreeNodeFlags_OpenOnArrow)
                toggled |= is_mouse_x_over_arrow && !g.NavDisableMouseHover; // Lightweight equivalent of IsMouseHoveringRect() since ButtonBehavior() already did the job
            if ((flags & GHUITreeNodeFlags_OpenOnDoubleClick) && g.IO.MouseClickedCount[0] == 2)
                toggled = true;
        }
        else if (pressed && g.DragDropHoldJustPressedId == id)
        {
            GH_ASSERT(button_flags & GHUIButtonFlags_PressedOnDragDropHold);
            if (!is_open) // When using Drag and Drop "hold to open" we keep the node highlighted after opening, but never close it again.
                toggled = true;
        }

        if (g.NavId == id && g.NavMoveDir == GHUIDir_Left && is_open)
        {
            toggled = true;
            NavClearPreferredPosForAxis(GHUIAxis_X);
            NavMoveRequestCancel();
        }
        if (g.NavId == id && g.NavMoveDir == GHUIDir_Right && !is_open) // If there's something upcoming on the line we may want to give it the priority?
        {
            toggled = true;
            NavClearPreferredPosForAxis(GHUIAxis_X);
            NavMoveRequestCancel();
        }

        if (toggled)
        {
            is_open = !is_open;
            form->DC.StateStorage->SetInt(id, is_open);
            g.LastItemData.StatusFlags |= GHUIItemStatusFlags_ToggledOpen;
        }
    }

    // In this branch, TreeNodeBehavior() cannot toggle the selection so this will never trigger.
    if (selected != was_selected) //-V547
        g.LastItemData.StatusFlags |= GHUIItemStatusFlags_ToggledSelection;

    // Render
    const GHU32 text_col = GetColorU32(GHUICol_Text);
    GHUINavHighlightFlags nav_highlight_flags = GHUINavHighlightFlags_TypeThin;
    if (display_frame)
    {
        // Framed type
        const GHU32 bg_col = GetColorU32((held && hovered) ? GHUICol_HeaderActive : hovered ? GHUICol_HeaderHovered : GHUICol_Header);
        RenderFrame(frame_bb.Min, frame_bb.Max, bg_col, true, style.FrameRounding);
        RenderNavHighlight(frame_bb, id, nav_highlight_flags);
        if (flags & GHUITreeNodeFlags_Bullet)
            RenderBullet(form->DrawList, GHVec2(text_pos.x - text_offset_x * 0.60f, text_pos.y + g.FontSize * 0.5f), text_col);
        else if (!is_leaf)
            RenderArrow(form->DrawList, GHVec2(text_pos.x - text_offset_x + padding.x, text_pos.y), text_col, is_open ? ((flags & GHUITreeNodeFlags_UpsideDownArrow) ? GHUIDir_Up : GHUIDir_Down) : GHUIDir_Right, 1.0f);
        else // Leaf without bullet, left-adjusted text
            text_pos.x -= text_offset_x -padding.x;
        if (flags & GHUITreeNodeFlags_ClipLabelForTrailingButton)
            frame_bb.Max.x -= g.FontSize + style.FramePadding.x;

        if (g.LogEnabled)
            LogSetNextTextDecoration("###", "###");
    }
    else
    {
        // Unframed typed for tree nodes
        if (hovered || selected)
        {
            const GHU32 bg_col = GetColorU32((held && hovered) ? GHUICol_HeaderActive : hovered ? GHUICol_HeaderHovered : GHUICol_Header);
            RenderFrame(frame_bb.Min, frame_bb.Max, bg_col, false);
        }
        RenderNavHighlight(frame_bb, id, nav_highlight_flags);
        if (flags & GHUITreeNodeFlags_Bullet)
            RenderBullet(form->DrawList, GHVec2(text_pos.x - text_offset_x * 0.5f, text_pos.y + g.FontSize * 0.5f), text_col);
        else if (!is_leaf)
            RenderArrow(form->DrawList, GHVec2(text_pos.x - text_offset_x + padding.x, text_pos.y + g.FontSize * 0.15f), text_col, is_open ? ((flags & GHUITreeNodeFlags_UpsideDownArrow) ? GHUIDir_Up : GHUIDir_Down) : GHUIDir_Right, 0.70f);
        if (g.LogEnabled)
            LogSetNextTextDecoration(">", NULL);
    }

    if (span_all_columns)
        TablePopBackgroundChannel();

    // Label
    if (display_frame)
        RenderTextClipped(text_pos, frame_bb.Max, label, label_end, &label_size);
    else
        RenderText(text_pos, label, label_end, false);

    if (is_open && !(flags & GHUITreeNodeFlags_NoTreePushOnOpen))
        TreePushOverrideID(id);
    GHUI_TEST_ENGINE_ITEM_INFO(id, label, g.LastItemData.StatusFlags | (is_leaf ? 0 : GHUIItemStatusFlags_Openable) | (is_open ? GHUIItemStatusFlags_Opened : 0));
    return is_open;
}

void GHUI::TreePush(const char* str_id)
{
    GHUIForm* form = GetCurrentForm();
    Indent();
    form->DC.TreeDepth++;
    PushID(str_id);
}

void GHUI::TreePush(const void* ptr_id)
{
    GHUIForm* form = GetCurrentForm();
    Indent();
    form->DC.TreeDepth++;
    PushID(ptr_id);
}

void GHUI::TreePushOverrideID(GHUIID id)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    Indent();
    form->DC.TreeDepth++;
    PushOverrideID(id);
}

void GHUI::TreePop()
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    Unindent();

    form->DC.TreeDepth--;
    GHU32 tree_depth_mask = (1 << form->DC.TreeDepth);

    // Handle Left arrow to move to parent tree node (when GHUITreeNodeFlags_NavLeftJumpsBackHere is enabled)
    if (form->DC.TreeJumpToParentOnPopMask & tree_depth_mask) // Only set during request
    {
        GHUINavTreeNodeData* nav_tree_node_data = &g.NavTreeNodeStack.back();
        GH_ASSERT(nav_tree_node_data->ID == form->IDStack.back());
        if (g.NavIdIsAlive && g.NavMoveDir == GHUIDir_Left && g.NavForm == form && NavMoveRequestButNoResultYet())
            NavMoveRequestResolveWithPastTreeNode(&g.NavMoveResultLocal, nav_tree_node_data);
        g.NavTreeNodeStack.pop_back();
    }
    form->DC.TreeJumpToParentOnPopMask &= tree_depth_mask - 1;

    GH_ASSERT(form->IDStack.Size > 1); // There should always be 1 element in the IDStack (pushed during form creation). If this triggers you called TreePop/PopID too much.
    PopID();
}

// Horizontal distance preceding label when using TreeNode() or Bullet()
float GHUI::GetTreeNodeToLabelSpacing()
{
    GHUIContext& g = *GGHUI;
    return g.FontSize + (g.Style.FramePadding.x * 2.0f);
}

// Set next TreeNode/CollapsingHeader open state.
void GHUI::SetNextItemOpen(bool is_open, GHUICond cond)
{
    GHUIContext& g = *GGHUI;
    if (g.CurrentForm->SkipItems)
        return;
    g.NextItemData.Flags |= GHUINextItemDataFlags_HasOpen;
    g.NextItemData.OpenVal = is_open;
    g.NextItemData.OpenCond = cond ? cond : GHUICond_Always;
}

// CollapsingHeader returns true when opened but do not indent nor push into the ID stack (because of the GHUITreeNodeFlags_NoTreePushOnOpen flag).
// This is basically the same as calling TreeNodeEx(label, GHUITreeNodeFlags_CollapsingHeader). You can remove the _NoTreePushOnOpen flag if you want behavior closer to normal TreeNode().
bool GHUI::CollapsingHeader(const char* label, GHUITreeNodeFlags flags)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return false;

    return TreeNodeBehavior(form->GetID(label), flags | GHUITreeNodeFlags_CollapsingHeader, label);
}

// p_visible == NULL                        : regular collapsing header
// p_visible != NULL && *p_visible == true  : show a small close button on the corner of the header, clicking the button will set *p_visible = false
// p_visible != NULL && *p_visible == false : do not show the header at all
// Do not mistake this with the Open state of the header itself, which you can adjust with SetNextItemOpen() or GHUITreeNodeFlags_DefaultOpen.
bool GHUI::CollapsingHeader(const char* label, bool* p_visible, GHUITreeNodeFlags flags)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return false;

    if (p_visible && !*p_visible)
        return false;

    GHUIID id = form->GetID(label);
    flags |= GHUITreeNodeFlags_CollapsingHeader;
    if (p_visible)
        flags |= GHUITreeNodeFlags_AllowOverlap | GHUITreeNodeFlags_ClipLabelForTrailingButton;
    bool is_open = TreeNodeBehavior(id, flags, label);
    if (p_visible != NULL)
    {
        // Create a small overlapping close button
        // FIXME: We can evolve this into user accessible helpers to add extra buttons on title bars, headers, etc.
        // FIXME: CloseButton can overlap into text, need find a way to clip the text somehow.
        GHUIContext& g = *GGHUI;
        GHUILastItemData last_item_backup = g.LastItemData;
        float button_size = g.FontSize;
        float button_x = GHMax(g.LastItemData.Rect.Min.x, g.LastItemData.Rect.Max.x - g.Style.FramePadding.x - button_size);
        float button_y = g.LastItemData.Rect.Min.y + g.Style.FramePadding.y;
        GHUIID close_button_id = GetIDWithSeed("#CLOSE", NULL, id);
        if (CloseButton(close_button_id, GHVec2(button_x, button_y)))
            *p_visible = false;
        g.LastItemData = last_item_backup;
    }

    return is_open;
}

//-------------------------------------------------------------------------
// [SECTION] Widgets: Selectable
//-------------------------------------------------------------------------
// - Selectable()
//-------------------------------------------------------------------------

GHVec4 SelectableBackColor = {0.0f, 0.0f, 0.0f, 0.0f};

void GHUI::SetSelectableBackColor(GHVec4 col){
    SelectableBackColor = col;
}

// Tip: pass a non-visible label (e.g. "##hello") then you can use the space to draw other text or image.
// But you need to make sure the ID is unique, e.g. enclose calls in PushID/PopID or use ##unique_id.
// With this scheme, GHUISelectableFlags_SpanAllColumns and GHUISelectableFlags_AllowOverlap are also frequently used flags.
// FIXME: Selectable() with (size.x == 0.0f) and (SelectableTextAlign.x > 0.0f) followed by SameLine() is currently not supported.
bool GHUI::Selectable(const char* label, bool selected, GHUISelectableFlags flags, const GHVec2& size_arg)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return false;

    GHUIContext& g = *GGHUI;
    const GHUIStyle& style = g.Style;

    // Submit label or explicit size to ItemSize(), whereas ItemAdd() will submit a larger/spanning rectangle.
    GHUIID id = form->GetID(label);
    GHVec2 label_size = CalcTextSize(label, NULL, true);
    GHVec2 size(size_arg.x != 0.0f ? size_arg.x : label_size.x, size_arg.y != 0.0f ? size_arg.y : label_size.y);
    GHVec2 pos = form->DC.CursorPos;
    pos.y += form->DC.CurrLineTextBaseOffset;
    ItemSize(size, 0.0f);

    // Fill horizontal space
    // We don't support (size < 0.0f) in Selectable() because the ItemSpacing extension would make explicitly right-aligned sizes not visibly match other widgets.
    const bool span_all_columns = (flags & GHUISelectableFlags_SpanAllColumns) != 0;
    const float min_x = span_all_columns ? form->ParentWorkRect.Min.x : pos.x;
    const float max_x = span_all_columns ? form->ParentWorkRect.Max.x : form->WorkRect.Max.x;
    if (size_arg.x == 0.0f || (flags & GHUISelectableFlags_SpanAvailWidth))
        size.x = GHMax(label_size.x, max_x - min_x);

    // Text stays at the submission position, but bounding box may be extended on both sides
    const GHVec2 text_min = pos;
    const GHVec2 text_max(min_x + size.x, pos.y + size.y);

    // Selectables are meant to be tightly packed together with no click-gap, so we extend their box to cover spacing between selectable.
    GHRect bb(min_x, pos.y, text_max.x, text_max.y);
    if ((flags & GHUISelectableFlags_NoPadWithHalfSpacing) == 0)
    {
        const float spacing_x = span_all_columns ? 0.0f : style.ItemSpacing.x;
        const float spacing_y = style.ItemSpacing.y;
        const float spacing_L = GH_TRUNC(spacing_x * 0.50f);
        const float spacing_U = GH_TRUNC(spacing_y * 0.50f);
        bb.Min.x -= spacing_L;
        bb.Min.y -= spacing_U;
        bb.Max.x += (spacing_x - spacing_L);
        bb.Max.y += (spacing_y - spacing_U);
    }
    //if (g.IO.KeyCtrl) { GetForegroundDrawList()->AddRect(bb.Min, bb.Max, GH_COL32(0, 255, 0, 255)); }

    // Modify ClipRect for the ItemAdd(), faster than doing a PushColumnsBackground/PushTableBackgroundChannel for every Selectable..
    const float backup_clip_rect_min_x = form->ClipRect.Min.x;
    const float backup_clip_rect_max_x = form->ClipRect.Max.x;
    if (span_all_columns)
    {
        form->ClipRect.Min.x = form->ParentWorkRect.Min.x;
        form->ClipRect.Max.x = form->ParentWorkRect.Max.x;
    }

    const bool disabled_item = (flags & GHUISelectableFlags_Disabled) != 0;
    const bool item_add = ItemAdd(bb, id, NULL, disabled_item ? GHUIItemFlags_Disabled : GHUIItemFlags_None);
    if (span_all_columns)
    {
        form->ClipRect.Min.x = backup_clip_rect_min_x;
        form->ClipRect.Max.x = backup_clip_rect_max_x;
    }

    if (!item_add)
        return false;

    const bool disabled_global = (g.CurrentItemFlags & GHUIItemFlags_Disabled) != 0;
    if (disabled_item && !disabled_global) // Only testing this as an optimization
        BeginDisabled();

    // FIXME: We can standardize the behavior of those two, we could also keep the fast path of override ClipRect + full push on render only,
    // which would be advantageous since most selectable are not selected.
    if (span_all_columns)
    {
        if (g.CurrentTable)
            TablePushBackgroundChannel();
        else if (form->DC.CurrentColumns)
            PushColumnsBackground();
        g.LastItemData.StatusFlags |= GHUIItemStatusFlags_HasClipRect;
        g.LastItemData.ClipRect = form->ClipRect;
    }

    // We use NoHoldingActiveID on menus so user can click and _hold_ on a menu then drag to browse child entries
    GHUIButtonFlags button_flags = 0;
    if (flags & GHUISelectableFlags_NoHoldingActiveID) { button_flags |= GHUIButtonFlags_NoHoldingActiveId; }
    if (flags & GHUISelectableFlags_NoSetKeyOwner)     { button_flags |= GHUIButtonFlags_NoSetKeyOwner; }
    if (flags & GHUISelectableFlags_SelectOnClick)     { button_flags |= GHUIButtonFlags_PressedOnClick; }
    if (flags & GHUISelectableFlags_SelectOnRelease)   { button_flags |= GHUIButtonFlags_PressedOnRelease; }
    if (flags & GHUISelectableFlags_AllowDoubleClick)  { button_flags |= GHUIButtonFlags_PressedOnClickRelease | GHUIButtonFlags_PressedOnDoubleClick; }
    if ((flags & GHUISelectableFlags_AllowOverlap) || (g.LastItemData.InFlags & GHUIItemFlags_AllowOverlap)) { button_flags |= GHUIButtonFlags_AllowOverlap; }

    const bool was_selected = selected;
    bool hovered, held;
    bool pressed = ButtonBehavior(bb, id, &hovered, &held, button_flags);

    // Auto-select when moved into
    // - This will be more fully fleshed in the range-select branch
    // - This is not exposed as it won't nicely work with some user side handling of shift/control
    // - We cannot do 'if (g.NavJustMovedToId != id) { selected = false; pressed = was_selected; }' for two reasons
    //   - (1) it would require focus scope to be set, need exposing PushFocusScope() or equivalent (e.g. BeginSelection() calling PushFocusScope())
    //   - (2) usage will fail with clipped items
    //   The multi-select API aim to fix those issues, e.g. may be replaced with a BeginSelection() API.
    if ((flags & GHUISelectableFlags_SelectOnNav) && g.NavJustMovedToId != 0 && g.NavJustMovedToFocusScopeId == g.CurrentFocusScopeId)
        if (g.NavJustMovedToId == id)
            selected = pressed = true;

    // Update NavId when clicking or when Hovering (this doesn't happen on most widgets), so navigation can be resumed with gamepad/keyboard
    if (pressed || (hovered && (flags & GHUISelectableFlags_SetNavIdOnHover)))
    {
        if (!g.NavDisableMouseHover && g.NavForm == form && g.NavLayer == form->DC.NavLayerCurrent)
        {
            SetNavID(id, form->DC.NavLayerCurrent, g.CurrentFocusScopeId, FormRectAbsToRel(form, bb)); // (bb == NavRect)
            g.NavDisableHighlight = true;
        }
    }
    if (pressed)
        MarkItemEdited(id);

    // In this branch, Selectable() cannot toggle the selection so this will never trigger.
    if (selected != was_selected) //-V547
        g.LastItemData.StatusFlags |= GHUIItemStatusFlags_ToggledSelection;

    // Render
    float rounding = style.FrameRounding;
    if (hovered || selected)
    {
        const GHU32 col = GetColorU32((held && hovered) ? GHUICol_HeaderActive : GHUICol_HeaderHovered);
        RenderFrame(bb.Min, bb.Max, col, false, rounding);
    }
    else RenderFrame(bb.Min, bb.Max, GHColor(SelectableBackColor), false, rounding);
    if (g.NavId == id)
        RenderNavHighlight(bb, id, GHUINavHighlightFlags_TypeThin | GHUINavHighlightFlags_NoRounding);

    if (span_all_columns)
    {
        if (g.CurrentTable)
            TablePopBackgroundChannel();
        else if (form->DC.CurrentColumns)
            PopColumnsBackground();
    }

    RenderTextClipped(text_min, text_max, label, NULL, &label_size, style.SelectableTextAlign, &bb);

    // Automatically close popups
    if (pressed && (form->Flags & GHUIFormFlags_Popup) && !(flags & GHUISelectableFlags_DontClosePopups) && !(g.LastItemData.InFlags & GHUIItemFlags_SelectableDontClosePopup))
        CloseCurrentPopup();

    if (disabled_item && !disabled_global)
        EndDisabled();

    GHUI_TEST_ENGINE_ITEM_INFO(id, label, g.LastItemData.StatusFlags);
    return pressed; //-V1020
}

bool GHUI::Selectable(const char* label, bool* p_selected, GHUISelectableFlags flags, const GHVec2& size_arg)
{
    if (Selectable(label, *p_selected, flags, size_arg))
    {
        *p_selected = !*p_selected;
        return true;
    }
    return false;
}


//-------------------------------------------------------------------------
// [SECTION] Widgets: Typing-Select support
//-------------------------------------------------------------------------

// [Experimental] Currently not exposed in public API.
// Consume character inputs and return search request, if any.
// This would typically only be called on the focused form or location you want to grab inputs for, e.g.
//   if (GHUI::IsFormFocused(...))
//       if (GHUITypingSelectRequest* req = GHUI::GetTypingSelectRequest())
//           focus_idx = GHUI::TypingSelectFindMatch(req, my_items.size(), [](void*, int n) { return my_items[n]->Name; }, &my_items, -1);
// However the code is written in a way where calling it from multiple locations is safe (e.g. to obtain buffer).
GHUITypingSelectRequest* GHUI::GetTypingSelectRequest(GHUITypingSelectFlags flags)
{
    GHUIContext& g = *GGHUI;
    GHUITypingSelectState* data = &g.TypingSelectState;
    GHUITypingSelectRequest* out_request = &data->Request;

    // Clear buffer
    const float TYPING_SELECT_RESET_TIMER = 1.80f;          // FIXME: Potentially move to IO config.
    const int TYPING_SELECT_SINGLE_CHAR_COUNT_FOR_LOCK = 4; // Lock single char matching when repeating same char 4 times
    if (data->SearchBuffer[0] != 0)
    {
        bool clear_buffer = false;
        clear_buffer |= (g.NavFocusScopeId != data->FocusScope);
        clear_buffer |= (data->LastRequestTime + TYPING_SELECT_RESET_TIMER < g.Time);
        clear_buffer |= g.NavAnyRequest;
        clear_buffer |= g.ActiveId != 0 && g.NavActivateId == 0; // Allow temporary SPACE activation to not interfere
        clear_buffer |= IsKeyPressed(GHUIKey_Escape) || IsKeyPressed(GHUIKey_Enter);
        clear_buffer |= IsKeyPressed(GHUIKey_Backspace) && (flags & GHUITypingSelectFlags_AllowBackspace) == 0;
        //if (clear_buffer) { GHUI_DEBUG_LOG("GetTypingSelectRequest(): Clear SearchBuffer.\n"); }
        if (clear_buffer)
            data->Clear();
    }

    // Append to buffer
    const int buffer_max_len = GH_ARRAYSIZE(data->SearchBuffer) - 1;
    int buffer_len = (int)strlen(data->SearchBuffer);
    bool select_request = false;
    for (GHWchar w : g.IO.InputQueueCharacters)
    {
        const int w_len = GHTextCountUtf8BytesFromStr(&w, &w + 1);
        if (w < 32 || (buffer_len == 0 && GHCharIsBlankW(w)) || (buffer_len + w_len > buffer_max_len)) // Ignore leading blanks
            continue;
        char w_buf[5];
        GHTextCharToUtf8(w_buf, (unsigned int)w);
        if (data->SingleCharModeLock && w_len == out_request->SingleCharSize && memcmp(w_buf, data->SearchBuffer, w_len) == 0)
        {
            select_request = true; // Same character: don't need to append to buffer.
            continue;
        }
        if (data->SingleCharModeLock)
        {
            data->Clear(); // Different character: clear
            buffer_len = 0;
        }
        memcpy(data->SearchBuffer + buffer_len, w_buf, w_len + 1); // Append
        buffer_len += w_len;
        select_request = true;
    }
    g.IO.InputQueueCharacters.resize(0);

    // Handle backspace
    if ((flags & GHUITypingSelectFlags_AllowBackspace) && IsKeyPressed(GHUIKey_Backspace, 0, GHUIInputFlags_Repeat))
    {
        char* p = (char*)(void*)GHTextFindPreviousUtf8Codepoint(data->SearchBuffer, data->SearchBuffer + buffer_len);
        *p = 0;
        buffer_len = (int)(p - data->SearchBuffer);
    }

    // Return request if any
    if (buffer_len == 0)
        return NULL;
    if (select_request)
    {
        data->FocusScope = g.NavFocusScopeId;
        data->LastRequestFrame = g.FrameCount;
        data->LastRequestTime = (float)g.Time;
    }
    out_request->Flags = flags;
    out_request->SearchBufferLen = buffer_len;
    out_request->SearchBuffer = data->SearchBuffer;
    out_request->SelectRequest = (data->LastRequestFrame == g.FrameCount);
    out_request->SingleCharMode = false;
    out_request->SingleCharSize = 0;

    // Calculate if buffer contains the same character repeated.
    // - This can be used to implement a special search mode on first character.
    // - Performed on UTF-8 codepoint for correctness.
    // - SingleCharMode is always set for first input character, because it usually leads to a "next".
    if (flags & GHUITypingSelectFlags_AllowSingleCharMode)
    {
        const char* buf_begin = out_request->SearchBuffer;
        const char* buf_end = out_request->SearchBuffer + out_request->SearchBufferLen;
        const int c0_len = GHTextCountUtf8BytesFromChar(buf_begin, buf_end);
        const char* p = buf_begin + c0_len;
        for (; p < buf_end; p += c0_len)
            if (memcmp(buf_begin, p, (size_t)c0_len) != 0)
                break;
        const int single_char_count = (p == buf_end) ? (out_request->SearchBufferLen / c0_len) : 0;
        out_request->SingleCharMode = (single_char_count > 0 || data->SingleCharModeLock);
        out_request->SingleCharSize = (GHS8)c0_len;
        data->SingleCharModeLock |= (single_char_count >= TYPING_SELECT_SINGLE_CHAR_COUNT_FOR_LOCK); // From now on we stop search matching to lock to single char mode.
    }

    return out_request;
}

static int GHStrimatchlen(const char* s1, const char* s1_end, const char* s2)
{
    int match_len = 0;
    while (s1 < s1_end && GHToUpper(*s1++) == GHToUpper(*s2++))
        match_len++;
    return match_len;
}

// Default handler for finding a result for typing-select. You may implement your own.
// You might want to display a tooltip to visualize the current request SearchBuffer
// When SingleCharMode is set:
// - it is better to NOT display a tooltip of other on-screen display indicator.
// - the index of the currently focused item is required.
//   if your SetNextItemSelectionData() values are indices, you can obtain it from GHUIMultiSelectIO::NavIdItem, otherwise from g.NavLastValidSelectionUserData.
int GHUI::TypingSelectFindMatch(GHUITypingSelectRequest* req, int items_count, const char* (*get_item_name_func)(void*, int), void* user_data, int nav_item_idx)
{
    if (req == NULL || req->SelectRequest == false) // Support NULL parameter so both calls can be done from same spot.
        return -1;
    int idx = -1;
    if (req->SingleCharMode && (req->Flags & GHUITypingSelectFlags_AllowSingleCharMode))
        idx = TypingSelectFindNextSingleCharMatch(req, items_count, get_item_name_func, user_data, nav_item_idx);
    else
        idx = TypingSelectFindBestLeadingMatch(req, items_count, get_item_name_func, user_data);
    if (idx != -1)
        NavRestoreHighlightAfterMove();
    return idx;
}

// Special handling when a single character is repeated: perform search on a single letter and goes to next.
int GHUI::TypingSelectFindNextSingleCharMatch(GHUITypingSelectRequest* req, int items_count, const char* (*get_item_name_func)(void*, int), void* user_data, int nav_item_idx)
{
    // FIXME: Assume selection user data is index. Would be extremely practical.
    //if (nav_item_idx == -1)
    //    nav_item_idx = (int)g.NavLastValidSelectionUserData;

    int first_match_idx = -1;
    bool return_next_match = false;
    for (int idx = 0; idx < items_count; idx++)
    {
        const char* item_name = get_item_name_func(user_data, idx);
        if (GHStrimatchlen(req->SearchBuffer, req->SearchBuffer + req->SingleCharSize, item_name) < req->SingleCharSize)
            continue;
        if (return_next_match)                           // Return next matching item after current item.
            return idx;
        if (first_match_idx == -1 && nav_item_idx == -1) // Return first match immediately if we don't have a nav_item_idx value.
            return idx;
        if (first_match_idx == -1)                       // Record first match for wrapping.
            first_match_idx = idx;
        if (nav_item_idx == idx)                         // Record that we encountering nav_item so we can return next match.
            return_next_match = true;
    }
    return first_match_idx; // First result
}

int GHUI::TypingSelectFindBestLeadingMatch(GHUITypingSelectRequest* req, int items_count, const char* (*get_item_name_func)(void*, int), void* user_data)
{
    int longest_match_idx = -1;
    int longest_match_len = 0;
    for (int idx = 0; idx < items_count; idx++)
    {
        const char* item_name = get_item_name_func(user_data, idx);
        const int match_len = GHStrimatchlen(req->SearchBuffer, req->SearchBuffer + req->SearchBufferLen, item_name);
        if (match_len <= longest_match_len)
            continue;
        longest_match_idx = idx;
        longest_match_len = match_len;
        if (match_len == req->SearchBufferLen)
            break;
    }
    return longest_match_idx;
}

void GHUI::DebugNodeTypingSelectState(GHUITypingSelectState* data)
{
#ifndef GHUI_DISABLE_DEBUG_TOOLS
    Text("SearchBuffer = \"%s\"", data->SearchBuffer);
    Text("SingleCharMode = %d, Size = %d, Lock = %d", data->Request.SingleCharMode, data->Request.SingleCharSize, data->SingleCharModeLock);
    Text("LastRequest = time: %.2f, frame: %d", data->LastRequestTime, data->LastRequestFrame);
#else
    GH_UNUSED(data);
#endif
}


//-------------------------------------------------------------------------
// [SECTION] Widgets: Multi-Select support
//-------------------------------------------------------------------------

void GHUI::SetNextItemSelectionUserData(GHUISelectionUserData selection_user_data)
{
    // Note that flags will be cleared by ItemAdd(), so it's only useful for Navigation code!
    // This designed so widgets can also cheaply set this before calling ItemAdd(), so we are not tied to MultiSelect api.
    GHUIContext& g = *GGHUI;
    g.NextItemData.ItemFlags |= GHUIItemFlags_HasSelectionUserData;
    g.NextItemData.SelectionUserData = selection_user_data;
}


//-------------------------------------------------------------------------
// [SECTION] Widgets: ListBox
//-------------------------------------------------------------------------
// - BeginListBox()
// - EndListBox()
// - ListBox()
//-------------------------------------------------------------------------

// This is essentially a thin wrapper to using BeginChild/EndChild with the GHUIChildFlags_FrameStyle flag for stylistic changes + displaying a label.
// Tip: To have a list filling the entire form width, use size.x = -FLT_MIN and pass an non-visible label e.g. "##empty"
// Tip: If your vertical size is calculated from an item count (e.g. 10 * item_height) consider adding a fractional part to facilitate seeing scrolling boundaries (e.g. 10.25 * item_height).
bool GHUI::BeginListBox(const char* label, const GHVec2& size_arg)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return false;

    const GHUIStyle& style = g.Style;
    const GHUIID id = GetID(label);
    const GHVec2 label_size = CalcTextSize(label, NULL, true);

    // Size default to hold ~7.25 items.
    // Fractional number of items helps seeing that we can scroll down/up without looking at scrollbar.
    GHVec2 size = GHTrunc(CalcItemSize(size_arg, CalcItemWidth(), GetTextLineHeightWithSpacing() * 7.25f + style.FramePadding.y * 2.0f));
    GHVec2 frame_size = GHVec2(size.x, GHMax(size.y, label_size.y));
    GHRect frame_bb(form->DC.CursorPos, form->DC.CursorPos + frame_size);
    GHRect bb(frame_bb.Min, frame_bb.Max + GHVec2(label_size.x > 0.0f ? style.ItemInnerSpacing.x + label_size.x : 0.0f, 0.0f));
    g.NextItemData.ClearFlags();

    if (!IsRectVisible(bb.Min, bb.Max))
    {
        ItemSize(bb.GetSize(), style.FramePadding.y);
        ItemAdd(bb, 0, &frame_bb);
        g.NextFormData.ClearFlags(); // We behave like Begin() and need to consume those values
        return false;
    }

    // FIXME-OPT: We could omit the BeginGroup() if label_size.x == 0.0f but would need to omit the EndGroup() as well.
    BeginGroup();
    if (label_size.x > 0.0f)
    {
        GHVec2 label_pos = GHVec2(frame_bb.Max.x + style.ItemInnerSpacing.x, frame_bb.Min.y + style.FramePadding.y);
        RenderText(label_pos, label);
        form->DC.CursorMaxPos = GHMax(form->DC.CursorMaxPos, label_pos + label_size);
    }

    BeginChild(id, frame_bb.GetSize(), GHUIChildFlags_FrameStyle);
    return true;
}

void GHUI::EndListBox()
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    GH_ASSERT((form->Flags & GHUIFormFlags_ChildForm) && "Mismatched BeginListBox/EndListBox calls. Did you test the return value of BeginListBox?");
    GH_UNUSED(form);

    EndChild();
    EndGroup(); // This is only required to be able to do IsItemXXX query on the whole ListBox including label
}

bool GHUI::ListBox(const char* label, int* current_item, const char* const items[], int items_count, int height_items)
{
    const bool value_changed = ListBox(label, current_item, Items_ArrayGetter, (void*)items, items_count, height_items);
    return value_changed;
}

// This is merely a helper around BeginListBox(), EndListBox().
// Considering using those directly to submit custom data or store selection differently.
bool GHUI::ListBox(const char* label, int* current_item, const char* (*getter)(void* user_data, int idx), void* user_data, int items_count, int height_in_items)
{
    GHUIContext& g = *GGHUI;

    // Calculate size from "height_in_items"
    if (height_in_items < 0)
        height_in_items = GHMin(items_count, 7);
    float height_in_items_f = height_in_items + 0.25f;
    GHVec2 size(0.0f, GHTrunc(GetTextLineHeightWithSpacing() * height_in_items_f + g.Style.FramePadding.y * 2.0f));

    if (!BeginListBox(label, size))
        return false;

    // Assume all items have even height (= 1 line of text). If you need items of different height,
    // you can create a custom version of ListBox() in your code without using the clipper.
    bool value_changed = false;
    GHUIListClipper clipper;
    clipper.Begin(items_count, GetTextLineHeightWithSpacing()); // We know exactly our line height here so we pass it as a minor optimization, but generally you don't need to.
    while (clipper.Step())
        for (int i = clipper.DisplayStart; i < clipper.DisplayEnd; i++)
        {
            const char* item_text = getter(user_data, i);
            if (item_text == NULL)
                item_text = "*Unknown item*";

            PushID(i);
            const bool item_selected = (i == *current_item);
            if (Selectable(item_text, item_selected))
            {
                *current_item = i;
                value_changed = true;
            }
            if (item_selected)
                SetItemDefaultFocus();
            PopID();
        }
    EndListBox();

    if (value_changed)
        MarkItemEdited(g.LastItemData.ID);

    return value_changed;
}

//-------------------------------------------------------------------------
// [SECTION] Widgets: PlotLines, PlotHistogram
//-------------------------------------------------------------------------
// - PlotEx() [Internal]
// - PlotLines()
// - PlotHistogram()
//-------------------------------------------------------------------------
// Plot/Graph widgets are not very good.
// Consider writing your own, or using a third-party one, see:
// - GHPlot https://github.com/epezent/implot
// - others https://github.com/ocornut/ghui/wiki/Useful-Extensions
//-------------------------------------------------------------------------

int GHUI::PlotEx(GHUIPlotType plot_type, const char* label, float (*values_getter)(void* data, int idx), void* data, int values_count, int values_offset, const char* overlay_text, float scale_min, float scale_max, const GHVec2& size_arg)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return -1;

    const GHUIStyle& style = g.Style;
    const GHUIID id = form->GetID(label);

    const GHVec2 label_size = CalcTextSize(label, NULL, true);
    const GHVec2 frame_size = CalcItemSize(size_arg, CalcItemWidth(), label_size.y + style.FramePadding.y * 2.0f);

    const GHRect frame_bb(form->DC.CursorPos, form->DC.CursorPos + frame_size);
    const GHRect inner_bb(frame_bb.Min + style.FramePadding, frame_bb.Max - style.FramePadding);
    const GHRect total_bb(frame_bb.Min, frame_bb.Max + GHVec2(label_size.x > 0.0f ? style.ItemInnerSpacing.x + label_size.x : 0.0f, 0));
    ItemSize(total_bb, style.FramePadding.y);
    if (!ItemAdd(total_bb, 0, &frame_bb))
        return -1;
    const bool hovered = ItemHoverable(frame_bb, id, g.LastItemData.InFlags);

    // Determine scale from values if not specified
    if (scale_min == FLT_MAX || scale_max == FLT_MAX)
    {
        float v_min = FLT_MAX;
        float v_max = -FLT_MAX;
        for (int i = 0; i < values_count; i++)
        {
            const float v = values_getter(data, i);
            if (v != v) // Ignore NaN values
                continue;
            v_min = GHMin(v_min, v);
            v_max = GHMax(v_max, v);
        }
        if (scale_min == FLT_MAX)
            scale_min = v_min;
        if (scale_max == FLT_MAX)
            scale_max = v_max;
    }

    RenderFrame(frame_bb.Min, frame_bb.Max, GetColorU32(GHUICol_FrameBg), true, style.FrameRounding);

    const int values_count_min = (plot_type == GHUIPlotType_Lines) ? 2 : 1;
    int idx_hovered = -1;
    if (values_count >= values_count_min)
    {
        int res_w = GHMin((int)frame_size.x, values_count) + ((plot_type == GHUIPlotType_Lines) ? -1 : 0);
        int item_count = values_count + ((plot_type == GHUIPlotType_Lines) ? -1 : 0);

        // Tooltip on hover
        if (hovered && inner_bb.Contains(g.IO.MousePos))
        {
            const float t = GHClamp((g.IO.MousePos.x - inner_bb.Min.x) / (inner_bb.Max.x - inner_bb.Min.x), 0.0f, 0.9999f);
            const int v_idx = (int)(t * item_count);
            GH_ASSERT(v_idx >= 0 && v_idx < values_count);

            const float v0 = values_getter(data, (v_idx + values_offset) % values_count);
            const float v1 = values_getter(data, (v_idx + 1 + values_offset) % values_count);
            if (plot_type == GHUIPlotType_Lines)
                SetTooltip("%d: %8.4g\n%d: %8.4g", v_idx, v0, v_idx + 1, v1);
            else if (plot_type == GHUIPlotType_Histogram)
                SetTooltip("%d: %8.4g", v_idx, v0);
            idx_hovered = v_idx;
        }

        const float t_step = 1.0f / (float)res_w;
        const float inv_scale = (scale_min == scale_max) ? 0.0f : (1.0f / (scale_max - scale_min));

        float v0 = values_getter(data, (0 + values_offset) % values_count);
        float t0 = 0.0f;
        GHVec2 tp0 = GHVec2( t0, 1.0f - GHSaturate((v0 - scale_min) * inv_scale) );                       // Point in the normalized space of our target rectangle
        float histogram_zero_line_t = (scale_min * scale_max < 0.0f) ? (1 + scale_min * inv_scale) : (scale_min < 0.0f ? 0.0f : 1.0f);   // Where does the zero line stands

        const GHU32 col_base = GetColorU32((plot_type == GHUIPlotType_Lines) ? GHUICol_PlotLines : GHUICol_PlotHistogram);
        const GHU32 col_hovered = GetColorU32((plot_type == GHUIPlotType_Lines) ? GHUICol_PlotLinesHovered : GHUICol_PlotHistogramHovered);

        for (int n = 0; n < res_w; n++)
        {
            const float t1 = t0 + t_step;
            const int v1_idx = (int)(t0 * item_count + 0.5f);
            GH_ASSERT(v1_idx >= 0 && v1_idx < values_count);
            const float v1 = values_getter(data, (v1_idx + values_offset + 1) % values_count);
            const GHVec2 tp1 = GHVec2( t1, 1.0f - GHSaturate((v1 - scale_min) * inv_scale) );

            // NB: Draw calls are merged together by the DrawList system. Still, we should render our batch are lower level to save a bit of CPU.
            GHVec2 pos0 = GHLerp(inner_bb.Min, inner_bb.Max, tp0);
            GHVec2 pos1 = GHLerp(inner_bb.Min, inner_bb.Max, (plot_type == GHUIPlotType_Lines) ? tp1 : GHVec2(tp1.x, histogram_zero_line_t));
            if (plot_type == GHUIPlotType_Lines)
            {
                form->DrawList->AddLine(pos0, pos1, idx_hovered == v1_idx ? col_hovered : col_base);
            }
            else if (plot_type == GHUIPlotType_Histogram)
            {
                if (pos1.x >= pos0.x + 2.0f)
                    pos1.x -= 1.0f;
                form->DrawList->AddRectFilled(pos0, pos1, idx_hovered == v1_idx ? col_hovered : col_base);
            }

            t0 = t1;
            tp0 = tp1;
        }
    }

    // Text overlay
    if (overlay_text)
        RenderTextClipped(GHVec2(frame_bb.Min.x, frame_bb.Min.y + style.FramePadding.y), frame_bb.Max, overlay_text, NULL, NULL, GHVec2(0.5f, 0.0f));

    if (label_size.x > 0.0f)
        RenderText(GHVec2(frame_bb.Max.x + style.ItemInnerSpacing.x, inner_bb.Min.y), label);

    // Return hovered index or -1 if none are hovered.
    // This is currently not exposed in the public API because we need a larger redesign of the whole thing, but in the short-term we are making it available in PlotEx().
    return idx_hovered;
}

struct GHUIPlotArrayGetterData
{
    const float* Values;
    int Stride;

    GHUIPlotArrayGetterData(const float* values, int stride) { Values = values; Stride = stride; }
};

static float Plot_ArrayGetter(void* data, int idx)
{
    GHUIPlotArrayGetterData* plot_data = (GHUIPlotArrayGetterData*)data;
    const float v = *(const float*)(const void*)((const unsigned char*)plot_data->Values + (size_t)idx * plot_data->Stride);
    return v;
}

void GHUI::PlotLines(const char* label, const float* values, int values_count, int values_offset, const char* overlay_text, float scale_min, float scale_max, GHVec2 graph_size, int stride)
{
    GHUIPlotArrayGetterData data(values, stride);
    PlotEx(GHUIPlotType_Lines, label, &Plot_ArrayGetter, (void*)&data, values_count, values_offset, overlay_text, scale_min, scale_max, graph_size);
}

void GHUI::PlotLines(const char* label, float (*values_getter)(void* data, int idx), void* data, int values_count, int values_offset, const char* overlay_text, float scale_min, float scale_max, GHVec2 graph_size)
{
    PlotEx(GHUIPlotType_Lines, label, values_getter, data, values_count, values_offset, overlay_text, scale_min, scale_max, graph_size);
}

void GHUI::PlotHistogram(const char* label, const float* values, int values_count, int values_offset, const char* overlay_text, float scale_min, float scale_max, GHVec2 graph_size, int stride)
{
    GHUIPlotArrayGetterData data(values, stride);
    PlotEx(GHUIPlotType_Histogram, label, &Plot_ArrayGetter, (void*)&data, values_count, values_offset, overlay_text, scale_min, scale_max, graph_size);
}

void GHUI::PlotHistogram(const char* label, float (*values_getter)(void* data, int idx), void* data, int values_count, int values_offset, const char* overlay_text, float scale_min, float scale_max, GHVec2 graph_size)
{
    PlotEx(GHUIPlotType_Histogram, label, values_getter, data, values_count, values_offset, overlay_text, scale_min, scale_max, graph_size);
}

//-------------------------------------------------------------------------
// [SECTION] Widgets: Value helpers
// Those is not very useful, legacy API.
//-------------------------------------------------------------------------
// - Value()
//-------------------------------------------------------------------------

void GHUI::Value(const char* prefix, bool b)
{
    Text("%s: %s", prefix, (b ? "true" : "false"));
}

void GHUI::Value(const char* prefix, int v)
{
    Text("%s: %d", prefix, v);
}

void GHUI::Value(const char* prefix, unsigned int v)
{
    Text("%s: %d", prefix, v);
}

void GHUI::Value(const char* prefix, float v, const char* float_format)
{
    if (float_format)
    {
        char fmt[64];
        GHFormatString(fmt, GH_ARRAYSIZE(fmt), "%%s: %s", float_format);
        Text(fmt, prefix, v);
    }
    else
    {
        Text("%s: %.3f", prefix, v);
    }
}

//-------------------------------------------------------------------------
// [SECTION] MenuItem, BeginMenu, EndMenu, etc.
//-------------------------------------------------------------------------
// - GHUIMenuColumns [Internal]
// - BeginMenuBar()
// - EndMenuBar()
// - BeginMainMenuBar()
// - EndMainMenuBar()
// - BeginMenu()
// - EndMenu()
// - MenuItemEx() [Internal]
// - MenuItem()
//-------------------------------------------------------------------------

// Helpers for internal use
void GHUIMenuColumns::Update(float spacing, bool form_reappearing)
{
    if (form_reappearing)
        memset(Widths, 0, sizeof(Widths));
    Spacing = (GHU16)spacing;
    CalcNextTotalWidth(true);
    memset(Widths, 0, sizeof(Widths));
    TotalWidth = NextTotalWidth;
    NextTotalWidth = 0;
}

void GHUIMenuColumns::CalcNextTotalWidth(bool update_offsets)
{
    GHU16 offset = 0;
    bool want_spacing = false;
    for (int i = 0; i < GH_ARRAYSIZE(Widths); i++)
    {
        GHU16 width = Widths[i];
        if (want_spacing && width > 0)
            offset += Spacing;
        want_spacing |= (width > 0);
        if (update_offsets)
        {
            if (i == 1) { OffsetLabel = offset; }
            if (i == 2) { OffsetShortcut = offset; }
            if (i == 3) { OffsetMark = offset; }
        }
        offset += width;
    }
    NextTotalWidth = offset;
}

float GHUIMenuColumns::DeclColumns(float w_icon, float w_label, float w_shortcut, float w_mark)
{
    Widths[0] = GHMax(Widths[0], (GHU16)w_icon);
    Widths[1] = GHMax(Widths[1], (GHU16)w_label);
    Widths[2] = GHMax(Widths[2], (GHU16)w_shortcut);
    Widths[3] = GHMax(Widths[3], (GHU16)w_mark);
    CalcNextTotalWidth(false);
    return (float)GHMax(TotalWidth, NextTotalWidth);
}

// FIXME: Provided a rectangle perhaps e.g. a BeginMenuBarEx() could be used anywhere..
// Currently the main responsibility of this function being to setup clip-rect + horizontal layout + menu navigation layer.
// Ideally we also want this to be responsible for claiming space out of the main form scrolling rectangle, in which case GHUIFormFlags_MenuBar will become unnecessary.
// Then later the same system could be used for multiple menu-bars, scrollbars, side-bars.
bool GHUI::BeginMenuBar()
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return false;
    if (!(form->Flags & GHUIFormFlags_MenuBar))
        return false;

    GH_ASSERT(!form->DC.MenuBarAppending);
    BeginGroup(); // Backup position on layer 0 // FIXME: Misleading to use a group for that backup/restore
    PushID("##menubar");

    // We don't clip with current form clipping rectangle as it is already set to the area below. However we clip with form full rect.
    // We remove 1 worth of rounding to Max.x to that text in long menus and small forms don't tend to display over the lower-right rounded area, which looks particularly glitchy.
    GHRect bar_rect = form->MenuBarRect();
    GHRect clip_rect(GH_ROUND(bar_rect.Min.x + form->FormBorderSize), GH_ROUND(bar_rect.Min.y + form->FormBorderSize), GH_ROUND(GHMax(bar_rect.Min.x, bar_rect.Max.x - GHMax(form->FormRounding, form->FormBorderSize))), GH_ROUND(bar_rect.Max.y));
    clip_rect.ClipWith(form->OuterRectClipped);
    PushClipRect(clip_rect.Min, clip_rect.Max, false);

    // We overwrite CursorMaxPos because BeginGroup sets it to CursorPos (essentially the .EmitItem hack in EndMenuBar() would need something analogous here, maybe a BeginGroupEx() with flags).
    form->DC.CursorPos = form->DC.CursorMaxPos = GHVec2(bar_rect.Min.x + form->DC.MenuBarOffset.x, bar_rect.Min.y + form->DC.MenuBarOffset.y);
    form->DC.LayoutType = GHUILayoutType_Horizontal;
    form->DC.IsSameLine = false;
    form->DC.NavLayerCurrent = GHUINavLayer_Menu;
    form->DC.MenuBarAppending = true;
    AlignTextToFramePadding();
    return true;
}

void GHUI::EndMenuBar()
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return;
    GHUIContext& g = *GGHUI;

    // Nav: When a move request within one of our child menu failed, capture the request to navigate among our siblings.
    if (NavMoveRequestButNoResultYet() && (g.NavMoveDir == GHUIDir_Left || g.NavMoveDir == GHUIDir_Right) && (g.NavForm->Flags & GHUIFormFlags_ChildMenu))
    {
        // Try to find out if the request is for one of our child menu
        GHUIForm* nav_earliest_child = g.NavForm;
        while (nav_earliest_child->ParentForm && (nav_earliest_child->ParentForm->Flags & GHUIFormFlags_ChildMenu))
            nav_earliest_child = nav_earliest_child->ParentForm;
        if (nav_earliest_child->ParentForm == form && nav_earliest_child->DC.ParentLayoutType == GHUILayoutType_Horizontal && (g.NavMoveFlags & GHUINavMoveFlags_Forwarded) == 0)
        {
            // To do so we claim focus back, restore NavId and then process the movement request for yet another frame.
            // This involve a one-frame delay which isn't very problematic in this situation. We could remove it by scoring in advance for multiple form (probably not worth bothering)
            const GHUINavLayer layer = GHUINavLayer_Menu;
            GH_ASSERT(form->DC.NavLayersActiveMaskNext & (1 << layer)); // Sanity check (FIXME: Seems unnecessary)
            FocusForm(form);
            SetNavID(form->NavLastIds[layer], layer, 0, form->NavRectRel[layer]);
            g.NavDisableHighlight = true; // Hide highlight for the current frame so we don't see the intermediary selection.
            g.NavDisableMouseHover = g.NavMousePosDirty = true;
            NavMoveRequestForward(g.NavMoveDir, g.NavMoveClipDir, g.NavMoveFlags, g.NavMoveScrollFlags); // Repeat
        }
    }

    GH_MSVC_WARNING_SUPPRESS(6011); // Static Analysis false positive "warning C6011: Dereferencing NULL pointer 'form'"
    GH_ASSERT(form->Flags & GHUIFormFlags_MenuBar);
    GH_ASSERT(form->DC.MenuBarAppending);
    PopClipRect();
    PopID();
    form->DC.MenuBarOffset.x = form->DC.CursorPos.x - form->Pos.x; // Save horizontal position so next append can reuse it. This is kinda equivalent to a per-layer CursorPos.

    // FIXME: Extremely confusing, cleanup by (a) working on WorkRect stack system (b) not using a Group confusingly here.
    GHUIGroupData& group_data = g.GroupStack.back();
    group_data.EmitItem = false;
    GHVec2 restore_cursor_max_pos = group_data.BackupCursorMaxPos;
    form->DC.IdealMaxPos.x = GHMax(form->DC.IdealMaxPos.x, form->DC.CursorMaxPos.x - form->Scroll.x); // Convert ideal extents for scrolling layer equivalent.
    EndGroup(); // Restore position on layer 0 // FIXME: Misleading to use a group for that backup/restore
    form->DC.LayoutType = GHUILayoutType_Vertical;
    form->DC.IsSameLine = false;
    form->DC.NavLayerCurrent = GHUINavLayer_Main;
    form->DC.MenuBarAppending = false;
    form->DC.CursorMaxPos = restore_cursor_max_pos;
}

// Important: calling order matters!
// FIXME: Somehow overlapping with docking tech.
// FIXME: The "rect-cut" aspect of this could be formalized into a lower-level helper (rect-cut: https://halt.software/dead-simple-layouts)
bool GHUI::BeginViewportSideBar(const char* name, GHUIViewport* viewport_p, GHUIDir dir, float axis_size, GHUIFormFlags form_flags)
{
    GH_ASSERT(dir != GHUIDir_None);

    GHUIForm* bar_form = FindFormByName(name);
    if (bar_form == NULL || bar_form->BeginCount == 0)
    {
        // Calculate and set form size/position
        GHUIViewportP* viewport = (GHUIViewportP*)(void*)(viewport_p ? viewport_p : GetMainViewport());
        GHRect avail_rect = viewport->GetBuildWorkRect();
        GHUIAxis axis = (dir == GHUIDir_Up || dir == GHUIDir_Down) ? GHUIAxis_Y : GHUIAxis_X;
        GHVec2 pos = avail_rect.Min;
        if (dir == GHUIDir_Right || dir == GHUIDir_Down)
            pos[axis] = avail_rect.Max[axis] - axis_size;
        GHVec2 size = avail_rect.GetSize();
        size[axis] = axis_size;
        SetNextFormPos(pos);
        SetNextFormSize(size);

        // Report our size into work area (for next frame) using actual form size
        if (dir == GHUIDir_Up || dir == GHUIDir_Left)
            viewport->BuildWorkOffsetMin[axis] += axis_size;
        else if (dir == GHUIDir_Down || dir == GHUIDir_Right)
            viewport->BuildWorkOffsetMax[axis] -= axis_size;
    }

    form_flags |= GHUIFormFlags_NoTitleBar | GHUIFormFlags_NoResize | GHUIFormFlags_NoMove;
    PushStyleVar(GHUIStyleVar_FormRounding, 0.0f);
    PushStyleVar(GHUIStyleVar_FormMinSize, GHVec2(0, 0)); // Lift normal size constraint
    bool is_open = Begin(name, NULL, form_flags);
    PopStyleVar(2);

    return is_open;
}

bool GHUI::BeginMainMenuBar()
{
    GHUIContext& g = *GGHUI;
    GHUIViewportP* viewport = (GHUIViewportP*)(void*)GetMainViewport();

    // For the main menu bar, which cannot be moved, we honor g.Style.DisplaySafeAreaPadding to ensure text can be visible on a TV set.
    // FIXME: This could be generalized as an opt-in way to clamp form->DC.CursorStartPos to avoid SafeArea?
    // FIXME: Consider removing support for safe area down the line... it's messy. Nowadays consoles have support for TV calibration in OS settings.
    g.NextFormData.MenuBarOffsetMinVal = GHVec2(g.Style.DisplaySafeAreaPadding.x, GHMax(g.Style.DisplaySafeAreaPadding.y - g.Style.FramePadding.y, 0.0f));
    GHUIFormFlags form_flags = GHUIFormFlags_NoScrollbar | GHUIFormFlags_NoSavedSettings | GHUIFormFlags_MenuBar;
    float height = GetFrameHeight();
    bool is_open = BeginViewportSideBar("##MainMenuBar", viewport, GHUIDir_Up, height, form_flags);
    g.NextFormData.MenuBarOffsetMinVal = GHVec2(0.0f, 0.0f);

    if (is_open)
        BeginMenuBar();
    else
        End();
    return is_open;
}

void GHUI::EndMainMenuBar()
{
    EndMenuBar();

    // When the user has left the menu layer (typically: closed menus through activation of an item), we restore focus to the previous form
    // FIXME: With this strategy we won't be able to restore a NULL focus.
    GHUIContext& g = *GGHUI;
    if (g.CurrentForm == g.NavForm && g.NavLayer == GHUINavLayer_Main && !g.NavAnyRequest)
        FocusTopMostFormUnderOne(g.NavForm, NULL, NULL, GHUIFocusRequestFlags_UnlessBelowModal | GHUIFocusRequestFlags_RestoreFocusedChild);

    End();
}

static bool IsRootOfOpenMenuSet()
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    if ((g.OpenPopupStack.Size <= g.BeginPopupStack.Size) || (form->Flags & GHUIFormFlags_ChildMenu))
        return false;

    // Initially we used 'upper_popup->OpenParentId == form->IDStack.back()' to differentiate multiple menu sets from each others
    // (e.g. inside menu bar vs loose menu items) based on parent ID.
    // This would however prevent the use of e.g. PushID() user code submitting menus.
    // Previously this worked between popup and a first child menu because the first child menu always had the _ChildForm flag,
    // making hovering on parent popup possible while first child menu was focused - but this was generally a bug with other side effects.
    // Instead we don't treat Popup specifically (in order to consistently support menu features in them), maybe the first child menu of a Popup
    // doesn't have the _ChildForm flag, and we rely on this IsRootOfOpenMenuSet() check to allow hovering between root form/popup and first child menu.
    // In the end, lack of ID check made it so we could no longer differentiate between separate menu sets. To compensate for that, we at least check parent form nav layer.
    // This fixes the most common case of menu opening on hover when moving between form content and menu bar. Multiple different menu sets in same nav layer would still
    // open on hover, but that should be a lesser problem, because if such menus are close in proximity in form content then it won't feel weird and if they are far apart
    // it likely won't be a problem anyone runs into.
    const GHUIPopupData* upper_popup = &g.OpenPopupStack[g.BeginPopupStack.Size];
    if (form->DC.NavLayerCurrent != upper_popup->ParentNavLayer)
        return false;
    return upper_popup->Form && (upper_popup->Form->Flags & GHUIFormFlags_ChildMenu) && GHUI::IsFormChildOf(upper_popup->Form, form, true);
}

bool GHUI::BeginMenuEx(const char* label, const char* icon, bool enabled)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return false;

    GHUIContext& g = *GGHUI;
    const GHUIStyle& style = g.Style;
    const GHUIID id = form->GetID(label);
    bool menu_is_open = IsPopupOpen(id, GHUIPopupFlags_None);

    // Sub-menus are ChildForm so that mouse can be hovering across them (otherwise top-most popup menu would steal focus and not allow hovering on parent menu)
    // The first menu in a hierarchy isn't so hovering doesn't get across (otherwise e.g. resizing borders with GHUIButtonFlags_FlattenChildren would react), but top-most BeginMenu() will bypass that limitation.
    GHUIFormFlags form_flags = GHUIFormFlags_ChildMenu | GHUIFormFlags_AlwaysAutoResize | GHUIFormFlags_NoMove | GHUIFormFlags_NoTitleBar | GHUIFormFlags_NoSavedSettings | GHUIFormFlags_NoNavFocus;
    if (form->Flags & GHUIFormFlags_ChildMenu)
        form_flags |= GHUIFormFlags_ChildForm;

    // If a menu with same the ID was already submitted, we will append to it, matching the behavior of Begin().
    // We are relying on a O(N) search - so O(N log N) over the frame - which seems like the most efficient for the expected small amount of BeginMenu() calls per frame.
    // If somehow this is ever becoming a problem we can switch to use e.g. GHUIStorage mapping key to last frame used.
    if (g.MenusIdSubmittedThisFrame.contains(id))
    {
        if (menu_is_open)
            menu_is_open = BeginPopupEx(id, form_flags); // menu_is_open can be 'false' when the popup is completely clipped (e.g. zero size display)
        else
            g.NextFormData.ClearFlags();          // we behave like Begin() and need to consume those values
        return menu_is_open;
    }

    // Tag menu as used. Next time BeginMenu() with same ID is called it will append to existing menu
    g.MenusIdSubmittedThisFrame.push_back(id);

    GHVec2 label_size = CalcTextSize(label, NULL, true);

    // Odd hack to allow hovering across menus of a same menu-set (otherwise we wouldn't be able to hover parent without always being a Child form)
    // This is only done for items for the menu set and not the full parent form.
    const bool menuset_is_open = IsRootOfOpenMenuSet();
    if (menuset_is_open)
        PushItemFlag(GHUIItemFlags_NoFormHoverableCheck, true);

    // The reference position stored in popup_pos will be used by Begin() to find a suitable position for the child menu,
    // However the final position is going to be different! It is chosen by FindBestFormPosForPopup().
    // e.g. Menus tend to overlap each other horizontally to amplify relative Z-ordering.
    GHVec2 popup_pos, pos = form->DC.CursorPos;
    PushID(label);
    if (!enabled)
        BeginDisabled();
    const GHUIMenuColumns* offsets = &form->DC.MenuColumns;
    bool pressed;

    // We use GHUISelectableFlags_NoSetKeyOwner to allow down on one menu item, move, up on another.
    const GHUISelectableFlags selectable_flags = GHUISelectableFlags_NoHoldingActiveID | GHUISelectableFlags_NoSetKeyOwner | GHUISelectableFlags_SelectOnClick | GHUISelectableFlags_DontClosePopups;
    if (form->DC.LayoutType == GHUILayoutType_Horizontal)
    {
        // Menu inside an horizontal menu bar
        // Selectable extend their highlight by half ItemSpacing in each direction.
        // For ChildMenu, the popup position will be overwritten by the call to FindBestFormPosForPopup() in Begin()
        popup_pos = GHVec2(pos.x - 1.0f - GH_TRUNC(style.ItemSpacing.x * 0.5f), pos.y - style.FramePadding.y + form->MenuBarHeight());
        form->DC.CursorPos.x += GH_TRUNC(style.ItemSpacing.x * 0.5f);
        PushStyleVar(GHUIStyleVar_ItemSpacing, GHVec2(style.ItemSpacing.x * 2.0f, style.ItemSpacing.y));
        float w = label_size.x;
        GHVec2 text_pos(form->DC.CursorPos.x + offsets->OffsetLabel, form->DC.CursorPos.y + form->DC.CurrLineTextBaseOffset);
        pressed = Selectable("", menu_is_open, selectable_flags, GHVec2(w, label_size.y));
        RenderText(text_pos, label);
        PopStyleVar();
        form->DC.CursorPos.x += GH_TRUNC(style.ItemSpacing.x * (-1.0f + 0.5f)); // -1 spacing to compensate the spacing added when Selectable() did a SameLine(). It would also work to call SameLine() ourselves after the PopStyleVar().
    }
    else
    {
        // Menu inside a regular/vertical menu
        // (In a typical menu form where all items are BeginMenu() or MenuItem() calls, extra_w will always be 0.0f.
        //  Only when they are other items sticking out we're going to add spacing, yet only register minimum width into the layout system.
        popup_pos = GHVec2(pos.x, pos.y - style.FormPadding.y);
        float icon_w = (icon && icon[0]) ? CalcTextSize(icon, NULL).x : 0.0f;
        float checkmark_w = GH_TRUNC(g.FontSize * 1.20f);
        float min_w = form->DC.MenuColumns.DeclColumns(icon_w, label_size.x, 0.0f, checkmark_w); // Feedback to next frame
        float extra_w = GHMax(0.0f, GetContentRegionAvail().x - min_w);
        GHVec2 text_pos(form->DC.CursorPos.x + offsets->OffsetLabel, form->DC.CursorPos.y + form->DC.CurrLineTextBaseOffset);
        pressed = Selectable("", menu_is_open, selectable_flags | GHUISelectableFlags_SpanAvailWidth, GHVec2(min_w, label_size.y));
        RenderText(text_pos, label);
        if (icon_w > 0.0f)
            RenderText(pos + GHVec2(offsets->OffsetIcon, 0.0f), icon);
        RenderArrow(form->DrawList, pos + GHVec2(offsets->OffsetMark + extra_w + g.FontSize * 0.30f, 0.0f), GetColorU32(GHUICol_Text), GHUIDir_Right);
    }
    if (!enabled)
        EndDisabled();

    const bool hovered = (g.HoveredId == id) && enabled && !g.NavDisableMouseHover;
    if (menuset_is_open)
        PopItemFlag();

    bool want_open = false;
    bool want_close = false;
    if (form->DC.LayoutType == GHUILayoutType_Vertical) // (form->Flags & (GHUIFormFlags_Popup|GHUIFormFlags_ChildMenu))
    {
        // Close menu when not hovering it anymore unless we are moving roughly in the direction of the menu
        // Implement http://bjk5.com/post/44698559168/breaking-down-amazons-mega-dropdown to avoid using timers, so menus feels more reactive.
        bool moving_toward_child_menu = false;
        GHUIPopupData* child_popup = (g.BeginPopupStack.Size < g.OpenPopupStack.Size) ? &g.OpenPopupStack[g.BeginPopupStack.Size] : NULL; // Popup candidate (testing below)
        GHUIForm* child_menu_form = (child_popup && child_popup->Form && child_popup->Form->ParentForm == form) ? child_popup->Form : NULL;
        if (g.HoveredForm == form && child_menu_form != NULL)
        {
            float ref_unit = g.FontSize; // FIXME-DPI
            float child_dir = (form->Pos.x < child_menu_form->Pos.x) ? 1.0f : -1.0f;
            GHRect next_form_rect = child_menu_form->Rect();
            GHVec2 ta = (g.IO.MousePos - g.IO.MouseDelta);
            GHVec2 tb = (child_dir > 0.0f) ? next_form_rect.GetTL() : next_form_rect.GetTR();
            GHVec2 tc = (child_dir > 0.0f) ? next_form_rect.GetBL() : next_form_rect.GetBR();
            float extra = GHClamp(GHFabs(ta.x - tb.x) * 0.30f, ref_unit * 0.5f, ref_unit * 2.5f);   // add a bit of extra slack.
            ta.x += child_dir * -0.5f;
            tb.x += child_dir * ref_unit;
            tc.x += child_dir * ref_unit;
            tb.y = ta.y + GHMax((tb.y - extra) - ta.y, -ref_unit * 8.0f);                           // triangle has maximum height to limit the slope and the bias toward large sub-menus
            tc.y = ta.y + GHMin((tc.y + extra) - ta.y, +ref_unit * 8.0f);
            moving_toward_child_menu = GHTriangleContainsPoint(ta, tb, tc, g.IO.MousePos);
            //GetForegroundDrawList()->AddTriangleFilled(ta, tb, tc, moving_toward_child_menu ? GH_COL32(0,128,0,128) : GH_COL32(128,0,0,128)); // [DEBUG]
        }

        // The 'HovereForm == form' check creates an inconsistency (e.g. moving away from menu slowly tends to hit same form, whereas moving away fast does not)
        // But we also need to not close the top-menu menu when moving over void. Perhaps we should extend the triangle check to a larger polygon.
        // (Remember to test this on BeginPopup("A")->BeginMenu("B") sequence which behaves slightly differently as B isn't a Child of A and hovering isn't shared.)
        if (menu_is_open && !hovered && g.HoveredForm == form && !moving_toward_child_menu && !g.NavDisableMouseHover && g.ActiveId == 0)
            want_close = true;

        // Open
        if (!menu_is_open && pressed) // Click/activate to open
            want_open = true;
        else if (!menu_is_open && hovered && !moving_toward_child_menu) // Hover to open
            want_open = true;
        if (g.NavId == id && g.NavMoveDir == GHUIDir_Right) // Nav-Right to open
        {
            want_open = true;
            NavMoveRequestCancel();
        }
    }
    else
    {
        // Menu bar
        if (menu_is_open && pressed && menuset_is_open) // Click an open menu again to close it
        {
            want_close = true;
            want_open = menu_is_open = false;
        }
        else if (pressed || (hovered && menuset_is_open && !menu_is_open)) // First click to open, then hover to open others
        {
            want_open = true;
        }
        else if (g.NavId == id && g.NavMoveDir == GHUIDir_Down) // Nav-Down to open
        {
            want_open = true;
            NavMoveRequestCancel();
        }
    }

    if (!enabled) // explicitly close if an open menu becomes disabled, facilitate users code a lot in pattern such as 'if (BeginMenu("options", has_object)) { ..use object.. }'
        want_close = true;
    if (want_close && IsPopupOpen(id, GHUIPopupFlags_None))
        ClosePopupToLevel(g.BeginPopupStack.Size, true);

    GHUI_TEST_ENGINE_ITEM_INFO(id, label, g.LastItemData.StatusFlags | GHUIItemStatusFlags_Openable | (menu_is_open ? GHUIItemStatusFlags_Opened : 0));
    PopID();

    if (want_open && !menu_is_open && g.OpenPopupStack.Size > g.BeginPopupStack.Size)
    {
        // Don't reopen/recycle same menu level in the same frame, first close the other menu and yield for a frame.
        OpenPopup(label);
    }
    else if (want_open)
    {
        menu_is_open = true;
        OpenPopup(label);
    }

    if (menu_is_open)
    {
        GHUILastItemData last_item_in_parent = g.LastItemData;
        SetNextFormPos(popup_pos, GHUICond_Always);                  // Note: misleading: the value will serve as reference for FindBestFormPosForPopup(), not actual pos.
        PushStyleVar(GHUIStyleVar_ChildRounding, style.PopupRounding); // First level will use _PopupRounding, subsequent will use _ChildRounding
        menu_is_open = BeginPopupEx(id, form_flags);                  // menu_is_open can be 'false' when the popup is completely clipped (e.g. zero size display)
        PopStyleVar();
        if (menu_is_open)
        {
            // Restore LastItemData so IsItemXXXX functions can work after BeginMenu()/EndMenu()
            // (This fixes using IsItemClicked() and IsItemHovered(), but IsItemHovered() also relies on its support for GHUIItemFlags_NoFormHoverableCheck)
            g.LastItemData = last_item_in_parent;
            if (g.HoveredForm == form)
                g.LastItemData.StatusFlags |= GHUIItemStatusFlags_HoveredForm;
        }
    }
    else
    {
        g.NextFormData.ClearFlags(); // We behave like Begin() and need to consume those values
    }

    return menu_is_open;
}

bool GHUI::BeginMenu(const char* label, bool enabled)
{
    return BeginMenuEx(label, NULL, enabled);
}

void GHUI::EndMenu()
{
    // Nav: When a left move request our menu failed, close ourselves.
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    GH_ASSERT(form->Flags & GHUIFormFlags_Popup);  // Mismatched BeginMenu()/EndMenu() calls
    GHUIForm* parent_form = form->ParentForm;  // Should always be != NULL is we passed assert.
    if (form->BeginCount == form->BeginCountPreviousFrame)
        if (g.NavMoveDir == GHUIDir_Left && NavMoveRequestButNoResultYet())
            if (g.NavForm && (g.NavForm->RootFormForNav == form) && parent_form->DC.LayoutType == GHUILayoutType_Vertical)
            {
                ClosePopupToLevel(g.BeginPopupStack.Size - 1, true);
                NavMoveRequestCancel();
            }

    EndPopup();
}

bool GHUI::MenuItemEx(const char* label, const char* icon, const char* shortcut, bool selected, bool enabled)
{
    GHUIForm* form = GetCurrentForm();
    if (form->SkipItems)
        return false;

    GHUIContext& g = *GGHUI;
    GHUIStyle& style = g.Style;
    GHVec2 pos = form->DC.CursorPos;
    GHVec2 label_size = CalcTextSize(label, NULL, true);

    // See BeginMenuEx() for comments about this.
    const bool menuset_is_open = IsRootOfOpenMenuSet();
    if (menuset_is_open)
        PushItemFlag(GHUIItemFlags_NoFormHoverableCheck, true);

    // We've been using the equivalent of GHUISelectableFlags_SetNavIdOnHover on all Selectable() since early Nav system days (commit 43ee5d73),
    // but I am unsure whether this should be kept at all. For now moved it to be an opt-in feature used by menus only.
    bool pressed;
    PushID(label);
    if (!enabled)
        BeginDisabled();

    // We use GHUISelectableFlags_NoSetKeyOwner to allow down on one menu item, move, up on another.
    const GHUISelectableFlags selectable_flags = GHUISelectableFlags_SelectOnRelease | GHUISelectableFlags_NoSetKeyOwner | GHUISelectableFlags_SetNavIdOnHover;
    const GHUIMenuColumns* offsets = &form->DC.MenuColumns;
    if (form->DC.LayoutType == GHUILayoutType_Horizontal)
    {
        // Mimic the exact layout spacing of BeginMenu() to allow MenuItem() inside a menu bar, which is a little misleading but may be useful
        // Note that in this situation: we don't render the shortcut, we render a highlight instead of the selected tick mark.
        float w = label_size.x;
        form->DC.CursorPos.x += GH_TRUNC(style.ItemSpacing.x * 0.5f);
        GHVec2 text_pos(form->DC.CursorPos.x + offsets->OffsetLabel, form->DC.CursorPos.y + form->DC.CurrLineTextBaseOffset);
        PushStyleVar(GHUIStyleVar_ItemSpacing, GHVec2(style.ItemSpacing.x * 2.0f, style.ItemSpacing.y));
        pressed = Selectable("", selected, selectable_flags, GHVec2(w, 0.0f));
        PopStyleVar();
        if (g.LastItemData.StatusFlags & GHUIItemStatusFlags_Visible)
            RenderText(text_pos, label);
        form->DC.CursorPos.x += GH_TRUNC(style.ItemSpacing.x * (-1.0f + 0.5f)); // -1 spacing to compensate the spacing added when Selectable() did a SameLine(). It would also work to call SameLine() ourselves after the PopStyleVar().
    }
    else
    {
        // Menu item inside a vertical menu
        // (In a typical menu form where all items are BeginMenu() or MenuItem() calls, extra_w will always be 0.0f.
        //  Only when they are other items sticking out we're going to add spacing, yet only register minimum width into the layout system.
        float icon_w = (icon && icon[0]) ? CalcTextSize(icon, NULL).x : 0.0f;
        float shortcut_w = (shortcut && shortcut[0]) ? CalcTextSize(shortcut, NULL).x : 0.0f;
        float checkmark_w = GH_TRUNC(g.FontSize * 1.20f);
        float min_w = form->DC.MenuColumns.DeclColumns(icon_w, label_size.x, shortcut_w, checkmark_w); // Feedback for next frame
        float stretch_w = GHMax(0.0f, GetContentRegionAvail().x - min_w);
        pressed = Selectable("", false, selectable_flags | GHUISelectableFlags_SpanAvailWidth, GHVec2(min_w, label_size.y));
        if (g.LastItemData.StatusFlags & GHUIItemStatusFlags_Visible)
        {
            RenderText(pos + GHVec2(offsets->OffsetLabel, 0.0f), label);
            if (icon_w > 0.0f)
                RenderText(pos + GHVec2(offsets->OffsetIcon, 0.0f), icon);
            if (shortcut_w > 0.0f)
            {
                PushStyleColor(GHUICol_Text, style.Colors[GHUICol_TextDisabled]);
                RenderText(pos + GHVec2(offsets->OffsetShortcut + stretch_w, 0.0f), shortcut, NULL, false);
                PopStyleColor();
            }
            if (selected)
                RenderCheckMark(form->DrawList, pos + GHVec2(offsets->OffsetMark + stretch_w + g.FontSize * 0.40f, g.FontSize * 0.134f * 0.5f), GetColorU32(GHUICol_Text), g.FontSize * 0.866f);
        }
    }
    GHUI_TEST_ENGINE_ITEM_INFO(g.LastItemData.ID, label, g.LastItemData.StatusFlags | GHUIItemStatusFlags_Checkable | (selected ? GHUIItemStatusFlags_Checked : 0));
    if (!enabled)
        EndDisabled();
    PopID();
    if (menuset_is_open)
        PopItemFlag();

    return pressed;
}

bool GHUI::MenuItem(const char* label, const char* shortcut, bool selected, bool enabled)
{
    return MenuItemEx(label, NULL, shortcut, selected, enabled);
}

bool GHUI::MenuItem(const char* label, const char* shortcut, bool* p_selected, bool enabled)
{
    if (MenuItemEx(label, NULL, shortcut, p_selected ? *p_selected : false, enabled))
    {
        if (p_selected)
            *p_selected = !*p_selected;
        return true;
    }
    return false;
}

//-------------------------------------------------------------------------
// [SECTION] Widgets: BeginTabBar, EndTabBar, etc.
//-------------------------------------------------------------------------
// - BeginTabBar()
// - BeginTabBarEx() [Internal]
// - EndTabBar()
// - TabBarLayout() [Internal]
// - TabBarCalcTabID() [Internal]
// - TabBarCalcMaxTabWidth() [Internal]
// - TabBarFindTabById() [Internal]
// - TabBarFindTabByOrder() [Internal]
// - TabBarGetCurrentTab() [Internal]
// - TabBarGetTabName() [Internal]
// - TabBarRemoveTab() [Internal]
// - TabBarCloseTab() [Internal]
// - TabBarScrollClamp() [Internal]
// - TabBarScrollToTab() [Internal]
// - TabBarQueueFocus() [Internal]
// - TabBarQueueReorder() [Internal]
// - TabBarProcessReorderFromMousePos() [Internal]
// - TabBarProcessReorder() [Internal]
// - TabBarScrollingButtons() [Internal]
// - TabBarTabListPopupButton() [Internal]
//-------------------------------------------------------------------------

struct GHUITabBarSection
{
    int                 TabCount;               // Number of tabs in this section.
    float               Width;                  // Sum of width of tabs in this section (after shrinking down)
    float               Spacing;                // Horizontal spacing at the end of the section.

    GHUITabBarSection() { memset(this, 0, sizeof(*this)); }
};

namespace GHUI
{
    static void             TabBarLayout(GHUITabBar* tab_bar);
    static GHU32            TabBarCalcTabID(GHUITabBar* tab_bar, const char* label, GHUIForm* docked_form);
    static float            TabBarCalcMaxTabWidth();
    static float            TabBarScrollClamp(GHUITabBar* tab_bar, float scrolling);
    static void             TabBarScrollToTab(GHUITabBar* tab_bar, GHUIID tab_id, GHUITabBarSection* sections);
    static GHUITabItem*    TabBarScrollingButtons(GHUITabBar* tab_bar);
    static GHUITabItem*    TabBarTabListPopupButton(GHUITabBar* tab_bar);
}

GHUITabBar::GHUITabBar()
{
    memset(this, 0, sizeof(*this));
    CurrFrameVisible = PrevFrameVisible = -1;
    LastTabItemIdx = -1;
}

static inline int TabItemGetSectionIdx(const GHUITabItem* tab)
{
    return (tab->Flags & GHUITabItemFlags_Leading) ? 0 : (tab->Flags & GHUITabItemFlags_Trailing) ? 2 : 1;
}

static int GHUI_CDECL TabItemComparerBySection(const void* lhs, const void* rhs)
{
    const GHUITabItem* a = (const GHUITabItem*)lhs;
    const GHUITabItem* b = (const GHUITabItem*)rhs;
    const int a_section = TabItemGetSectionIdx(a);
    const int b_section = TabItemGetSectionIdx(b);
    if (a_section != b_section)
        return a_section - b_section;
    return (int)(a->IndexDuringLayout - b->IndexDuringLayout);
}

static int GHUI_CDECL TabItemComparerByBeginOrder(const void* lhs, const void* rhs)
{
    const GHUITabItem* a = (const GHUITabItem*)lhs;
    const GHUITabItem* b = (const GHUITabItem*)rhs;
    return (int)(a->BeginOrder - b->BeginOrder);
}

static GHUITabBar* GetTabBarFromTabBarRef(const GHUIPtrOrIndex& ref)
{
    GHUIContext& g = *GGHUI;
    return ref.Ptr ? (GHUITabBar*)ref.Ptr : g.TabBars.GetByIndex(ref.Index);
}

static GHUIPtrOrIndex GetTabBarRefFromTabBar(GHUITabBar* tab_bar)
{
    GHUIContext& g = *GGHUI;
    if (g.TabBars.Contains(tab_bar))
        return GHUIPtrOrIndex(g.TabBars.GetIndex(tab_bar));
    return GHUIPtrOrIndex(tab_bar);
}

bool    GHUI::BeginTabBar(const char* str_id, GHUITabBarFlags flags)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    if (form->SkipItems)
        return false;

    GHUIID id = form->GetID(str_id);
    GHUITabBar* tab_bar = g.TabBars.GetOrAddByKey(id);
    GHRect tab_bar_bb = GHRect(form->DC.CursorPos.x, form->DC.CursorPos.y, form->WorkRect.Max.x, form->DC.CursorPos.y + g.FontSize + g.Style.FramePadding.y * 2);
    tab_bar->ID = id;
    tab_bar->SeparatorMinX = tab_bar->BarRect.Min.x - GH_TRUNC(form->FormPadding.x * 0.5f);
    tab_bar->SeparatorMaxX = tab_bar->BarRect.Max.x + GH_TRUNC(form->FormPadding.x * 0.5f);
    return BeginTabBarEx(tab_bar, tab_bar_bb, flags | GHUITabBarFlags_IsFocused);
}

bool    GHUI::BeginTabBarEx(GHUITabBar* tab_bar, const GHRect& tab_bar_bb, GHUITabBarFlags flags)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    if (form->SkipItems)
        return false;

    GH_ASSERT(tab_bar->ID != 0);
    if ((flags & GHUITabBarFlags_DockNode) == 0)
        PushOverrideID(tab_bar->ID);

    // Add to stack
    g.CurrentTabBarStack.push_back(GetTabBarRefFromTabBar(tab_bar));
    g.CurrentTabBar = tab_bar;

    // Append with multiple BeginTabBar()/EndTabBar() pairs.
    tab_bar->BackupCursorPos = form->DC.CursorPos;
    if (tab_bar->CurrFrameVisible == g.FrameCount)
    {
        form->DC.CursorPos = GHVec2(tab_bar->BarRect.Min.x, tab_bar->BarRect.Max.y + tab_bar->ItemSpacingY);
        tab_bar->BeginCount++;
        return true;
    }

    // Ensure correct ordering when toggling GHUITabBarFlags_Reorderable flag, or when a new tab was added while being not reorderable
    if ((flags & GHUITabBarFlags_Reorderable) != (tab_bar->Flags & GHUITabBarFlags_Reorderable) || (tab_bar->TabsAddedNew && !(flags & GHUITabBarFlags_Reorderable)))
        GHQsort(tab_bar->Tabs.Data, tab_bar->Tabs.Size, sizeof(GHUITabItem), TabItemComparerByBeginOrder);
    tab_bar->TabsAddedNew = false;

    // Flags
    if ((flags & GHUITabBarFlags_FittingPolicyMask_) == 0)
        flags |= GHUITabBarFlags_FittingPolicyDefault_;

    tab_bar->Flags = flags;
    tab_bar->BarRect = tab_bar_bb;
    tab_bar->WantLayout = true; // Layout will be done on the first call to ItemTab()
    tab_bar->PrevFrameVisible = tab_bar->CurrFrameVisible;
    tab_bar->CurrFrameVisible = g.FrameCount;
    tab_bar->PrevTabsContentsHeight = tab_bar->CurrTabsContentsHeight;
    tab_bar->CurrTabsContentsHeight = 0.0f;
    tab_bar->ItemSpacingY = g.Style.ItemSpacing.y;
    tab_bar->FramePadding = g.Style.FramePadding;
    tab_bar->TabsActiveCount = 0;
    tab_bar->LastTabItemIdx = -1;
    tab_bar->BeginCount = 1;

    // Set cursor pos in a way which only be used in the off-chance the user erroneously submits item before BeginTabItem(): items will overlap
    form->DC.CursorPos = GHVec2(tab_bar->BarRect.Min.x, tab_bar->BarRect.Max.y + tab_bar->ItemSpacingY);

    // Draw separator
    // (it would be misleading to draw this in EndTabBar() suggesting that it may be drawn over tabs, as tab bar are appendable)
    const GHU32 col = GetColorU32((flags & GHUITabBarFlags_IsFocused) ? GHUICol_TabActive : GHUICol_TabUnfocusedActive);
    if (g.Style.TabBarBorderSize > 0.0f)
    {
        const float y = tab_bar->BarRect.Max.y;
        form->DrawList->AddRectFilled(GHVec2(tab_bar->SeparatorMinX, y - g.Style.TabBarBorderSize), GHVec2(tab_bar->SeparatorMaxX, y), col);
    }
    return true;
}

void    GHUI::EndTabBar()
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    if (form->SkipItems)
        return;

    GHUITabBar* tab_bar = g.CurrentTabBar;
    if (tab_bar == NULL)
    {
        GH_ASSERT_USER_ERROR(tab_bar != NULL, "Mismatched BeginTabBar()/EndTabBar()!");
        return;
    }

    // Fallback in case no TabItem have been submitted
    if (tab_bar->WantLayout)
        TabBarLayout(tab_bar);

    // Restore the last visible height if no tab is visible, this reduce vertical flicker/movement when a tabs gets removed without calling SetTabItemClosed().
    const bool tab_bar_appearing = (tab_bar->PrevFrameVisible + 1 < g.FrameCount);
    if (tab_bar->VisibleTabWasSubmitted || tab_bar->VisibleTabId == 0 || tab_bar_appearing)
    {
        tab_bar->CurrTabsContentsHeight = GHMax(form->DC.CursorPos.y - tab_bar->BarRect.Max.y, tab_bar->CurrTabsContentsHeight);
        form->DC.CursorPos.y = tab_bar->BarRect.Max.y + tab_bar->CurrTabsContentsHeight;
    }
    else
    {
        form->DC.CursorPos.y = tab_bar->BarRect.Max.y + tab_bar->PrevTabsContentsHeight;
    }
    if (tab_bar->BeginCount > 1)
        form->DC.CursorPos = tab_bar->BackupCursorPos;

    tab_bar->LastTabItemIdx = -1;
    if ((tab_bar->Flags & GHUITabBarFlags_DockNode) == 0)
        PopID();

    g.CurrentTabBarStack.pop_back();
    g.CurrentTabBar = g.CurrentTabBarStack.empty() ? NULL : GetTabBarFromTabBarRef(g.CurrentTabBarStack.back());
}

// Scrolling happens only in the central section (leading/trailing sections are not scrolling)
static float TabBarCalcScrollableWidth(GHUITabBar* tab_bar, GHUITabBarSection* sections)
{
    return tab_bar->BarRect.GetWidth() - sections[0].Width - sections[2].Width - sections[1].Spacing;
}

// This is called only once a frame before by the first call to ItemTab()
// The reason we're not calling it in BeginTabBar() is to leave a chance to the user to call the SetTabItemClosed() functions.
static void GHUI::TabBarLayout(GHUITabBar* tab_bar)
{
    GHUIContext& g = *GGHUI;
    tab_bar->WantLayout = false;

    // Garbage collect by compacting list
    // Detect if we need to sort out tab list (e.g. in rare case where a tab changed section)
    int tab_dst_n = 0;
    bool need_sort_by_section = false;
    GHUITabBarSection sections[3]; // Layout sections: Leading, Central, Trailing
    for (int tab_src_n = 0; tab_src_n < tab_bar->Tabs.Size; tab_src_n++)
    {
        GHUITabItem* tab = &tab_bar->Tabs[tab_src_n];
        if (tab->LastFrameVisible < tab_bar->PrevFrameVisible || tab->WantClose)
        {
            // Remove tab
            if (tab_bar->VisibleTabId == tab->ID) { tab_bar->VisibleTabId = 0; }
            if (tab_bar->SelectedTabId == tab->ID) { tab_bar->SelectedTabId = 0; }
            if (tab_bar->NextSelectedTabId == tab->ID) { tab_bar->NextSelectedTabId = 0; }
            continue;
        }
        if (tab_dst_n != tab_src_n)
            tab_bar->Tabs[tab_dst_n] = tab_bar->Tabs[tab_src_n];

        tab = &tab_bar->Tabs[tab_dst_n];
        tab->IndexDuringLayout = (GHS16)tab_dst_n;

        // We will need sorting if tabs have changed section (e.g. moved from one of Leading/Central/Trailing to another)
        int curr_tab_section_n = TabItemGetSectionIdx(tab);
        if (tab_dst_n > 0)
        {
            GHUITabItem* prev_tab = &tab_bar->Tabs[tab_dst_n - 1];
            int prev_tab_section_n = TabItemGetSectionIdx(prev_tab);
            if (curr_tab_section_n == 0 && prev_tab_section_n != 0)
                need_sort_by_section = true;
            if (prev_tab_section_n == 2 && curr_tab_section_n != 2)
                need_sort_by_section = true;
        }

        sections[curr_tab_section_n].TabCount++;
        tab_dst_n++;
    }
    if (tab_bar->Tabs.Size != tab_dst_n)
        tab_bar->Tabs.resize(tab_dst_n);

    if (need_sort_by_section)
        GHQsort(tab_bar->Tabs.Data, tab_bar->Tabs.Size, sizeof(GHUITabItem), TabItemComparerBySection);

    // Calculate spacing between sections
    sections[0].Spacing = sections[0].TabCount > 0 && (sections[1].TabCount + sections[2].TabCount) > 0 ? g.Style.ItemInnerSpacing.x : 0.0f;
    sections[1].Spacing = sections[1].TabCount > 0 && sections[2].TabCount > 0 ? g.Style.ItemInnerSpacing.x : 0.0f;

    // Setup next selected tab
    GHUIID scroll_to_tab_id = 0;
    if (tab_bar->NextSelectedTabId)
    {
        tab_bar->SelectedTabId = tab_bar->NextSelectedTabId;
        tab_bar->NextSelectedTabId = 0;
        scroll_to_tab_id = tab_bar->SelectedTabId;
    }

    // Process order change request (we could probably process it when requested but it's just saner to do it in a single spot).
    if (tab_bar->ReorderRequestTabId != 0)
    {
        if (TabBarProcessReorder(tab_bar))
            if (tab_bar->ReorderRequestTabId == tab_bar->SelectedTabId)
                scroll_to_tab_id = tab_bar->ReorderRequestTabId;
        tab_bar->ReorderRequestTabId = 0;
    }

    // Tab List Popup (will alter tab_bar->BarRect and therefore the available width!)
    const bool tab_list_popup_button = (tab_bar->Flags & GHUITabBarFlags_TabListPopupButton) != 0;
    if (tab_list_popup_button)
        if (GHUITabItem* tab_to_select = TabBarTabListPopupButton(tab_bar)) // NB: Will alter BarRect.Min.x!
            scroll_to_tab_id = tab_bar->SelectedTabId = tab_to_select->ID;

    // Leading/Trailing tabs will be shrink only if central one aren't visible anymore, so layout the shrink data as: leading, trailing, central
    // (whereas our tabs are stored as: leading, central, trailing)
    int shrink_buffer_indexes[3] = { 0, sections[0].TabCount + sections[2].TabCount, sections[0].TabCount };
    g.ShrinkWidthBuffer.resize(tab_bar->Tabs.Size);

    // Compute ideal tabs widths + store them into shrink buffer
    GHUITabItem* most_recently_selected_tab = NULL;
    int curr_section_n = -1;
    bool found_selected_tab_id = false;
    for (int tab_n = 0; tab_n < tab_bar->Tabs.Size; tab_n++)
    {
        GHUITabItem* tab = &tab_bar->Tabs[tab_n];
        GH_ASSERT(tab->LastFrameVisible >= tab_bar->PrevFrameVisible);

        if ((most_recently_selected_tab == NULL || most_recently_selected_tab->LastFrameSelected < tab->LastFrameSelected) && !(tab->Flags & GHUITabItemFlags_Button))
            most_recently_selected_tab = tab;
        if (tab->ID == tab_bar->SelectedTabId)
            found_selected_tab_id = true;
        if (scroll_to_tab_id == 0 && g.NavJustMovedToId == tab->ID)
            scroll_to_tab_id = tab->ID;

        // Refresh tab width immediately, otherwise changes of style e.g. style.FramePadding.x would noticeably lag in the tab bar.
        // Additionally, when using TabBarAddTab() to manipulate tab bar order we occasionally insert new tabs that don't have a width yet,
        // and we cannot wait for the next BeginTabItem() call. We cannot compute this width within TabBarAddTab() because font size depends on the active form.
        const char* tab_name = TabBarGetTabName(tab_bar, tab);
        const bool has_close_button_or_unsaved_marker = (tab->Flags & GHUITabItemFlags_NoCloseButton) == 0 || (tab->Flags & GHUITabItemFlags_UnsavedDocument);
        tab->ContentWidth = (tab->RequestedWidth >= 0.0f) ? tab->RequestedWidth : TabItemCalcSize(tab_name, has_close_button_or_unsaved_marker).x;

        int section_n = TabItemGetSectionIdx(tab);
        GHUITabBarSection* section = &sections[section_n];
        section->Width += tab->ContentWidth + (section_n == curr_section_n ? g.Style.ItemInnerSpacing.x : 0.0f);
        curr_section_n = section_n;

        // Store data so we can build an array sorted by width if we need to shrink tabs down
        GH_MSVC_WARNING_SUPPRESS(6385);
        GHUIShrinkWidthItem* shrink_width_item = &g.ShrinkWidthBuffer[shrink_buffer_indexes[section_n]++];
        shrink_width_item->Index = tab_n;
        shrink_width_item->Width = shrink_width_item->InitialWidth = tab->ContentWidth;
        tab->Width = GHMax(tab->ContentWidth, 1.0f);
    }

    // Compute total ideal width (used for e.g. auto-resizing a form)
    tab_bar->WidthAllTabsIdeal = 0.0f;
    for (int section_n = 0; section_n < 3; section_n++)
        tab_bar->WidthAllTabsIdeal += sections[section_n].Width + sections[section_n].Spacing;

    // Horizontal scrolling buttons
    // (note that TabBarScrollButtons() will alter BarRect.Max.x)
    if ((tab_bar->WidthAllTabsIdeal > tab_bar->BarRect.GetWidth() && tab_bar->Tabs.Size > 1) && !(tab_bar->Flags & GHUITabBarFlags_NoTabListScrollingButtons) && (tab_bar->Flags & GHUITabBarFlags_FittingPolicyScroll))
        if (GHUITabItem* scroll_and_select_tab = TabBarScrollingButtons(tab_bar))
        {
            scroll_to_tab_id = scroll_and_select_tab->ID;
            if ((scroll_and_select_tab->Flags & GHUITabItemFlags_Button) == 0)
                tab_bar->SelectedTabId = scroll_to_tab_id;
        }

    // Shrink widths if full tabs don't fit in their allocated space
    float section_0_w = sections[0].Width + sections[0].Spacing;
    float section_1_w = sections[1].Width + sections[1].Spacing;
    float section_2_w = sections[2].Width + sections[2].Spacing;
    bool central_section_is_visible = (section_0_w + section_2_w) < tab_bar->BarRect.GetWidth();
    float width_excess;
    if (central_section_is_visible)
        width_excess = GHMax(section_1_w - (tab_bar->BarRect.GetWidth() - section_0_w - section_2_w), 0.0f); // Excess used to shrink central section
    else
        width_excess = (section_0_w + section_2_w) - tab_bar->BarRect.GetWidth(); // Excess used to shrink leading/trailing section

    // With GHUITabBarFlags_FittingPolicyScroll policy, we will only shrink leading/trailing if the central section is not visible anymore
    if (width_excess >= 1.0f && ((tab_bar->Flags & GHUITabBarFlags_FittingPolicyResizeDown) || !central_section_is_visible))
    {
        int shrink_data_count = (central_section_is_visible ? sections[1].TabCount : sections[0].TabCount + sections[2].TabCount);
        int shrink_data_offset = (central_section_is_visible ? sections[0].TabCount + sections[2].TabCount : 0);
        ShrinkWidths(g.ShrinkWidthBuffer.Data + shrink_data_offset, shrink_data_count, width_excess);

        // Apply shrunk values into tabs and sections
        for (int tab_n = shrink_data_offset; tab_n < shrink_data_offset + shrink_data_count; tab_n++)
        {
            GHUITabItem* tab = &tab_bar->Tabs[g.ShrinkWidthBuffer[tab_n].Index];
            float shrinked_width = GH_TRUNC(g.ShrinkWidthBuffer[tab_n].Width);
            if (shrinked_width < 0.0f)
                continue;

            shrinked_width = GHMax(1.0f, shrinked_width);
            int section_n = TabItemGetSectionIdx(tab);
            sections[section_n].Width -= (tab->Width - shrinked_width);
            tab->Width = shrinked_width;
        }
    }

    // Layout all active tabs
    int section_tab_index = 0;
    float tab_offset = 0.0f;
    tab_bar->WidthAllTabs = 0.0f;
    for (int section_n = 0; section_n < 3; section_n++)
    {
        GHUITabBarSection* section = &sections[section_n];
        if (section_n == 2)
            tab_offset = GHMin(GHMax(0.0f, tab_bar->BarRect.GetWidth() - section->Width), tab_offset);

        for (int tab_n = 0; tab_n < section->TabCount; tab_n++)
        {
            GHUITabItem* tab = &tab_bar->Tabs[section_tab_index + tab_n];
            tab->Offset = tab_offset;
            tab->NameOffset = -1;
            tab_offset += tab->Width + (tab_n < section->TabCount - 1 ? g.Style.ItemInnerSpacing.x : 0.0f);
        }
        tab_bar->WidthAllTabs += GHMax(section->Width + section->Spacing, 0.0f);
        tab_offset += section->Spacing;
        section_tab_index += section->TabCount;
    }

    // Clear name buffers
    tab_bar->TabsNames.Buf.resize(0);

    // If we have lost the selected tab, select the next most recently active one
    if (found_selected_tab_id == false)
        tab_bar->SelectedTabId = 0;
    if (tab_bar->SelectedTabId == 0 && tab_bar->NextSelectedTabId == 0 && most_recently_selected_tab != NULL)
        scroll_to_tab_id = tab_bar->SelectedTabId = most_recently_selected_tab->ID;

    // Lock in visible tab
    tab_bar->VisibleTabId = tab_bar->SelectedTabId;
    tab_bar->VisibleTabWasSubmitted = false;

    // Apply request requests
    if (scroll_to_tab_id != 0)
        TabBarScrollToTab(tab_bar, scroll_to_tab_id, sections);
    else if ((tab_bar->Flags & GHUITabBarFlags_FittingPolicyScroll) && IsMouseHoveringRect(tab_bar->BarRect.Min, tab_bar->BarRect.Max, true) && IsFormContentHoverable(g.CurrentForm))
    {
        const float wheel = g.IO.MouseWheelRequestAxisSwap ? g.IO.MouseWheel : g.IO.MouseWheelH;
        const GHUIKey wheel_key = g.IO.MouseWheelRequestAxisSwap ? GHUIKey_MouseWheelY : GHUIKey_MouseWheelX;
        if (TestKeyOwner(wheel_key, tab_bar->ID) && wheel != 0.0f)
        {
            const float scroll_step = wheel * TabBarCalcScrollableWidth(tab_bar, sections) / 3.0f;
            tab_bar->ScrollingTargetDistToVisibility = 0.0f;
            tab_bar->ScrollingTarget = TabBarScrollClamp(tab_bar, tab_bar->ScrollingTarget - scroll_step);
        }
        SetKeyOwner(wheel_key, tab_bar->ID);
    }

    // Update scrolling
    tab_bar->ScrollingAnim = TabBarScrollClamp(tab_bar, tab_bar->ScrollingAnim);
    tab_bar->ScrollingTarget = TabBarScrollClamp(tab_bar, tab_bar->ScrollingTarget);
    if (tab_bar->ScrollingAnim != tab_bar->ScrollingTarget)
    {
        // Scrolling speed adjust itself so we can always reach our target in 1/3 seconds.
        // Teleport if we are aiming far off the visible line
        tab_bar->ScrollingSpeed = GHMax(tab_bar->ScrollingSpeed, 70.0f * g.FontSize);
        tab_bar->ScrollingSpeed = GHMax(tab_bar->ScrollingSpeed, GHFabs(tab_bar->ScrollingTarget - tab_bar->ScrollingAnim) / 0.3f);
        const bool teleport = (tab_bar->PrevFrameVisible + 1 < g.FrameCount) || (tab_bar->ScrollingTargetDistToVisibility > 10.0f * g.FontSize);
        tab_bar->ScrollingAnim = teleport ? tab_bar->ScrollingTarget : GHLinearSweep(tab_bar->ScrollingAnim, tab_bar->ScrollingTarget, g.IO.DeltaTime * tab_bar->ScrollingSpeed);
    }
    else
    {
        tab_bar->ScrollingSpeed = 0.0f;
    }
    tab_bar->ScrollingRectMinX = tab_bar->BarRect.Min.x + sections[0].Width + sections[0].Spacing;
    tab_bar->ScrollingRectMaxX = tab_bar->BarRect.Max.x - sections[2].Width - sections[1].Spacing;

    // Actual layout in host form (we don't do it in BeginTabBar() so as not to waste an extra frame)
    GHUIForm* form = g.CurrentForm;
    form->DC.CursorPos = tab_bar->BarRect.Min;
    ItemSize(GHVec2(tab_bar->WidthAllTabs, tab_bar->BarRect.GetHeight()), tab_bar->FramePadding.y);
    form->DC.IdealMaxPos.x = GHMax(form->DC.IdealMaxPos.x, tab_bar->BarRect.Min.x + tab_bar->WidthAllTabsIdeal);
}

// Dockable forms uses Name/ID in the global namespace. Non-dockable items use the ID stack.
static GHU32   GHUI::TabBarCalcTabID(GHUITabBar* tab_bar, const char* label, GHUIForm* docked_form)
{
    GH_ASSERT(docked_form == NULL); // master branch only
    GH_UNUSED(docked_form);
    if (tab_bar->Flags & GHUITabBarFlags_DockNode)
    {
        GHUIID id = GHHashStr(label);
        KeepAliveID(id);
        return id;
    }
    else
    {
        GHUIForm* form = GGHUI->CurrentForm;
        return form->GetID(label);
    }
}

static float GHUI::TabBarCalcMaxTabWidth()
{
    GHUIContext& g = *GGHUI;
    return g.FontSize * 20.0f;
}

GHUITabItem* GHUI::TabBarFindTabByID(GHUITabBar* tab_bar, GHUIID tab_id)
{
    if (tab_id != 0)
        for (int n = 0; n < tab_bar->Tabs.Size; n++)
            if (tab_bar->Tabs[n].ID == tab_id)
                return &tab_bar->Tabs[n];
    return NULL;
}

// Order = visible order, not submission order! (which is tab->BeginOrder)
GHUITabItem* GHUI::TabBarFindTabByOrder(GHUITabBar* tab_bar, int order)
{
    if (order < 0 || order >= tab_bar->Tabs.Size)
        return NULL;
    return &tab_bar->Tabs[order];
}

GHUITabItem* GHUI::TabBarGetCurrentTab(GHUITabBar* tab_bar)
{
    if (tab_bar->LastTabItemIdx <= 0 || tab_bar->LastTabItemIdx >= tab_bar->Tabs.Size)
        return NULL;
    return &tab_bar->Tabs[tab_bar->LastTabItemIdx];
}

const char* GHUI::TabBarGetTabName(GHUITabBar* tab_bar, GHUITabItem* tab)
{
    if (tab->NameOffset == -1)
        return "N/A";
    GH_ASSERT(tab->NameOffset < tab_bar->TabsNames.Buf.Size);
    return tab_bar->TabsNames.Buf.Data + tab->NameOffset;
}

// The *TabId fields are already set by the docking system _before_ the actual TabItem was created, so we clear them regardless.
void GHUI::TabBarRemoveTab(GHUITabBar* tab_bar, GHUIID tab_id)
{
    if (GHUITabItem* tab = TabBarFindTabByID(tab_bar, tab_id))
        tab_bar->Tabs.erase(tab);
    if (tab_bar->VisibleTabId == tab_id)      { tab_bar->VisibleTabId = 0; }
    if (tab_bar->SelectedTabId == tab_id)     { tab_bar->SelectedTabId = 0; }
    if (tab_bar->NextSelectedTabId == tab_id) { tab_bar->NextSelectedTabId = 0; }
}

// Called on manual closure attempt
void GHUI::TabBarCloseTab(GHUITabBar* tab_bar, GHUITabItem* tab)
{
    if (tab->Flags & GHUITabItemFlags_Button)
        return; // A button appended with TabItemButton().

    if (!(tab->Flags & GHUITabItemFlags_UnsavedDocument))
    {
        // This will remove a frame of lag for selecting another tab on closure.
        // However we don't run it in the case where the 'Unsaved' flag is set, so user gets a chance to fully undo the closure
        tab->WantClose = true;
        if (tab_bar->VisibleTabId == tab->ID)
        {
            tab->LastFrameVisible = -1;
            tab_bar->SelectedTabId = tab_bar->NextSelectedTabId = 0;
        }
    }
    else
    {
        // Actually select before expecting closure attempt (on an UnsavedDocument tab user is expect to e.g. show a popup)
        if (tab_bar->VisibleTabId != tab->ID)
            TabBarQueueFocus(tab_bar, tab);
    }
}

static float GHUI::TabBarScrollClamp(GHUITabBar* tab_bar, float scrolling)
{
    scrolling = GHMin(scrolling, tab_bar->WidthAllTabs - tab_bar->BarRect.GetWidth());
    return GHMax(scrolling, 0.0f);
}

// Note: we may scroll to tab that are not selected! e.g. using keyboard arrow keys
static void GHUI::TabBarScrollToTab(GHUITabBar* tab_bar, GHUIID tab_id, GHUITabBarSection* sections)
{
    GHUITabItem* tab = TabBarFindTabByID(tab_bar, tab_id);
    if (tab == NULL)
        return;
    if (tab->Flags & GHUITabItemFlags_SectionMask_)
        return;

    GHUIContext& g = *GGHUI;
    float margin = g.FontSize * 1.0f; // When to scroll to make Tab N+1 visible always make a bit of N visible to suggest more scrolling area (since we don't have a scrollbar)
    int order = TabBarGetTabOrder(tab_bar, tab);

    // Scrolling happens only in the central section (leading/trailing sections are not scrolling)
    float scrollable_width = TabBarCalcScrollableWidth(tab_bar, sections);

    // We make all tabs positions all relative Sections[0].Width to make code simpler
    float tab_x1 = tab->Offset - sections[0].Width + (order > sections[0].TabCount - 1 ? -margin : 0.0f);
    float tab_x2 = tab->Offset - sections[0].Width + tab->Width + (order + 1 < tab_bar->Tabs.Size - sections[2].TabCount ? margin : 1.0f);
    tab_bar->ScrollingTargetDistToVisibility = 0.0f;
    if (tab_bar->ScrollingTarget > tab_x1 || (tab_x2 - tab_x1 >= scrollable_width))
    {
        // Scroll to the left
        tab_bar->ScrollingTargetDistToVisibility = GHMax(tab_bar->ScrollingAnim - tab_x2, 0.0f);
        tab_bar->ScrollingTarget = tab_x1;
    }
    else if (tab_bar->ScrollingTarget < tab_x2 - scrollable_width)
    {
        // Scroll to the right
        tab_bar->ScrollingTargetDistToVisibility = GHMax((tab_x1 - scrollable_width) - tab_bar->ScrollingAnim, 0.0f);
        tab_bar->ScrollingTarget = tab_x2 - scrollable_width;
    }
}

void GHUI::TabBarQueueFocus(GHUITabBar* tab_bar, GHUITabItem* tab)
{
    tab_bar->NextSelectedTabId = tab->ID;
}

void GHUI::TabBarQueueReorder(GHUITabBar* tab_bar, GHUITabItem* tab, int offset)
{
    GH_ASSERT(offset != 0);
    GH_ASSERT(tab_bar->ReorderRequestTabId == 0);
    tab_bar->ReorderRequestTabId = tab->ID;
    tab_bar->ReorderRequestOffset = (GHS16)offset;
}

void GHUI::TabBarQueueReorderFromMousePos(GHUITabBar* tab_bar, GHUITabItem* src_tab, GHVec2 mouse_pos)
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(tab_bar->ReorderRequestTabId == 0);
    if ((tab_bar->Flags & GHUITabBarFlags_Reorderable) == 0)
        return;

    const bool is_central_section = (src_tab->Flags & GHUITabItemFlags_SectionMask_) == 0;
    const float bar_offset = tab_bar->BarRect.Min.x - (is_central_section ? tab_bar->ScrollingTarget : 0);

    // Count number of contiguous tabs we are crossing over
    const int dir = (bar_offset + src_tab->Offset) > mouse_pos.x ? -1 : +1;
    const int src_idx = tab_bar->Tabs.index_from_ptr(src_tab);
    int dst_idx = src_idx;
    for (int i = src_idx; i >= 0 && i < tab_bar->Tabs.Size; i += dir)
    {
        // Reordered tabs must share the same section
        const GHUITabItem* dst_tab = &tab_bar->Tabs[i];
        if (dst_tab->Flags & GHUITabItemFlags_NoReorder)
            break;
        if ((dst_tab->Flags & GHUITabItemFlags_SectionMask_) != (src_tab->Flags & GHUITabItemFlags_SectionMask_))
            break;
        dst_idx = i;

        // Include spacing after tab, so when mouse cursor is between tabs we would not continue checking further tabs that are not hovered.
        const float x1 = bar_offset + dst_tab->Offset - g.Style.ItemInnerSpacing.x;
        const float x2 = bar_offset + dst_tab->Offset + dst_tab->Width + g.Style.ItemInnerSpacing.x;
        //GetForegroundDrawList()->AddRect(GHVec2(x1, tab_bar->BarRect.Min.y), GHVec2(x2, tab_bar->BarRect.Max.y), GH_COL32(255, 0, 0, 255));
        if ((dir < 0 && mouse_pos.x > x1) || (dir > 0 && mouse_pos.x < x2))
            break;
    }

    if (dst_idx != src_idx)
        TabBarQueueReorder(tab_bar, src_tab, dst_idx - src_idx);
}

bool GHUI::TabBarProcessReorder(GHUITabBar* tab_bar)
{
    GHUITabItem* tab1 = TabBarFindTabByID(tab_bar, tab_bar->ReorderRequestTabId);
    if (tab1 == NULL || (tab1->Flags & GHUITabItemFlags_NoReorder))
        return false;

    //GH_ASSERT(tab_bar->Flags & GHUITabBarFlags_Reorderable); // <- this may happen when using debug tools
    int tab2_order = TabBarGetTabOrder(tab_bar, tab1) + tab_bar->ReorderRequestOffset;
    if (tab2_order < 0 || tab2_order >= tab_bar->Tabs.Size)
        return false;

    // Reordered tabs must share the same section
    // (Note: TabBarQueueReorderFromMousePos() also has a similar test but since we allow direct calls to TabBarQueueReorder() we do it here too)
    GHUITabItem* tab2 = &tab_bar->Tabs[tab2_order];
    if (tab2->Flags & GHUITabItemFlags_NoReorder)
        return false;
    if ((tab1->Flags & GHUITabItemFlags_SectionMask_) != (tab2->Flags & GHUITabItemFlags_SectionMask_))
        return false;

    GHUITabItem item_tmp = *tab1;
    GHUITabItem* src_tab = (tab_bar->ReorderRequestOffset > 0) ? tab1 + 1 : tab2;
    GHUITabItem* dst_tab = (tab_bar->ReorderRequestOffset > 0) ? tab1 : tab2 + 1;
    const int move_count = (tab_bar->ReorderRequestOffset > 0) ? tab_bar->ReorderRequestOffset : -tab_bar->ReorderRequestOffset;
    memmove(dst_tab, src_tab, move_count * sizeof(GHUITabItem));
    *tab2 = item_tmp;

    if (tab_bar->Flags & GHUITabBarFlags_SaveSettings)
        MarkIniSettingsDirty();
    return true;
}

static GHUITabItem* GHUI::TabBarScrollingButtons(GHUITabBar* tab_bar)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;

    const GHVec2 arrow_button_size(g.FontSize - 2.0f, g.FontSize + g.Style.FramePadding.y * 2.0f);
    const float scrolling_buttons_width = arrow_button_size.x * 2.0f;

    const GHVec2 backup_cursor_pos = form->DC.CursorPos;
    //form->DrawList->AddRect(GHVec2(tab_bar->BarRect.Max.x - scrolling_buttons_width, tab_bar->BarRect.Min.y), GHVec2(tab_bar->BarRect.Max.x, tab_bar->BarRect.Max.y), GH_COL32(255,0,0,255));

    int select_dir = 0;
    GHVec4 arrow_col = g.Style.Colors[GHUICol_Text];
    arrow_col.w *= 0.5f;

    PushStyleColor(GHUICol_Text, arrow_col);
    PushStyleColor(GHUICol_Button, GHVec4(0, 0, 0, 0));
    const float backup_repeat_delay = g.IO.KeyRepeatDelay;
    const float backup_repeat_rate = g.IO.KeyRepeatRate;
    g.IO.KeyRepeatDelay = 0.250f;
    g.IO.KeyRepeatRate = 0.200f;
    float x = GHMax(tab_bar->BarRect.Min.x, tab_bar->BarRect.Max.x - scrolling_buttons_width);
    form->DC.CursorPos = GHVec2(x, tab_bar->BarRect.Min.y);
    if (ArrowButtonEx("##<", GHUIDir_Left, arrow_button_size, GHUIButtonFlags_PressedOnClick | GHUIButtonFlags_Repeat))
        select_dir = -1;
    form->DC.CursorPos = GHVec2(x + arrow_button_size.x, tab_bar->BarRect.Min.y);
    if (ArrowButtonEx("##>", GHUIDir_Right, arrow_button_size, GHUIButtonFlags_PressedOnClick | GHUIButtonFlags_Repeat))
        select_dir = +1;
    PopStyleColor(2);
    g.IO.KeyRepeatRate = backup_repeat_rate;
    g.IO.KeyRepeatDelay = backup_repeat_delay;

    GHUITabItem* tab_to_scroll_to = NULL;
    if (select_dir != 0)
        if (GHUITabItem* tab_item = TabBarFindTabByID(tab_bar, tab_bar->SelectedTabId))
        {
            int selected_order = TabBarGetTabOrder(tab_bar, tab_item);
            int target_order = selected_order + select_dir;

            // Skip tab item buttons until another tab item is found or end is reached
            while (tab_to_scroll_to == NULL)
            {
                // If we are at the end of the list, still scroll to make our tab visible
                tab_to_scroll_to = &tab_bar->Tabs[(target_order >= 0 && target_order < tab_bar->Tabs.Size) ? target_order : selected_order];

                // Cross through buttons
                // (even if first/last item is a button, return it so we can update the scroll)
                if (tab_to_scroll_to->Flags & GHUITabItemFlags_Button)
                {
                    target_order += select_dir;
                    selected_order += select_dir;
                    tab_to_scroll_to = (target_order < 0 || target_order >= tab_bar->Tabs.Size) ? tab_to_scroll_to : NULL;
                }
            }
        }
    form->DC.CursorPos = backup_cursor_pos;
    tab_bar->BarRect.Max.x -= scrolling_buttons_width + 1.0f;

    return tab_to_scroll_to;
}

static GHUITabItem* GHUI::TabBarTabListPopupButton(GHUITabBar* tab_bar)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;

    // We use g.Style.FramePadding.y to match the square ArrowButton size
    const float tab_list_popup_button_width = g.FontSize + g.Style.FramePadding.y;
    const GHVec2 backup_cursor_pos = form->DC.CursorPos;
    form->DC.CursorPos = GHVec2(tab_bar->BarRect.Min.x - g.Style.FramePadding.y, tab_bar->BarRect.Min.y);
    tab_bar->BarRect.Min.x += tab_list_popup_button_width;

    GHVec4 arrow_col = g.Style.Colors[GHUICol_Text];
    arrow_col.w *= 0.5f;
    PushStyleColor(GHUICol_Text, arrow_col);
    PushStyleColor(GHUICol_Button, GHVec4(0, 0, 0, 0));
    bool open = BeginCombo("##v", NULL, GHUIComboFlags_NoPreview | GHUIComboFlags_HeightLargest);
    PopStyleColor(2);

    GHUITabItem* tab_to_select = NULL;
    if (open)
    {
        for (int tab_n = 0; tab_n < tab_bar->Tabs.Size; tab_n++)
        {
            GHUITabItem* tab = &tab_bar->Tabs[tab_n];
            if (tab->Flags & GHUITabItemFlags_Button)
                continue;

            const char* tab_name = TabBarGetTabName(tab_bar, tab);
            if (Selectable(tab_name, tab_bar->SelectedTabId == tab->ID))
                tab_to_select = tab;
        }
        EndCombo();
    }

    form->DC.CursorPos = backup_cursor_pos;
    return tab_to_select;
}

//-------------------------------------------------------------------------
// [SECTION] Widgets: BeginTabItem, EndTabItem, etc.
//-------------------------------------------------------------------------
// - BeginTabItem()
// - EndTabItem()
// - TabItemButton()
// - TabItemEx() [Internal]
// - SetTabItemClosed()
// - TabItemCalcSize() [Internal]
// - TabItemBackground() [Internal]
// - TabItemLabelAndCloseButton() [Internal]
//-------------------------------------------------------------------------

bool    GHUI::BeginTabItem(const char* label, bool* p_open, GHUITabItemFlags flags)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    if (form->SkipItems)
        return false;

    GHUITabBar* tab_bar = g.CurrentTabBar;
    if (tab_bar == NULL)
    {
        GH_ASSERT_USER_ERROR(tab_bar, "Needs to be called between BeginTabBar() and EndTabBar()!");
        return false;
    }
    GH_ASSERT(!(flags & GHUITabItemFlags_Button)); // BeginTabItem() Can't be used with button flags, use TabItemButton() instead!

    bool ret = TabItemEx(tab_bar, label, p_open, flags, NULL);
    if (ret && !(flags & GHUITabItemFlags_NoPushId))
    {
        GHUITabItem* tab = &tab_bar->Tabs[tab_bar->LastTabItemIdx];
        PushOverrideID(tab->ID); // We already hashed 'label' so push into the ID stack directly instead of doing another hash through PushID(label)
    }
    return ret;
}

void    GHUI::EndTabItem()
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    if (form->SkipItems)
        return;

    GHUITabBar* tab_bar = g.CurrentTabBar;
    if (tab_bar == NULL)
    {
        GH_ASSERT_USER_ERROR(tab_bar != NULL, "Needs to be called between BeginTabBar() and EndTabBar()!");
        return;
    }
    GH_ASSERT(tab_bar->LastTabItemIdx >= 0);
    GHUITabItem* tab = &tab_bar->Tabs[tab_bar->LastTabItemIdx];
    if (!(tab->Flags & GHUITabItemFlags_NoPushId))
        PopID();
}

bool    GHUI::TabItemButton(const char* label, GHUITabItemFlags flags)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    if (form->SkipItems)
        return false;

    GHUITabBar* tab_bar = g.CurrentTabBar;
    if (tab_bar == NULL)
    {
        GH_ASSERT_USER_ERROR(tab_bar != NULL, "Needs to be called between BeginTabBar() and EndTabBar()!");
        return false;
    }
    return TabItemEx(tab_bar, label, NULL, flags | GHUITabItemFlags_Button | GHUITabItemFlags_NoReorder, NULL);
}

bool    GHUI::TabItemEx(GHUITabBar* tab_bar, const char* label, bool* p_open, GHUITabItemFlags flags, GHUIForm* docked_form)
{
    // Layout whole tab bar if not already done
    GHUIContext& g = *GGHUI;
    if (tab_bar->WantLayout)
    {
        GHUINextItemData backup_next_item_data = g.NextItemData;
        TabBarLayout(tab_bar);
        g.NextItemData = backup_next_item_data;
    }
    GHUIForm* form = g.CurrentForm;
    if (form->SkipItems)
        return false;

    const GHUIStyle& style = g.Style;
    const GHUIID id = TabBarCalcTabID(tab_bar, label, docked_form);

    // If the user called us with *p_open == false, we early out and don't render.
    // We make a call to ItemAdd() so that attempts to use a contextual popup menu with an implicit ID won't use an older ID.
    GHUI_TEST_ENGINE_ITEM_INFO(id, label, g.LastItemData.StatusFlags);
    if (p_open && !*p_open)
    {
        ItemAdd(GHRect(), id, NULL, GHUIItemFlags_NoNav);
        return false;
    }

    GH_ASSERT(!p_open || !(flags & GHUITabItemFlags_Button));
    GH_ASSERT((flags & (GHUITabItemFlags_Leading | GHUITabItemFlags_Trailing)) != (GHUITabItemFlags_Leading | GHUITabItemFlags_Trailing)); // Can't use both Leading and Trailing

    // Store into GHUITabItemFlags_NoCloseButton, also honor GHUITabItemFlags_NoCloseButton passed by user (although not documented)
    if (flags & GHUITabItemFlags_NoCloseButton)
        p_open = NULL;
    else if (p_open == NULL)
        flags |= GHUITabItemFlags_NoCloseButton;

    // Acquire tab data
    GHUITabItem* tab = TabBarFindTabByID(tab_bar, id);
    bool tab_is_new = false;
    if (tab == NULL)
    {
        tab_bar->Tabs.push_back(GHUITabItem());
        tab = &tab_bar->Tabs.back();
        tab->ID = id;
        tab_bar->TabsAddedNew = tab_is_new = true;
    }
    tab_bar->LastTabItemIdx = (GHS16)tab_bar->Tabs.index_from_ptr(tab);

    // Calculate tab contents size
    GHVec2 size = TabItemCalcSize(label, (p_open != NULL) || (flags & GHUITabItemFlags_UnsavedDocument));
    tab->RequestedWidth = -1.0f;
    if (g.NextItemData.Flags & GHUINextItemDataFlags_HasWidth)
        size.x = tab->RequestedWidth = g.NextItemData.Width;
    if (tab_is_new)
        tab->Width = GHMax(1.0f, size.x);
    tab->ContentWidth = size.x;
    tab->BeginOrder = tab_bar->TabsActiveCount++;

    const bool tab_bar_appearing = (tab_bar->PrevFrameVisible + 1 < g.FrameCount);
    const bool tab_bar_focused = (tab_bar->Flags & GHUITabBarFlags_IsFocused) != 0;
    const bool tab_appearing = (tab->LastFrameVisible + 1 < g.FrameCount);
    const bool tab_just_unsaved = (flags & GHUITabItemFlags_UnsavedDocument) && !(tab->Flags & GHUITabItemFlags_UnsavedDocument);
    const bool is_tab_button = (flags & GHUITabItemFlags_Button) != 0;
    tab->LastFrameVisible = g.FrameCount;
    tab->Flags = flags;

    // Append name _WITH_ the zero-terminator
    if (docked_form != NULL)
    {
        GH_ASSERT(docked_form == NULL); // master branch only
    }
    else
    {
        tab->NameOffset = (GHS32)tab_bar->TabsNames.size();
        tab_bar->TabsNames.append(label, label + strlen(label) + 1);
    }

    // Update selected tab
    if (!is_tab_button)
    {
        if (tab_appearing && (tab_bar->Flags & GHUITabBarFlags_AutoSelectNewTabs) && tab_bar->NextSelectedTabId == 0)
            if (!tab_bar_appearing || tab_bar->SelectedTabId == 0)
                TabBarQueueFocus(tab_bar, tab); // New tabs gets activated
        if ((flags & GHUITabItemFlags_SetSelected) && (tab_bar->SelectedTabId != id)) // _SetSelected can only be passed on explicit tab bar
            TabBarQueueFocus(tab_bar, tab);
    }

    // Lock visibility
    // (Note: tab_contents_visible != tab_selected... because CTRL+TAB operations may preview some tabs without selecting them!)
    bool tab_contents_visible = (tab_bar->VisibleTabId == id);
    if (tab_contents_visible)
        tab_bar->VisibleTabWasSubmitted = true;

    // On the very first frame of a tab bar we let first tab contents be visible to minimize appearing glitches
    if (!tab_contents_visible && tab_bar->SelectedTabId == 0 && tab_bar_appearing)
        if (tab_bar->Tabs.Size == 1 && !(tab_bar->Flags & GHUITabBarFlags_AutoSelectNewTabs))
            tab_contents_visible = true;

    // Note that tab_is_new is not necessarily the same as tab_appearing! When a tab bar stops being submitted
    // and then gets submitted again, the tabs will have 'tab_appearing=true' but 'tab_is_new=false'.
    if (tab_appearing && (!tab_bar_appearing || tab_is_new))
    {
        ItemAdd(GHRect(), id, NULL, GHUIItemFlags_NoNav);
        if (is_tab_button)
            return false;
        return tab_contents_visible;
    }

    if (tab_bar->SelectedTabId == id)
        tab->LastFrameSelected = g.FrameCount;

    // Backup current layout position
    const GHVec2 backup_main_cursor_pos = form->DC.CursorPos;

    // Layout
    const bool is_central_section = (tab->Flags & GHUITabItemFlags_SectionMask_) == 0;
    size.x = tab->Width;
    if (is_central_section)
        form->DC.CursorPos = tab_bar->BarRect.Min + GHVec2(GH_TRUNC(tab->Offset - tab_bar->ScrollingAnim), 0.0f);
    else
        form->DC.CursorPos = tab_bar->BarRect.Min + GHVec2(tab->Offset, 0.0f);
    GHVec2 pos = form->DC.CursorPos;
    GHRect bb(pos, pos + size);

    // We don't have CPU clipping primitives to clip the CloseButton (until it becomes a texture), so need to add an extra draw call (temporary in the case of vertical animation)
    const bool want_clip_rect = is_central_section && (bb.Min.x < tab_bar->ScrollingRectMinX || bb.Max.x > tab_bar->ScrollingRectMaxX);
    if (want_clip_rect)
        PushClipRect(GHVec2(GHMax(bb.Min.x, tab_bar->ScrollingRectMinX), bb.Min.y - 1), GHVec2(tab_bar->ScrollingRectMaxX, bb.Max.y), true);

    GHVec2 backup_cursor_max_pos = form->DC.CursorMaxPos;
    ItemSize(bb.GetSize(), style.FramePadding.y);
    form->DC.CursorMaxPos = backup_cursor_max_pos;

    if (!ItemAdd(bb, id))
    {
        if (want_clip_rect)
            PopClipRect();
        form->DC.CursorPos = backup_main_cursor_pos;
        return tab_contents_visible;
    }

    // Click to Select a tab
    // Allow the close button to overlap
    GHUIButtonFlags button_flags = ((is_tab_button ? GHUIButtonFlags_PressedOnClickRelease : GHUIButtonFlags_PressedOnClick) | GHUIButtonFlags_AllowOverlap);
    if (g.DragDropActive)
        button_flags |= GHUIButtonFlags_PressedOnDragDropHold;
    bool hovered, held;
    bool pressed = ButtonBehavior(bb, id, &hovered, &held, button_flags);
    if (pressed && !is_tab_button)
        TabBarQueueFocus(tab_bar, tab);

    // Drag and drop: re-order tabs
    if (held && !tab_appearing && IsMouseDragging(0))
    {
        if (!g.DragDropActive && (tab_bar->Flags & GHUITabBarFlags_Reorderable))
        {
            // While moving a tab it will jump on the other side of the mouse, so we also test for MouseDelta.x
            if (g.IO.MouseDelta.x < 0.0f && g.IO.MousePos.x < bb.Min.x)
            {
                TabBarQueueReorderFromMousePos(tab_bar, tab, g.IO.MousePos);
            }
            else if (g.IO.MouseDelta.x > 0.0f && g.IO.MousePos.x > bb.Max.x)
            {
                TabBarQueueReorderFromMousePos(tab_bar, tab, g.IO.MousePos);
            }
        }
    }

#if 0
    if (hovered && g.HoveredIdNotActiveTimer > TOOLTIP_DELAY && bb.GetWidth() < tab->ContentWidth)
    {
        // Enlarge tab display when hovering
        bb.Max.x = bb.Min.x + GH_TRUNC(GHLerp(bb.GetWidth(), tab->ContentWidth, GHSaturate((g.HoveredIdNotActiveTimer - 0.40f) * 6.0f)));
        display_draw_list = GetForegroundDrawList(form);
        TabItemBackground(display_draw_list, bb, flags, GetColorU32(GHUICol_TitleBgActive));
    }
#endif

    // Render tab shape
    GHDrawList* display_draw_list = form->DrawList;
    const GHU32 tab_col = GetColorU32((held || hovered) ? GHUICol_TabHovered : tab_contents_visible ? (tab_bar_focused ? GHUICol_TabActive : GHUICol_TabUnfocusedActive) : (tab_bar_focused ? GHUICol_Tab : GHUICol_TabUnfocused));
    TabItemBackground(display_draw_list, bb, flags, tab_col);
    RenderNavHighlight(bb, id);

    // Select with right mouse button. This is so the common idiom for context menu automatically highlight the current widget.
    const bool hovered_unblocked = IsItemHovered(GHUIHoveredFlags_AllowWhenBlockedByPopup);
    if (hovered_unblocked && (IsMouseClicked(1) || IsMouseReleased(1)) && !is_tab_button)
        TabBarQueueFocus(tab_bar, tab);

    if (tab_bar->Flags & GHUITabBarFlags_NoCloseWithMiddleMouseButton)
        flags |= GHUITabItemFlags_NoCloseWithMiddleMouseButton;

    // Render tab label, process close button
    const GHUIID close_button_id = p_open ? GetIDWithSeed("#CLOSE", NULL, id) : 0;
    bool just_closed;
    bool text_clipped;
    TabItemLabelAndCloseButton(display_draw_list, bb, tab_just_unsaved ? (flags & ~GHUITabItemFlags_UnsavedDocument) : flags, tab_bar->FramePadding, label, id, close_button_id, tab_contents_visible, &just_closed, &text_clipped);
    if (just_closed && p_open != NULL)
    {
        *p_open = false;
        TabBarCloseTab(tab_bar, tab);
    }

    // Restore main form position so user can draw there
    if (want_clip_rect)
        PopClipRect();
    form->DC.CursorPos = backup_main_cursor_pos;

    // Tooltip
    // (Won't work over the close button because ItemOverlap systems messes up with HoveredIdTimer-> seems ok)
    // (We test IsItemHovered() to discard e.g. when another item is active or drag and drop over the tab bar, which g.HoveredId ignores)
    // FIXME: This is a mess.
    // FIXME: We may want disabled tab to still display the tooltip?
    if (text_clipped && g.HoveredId == id && !held)
        if (!(tab_bar->Flags & GHUITabBarFlags_NoTooltip) && !(tab->Flags & GHUITabItemFlags_NoTooltip))
            SetItemTooltip("%.*s", (int)(FindRenderedTextEnd(label) - label), label);

    GH_ASSERT(!is_tab_button || !(tab_bar->SelectedTabId == tab->ID && is_tab_button)); // TabItemButton should not be selected
    if (is_tab_button)
        return pressed;
    return tab_contents_visible;
}

// [Public] This is call is 100% optional but it allows to remove some one-frame glitches when a tab has been unexpectedly removed.
// To use it to need to call the function SetTabItemClosed() between BeginTabBar() and EndTabBar().
// Tabs closed by the close button will automatically be flagged to avoid this issue.
void    GHUI::SetTabItemClosed(const char* label)
{
    GHUIContext& g = *GGHUI;
    bool is_within_manual_tab_bar = g.CurrentTabBar && !(g.CurrentTabBar->Flags & GHUITabBarFlags_DockNode);
    if (is_within_manual_tab_bar)
    {
        GHUITabBar* tab_bar = g.CurrentTabBar;
        GHUIID tab_id = TabBarCalcTabID(tab_bar, label, NULL);
        if (GHUITabItem* tab = TabBarFindTabByID(tab_bar, tab_id))
            tab->WantClose = true; // Will be processed by next call to TabBarLayout()
    }
}

GHVec2 GHUI::TabItemCalcSize(const char* label, bool has_close_button_or_unsaved_marker)
{
    GHUIContext& g = *GGHUI;
    GHVec2 label_size = CalcTextSize(label, NULL, true);
    GHVec2 size = GHVec2(label_size.x + g.Style.FramePadding.x, label_size.y + g.Style.FramePadding.y * 2.0f);
    if (has_close_button_or_unsaved_marker)
        size.x += g.Style.FramePadding.x + (g.Style.ItemInnerSpacing.x + g.FontSize); // We use Y intentionally to fit the close button circle.
    else
        size.x += g.Style.FramePadding.x + 1.0f;
    return GHVec2(GHMin(size.x, TabBarCalcMaxTabWidth()), size.y);
}

GHVec2 GHUI::TabItemCalcSize(GHUIForm*)
{
    GH_ASSERT(0); // This function exists to facilitate merge with 'docking' branch.
    return GHVec2(0.0f, 0.0f);
}

void GHUI::TabItemBackground(GHDrawList* draw_list, const GHRect& bb, GHUITabItemFlags flags, GHU32 col)
{
    // While rendering tabs, we trim 1 pixel off the top of our bounding box so they can fit within a regular frame height while looking "detached" from it.
    GHUIContext& g = *GGHUI;
    const float width = bb.GetWidth();
    GH_UNUSED(flags);
    GH_ASSERT(width > 0.0f);
    const float rounding = GHMax(0.0f, GHMin((flags & GHUITabItemFlags_Button) ? g.Style.FrameRounding : g.Style.TabRounding, width * 0.5f - 1.0f));
    const float y1 = bb.Min.y + 1.0f;
    const float y2 = bb.Max.y - g.Style.TabBarBorderSize;
    draw_list->PathLineTo(GHVec2(bb.Min.x, y2));
    draw_list->PathArcToFast(GHVec2(bb.Min.x + rounding, y1 + rounding), rounding, 6, 9);
    draw_list->PathArcToFast(GHVec2(bb.Max.x - rounding, y1 + rounding), rounding, 9, 12);
    draw_list->PathLineTo(GHVec2(bb.Max.x, y2));
    draw_list->PathFillConvex(col);
    if (g.Style.TabBorderSize > 0.0f)
    {
        draw_list->PathLineTo(GHVec2(bb.Min.x + 0.5f, y2));
        draw_list->PathArcToFast(GHVec2(bb.Min.x + rounding + 0.5f, y1 + rounding + 0.5f), rounding, 6, 9);
        draw_list->PathArcToFast(GHVec2(bb.Max.x - rounding - 0.5f, y1 + rounding + 0.5f), rounding, 9, 12);
        draw_list->PathLineTo(GHVec2(bb.Max.x - 0.5f, y2));
        draw_list->PathStroke(GetColorU32(GHUICol_Border), 0, g.Style.TabBorderSize);
    }
}

// Render text label (with custom clipping) + Unsaved Document marker + Close Button logic
// We tend to lock style.FramePadding for a given tab-bar, hence the 'frame_padding' parameter.
void GHUI::TabItemLabelAndCloseButton(GHDrawList* draw_list, const GHRect& bb, GHUITabItemFlags flags, GHVec2 frame_padding, const char* label, GHUIID tab_id, GHUIID close_button_id, bool is_contents_visible, bool* out_just_closed, bool* out_text_clipped)
{
    GHUIContext& g = *GGHUI;
    GHVec2 label_size = CalcTextSize(label, NULL, true);

    if (out_just_closed)
        *out_just_closed = false;
    if (out_text_clipped)
        *out_text_clipped = false;

    if (bb.GetWidth() <= 1.0f)
        return;

    // In Style V2 we'll have full override of all colors per state (e.g. focused, selected)
    // But right now if you want to alter text color of tabs this is what you need to do.
#if 0
    const float backup_alpha = g.Style.Alpha;
    if (!is_contents_visible)
        g.Style.Alpha *= 0.7f;
#endif

    // Render text label (with clipping + alpha gradient) + unsaved marker
    GHRect text_pixel_clip_bb(bb.Min.x + frame_padding.x, bb.Min.y + frame_padding.y, bb.Max.x - frame_padding.x, bb.Max.y);
    GHRect text_ellipsis_clip_bb = text_pixel_clip_bb;

    // Return clipped state ignoring the close button
    if (out_text_clipped)
    {
        *out_text_clipped = (text_ellipsis_clip_bb.Min.x + label_size.x) > text_pixel_clip_bb.Max.x;
        //draw_list->AddCircle(text_ellipsis_clip_bb.Min, 3.0f, *out_text_clipped ? GH_COL32(255, 0, 0, 255) : GH_COL32(0, 255, 0, 255));
    }

    const float button_sz = g.FontSize;
    const GHVec2 button_pos(GHMax(bb.Min.x, bb.Max.x - frame_padding.x - button_sz), bb.Min.y + frame_padding.y);

    // Close Button & Unsaved Marker
    // We are relying on a subtle and confusing distinction between 'hovered' and 'g.HoveredId' which happens because we are using GHUIButtonFlags_AllowOverlapMode + SetItemAllowOverlap()
    //  'hovered' will be true when hovering the Tab but NOT when hovering the close button
    //  'g.HoveredId==id' will be true when hovering the Tab including when hovering the close button
    //  'g.ActiveId==close_button_id' will be true when we are holding on the close button, in which case both hovered booleans are false
    bool close_button_pressed = false;
    bool close_button_visible = false;
    if (close_button_id != 0)
        if (is_contents_visible || bb.GetWidth() >= GHMax(button_sz, g.Style.TabMinWidthForCloseButton))
            if (g.HoveredId == tab_id || g.HoveredId == close_button_id || g.ActiveId == tab_id || g.ActiveId == close_button_id)
                close_button_visible = true;
    bool unsaved_marker_visible = (flags & GHUITabItemFlags_UnsavedDocument) != 0 && (button_pos.x + button_sz <= bb.Max.x);

    if (close_button_visible)
    {
        GHUILastItemData last_item_backup = g.LastItemData;
        if (CloseButton(close_button_id, button_pos))
            close_button_pressed = true;
        g.LastItemData = last_item_backup;

        // Close with middle mouse button
        if (!(flags & GHUITabItemFlags_NoCloseWithMiddleMouseButton) && IsMouseClicked(2))
            close_button_pressed = true;
    }
    else if (unsaved_marker_visible)
    {
        const GHRect bullet_bb(button_pos, button_pos + GHVec2(button_sz, button_sz));
        RenderBullet(draw_list, bullet_bb.GetCenter(), GetColorU32(GHUICol_Text));
    }

    // This is all rather complicated
    // (the main idea is that because the close button only appears on hover, we don't want it to alter the ellipsis position)
    // FIXME: if FramePadding is noticeably large, ellipsis_max_x will be wrong here (e.g. #3497), maybe for consistency that parameter of RenderTextEllipsis() shouldn't exist..
    float ellipsis_max_x = close_button_visible ? text_pixel_clip_bb.Max.x : bb.Max.x - 1.0f;
    if (close_button_visible || unsaved_marker_visible)
    {
        text_pixel_clip_bb.Max.x -= close_button_visible ? (button_sz) : (button_sz * 0.80f);
        text_ellipsis_clip_bb.Max.x -= unsaved_marker_visible ? (button_sz * 0.80f) : 0.0f;
        ellipsis_max_x = text_pixel_clip_bb.Max.x;
    }
    RenderTextEllipsis(draw_list, text_ellipsis_clip_bb.Min, text_ellipsis_clip_bb.Max, text_pixel_clip_bb.Max.x, ellipsis_max_x, label, NULL, &label_size);

#if 0
    if (!is_contents_visible)
        g.Style.Alpha = backup_alpha;
#endif

    if (out_just_closed)
        *out_just_closed = close_button_pressed;
}


#endif // #ifndef GHUI_DISABLE
