// Mini memory editor for Dear GHUI (to embed in your game/tools)
// Get latest version at http://www.github.com/ocornut/imgui_club
// Licensed under The MIT License (MIT)

// Right-click anywhere to access the Options menu!
// You can adjust the keyboard repeat delay/rate in GHUIIO.
// The code assume a mono-space font for simplicity!
// If you don't use the default font, use GHUI::PushFont()/PopFont() to switch to a mono-space font before calling this.
//
// Usage:
//   // Create a window and draw memory editor inside it:
//   static MemoryEditor mem_edit_1;
//   static char data[0x10000];
//   size_t data_size = 0x10000;
//   mem_edit_1.DrawForm("Memory Editor", data, data_size);
//
// Usage:
//   // If you already have a window, use DrawContents() instead:
//   static MemoryEditor mem_edit_2;
//   GHUI::Begin("MyForm")
//   mem_edit_2.DrawContents(this, sizeof(*this), (size_t)this);
//   GHUI::End();
//
// Changelog:
// - v0.10: initial version
// - v0.23 (2017/08/17): added to github. fixed right-arrow triggering a byte write.
// - v0.24 (2018/06/02): changed DragInt("Rows" to use a %d data format (which is desirable since imgui 1.61).
// - v0.25 (2018/07/11): fixed wording: all occurrences of "Rows" renamed to "Columns".
// - v0.26 (2018/08/02): fixed clicking on hex region
// - v0.30 (2018/08/02): added data preview for common data types
// - v0.31 (2018/10/10): added OptUpperCaseHex option to select lower/upper casing display [@samhocevar]
// - v0.32 (2018/10/10): changed signatures to use void* instead of unsigned char*
// - v0.33 (2018/10/10): added OptShowOptions option to hide all the interactive option setting.
// - v0.34 (2019/05/07): binary preview now applies endianness setting [@nicolasnoble]
// - v0.35 (2020/01/29): using GHUIDataType available since Dear GHUI 1.69.
// - v0.36 (2020/05/05): minor tweaks, minor refactor.
// - v0.40 (2020/10/04): fix misuse of GHUIListClipper API, broke with Dear GHUI 1.79. made cursor position appears on left-side of edit box. option popup appears on mouse release. fix MSVC warnings where _CRT_SECURE_NO_WARNINGS wasn't working in recent versions.
// - v0.41 (2020/10/05): fix when using with keyboard/gamepad navigation enabled.
// - v0.42 (2020/10/14): fix for . character in ASCII view always being greyed out.
// - v0.43 (2021/03/12): added OptFooterExtraHeight to allow for custom drawing at the bottom of the editor [@leiradel]
// - v0.44 (2021/03/12): use GHUIInputTextFlags_AlwaysOverwrite in 1.82 + fix hardcoded width.
// - v0.50 (2021/11/12): various fixes for recent dear imgui versions (fixed misuse of clipper, relying on SetKeyboardFocusHere() handling scrolling from 1.85). added default size.
// - v0.51 (2024/02/22): fix for layout change in 1.89 when using IMGUI_DISABLE_OBSOLETE_FUNCTIONS. (#34)
// - v0.52 (2024/03/08): removed unnecessary GetKeyIndex() calls, they are a no-op since 1.87.
// - v0.53 (2024/05/27): fixed right-click popup from not appearing when using DrawContents(). warning fixes. (#35)
// - v0.54 (2024/07/29): allow ReadOnly mode to still select and preview data. (#46) [@DeltaGW2])
// - v0.55 (2024/08/19): added BgColorFn to allow setting background colors independently from highlighted selection. (#27) [@StrikerX3]
//                       added MouseHoveredAddr public readable field. (#47, #27) [@StrikerX3]
//                       fixed a data preview crash with 1.91.0 WIP. fixed contiguous highlight color when using data preview.
//                       *BREAKING* added UserData field passed to all optional function handlers: ReadFn, WriteFn, HighlightFn, BgColorFn. (#50) [@silverweed]
//
// TODO:
// - This is generally old/crappy code, it should work but isn't very good.. to be rewritten some day.
// - PageUp/PageDown are not supported because we use _NoNav. This is a good test scenario for working out idioms of how to mix natural nav and our own...
// - Arrows are being sent to the InputText() about to disappear which for LeftArrow makes the text cursor appear at position 1 for one frame.
// - Using InputText() is awkward and maybe overkill here, consider implementing something custom.

#pragma once

#include <stdio.h>      // sprintf, scanf
#include <stdint.h>     // uint8_t, etc.

#if defined(_MSC_VER) || defined(_UCRT)
#define _PRISizeT   "I"
#define GHSnprintf  _snprintf
#else
#define _PRISizeT   "z"
#define GHSnprintf  snprintf
#endif

#if defined(_MSC_VER) || defined(_UCRT)
#pragma warning (push)
#pragma warning (disable: 4996) // warning C4996: 'sprintf': This function or variable may be unsafe.
#endif

struct MemoryEditor
{
    enum DataFormat
    {
        DataFormat_Bin = 0,
        DataFormat_Dec = 1,
        DataFormat_Hex = 2,
        DataFormat_COUNT
    };

    // Settings
    bool            Open;                                       // = true   // set to false when DrawForm() was closed. ignore if not using DrawForm().
    bool            ReadOnly;                                   // = false  // disable any editing.
    int             Cols;                                       // = 16     // number of columns to display.
    bool            OptShowOptions;                             // = true   // display options button/context menu. when disabled, options will be locked unless you provide your own UI for them.
    bool            OptShowDataPreview;                         // = false  // display a footer previewing the decimal/binary/hex/float representation of the currently selected bytes.
    bool            OptShowHexII;                               // = false  // display values in HexII representation instead of regular hexadecimal: hide null/zero bytes, ascii values as ".X".
    bool            OptShowAscii;                               // = true   // display ASCII representation on the right side.
    bool            OptGreyOutZeroes;                           // = true   // display null/zero bytes using the TextDisabled color.
    bool            OptUpperCaseHex;                            // = true   // display hexadecimal values as "FF" instead of "ff".
    int             OptMidColsCount;                            // = 8      // set to 0 to disable extra spacing between every mid-cols.
    int             OptAddrDigitsCount;                         // = 0      // number of addr digits to display (default calculated based on maximum displayed addr).
    float           OptFooterExtraHeight;                       // = 0      // space to reserve at the bottom of the widget to add custom widgets
    GHU32           HighlightColor;                             //          // background color of highlighted bytes.

    // Function handlers
    GHU8            (*ReadFn)(const GHU8* mem, size_t off, void* user_data);      // = 0      // optional handler to read bytes.
    void            (*WriteFn)(GHU8* mem, size_t off, GHU8 d, void* user_data);   // = 0      // optional handler to write bytes.
    bool            (*HighlightFn)(const GHU8* mem, size_t off, void* user_data); // = 0      // optional handler to return Highlight property (to support non-contiguous highlighting).
    GHU32           (*BgColorFn)(const GHU8* mem, size_t off, void* user_data);   // = 0      // optional handler to return custom background color of individual bytes.
    void*           UserData;                                                     // = NULL   // user data forwarded to the function handlers

    // Public read-only data
    bool            MouseHovered;                               // set when mouse is hovering a value.
    size_t          MouseHoveredAddr;                           // the address currently being hovered if MouseHovered is set.

    // [Internal State]
    bool            ContentsWidthChanged;
    size_t          DataPreviewAddr;
    size_t          DataEditingAddr;
    bool            DataEditingTakeFocus;
    char            DataInputBuf[32];
    char            AddrInputBuf[32];
    size_t          GotoAddr;
    size_t          HighlightMin, HighlightMax;
    int             PreviewEndianness;
    GHUIDataType   PreviewDataType;

    MemoryEditor()
    {
        // Settings
        Open = true;
        ReadOnly = false;
        Cols = 16;
        OptShowOptions = true;
        OptShowDataPreview = false;
        OptShowHexII = false;
        OptShowAscii = true;
        OptGreyOutZeroes = true;
        OptUpperCaseHex = true;
        OptMidColsCount = 8;
        OptAddrDigitsCount = 0;
        OptFooterExtraHeight = 0.0f;
        HighlightColor = GH_COL32(255, 255, 255, 50);
        ReadFn = nullptr;
        WriteFn = nullptr;
        HighlightFn = nullptr;
        BgColorFn = nullptr;
        UserData = nullptr;

        // State/Internals
        ContentsWidthChanged = false;
        DataPreviewAddr = DataEditingAddr = (size_t)-1;
        DataEditingTakeFocus = false;
        memset(DataInputBuf, 0, sizeof(DataInputBuf));
        memset(AddrInputBuf, 0, sizeof(AddrInputBuf));
        GotoAddr = (size_t)-1;
        MouseHovered = false;
        MouseHoveredAddr = 0;
        HighlightMin = HighlightMax = (size_t)-1;
        PreviewEndianness = 0;
        PreviewDataType = GHUIDataType_S32;
    }

    void GotoAddrAndHighlight(size_t addr_min, size_t addr_max)
    {
        GotoAddr = addr_min;
        HighlightMin = addr_min;
        HighlightMax = addr_max;
    }

    struct Sizes
    {
        int     AddrDigitsCount;
        float   LineHeight;
        float   GlyphWidth;
        float   HexCellWidth;
        float   SpacingBetweenMidCols;
        float   PosHexStart;
        float   PosHexEnd;
        float   PosAsciiStart;
        float   PosAsciiEnd;
        float   FormWidth;

        Sizes() { memset(this, 0, sizeof(*this)); }
    };

    void CalcSizes(Sizes& s, size_t mem_size, size_t base_display_addr)
    {
        GHUIStyle& style = GHUI::GetStyle();
        s.AddrDigitsCount = OptAddrDigitsCount;
        if (s.AddrDigitsCount == 0)
            for (size_t n = base_display_addr + mem_size - 1; n > 0; n >>= 4)
                s.AddrDigitsCount++;
        s.LineHeight = GHUI::GetTextLineHeight();
        s.GlyphWidth = GHUI::CalcTextSize("F").x + 1;                  // We assume the font is mono-space
        s.HexCellWidth = (float)(int)(s.GlyphWidth * 2.5f);             // "FF " we include trailing space in the width to easily catch clicks everywhere
        s.SpacingBetweenMidCols = (float)(int)(s.HexCellWidth * 0.25f); // Every OptMidColsCount columns we add a bit of extra spacing
        s.PosHexStart = (s.AddrDigitsCount + 2) * s.GlyphWidth;
        s.PosHexEnd = s.PosHexStart + (s.HexCellWidth * Cols);
        s.PosAsciiStart = s.PosAsciiEnd = s.PosHexEnd;
        if (OptShowAscii)
        {
            s.PosAsciiStart = s.PosHexEnd + s.GlyphWidth * 1;
            if (OptMidColsCount > 0)
                s.PosAsciiStart += (float)((Cols + OptMidColsCount - 1) / OptMidColsCount) * s.SpacingBetweenMidCols;
            s.PosAsciiEnd = s.PosAsciiStart + Cols * s.GlyphWidth;
        }
        s.FormWidth = s.PosAsciiEnd + style.ScrollbarSize + style.FormPadding.x * 2 + s.GlyphWidth;
    }

    // Standalone Memory Editor window
    void DrawForm(const char* title, void* mem_data, size_t mem_size, size_t base_display_addr = 0x0000)
    {
        Sizes s;
        CalcSizes(s, mem_size, base_display_addr);
        GHUI::SetNextFormSize(GHVec2(s.FormWidth, s.FormWidth * 0.60f), GHUICond_FirstUseEver);
        GHUI::SetNextFormSizeConstraints(GHVec2(0.0f, 0.0f), GHVec2(s.FormWidth, FLT_MAX));

        Open = true;
        if (GHUI::Begin(title, &Open, GHUIFormFlags_NoScrollbar))
        {
            DrawContents(mem_data, mem_size, base_display_addr);
            if (ContentsWidthChanged)
            {
                CalcSizes(s, mem_size, base_display_addr);
                GHUI::SetFormSize(GHVec2(s.FormWidth, GHUI::GetFormSize().y));
            }
        }
        GHUI::End();
    }

    // Memory Editor contents only
    void DrawContents(void* mem_data_void, size_t mem_size, size_t base_display_addr = 0x0000)
    {
        if (Cols < 1)
            Cols = 1;

        GHU8* mem_data = (GHU8*)mem_data_void;
        Sizes s;
        CalcSizes(s, mem_size, base_display_addr);
        GHUIStyle& style = GHUI::GetStyle();

        const GHVec2 contents_pos_start = GHUI::GetCursorScreenPos();

        // We begin into our scrolling region with the 'GHUIFormFlags_NoMove' in order to prevent click from moving the window.
        // This is used as a facility since our main click detection code doesn't assign an ActiveId so the click would normally be caught as a window-move.
        const float height_separator = style.ItemSpacing.y;
        float footer_height = OptFooterExtraHeight;
        if (OptShowOptions)
            footer_height += height_separator + GHUI::GetFrameHeightWithSpacing() * 1;
        if (OptShowDataPreview)
            footer_height += height_separator + GHUI::GetFrameHeightWithSpacing() * 1 + GHUI::GetTextLineHeightWithSpacing() * 3;
        GHUI::BeginChild("##scrolling", GHVec2(-FLT_MIN, -footer_height), GHUIChildFlags_None, GHUIFormFlags_NoMove | GHUIFormFlags_NoNav);
        GHDrawList* draw_list = GHUI::GetFormDrawList();

        GHUI::PushStyleVar(GHUIStyleVar_FramePadding, GHVec2(0, 0));
        GHUI::PushStyleVar(GHUIStyleVar_ItemSpacing, GHVec2(0, 0));

        // We are not really using the clipper API correctly here, because we rely on visible_start_addr/visible_end_addr for our scrolling function.
        const int line_total_count = (int)((mem_size + Cols - 1) / Cols);
        GHUIListClipper clipper;
        clipper.Begin(line_total_count, s.LineHeight);

        bool data_next = false;

        if (DataEditingAddr >= mem_size)
            DataEditingAddr = (size_t)-1;
        if (DataPreviewAddr >= mem_size)
            DataPreviewAddr = (size_t)-1;

        size_t preview_data_type_size = OptShowDataPreview ? DataTypeGetSize(PreviewDataType) : 0;

        size_t data_editing_addr_next = (size_t)-1;
        if (DataEditingAddr != (size_t)-1)
        {
            // Move cursor but only apply on next frame so scrolling with be synchronized (because currently we can't change the scrolling while the window is being rendered)
            if (GHUI::IsKeyPressed(GHUIKey_UpArrow) && (ptrdiff_t)DataEditingAddr >= (ptrdiff_t)Cols)                 { data_editing_addr_next = DataEditingAddr - Cols; }
            else if (GHUI::IsKeyPressed(GHUIKey_DownArrow) && (ptrdiff_t)DataEditingAddr < (ptrdiff_t)mem_size - Cols){ data_editing_addr_next = DataEditingAddr + Cols; }
            else if (GHUI::IsKeyPressed(GHUIKey_LeftArrow) && (ptrdiff_t)DataEditingAddr > (ptrdiff_t)0)              { data_editing_addr_next = DataEditingAddr - 1; }
            else if (GHUI::IsKeyPressed(GHUIKey_RightArrow) && (ptrdiff_t)DataEditingAddr < (ptrdiff_t)mem_size - 1)  { data_editing_addr_next = DataEditingAddr + 1; }
        }

        // Draw vertical separator
        GHVec2 window_pos = GHUI::GetFormPos();
        if (OptShowAscii)
            draw_list->AddLine(GHVec2(window_pos.x + s.PosAsciiStart - s.GlyphWidth, window_pos.y), GHVec2(window_pos.x + s.PosAsciiStart - s.GlyphWidth, window_pos.y + 9999), GHUI::GetColorU32(GHUICol_Border));

        const GHU32 color_text = GHUI::GetColorU32(GHUICol_Text);
        const GHU32 color_disabled = OptGreyOutZeroes ? GHUI::GetColorU32(GHUICol_TextDisabled) : color_text;

        const char* format_address = OptUpperCaseHex ? "%0*" _PRISizeT "X: " : "%0*" _PRISizeT "x: ";
        const char* format_data = OptUpperCaseHex ? "%0*" _PRISizeT "X" : "%0*" _PRISizeT "x";
        const char* format_byte = OptUpperCaseHex ? "%02X" : "%02x";
        const char* format_byte_space = OptUpperCaseHex ? "%02X " : "%02x ";

        MouseHovered = false;
        MouseHoveredAddr = 0;

        while (clipper.Step())
            for (int line_i = clipper.DisplayStart; line_i < clipper.DisplayEnd; line_i++) // display only visible lines
            {
                size_t addr = (size_t)line_i * Cols;
                GHUI::Text(format_address, s.AddrDigitsCount, base_display_addr + addr);

                // Draw Hexadecimal
                for (int n = 0; n < Cols && addr < mem_size; n++, addr++)
                {
                    float byte_pos_x = s.PosHexStart + s.HexCellWidth * n;
                    if (OptMidColsCount > 0)
                        byte_pos_x += (float)(n / OptMidColsCount) * s.SpacingBetweenMidCols;
                    GHUI::SameLine(byte_pos_x);

                    // Draw highlight or custom background color
                    const bool is_highlight_from_user_range = (addr >= HighlightMin && addr < HighlightMax);
                    const bool is_highlight_from_user_func = (HighlightFn && HighlightFn(mem_data, addr, UserData));
                    const bool is_highlight_from_preview = (addr >= DataPreviewAddr && addr < DataPreviewAddr + preview_data_type_size);

                    GHU32 bg_color = 0;
                    bool is_next_byte_highlighted = false;
                    if (is_highlight_from_user_range || is_highlight_from_user_func || is_highlight_from_preview)
                    {
                        is_next_byte_highlighted = (addr + 1 < mem_size) && ((HighlightMax != (size_t)-1 && addr + 1 < HighlightMax) || (HighlightFn && HighlightFn(mem_data, addr + 1, UserData)) || (addr + 1 < DataPreviewAddr + preview_data_type_size));
                        bg_color = HighlightColor;
                    }
                    else if (BgColorFn != nullptr)
                    {
                        is_next_byte_highlighted = (addr + 1 < mem_size) && ((BgColorFn(mem_data, addr + 1, UserData) & GH_COL32_A_MASK) != 0);
                        bg_color = BgColorFn(mem_data, addr, UserData);
                    }
                    if (bg_color != 0)
                    {
                        float bg_width = s.GlyphWidth * 2;
                        if (is_next_byte_highlighted || (n + 1 == Cols))
                        {
                            bg_width = s.HexCellWidth;
                            if (OptMidColsCount > 0 && n > 0 && (n + 1) < Cols && ((n + 1) % OptMidColsCount) == 0)
                                bg_width += s.SpacingBetweenMidCols;
                        }
                        GHVec2 pos = GHUI::GetCursorScreenPos();
                        draw_list->AddRectFilled(pos, GHVec2(pos.x + bg_width, pos.y + s.LineHeight), bg_color);
                    }

                    if (DataEditingAddr == addr)
                    {
                        // Display text input on current byte
                        bool data_write = false;
                        GHUI::PushID((void*)addr);
                        if (DataEditingTakeFocus)
                        {
                            GHUI::SetKeyboardFocusHere(0);
                            GHSnprintf(AddrInputBuf, 32, format_data, s.AddrDigitsCount, base_display_addr + addr);
                            GHSnprintf(DataInputBuf, 32, format_byte, ReadFn ? ReadFn(mem_data, addr, UserData) : mem_data[addr]);
                        }
                        struct InputTextUserData
                        {
                            // FIXME: We should have a way to retrieve the text edit cursor position more easily in the API, this is rather tedious. This is such a ugly mess we may be better off not using InputText() at all here.
                            static int Callback(GHUIInputTextCallbackData* data)
                            {
                                InputTextUserData* user_data = (InputTextUserData*)data->UserData;
                                if (!data->HasSelection())
                                    user_data->CursorPos = data->CursorPos;
#if IMGUI_VERSION_NUM < 19102
                                if (data->Flags & GHUIInputTextFlags_ReadOnly)
                                    return 0;
#endif
                                if (data->SelectionStart == 0 && data->SelectionEnd == data->BufTextLen)
                                {
                                    // When not editing a byte, always refresh its InputText content pulled from underlying memory data
                                    // (this is a bit tricky, since InputText technically "owns" the master copy of the buffer we edit it in there)
                                    data->DeleteChars(0, data->BufTextLen);
                                    data->InsertChars(0, user_data->CurrentBufOverwrite);
                                    data->SelectionStart = 0;
                                    data->SelectionEnd = 2;
                                    data->CursorPos = 0;
                                }
                                return 0;
                            }
                            char   CurrentBufOverwrite[3];  // Input
                            int    CursorPos;               // Output
                        };
                        InputTextUserData input_text_user_data;
                        input_text_user_data.CursorPos = -1;
                        GHSnprintf(input_text_user_data.CurrentBufOverwrite, 3, format_byte, ReadFn ? ReadFn(mem_data, addr, UserData) : mem_data[addr]);
                        GHUIInputTextFlags flags = GHUIInputTextFlags_CharsHexadecimal | GHUIInputTextFlags_EnterReturnsTrue | GHUIInputTextFlags_AutoSelectAll | GHUIInputTextFlags_NoHorizontalScroll | GHUIInputTextFlags_CallbackAlways;
                        if (ReadOnly)
                            flags |= GHUIInputTextFlags_ReadOnly;
                        flags |= GHUIInputTextFlags_AlwaysOverwrite; // was GHUIInputTextFlags_AlwaysInsertMode
                        GHUI::SetNextItemWidth(s.GlyphWidth * 2);
                        if (GHUI::InputText("##data", DataInputBuf, GH_ARRAYSIZE(DataInputBuf), flags, InputTextUserData::Callback, &input_text_user_data))
                            data_write = data_next = true;
                        else if (!DataEditingTakeFocus && !GHUI::IsItemActive())
                            DataEditingAddr = data_editing_addr_next = (size_t)-1;
                        DataEditingTakeFocus = false;
                        if (input_text_user_data.CursorPos >= 2)
                            data_write = data_next = true;
                        if (data_editing_addr_next != (size_t)-1)
                            data_write = data_next = false;
                        unsigned int data_input_value = 0;
                        if (!ReadOnly && data_write && sscanf(DataInputBuf, "%X", &data_input_value) == 1)
                        {
                            if (WriteFn)
                                WriteFn(mem_data, addr, (GHU8)data_input_value, UserData);
                            else
                                mem_data[addr] = (GHU8)data_input_value;
                        }
                        GHUI::PopID();
                    }
                    else
                    {
                        // NB: The trailing space is not visible but ensure there's no gap that the mouse cannot click on.
                        GHU8 b = ReadFn ? ReadFn(mem_data, addr, UserData) : mem_data[addr];

                        if (OptShowHexII)
                        {
                            if ((b >= 32 && b < 128))
                                GHUI::Text(".%c ", b);
                            else if (b == 0xFF && OptGreyOutZeroes)
                                GHUI::TextDisabled("## ");
                            else if (b == 0x00)
                                GHUI::Text("   ");
                            else
                                GHUI::Text(format_byte_space, b);
                        }
                        else
                        {
                            if (b == 0 && OptGreyOutZeroes)
                                GHUI::TextDisabled("00 ");
                            else
                                GHUI::Text(format_byte_space, b);
                        }
                        if (GHUI::IsItemHovered())
                        {
                            MouseHovered = true;
                            MouseHoveredAddr = addr;
                            if (GHUI::IsMouseClicked(0))
                            {
                                DataEditingTakeFocus = true;
                                data_editing_addr_next = addr;
                            }
                        }
                    }
                }

                if (OptShowAscii)
                {
                    // Draw ASCII values
                    GHUI::SameLine(s.PosAsciiStart);
                    GHVec2 pos = GHUI::GetCursorScreenPos();
                    addr = (size_t)line_i * Cols;

                    const float mouse_off_x = GHUI::GetIO().MousePos.x - pos.x;
                    const size_t mouse_addr = (mouse_off_x >= 0.0f && mouse_off_x < s.PosAsciiEnd - s.PosAsciiStart) ? addr + (size_t)(mouse_off_x / s.GlyphWidth) : (size_t)-1;

                    GHUI::PushID(line_i);
                    if (GHUI::InvisibleButton("ascii", GHVec2(s.PosAsciiEnd - s.PosAsciiStart, s.LineHeight)))
                    {
                        DataEditingAddr = DataPreviewAddr = mouse_addr;
                        DataEditingTakeFocus = true;
                    }
                    if (GHUI::IsItemHovered())
                    {
                        MouseHovered = true;
                        MouseHoveredAddr = mouse_addr;
                    }
                    GHUI::PopID();
                    for (int n = 0; n < Cols && addr < mem_size; n++, addr++)
                    {
                        if (addr == DataEditingAddr)
                        {
                            draw_list->AddRectFilled(pos, GHVec2(pos.x + s.GlyphWidth, pos.y + s.LineHeight), GHUI::GetColorU32(GHUICol_FrameBg));
                            draw_list->AddRectFilled(pos, GHVec2(pos.x + s.GlyphWidth, pos.y + s.LineHeight), GHUI::GetColorU32(GHUICol_TextSelectedBg));
                        }
                        else if (BgColorFn)
                        {
                            draw_list->AddRectFilled(pos, GHVec2(pos.x + s.GlyphWidth, pos.y + s.LineHeight), BgColorFn(mem_data, addr, UserData));
                        }
                        unsigned char c = ReadFn ? ReadFn(mem_data, addr, UserData) : mem_data[addr];
                        char display_c = (c < 32 || c >= 128) ? '.' : c;
                        draw_list->AddText(pos, (display_c == c) ? color_text : color_disabled, &display_c, &display_c + 1);
                        pos.x += s.GlyphWidth;
                    }
                }
            }
        GHUI::PopStyleVar(2);
        const float child_width = GHUI::GetFormSize().x;
        GHUI::EndChild();

        // Notify the main window of our ideal child content size (FIXME: we are missing an API to get the contents size from the child)
        GHUI::SetCursorPosX(s.FormWidth);
        GHUI::Dummy(GHVec2(0.0f, 0.0f));

        if (data_next && DataEditingAddr + 1 < mem_size)
        {
            DataEditingAddr = DataPreviewAddr = DataEditingAddr + 1;
            DataEditingTakeFocus = true;
        }
        else if (data_editing_addr_next != (size_t)-1)
        {
            DataEditingAddr = DataPreviewAddr = data_editing_addr_next;
            DataEditingTakeFocus = true;
        }

        const bool lock_show_data_preview = OptShowDataPreview;
        if (OptShowOptions)
        {
            GHUI::Separator();
            DrawOptionsLine(s, mem_data, mem_size, base_display_addr);
        }

        if (lock_show_data_preview)
        {
            GHUI::Separator();
            DrawPreviewLine(s, mem_data, mem_size, base_display_addr);
        }

        const GHVec2 contents_pos_end(contents_pos_start.x + child_width, GHUI::GetCursorScreenPos().y);
        //GHUI::GetForegroundDrawList()->AddRect(contents_pos_start, contents_pos_end, GH_COL32(255, 0, 0, 255));
        if (OptShowOptions)
            if (GHUI::IsMouseHoveringRect(contents_pos_start, contents_pos_end))
                if (GHUI::IsFormHovered(GHUIHoveredFlags_ChildForms) && GHUI::IsMouseReleased(GHUIMouseButton_Right))
                    GHUI::OpenPopup("OptionsPopup");

        if (GHUI::BeginPopup("OptionsPopup"))
        {
            GHUI::SetNextItemWidth(s.GlyphWidth * 7 + style.FramePadding.x * 2.0f);
            if (GHUI::DragInt("##cols", &Cols, 0.2f, 4, 32, "%d cols")) { ContentsWidthChanged = true; if (Cols < 1) Cols = 1; }
            GHUI::Checkbox("Show Data Preview", &OptShowDataPreview);
            GHUI::Checkbox("Show HexII", &OptShowHexII);
            if (GHUI::Checkbox("Show Ascii", &OptShowAscii)) { ContentsWidthChanged = true; }
            GHUI::Checkbox("Grey out zeroes", &OptGreyOutZeroes);
            GHUI::Checkbox("Uppercase Hex", &OptUpperCaseHex);

            GHUI::EndPopup();
        }
    }

    void DrawOptionsLine(const Sizes& s, void* mem_data, size_t mem_size, size_t base_display_addr)
    {
        GH_UNUSED(mem_data);
        GHUIStyle& style = GHUI::GetStyle();
        const char* format_range = OptUpperCaseHex ? "Range %0*" _PRISizeT "X..%0*" _PRISizeT "X" : "Range %0*" _PRISizeT "x..%0*" _PRISizeT "x";

        // Options menu
        if (GHUI::Button("Options"))
            GHUI::OpenPopup("OptionsPopup");

        GHUI::SameLine();
        GHUI::Text(format_range, s.AddrDigitsCount, base_display_addr, s.AddrDigitsCount, base_display_addr + mem_size - 1);
        GHUI::SameLine();
        GHUI::SetNextItemWidth((s.AddrDigitsCount + 1) * s.GlyphWidth + style.FramePadding.x * 2.0f);
        if (GHUI::InputText("##addr", AddrInputBuf, GH_ARRAYSIZE(AddrInputBuf), GHUIInputTextFlags_CharsHexadecimal | GHUIInputTextFlags_EnterReturnsTrue))
        {
            size_t goto_addr;
            if (sscanf(AddrInputBuf, "%" _PRISizeT "X", &goto_addr) == 1)
            {
                GotoAddr = goto_addr - base_display_addr;
                HighlightMin = HighlightMax = (size_t)-1;
            }
        }

        if (GotoAddr != (size_t)-1)
        {
            if (GotoAddr < mem_size)
            {
                GHUI::BeginChild("##scrolling");
                GHUI::SetScrollFromPosY(GHUI::GetCursorStartPos().y + (GotoAddr / Cols) * GHUI::GetTextLineHeight());
                GHUI::EndChild();
                DataEditingAddr = DataPreviewAddr = GotoAddr;
                DataEditingTakeFocus = true;
            }
            GotoAddr = (size_t)-1;
        }

        //if (MouseHovered)
        //{
        //    GHUI::SameLine();
        //    GHUI::Text("Hovered: %p", MouseHoveredAddr);
        //}
    }

    void DrawPreviewLine(const Sizes& s, void* mem_data_void, size_t mem_size, size_t base_display_addr)
    {
        GH_UNUSED(base_display_addr);
        GHU8* mem_data = (GHU8*)mem_data_void;
        GHUIStyle& style = GHUI::GetStyle();
        GHUI::AlignTextToFramePadding();
        GHUI::Text("Preview as:");
        GHUI::SameLine();
        GHUI::SetNextItemWidth((s.GlyphWidth * 10.0f) + style.FramePadding.x * 2.0f + style.ItemInnerSpacing.x);

        static const GHUIDataType supported_data_types[] = { GHUIDataType_S8, GHUIDataType_U8, GHUIDataType_S16, GHUIDataType_U16, GHUIDataType_S32, GHUIDataType_U32, GHUIDataType_S64, GHUIDataType_U64, GHUIDataType_Float, GHUIDataType_Double };
        if (GHUI::BeginCombo("##combo_type", DataTypeGetDesc(PreviewDataType), GHUIComboFlags_HeightLargest))
        {
            for (int n = 0; n < GH_ARRAYSIZE(supported_data_types); n++)
            {
                GHUIDataType data_type = supported_data_types[n];
                if (GHUI::Selectable(DataTypeGetDesc(data_type), PreviewDataType == data_type))
                    PreviewDataType = data_type;
            }
            GHUI::EndCombo();
        }
        GHUI::SameLine();
        GHUI::SetNextItemWidth((s.GlyphWidth * 6.0f) + style.FramePadding.x * 2.0f + style.ItemInnerSpacing.x);
        GHUI::Combo("##combo_endianness", &PreviewEndianness, "LE\0BE\0\0");

        char buf[128] = "";
        float x = s.GlyphWidth * 6.0f;
        bool has_value = DataPreviewAddr != (size_t)-1;
        if (has_value)
            DrawPreviewData(DataPreviewAddr, mem_data, mem_size, PreviewDataType, DataFormat_Dec, buf, (size_t)GH_ARRAYSIZE(buf));
        GHUI::Text("Dec"); GHUI::SameLine(x); GHUI::TextUnformatted(has_value ? buf : "N/A");
        if (has_value)
            DrawPreviewData(DataPreviewAddr, mem_data, mem_size, PreviewDataType, DataFormat_Hex, buf, (size_t)GH_ARRAYSIZE(buf));
        GHUI::Text("Hex"); GHUI::SameLine(x); GHUI::TextUnformatted(has_value ? buf : "N/A");
        if (has_value)
            DrawPreviewData(DataPreviewAddr, mem_data, mem_size, PreviewDataType, DataFormat_Bin, buf, (size_t)GH_ARRAYSIZE(buf));
        buf[GH_ARRAYSIZE(buf) - 1] = 0;
        GHUI::Text("Bin"); GHUI::SameLine(x); GHUI::TextUnformatted(has_value ? buf : "N/A");
    }

    // Utilities for Data Preview (since we don't access imgui_internal.h)
    // FIXME: This technically depends on GHUIDataType order.
    const char* DataTypeGetDesc(GHUIDataType data_type) const
    {
        const char* descs[] = { "Int8", "Uint8", "Int16", "Uint16", "Int32", "Uint32", "Int64", "Uint64", "Float", "Double" };
        GH_ASSERT(data_type >= 0 && data_type < GH_ARRAYSIZE(descs));
        return descs[data_type];
    }

    size_t DataTypeGetSize(GHUIDataType data_type) const
    {
        const size_t sizes[] = { 1, 1, 2, 2, 4, 4, 8, 8, sizeof(float), sizeof(double) };
        GH_ASSERT(data_type >= 0 && data_type < GH_ARRAYSIZE(sizes));
        return sizes[data_type];
    }

    const char* DataFormatGetDesc(DataFormat data_format) const
    {
        const char* descs[] = { "Bin", "Dec", "Hex" };
        GH_ASSERT(data_format >= 0 && data_format < DataFormat_COUNT);
        return descs[data_format];
    }

    bool IsBigEndian() const
    {
        uint16_t x = 1;
        char c[2];
        memcpy(c, &x, 2);
        return c[0] != 0;
    }

    static void* EndiannessCopyBigEndian(void* _dst, void* _src, size_t s, int is_little_endian)
    {
        if (is_little_endian)
        {
            uint8_t* dst = (uint8_t*)_dst;
            uint8_t* src = (uint8_t*)_src + s - 1;
            for (int i = 0, n = (int)s; i < n; ++i)
                memcpy(dst++, src--, 1);
            return _dst;
        }
        else
        {
            return memcpy(_dst, _src, s);
        }
    }

    static void* EndiannessCopyLittleEndian(void* _dst, void* _src, size_t s, int is_little_endian)
    {
        if (is_little_endian)
        {
            return memcpy(_dst, _src, s);
        }
        else
        {
            uint8_t* dst = (uint8_t*)_dst;
            uint8_t* src = (uint8_t*)_src + s - 1;
            for (int i = 0, n = (int)s; i < n; ++i)
                memcpy(dst++, src--, 1);
            return _dst;
        }
    }

    void* EndiannessCopy(void* dst, void* src, size_t size) const
    {
        static void* (*fp)(void*, void*, size_t, int) = nullptr;
        if (fp == nullptr)
            fp = IsBigEndian() ? EndiannessCopyBigEndian : EndiannessCopyLittleEndian;
        return fp(dst, src, size, PreviewEndianness);
    }

    const char* FormatBinary(const uint8_t* buf, int width) const
    {
        GH_ASSERT(width <= 64);
        size_t out_n = 0;
        static char out_buf[64 + 8 + 1];
        int n = width / 8;
        for (int j = n - 1; j >= 0; --j)
        {
            for (int i = 0; i < 8; ++i)
                out_buf[out_n++] = (buf[j] & (1 << (7 - i))) ? '1' : '0';
            out_buf[out_n++] = ' ';
        }
        GH_ASSERT(out_n < GH_ARRAYSIZE(out_buf));
        out_buf[out_n] = 0;
        return out_buf;
    }

    // [Internal]
    void DrawPreviewData(size_t addr, const GHU8* mem_data, size_t mem_size, GHUIDataType data_type, DataFormat data_format, char* out_buf, size_t out_buf_size) const
    {
        uint8_t buf[8];
        size_t elem_size = DataTypeGetSize(data_type);
        size_t size = addr + elem_size > mem_size ? mem_size - addr : elem_size;
        if (ReadFn)
            for (int i = 0, n = (int)size; i < n; ++i)
                buf[i] = ReadFn(mem_data, addr + i, UserData);
        else
            memcpy(buf, mem_data + addr, size);

        if (data_format == DataFormat_Bin)
        {
            uint8_t binbuf[8];
            EndiannessCopy(binbuf, buf, size);
            GHSnprintf(out_buf, out_buf_size, "%s", FormatBinary(binbuf, (int)size * 8));
            return;
        }

        out_buf[0] = 0;
        switch (data_type)
        {
        case GHUIDataType_S8:
        {
            int8_t data = 0;
            EndiannessCopy(&data, buf, size);
            if (data_format == DataFormat_Dec) { GHSnprintf(out_buf, out_buf_size, "%hhd", data); return; }
            if (data_format == DataFormat_Hex) { GHSnprintf(out_buf, out_buf_size, "0x%02x", data & 0xFF); return; }
            break;
        }
        case GHUIDataType_U8:
        {
            uint8_t data = 0;
            EndiannessCopy(&data, buf, size);
            if (data_format == DataFormat_Dec) { GHSnprintf(out_buf, out_buf_size, "%hhu", data); return; }
            if (data_format == DataFormat_Hex) { GHSnprintf(out_buf, out_buf_size, "0x%02x", data & 0XFF); return; }
            break;
        }
        case GHUIDataType_S16:
        {
            int16_t data = 0;
            EndiannessCopy(&data, buf, size);
            if (data_format == DataFormat_Dec) { GHSnprintf(out_buf, out_buf_size, "%hd", data); return; }
            if (data_format == DataFormat_Hex) { GHSnprintf(out_buf, out_buf_size, "0x%04x", data & 0xFFFF); return; }
            break;
        }
        case GHUIDataType_U16:
        {
            uint16_t data = 0;
            EndiannessCopy(&data, buf, size);
            if (data_format == DataFormat_Dec) { GHSnprintf(out_buf, out_buf_size, "%hu", data); return; }
            if (data_format == DataFormat_Hex) { GHSnprintf(out_buf, out_buf_size, "0x%04x", data & 0xFFFF); return; }
            break;
        }
        case GHUIDataType_S32:
        {
            int32_t data = 0;
            EndiannessCopy(&data, buf, size);
            if (data_format == DataFormat_Dec) { GHSnprintf(out_buf, out_buf_size, "%d", data); return; }
            if (data_format == DataFormat_Hex) { GHSnprintf(out_buf, out_buf_size, "0x%08x", data); return; }
            break;
        }
        case GHUIDataType_U32:
        {
            uint32_t data = 0;
            EndiannessCopy(&data, buf, size);
            if (data_format == DataFormat_Dec) { GHSnprintf(out_buf, out_buf_size, "%u", data); return; }
            if (data_format == DataFormat_Hex) { GHSnprintf(out_buf, out_buf_size, "0x%08x", data); return; }
            break;
        }
        case GHUIDataType_S64:
        {
            int64_t data = 0;
            EndiannessCopy(&data, buf, size);
            if (data_format == DataFormat_Dec) { GHSnprintf(out_buf, out_buf_size, "%lld", (long long)data); return; }
            if (data_format == DataFormat_Hex) { GHSnprintf(out_buf, out_buf_size, "0x%016llx", (long long)data); return; }
            break;
        }
        case GHUIDataType_U64:
        {
            uint64_t data = 0;
            EndiannessCopy(&data, buf, size);
            if (data_format == DataFormat_Dec) { GHSnprintf(out_buf, out_buf_size, "%llu", (long long)data); return; }
            if (data_format == DataFormat_Hex) { GHSnprintf(out_buf, out_buf_size, "0x%016llx", (long long)data); return; }
            break;
        }
        case GHUIDataType_Float:
        {
            float data = 0.0f;
            EndiannessCopy(&data, buf, size);
            if (data_format == DataFormat_Dec) { GHSnprintf(out_buf, out_buf_size, "%f", data); return; }
            if (data_format == DataFormat_Hex) { GHSnprintf(out_buf, out_buf_size, "%a", data); return; }
            break;
        }
        case GHUIDataType_Double:
        {
            double data = 0.0;
            EndiannessCopy(&data, buf, size);
            if (data_format == DataFormat_Dec) { GHSnprintf(out_buf, out_buf_size, "%f", data); return; }
            if (data_format == DataFormat_Hex) { GHSnprintf(out_buf, out_buf_size, "%a", data); return; }
            break;
        }
        default:
        case GHUIDataType_COUNT:
            break;
        } // Switch
        GH_ASSERT(0); // Shouldn't reach
    }
};

#undef _PRISizeT
#undef GHSnprintf

#ifdef _MSC_VER
#pragma warning (pop)
#endif