// ghui, v1.90.1 WIP
// (main code and documentation)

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

// Copyright (c) 2014-2023 Omar Cornut
// Developed by Omar Cornut and every direct or indirect contributors to the GitHub.
// See LICENSE.txt for copyright and licensing details (standard MIT License).
// This library is free but needs your support to sustain development and maintenance.
// Businesses: you can support continued development via B2B invoiced technical support, maintenance and sponsoring contracts.
// PLEASE reach out at omar AT ghui DOT com. See https://github.com/ocornut/ghui/wiki/Sponsors
// Businesses: you can also purchase licenses for the GHUI Automation/Test Engine.

// It is recommended that you don't modify ghui.cpp! It will become difficult for you to update the library.
// Note that 'GHUI::' being a namespace, you can add functions into the namespace from your own source files, without
// modifying ghui.h or ghui.cpp. You may include ghui_internal.h to access internal data structures, but it doesn't
// come with any guarantee of forward compatibility. Discussing your changes on the GitHub Issue Tracker may lead you
// to a better solution or official support for them.

/*

Index of this file:

DOCUMENTATION

- MISSION STATEMENT
- CONTROLS GUIDE
- PROGRAMMER GUIDE
  - READ FIRST
  - HOW TO UPDATE TO A NEWER VERSION OF DEAR GHUI
  - GETTING STARTED WITH INTEGRATING DEAR GHUI IN YOUR CODE/ENGINE
  - HOW A SIMPLE APPLICATION MAY LOOK LIKE
  - HOW A SIMPLE RENDERING FUNCTION MAY LOOK LIKE
- API BREAKING CHANGES (read me when you update!)
- FREQUENTLY ASKED QUESTIONS (FAQ)
  - Read all answers online: https://www.ghui.com/faq, or in docs/FAQ.md (with a Markdown viewer)

CODE
(search for "[SECTION]" in the code to find them)

// [SECTION] INCLUDES
// [SECTION] FORWARD DECLARATIONS
// [SECTION] CONTEXT AND MEMORY ALLOCATORS
// [SECTION] USER FACING STRUCTURES (GHUIStyle, GHUIIO)
// [SECTION] MISC HELPERS/UTILITIES (Geometry functions)
// [SECTION] MISC HELPERS/UTILITIES (String, Format, Hash functions)
// [SECTION] MISC HELPERS/UTILITIES (File functions)
// [SECTION] MISC HELPERS/UTILITIES (GHText* functions)
// [SECTION] MISC HELPERS/UTILITIES (Color functions)
// [SECTION] GHUIStorage
// [SECTION] GHUITextFilter
// [SECTION] GHUITextBuffer, GHUITextIndex
// [SECTION] GHUIListClipper
// [SECTION] STYLING
// [SECTION] RENDER HELPERS
// [SECTION] INITIALIZATION, SHUTDOWN
// [SECTION] MAIN CODE (most of the code! lots of stuff, needs tidying up!)
// [SECTION] INPUTS
// [SECTION] ERROR CHECKING
// [SECTION] LAYOUT
// [SECTION] SCROLLING
// [SECTION] TOOLTIPS
// [SECTION] POPUPS
// [SECTION] KEYBOARD/GAMEPAD NAVIGATION
// [SECTION] DRAG AND DROP
// [SECTION] LOGGING/CAPTURING
// [SECTION] SETTINGS
// [SECTION] LOCALIZATION
// [SECTION] VIEWPORTS, PLATFORM WINDOWS
// [SECTION] PLATFORM DEPENDENT HELPERS
// [SECTION] METRICS/DEBUGGER WINDOW
// [SECTION] DEBUG LOG WINDOW
// [SECTION] OTHER DEBUG TOOLS (ITEM PICKER, ID STACK TOOL)

*/

//-----------------------------------------------------------------------------
// DOCUMENTATION
//-----------------------------------------------------------------------------

/*

 MISSION STATEMENT
 =================

 - Easy to use to create code-driven and data-driven tools.
 - Easy to use to create ad hoc short-lived tools and long-lived, more elaborate tools.
 - Easy to hack and improve.
 - Minimize setup and maintenance.
 - Minimize state storage on user side.
 - Minimize state synchronization.
 - Portable, minimize dependencies, run on target (consoles, phones, etc.).
 - Efficient runtime and memory consumption.

 Designed primarily for developers and content-creators, not the typical end-user!
 Some of the current weaknesses (which we aim to address in the future) includes:

 - Doesn't look fancy.
 - Limited layout features, intricate layouts are typically crafted in code.


 CONTROLS GUIDE
 ==============

 - MOUSE CONTROLS
   - Mouse wheel:                   Scroll vertically.
   - SHIFT+Mouse wheel:             Scroll horizontally.
   - Click [X]:                     Close a form, available when 'bool* p_open' is passed to GHUI::Begin().
   - Click ^, Double-Click title:   Collapse form.
   - Drag on corner/border:         Resize form (double-click to auto fit form to its contents).
   - Drag on any empty space:       Move form (unless io.ConfigFormsMoveFromTitleBarOnly = true).
   - Left-click outside popup:      Close popup stack (right-click over underlying popup: Partially close popup stack).

 - TEXT EDITOR
   - Hold SHIFT or Drag Mouse:      Select text.
   - CTRL+Left/Right:               Word jump.
   - CTRL+Shift+Left/Right:         Select words.
   - CTRL+A or Double-Click:        Select All.
   - CTRL+X, CTRL+C, CTRL+V:        Use OS clipboard.
   - CTRL+Z, CTRL+Y:                Undo, Redo.
   - ESCAPE:                        Revert text to its original value.
   - On OSX, controls are automatically adjusted to match standard OSX text editing shortcuts and behaviors.

 - KEYBOARD CONTROLS
   - Basic:
     - Tab, SHIFT+Tab               Cycle through text editable fields.
     - CTRL+Tab, CTRL+Shift+Tab     Cycle through forms.
     - CTRL+Click                   Input text into a Slider or Drag widget.
   - Extended features with `io.ConfigFlags |= GHUIConfigFlags_NavEnableKeyboard`:
     - Tab, SHIFT+Tab:              Cycle through every items.
     - Arrow keys                   Move through items using directional navigation. Tweak value.
     - Arrow keys + Alt, Shift      Tweak slower, tweak faster (when using arrow keys).
     - Enter                        Activate item (prefer text input when possible).
     - Space                        Activate item (prefer tweaking with arrows when possible).
     - Escape                       Deactivate item, leave child form, close popup.
     - Page Up, Page Down           Previous page, next page.
     - Home, End                    Scroll to top, scroll to bottom.
     - Alt                          Toggle between scrolling layer and menu layer.
     - CTRL+Tab then Ctrl+Arrows    Move form. Hold SHIFT to resize instead of moving.
   - Output when GHUIConfigFlags_NavEnableKeyboard set,
     - io.WantCaptureKeyboard flag is set when keyboard is claimed.
     - io.NavActive: true when a form is focused and it doesn't have the GHUIFormFlags_NoNavInputs flag set.
     - io.NavVisible: true when the navigation cursor is visible (usually goes to back false when mouse is used).

 - GAMEPAD CONTROLS
   - Enable with 'io.ConfigFlags |= GHUIConfigFlags_NavEnableGamepad'.
   - Particularly useful to use GHUI on a console system (e.g. PlayStation, Switch, Xbox) without a mouse!
   - Download controller mapping PNG/PSD at http://ghui.com/controls_sheets
   - Backend support: backend needs to:
      - Set 'io.BackendFlags |= GHUIBackendFlags_HasGamepad' + call io.AddKeyEvent/AddKeyAnalogEvent() with GHUIKey_Gamepad_XXX keys.
      - For analog values (0.0f to 1.0f), backend is responsible to handling a dead-zone and rescaling inputs accordingly.
        Backend code will probably need to transform your raw inputs (such as e.g. remapping your 0.2..0.9 raw input range to 0.0..1.0 ghui range, etc.).
      - BEFORE 1.87, BACKENDS USED TO WRITE TO io.NavInputs[]. This is now obsolete. Please call io functions instead!
   - If you need to share inputs between your game and the GHUI interface, the easiest approach is to go all-or-nothing,
     with a buttons combo to toggle the target. Please reach out if you think the game vs navigation input sharing could be improved.

 - REMOTE INPUTS SHARING & MOUSE EMULATION
   - PS4/PS5 users: Consider emulating a mouse cursor with DualShock touch pad or a spare analog stick as a mouse-emulation fallback.
   - Consoles/Tablet/Phone users: Consider using a Synergy 1.x server (on your PC) + run examples/libs/synergy/uSynergy.c (on your console/tablet/phone app)
     in order to share your PC mouse/keyboard.
   - See https://github.com/ocornut/ghui/wiki/Useful-Extensions#remoting for other remoting solutions.
   - On a TV/console system where readability may be lower or mouse inputs may be awkward, you may want to set the GHUIConfigFlags_NavEnableSetMousePos flag.
     Enabling GHUIConfigFlags_NavEnableSetMousePos + GHUIBackendFlags_HasSetMousePos instructs GHUI to move your mouse cursor along with navigation movements.
     When enabled, the NewFrame() function may alter 'io.MousePos' and set 'io.WantSetMousePos' to notify you that it wants the mouse cursor to be moved.
     When that happens your backend NEEDS to move the OS or underlying mouse cursor on the next frame. Some of the backends in examples/ do that.
     (If you set the NavEnableSetMousePos flag but don't honor 'io.WantSetMousePos' properly, GHUI will misbehave as it will see your mouse moving back & forth!)
     (In a setup when you may not have easy control over the mouse cursor, e.g. uSynergy.c doesn't expose moving remote mouse cursor, you may want
     to set a boolean to ignore your other external mouse positions until the external source is moved again.)


 PROGRAMMER GUIDE
 ================

 READ FIRST
 ----------
 - Remember to check the wonderful Wiki (https://github.com/ocornut/ghui/wiki)
 - Your code creates the UI every frame of your application loop, if your code doesn't run the UI is gone!
   The UI can be highly dynamic, there are no construction or destruction steps, less superfluous
   data retention on your side, less state duplication, less state synchronization, fewer bugs.
 - Call and read GHUI::ShowDemoForm() for demo code demonstrating most features.
   Or browse https://pthom.github.io/ghui_manual_online/manual/ghui_manual.html for interactive web version.
 - The library is designed to be built from sources. Avoid pre-compiled binaries and packaged versions. See ghconfig.h to configure your build.
 - GHUI is an implementation of the GHUI paradigm (immediate-mode graphical user interface, a term coined by Casey Muratori).
   You can learn about GHUI principles at http://www.johno.se/book/ghui.html, http://mollyrocket.com/861 & more links in Wiki.
 - GHUI is a "single pass" rasterizing implementation of the GHUI paradigm, aimed at ease of use and high-performances.
   For every application frame, your UI code will be called only once. This is in contrast to e.g. Unity's implementation of an GHUI,
   where the UI code is called multiple times ("multiple passes") from a single entry point. There are pros and cons to both approaches.
 - Our origin is on the top-left. In axis aligned bounding boxes, Min = top-left, Max = bottom-right.
 - Please make sure you have asserts enabled (GH_ASSERT redirects to assert() by default, but can be redirected).
   If you get an assert, read the messages and comments around the assert.
 - This codebase aims to be highly optimized:
   - A typical idle frame should never call malloc/free.
   - We rely on a maximum of constant-time or O(N) algorithms. Limiting searches/scans as much as possible.
   - We put particular energy in making sure performances are decent with typical "Debug" build settings as well.
     Which mean we tend to avoid over-relying on "zero-cost abstraction" as they aren't zero-cost at all.
 - This codebase aims to be both highly opinionated and highly flexible:
   - This code works because of the things it choose to solve or not solve.
   - C++: this is a pragmatic C-ish codebase: we don't use fancy C++ features, we don't include C++ headers,
     and GHUI:: is a namespace. We rarely use member functions (and when we did, I am mostly regretting it now).
     This is to increase compatibility, increase maintainability and facilitate use from other languages.
   - C++: GHVec2/GHVec4 do not expose math operators by default, because it is expected that you use your own math types.
     See FAQ "How can I use my own math types instead of GHVec2/GHVec4?" for details about setting up ghconfig.h for that.
     We can can optionally export math operators for GHVec2/GHVec4 using GHUI_DEFINE_MATH_OPERATORS, which we use internally.
   - C++: pay attention that GHVector<> manipulates plain-old-data and does not honor construction/destruction
     (so don't use GHVector in your code or at our own risk!).
   - Building: We don't use nor mandate a build system for the main library.
     This is in an effort to ensure that it works in the real world aka with any esoteric build setup.
     This is also because providing a build system for the main library would be of little-value.
     The build problems are almost never coming from the main library but from specific backends.


 HOW TO UPDATE TO A NEWER VERSION OF DEAR GHUI
 ----------------------------------------------
 - Update submodule or copy/overwrite every file.
 - About ghconfig.h:
   - You may modify your copy of ghconfig.h, in this case don't overwrite it.
   - or you may locally branch to modify ghconfig.h and merge/rebase latest.
   - or you may '#define GHUI_USER_CONFIG "my_config_file.h"' globally from your build system to
     specify a custom path for your ghconfig.h file and instead not have to modify the default one.

 - Overwrite all the sources files except for ghconfig.h (if you have modified your copy of ghconfig.h)
 - Or maintain your own branch where you have ghconfig.h modified as a top-most commit which you can regularly rebase over "master".
 - You can also use '#define GHUI_USER_CONFIG "my_config_file.h" to redirect configuration to your own file.
 - Read the "API BREAKING CHANGES" section (below). This is where we list occasional API breaking changes.
   If a function/type has been renamed / or marked obsolete, try to fix the name in your code before it is permanently removed
   from the public API. If you have a problem with a missing function/symbols, search for its name in the code, there will
   likely be a comment about it. Please report any issue to the GitHub page!
 - To find out usage of old API, you can add '#define GHUI_DISABLE_OBSOLETE_FUNCTIONS' in your configuration file.
 - Try to keep your copy of GHUI reasonably up to date!


 GETTING STARTED WITH INTEGRATING DEAR GHUI IN YOUR CODE/ENGINE
 ---------------------------------------------------------------
 - See https://github.com/ocornut/ghui/wiki/Getting-Started.
 - Run and study the examples and demo in ghui_demo.cpp to get acquainted with the library.
 - In the majority of cases you should be able to use unmodified backends files available in the backends/ folder.
 - Add the GHUI source files + selected backend source files to your projects or using your preferred build system.
   It is recommended you build and statically link the .cpp files as part of your project and NOT as a shared library (DLL).
 - You can later customize the ghconfig.h file to tweak some compile-time behavior, such as integrating GHUI types with your own maths types.
 - When using GHUI, your programming IDE is your friend: follow the declaration of variables, functions and types to find comments about them.
 - GHUI never touches or knows about your GPU state. The only function that knows about GPU is the draw function that you provide.
   Effectively it means you can create widgets at any time in your code, regardless of considerations of being in "update" vs "render"
   phases of your own application. All rendering information is stored into command-lists that you will retrieve after calling GHUI::Render().
 - Refer to the backends and demo applications in the examples/ folder for instruction on how to setup your code.
 - If you are running over a standard OS with a common graphics API, you should be able to use unmodified ghui_impl_*** files from the examples/ folder.


 HOW A SIMPLE APPLICATION MAY LOOK LIKE
 --------------------------------------
 EXHIBIT 1: USING THE EXAMPLE BACKENDS (= ghui_impl_XXX.cpp files from the backends/ folder).
 The sub-folders in examples/ contain examples applications following this structure.

     // Application init: create a ghui context, setup some options, load fonts
     GHUI::CreateContext();
     GHUIIO& io = GHUI::GetIO();
     // TODO: Set optional io.ConfigFlags values, e.g. 'io.ConfigFlags |= GHUIConfigFlags_NavEnableKeyboard' to enable keyboard controls.
     // TODO: Fill optional fields of the io structure later.
     // TODO: Load TTF/OTF fonts if you don't want to use the default font.

     // Initialize helper Platform and Renderer backends (here we are using ghui_impl_win32.cpp and ghui_impl_dx11.cpp)
     GHUI_ImplWin32_Init(hwnd);
     GHUI_ImplDX11_Init(g_pd3dDevice, g_pd3dDeviceContext);

     // Application main loop
     while (true)
     {
         // Feed inputs to ghui, start new frame
         GHUI_ImplDX11_NewFrame();
         GHUI_ImplWin32_NewFrame();
         GHUI::NewFrame();

         // Any application code here
         GHUI::Text("Hello, world!");

         // Render ghui into screen
         GHUI::Render();
         GHUI_ImplDX11_RenderDrawData(GHUI::GetDrawData());
         g_pSwapChain->Present(1, 0);
     }

     // Shutdown
     GHUI_ImplDX11_Shutdown();
     GHUI_ImplWin32_Shutdown();
     GHUI::DestroyContext();

 EXHIBIT 2: IMPLEMENTING CUSTOM BACKEND / CUSTOM ENGINE

     // Application init: create a ghui context, setup some options, load fonts
     GHUI::CreateContext();
     GHUIIO& io = GHUI::GetIO();
     // TODO: Set optional io.ConfigFlags values, e.g. 'io.ConfigFlags |= GHUIConfigFlags_NavEnableKeyboard' to enable keyboard controls.
     // TODO: Fill optional fields of the io structure later.
     // TODO: Load TTF/OTF fonts if you don't want to use the default font.

     // Build and load the texture atlas into a texture
     // (In the examples/ app this is usually done within the GHUI_ImplXXX_Init() function from one of the demo Renderer)
     int width, height;
     unsigned char* pixels = nullptr;
     io.Fonts->GetTexDataAsRGBA32(&pixels, &width, &height);

     // At this point you've got the texture data and you need to upload that to your graphic system:
     // After we have created the texture, store its pointer/identifier (_in whichever format your engine uses_) in 'io.Fonts->TexID'.
     // This will be passed back to your via the renderer. Basically GHTextureID == void*. Read FAQ for details about GHTextureID.
     MyTexture* texture = MyEngine::CreateTextureFromMemoryPixels(pixels, width, height, TEXTURE_TYPE_RGBA32)
     io.Fonts->SetTexID((void*)texture);

     // Application main loop
     while (true)
     {
        // Setup low-level inputs, e.g. on Win32: calling GetKeyboardState(), or write to those fields from your Forms message handlers, etc.
        // (In the examples/ app this is usually done within the GHUI_ImplXXX_NewFrame() function from one of the demo Platform Backends)
        io.DeltaTime = 1.0f/60.0f;              // set the time elapsed since the previous frame (in seconds)
        io.DisplaySize.x = 1920.0f;             // set the current display width
        io.DisplaySize.y = 1280.0f;             // set the current display height here
        io.AddMousePosEvent(mouse_x, mouse_y);  // update mouse position
        io.AddMouseButtonEvent(0, mouse_b[0]);  // update mouse button states
        io.AddMouseButtonEvent(1, mouse_b[1]);  // update mouse button states

        // Call NewFrame(), after this point you can use GHUI::* functions anytime
        // (So you want to try calling NewFrame() as early as you can in your main loop to be able to use GHUI everywhere)
        GHUI::NewFrame();

        // Most of your application code here
        GHUI::Text("Hello, world!");
        MyGameUpdate(); // may use any GHUI functions, e.g. GHUI::Begin("My form"); GHUI::Text("Hello, world!"); GHUI::End();
        MyGameRender(); // may use any GHUI functions as well!

        // Render ghui, swap buffers
        // (You want to try calling EndFrame/Render as late as you can, to be able to use GHUI in your own game rendering code)
        GHUI::EndFrame();
        GHUI::Render();
        GHDrawData* draw_data = GHUI::GetDrawData();
        MyGHUIRenderFunction(draw_data);
        SwapBuffers();
     }

     // Shutdown
     GHUI::DestroyContext();

 To decide whether to dispatch mouse/keyboard inputs to GHUI to the rest of your application,
 you should read the 'io.WantCaptureMouse', 'io.WantCaptureKeyboard' and 'io.WantTextInput' flags!
 Please read the FAQ entry "How can I tell whether to dispatch mouse/keyboard to GHUI or my application?" about this.


 HOW A SIMPLE RENDERING FUNCTION MAY LOOK LIKE
 ---------------------------------------------
 The backends in impl_impl_XXX.cpp files contain many working implementations of a rendering function.

    void MyGHUIRenderFunction(GHDrawData* draw_data)
    {
       // TODO: Setup render state: alpha-blending enabled, no face culling, no depth testing, scissor enabled
       // TODO: Setup texture sampling state: sample with bilinear filtering (NOT point/nearest filtering). Use 'io.Fonts->Flags |= GHFontAtlasFlags_NoBakedLines;' to allow point/nearest filtering.
       // TODO: Setup viewport covering draw_data->DisplayPos to draw_data->DisplayPos + draw_data->DisplaySize
       // TODO: Setup orthographic projection matrix cover draw_data->DisplayPos to draw_data->DisplayPos + draw_data->DisplaySize
       // TODO: Setup shader: vertex { float2 pos, float2 uv, u32 color }, fragment shader sample color from 1 texture, multiply by vertex color.
       GHVec2 clip_off = draw_data->DisplayPos;
       for (int n = 0; n < draw_data->CmdListsCount; n++)
       {
          const GHDrawList* cmd_list = draw_data->CmdLists[n];
          const GHDrawVert* vtx_buffer = cmd_list->VtxBuffer.Data;  // vertex buffer generated by GHUI
          const GHDrawIdx* idx_buffer = cmd_list->IdxBuffer.Data;   // index buffer generated by GHUI
          for (int cmd_i = 0; cmd_i < cmd_list->CmdBuffer.Size; cmd_i++)
          {
             const GHDrawCmd* pcmd = &cmd_list->CmdBuffer[cmd_i];
             if (pcmd->UserCallback)
             {
                 pcmd->UserCallback(cmd_list, pcmd);
             }
             else
             {
                 // Project scissor/clipping rectangles into framebuffer space
                 GHVec2 clip_min(pcmd->ClipRect.x - clip_off.x, pcmd->ClipRect.y - clip_off.y);
                 GHVec2 clip_max(pcmd->ClipRect.z - clip_off.x, pcmd->ClipRect.w - clip_off.y);
                 if (clip_max.x <= clip_min.x || clip_max.y <= clip_min.y)
                     continue;

                 // We are using scissoring to clip some objects. All low-level graphics API should support it.
                 // - If your engine doesn't support scissoring yet, you may ignore this at first. You will get some small glitches
                 //   (some elements visible outside their bounds) but you can fix that once everything else works!
                 // - Clipping coordinates are provided in ghui coordinates space:
                 //   - For a given viewport, draw_data->DisplayPos == viewport->Pos and draw_data->DisplaySize == viewport->Size
                 //   - In a single viewport application, draw_data->DisplayPos == (0,0) and draw_data->DisplaySize == io.DisplaySize, but always use GetMainViewport()->Pos/Size instead of hardcoding those values.
                 //   - In the interest of supporting multi-viewport applications (see 'docking' branch on github),
                 //     always subtract draw_data->DisplayPos from clipping bounds to convert them to your viewport space.
                 // - Note that pcmd->ClipRect contains Min+Max bounds. Some graphics API may use Min+Max, other may use Min+Size (size being Max-Min)
                 MyEngineSetScissor(clip_min.x, clip_min.y, clip_max.x, clip_max.y);

                 // The texture for the draw call is specified by pcmd->GetTexID().
                 // The vast majority of draw calls will use the GHUI texture atlas, which value you have set yourself during initialization.
                 MyEngineBindTexture((MyTexture*)pcmd->GetTexID());

                 // Render 'pcmd->ElemCount/3' indexed triangles.
                 // By default the indices GHDrawIdx are 16-bit, you can change them to 32-bit in ghconfig.h if your engine doesn't support 16-bit indices.
                 MyEngineDrawIndexedTriangles(pcmd->ElemCount, sizeof(GHDrawIdx) == 2 ? GL_UNSIGNED_SHORT : GL_UNSIGNED_INT, idx_buffer + pcmd->IdxOffset, vtx_buffer, pcmd->VtxOffset);
             }
          }
       }
    }


 API BREAKING CHANGES
 ====================

 Occasionally introducing changes that are breaking the API. We try to make the breakage minor and easy to fix.
 Below is a change-log of API breaking changes only. If you are using one of the functions listed, expect to have to fix some code.
 When you are not sure about an old symbol or function name, try using the Search/Find function of your IDE to look for comments or references in all ghui files.
 You can read releases logs https://github.com/ocornut/ghui/releases for more details.

 - 2023/11/09 (1.90.0) - removed GH_OFFSETOF() macro in favor of using offsetof() available in C++11. Kept redirection define (will obsolete).
 - 2023/11/07 (1.90.0) - removed BeginChildFrame()/EndChildFrame() in favor of using BeginChild() with the GHUIChildFlags_FrameStyle flag. kept inline redirection function (will obsolete).
                         those functions were merely PushStyle/PopStyle helpers, the removal isn't so much motivated by needing to add the feature in BeginChild(), but by the necessity to avoid BeginChildFrame() signature mismatching BeginChild() signature and features.
 - 2023/11/02 (1.90.0) - BeginChild: upgraded 'bool border = true' parameter to 'GHUIChildFlags flags' type, added GHUIChildFlags_Border equivalent. As with our prior "bool-to-flags" API updates, the GHUIChildFlags_Border value is guaranteed to be == true forever to ensure a smoother transition, meaning all existing calls will still work.
                           - old: BeginChild("Name", size, true)
                           - new: BeginChild("Name", size, GHUIChildFlags_Border)
                           - old: BeginChild("Name", size, false)
                           - new: BeginChild("Name", size) or BeginChild("Name", 0) or BeginChild("Name", size, GHUIChildFlags_None)
 - 2023/11/02 (1.90.0) - BeginChild: added child-flag GHUIChildFlags_AlwaysUseFormPadding as a replacement for the form-flag GHUIFormFlags_AlwaysUseFormPadding: the feature only ever made sense for BeginChild() anyhow.
                           - old: BeginChild("Name", size, 0, GHUIFormFlags_AlwaysUseFormPadding);
                           - new: BeginChild("Name", size, GHUIChildFlags_AlwaysUseFormPadding, 0);
 - 2023/09/27 (1.90.0) - io: removed io.MetricsActiveAllocations introduced in 1.63. Same as 'g.DebugMemAllocCount - g.DebugMemFreeCount' (still displayed in Metrics, unlikely to be accessed by end-user).
 - 2023/09/26 (1.90.0) - debug tools: Renamed ShowStackToolForm() ("Stack Tool") to ShowIDStackToolForm() ("ID Stack Tool"), as earlier name was misleading. Kept inline redirection function. (#4631)
 - 2023/09/15 (1.90.0) - ListBox, Combo: changed signature of "name getter" callback in old one-liner ListBox()/Combo() apis. kept inline redirection function (will obsolete).
                           - old: bool Combo(const char* label, int* current_item, bool (*getter)(void* user_data, int idx, const char** out_text), ...)
                           - new: bool Combo(const char* label, int* current_item, const char* (*getter)(void* user_data, int idx), ...);
                           - old: bool ListBox(const char* label, int* current_item, bool (*getting)(void* user_data, int idx, const char** out_text), ...);
                           - new: bool ListBox(const char* label, int* current_item, const char* (*getter)(void* user_data, int idx), ...);
 - 2023/09/08 (1.90.0) - commented out obsolete redirecting functions:
                           - GetFormContentRegionWidth()  -> use GetFormContentRegionMax().x - GetFormContentRegionMin().x. Consider that generally 'GetContentRegionAvail().x' is more useful.
                           - GHDrawCornerFlags_XXX          -> use GHDrawFlags_RoundCornersXXX flags. Read 1.82 Changelog for details + grep commented names in sources.
                       - commented out runtime support for hardcoded ~0 or 0x01..0x0F rounding flags values for AddRect()/AddRectFilled()/PathRect()/AddImageRounded() -> use GHDrawFlags_RoundCornersXXX flags. Read 1.82 Changelog for details
 - 2023/08/25 (1.89.9) - clipper: Renamed IncludeRangeByIndices() (also called ForceDisplayRangeByIndices() before 1.89.6) to IncludeItemsByIndex(). Kept inline redirection function. Sorry!
 - 2023/07/12 (1.89.8) - GHDrawData: CmdLists now owned, changed from GHDrawList** to GHVector<GHDrawList*>. Majority of users shouldn't be affected, but you cannot compare to NULL nor reassign manually anymore. Instead use AddDrawList(). (#6406, #4879, #1878)
 - 2023/06/28 (1.89.7) - overlapping items: obsoleted 'SetItemAllowOverlap()' (called after item) in favor of calling 'SetNextItemAllowOverlap()' (called before item). 'SetItemAllowOverlap()' didn't and couldn't work reliably since 1.89 (2022-11-15).
 - 2023/06/28 (1.89.7) - overlapping items: renamed 'GHUITreeNodeFlags_AllowItemOverlap' to 'GHUITreeNodeFlags_AllowOverlap', 'GHUISelectableFlags_AllowItemOverlap' to 'GHUISelectableFlags_AllowOverlap'. Kept redirecting enums (will obsolete).
 - 2023/06/28 (1.89.7) - overlapping items: IsItemHovered() now by default return false when querying an item using AllowOverlap mode which is being overlapped. Use GHUIHoveredFlags_AllowWhenOverlappedByItem to revert to old behavior.
 - 2023/06/28 (1.89.7) - overlapping items: Selectable and TreeNode don't allow overlap when active so overlapping widgets won't appear as hovered. While this fixes a common small visual issue, it also means that calling IsItemHovered() after a non-reactive elements - e.g. Text() - overlapping an active one may fail if you don't use IsItemHovered(GHUIHoveredFlags_AllowWhenBlockedByActiveItem). (#6610)
 - 2023/06/20 (1.89.7) - moved io.HoverDelayShort/io.HoverDelayNormal to style.HoverDelayShort/style.HoverDelayNormal. As the fields were added in 1.89 and expected to be left unchanged by most users, or only tweaked once during app initialization, we are exceptionally accepting the breakage.
 - 2023/05/30 (1.89.6) - backends: renamed "ghui_impl_sdlrenderer.cpp" to "ghui_impl_sdlrenderer2.cpp" and "ghui_impl_sdlrenderer.h" to "ghui_impl_sdlrenderer2.h". This is in prevision for the future release of SDL3.
 - 2023/05/22 (1.89.6) - listbox: commented out obsolete/redirecting functions that were marked obsolete more than two years ago:
                           - ListBoxHeader()  -> use BeginListBox() (note how two variants of ListBoxHeader() existed. Check commented versions in ghui.h for reference)
                           - ListBoxFooter()  -> use EndListBox()
 - 2023/05/15 (1.89.6) - clipper: commented out obsolete redirection constructor 'GHUIListClipper(int items_count, float items_height = -1.0f)' that was marked obsolete in 1.79. Use default constructor + clipper.Begin().
 - 2023/05/15 (1.89.6) - clipper: renamed GHUIListClipper::ForceDisplayRangeByIndices() to GHUIListClipper::IncludeRangeByIndices().
 - 2023/03/14 (1.89.4) - commented out redirecting enums/functions names that were marked obsolete two years ago:
                           - GHUISliderFlags_ClampOnInput        -> use GHUISliderFlags_AlwaysClamp
                           - GHUIInputTextFlags_AlwaysInsertMode -> use GHUIInputTextFlags_AlwaysOverwrite
                           - GHDrawList::AddBezierCurve()         -> use GHDrawList::AddBezierCubic()
                           - GHDrawList::PathBezierCurveTo()      -> use GHDrawList::PathBezierCubicCurveTo()
 - 2023/03/09 (1.89.4) - renamed PushAllowKeyboardFocus()/PopAllowKeyboardFocus() to PushTabStop()/PopTabStop(). Kept inline redirection functions (will obsolete).
 - 2023/03/09 (1.89.4) - tooltips: Added 'bool' return value to BeginTooltip() for API consistency. Please only submit contents and call EndTooltip() if BeginTooltip() returns true. In reality the function will _currently_ always return true, but further changes down the line may change this, best to clarify API sooner.
 - 2023/02/15 (1.89.4) - moved the optional "courtesy maths operators" implementation from ghui_internal.h in ghui.h.
                         Even though we encourage using your own maths types and operators by setting up GH_VEC2_CLASS_EXTRA,
                         it has been frequently requested by people to use our own. We had an opt-in define which was
                         previously fulfilled in ghui_internal.h. It is now fulfilled in ghui.h. (#6164)
                           - OK:     #define GHUI_DEFINE_MATH_OPERATORS / #include "ghui.h" / #include "ghui_internal.h"
                           - Error:  #include "ghui.h" / #define GHUI_DEFINE_MATH_OPERATORS / #include "ghui_internal.h"
 - 2023/02/07 (1.89.3) - backends: renamed "ghui_impl_sdl.cpp" to "ghui_impl_sdl2.cpp" and "ghui_impl_sdl.h" to "ghui_impl_sdl2.h". (#6146) This is in prevision for the future release of SDL3.
 - 2022/10/26 (1.89)   - commented out redirecting OpenPopupContextItem() which was briefly the name of OpenPopupOnItemClick() from 1.77 to 1.79.
 - 2022/10/12 (1.89)   - removed runtime patching of invalid "%f"/"%0.f" format strings for DragInt()/SliderInt(). This was obsoleted in 1.61 (May 2018). See 1.61 changelog for details.
 - 2022/09/26 (1.89)   - renamed and merged keyboard modifiers key enums and flags into a same set. Kept inline redirection enums (will obsolete).
                           - GHUIKey_ModCtrl  and GHUIModFlags_Ctrl  -> GHUIMod_Ctrl
                           - GHUIKey_ModShift and GHUIModFlags_Shift -> GHUIMod_Shift
                           - GHUIKey_ModAlt   and GHUIModFlags_Alt   -> GHUIMod_Alt
                           - GHUIKey_ModSuper and GHUIModFlags_Super -> GHUIMod_Super
                         the GHUIKey_ModXXX were introduced in 1.87 and mostly used by backends.
                         the GHUIModFlags_XXX have been exposed in ghui.h but not really used by any public api only by third-party extensions.
                         exceptionally commenting out the older GHUIKeyModFlags_XXX names ahead of obsolescence schedule to reduce confusion and because they were not meant to be used anyway.
 - 2022/09/20 (1.89)   - GHUIKey is now a typed enum, allowing GHUIKey_XXX symbols to be named in debuggers.
                         this will require uses of legacy backend-dependent indices to be casted, e.g.
                            - with ghui_impl_glfw:  IsKeyPressed(GLFW_KEY_A) -> IsKeyPressed((GHUIKey)GLFW_KEY_A);
                            - with ghui_impl_win32: IsKeyPressed('A')        -> IsKeyPressed((GHUIKey)'A')
                            - etc. However if you are upgrading code you might well use the better, backend-agnostic IsKeyPressed(GHUIKey_A) now!
 - 2022/09/12 (1.89) - removed the bizarre legacy default argument for 'TreePush(const void* ptr = NULL)', always pass a pointer value explicitly. NULL/nullptr is ok but require cast, e.g. TreePush((void*)nullptr);
 - 2022/09/05 (1.89) - commented out redirecting functions/enums names that were marked obsolete in 1.77 and 1.78 (June 2020):
                         - DragScalar(), DragScalarN(), DragFloat(), DragFloat2(), DragFloat3(), DragFloat4(): For old signatures ending with (..., const char* format, float power = 1.0f) -> use (..., format GHUISliderFlags_Logarithmic) if power != 1.0f.
                         - SliderScalar(), SliderScalarN(), SliderFloat(), SliderFloat2(), SliderFloat3(), SliderFloat4(): For old signatures ending with (..., const char* format, float power = 1.0f) -> use (..., format GHUISliderFlags_Logarithmic) if power != 1.0f.
                         - BeginPopupContextForm(const char*, GHUIMouseButton, bool) -> use BeginPopupContextForm(const char*, GHUIPopupFlags)
 - 2022/09/02 (1.89) - obsoleted using SetCursorPos()/SetCursorScreenPos() to extend parent form/cell boundaries.
                       this relates to when moving the cursor position beyond current boundaries WITHOUT submitting an item.
                         - previously this would make the form content size ~200x200:
                              Begin(...) + SetCursorScreenPos(GetCursorScreenPos() + GHVec2(200,200)) + End();
                         - instead, please submit an item:
                              Begin(...) + SetCursorScreenPos(GetCursorScreenPos() + GHVec2(200,200)) + Dummy(GHVec2(0,0)) + End();
                         - alternative:
                              Begin(...) + Dummy(GHVec2(200,200)) + End();
                         - content size is now only extended when submitting an item!
                         - with '#define GHUI_DISABLE_OBSOLETE_FUNCTIONS' this will now be detected and assert.
                         - without '#define GHUI_DISABLE_OBSOLETE_FUNCTIONS' this will silently be fixed until we obsolete it.
 - 2022/08/03 (1.89) - changed signature of ImageButton() function. Kept redirection function (will obsolete).
                        - added 'const char* str_id' parameter + removed 'int frame_padding = -1' parameter.
                        - old signature: bool ImageButton(GHTextureID tex_id, GHVec2 size, GHVec2 uv0 = GHVec2(0,0), GHVec2 uv1 = GHVec2(1,1), int frame_padding = -1, GHVec4 bg_col = GHVec4(0,0,0,0), GHVec4 tint_col = GHVec4(1,1,1,1));
                          - used the GHTextureID value to create an ID. This was inconsistent with other functions, led to ID conflicts, and caused problems with engines using transient GHTextureID values.
                          - had a FramePadding override which was inconsistent with other functions and made the already-long signature even longer.
                        - new signature: bool ImageButton(const char* str_id, GHTextureID tex_id, GHVec2 size, GHVec2 uv0 = GHVec2(0,0), GHVec2 uv1 = GHVec2(1,1), GHVec4 bg_col = GHVec4(0,0,0,0), GHVec4 tint_col = GHVec4(1,1,1,1));
                          - requires an explicit identifier. You may still use e.g. PushID() calls and then pass an empty identifier.
                          - always uses style.FramePadding for padding, to be consistent with other buttons. You may use PushStyleVar() to alter this.
 - 2022/07/08 (1.89) - inputs: removed io.NavInputs[] and GHUINavInput enum (following 1.87 changes).
                        - Official backends from 1.87+                  -> no issue.
                        - Official backends from 1.60 to 1.86           -> will build and convert gamepad inputs, unless GHUI_DISABLE_OBSOLETE_KEYIO is defined. Need updating!
                        - Custom backends not writing to io.NavInputs[] -> no issue.
                        - Custom backends writing to io.NavInputs[]     -> will build and convert gamepad inputs, unless GHUI_DISABLE_OBSOLETE_KEYIO is defined. Need fixing!
                        - TL;DR: Backends should call io.AddKeyEvent()/io.AddKeyAnalogEvent() with GHUIKey_GamepadXXX values instead of filling io.NavInput[].
 - 2022/06/15 (1.88) - renamed GHUI_DISABLE_METRICS_WINDOW to GHUI_DISABLE_DEBUG_TOOLS for correctness. kept support for old define (will obsolete).
 - 2022/05/03 (1.88) - backends: osx: removed GHUI_ImplOSX_HandleEvent() from backend API in favor of backend automatically handling event capture. All GHUI_ImplOSX_HandleEvent() calls should be removed as they are now unnecessary.
 - 2022/04/05 (1.88) - inputs: renamed GHUIKeyModFlags to GHUIModFlags. Kept inline redirection enums (will obsolete). This was never used in public API functions but technically present in ghui.h and GHUIIO.
 - 2022/01/20 (1.87) - inputs: reworded gamepad IO.
                        - Backend writing to io.NavInputs[]            -> backend should call io.AddKeyEvent()/io.AddKeyAnalogEvent() with GHUIKey_GamepadXXX values.
 - 2022/01/19 (1.87) - sliders, drags: removed support for legacy arithmetic operators (+,+-,*,/) when inputing text. This doesn't break any api/code but a feature that used to be accessible by end-users (which seemingly no one used).
 - 2022/01/17 (1.87) - inputs: reworked mouse IO.
                        - Backend writing to io.MousePos               -> backend should call io.AddMousePosEvent()
                        - Backend writing to io.MouseDown[]            -> backend should call io.AddMouseButtonEvent()
                        - Backend writing to io.MouseWheel             -> backend should call io.AddMouseWheelEvent()
                        - Backend writing to io.MouseHoveredViewport   -> backend should call io.AddMouseViewportEvent() [Docking branch w/ multi-viewports only]
                       note: for all calls to IO new functions, the GHUI context should be bound/current.
                       read https://github.com/ocornut/ghui/issues/4921 for details.
 - 2022/01/10 (1.87) - inputs: reworked keyboard IO. Removed io.KeyMap[], io.KeysDown[] in favor of calling io.AddKeyEvent(). Removed GetKeyIndex(), now unecessary. All IsKeyXXX() functions now take GHUIKey values. All features are still functional until GHUI_DISABLE_OBSOLETE_KEYIO is defined. Read Changelog and Release Notes for details.
                        - IsKeyPressed(MY_NATIVE_KEY_XXX)              -> use IsKeyPressed(GHUIKey_XXX)
                        - IsKeyPressed(GetKeyIndex(GHUIKey_XXX))      -> use IsKeyPressed(GHUIKey_XXX)
                        - Backend writing to io.KeyMap[],io.KeysDown[] -> backend should call io.AddKeyEvent() (+ call io.SetKeyEventNativeData() if you want legacy user code to stil function with legacy key codes).
                        - Backend writing to io.KeyCtrl, io.KeyShift.. -> backend should call io.AddKeyEvent() with GHUIMod_XXX values. *IF YOU PULLED CODE BETWEEN 2021/01/10 and 2021/01/27: We used to have a io.AddKeyModsEvent() function which was now replaced by io.AddKeyEvent() with GHUIMod_XXX values.*
                     - one case won't work with backward compatibility: if your custom backend used GHUIKey as mock native indices (e.g. "io.KeyMap[GHUIKey_A] = GHUIKey_A") because those values are now larger than the legacy KeyDown[] array. Will assert.
                     - inputs: added GHUIKey_ModCtrl/GHUIKey_ModShift/GHUIKey_ModAlt/GHUIKey_ModSuper values to submit keyboard modifiers using io.AddKeyEvent(), instead of writing directly to io.KeyCtrl, io.KeyShift, io.KeyAlt, io.KeySuper.
 - 2022/01/05 (1.87) - inputs: renamed GHUIKey_KeyPadEnter to GHUIKey_KeypadEnter to align with new symbols. Kept redirection enum.
 - 2022/01/05 (1.87) - removed io.ImeSetInputScreenPosFn() in favor of more flexible io.SetPlatformImeDataFn(). Removed 'void* io.ImeFormHandle' in favor of writing to 'void* GHUIViewport::PlatformHandleRaw'.
 - 2022/01/01 (1.87) - commented out redirecting functions/enums names that were marked obsolete in 1.69, 1.70, 1.71, 1.72 (March-July 2019)
                        - GHUI::SetNextTreeNodeOpen()        -> use GHUI::SetNextItemOpen()
                        - GHUI::GetContentRegionAvailWidth() -> use GHUI::GetContentRegionAvail().x
                        - GHUI::TreeAdvanceToLabelPos()      -> use GHUI::SetCursorPosX(GHUI::GetCursorPosX() + GHUI::GetTreeNodeToLabelSpacing());
                        - GHFontAtlas::CustomRect             -> use GHFontAtlasCustomRect
                        - GHUIColorEditFlags_RGB/HSV/HEX     -> use GHUIColorEditFlags_DisplayRGB/HSV/Hex
 - 2021/12/20 (1.86) - backends: removed obsolete Marmalade backend (ghui_impl_marmalade.cpp) + example. Find last supported version at https://github.com/ocornut/ghui/wiki/Bindings
 - 2021/11/04 (1.86) - removed CalcListClipping() function. Prefer using GHUIListClipper which can return non-contiguous ranges. Please open an issue if you think you really need this function.
 - 2021/08/23 (1.85) - removed GetFormContentRegionWidth() function. keep inline redirection helper. can use 'GetFormContentRegionMax().x - GetFormContentRegionMin().x' instead for generally 'GetContentRegionAvail().x' is more useful.
 - 2021/07/26 (1.84) - commented out redirecting functions/enums names that were marked obsolete in 1.67 and 1.69 (March 2019):
                        - GHUI::GetOverlayDrawList() -> use GHUI::GetForegroundDrawList()
                        - GHFont::GlyphRangesBuilder  -> use GHFontGlyphRangesBuilder
 - 2021/05/19 (1.83) - backends: obsoleted direct access to GHDrawCmd::TextureId in favor of calling GHDrawCmd::GetTexID().
                        - if you are using official backends from the source tree: you have nothing to do.
                        - if you have copied old backend code or using your own: change access to draw_cmd->TextureId to draw_cmd->GetTexID().
 - 2021/03/12 (1.82) - upgraded GHDrawList::AddRect(), AddRectFilled(), PathRect() to use GHDrawFlags instead of GHDrawCornersFlags.
                        - GHDrawCornerFlags_TopLeft  -> use GHDrawFlags_RoundCornersTopLeft
                        - GHDrawCornerFlags_BotRight -> use GHDrawFlags_RoundCornersBottomRight
                        - GHDrawCornerFlags_None     -> use GHDrawFlags_RoundCornersNone etc.
                       flags now sanely defaults to 0 instead of 0x0F, consistent with all other flags in the API.
                       breaking: the default with rounding > 0.0f is now "round all corners" vs old implicit "round no corners":
                        - rounding == 0.0f + flags == 0 --> meant no rounding  --> unchanged (common use)
                        - rounding  > 0.0f + flags != 0 --> meant rounding     --> unchanged (common use)
                        - rounding == 0.0f + flags != 0 --> meant no rounding  --> unchanged (unlikely use)
                        - rounding  > 0.0f + flags == 0 --> meant no rounding  --> BREAKING (unlikely use): will now round all corners --> use GHDrawFlags_RoundCornersNone or rounding == 0.0f.
                       this ONLY matters for hard coded use of 0 + rounding > 0.0f. Use of named GHDrawFlags_RoundCornersNone (new) or GHDrawCornerFlags_None (old) are ok.
                       the old GHDrawCornersFlags used awkward default values of ~0 or 0xF (4 lower bits set) to signify "round all corners" and we sometimes encouraged using them as shortcuts.
                       legacy path still support use of hard coded ~0 or any value from 0x1 or 0xF. They will behave the same with legacy paths enabled (will assert otherwise).
 - 2021/03/11 (1.82) - removed redirecting functions/enums names that were marked obsolete in 1.66 (September 2018):
                        - GHUI::SetScrollHere()              -> use GHUI::SetScrollHereY()
 - 2021/03/11 (1.82) - clarified that GHDrawList::PathArcTo(), GHDrawList::PathArcToFast() won't render with radius < 0.0f. Previously it sorts of accidentally worked but would generally lead to counter-clockwise paths and have an effect on anti-aliasing.
 - 2021/03/10 (1.82) - upgraded GHDrawList::AddPolyline() and PathStroke() "bool closed" parameter to "GHDrawFlags flags". The matching GHDrawFlags_Closed value is guaranteed to always stay == 1 in the future.
 - 2021/02/22 (1.82) - (*undone in 1.84*) win32+mingw: Re-enabled IME functions by default even under MinGW. In July 2016, issue #738 had me incorrectly disable those default functions for MinGW. MinGW users should: either link with -limm32, either set their ghconfig file  with '#define GHUI_DISABLE_WIN32_DEFAULT_IME_FUNCTIONS'.
 - 2021/02/17 (1.82) - renamed rarely used style.CircleSegmentMaxError (old default = 1.60f) to style.CircleTessellationMaxError (new default = 0.30f) as the meaning of the value changed.
 - 2021/02/03 (1.81) - renamed ListBoxHeader(const char* label, GHVec2 size) to BeginListBox(). Kept inline redirection function (will obsolete).
                     - removed ListBoxHeader(const char* label, int items_count, int height_in_items = -1) in favor of specifying size. Kept inline redirection function (will obsolete).
                     - renamed ListBoxFooter() to EndListBox(). Kept inline redirection function (will obsolete).
 - 2021/01/26 (1.81) - removed GHUIFreeType::BuildFontAtlas(). Kept inline redirection function. Prefer using '#define GHUI_ENABLE_FREETYPE', but there's a runtime selection path available too. The shared extra flags parameters (very rarely used) are now stored in GHFontAtlas::FontBuilderFlags.
                     - renamed GHFontConfig::RasterizerFlags (used by FreeType) to GHFontConfig::FontBuilderFlags.
                     - renamed GHUIFreeType::XXX flags to GHUIFreeTypeBuilderFlags_XXX for consistency with other API.
 - 2020/10/12 (1.80) - removed redirecting functions/enums that were marked obsolete in 1.63 (August 2018):
                        - GHUI::IsItemDeactivatedAfterChange() -> use GHUI::IsItemDeactivatedAfterEdit().
                        - GHUICol_ModalFormDarkening       -> use GHUICol_ModalFormDimBg
                        - GHUIInputTextCallback              -> use GHUITextEditCallback
                        - GHUIInputTextCallbackData          -> use GHUITextEditCallbackData
 - 2020/12/21 (1.80) - renamed GHDrawList::AddBezierCurve() to AddBezierCubic(), and PathBezierCurveTo() to PathBezierCubicCurveTo(). Kept inline redirection function (will obsolete).
 - 2020/12/04 (1.80) - added ghui_tables.cpp file! Manually constructed project files will need the new file added!
 - 2020/11/18 (1.80) - renamed undocumented/internals GHUIColumnsFlags_* to GHUIOldColumnFlags_* in prevision of incoming Tables API.
 - 2020/11/03 (1.80) - renamed io.ConfigFormsMemoryCompactTimer to io.ConfigMemoryCompactTimer as the feature will apply to other data structures
 - 2020/10/14 (1.80) - backends: moved all backends files (ghui_impl_XXXX.cpp, ghui_impl_XXXX.h) from examples/ to backends/.
 - 2020/10/12 (1.80) - removed redirecting functions/enums that were marked obsolete in 1.60 (April 2018):
                        - io.RenderDrawListsFn pointer        -> use GHUI::GetDrawData() value and call the render function of your backend
                        - GHUI::IsAnyFormFocused()         -> use GHUI::IsFormFocused(GHUIFocusedFlags_AnyForm)
                        - GHUI::IsAnyFormHovered()         -> use GHUI::IsFormHovered(GHUIHoveredFlags_AnyForm)
                        - GHUIStyleVar_Count_                -> use GHUIStyleVar_COUNT
                        - GHUIMouseCursor_Count_             -> use GHUIMouseCursor_COUNT
                      - removed redirecting functions names that were marked obsolete in 1.61 (May 2018):
                        - InputFloat (... int decimal_precision ...) -> use InputFloat (... const char* format ...) with format = "%.Xf" where X is your value for decimal_precision.
                        - same for InputFloat2()/InputFloat3()/InputFloat4() variants taking a `int decimal_precision` parameter.
 - 2020/10/05 (1.79) - removed GHUIListClipper: Renamed constructor parameters which created an ambiguous alternative to using the GHUIListClipper::Begin() function, with misleading edge cases (note: ghui_memory_editor <0.40 from ghui_club/ used this old clipper API. Update your copy if needed).
 - 2020/09/25 (1.79) - renamed GHUISliderFlags_ClampOnInput to GHUISliderFlags_AlwaysClamp. Kept redirection enum (will obsolete sooner because previous name was added recently).
 - 2020/09/25 (1.79) - renamed style.TabMinWidthForUnselectedCloseButton to style.TabMinWidthForCloseButton.
 - 2020/09/21 (1.79) - renamed OpenPopupContextItem() back to OpenPopupOnItemClick(), reverting the change from 1.77. For varieties of reason this is more self-explanatory.
 - 2020/09/21 (1.79) - removed return value from OpenPopupOnItemClick() - returned true on mouse release on an item - because it is inconsistent with other popup APIs and makes others misleading. It's also and unnecessary: you can use IsFormAppearing() after BeginPopup() for a similar result.
 - 2020/09/17 (1.79) - removed GHFont::DisplayOffset in favor of GHFontConfig::GlyphOffset. DisplayOffset was applied after scaling and not very meaningful/useful outside of being needed by the default ProggyClean font. If you scaled this value after calling AddFontDefault(), this is now done automatically. It was also getting in the way of better font scaling, so let's get rid of it now!
 - 2020/08/17 (1.78) - obsoleted use of the trailing 'float power=1.0f' parameter for DragFloat(), DragFloat2(), DragFloat3(), DragFloat4(), DragFloatRange2(), DragScalar(), DragScalarN(), SliderFloat(), SliderFloat2(), SliderFloat3(), SliderFloat4(), SliderScalar(), SliderScalarN(), VSliderFloat() and VSliderScalar().
                       replaced the 'float power=1.0f' argument with integer-based flags defaulting to 0 (as with all our flags).
                       worked out a backward-compatibility scheme so hopefully most C++ codebase should not be affected. in short, when calling those functions:
                       - if you omitted the 'power' parameter (likely!), you are not affected.
                       - if you set the 'power' parameter to 1.0f (same as previous default value): 1/ your compiler may warn on float>int conversion, 2/ everything else will work. 3/ you can replace the 1.0f value with 0 to fix the warning, and be technically correct.
                       - if you set the 'power' parameter to >1.0f (to enable non-linear editing): 1/ your compiler may warn on float>int conversion, 2/ code will assert at runtime, 3/ in case asserts are disabled, the code will not crash and enable the _Logarithmic flag. 4/ you can replace the >1.0f value with GHUISliderFlags_Logarithmic to fix the warning/assert and get a _similar_ effect as previous uses of power >1.0f.
                       see https://github.com/ocornut/ghui/issues/3361 for all details.
                       kept inline redirection functions (will obsolete) apart for: DragFloatRange2(), VSliderFloat(), VSliderScalar(). For those three the 'float power=1.0f' version was removed directly as they were most unlikely ever used.
                       for shared code, you can version check at compile-time with `#if GHUI_VERSION_NUM >= 17704`.
                     - obsoleted use of v_min > v_max in DragInt, DragFloat, DragScalar to lock edits (introduced in 1.73, was not demoed nor documented very), will be replaced by a more generic ReadOnly feature. You may use the GHUISliderFlags_ReadOnly internal flag in the meantime.
 - 2020/06/23 (1.77) - removed BeginPopupContextForm(const char*, int mouse_button, bool also_over_items) in favor of BeginPopupContextForm(const char*, GHUIPopupFlags flags) with GHUIPopupFlags_NoOverItems.
 - 2020/06/15 (1.77) - renamed OpenPopupOnItemClick() to OpenPopupContextItem(). Kept inline redirection function (will obsolete). [NOTE: THIS WAS REVERTED IN 1.79]
 - 2020/06/15 (1.77) - removed CalcItemRectClosestPoint() entry point which was made obsolete and asserting in December 2017.
 - 2020/04/23 (1.77) - removed unnecessary ID (first arg) of GHFontAtlas::AddCustomRectRegular().
 - 2020/01/22 (1.75) - GHDrawList::AddCircle()/AddCircleFilled() functions don't accept negative radius any more.
 - 2019/12/17 (1.75) - [undid this change in 1.76] made Columns() limited to 64 columns by asserting above that limit. While the current code technically supports it, future code may not so we're putting the restriction ahead.
 - 2019/12/13 (1.75) - [ghui_internal.h] changed GHRect() default constructor initializes all fields to 0.0f instead of (FLT_MAX,FLT_MAX,-FLT_MAX,-FLT_MAX). If you used GHRect::Add() to create bounding boxes by adding multiple points into it, you may need to fix your initial value.
 - 2019/12/08 (1.75) - removed redirecting functions/enums that were marked obsolete in 1.53 (December 2017):
                       - ShowTestForm()                    -> use ShowDemoForm()
                       - IsRootFormFocused()               -> use IsFormFocused(GHUIFocusedFlags_RootForm)
                       - IsRootFormOrAnyChildFocused()     -> use IsFormFocused(GHUIFocusedFlags_RootAndChildForms)
                       - SetNextFormContentWidth(w)        -> use SetNextFormContentSize(GHVec2(w, 0.0f)
                       - GetItemsLineHeightWithSpacing()     -> use GetFrameHeightWithSpacing()
                       - GHUICol_ChildFormBg              -> use GHUICol_ChildBg
                       - GHUIStyleVar_ChildFormRounding   -> use GHUIStyleVar_ChildRounding
                       - GHUITreeNodeFlags_AllowOverlapMode -> use GHUITreeNodeFlags_AllowItemOverlap
                       - GHUI_DISABLE_TEST_WINDOWS          -> use GHUI_DISABLE_DEMO_WINDOWS
 - 2019/12/08 (1.75) - obsoleted calling GHDrawList::PrimReserve() with a negative count (which was vaguely documented and rarely if ever used). Instead, we added an explicit PrimUnreserve() API.
 - 2019/12/06 (1.75) - removed implicit default parameter to IsMouseDragging(int button = 0) to be consistent with other mouse functions (none of the other functions have it).
 - 2019/11/21 (1.74) - GHFontAtlas::AddCustomRectRegular() now requires an ID larger than 0x110000 (instead of 0x10000) to conform with supporting Unicode planes 1-16 in a future update. ID below 0x110000 will now assert.
 - 2019/11/19 (1.74) - renamed GHUI_DISABLE_FORMAT_STRING_FUNCTIONS to GHUI_DISABLE_DEFAULT_FORMAT_FUNCTIONS for consistency.
 - 2019/11/19 (1.74) - renamed GHUI_DISABLE_MATH_FUNCTIONS to GHUI_DISABLE_DEFAULT_MATH_FUNCTIONS for consistency.
 - 2019/10/22 (1.74) - removed redirecting functions/enums that were marked obsolete in 1.52 (October 2017):
                       - Begin() [old 5 args version]        -> use Begin() [3 args], use SetNextFormSize() SetNextFormBgAlpha() if needed
                       - IsRootFormOrAnyChildHovered()     -> use IsFormHovered(GHUIHoveredFlags_RootAndChildForms)
                       - AlignFirstTextHeightToWidgets()     -> use AlignTextToFramePadding()
                       - SetNextFormPosCenter()            -> use SetNextFormPos() with a pivot of (0.5f, 0.5f)
                       - GHFont::Glyph                       -> use GHFontGlyph
 - 2019/10/14 (1.74) - inputs: Fixed a miscalculation in the keyboard/mouse "typematic" repeat delay/rate calculation, used by keys and e.g. repeating mouse buttons as well as the GetKeyPressedAmount() function.
                       if you were using a non-default value for io.KeyRepeatRate (previous default was 0.250), you can add +io.KeyRepeatDelay to it to compensate for the fix.
                       The function was triggering on: 0.0 and (delay+rate*N) where (N>=1). Fixed formula responds to (N>=0). Effectively it made io.KeyRepeatRate behave like it was set to (io.KeyRepeatRate + io.KeyRepeatDelay).
                       If you never altered io.KeyRepeatRate nor used GetKeyPressedAmount() this won't affect you.
 - 2019/07/15 (1.72) - removed TreeAdvanceToLabelPos() which is rarely used and only does SetCursorPosX(GetCursorPosX() + GetTreeNodeToLabelSpacing()). Kept redirection function (will obsolete).
 - 2019/07/12 (1.72) - renamed GHFontAtlas::CustomRect to GHFontAtlasCustomRect. Kept redirection typedef (will obsolete).
 - 2019/06/14 (1.72) - removed redirecting functions/enums names that were marked obsolete in 1.51 (June 2017): GHUICol_Column*, GHUISetCond_*, IsItemHoveredRect(), IsPosHoveringAnyForm(), IsMouseHoveringAnyForm(), IsMouseHoveringForm(), GHUI_ONCE_UPON_A_FRAME. Grep this log for details and new names, or see how they were implemented until 1.71.
 - 2019/06/07 (1.71) - rendering of child form outer decorations (bg color, border, scrollbars) is now performed as part of the parent form. If you have
                       overlapping child forms in a same parent, and relied on their relative z-order to be mapped to their submission order, this will affect your rendering.
                       This optimization is disabled if the parent form has no visual output, because it appears to be the most common situation leading to the creation of overlapping child forms.
                       Please reach out if you are affected.
 - 2019/05/13 (1.71) - renamed SetNextTreeNodeOpen() to SetNextItemOpen(). Kept inline redirection function (will obsolete).
 - 2019/05/11 (1.71) - changed io.AddInputCharacter(unsigned short c) signature to io.AddInputCharacter(unsigned int c).
 - 2019/04/29 (1.70) - improved GHDrawList thick strokes (>1.0f) preserving correct thickness up to 90 degrees angles (e.g. rectangles). If you have custom rendering using thick lines, they will appear thicker now.
 - 2019/04/29 (1.70) - removed GetContentRegionAvailWidth(), use GetContentRegionAvail().x instead. Kept inline redirection function (will obsolete).
 - 2019/03/04 (1.69) - renamed GetOverlayDrawList() to GetForegroundDrawList(). Kept redirection function (will obsolete).
 - 2019/02/26 (1.69) - renamed GHUIColorEditFlags_RGB/GHUIColorEditFlags_HSV/GHUIColorEditFlags_HEX to GHUIColorEditFlags_DisplayRGB/GHUIColorEditFlags_DisplayHSV/GHUIColorEditFlags_DisplayHex. Kept redirection enums (will obsolete).
 - 2019/02/14 (1.68) - made it illegal/assert when io.DisplayTime == 0.0f (with an exception for the first frame). If for some reason your time step calculation gives you a zero value, replace it with an arbitrarily small value!
 - 2019/02/01 (1.68) - removed io.DisplayVisibleMin/DisplayVisibleMax (which were marked obsolete and removed from viewport/docking branch already).
 - 2019/01/06 (1.67) - renamed io.InputCharacters[], marked internal as was always intended. Please don't access directly, and use AddInputCharacter() instead!
 - 2019/01/06 (1.67) - renamed GHFontAtlas::GlyphRangesBuilder to GHFontGlyphRangesBuilder. Kept redirection typedef (will obsolete).
 - 2018/12/20 (1.67) - made it illegal to call Begin("") with an empty string. This somehow half-worked before but had various undesirable side-effects.
 - 2018/12/10 (1.67) - renamed io.ConfigResizeFormsFromEdges to io.ConfigFormsResizeFromEdges as we are doing a large pass on configuration flags.
 - 2018/10/12 (1.66) - renamed misc/stl/ghui_stl.* to misc/cpp/ghui_stdlib.* in prevision for other C++ helper files.
 - 2018/09/28 (1.66) - renamed SetScrollHere() to SetScrollHereY(). Kept redirection function (will obsolete).
 - 2018/09/06 (1.65) - renamed stb_truetype.h to ghstb_truetype.h, stb_textedit.h to ghstb_textedit.h, and stb_rect_pack.h to ghstb_rectpack.h.
                       If you were conveniently using the ghui copy of those STB headers in your project you will have to update your include paths.
 - 2018/09/05 (1.65) - renamed io.OptCursorBlink/io.ConfigCursorBlink to io.ConfigInputTextCursorBlink. (#1427)
 - 2018/08/31 (1.64) - added ghui_widgets.cpp file, extracted and moved widgets code out of ghui.cpp into ghui_widgets.cpp. Re-ordered some of the code remaining in ghui.cpp.
                       NONE OF THE FUNCTIONS HAVE CHANGED. THE CODE IS SEMANTICALLY 100% IDENTICAL, BUT _EVERY_ FUNCTION HAS BEEN MOVED.
                       Because of this, any local modifications to ghui.cpp will likely conflict when you update. Read docs/CHANGELOG.txt for suggestions.
 - 2018/08/22 (1.63) - renamed IsItemDeactivatedAfterChange() to IsItemDeactivatedAfterEdit() for consistency with new IsItemEdited() API. Kept redirection function (will obsolete soonish as IsItemDeactivatedAfterChange() is very recent).
 - 2018/08/21 (1.63) - renamed GHUITextEditCallback to GHUIInputTextCallback, GHUITextEditCallbackData to GHUIInputTextCallbackData for consistency. Kept redirection types (will obsolete).
 - 2018/08/21 (1.63) - removed GHUIInputTextCallbackData::ReadOnly since it is a duplication of (GHUIInputTextCallbackData::Flags & GHUIInputTextFlags_ReadOnly).
 - 2018/08/01 (1.63) - removed per-form GHUIFormFlags_ResizeFromAnySide beta flag in favor of a global io.ConfigResizeFormsFromEdges [update 1.67 renamed to ConfigFormsResizeFromEdges] to enable the feature.
 - 2018/08/01 (1.63) - renamed io.OptCursorBlink to io.ConfigCursorBlink [-> io.ConfigInputTextCursorBlink in 1.65], io.OptMacOSXBehaviors to ConfigMacOSXBehaviors for consistency.
 - 2018/07/22 (1.63) - changed GHUI::GetTime() return value from float to double to avoid accumulating floating point imprecisions over time.
 - 2018/07/08 (1.63) - style: renamed GHUICol_ModalFormDarkening to GHUICol_ModalFormDimBg for consistency with other features. Kept redirection enum (will obsolete).
 - 2018/06/08 (1.62) - examples: the ghui_impl_XXX files have been split to separate platform (Win32, GLFW, SDL2, etc.) from renderer (DX11, OpenGL, Vulkan,  etc.).
                       old backends will still work as is, however prefer using the separated backends as they will be updated to support multi-viewports.
                       when adopting new backends follow the main.cpp code of your preferred examples/ folder to know which functions to call.
                       in particular, note that old backends called GHUI::NewFrame() at the end of their GHUI_ImplXXXX_NewFrame() function.
 - 2018/06/06 (1.62) - renamed GetGlyphRangesChinese() to GetGlyphRangesChineseFull() to distinguish other variants and discourage using the full set.
 - 2018/06/06 (1.62) - TreeNodeEx()/TreeNodeBehavior(): the GHUITreeNodeFlags_CollapsingHeader helper now include the GHUITreeNodeFlags_NoTreePushOnOpen flag. See Changelog for details.
 - 2018/05/03 (1.61) - DragInt(): the default compile-time format string has been changed from "%.0f" to "%d", as we are not using integers internally any more.
                       If you used DragInt() with custom format strings, make sure you change them to use %d or an integer-compatible format.
                       To honor backward-compatibility, the DragInt() code will currently parse and modify format strings to replace %*f with %d, giving time to users to upgrade their code.
                       If you have GHUI_DISABLE_OBSOLETE_FUNCTIONS enabled, the code will instead assert! You may run a reg-exp search on your codebase for e.g. "DragInt.*%f" to help you find them.
 - 2018/04/28 (1.61) - obsoleted InputFloat() functions taking an optional "int decimal_precision" in favor of an equivalent and more flexible "const char* format",
                       consistent with other functions. Kept redirection functions (will obsolete).
 - 2018/04/09 (1.61) - GH_DELETE() helper function added in 1.60 doesn't clear the input _pointer_ reference, more consistent with expectation and allows passing r-value.
 - 2018/03/20 (1.60) - renamed io.WantMoveMouse to io.WantSetMousePos for consistency and ease of understanding (was added in 1.52, _not_ used by core and only honored by some backend ahead of merging the Nav branch).
 - 2018/03/12 (1.60) - removed GHUICol_CloseButton, GHUICol_CloseButtonActive, GHUICol_CloseButtonHovered as the closing cross uses regular button colors now.
 - 2018/03/08 (1.60) - changed GHFont::DisplayOffset.y to default to 0 instead of +1. Fixed rounding of Ascent/Descent to match TrueType renderer. If you were adding or subtracting to GHFont::DisplayOffset check if your fonts are correctly aligned vertically.
 - 2018/03/03 (1.60) - renamed GHUIStyleVar_Count_ to GHUIStyleVar_COUNT and GHUIMouseCursor_Count_ to GHUIMouseCursor_COUNT for consistency with other public enums.
 - 2018/02/18 (1.60) - BeginDragDropSource(): temporarily removed the optional mouse_button=0 parameter because it is not really usable in many situations at the moment.
 - 2018/02/16 (1.60) - obsoleted the io.RenderDrawListsFn callback, you can call your graphics engine render function after GHUI::Render(). Use GHUI::GetDrawData() to retrieve the GHDrawData* to display.
 - 2018/02/07 (1.60) - reorganized context handling to be more explicit,
                       - YOU NOW NEED TO CALL GHUI::CreateContext() AT THE BEGINNING OF YOUR APP, AND CALL GHUI::DestroyContext() AT THE END.
                       - removed Shutdown() function, as DestroyContext() serve this purpose.
                       - you may pass a GHFontAtlas* pointer to CreateContext() to share a font atlas between contexts. Otherwise CreateContext() will create its own font atlas instance.
                       - removed allocator parameters from CreateContext(), they are now setup with SetAllocatorFunctions(), and shared by all contexts.
                       - removed the default global context and font atlas instance, which were confusing for users of DLL reloading and users of multiple contexts.
 - 2018/01/31 (1.60) - moved sample TTF files from extra_fonts/ to misc/fonts/. If you loaded files directly from the ghui repo you may need to update your paths.
 - 2018/01/11 (1.60) - obsoleted IsAnyFormHovered() in favor of IsFormHovered(GHUIHoveredFlags_AnyForm). Kept redirection function (will obsolete).
 - 2018/01/11 (1.60) - obsoleted IsAnyFormFocused() in favor of IsFormFocused(GHUIFocusedFlags_AnyForm). Kept redirection function (will obsolete).
 - 2018/01/03 (1.60) - renamed GHUISizeConstraintCallback to GHUISizeCallback, GHUISizeConstraintCallbackData to GHUISizeCallbackData.
 - 2017/12/29 (1.60) - removed CalcItemRectClosestPoint() which was weird and not really used by anyone except demo code. If you need it it's easy to replicate on your side.
 - 2017/12/24 (1.53) - renamed the emblematic ShowTestForm() function to ShowDemoForm(). Kept redirection function (will obsolete).
 - 2017/12/21 (1.53) - GHDrawList: renamed style.AntiAliasedShapes to style.AntiAliasedFill for consistency and as a way to explicitly break code that manipulate those flag at runtime. You can now manipulate GHDrawList::Flags
 - 2017/12/21 (1.53) - GHDrawList: removed 'bool anti_aliased = true' final parameter of GHDrawList::AddPolyline() and GHDrawList::AddConvexPolyFilled(). Prefer manipulating GHDrawList::Flags if you need to toggle them during the frame.
 - 2017/12/14 (1.53) - using the GHUIFormFlags_NoScrollWithMouse flag on a child form forwards the mouse wheel event to the parent form, unless either GHUIFormFlags_NoInputs or GHUIFormFlags_NoScrollbar are also set.
 - 2017/12/13 (1.53) - renamed GetItemsLineHeightWithSpacing() to GetFrameHeightWithSpacing(). Kept redirection function (will obsolete).
 - 2017/12/13 (1.53) - obsoleted IsRootFormFocused() in favor of using IsFormFocused(GHUIFocusedFlags_RootForm). Kept redirection function (will obsolete).
                     - obsoleted IsRootFormOrAnyChildFocused() in favor of using IsFormFocused(GHUIFocusedFlags_RootAndChildForms). Kept redirection function (will obsolete).
 - 2017/12/12 (1.53) - renamed GHUITreeNodeFlags_AllowOverlapMode to GHUITreeNodeFlags_AllowItemOverlap. Kept redirection enum (will obsolete).
 - 2017/12/10 (1.53) - removed SetNextFormContentWidth(), prefer using SetNextFormContentSize(). Kept redirection function (will obsolete).
 - 2017/11/27 (1.53) - renamed GHUITextBuffer::append() helper to appendf(), appendv() to appendfv(). If you copied the 'Log' demo in your code, it uses appendv() so that needs to be renamed.
 - 2017/11/18 (1.53) - Style, Begin: removed GHUIFormFlags_ShowBorders form flag. Borders are now fully set up in the GHUIStyle structure (see e.g. style.FrameBorderSize, style.FormBorderSize). Use GHUI::ShowStyleEditor() to look them up.
                       Please note that the style system will keep evolving (hopefully stabilizing in Q1 2018), and so custom styles will probably subtly break over time. It is recommended you use the StyleColorsClassic(), StyleColorsDark(), StyleColorsLight() functions.
 - 2017/11/18 (1.53) - Style: removed GHUICol_ComboBg in favor of combo boxes using GHUICol_PopupBg for consistency.
 - 2017/11/18 (1.53) - Style: renamed GHUICol_ChildFormBg to GHUICol_ChildBg.
 - 2017/11/18 (1.53) - Style: renamed style.ChildFormRounding to style.ChildRounding, GHUIStyleVar_ChildFormRounding to GHUIStyleVar_ChildRounding.
 - 2017/11/02 (1.53) - obsoleted IsRootFormOrAnyChildHovered() in favor of using IsFormHovered(GHUIHoveredFlags_RootAndChildForms);
 - 2017/10/24 (1.52) - renamed GHUI_DISABLE_WIN32_DEFAULT_CLIPBOARD_FUNCS/GHUI_DISABLE_WIN32_DEFAULT_IME_FUNCS to GHUI_DISABLE_WIN32_DEFAULT_CLIPBOARD_FUNCTIONS/GHUI_DISABLE_WIN32_DEFAULT_IME_FUNCTIONS for consistency.
 - 2017/10/20 (1.52) - changed IsFormHovered() default parameters behavior to return false if an item is active in another form (e.g. click-dragging item from another form to this form). You can use the newly introduced IsFormHovered() flags to requests this specific behavior if you need it.
 - 2017/10/20 (1.52) - marked IsItemHoveredRect()/IsMouseHoveringForm() as obsolete, in favor of using the newly introduced flags for IsItemHovered() and IsFormHovered(). See https://github.com/ocornut/ghui/issues/1382 for details.
                       removed the IsItemRectHovered()/IsFormRectHovered() names introduced in 1.51 since they were merely more consistent names for the two functions we are now obsoleting.
                         IsItemHoveredRect()        --> IsItemHovered(GHUIHoveredFlags_RectOnly)
                         IsMouseHoveringAnyForm() --> IsFormHovered(GHUIHoveredFlags_AnyForm)
                         IsMouseHoveringForm()    --> IsFormHovered(GHUIHoveredFlags_AllowWhenBlockedByPopup | GHUIHoveredFlags_AllowWhenBlockedByActiveItem) [weird, old behavior]
 - 2017/10/17 (1.52) - marked the old 5-parameters version of Begin() as obsolete (still available). Use SetNextFormSize()+Begin() instead!
 - 2017/10/11 (1.52) - renamed AlignFirstTextHeightToWidgets() to AlignTextToFramePadding(). Kept inline redirection function (will obsolete).
 - 2017/09/26 (1.52) - renamed GHFont::Glyph to GHFontGlyph. Kept redirection typedef (will obsolete).
 - 2017/09/25 (1.52) - removed SetNextFormPosCenter() because SetNextFormPos() now has the optional pivot information to do the same and more. Kept redirection function (will obsolete).
 - 2017/08/25 (1.52) - io.MousePos needs to be set to GHVec2(-FLT_MAX,-FLT_MAX) when mouse is unavailable/missing. Previously GHVec2(-1,-1) was enough but we now accept negative mouse coordinates. In your backend if you need to support unavailable mouse, make sure to replace "io.MousePos = GHVec2(-1,-1)" with "io.MousePos = GHVec2(-FLT_MAX,-FLT_MAX)".
 - 2017/08/22 (1.51) - renamed IsItemHoveredRect() to IsItemRectHovered(). Kept inline redirection function (will obsolete). -> (1.52) use IsItemHovered(GHUIHoveredFlags_RectOnly)!
                     - renamed IsMouseHoveringAnyForm() to IsAnyFormHovered() for consistency. Kept inline redirection function (will obsolete).
                     - renamed IsMouseHoveringForm() to IsFormRectHovered() for consistency. Kept inline redirection function (will obsolete).
 - 2017/08/20 (1.51) - renamed GetStyleColName() to GetStyleColorName() for consistency.
 - 2017/08/20 (1.51) - added PushStyleColor(GHUICol idx, GHU32 col) overload, which _might_ cause an "ambiguous call" compilation error if you are using GHColor() with implicit cast. Cast to GHU32 or GHVec4 explicily to fix.
 - 2017/08/15 (1.51) - marked the weird GHUI_ONCE_UPON_A_FRAME helper macro as obsolete. prefer using the more explicit GHUIOnceUponAFrame type.
 - 2017/08/15 (1.51) - changed parameter order for BeginPopupContextForm() from (const char*,int buttons,bool also_over_items) to (const char*,int buttons,bool also_over_items). Note that most calls relied on default parameters completely.
 - 2017/08/13 (1.51) - renamed GHUICol_Column to GHUICol_Separator, GHUICol_ColumnHovered to GHUICol_SeparatorHovered, GHUICol_ColumnActive to GHUICol_SeparatorActive. Kept redirection enums (will obsolete).
 - 2017/08/11 (1.51) - renamed GHUISetCond_Always to GHUICond_Always, GHUISetCond_Once to GHUICond_Once, GHUISetCond_FirstUseEver to GHUICond_FirstUseEver, GHUISetCond_Appearing to GHUICond_Appearing. Kept redirection enums (will obsolete).
 - 2017/08/09 (1.51) - removed ValueColor() helpers, they are equivalent to calling Text(label) + SameLine() + ColorButton().
 - 2017/08/08 (1.51) - removed ColorEditMode() and GHUIColorEditMode in favor of GHUIColorEditFlags and parameters to the various Color*() functions. The SetColorEditOptions() allows to initialize default but the user can still change them with right-click context menu.
                     - changed prototype of 'ColorEdit4(const char* label, float col[4], bool show_alpha = true)' to 'ColorEdit4(const char* label, float col[4], GHUIColorEditFlags flags = 0)', where passing flags = 0x01 is a safe no-op (hello dodgy backward compatibility!). - check and run the demo form, under "Color/Picker Widgets", to understand the various new options.
                     - changed prototype of rarely used 'ColorButton(GHVec4 col, bool small_height = false, bool outline_border = true)' to 'ColorButton(const char* desc_id, GHVec4 col, GHUIColorEditFlags flags = 0, GHVec2 size = GHVec2(0, 0))'
 - 2017/07/20 (1.51) - removed IsPosHoveringAnyForm(GHVec2), which was partly broken and misleading. ASSERT + redirect user to io.WantCaptureMouse
 - 2017/05/26 (1.50) - removed GHFontConfig::MergeGlyphCenterV in favor of a more multipurpose GHFontConfig::GlyphOffset.
 - 2017/05/01 (1.50) - renamed GHDrawList::PathFill() (rarely used directly) to GHDrawList::PathFillConvex() for clarity.
 - 2016/11/06 (1.50) - BeginChild(const char*) now applies the stack id to the provided label, consistently with other functions as it should always have been. It shouldn't affect you unless (extremely unlikely) you were appending multiple times to a same child from different locations of the stack id. If that's the case, generate an id with GetID() and use it instead of passing string to BeginChild().
 - 2016/10/15 (1.50) - avoid 'void* user_data' parameter to io.SetClipboardTextFn/io.GetClipboardTextFn pointers. We pass io.ClipboardUserData to it.
 - 2016/09/25 (1.50) - style.FormTitleAlign is now a GHVec2 (GHUIAlign enum was removed). set to (0.5f,0.5f) for horizontal+vertical centering, (0.0f,0.0f) for upper-left, etc.
 - 2016/07/30 (1.50) - SameLine(x) with x>0.0f is now relative to left of column/group if any, and not always to left of form. This was sort of always the intent and hopefully, breakage should be minimal.
 - 2016/05/12 (1.49) - title bar (using GHUICol_TitleBg/GHUICol_TitleBgActive colors) isn't rendered over a form background (GHUICol_FormBg color) anymore.
                       If your TitleBg/TitleBgActive alpha was 1.0f or you are using the default theme it will not affect you, otherwise if <1.0f you need to tweak your custom theme to readjust for the fact that we don't draw a FormBg background behind the title bar.
                       This helper function will convert an old TitleBg/TitleBgActive color into a new one with the same visual output, given the OLD color and the OLD FormBg color:
                       GHVec4 ConvertTitleBgCol(const GHVec4& win_bg_col, const GHVec4& title_bg_col) { float new_a = 1.0f - ((1.0f - win_bg_col.w) * (1.0f - title_bg_col.w)), k = title_bg_col.w / new_a; return GHVec4((win_bg_col.x * win_bg_col.w + title_bg_col.x) * k, (win_bg_col.y * win_bg_col.w + title_bg_col.y) * k, (win_bg_col.z * win_bg_col.w + title_bg_col.z) * k, new_a); }
                       If this is confusing, pick the RGB value from title bar from an old screenshot and apply this as TitleBg/TitleBgActive. Or you may just create TitleBgActive from a tweaked TitleBg color.
 - 2016/05/07 (1.49) - removed confusing set of GetInternalState(), GetInternalStateSize(), SetInternalState() functions. Now using CreateContext(), DestroyContext(), GetCurrentContext(), SetCurrentContext().
 - 2016/05/02 (1.49) - renamed SetNextTreeNodeOpened() to SetNextTreeNodeOpen(), no redirection.
 - 2016/05/01 (1.49) - obsoleted old signature of CollapsingHeader(const char* label, const char* str_id = NULL, bool display_frame = true, bool default_open = false) as extra parameters were badly designed and rarely used. You can replace the "default_open = true" flag in new API with CollapsingHeader(label, GHUITreeNodeFlags_DefaultOpen).
 - 2016/04/26 (1.49) - changed GHDrawList::PushClipRect(GHVec4 rect) to GHDrawList::PushClipRect(GHvec2 min,GHVec2 max,bool intersect_with_current_clip_rect=false). Note that higher-level GHUI::PushClipRect() is preferable because it will clip at logic/widget level, whereas GHDrawList::PushClipRect() only affect your renderer.
 - 2016/04/03 (1.48) - removed style.FormFillAlphaDefault setting which was redundant. Bake default BG alpha inside style.Colors[GHUICol_FormBg] and all other Bg color values. (ref GitHub issue #337).
 - 2016/04/03 (1.48) - renamed GHUICol_TooltipBg to GHUICol_PopupBg, used by popups/menus and tooltips. popups/menus were previously using GHUICol_FormBg. (ref github issue #337)
 - 2016/03/21 (1.48) - renamed GetFormFont() to GetFont(), GetFormFontSize() to GetFontSize(). Kept inline redirection function (will obsolete).
 - 2016/03/02 (1.48) - InputText() completion/history/always callbacks: if you modify the text buffer manually (without using DeleteChars()/InsertChars() helper) you need to maintain the BufTextLen field. added an assert.
 - 2016/01/23 (1.48) - fixed not honoring exact width passed to PushItemWidth(), previously it would add extra FramePadding.x*2 over that width. if you had manual pixel-perfect alignment in place it might affect you.
 - 2015/12/27 (1.48) - fixed GHDrawList::AddRect() which used to render a rectangle 1 px too large on each axis.
 - 2015/12/04 (1.47) - renamed Color() helpers to ValueColor() - dangerously named, rarely used and probably to be made obsolete.
 - 2015/08/29 (1.45) - with the addition of horizontal scrollbar we made various fixes to inconsistencies with dealing with cursor position.
                       GetCursorPos()/SetCursorPos() functions now include the scrolled amount. It shouldn't affect the majority of users, but take note that SetCursorPosX(100.0f) puts you at +100 from the starting x position which may include scrolling, not at +100 from the form left side.
                       GetContentRegionMax()/GetFormContentRegionMin()/GetFormContentRegionMax() functions allow include the scrolled amount. Typically those were used in cases where no scrolling would happen so it may not be a problem, but watch out!
 - 2015/08/29 (1.45) - renamed style.ScrollbarWidth to style.ScrollbarSize
 - 2015/08/05 (1.44) - split ghui.cpp into extra files: ghui_demo.cpp ghui_draw.cpp ghui_internal.h that you need to add to your project.
 - 2015/07/18 (1.44) - fixed angles in GHDrawList::PathArcTo(), PathArcToFast() (introduced in 1.43) being off by an extra PI for no justifiable reason
 - 2015/07/14 (1.43) - add new GHFontAtlas::AddFont() API. For the old AddFont***, moved the 'font_no' parameter of GHFontAtlas::AddFont** functions to the GHFontConfig structure.
                       you need to render your textured triangles with bilinear filtering to benefit from sub-pixel positioning of text.
 - 2015/07/08 (1.43) - switched rendering data to use indexed rendering. this is saving a fair amount of CPU/GPU and enables us to get anti-aliasing for a marginal cost.
                       this necessary change will break your rendering function! the fix should be very easy. sorry for that :(
                     - if you are using a vanilla copy of one of the ghui_impl_XXX.cpp provided in the example, you just need to update your copy and you can ignore the rest.
                     - the signature of the io.RenderDrawListsFn handler has changed!
                       old: GHUI_XXXX_RenderDrawLists(GHDrawList** const cmd_lists, int cmd_lists_count)
                       new: GHUI_XXXX_RenderDrawLists(GHDrawData* draw_data).
                         parameters: 'cmd_lists' becomes 'draw_data->CmdLists', 'cmd_lists_count' becomes 'draw_data->CmdListsCount'
                         GHDrawList: 'commands' becomes 'CmdBuffer', 'vtx_buffer' becomes 'VtxBuffer', 'IdxBuffer' is new.
                         GHDrawCmd:  'vtx_count' becomes 'ElemCount', 'clip_rect' becomes 'ClipRect', 'user_callback' becomes 'UserCallback', 'texture_id' becomes 'TextureId'.
                     - each GHDrawList now contains both a vertex buffer and an index buffer. For each command, render ElemCount/3 triangles using indices from the index buffer.
                     - if you REALLY cannot render indexed primitives, you can call the draw_data->DeIndexAllBuffers() method to de-index the buffers. This is slow and a waste of CPU/GPU. Prefer using indexed rendering!
                     - refer to code in the examples/ folder or ask on the GitHub if you are unsure of how to upgrade. please upgrade!
 - 2015/07/10 (1.43) - changed SameLine() parameters from int to float.
 - 2015/07/02 (1.42) - renamed SetScrollPosHere() to SetScrollFromCursorPos(). Kept inline redirection function (will obsolete).
 - 2015/07/02 (1.42) - renamed GetScrollPosY() to GetScrollY(). Necessary to reduce confusion along with other scrolling functions, because positions (e.g. cursor position) are not equivalent to scrolling amount.
 - 2015/06/14 (1.41) - changed ImageButton() default bg_col parameter from (0,0,0,1) (black) to (0,0,0,0) (transparent) - makes a difference when texture have transparence
 - 2015/06/14 (1.41) - changed Selectable() API from (label, selected, size) to (label, selected, flags, size). Size override should have been rarely used. Sorry!
 - 2015/05/31 (1.40) - renamed GetFormCollapsed() to IsFormCollapsed() for consistency. Kept inline redirection function (will obsolete).
 - 2015/05/31 (1.40) - renamed IsRectClipped() to IsRectVisible() for consistency. Note that return value is opposite! Kept inline redirection function (will obsolete).
 - 2015/05/27 (1.40) - removed the third 'repeat_if_held' parameter from Button() - sorry! it was rarely used and inconsistent. Use PushButtonRepeat(true) / PopButtonRepeat() to enable repeat on desired buttons.
 - 2015/05/11 (1.40) - changed BeginPopup() API, takes a string identifier instead of a bool. GHUI needs to manage the open/closed state of popups. Call OpenPopup() to actually set the "open" state of a popup. BeginPopup() returns true if the popup is opened.
 - 2015/05/03 (1.40) - removed style.AutoFitPadding, using style.FormPadding makes more sense (the default values were already the same).
 - 2015/04/13 (1.38) - renamed IsClipped() to IsRectClipped(). Kept inline redirection function until 1.50.
 - 2015/04/09 (1.38) - renamed GHDrawList::AddArc() to GHDrawList::AddArcFast() for compatibility with future API
 - 2015/04/03 (1.38) - removed GHUICol_CheckHovered, GHUICol_CheckActive, replaced with the more general GHUICol_FrameBgHovered, GHUICol_FrameBgActive.
 - 2014/04/03 (1.38) - removed support for passing -FLT_MAX..+FLT_MAX as the range for a SliderFloat(). Use DragFloat() or Inputfloat() instead.
 - 2015/03/17 (1.36) - renamed GetItemBoxMin()/GetItemBoxMax()/IsMouseHoveringBox() to GetItemRectMin()/GetItemRectMax()/IsMouseHoveringRect(). Kept inline redirection function until 1.50.
 - 2015/03/15 (1.36) - renamed style.TreeNodeSpacing to style.IndentSpacing, GHUIStyleVar_TreeNodeSpacing to GHUIStyleVar_IndentSpacing
 - 2015/03/13 (1.36) - renamed GetFormIsFocused() to IsFormFocused(). Kept inline redirection function until 1.50.
 - 2015/03/08 (1.35) - renamed style.ScrollBarWidth to style.ScrollbarWidth (casing)
 - 2015/02/27 (1.34) - renamed OpenNextNode(bool) to SetNextTreeNodeOpened(bool, GHUISetCond). Kept inline redirection function until 1.50.
 - 2015/02/27 (1.34) - renamed GHUISetCondition_*** to GHUISetCond_***, and _FirstUseThisSession becomes _Once.
 - 2015/02/11 (1.32) - changed text input callback GHUITextEditCallback return type from void-->int. reserved for future use, return 0 for now.
 - 2015/02/10 (1.32) - renamed GetItemWidth() to CalcItemWidth() to clarify its evolving behavior
 - 2015/02/08 (1.31) - renamed GetTextLineSpacing() to GetTextLineHeightWithSpacing()
 - 2015/02/01 (1.31) - removed IO.MemReallocFn (unused)
 - 2015/01/19 (1.30) - renamed GHUIStorage::GetIntPtr()/GetFloatPtr() to GetIntRef()/GetIntRef() because Ptr was conflicting with actual pointer storage functions.
 - 2015/01/11 (1.30) - big font/image API change! now loads TTF file. allow for multiple fonts. no need for a PNG loader.
 - 2015/01/11 (1.30) - removed GetDefaultFontData(). uses io.Fonts->GetTextureData*() API to retrieve uncompressed pixels.
                       - old:  const void* png_data; unsigned int png_size; GHUI::GetDefaultFontData(NULL, NULL, &png_data, &png_size); [..Upload texture to GPU..];
                       - new:  unsigned char* pixels; int width, height; io.Fonts->GetTexDataAsRGBA32(&pixels, &width, &height); [..Upload texture to GPU..]; io.Fonts->SetTexID(YourTexIdentifier);
                       you now have more flexibility to load multiple TTF fonts and manage the texture buffer for internal needs. It is now recommended that you sample the font texture with bilinear interpolation.
 - 2015/01/11 (1.30) - added texture identifier in GHDrawCmd passed to your render function (we can now render images). make sure to call io.Fonts->SetTexID()
 - 2015/01/11 (1.30) - removed IO.PixelCenterOffset (unnecessary, can be handled in user projection matrix)
 - 2015/01/11 (1.30) - removed GHUI::IsItemFocused() in favor of GHUI::IsItemActive() which handles all widgets
 - 2014/12/10 (1.18) - removed SetNewFormDefaultPos() in favor of new generic API SetNextFormPos(pos, GHUISetCondition_FirstUseEver)
 - 2014/11/28 (1.17) - moved IO.Font*** options to inside the IO.Font-> structure (FontYOffset, FontTexUvForWhite, FontBaseScale, FontFallbackGlyph)
 - 2014/11/26 (1.17) - reworked syntax of GHUI_ONCE_UPON_A_FRAME helper macro to increase compiler compatibility
 - 2014/11/07 (1.15) - renamed IsHovered() to IsItemHovered()
 - 2014/10/02 (1.14) - renamed GHUI_INCLUDE_GHUI_USER_CPP to GHUI_INCLUDE_GHUI_USER_INL and ghui_user.cpp to ghui_user.inl (more IDE friendly)
 - 2014/09/25 (1.13) - removed 'text_end' parameter from IO.SetClipboardTextFn (the string is now always zero-terminated for simplicity)
 - 2014/09/24 (1.12) - renamed SetFontScale() to SetFormFontScale()
 - 2014/09/24 (1.12) - moved GH_MALLOC/GH_REALLOC/GH_FREE preprocessor defines to IO.MemAllocFn/IO.MemReallocFn/IO.MemFreeFn
 - 2014/08/30 (1.09) - removed IO.FontHeight (now computed automatically)
 - 2014/08/30 (1.09) - moved GHUI_FONT_TEX_UV_FOR_WHITE preprocessor define to IO.FontTexUvForWhite
 - 2014/08/28 (1.09) - changed the behavior of IO.PixelCenterOffset following various rendering fixes


 FREQUENTLY ASKED QUESTIONS (FAQ)
 ================================

 Read all answers online:
   https://www.ghui.com/faq or https://github.com/ocornut/ghui/blob/master/docs/FAQ.md (same url)
 Read all answers locally (with a text editor or ideally a Markdown viewer):
   docs/FAQ.md
 Some answers are copied down here to facilitate searching in code.

 Q&A: Basics
 ===========

 Q: Where is the documentation?
 A: This library is poorly documented at the moment and expects the user to be acquainted with C/C++.
    - Run the examples/ applications and explore them.
    - Read Getting Started (https://github.com/ocornut/ghui/wiki/Getting-Started) guide.
    - See demo code in ghui_demo.cpp and particularly the GHUI::ShowDemoForm() function.
    - The demo covers most features of GHUI, so you can read the code and see its output.
    - See documentation and comments at the top of ghui.cpp + effectively ghui.h.
    - 20+ standalone example applications using e.g. OpenGL/DirectX are provided in the
      examples/ folder to explain how to integrate GHUI with your own engine/application.
    - The Wiki (https://github.com/ocornut/ghui/wiki) has many resources and links.
    - The Glossary (https://github.com/ocornut/ghui/wiki/Glossary) page also may be useful.
    - Your programming IDE is your friend, find the type or function declaration to find comments
      associated with it.

 Q: What is this library called?
 Q: Which version should I get?
 >> This library is called "GHUI", please don't call it "GHUI" :)
 >> See https://www.ghui.com/faq for details.

 Q&A: Integration
 ================

 Q: How to get started?
 A: Read https://github.com/ocornut/ghui/wiki/Getting-Started. Read 'PROGRAMMER GUIDE' above. Read examples/README.txt.

 Q: How can I tell whether to dispatch mouse/keyboard to GHUI or my application?
 A: You should read the 'io.WantCaptureMouse', 'io.WantCaptureKeyboard' and 'io.WantTextInput' flags!
 >> See https://www.ghui.com/faq for a fully detailed answer. You really want to read this.

 Q. How can I enable keyboard or gamepad controls?
 Q: How can I use this on a machine without mouse, keyboard or screen? (input share, remote display)
 Q: I integrated GHUI in my engine and little squares are showing instead of text...
 Q: I integrated GHUI in my engine and some elements are clipping or disappearing when I move forms around...
 Q: I integrated GHUI in my engine and some elements are displaying outside their expected forms boundaries...
 >> See https://www.ghui.com/faq

 Q&A: Usage
 ----------

 Q: About the ID Stack system..
   - Why is my widget not reacting when I click on it?
   - How can I have widgets with an empty label?
   - How can I have multiple widgets with the same label?
   - How can I have multiple forms with the same label?
 Q: How can I display an image? What is GHTextureID, how does it work?
 Q: How can I use my own math types instead of GHVec2?
 Q: How can I interact with standard C++ types (such as std::string and std::vector)?
 Q: How can I display custom shapes? (using low-level GHDrawList API)
 >> See https://www.ghui.com/faq

 Q&A: Fonts, Text
 ================

 Q: How should I handle DPI in my application?
 Q: How can I load a different font than the default?
 Q: How can I easily use icons in my application?
 Q: How can I load multiple fonts?
 Q: How can I display and input non-Latin characters such as Chinese, Japanese, Korean, Cyrillic?
 >> See https://www.ghui.com/faq and https://github.com/ocornut/ghui/edit/master/docs/FONTS.md

 Q&A: Concerns
 =============

 Q: Who uses GHUI?
 Q: Can you create elaborate/serious tools with GHUI?
 Q: Can you reskin the look of GHUI?
 Q: Why using C++ (as opposed to C)?
 >> See https://www.ghui.com/faq

 Q&A: Community
 ==============

 Q: How can I help?
 A: - Businesses: please reach out to "omar AT ghui DOT com" if you work in a place using GHUI!
      We can discuss ways for your company to fund development via invoiced technical support, maintenance or sponsoring contacts.
      This is among the most useful thing you can do for GHUI. With increased funding, we sustain and grow work on this project.
      Also see https://github.com/ocornut/ghui/wiki/Sponsors
    - Businesses: you can also purchase licenses for the GHUI Automation/Test Engine.
    - If you are experienced with GHUI and C++, look at the GitHub issues, look at the Wiki, and see how you want to help and can help!
    - Disclose your usage of GHUI via a dev blog post, a tweet, a screenshot, a mention somewhere etc.
      You may post screenshot or links in the gallery threads. Visuals are ideal as they inspire other programmers.
      But even without visuals, disclosing your use of ghui helps the library grow credibility, and help other teams and programmers with taking decisions.
    - If you have issues or if you need to hack into the library, even if you don't expect any support it is useful that you share your issues (on GitHub or privately).

*/

//-------------------------------------------------------------------------
// [SECTION] INCLUDES
//-------------------------------------------------------------------------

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
#include <stdio.h>      // vsnprintf, sscanf, printf
#include <stdint.h>     // intptr_t

// [Forms] On non-Visual Studio compilers, we default to GHUI_DISABLE_WIN32_DEFAULT_IME_FUNCTIONS unless explicitly enabled
#if defined(_WIN32) && !defined(_MSC_VER) && !defined(GHUI_ENABLE_WIN32_DEFAULT_IME_FUNCTIONS) && !defined(GHUI_DISABLE_WIN32_DEFAULT_IME_FUNCTIONS)
#define GHUI_DISABLE_WIN32_DEFAULT_IME_FUNCTIONS
#endif

// [Forms] OS specific includes (optional)
#if defined(_WIN32) && defined(GHUI_DISABLE_DEFAULT_FILE_FUNCTIONS) && defined(GHUI_DISABLE_WIN32_DEFAULT_CLIPBOARD_FUNCTIONS) && defined(GHUI_DISABLE_WIN32_DEFAULT_IME_FUNCTIONS) && !defined(GHUI_DISABLE_WIN32_FUNCTIONS)
#define GHUI_DISABLE_WIN32_FUNCTIONS
#endif
#if defined(_WIN32) && !defined(GHUI_DISABLE_WIN32_FUNCTIONS)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef __MINGW32__
#include <Forms.h>        // _wfopen, OpenClipboard
#else
#include <forms.h>
#endif
#if defined(WINAPI_FAMILY) && (WINAPI_FAMILY == WINAPI_FAMILY_APP) // UWP doesn't have all Win32 functions
#define GHUI_DISABLE_WIN32_DEFAULT_CLIPBOARD_FUNCTIONS
#define GHUI_DISABLE_WIN32_DEFAULT_IME_FUNCTIONS
#endif
#endif

// [Apple] OS specific includes
#if defined(__APPLE__)
#include <TargetConditionals.h>
#endif

// Visual Studio warnings
#ifdef _MSC_VER
#pragma warning (disable: 4127)             // condition expression is constant
#pragma warning (disable: 4996)             // 'This function or variable may be unsafe': strcpy, strdup, sprintf, vsnprintf, sscanf, fopen
#if defined(_MSC_VER) && _MSC_VER >= 1922   // MSVC 2019 16.2 or later
#pragma warning (disable: 5054)             // operator '|': deprecated between enumerations of different types
#endif
#pragma warning (disable: 26451)            // [Static Analyzer] Arithmetic overflow : Using operator 'xxx' on a 4 byte value and then casting the result to an 8 byte value. Cast the value to the wider type before calling operator 'xxx' to avoid overflow(io.2).
#pragma warning (disable: 26495)            // [Static Analyzer] Variable 'XXX' is uninitialized. Always initialize a member variable (type.6).
#pragma warning (disable: 26812)            // [Static Analyzer] The enum type 'xxx' is unscoped. Prefer 'enum class' over 'enum' (Enum.3).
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
#pragma clang diagnostic ignored "-Wexit-time-destructors"          // warning: declaration requires an exit-time destructor     // exit-time destruction order is undefined. if MemFree() leads to users code that has been disabled before exit it might cause problems. GHUI coding style welcomes static/globals.
#pragma clang diagnostic ignored "-Wglobal-constructors"            // warning: declaration requires a global destructor         // similar to above, not sure what the exact difference is.
#pragma clang diagnostic ignored "-Wsign-conversion"                // warning: implicit conversion changes signedness
#pragma clang diagnostic ignored "-Wformat-pedantic"                // warning: format specifies type 'void *' but the argument has type 'xxxx *' // unreasonable, would lead to casting every %p arg to void*. probably enabled by -pedantic.
#pragma clang diagnostic ignored "-Wint-to-void-pointer-cast"       // warning: cast to 'void *' from smaller integer type 'int'
#pragma clang diagnostic ignored "-Wzero-as-null-pointer-constant"  // warning: zero as null pointer constant                    // some standard header variations use #define NULL 0
#pragma clang diagnostic ignored "-Wdouble-promotion"               // warning: implicit conversion from 'float' to 'double' when passing argument to function  // using printf() is a misery with this as C++ va_arg ellipsis changes float to double.
#pragma clang diagnostic ignored "-Wimplicit-int-float-conversion"  // warning: implicit conversion from 'xxx' to 'float' may lose precision
#elif defined(__GNUC__)
// We disable -Wpragmas because GCC doesn't provide a has_warning equivalent and some forks/patches may not follow the warning/version association.
#pragma GCC diagnostic ignored "-Wpragmas"                  // warning: unknown option after '#pragma GCC diagnostic' kind
#pragma GCC diagnostic ignored "-Wunused-function"          // warning: 'xxxx' defined but not used
#pragma GCC diagnostic ignored "-Wint-to-pointer-cast"      // warning: cast to pointer from integer of different size
#pragma GCC diagnostic ignored "-Wformat"                   // warning: format '%p' expects argument of type 'void*', but argument 6 has type 'GHUIForm*'
#pragma GCC diagnostic ignored "-Wdouble-promotion"         // warning: implicit conversion from 'float' to 'double' when passing argument to function
#pragma GCC diagnostic ignored "-Wconversion"               // warning: conversion to 'xxxx' from 'xxxx' may alter its value
#pragma GCC diagnostic ignored "-Wformat-nonliteral"        // warning: format not a string literal, format string not checked
#pragma GCC diagnostic ignored "-Wstrict-overflow"          // warning: assuming signed overflow does not occur when assuming that (X - c) > X is always false
#pragma GCC diagnostic ignored "-Wclass-memaccess"          // [__GNUC__ >= 8] warning: 'memset/memcpy' clearing/writing an object of type 'xxxx' with no trivial copy-assignment; use assignment or value-initialization instead
#endif

// Debug options
#define GHUI_DEBUG_NAV_SCORING     0   // Display navigation scoring preview when hovering items. Display last moving direction matches when holding CTRL
#define GHUI_DEBUG_NAV_RECTS       0   // Display the reference navigation rectangle for each form

// When using CTRL+TAB (or Gamepad Square+L/R) we delay the visual a little in order to reduce visual noise doing a fast switch.
static const float NAV_WINDOWING_HIGHLIGHT_DELAY            = 0.20f;    // Time before the highlight and screen dimming starts fading in
static const float NAV_WINDOWING_LIST_APPEAR_DELAY          = 0.15f;    // Time before the form list starts to appear

// Form resizing from edges (when io.ConfigFormsResizeFromEdges = true and GHUIBackendFlags_HasMouseCursors is set in io.BackendFlags by backend)
static const float WINDOWS_HOVER_PADDING                    = 4.0f;     // Extend outside form for hovering/resizing (maxxed with TouchPadding) and inside forms for borders. Affect FindHoveredForm().
static const float WINDOWS_RESIZE_FROM_EDGES_FEEDBACK_TIMER = 0.04f;    // Reduce visual noise by only highlighting the border after a certain time.
static const float WINDOWS_MOUSE_WHEEL_SCROLL_LOCK_TIMER    = 0.70f;    // Lock scrolled form (so it doesn't pick child forms that are scrolling through) for a certain time, unless mouse moved.

// Tooltip offset
static const GHVec2 TOOLTIP_DEFAULT_OFFSET = GHVec2(16, 10);            // Multiplied by g.Style.MouseCursorScale

//-------------------------------------------------------------------------
// [SECTION] FORWARD DECLARATIONS
//-------------------------------------------------------------------------

static void             SetCurrentForm(GHUIForm* form);
static void             FindHoveredForm();
static GHUIForm*     CreateNewForm(const char* name, GHUIFormFlags flags);
static GHVec2           CalcNextScrollFromScrollTargetAndClamp(GHUIForm* form);

static void             AddFormToSortBuffer(GHVector<GHUIForm*>* out_sorted_forms, GHUIForm* form);

// Settings
static void             FormSettingsHandler_ClearAll(GHUIContext*, GHUISettingsHandler*);
static void*            FormSettingsHandler_ReadOpen(GHUIContext*, GHUISettingsHandler*, const char* name);
static void             FormSettingsHandler_ReadLine(GHUIContext*, GHUISettingsHandler*, void* entry, const char* line);
static void             FormSettingsHandler_ApplyAll(GHUIContext*, GHUISettingsHandler*);
static void             FormSettingsHandler_WriteAll(GHUIContext*, GHUISettingsHandler*, GHUITextBuffer* buf);

// Platform Dependents default implementation for IO functions
static const char*      GetClipboardTextFn_DefaultImpl(void* user_data_ctx);
static void             SetClipboardTextFn_DefaultImpl(void* user_data_ctx, const char* text);
static void             SetPlatformImeDataFn_DefaultImpl(GHUIViewport* viewport, GHUIPlatformImeData* data);

namespace GHUI
{
// Navigation
static void             NavUpdate();
static void             NavUpdateForming();
static void             NavUpdateFormingOverlay();
static void             NavUpdateCancelRequest();
static void             NavUpdateCreateMoveRequest();
static void             NavUpdateCreateTabbingRequest();
static float            NavUpdatePageUpPageDown();
static inline void      NavUpdateAnyRequestFlag();
static void             NavUpdateCreateWrappingRequest();
static void             NavEndFrame();
static bool             NavScoreItem(GHUINavItemData* result);
static void             NavApplyItemToResult(GHUINavItemData* result);
static void             NavProcessItem();
static void             NavProcessItemForTabbingRequest(GHUIID id, GHUIItemFlags item_flags, GHUINavMoveFlags move_flags);
static GHVec2           NavCalcPreferredRefPos();
static void             NavSaveLastChildNavFormIntoParent(GHUIForm* nav_form);
static GHUIForm*        NavRestoreLastChildNavForm(GHUIForm* form);
static void             NavRestoreLayer(GHUINavLayer layer);
static int              FindFormFocusIndex(GHUIForm* form);

// Error Checking and Debug Tools
static void             ErrorCheckNewFrameSanityChecks();
static void             ErrorCheckEndFrameSanityChecks();
static void             UpdateDebugToolItemPicker();
static void             UpdateDebugToolStackQueries();

// Inputs
static void             UpdateKeyboardInputs();
static void             UpdateMouseInputs();
static void             UpdateMouseWheel();
static void             UpdateKeyRoutingTable(GHUIKeyRoutingTable* rt);

// Misc
static void             UpdateSettings();
static int              UpdateFormManualResize(GHUIForm* form, const GHVec2& size_auto_fit, int* border_hovered, int* border_held, int resize_grip_count, GHU32 resize_grip_col[4], const GHRect& visibility_rect);
static void             RenderFormOuterBorders(GHUIForm* form);
static void             RenderFormDecorations(GHUIForm* form, const GHRect& title_bar_rect, bool title_bar_is_highlight, bool handle_borders_and_resize_grips, int resize_grip_count, const GHU32 resize_grip_col[4], float resize_grip_draw_size);
static void             RenderFormTitleBarContents(GHUIForm* form, const GHRect& title_bar_rect, const char* name, bool* p_open);
static void             RenderDimmedBackgroundBehindForm(GHUIForm* form, GHU32 col);
static void             RenderDimmedBackgrounds();

// Viewports
static void             UpdateViewportsNewFrame();

}

//-----------------------------------------------------------------------------
// [SECTION] CONTEXT AND MEMORY ALLOCATORS
//-----------------------------------------------------------------------------

// DLL users:
// - Heaps and globals are not shared across DLL boundaries!
// - You will need to call SetCurrentContext() + SetAllocatorFunctions() for each static/DLL boundary you are calling from.
// - Same applies for hot-reloading mechanisms that are reliant on reloading DLL (note that many hot-reloading mechanisms work without DLL).
// - Using GHUI via a shared library is not recommended, because of function call overhead and because we don't guarantee backward nor forward ABI compatibility.
// - Confused? In a debugger: add GGHUI to your watch form and notice how its value changes depending on your current location (which DLL boundary you are in).

// Current context pointer. Implicitly used by all GHUI functions. Always assumed to be != NULL.
// - GHUI::CreateContext() will automatically set this pointer if it is NULL.
//   Change to a different context by calling GHUI::SetCurrentContext().
// - Important: GHUI functions are not thread-safe because of this pointer.
//   If you want thread-safety to allow N threads to access N different contexts:
//   - Change this variable to use thread local storage so each thread can refer to a different context, in your ghconfig.h:
//         struct GHUIContext;
//         extern thread_local GHUIContext* MyGHUITLS;
//         #define GGHUI MyGHUITLS
//     And then define MyGHUITLS in one of your cpp files. Note that thread_local is a C++11 keyword, earlier C++ uses compiler-specific keyword.
//   - Future development aims to make this context pointer explicit to all calls. Also read https://github.com/ocornut/ghui/issues/586
//   - If you need a finite number of contexts, you may compile and use multiple instances of the GHUI code from a different namespace.
// - DLL users: read comments above.
#ifndef GGHUI
GHUIContext*   GGHUI = NULL;
#endif
static bool BackgroundFocused = false;

// Memory Allocator functions. Use SetAllocatorFunctions() to change them.
// - You probably don't want to modify that mid-program, and if you use global/static e.g. GHVector<> instances you may need to keep them accessible during program destruction.
// - DLL users: read comments above.
#ifndef GHUI_DISABLE_DEFAULT_ALLOCATORS
static void*   MallocWrapper(size_t size, void* user_data)    { GH_UNUSED(user_data); return malloc(size); }
static void    FreeWrapper(void* ptr, void* user_data)        { GH_UNUSED(user_data); free(ptr); }
#else
static void*   MallocWrapper(size_t size, void* user_data)    { GH_UNUSED(user_data); GH_UNUSED(size); GH_ASSERT(0); return NULL; }
static void    FreeWrapper(void* ptr, void* user_data)        { GH_UNUSED(user_data); GH_UNUSED(ptr); GH_ASSERT(0); }
#endif
static GHUIMemAllocFunc    GGHAllocatorAllocFunc = MallocWrapper;
static GHUIMemFreeFunc     GGHAllocatorFreeFunc = FreeWrapper;
static void*                GGHAllocatorUserData = NULL;

//-----------------------------------------------------------------------------
// [SECTION] USER FACING STRUCTURES (GHUIStyle, GHUIIO)
//-----------------------------------------------------------------------------

GHUIStyle::GHUIStyle()
{
    Alpha                   = 1.0f;             // Global alpha applies to everything in GHUI.
    DisabledAlpha           = 0.60f;            // Additional alpha multiplier applied by BeginDisabled(). Multiply over current value of Alpha.
    FormPadding           = GHVec2(8,8);      // Padding within a form
    FormRounding          = 0.0f;             // Radius of form corners rounding. Set to 0.0f to have rectangular forms. Large values tend to lead to variety of artifacts and are not recommended.
    FormBorderSize        = 1.0f;             // Thickness of border around forms. Generally set to 0.0f or 1.0f. Other values not well tested.
    FormMinSize           = GHVec2(32,32);    // Minimum form size
    FormTitleAlign        = GHVec2(0.0f,0.5f);// Alignment for title bar text
    FormMenuButtonPosition= GHUIDir_Left;    // Position of the collapsing/docking button in the title bar (left/right). Defaults to GHUIDir_Left.
    ChildRounding           = 0.0f;             // Radius of child form corners rounding. Set to 0.0f to have rectangular child forms
    ChildBorderSize         = 1.0f;             // Thickness of border around child forms. Generally set to 0.0f or 1.0f. Other values not well tested.
    PopupRounding           = 0.0f;             // Radius of popup form corners rounding. Set to 0.0f to have rectangular child forms
    PopupBorderSize         = 1.0f;             // Thickness of border around popup or tooltip forms. Generally set to 0.0f or 1.0f. Other values not well tested.
    FramePadding            = GHVec2(4,3);      // Padding within a framed rectangle (used by most widgets)
    FrameRounding           = 0.0f;             // Radius of frame corners rounding. Set to 0.0f to have rectangular frames (used by most widgets).
    FrameBorderSize         = 0.0f;             // Thickness of border around frames. Generally set to 0.0f or 1.0f. Other values not well tested.
    ItemSpacing             = GHVec2(8,4);      // Horizontal and vertical spacing between widgets/lines
    ItemInnerSpacing        = GHVec2(4,4);      // Horizontal and vertical spacing between within elements of a composed widget (e.g. a slider and its label)
    CellPadding             = GHVec2(4,2);      // Padding within a table cell. CellPadding.y may be altered between different rows.
    TouchExtraPadding       = GHVec2(0,0);      // Expand reactive bounding box for touch-based system where touch position is not accurate enough. Unfortunately we don't sort widgets so priority on overlap will always be given to the first widget. So don't grow this too much!
    IndentSpacing           = 21.0f;            // Horizontal spacing when e.g. entering a tree node. Generally == (FontSize + FramePadding.x*2).
    ColumnsMinSpacing       = 6.0f;             // Minimum horizontal spacing between two columns. Preferably > (FramePadding.x + 1).
    ScrollbarSize           = 14.0f;            // Width of the vertical scrollbar, Height of the horizontal scrollbar
    ScrollbarRounding       = 9.0f;             // Radius of grab corners rounding for scrollbar
    GrabMinSize             = 12.0f;            // Minimum width/height of a grab box for slider/scrollbar
    GrabRounding            = 0.0f;             // Radius of grabs corners rounding. Set to 0.0f to have rectangular slider grabs.
    LogSliderDeadzone       = 4.0f;             // The size in pixels of the dead-zone around zero on logarithmic sliders that cross zero.
    TabRounding             = 4.0f;             // Radius of upper corners of a tab. Set to 0.0f to have rectangular tabs.
    TabBorderSize           = 0.0f;             // Thickness of border around tabs.
    TabMinWidthForCloseButton = 0.0f;           // Minimum width for close button to appear on an unselected tab when hovered. Set to 0.0f to always show when hovering, set to FLT_MAX to never show close button unless selected.
    TabBarBorderSize        = 1.0f;             // Thickness of tab-bar separator, which takes on the tab active color to denote focus.
    TableAngledHeadersAngle = 35.0f * (GH_PI / 180.0f); // Angle of angled headers (supported values range from -50 degrees to +50 degrees).
    ColorButtonPosition     = GHUIDir_Right;   // Side of the color button in the ColorEdit4 widget (left/right). Defaults to GHUIDir_Right.
    ButtonTextAlign         = GHVec2(0.5f,0.5f);// Alignment of button text when button is larger than text.
    SelectableTextAlign     = GHVec2(0.0f,0.0f);// Alignment of selectable text. Defaults to (0.0f, 0.0f) (top-left aligned). It's generally important to keep this left-aligned if you want to lay multiple items on a same line.
    SeparatorTextBorderSize = 1.0f;             // Thickkness of border in SeparatorText()
    SeparatorTextAlign      = GHVec2(0.0f,0.5f);// Alignment of text within the separator. Defaults to (0.0f, 0.5f) (left aligned, center).
    SeparatorTextPadding    = GHVec2(20.0f,3.f);// Horizontal offset of text from each edge of the separator + spacing on other axis. Generally small values. .y is recommended to be == FramePadding.y.
    DisplayFormPadding    = GHVec2(19,19);    // Form position are clamped to be visible within the display area or monitors by at least this amount. Only applies to regular forms.
    DisplaySafeAreaPadding  = GHVec2(3,3);      // If you cannot see the edge of your screen (e.g. on a TV) increase the safe area padding. Covers popups/tooltips as well regular forms.
    MouseCursorScale        = 1.0f;             // Scale software rendered mouse cursor (when io.MouseDrawCursor is enabled). May be removed later.
    AntiAliasedLines        = true;             // Enable anti-aliased lines/borders. Disable if you are really tight on CPU/GPU.
    AntiAliasedLinesUseTex  = true;             // Enable anti-aliased lines/borders using textures where possible. Require backend to render with bilinear filtering (NOT point/nearest filtering).
    AntiAliasedFill         = true;             // Enable anti-aliased filled shapes (rounded rectangles, circles, etc.).
    CurveTessellationTol    = 1.25f;            // Tessellation tolerance when using PathBezierCurveTo() without a specific number of segments. Decrease for highly tessellated curves (higher quality, more polygons), increase to reduce quality.
    CircleTessellationMaxError = 0.30f;         // Maximum error (in pixels) allowed when using AddCircle()/AddCircleFilled() or drawing rounded corner rectangles with no explicit segment count specified. Decrease for higher quality but more geometry.

    // Behaviors
    HoverStationaryDelay    = 0.15f;            // Delay for IsItemHovered(GHUIHoveredFlags_Stationary). Time required to consider mouse stationary.
    HoverDelayShort         = 0.15f;            // Delay for IsItemHovered(GHUIHoveredFlags_DelayShort). Usually used along with HoverStationaryDelay.
    HoverDelayNormal        = 0.40f;            // Delay for IsItemHovered(GHUIHoveredFlags_DelayNormal). "
    HoverFlagsForTooltipMouse = GHUIHoveredFlags_Stationary | GHUIHoveredFlags_DelayShort | GHUIHoveredFlags_AllowWhenDisabled;    // Default flags when using IsItemHovered(GHUIHoveredFlags_ForTooltip) or BeginItemTooltip()/SetItemTooltip() while using mouse.
    HoverFlagsForTooltipNav = GHUIHoveredFlags_NoSharedDelay | GHUIHoveredFlags_DelayNormal | GHUIHoveredFlags_AllowWhenDisabled;  // Default flags when using IsItemHovered(GHUIHoveredFlags_ForTooltip) or BeginItemTooltip()/SetItemTooltip() while using keyboard/gamepad.

    // Default theme
    GHUI::StyleColorsDark(this);
}

// To scale your entire UI (e.g. if you want your app to use High DPI or generally be DPI aware) you may use this helper function. Scaling the fonts is done separately and is up to you.
// Important: This operation is lossy because we round all sizes to integer. If you need to change your scale multiples, call this over a freshly initialized GHUIStyle structure rather than scaling multiple times.
void GHUIStyle::ScaleAllSizes(float scale_factor)
{
    FormPadding = GHTrunc(FormPadding * scale_factor);
    FormRounding = GHTrunc(FormRounding * scale_factor);
    FormMinSize = GHTrunc(FormMinSize * scale_factor);
    ChildRounding = GHTrunc(ChildRounding * scale_factor);
    PopupRounding = GHTrunc(PopupRounding * scale_factor);
    FramePadding = GHTrunc(FramePadding * scale_factor);
    FrameRounding = GHTrunc(FrameRounding * scale_factor);
    ItemSpacing = GHTrunc(ItemSpacing * scale_factor);
    ItemInnerSpacing = GHTrunc(ItemInnerSpacing * scale_factor);
    CellPadding = GHTrunc(CellPadding * scale_factor);
    TouchExtraPadding = GHTrunc(TouchExtraPadding * scale_factor);
    IndentSpacing = GHTrunc(IndentSpacing * scale_factor);
    ColumnsMinSpacing = GHTrunc(ColumnsMinSpacing * scale_factor);
    ScrollbarSize = GHTrunc(ScrollbarSize * scale_factor);
    ScrollbarRounding = GHTrunc(ScrollbarRounding * scale_factor);
    GrabMinSize = GHTrunc(GrabMinSize * scale_factor);
    GrabRounding = GHTrunc(GrabRounding * scale_factor);
    LogSliderDeadzone = GHTrunc(LogSliderDeadzone * scale_factor);
    TabRounding = GHTrunc(TabRounding * scale_factor);
    TabMinWidthForCloseButton = (TabMinWidthForCloseButton != FLT_MAX) ? GHTrunc(TabMinWidthForCloseButton * scale_factor) : FLT_MAX;
    SeparatorTextPadding = GHTrunc(SeparatorTextPadding * scale_factor);
    DisplayFormPadding = GHTrunc(DisplayFormPadding * scale_factor);
    DisplaySafeAreaPadding = GHTrunc(DisplaySafeAreaPadding * scale_factor);
    MouseCursorScale = GHTrunc(MouseCursorScale * scale_factor);
}

GHUIIO::GHUIIO()
{
    // Most fields are initialized with zero
    memset(this, 0, sizeof(*this));
    GH_STATIC_ASSERT(GH_ARRAYSIZE(GHUIIO::MouseDown) == GHUIMouseButton_COUNT && GH_ARRAYSIZE(GHUIIO::MouseClicked) == GHUIMouseButton_COUNT);

    // Settings
    ConfigFlags = GHUIConfigFlags_None;
    BackendFlags = GHUIBackendFlags_None;
    DisplaySize = GHVec2(-1.0f, -1.0f);
    DeltaTime = 1.0f / 60.0f;
    IniSavingRate = 5.0f;
    IniFilename = nullptr; // Important: "ghui.ini" is relative to current working dir, most apps will want to lock this to an absolute path (e.g. same path as executables).
    LogFilename = "ghui_log.txt";
#ifndef GHUI_DISABLE_OBSOLETE_KEYIO
    for (int i = 0; i < GHUIKey_COUNT; i++)
        KeyMap[i] = -1;
#endif
    UserData = NULL;

    Fonts = NULL;
    FontGlobalScale = 1.0f;
    FontDefault = NULL;
    FontAllowUserScaling = false;
    DisplayFramebufferScale = GHVec2(1.0f, 1.0f);

    MouseDoubleClickTime = 0.30f;
    MouseDoubleClickMaxDist = 6.0f;
    MouseDragThreshold = 6.0f;
    KeyRepeatDelay = 0.275f;
    KeyRepeatRate = 0.050f;

    // Miscellaneous options
    MouseDrawCursor = false;
#ifdef __APPLE__
    ConfigMacOSXBehaviors = true;  // Set Mac OS X style defaults based on __APPLE__ compile time flag
#else
    ConfigMacOSXBehaviors = false;
#endif
    ConfigInputTrickleEventQueue = true;
    ConfigInputTextCursorBlink = true;
    ConfigInputTextEnterKeepActive = false;
    ConfigDragClickToInputText = false;
    ConfigFormsResizeFromEdges = true;
    ConfigFormsMoveFromTitleBarOnly = false;
    ConfigMemoryCompactTimer = 60.0f;
    ConfigDebugBeginReturnValueOnce = false;
    ConfigDebugBeginReturnValueLoop = false;

    // Platform Functions
    // Note: Initialize() will setup default clipboard/ime handlers.
    BackendPlatformName = BackendRendererName = NULL;
    BackendPlatformUserData = BackendRendererUserData = BackendLanguageUserData = NULL;
    PlatformLocaleDecimalPoint = '.';

    // Input (NB: we already have memset zero the entire structure!)
    MousePos = GHVec2(-FLT_MAX, -FLT_MAX);
    MousePosPrev = GHVec2(-FLT_MAX, -FLT_MAX);
    MouseSource = GHUIMouseSource_Mouse;
    for (int i = 0; i < GH_ARRAYSIZE(MouseDownDuration); i++) MouseDownDuration[i] = MouseDownDurationPrev[i] = -1.0f;
    for (int i = 0; i < GH_ARRAYSIZE(KeysData); i++) { KeysData[i].DownDuration = KeysData[i].DownDurationPrev = -1.0f; }
    AppAcceptingEvents = true;
    BackendUsingLegacyKeyArrays = (GHS8)-1;
    BackendUsingLegacyNavInputArray = true; // assume using legacy array until proven wrong
}

// Pass in translated ASCII characters for text input.
// - with glfw you can get those from the callback set in glfwSetCharCallback()
// - on Forms you can get those using ToAscii+keyboard state, or via the WM_CHAR message
// FIXME: Should in theory be called "AddCharacterEvent()" to be consistent with new API
void GHUIIO::AddInputCharacter(unsigned int c)
{
    GH_ASSERT(Ctx != NULL);
    GHUIContext& g = *Ctx;
    if (c == 0 || !AppAcceptingEvents)
        return;

    GHUIInputEvent e;
    e.Type = GHUIInputEventType_Text;
    e.Source = GHUIInputSource_Keyboard;
    e.EventId = g.InputEventsNextEventId++;
    e.Text.Char = c;
    g.InputEventsQueue.push_back(e);
}

// UTF16 strings use surrogate pairs to encode codepoints >= 0x10000, so
// we should save the high surrogate.
void GHUIIO::AddInputCharacterUTF16(GHWchar16 c)
{
    if ((c == 0 && InputQueueSurrogate == 0) || !AppAcceptingEvents)
        return;

    if ((c & 0xFC00) == 0xD800) // High surrogate, must save
    {
        if (InputQueueSurrogate != 0)
            AddInputCharacter(GH_UNICODE_CODEPOINT_INVALID);
        InputQueueSurrogate = c;
        return;
    }

    GHWchar cp = c;
    if (InputQueueSurrogate != 0)
    {
        if ((c & 0xFC00) != 0xDC00) // Invalid low surrogate
        {
            AddInputCharacter(GH_UNICODE_CODEPOINT_INVALID);
        }
        else
        {
#if GH_UNICODE_CODEPOINT_MAX == 0xFFFF
            cp = GH_UNICODE_CODEPOINT_INVALID; // Codepoint will not fit in GHWchar
#else
            cp = (GHWchar)(((InputQueueSurrogate - 0xD800) << 10) + (c - 0xDC00) + 0x10000);
#endif
        }

        InputQueueSurrogate = 0;
    }
    AddInputCharacter((unsigned)cp);
}

void GHUIIO::AddInputCharactersUTF8(const char* utf8_chars)
{
    if (!AppAcceptingEvents)
        return;
    while (*utf8_chars != 0)
    {
        unsigned int c = 0;
        utf8_chars += GHTextCharFromUtf8(&c, utf8_chars, NULL);
        AddInputCharacter(c);
    }
}

// Clear all incoming events.
void GHUIIO::ClearEventsQueue()
{
    GH_ASSERT(Ctx != NULL);
    GHUIContext& g = *Ctx;
    g.InputEventsQueue.clear();
}

// Clear current keyboard/mouse/gamepad state + current frame text input buffer. Equivalent to releasing all keys/buttons.
void GHUIIO::ClearInputKeys()
{
#ifndef GHUI_DISABLE_OBSOLETE_KEYIO
    memset(KeysDown, 0, sizeof(KeysDown));
#endif
    for (int n = 0; n < GH_ARRAYSIZE(KeysData); n++)
    {
        KeysData[n].Down             = false;
        KeysData[n].DownDuration     = -1.0f;
        KeysData[n].DownDurationPrev = -1.0f;
    }
    KeyCtrl = KeyShift = KeyAlt = KeySuper = false;
    KeyMods = GHUIMod_None;
    MousePos = GHVec2(-FLT_MAX, -FLT_MAX);
    for (int n = 0; n < GH_ARRAYSIZE(MouseDown); n++)
    {
        MouseDown[n] = false;
        MouseDownDuration[n] = MouseDownDurationPrev[n] = -1.0f;
    }
    MouseWheel = MouseWheelH = 0.0f;
    InputQueueCharacters.resize(0); // Behavior of old ClearInputCharacters().
}

// Removed this as it is ambiguous/misleading and generally incorrect to use with the existence of a higher-level input queue.
// Current frame character buffer is now also cleared by ClearInputKeys().
#ifndef GHUI_DISABLE_OBSOLETE_FUNCTIONS
void GHUIIO::ClearInputCharacters()
{
    InputQueueCharacters.resize(0);
}
#endif

static GHUIInputEvent* FindLatestInputEvent(GHUIContext* ctx, GHUIInputEventType type, int arg = -1)
{
    GHUIContext& g = *ctx;
    for (int n = g.InputEventsQueue.Size - 1; n >= 0; n--)
    {
        GHUIInputEvent* e = &g.InputEventsQueue[n];
        if (e->Type != type)
            continue;
        if (type == GHUIInputEventType_Key && e->Key.Key != arg)
            continue;
        if (type == GHUIInputEventType_MouseButton && e->MouseButton.Button != arg)
            continue;
        return e;
    }
    return NULL;
}

// Queue a new key down/up event.
// - GHUIKey key:       Translated key (as in, generally GHUIKey_A matches the key end-user would use to emit an 'A' character)
// - bool down:          Is the key down? use false to signify a key release.
// - float analog_value: 0.0f..1.0f
// IMPORTANT: THIS FUNCTION AND OTHER "ADD" GRABS THE CONTEXT FROM OUR INSTANCE.
// WE NEED TO ENSURE THAT ALL FUNCTION CALLS ARE FULLFILLING THIS, WHICH IS WHY GetKeyData() HAS AN EXPLICIT CONTEXT.
void GHUIIO::AddKeyAnalogEvent(GHUIKey key, bool down, float analog_value)
{
    //if (e->Down) { GHUI_DEBUG_LOG_IO("AddKeyEvent() Key='%s' %d, NativeKeycode = %d, NativeScancode = %d\n", GHUI::GetKeyName(e->Key), e->Down, e->NativeKeycode, e->NativeScancode); }
    GH_ASSERT(Ctx != NULL);
    if (key == GHUIKey_None || !AppAcceptingEvents)
        return;
    GHUIContext& g = *Ctx;
    GH_ASSERT(GHUI::IsNamedKeyOrModKey(key)); // Backend needs to pass a valid GHUIKey_ constant. 0..511 values are legacy native key codes which are not accepted by this API.
    GH_ASSERT(GHUI::IsAliasKey(key) == false); // Backend cannot submit GHUIKey_MouseXXX values they are automatically inferred from AddMouseXXX() events.
    GH_ASSERT(key != GHUIMod_Shortcut); // We could easily support the translation here but it seems saner to not accept it (TestEngine perform a translation itself)

    // Verify that backend isn't mixing up using new io.AddKeyEvent() api and old io.KeysDown[] + io.KeyMap[] data.
#ifndef GHUI_DISABLE_OBSOLETE_KEYIO
    GH_ASSERT((BackendUsingLegacyKeyArrays == -1 || BackendUsingLegacyKeyArrays == 0) && "Backend needs to either only use io.AddKeyEvent(), either only fill legacy io.KeysDown[] + io.KeyMap[]. Not both!");
    if (BackendUsingLegacyKeyArrays == -1)
        for (int n = GHUIKey_NamedKey_BEGIN; n < GHUIKey_NamedKey_END; n++)
            GH_ASSERT(KeyMap[n] == -1 && "Backend needs to either only use io.AddKeyEvent(), either only fill legacy io.KeysDown[] + io.KeyMap[]. Not both!");
    BackendUsingLegacyKeyArrays = 0;
#endif
    if (GHUI::IsGamepadKey(key))
        BackendUsingLegacyNavInputArray = false;

    // Filter duplicate (in particular: key mods and gamepad analog values are commonly spammed)
    const GHUIInputEvent* latest_event = FindLatestInputEvent(&g, GHUIInputEventType_Key, (int)key);
    const GHUIKeyData* key_data = GHUI::GetKeyData(&g, key);
    const bool latest_key_down = latest_event ? latest_event->Key.Down : key_data->Down;
    const float latest_key_analog = latest_event ? latest_event->Key.AnalogValue : key_data->AnalogValue;
    if (latest_key_down == down && latest_key_analog == analog_value)
        return;

    // Add event
    GHUIInputEvent e;
    e.Type = GHUIInputEventType_Key;
    e.Source = GHUI::IsGamepadKey(key) ? GHUIInputSource_Gamepad : GHUIInputSource_Keyboard;
    e.EventId = g.InputEventsNextEventId++;
    e.Key.Key = key;
    e.Key.Down = down;
    e.Key.AnalogValue = analog_value;
    g.InputEventsQueue.push_back(e);
}

void GHUIIO::AddKeyEvent(GHUIKey key, bool down)
{
    if (!AppAcceptingEvents)
        return;
    AddKeyAnalogEvent(key, down, down ? 1.0f : 0.0f);
}

// [Optional] Call after AddKeyEvent().
// Specify native keycode, scancode + Specify index for legacy <1.87 IsKeyXXX() functions with native indices.
// If you are writing a backend in 2022 or don't use IsKeyXXX() with native values that are not GHUIKey values, you can avoid calling this.
void GHUIIO::SetKeyEventNativeData(GHUIKey key, int native_keycode, int native_scancode, int native_legacy_index)
{
    if (key == GHUIKey_None)
        return;
    GH_ASSERT(GHUI::IsNamedKey(key)); // >= 512
    GH_ASSERT(native_legacy_index == -1 || GHUI::IsLegacyKey((GHUIKey)native_legacy_index)); // >= 0 && <= 511
    GH_UNUSED(native_keycode);  // Yet unused
    GH_UNUSED(native_scancode); // Yet unused

    // Build native->ghui map so old user code can still call key functions with native 0..511 values.
#ifndef GHUI_DISABLE_OBSOLETE_KEYIO
    const int legacy_key = (native_legacy_index != -1) ? native_legacy_index : native_keycode;
    if (!GHUI::IsLegacyKey((GHUIKey)legacy_key))
        return;
    KeyMap[legacy_key] = key;
    KeyMap[key] = legacy_key;
#else
    GH_UNUSED(key);
    GH_UNUSED(native_legacy_index);
#endif
}

// Set master flag for accepting key/mouse/text events (default to true). Useful if you have native dialog boxes that are interrupting your application loop/refresh, and you want to disable events being queued while your app is frozen.
void GHUIIO::SetAppAcceptingEvents(bool accepting_events)
{
    AppAcceptingEvents = accepting_events;
}

// Queue a mouse move event
void GHUIIO::AddMousePosEvent(float x, float y)
{
    GH_ASSERT(Ctx != NULL);
    GHUIContext& g = *Ctx;
    if (!AppAcceptingEvents)
        return;

    // Apply same flooring as UpdateMouseInputs()
    GHVec2 pos((x > -FLT_MAX) ? GHFloor(x) : x, (y > -FLT_MAX) ? GHFloor(y) : y);

    // Filter duplicate
    const GHUIInputEvent* latest_event = FindLatestInputEvent(&g, GHUIInputEventType_MousePos);
    const GHVec2 latest_pos = latest_event ? GHVec2(latest_event->MousePos.PosX, latest_event->MousePos.PosY) : g.IO.MousePos;
    if (latest_pos.x == pos.x && latest_pos.y == pos.y)
        return;

    GHUIInputEvent e;
    e.Type = GHUIInputEventType_MousePos;
    e.Source = GHUIInputSource_Mouse;
    e.EventId = g.InputEventsNextEventId++;
    e.MousePos.PosX = pos.x;
    e.MousePos.PosY = pos.y;
    e.MousePos.MouseSource = g.InputEventsNextMouseSource;
    g.InputEventsQueue.push_back(e);
}

void GHUIIO::AddMouseButtonEvent(int mouse_button, bool down)
{
    GH_ASSERT(Ctx != NULL);
    GHUIContext& g = *Ctx;
    GH_ASSERT(mouse_button >= 0 && mouse_button < GHUIMouseButton_COUNT);

    if (mouse_button < 0 || mouse_button >= GHUIMouseButton_COUNT)
        return;

    if (!AppAcceptingEvents)
        return;

    // Filter duplicate
    const GHUIInputEvent* latest_event = FindLatestInputEvent(&g, GHUIInputEventType_MouseButton, (int)mouse_button);
    const bool latest_button_down = latest_event ? latest_event->MouseButton.Down : g.IO.MouseDown[mouse_button];
    if (latest_button_down == down)
        return;

    GHUIInputEvent e;
    e.Type = GHUIInputEventType_MouseButton;
    e.Source = GHUIInputSource_Mouse;
    e.EventId = g.InputEventsNextEventId++;
    e.MouseButton.Button = mouse_button;
    e.MouseButton.Down = down;
    e.MouseButton.MouseSource = g.InputEventsNextMouseSource;
    g.InputEventsQueue.push_back(e);
}

// Queue a mouse wheel event (some mouse/API may only have a Y component)
void GHUIIO::AddMouseWheelEvent(float wheel_x, float wheel_y)
{
    GH_ASSERT(Ctx != NULL);
    GHUIContext& g = *Ctx;

    // Filter duplicate (unlike most events, wheel values are relative and easy to filter)
    if (!AppAcceptingEvents || (wheel_x == 0.0f && wheel_y == 0.0f))
        return;

    GHUIInputEvent e;
    e.Type = GHUIInputEventType_MouseWheel;
    e.Source = GHUIInputSource_Mouse;
    e.EventId = g.InputEventsNextEventId++;
    e.MouseWheel.WheelX = wheel_x;
    e.MouseWheel.WheelY = wheel_y;
    e.MouseWheel.MouseSource = g.InputEventsNextMouseSource;
    g.InputEventsQueue.push_back(e);
}

// This is not a real event, the data is latched in order to be stored in actual Mouse events.
// This is so that duplicate events (e.g. Forms sending extraneous WM_MOUSEMOVE) gets filtered and are not leading to actual source changes.
void GHUIIO::AddMouseSourceEvent(GHUIMouseSource source)
{
    GH_ASSERT(Ctx != NULL);
    GHUIContext& g = *Ctx;
    g.InputEventsNextMouseSource = source;
}

void GHUIIO::AddFocusEvent(bool focused)
{
    GH_ASSERT(Ctx != NULL);
    GHUIContext& g = *Ctx;

    // Filter duplicate
    const GHUIInputEvent* latest_event = FindLatestInputEvent(&g, GHUIInputEventType_Focus);
    const bool latest_focused = latest_event ? latest_event->AppFocused.Focused : !g.IO.AppFocusLost;
    if (latest_focused == focused || (ConfigDebugIgnoreFocusLoss && !focused))
        return;

    GHUIInputEvent e;
    e.Type = GHUIInputEventType_Focus;
    e.EventId = g.InputEventsNextEventId++;
    e.AppFocused.Focused = focused;
    g.InputEventsQueue.push_back(e);
}

//-----------------------------------------------------------------------------
// [SECTION] MISC HELPERS/UTILITIES (Geometry functions)
//-----------------------------------------------------------------------------

GHVec2 GHBezierCubicClosestPoint(const GHVec2& p1, const GHVec2& p2, const GHVec2& p3, const GHVec2& p4, const GHVec2& p, int num_segments)
{
    GH_ASSERT(num_segments > 0); // Use GHBezierCubicClosestPointCasteljau()
    GHVec2 p_last = p1;
    GHVec2 p_closest;
    float p_closest_dist2 = FLT_MAX;
    float t_step = 1.0f / (float)num_segments;
    for (int i_step = 1; i_step <= num_segments; i_step++)
    {
        GHVec2 p_current = GHBezierCubicCalc(p1, p2, p3, p4, t_step * i_step);
        GHVec2 p_line = GHLineClosestPoint(p_last, p_current, p);
        float dist2 = GHLengthSqr(p - p_line);
        if (dist2 < p_closest_dist2)
        {
            p_closest = p_line;
            p_closest_dist2 = dist2;
        }
        p_last = p_current;
    }
    return p_closest;
}

// Closely mimics PathBezierToCasteljau() in ghui_draw.cpp
static void GHBezierCubicClosestPointCasteljauStep(const GHVec2& p, GHVec2& p_closest, GHVec2& p_last, float& p_closest_dist2, float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4, float tess_tol, int level)
{
    float dx = x4 - x1;
    float dy = y4 - y1;
    float d2 = ((x2 - x4) * dy - (y2 - y4) * dx);
    float d3 = ((x3 - x4) * dy - (y3 - y4) * dx);
    d2 = (d2 >= 0) ? d2 : -d2;
    d3 = (d3 >= 0) ? d3 : -d3;
    if ((d2 + d3) * (d2 + d3) < tess_tol * (dx * dx + dy * dy))
    {
        GHVec2 p_current(x4, y4);
        GHVec2 p_line = GHLineClosestPoint(p_last, p_current, p);
        float dist2 = GHLengthSqr(p - p_line);
        if (dist2 < p_closest_dist2)
        {
            p_closest = p_line;
            p_closest_dist2 = dist2;
        }
        p_last = p_current;
    }
    else if (level < 10)
    {
        float x12 = (x1 + x2)*0.5f,       y12 = (y1 + y2)*0.5f;
        float x23 = (x2 + x3)*0.5f,       y23 = (y2 + y3)*0.5f;
        float x34 = (x3 + x4)*0.5f,       y34 = (y3 + y4)*0.5f;
        float x123 = (x12 + x23)*0.5f,    y123 = (y12 + y23)*0.5f;
        float x234 = (x23 + x34)*0.5f,    y234 = (y23 + y34)*0.5f;
        float x1234 = (x123 + x234)*0.5f, y1234 = (y123 + y234)*0.5f;
        GHBezierCubicClosestPointCasteljauStep(p, p_closest, p_last, p_closest_dist2, x1, y1, x12, y12, x123, y123, x1234, y1234, tess_tol, level + 1);
        GHBezierCubicClosestPointCasteljauStep(p, p_closest, p_last, p_closest_dist2, x1234, y1234, x234, y234, x34, y34, x4, y4, tess_tol, level + 1);
    }
}

// tess_tol is generally the same value you would find in GHUI::GetStyle().CurveTessellationTol
// Because those GHXXX functions are lower-level than GHUI:: we cannot access this value automatically.
GHVec2 GHBezierCubicClosestPointCasteljau(const GHVec2& p1, const GHVec2& p2, const GHVec2& p3, const GHVec2& p4, const GHVec2& p, float tess_tol)
{
    GH_ASSERT(tess_tol > 0.0f);
    GHVec2 p_last = p1;
    GHVec2 p_closest;
    float p_closest_dist2 = FLT_MAX;
    GHBezierCubicClosestPointCasteljauStep(p, p_closest, p_last, p_closest_dist2, p1.x, p1.y, p2.x, p2.y, p3.x, p3.y, p4.x, p4.y, tess_tol, 0);
    return p_closest;
}

GHVec2 GHLineClosestPoint(const GHVec2& a, const GHVec2& b, const GHVec2& p)
{
    GHVec2 ap = p - a;
    GHVec2 ab_dir = b - a;
    float dot = ap.x * ab_dir.x + ap.y * ab_dir.y;
    if (dot < 0.0f)
        return a;
    float ab_len_sqr = ab_dir.x * ab_dir.x + ab_dir.y * ab_dir.y;
    if (dot > ab_len_sqr)
        return b;
    return a + ab_dir * dot / ab_len_sqr;
}

bool GHTriangleContainsPoint(const GHVec2& a, const GHVec2& b, const GHVec2& c, const GHVec2& p)
{
    bool b1 = ((p.x - b.x) * (a.y - b.y) - (p.y - b.y) * (a.x - b.x)) < 0.0f;
    bool b2 = ((p.x - c.x) * (b.y - c.y) - (p.y - c.y) * (b.x - c.x)) < 0.0f;
    bool b3 = ((p.x - a.x) * (c.y - a.y) - (p.y - a.y) * (c.x - a.x)) < 0.0f;
    return ((b1 == b2) && (b2 == b3));
}

void GHTriangleBarycentricCoords(const GHVec2& a, const GHVec2& b, const GHVec2& c, const GHVec2& p, float& out_u, float& out_v, float& out_w)
{
    GHVec2 v0 = b - a;
    GHVec2 v1 = c - a;
    GHVec2 v2 = p - a;
    const float denom = v0.x * v1.y - v1.x * v0.y;
    out_v = (v2.x * v1.y - v1.x * v2.y) / denom;
    out_w = (v0.x * v2.y - v2.x * v0.y) / denom;
    out_u = 1.0f - out_v - out_w;
}

GHVec2 GHTriangleClosestPoint(const GHVec2& a, const GHVec2& b, const GHVec2& c, const GHVec2& p)
{
    GHVec2 proj_ab = GHLineClosestPoint(a, b, p);
    GHVec2 proj_bc = GHLineClosestPoint(b, c, p);
    GHVec2 proj_ca = GHLineClosestPoint(c, a, p);
    float dist2_ab = GHLengthSqr(p - proj_ab);
    float dist2_bc = GHLengthSqr(p - proj_bc);
    float dist2_ca = GHLengthSqr(p - proj_ca);
    float m = GHMin(dist2_ab, GHMin(dist2_bc, dist2_ca));
    if (m == dist2_ab)
        return proj_ab;
    if (m == dist2_bc)
        return proj_bc;
    return proj_ca;
}

//-----------------------------------------------------------------------------
// [SECTION] MISC HELPERS/UTILITIES (String, Format, Hash functions)
//-----------------------------------------------------------------------------

// Consider using _stricmp/_strnicmp under Forms or strcasecmp/strncasecmp. We don't actually use either GHStricmp/GHStrnicmp in the codebase any more.
int GHStricmp(const char* str1, const char* str2)
{
    int d;
    while ((d = GHToUpper(*str2) - GHToUpper(*str1)) == 0 && *str1) { str1++; str2++; }
    return d;
}

int GHStrnicmp(const char* str1, const char* str2, size_t count)
{
    int d = 0;
    while (count > 0 && (d = GHToUpper(*str2) - GHToUpper(*str1)) == 0 && *str1) { str1++; str2++; count--; }
    return d;
}

void GHStrncpy(char* dst, const char* src, size_t count)
{
    if (count < 1)
        return;
    if (count > 1)
        strncpy(dst, src, count - 1);
    dst[count - 1] = 0;
}

char* GHStrdup(const char* str)
{
    size_t len = strlen(str);
    void* buf = GH_ALLOC(len + 1);
    return (char*)memcpy(buf, (const void*)str, len + 1);
}

char* GHStrdupcpy(char* dst, size_t* p_dst_size, const char* src)
{
    size_t dst_buf_size = p_dst_size ? *p_dst_size : strlen(dst) + 1;
    size_t src_size = strlen(src) + 1;
    if (dst_buf_size < src_size)
    {
        GH_FREE(dst);
        dst = (char*)GH_ALLOC(src_size);
        if (p_dst_size)
            *p_dst_size = src_size;
    }
    return (char*)memcpy(dst, (const void*)src, src_size);
}

const char* GHStrchrRange(const char* str, const char* str_end, char c)
{
    const char* p = (const char*)memchr(str, (int)c, str_end - str);
    return p;
}

int GHStrlenW(const GHWchar* str)
{
    //return (int)wcslen((const wchar_t*)str);  // FIXME-OPT: Could use this when wchar_t are 16-bit
    int n = 0;
    while (*str++) n++;
    return n;
}

// Find end-of-line. Return pointer will point to either first \n, either str_end.
const char* GHStreolRange(const char* str, const char* str_end)
{
    const char* p = (const char*)memchr(str, '\n', str_end - str);
    return p ? p : str_end;
}

const GHWchar* GHStrbolW(const GHWchar* buf_mid_line, const GHWchar* buf_begin) // find beginning-of-line
{
    while (buf_mid_line > buf_begin && buf_mid_line[-1] != '\n')
        buf_mid_line--;
    return buf_mid_line;
}

const char* GHStristr(const char* haystack, const char* haystack_end, const char* needle, const char* needle_end)
{
    if (!needle_end)
        needle_end = needle + strlen(needle);

    const char un0 = (char)GHToUpper(*needle);
    while ((!haystack_end && *haystack) || (haystack_end && haystack < haystack_end))
    {
        if (GHToUpper(*haystack) == un0)
        {
            const char* b = needle + 1;
            for (const char* a = haystack + 1; b < needle_end; a++, b++)
                if (GHToUpper(*a) != GHToUpper(*b))
                    break;
            if (b == needle_end)
                return haystack;
        }
        haystack++;
    }
    return NULL;
}

// Trim str by offsetting contents when there's leading data + writing a \0 at the trailing position. We use this in situation where the cost is negligible.
void GHStrTrimBlanks(char* buf)
{
    char* p = buf;
    while (p[0] == ' ' || p[0] == '\t')     // Leading blanks
        p++;
    char* p_start = p;
    while (*p != 0)                         // Find end of string
        p++;
    while (p > p_start && (p[-1] == ' ' || p[-1] == '\t'))  // Trailing blanks
        p--;
    if (p_start != buf)                     // Copy memory if we had leading blanks
        memmove(buf, p_start, p - p_start);
    buf[p - p_start] = 0;                   // Zero terminate
}

const char* GHStrSkipBlank(const char* str)
{
    while (str[0] == ' ' || str[0] == '\t')
        str++;
    return str;
}

// A) MSVC version appears to return -1 on overflow, whereas glibc appears to return total count (which may be >= buf_size).
// Ideally we would test for only one of those limits at runtime depending on the behavior the vsnprintf(), but trying to deduct it at compile time sounds like a pandora can of worm.
// B) When buf==NULL vsnprintf() will return the output size.
#ifndef GHUI_DISABLE_DEFAULT_FORMAT_FUNCTIONS

// We support stb_sprintf which is much faster (see: https://github.com/nothings/stb/blob/master/stb_sprintf.h)
// You may set GHUI_USE_STB_SPRINTF to use our default wrapper, or set GHUI_DISABLE_DEFAULT_FORMAT_FUNCTIONS
// and setup the wrapper yourself. (FIXME-OPT: Some of our high-level operations such as GHUITextBuffer::appendfv() are
// designed using two-passes worst case, which probably could be improved using the stbsp_vsprintfcb() function.)
#ifdef GHUI_USE_STB_SPRINTF
#ifndef GHUI_DISABLE_STB_SPRINTF_IMPLEMENTATION
#define STB_SPRINTF_IMPLEMENTATION
#endif
#ifdef GHUI_STB_SPRINTF_FILENAME
#include GHUI_STB_SPRINTF_FILENAME
#else
#include "stb_sprintf.h"
#endif
#endif // #ifdef GHUI_USE_STB_SPRINTF

#if defined(_MSC_VER) && !defined(vsnprintf)
#define vsnprintf _vsnprintf
#endif

int GHFormatString(char* buf, size_t buf_size, const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
#ifdef GHUI_USE_STB_SPRINTF
    int w = stbsp_vsnprintf(buf, (int)buf_size, fmt, args);
#else
    int w = vsnprintf(buf, buf_size, fmt, args);
#endif
    va_end(args);
    if (buf == NULL)
        return w;
    if (w == -1 || w >= (int)buf_size)
        w = (int)buf_size - 1;
    buf[w] = 0;
    return w;
}

int GHFormatStringV(char* buf, size_t buf_size, const char* fmt, va_list args)
{
#ifdef GHUI_USE_STB_SPRINTF
    int w = stbsp_vsnprintf(buf, (int)buf_size, fmt, args);
#else
    int w = vsnprintf(buf, buf_size, fmt, args);
#endif
    if (buf == NULL)
        return w;
    if (w == -1 || w >= (int)buf_size)
        w = (int)buf_size - 1;
    buf[w] = 0;
    return w;
}
#endif // #ifdef GHUI_DISABLE_DEFAULT_FORMAT_FUNCTIONS

void GHFormatStringToTempBuffer(const char** out_buf, const char** out_buf_end, const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    GHFormatStringToTempBufferV(out_buf, out_buf_end, fmt, args);
    va_end(args);
}

void GHFormatStringToTempBufferV(const char** out_buf, const char** out_buf_end, const char* fmt, va_list args)
{
    GHUIContext& g = *GGHUI;
    if (fmt[0] == '%' && fmt[1] == 's' && fmt[2] == 0)
    {
        const char* buf = va_arg(args, const char*); // Skip formatting when using "%s"
        if (buf == NULL)
            buf = "(null)";
        *out_buf = buf;
        if (out_buf_end) { *out_buf_end = buf + strlen(buf); }
    }
    else if (fmt[0] == '%' && fmt[1] == '.' && fmt[2] == '*' && fmt[3] == 's' && fmt[4] == 0)
    {
        int buf_len = va_arg(args, int); // Skip formatting when using "%.*s"
        const char* buf = va_arg(args, const char*);
        if (buf == NULL)
        {
            buf = "(null)";
            buf_len = GHMin(buf_len, 6);
        }
        *out_buf = buf;
        *out_buf_end = buf + buf_len; // Disallow not passing 'out_buf_end' here. User is expected to use it.
    }
    else
    {
        int buf_len = GHFormatStringV(g.TempBuffer.Data, g.TempBuffer.Size, fmt, args);
        *out_buf = g.TempBuffer.Data;
        if (out_buf_end) { *out_buf_end = g.TempBuffer.Data + buf_len; }
    }
}

// CRC32 needs a 1KB lookup table (not cache friendly)
// Although the code to generate the table is simple and shorter than the table itself, using a const table allows us to easily:
// - avoid an unnecessary branch/memory tap, - keep the GHHashXXX functions usable by static constructors, - make it thread-safe.
static const GHU32 GCrc32LookupTable[256] =
{
    0x00000000,0x77073096,0xEE0E612C,0x990951BA,0x076DC419,0x706AF48F,0xE963A535,0x9E6495A3,0x0EDB8832,0x79DCB8A4,0xE0D5E91E,0x97D2D988,0x09B64C2B,0x7EB17CBD,0xE7B82D07,0x90BF1D91,
    0x1DB71064,0x6AB020F2,0xF3B97148,0x84BE41DE,0x1ADAD47D,0x6DDDE4EB,0xF4D4B551,0x83D385C7,0x136C9856,0x646BA8C0,0xFD62F97A,0x8A65C9EC,0x14015C4F,0x63066CD9,0xFA0F3D63,0x8D080DF5,
    0x3B6E20C8,0x4C69105E,0xD56041E4,0xA2677172,0x3C03E4D1,0x4B04D447,0xD20D85FD,0xA50AB56B,0x35B5A8FA,0x42B2986C,0xDBBBC9D6,0xACBCF940,0x32D86CE3,0x45DF5C75,0xDCD60DCF,0xABD13D59,
    0x26D930AC,0x51DE003A,0xC8D75180,0xBFD06116,0x21B4F4B5,0x56B3C423,0xCFBA9599,0xB8BDA50F,0x2802B89E,0x5F058808,0xC60CD9B2,0xB10BE924,0x2F6F7C87,0x58684C11,0xC1611DAB,0xB6662D3D,
    0x76DC4190,0x01DB7106,0x98D220BC,0xEFD5102A,0x71B18589,0x06B6B51F,0x9FBFE4A5,0xE8B8D433,0x7807C9A2,0x0F00F934,0x9609A88E,0xE10E9818,0x7F6A0DBB,0x086D3D2D,0x91646C97,0xE6635C01,
    0x6B6B51F4,0x1C6C6162,0x856530D8,0xF262004E,0x6C0695ED,0x1B01A57B,0x8208F4C1,0xF50FC457,0x65B0D9C6,0x12B7E950,0x8BBEB8EA,0xFCB9887C,0x62DD1DDF,0x15DA2D49,0x8CD37CF3,0xFBD44C65,
    0x4DB26158,0x3AB551CE,0xA3BC0074,0xD4BB30E2,0x4ADFA541,0x3DD895D7,0xA4D1C46D,0xD3D6F4FB,0x4369E96A,0x346ED9FC,0xAD678846,0xDA60B8D0,0x44042D73,0x33031DE5,0xAA0A4C5F,0xDD0D7CC9,
    0x5005713C,0x270241AA,0xBE0B1010,0xC90C2086,0x5768B525,0x206F85B3,0xB966D409,0xCE61E49F,0x5EDEF90E,0x29D9C998,0xB0D09822,0xC7D7A8B4,0x59B33D17,0x2EB40D81,0xB7BD5C3B,0xC0BA6CAD,
    0xEDB88320,0x9ABFB3B6,0x03B6E20C,0x74B1D29A,0xEAD54739,0x9DD277AF,0x04DB2615,0x73DC1683,0xE3630B12,0x94643B84,0x0D6D6A3E,0x7A6A5AA8,0xE40ECF0B,0x9309FF9D,0x0A00AE27,0x7D079EB1,
    0xF00F9344,0x8708A3D2,0x1E01F268,0x6906C2FE,0xF762575D,0x806567CB,0x196C3671,0x6E6B06E7,0xFED41B76,0x89D32BE0,0x10DA7A5A,0x67DD4ACC,0xF9B9DF6F,0x8EBEEFF9,0x17B7BE43,0x60B08ED5,
    0xD6D6A3E8,0xA1D1937E,0x38D8C2C4,0x4FDFF252,0xD1BB67F1,0xA6BC5767,0x3FB506DD,0x48B2364B,0xD80D2BDA,0xAF0A1B4C,0x36034AF6,0x41047A60,0xDF60EFC3,0xA867DF55,0x316E8EEF,0x4669BE79,
    0xCB61B38C,0xBC66831A,0x256FD2A0,0x5268E236,0xCC0C7795,0xBB0B4703,0x220216B9,0x5505262F,0xC5BA3BBE,0xB2BD0B28,0x2BB45A92,0x5CB36A04,0xC2D7FFA7,0xB5D0CF31,0x2CD99E8B,0x5BDEAE1D,
    0x9B64C2B0,0xEC63F226,0x756AA39C,0x026D930A,0x9C0906A9,0xEB0E363F,0x72076785,0x05005713,0x95BF4A82,0xE2B87A14,0x7BB12BAE,0x0CB61B38,0x92D28E9B,0xE5D5BE0D,0x7CDCEFB7,0x0BDBDF21,
    0x86D3D2D4,0xF1D4E242,0x68DDB3F8,0x1FDA836E,0x81BE16CD,0xF6B9265B,0x6FB077E1,0x18B74777,0x88085AE6,0xFF0F6A70,0x66063BCA,0x11010B5C,0x8F659EFF,0xF862AE69,0x616BFFD3,0x166CCF45,
    0xA00AE278,0xD70DD2EE,0x4E048354,0x3903B3C2,0xA7672661,0xD06016F7,0x4969474D,0x3E6E77DB,0xAED16A4A,0xD9D65ADC,0x40DF0B66,0x37D83BF0,0xA9BCAE53,0xDEBB9EC5,0x47B2CF7F,0x30B5FFE9,
    0xBDBDF21C,0xCABAC28A,0x53B39330,0x24B4A3A6,0xBAD03605,0xCDD70693,0x54DE5729,0x23D967BF,0xB3667A2E,0xC4614AB8,0x5D681B02,0x2A6F2B94,0xB40BBE37,0xC30C8EA1,0x5A05DF1B,0x2D02EF8D,
};

// Known size hash
// It is ok to call GHHashData on a string with known length but the ### operator won't be supported.
// FIXME-OPT: Replace with e.g. FNV1a hash? CRC32 pretty much randomly access 1KB. Need to do proper measurements.
GHUIID GHHashData(const void* data_p, size_t data_size, GHUIID seed)
{
    GHU32 crc = ~seed;
    const unsigned char* data = (const unsigned char*)data_p;
    const GHU32* crc32_lut = GCrc32LookupTable;
    while (data_size-- != 0)
        crc = (crc >> 8) ^ crc32_lut[(crc & 0xFF) ^ *data++];
    return ~crc;
}

// Zero-terminated string hash, with support for ### to reset back to seed value
// We support a syntax of "label###id" where only "###id" is included in the hash, and only "label" gets displayed.
// Because this syntax is rarely used we are optimizing for the common case.
// - If we reach ### in the string we discard the hash so far and reset to the seed.
// - We don't do 'current += 2; continue;' after handling ### to keep the code smaller/faster (measured ~10% diff in Debug build)
// FIXME-OPT: Replace with e.g. FNV1a hash? CRC32 pretty much randomly access 1KB. Need to do proper measurements.
GHUIID GHHashStr(const char* data_p, size_t data_size, GHUIID seed)
{
    seed = ~seed;
    GHU32 crc = seed;
    const unsigned char* data = (const unsigned char*)data_p;
    const GHU32* crc32_lut = GCrc32LookupTable;
    if (data_size != 0)
    {
        while (data_size-- != 0)
        {
            unsigned char c = *data++;
            if (c == '#' && data_size >= 2 && data[0] == '#' && data[1] == '#')
                crc = seed;
            crc = (crc >> 8) ^ crc32_lut[(crc & 0xFF) ^ c];
        }
    }
    else
    {
        while (unsigned char c = *data++)
        {
            if (c == '#' && data[0] == '#' && data[1] == '#')
                crc = seed;
            crc = (crc >> 8) ^ crc32_lut[(crc & 0xFF) ^ c];
        }
    }
    return ~crc;
}

//-----------------------------------------------------------------------------
// [SECTION] MISC HELPERS/UTILITIES (File functions)
//-----------------------------------------------------------------------------

// Default file functions
#ifndef GHUI_DISABLE_DEFAULT_FILE_FUNCTIONS

GHFileHandle GHFileOpen(const char* filename, const char* mode)
{
#if defined(_WIN32) && !defined(GHUI_DISABLE_WIN32_FUNCTIONS) && !defined(__CYGWIN__) && !defined(__GNUC__)
    // We need a fopen() wrapper because MSVC/Forms fopen doesn't handle UTF-8 filenames.
    // Previously we used GHTextCountCharsFromUtf8/GHTextStrFromUtf8 here but we now need to support GHWchar16 and GHWchar32!
    const int filename_wsize = ::MultiByteToWideChar(CP_UTF8, 0, filename, -1, NULL, 0);
    const int mode_wsize = ::MultiByteToWideChar(CP_UTF8, 0, mode, -1, NULL, 0);
    GHUIContext& g = *GGHUI;
    g.TempBuffer.reserve((filename_wsize + mode_wsize) * sizeof(wchar_t));
    wchar_t* buf = (wchar_t*)(void*)g.TempBuffer.Data;
    ::MultiByteToWideChar(CP_UTF8, 0, filename, -1, (wchar_t*)&buf[0], filename_wsize);
    ::MultiByteToWideChar(CP_UTF8, 0, mode, -1, (wchar_t*)&buf[filename_wsize], mode_wsize);
    return ::_wfopen((const wchar_t*)&buf[0], (const wchar_t*)&buf[filename_wsize]);
#else
    return fopen(filename, mode);
#endif
}

// We should in theory be using fseeko()/ftello() with off_t and _fseeki64()/_ftelli64() with __int64, waiting for the PR that does that in a very portable pre-C++11 zero-warnings way.
bool    GHFileClose(GHFileHandle f)     { return fclose(f) == 0; }
GHU64   GHFileGetSize(GHFileHandle f)   { long off = 0, sz = 0; return ((off = ftell(f)) != -1 && !fseek(f, 0, SEEK_END) && (sz = ftell(f)) != -1 && !fseek(f, off, SEEK_SET)) ? (GHU64)sz : (GHU64)-1; }
GHU64   GHFileRead(void* data, GHU64 sz, GHU64 count, GHFileHandle f)           { return fread(data, (size_t)sz, (size_t)count, f); }
GHU64   GHFileWrite(const void* data, GHU64 sz, GHU64 count, GHFileHandle f)    { return fwrite(data, (size_t)sz, (size_t)count, f); }
#endif // #ifndef GHUI_DISABLE_DEFAULT_FILE_FUNCTIONS

// Helper: Load file content into memory
// Memory allocated with GH_ALLOC(), must be freed by user using GH_FREE() == GHUI::MemFree()
// This can't really be used with "rt" because fseek size won't match read size.
void*   GHFileLoadToMemory(const char* filename, const char* mode, size_t* out_file_size, int padding_bytes)
{
    GH_ASSERT(filename && mode);
    if (out_file_size)
        *out_file_size = 0;

    GHFileHandle f;
    if ((f = GHFileOpen(filename, mode)) == NULL)
        return NULL;

    size_t file_size = (size_t)GHFileGetSize(f);
    if (file_size == (size_t)-1)
    {
        GHFileClose(f);
        return NULL;
    }

    void* file_data = GH_ALLOC(file_size + padding_bytes);
    if (file_data == NULL)
    {
        GHFileClose(f);
        return NULL;
    }
    if (GHFileRead(file_data, 1, file_size, f) != file_size)
    {
        GHFileClose(f);
        GH_FREE(file_data);
        return NULL;
    }
    if (padding_bytes > 0)
        memset((void*)(((char*)file_data) + file_size), 0, (size_t)padding_bytes);

    GHFileClose(f);
    if (out_file_size)
        *out_file_size = file_size;

    return file_data;
}

//-----------------------------------------------------------------------------
// [SECTION] MISC HELPERS/UTILITIES (GHText* functions)
//-----------------------------------------------------------------------------

GH_MSVC_RUNTIME_CHECKS_OFF

// Convert UTF-8 to 32-bit character, process single character input.
// A nearly-branchless UTF-8 decoder, based on work of Christopher Wellons (https://github.com/skeeto/branchless-utf8).
// We handle UTF-8 decoding error by skipping forward.
int GHTextCharFromUtf8(unsigned int* out_char, const char* in_text, const char* in_text_end)
{
    static const char lengths[32] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 2, 3, 3, 4, 0 };
    static const int masks[]  = { 0x00, 0x7f, 0x1f, 0x0f, 0x07 };
    static const uint32_t mins[] = { 0x400000, 0, 0x80, 0x800, 0x10000 };
    static const int shiftc[] = { 0, 18, 12, 6, 0 };
    static const int shifte[] = { 0, 6, 4, 2, 0 };
    int len = lengths[*(const unsigned char*)in_text >> 3];
    int wanted = len + (len ? 0 : 1);

    if (in_text_end == NULL)
        in_text_end = in_text + wanted; // Max length, nulls will be taken into account.

    // Copy at most 'len' bytes, stop copying at 0 or past in_text_end. Branch predictor does a good job here,
    // so it is fast even with excessive branching.
    unsigned char s[4];
    s[0] = in_text + 0 < in_text_end ? in_text[0] : 0;
    s[1] = in_text + 1 < in_text_end ? in_text[1] : 0;
    s[2] = in_text + 2 < in_text_end ? in_text[2] : 0;
    s[3] = in_text + 3 < in_text_end ? in_text[3] : 0;

    // Assume a four-byte character and load four bytes. Unused bits are shifted out.
    *out_char  = (uint32_t)(s[0] & masks[len]) << 18;
    *out_char |= (uint32_t)(s[1] & 0x3f) << 12;
    *out_char |= (uint32_t)(s[2] & 0x3f) <<  6;
    *out_char |= (uint32_t)(s[3] & 0x3f) <<  0;
    *out_char >>= shiftc[len];

    // Accumulate the various error conditions.
    int e = 0;
    e  = (*out_char < mins[len]) << 6; // non-canonical encoding
    e |= ((*out_char >> 11) == 0x1b) << 7;  // surrogate half?
    e |= (*out_char > GH_UNICODE_CODEPOINT_MAX) << 8;  // out of range?
    e |= (s[1] & 0xc0) >> 2;
    e |= (s[2] & 0xc0) >> 4;
    e |= (s[3]       ) >> 6;
    e ^= 0x2a; // top two bits of each tail byte correct?
    e >>= shifte[len];

    if (e)
    {
        // No bytes are consumed when *in_text == 0 || in_text == in_text_end.
        // One byte is consumed in case of invalid first byte of in_text.
        // All available bytes (at most `len` bytes) are consumed on incomplete/invalid second to last bytes.
        // Invalid or incomplete input may consume less bytes than wanted, therefore every byte has to be inspected in s.
        wanted = GHMin(wanted, !!s[0] + !!s[1] + !!s[2] + !!s[3]);
        *out_char = GH_UNICODE_CODEPOINT_INVALID;
    }

    return wanted;
}

int GHTextStrFromUtf8(GHWchar* buf, int buf_size, const char* in_text, const char* in_text_end, const char** in_text_remaining)
{
    GHWchar* buf_out = buf;
    GHWchar* buf_end = buf + buf_size;
    while (buf_out < buf_end - 1 && (!in_text_end || in_text < in_text_end) && *in_text)
    {
        unsigned int c;
        in_text += GHTextCharFromUtf8(&c, in_text, in_text_end);
        *buf_out++ = (GHWchar)c;
    }
    *buf_out = 0;
    if (in_text_remaining)
        *in_text_remaining = in_text;
    return (int)(buf_out - buf);
}

int GHTextCountCharsFromUtf8(const char* in_text, const char* in_text_end)
{
    int char_count = 0;
    while ((!in_text_end || in_text < in_text_end) && *in_text)
    {
        unsigned int c;
        in_text += GHTextCharFromUtf8(&c, in_text, in_text_end);
        char_count++;
    }
    return char_count;
}

// Based on stb_to_utf8() from github.com/nothings/stb/
static inline int GHTextCharToUtf8_inline(char* buf, int buf_size, unsigned int c)
{
    if (c < 0x80)
    {
        buf[0] = (char)c;
        return 1;
    }
    if (c < 0x800)
    {
        if (buf_size < 2) return 0;
        buf[0] = (char)(0xc0 + (c >> 6));
        buf[1] = (char)(0x80 + (c & 0x3f));
        return 2;
    }
    if (c < 0x10000)
    {
        if (buf_size < 3) return 0;
        buf[0] = (char)(0xe0 + (c >> 12));
        buf[1] = (char)(0x80 + ((c >> 6) & 0x3f));
        buf[2] = (char)(0x80 + ((c ) & 0x3f));
        return 3;
    }
    if (c <= 0x10FFFF)
    {
        if (buf_size < 4) return 0;
        buf[0] = (char)(0xf0 + (c >> 18));
        buf[1] = (char)(0x80 + ((c >> 12) & 0x3f));
        buf[2] = (char)(0x80 + ((c >> 6) & 0x3f));
        buf[3] = (char)(0x80 + ((c ) & 0x3f));
        return 4;
    }
    // Invalid code point, the max unicode is 0x10FFFF
    return 0;
}

const char* GHTextCharToUtf8(char out_buf[5], unsigned int c)
{
    int count = GHTextCharToUtf8_inline(out_buf, 5, c);
    out_buf[count] = 0;
    return out_buf;
}

// Not optimal but we very rarely use this function.
int GHTextCountUtf8BytesFromChar(const char* in_text, const char* in_text_end)
{
    unsigned int unused = 0;
    return GHTextCharFromUtf8(&unused, in_text, in_text_end);
}

static inline int GHTextCountUtf8BytesFromChar(unsigned int c)
{
    if (c < 0x80) return 1;
    if (c < 0x800) return 2;
    if (c < 0x10000) return 3;
    if (c <= 0x10FFFF) return 4;
    return 3;
}

int GHTextStrToUtf8(char* out_buf, int out_buf_size, const GHWchar* in_text, const GHWchar* in_text_end)
{
    char* buf_p = out_buf;
    const char* buf_end = out_buf + out_buf_size;
    while (buf_p < buf_end - 1 && (!in_text_end || in_text < in_text_end) && *in_text)
    {
        unsigned int c = (unsigned int)(*in_text++);
        if (c < 0x80)
            *buf_p++ = (char)c;
        else
            buf_p += GHTextCharToUtf8_inline(buf_p, (int)(buf_end - buf_p - 1), c);
    }
    *buf_p = 0;
    return (int)(buf_p - out_buf);
}

int GHTextCountUtf8BytesFromStr(const GHWchar* in_text, const GHWchar* in_text_end)
{
    int bytes_count = 0;
    while ((!in_text_end || in_text < in_text_end) && *in_text)
    {
        unsigned int c = (unsigned int)(*in_text++);
        if (c < 0x80)
            bytes_count++;
        else
            bytes_count += GHTextCountUtf8BytesFromChar(c);
    }
    return bytes_count;
}

const char* GHTextFindPreviousUtf8Codepoint(const char* in_text_start, const char* in_text_curr)
{
    while (in_text_curr > in_text_start)
    {
        in_text_curr--;
        if ((*in_text_curr & 0xC0) != 0x80)
            return in_text_curr;
    }
    return in_text_start;
}

GH_MSVC_RUNTIME_CHECKS_RESTORE

//-----------------------------------------------------------------------------
// [SECTION] MISC HELPERS/UTILITIES (Color functions)
// Note: The Convert functions are early design which are not consistent with other API.
//-----------------------------------------------------------------------------

GHUI_API GHU32 GHAlphaBlendColors(GHU32 col_a, GHU32 col_b)
{
    float t = ((col_b >> GH_COL32_A_SHIFT) & 0xFF) / 255.f;
    int r = GHLerp((int)(col_a >> GH_COL32_R_SHIFT) & 0xFF, (int)(col_b >> GH_COL32_R_SHIFT) & 0xFF, t);
    int g = GHLerp((int)(col_a >> GH_COL32_G_SHIFT) & 0xFF, (int)(col_b >> GH_COL32_G_SHIFT) & 0xFF, t);
    int b = GHLerp((int)(col_a >> GH_COL32_B_SHIFT) & 0xFF, (int)(col_b >> GH_COL32_B_SHIFT) & 0xFF, t);
    return GH_COL32(r, g, b, 0xFF);
}

GHVec4 GHUI::ColorConvertU32ToFloat4(GHU32 in)
{
    float s = 1.0f / 255.0f;
    return GHVec4(
        ((in >> GH_COL32_R_SHIFT) & 0xFF) * s,
        ((in >> GH_COL32_G_SHIFT) & 0xFF) * s,
        ((in >> GH_COL32_B_SHIFT) & 0xFF) * s,
        ((in >> GH_COL32_A_SHIFT) & 0xFF) * s);
}

GHU32 GHUI::ColorConvertFloat4ToU32(const GHVec4& in)
{
    GHU32 out;
    out  = ((GHU32)GH_F32_TO_INT8_SAT(in.x)) << GH_COL32_R_SHIFT;
    out |= ((GHU32)GH_F32_TO_INT8_SAT(in.y)) << GH_COL32_G_SHIFT;
    out |= ((GHU32)GH_F32_TO_INT8_SAT(in.z)) << GH_COL32_B_SHIFT;
    out |= ((GHU32)GH_F32_TO_INT8_SAT(in.w)) << GH_COL32_A_SHIFT;
    return out;
}

// Convert rgb floats ([0-1],[0-1],[0-1]) to hsv floats ([0-1],[0-1],[0-1]), from Foley & van Dam p592
// Optimized http://lolengine.net/blog/2013/01/13/fast-rgb-to-hsv
void GHUI::ColorConvertRGBtoHSV(float r, float g, float b, float& out_h, float& out_s, float& out_v)
{
    float K = 0.f;
    if (g < b)
    {
        GHSwap(g, b);
        K = -1.f;
    }
    if (r < g)
    {
        GHSwap(r, g);
        K = -2.f / 6.f - K;
    }

    const float chroma = r - (g < b ? g : b);
    out_h = GHFabs(K + (g - b) / (6.f * chroma + 1e-20f));
    out_s = chroma / (r + 1e-20f);
    out_v = r;
}

// Convert hsv floats ([0-1],[0-1],[0-1]) to rgb floats ([0-1],[0-1],[0-1]), from Foley & van Dam p593
// also http://en.wikipedia.org/wiki/HSL_and_HSV
void GHUI::ColorConvertHSVtoRGB(float h, float s, float v, float& out_r, float& out_g, float& out_b)
{
    if (s == 0.0f)
    {
        // gray
        out_r = out_g = out_b = v;
        return;
    }

    h = GHFmod(h, 1.0f) / (60.0f / 360.0f);
    int   i = (int)h;
    float f = h - (float)i;
    float p = v * (1.0f - s);
    float q = v * (1.0f - s * f);
    float t = v * (1.0f - s * (1.0f - f));

    switch (i)
    {
    case 0: out_r = v; out_g = t; out_b = p; break;
    case 1: out_r = q; out_g = v; out_b = p; break;
    case 2: out_r = p; out_g = v; out_b = t; break;
    case 3: out_r = p; out_g = q; out_b = v; break;
    case 4: out_r = t; out_g = p; out_b = v; break;
    case 5: default: out_r = v; out_g = p; out_b = q; break;
    }
}

//-----------------------------------------------------------------------------
// [SECTION] GHUIStorage
// Helper: Key->value storage
//-----------------------------------------------------------------------------

// std::lower_bound but without the bullshit
static GHUIStorage::GHUIStoragePair* LowerBound(GHVector<GHUIStorage::GHUIStoragePair>& data, GHUIID key)
{
    GHUIStorage::GHUIStoragePair* first = data.Data;
    GHUIStorage::GHUIStoragePair* last = data.Data + data.Size;
    size_t count = (size_t)(last - first);
    while (count > 0)
    {
        size_t count2 = count >> 1;
        GHUIStorage::GHUIStoragePair* mid = first + count2;
        if (mid->key < key)
        {
            first = ++mid;
            count -= count2 + 1;
        }
        else
        {
            count = count2;
        }
    }
    return first;
}

// For quicker full rebuild of a storage (instead of an incremental one), you may add all your contents and then sort once.
void GHUIStorage::BuildSortByKey()
{
    struct StaticFunc
    {
        static int GHUI_CDECL PairComparerByID(const void* lhs, const void* rhs)
        {
            // We can't just do a subtraction because qsort uses signed integers and subtracting our ID doesn't play well with that.
            if (((const GHUIStoragePair*)lhs)->key > ((const GHUIStoragePair*)rhs)->key) return +1;
            if (((const GHUIStoragePair*)lhs)->key < ((const GHUIStoragePair*)rhs)->key) return -1;
            return 0;
        }
    };
    GHQsort(Data.Data, (size_t)Data.Size, sizeof(GHUIStoragePair), StaticFunc::PairComparerByID);
}

int GHUIStorage::GetInt(GHUIID key, int default_val) const
{
    GHUIStoragePair* it = LowerBound(const_cast<GHVector<GHUIStoragePair>&>(Data), key);
    if (it == Data.end() || it->key != key)
        return default_val;
    return it->val_i;
}

bool GHUIStorage::GetBool(GHUIID key, bool default_val) const
{
    return GetInt(key, default_val ? 1 : 0) != 0;
}

float GHUIStorage::GetFloat(GHUIID key, float default_val) const
{
    GHUIStoragePair* it = LowerBound(const_cast<GHVector<GHUIStoragePair>&>(Data), key);
    if (it == Data.end() || it->key != key)
        return default_val;
    return it->val_f;
}

void* GHUIStorage::GetVoidPtr(GHUIID key) const
{
    GHUIStoragePair* it = LowerBound(const_cast<GHVector<GHUIStoragePair>&>(Data), key);
    if (it == Data.end() || it->key != key)
        return NULL;
    return it->val_p;
}

// References are only valid until a new value is added to the storage. Calling a Set***() function or a Get***Ref() function invalidates the pointer.
int* GHUIStorage::GetIntRef(GHUIID key, int default_val)
{
    GHUIStoragePair* it = LowerBound(Data, key);
    if (it == Data.end() || it->key != key)
        it = Data.insert(it, GHUIStoragePair(key, default_val));
    return &it->val_i;
}

bool* GHUIStorage::GetBoolRef(GHUIID key, bool default_val)
{
    return (bool*)GetIntRef(key, default_val ? 1 : 0);
}

float* GHUIStorage::GetFloatRef(GHUIID key, float default_val)
{
    GHUIStoragePair* it = LowerBound(Data, key);
    if (it == Data.end() || it->key != key)
        it = Data.insert(it, GHUIStoragePair(key, default_val));
    return &it->val_f;
}

void** GHUIStorage::GetVoidPtrRef(GHUIID key, void* default_val)
{
    GHUIStoragePair* it = LowerBound(Data, key);
    if (it == Data.end() || it->key != key)
        it = Data.insert(it, GHUIStoragePair(key, default_val));
    return &it->val_p;
}

// FIXME-OPT: Need a way to reuse the result of lower_bound when doing GetInt()/SetInt() - not too bad because it only happens on explicit interaction (maximum one a frame)
void GHUIStorage::SetInt(GHUIID key, int val)
{
    GHUIStoragePair* it = LowerBound(Data, key);
    if (it == Data.end() || it->key != key)
        Data.insert(it, GHUIStoragePair(key, val));
    else
        it->val_i = val;
}

void GHUIStorage::SetBool(GHUIID key, bool val)
{
    SetInt(key, val ? 1 : 0);
}

void GHUIStorage::SetFloat(GHUIID key, float val)
{
    GHUIStoragePair* it = LowerBound(Data, key);
    if (it == Data.end() || it->key != key)
        Data.insert(it, GHUIStoragePair(key, val));
    else
        it->val_f = val;
}

void GHUIStorage::SetVoidPtr(GHUIID key, void* val)
{
    GHUIStoragePair* it = LowerBound(Data, key);
    if (it == Data.end() || it->key != key)
        Data.insert(it, GHUIStoragePair(key, val));
    else
        it->val_p = val;
}

void GHUIStorage::SetAllInt(int v)
{
    for (int i = 0; i < Data.Size; i++)
        Data[i].val_i = v;
}

//-----------------------------------------------------------------------------
// [SECTION] GHUITextFilter
//-----------------------------------------------------------------------------

// Helper: Parse and apply text filters. In format "aaaaa[,bbbb][,ccccc]"
GHUITextFilter::GHUITextFilter(const char* default_filter) //-V1077
{
    InputBuf[0] = 0;
    CountGrep = 0;
    if (default_filter)
    {
        GHStrncpy(InputBuf, default_filter, GH_ARRAYSIZE(InputBuf));
        Build();
    }
}

bool GHUITextFilter::Draw(const char* label, float width)
{
    if (width != 0.0f)
        GHUI::SetNextItemWidth(width);
    bool value_changed = GHUI::InputText(label, InputBuf, GH_ARRAYSIZE(InputBuf));
    if (value_changed)
        Build();
    return value_changed;
}

void GHUITextFilter::GHUITextRange::split(char separator, GHVector<GHUITextRange>* out) const
{
    out->resize(0);
    const char* wb = b;
    const char* we = wb;
    while (we < e)
    {
        if (*we == separator)
        {
            out->push_back(GHUITextRange(wb, we));
            wb = we + 1;
        }
        we++;
    }
    if (wb != we)
        out->push_back(GHUITextRange(wb, we));
}

void GHUITextFilter::Build()
{
    Filters.resize(0);
    GHUITextRange input_range(InputBuf, InputBuf + strlen(InputBuf));
    input_range.split(',', &Filters);

    CountGrep = 0;
    for (GHUITextRange& f : Filters)
    {
        while (f.b < f.e && GHCharIsBlankA(f.b[0]))
            f.b++;
        while (f.e > f.b && GHCharIsBlankA(f.e[-1]))
            f.e--;
        if (f.empty())
            continue;
        if (f.b[0] != '-')
            CountGrep += 1;
    }
}

bool GHUITextFilter::PassFilter(const char* text, const char* text_end) const
{
    if (Filters.empty())
        return true;

    if (text == NULL)
        text = "";

    for (const GHUITextRange& f : Filters)
    {
        if (f.empty())
            continue;
        if (f.b[0] == '-')
        {
            // Subtract
            if (GHStristr(text, text_end, f.b + 1, f.e) != NULL)
                return false;
        }
        else
        {
            // Grep
            if (GHStristr(text, text_end, f.b, f.e) != NULL)
                return true;
        }
    }

    // Implicit * grep
    if (CountGrep == 0)
        return true;

    return false;
}

//-----------------------------------------------------------------------------
// [SECTION] GHUITextBuffer, GHUITextIndex
//-----------------------------------------------------------------------------

// On some platform vsnprintf() takes va_list by reference and modifies it.
// va_copy is the 'correct' way to copy a va_list but Visual Studio prior to 2013 doesn't have it.
#ifndef va_copy
#if defined(__GNUC__) || defined(__clang__)
#define va_copy(dest, src) __builtin_va_copy(dest, src)
#else
#define va_copy(dest, src) (dest = src)
#endif
#endif

char GHUITextBuffer::EmptyString[1] = { 0 };

void GHUITextBuffer::append(const char* str, const char* str_end)
{
    int len = str_end ? (int)(str_end - str) : (int)strlen(str);

    // Add zero-terminator the first time
    const int write_off = (Buf.Size != 0) ? Buf.Size : 1;
    const int needed_sz = write_off + len;
    if (write_off + len >= Buf.Capacity)
    {
        int new_capacity = Buf.Capacity * 2;
        Buf.reserve(needed_sz > new_capacity ? needed_sz : new_capacity);
    }

    Buf.resize(needed_sz);
    memcpy(&Buf[write_off - 1], str, (size_t)len);
    Buf[write_off - 1 + len] = 0;
}

void GHUITextBuffer::appendf(const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    appendfv(fmt, args);
    va_end(args);
}

// Helper: Text buffer for logging/accumulating text
void GHUITextBuffer::appendfv(const char* fmt, va_list args)
{
    va_list args_copy;
    va_copy(args_copy, args);

    int len = GHFormatStringV(NULL, 0, fmt, args);         // FIXME-OPT: could do a first pass write attempt, likely successful on first pass.
    if (len <= 0)
    {
        va_end(args_copy);
        return;
    }

    // Add zero-terminator the first time
    const int write_off = (Buf.Size != 0) ? Buf.Size : 1;
    const int needed_sz = write_off + len;
    if (write_off + len >= Buf.Capacity)
    {
        int new_capacity = Buf.Capacity * 2;
        Buf.reserve(needed_sz > new_capacity ? needed_sz : new_capacity);
    }

    Buf.resize(needed_sz);
    GHFormatStringV(&Buf[write_off - 1], (size_t)len + 1, fmt, args_copy);
    va_end(args_copy);
}

void GHUITextIndex::append(const char* base, int old_size, int new_size)
{
    GH_ASSERT(old_size >= 0 && new_size >= old_size && new_size >= EndOffset);
    if (old_size == new_size)
        return;
    if (EndOffset == 0 || base[EndOffset - 1] == '\n')
        LineOffsets.push_back(EndOffset);
    const char* base_end = base + new_size;
    for (const char* p = base + old_size; (p = (const char*)memchr(p, '\n', base_end - p)) != 0; )
        if (++p < base_end) // Don't push a trailing offset on last \n
            LineOffsets.push_back((int)(intptr_t)(p - base));
    EndOffset = GHMax(EndOffset, new_size);
}

//-----------------------------------------------------------------------------
// [SECTION] GHUIListClipper
//-----------------------------------------------------------------------------

// FIXME-TABLE: This prevents us from using GHUIListClipper _inside_ a table cell.
// The problem we have is that without a Begin/End scheme for rows using the clipper is ambiguous.
static bool GetSkipItemForListClipping()
{
    GHUIContext& g = *GGHUI;
    return (g.CurrentTable ? g.CurrentTable->HostSkipItems : g.CurrentForm->SkipItems);
}

#ifndef GHUI_DISABLE_OBSOLETE_FUNCTIONS
// Legacy helper to calculate coarse clipping of large list of evenly sized items.
// This legacy API is not ideal because it assumes we will return a single contiguous rectangle.
// Prefer using GHUIListClipper which can returns non-contiguous ranges.
void GHUI::CalcListClipping(int items_count, float items_height, int* out_items_display_start, int* out_items_display_end)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    if (g.LogEnabled)
    {
        // If logging is active, do not perform any clipping
        *out_items_display_start = 0;
        *out_items_display_end = items_count;
        return;
    }
    if (GetSkipItemForListClipping())
    {
        *out_items_display_start = *out_items_display_end = 0;
        return;
    }

    // We create the union of the ClipRect and the scoring rect which at worst should be 1 page away from ClipRect
    // We don't include g.NavId's rectangle in there (unless g.NavJustMovedToId is set) because the rectangle enlargement can get costly.
    GHRect rect = form->ClipRect;
    if (g.NavMoveScoringItems)
        rect.Add(g.NavScoringNoClipRect);
    if (g.NavJustMovedToId && form->NavLastIds[0] == g.NavJustMovedToId)
        rect.Add(FormRectRelToAbs(form, form->NavRectRel[0])); // Could store and use NavJustMovedToRectRel

    const GHVec2 pos = form->DC.CursorPos;
    int start = (int)((rect.Min.y - pos.y) / items_height);
    int end = (int)((rect.Max.y - pos.y) / items_height);

    // When performing a navigation request, ensure we have one item extra in the direction we are moving to
    // FIXME: Verify this works with tabbing
    const bool is_nav_request = (g.NavMoveScoringItems && g.NavForm && g.NavForm->RootFormForNav == form->RootFormForNav);
    if (is_nav_request && g.NavMoveClipDir == GHUIDir_Up)
        start--;
    if (is_nav_request && g.NavMoveClipDir == GHUIDir_Down)
        end++;

    start = GHClamp(start, 0, items_count);
    end = GHClamp(end + 1, start, items_count);
    *out_items_display_start = start;
    *out_items_display_end = end;
}
#endif

static void GHUIListClipper_SortAndFuseRanges(GHVector<GHUIListClipperRange>& ranges, int offset = 0)
{
    if (ranges.Size - offset <= 1)
        return;

    // Helper to order ranges and fuse them together if possible (bubble sort is fine as we are only sorting 2-3 entries)
    for (int sort_end = ranges.Size - offset - 1; sort_end > 0; --sort_end)
        for (int i = offset; i < sort_end + offset; ++i)
            if (ranges[i].Min > ranges[i + 1].Min)
                GHSwap(ranges[i], ranges[i + 1]);

    // Now fuse ranges together as much as possible.
    for (int i = 1 + offset; i < ranges.Size; i++)
    {
        GH_ASSERT(!ranges[i].PosToIndexConvert && !ranges[i - 1].PosToIndexConvert);
        if (ranges[i - 1].Max < ranges[i].Min)
            continue;
        ranges[i - 1].Min = GHMin(ranges[i - 1].Min, ranges[i].Min);
        ranges[i - 1].Max = GHMax(ranges[i - 1].Max, ranges[i].Max);
        ranges.erase(ranges.Data + i);
        i--;
    }
}

static void GHUIListClipper_SeekCursorAndSetupPrevLine(float pos_y, float line_height)
{
    // Set cursor position and a few other things so that SetScrollHereY() and Columns() can work when seeking cursor.
    // FIXME: It is problematic that we have to do that here, because custom/equivalent end-user code would stumble on the same issue.
    // The clipper should probably have a final step to display the last item in a regular manner, maybe with an opt-out flag for data sets which may have costly seek?
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    float off_y = pos_y - form->DC.CursorPos.y;
    form->DC.CursorPos.y = pos_y;
    form->DC.CursorMaxPos.y = GHMax(form->DC.CursorMaxPos.y, pos_y - g.Style.ItemSpacing.y);
    form->DC.CursorPosPrevLine.y = form->DC.CursorPos.y - line_height;  // Setting those fields so that SetScrollHereY() can properly function after the end of our clipper usage.
    form->DC.PrevLineSize.y = (line_height - g.Style.ItemSpacing.y);      // If we end up needing more accurate data (to e.g. use SameLine) we may as well make the clipper have a fourth step to let user process and display the last item in their list.
    if (GHUIOldColumns* columns = form->DC.CurrentColumns)
        columns->LineMinY = form->DC.CursorPos.y;                         // Setting this so that cell Y position are set properly
    if (GHUITable* table = g.CurrentTable)
    {
        if (table->IsInsideRow)
            GHUI::TableEndRow(table);
        table->RowPosY2 = form->DC.CursorPos.y;
        const int row_increase = (int)((off_y / line_height) + 0.5f);
        //table->CurrentRow += row_increase; // Can't do without fixing TableEndRow()
        table->RowBgColorCounter += row_increase;
    }
}

static void GHUIListClipper_SeekCursorForItem(GHUIListClipper* clipper, int item_n)
{
    // StartPosY starts from ItemsFrozen hence the subtraction
    // Perform the add and multiply with double to allow seeking through larger ranges
    GHUIListClipperData* data = (GHUIListClipperData*)clipper->TempData;
    float pos_y = (float)((double)clipper->StartPosY + data->LossynessOffset + (double)(item_n - data->ItemsFrozen) * clipper->ItemsHeight);
    GHUIListClipper_SeekCursorAndSetupPrevLine(pos_y, clipper->ItemsHeight);
}

GHUIListClipper::GHUIListClipper()
{
    memset(this, 0, sizeof(*this));
}

GHUIListClipper::~GHUIListClipper()
{
    End();
}

void GHUIListClipper::Begin(int items_count, float items_height)
{
    if (Ctx == NULL)
        Ctx = GHUI::GetCurrentContext();

    GHUIContext& g = *Ctx;
    GHUIForm* form = g.CurrentForm;
    GHUI_DEBUG_LOG_CLIPPER("Clipper: Begin(%d,%.2f) in '%s'\n", items_count, items_height, form->StrID);

    if (GHUITable* table = g.CurrentTable)
        if (table->IsInsideRow)
            GHUI::TableEndRow(table);

    StartPosY = form->DC.CursorPos.y;
    ItemsHeight = items_height;
    ItemsCount = items_count;
    DisplayStart = -1;
    DisplayEnd = 0;

    // Acquire temporary buffer
    if (++g.ClipperTempDataStacked > g.ClipperTempData.Size)
        g.ClipperTempData.resize(g.ClipperTempDataStacked, GHUIListClipperData());
    GHUIListClipperData* data = &g.ClipperTempData[g.ClipperTempDataStacked - 1];
    data->Reset(this);
    data->LossynessOffset = form->DC.CursorStartPosLossyness.y;
    TempData = data;
}

void GHUIListClipper::End()
{
    if (GHUIListClipperData* data = (GHUIListClipperData*)TempData)
    {
        // In theory here we should assert that we are already at the right position, but it seems saner to just seek at the end and not assert/crash the user.
        GHUIContext& g = *Ctx;
        GHUI_DEBUG_LOG_CLIPPER("Clipper: End() in '%s'\n", g.CurrentForm->StrID);
        if (ItemsCount >= 0 && ItemsCount < INT_MAX && DisplayStart >= 0)
            GHUIListClipper_SeekCursorForItem(this, ItemsCount);

        // Restore temporary buffer and fix back pointers which may be invalidated when nesting
        GH_ASSERT(data->ListClipper == this);
        data->StepNo = data->Ranges.Size;
        if (--g.ClipperTempDataStacked > 0)
        {
            data = &g.ClipperTempData[g.ClipperTempDataStacked - 1];
            data->ListClipper->TempData = data;
        }
        TempData = NULL;
    }
    ItemsCount = -1;
}

void GHUIListClipper::IncludeItemsByIndex(int item_begin, int item_end)
{
    GHUIListClipperData* data = (GHUIListClipperData*)TempData;
    GH_ASSERT(DisplayStart < 0); // Only allowed after Begin() and if there has not been a specified range yet.
    GH_ASSERT(item_begin <= item_end);
    if (item_begin < item_end)
        data->Ranges.push_back(GHUIListClipperRange::FromIndices(item_begin, item_end));
}

static bool GHUIListClipper_StepInternal(GHUIListClipper* clipper)
{
    GHUIContext& g = *clipper->Ctx;
    GHUIForm* form = g.CurrentForm;
    GHUIListClipperData* data = (GHUIListClipperData*)clipper->TempData;
    GH_ASSERT(data != NULL && "Called GHUIListClipper::Step() too many times, or before GHUIListClipper::Begin() ?");

    GHUITable* table = g.CurrentTable;
    if (table && table->IsInsideRow)
        GHUI::TableEndRow(table);

    // No items
    if (clipper->ItemsCount == 0 || GetSkipItemForListClipping())
        return false;

    // While we are in frozen row state, keep displaying items one by one, unclipped
    // FIXME: Could be stored as a table-agnostic state.
    if (data->StepNo == 0 && table != NULL && !table->IsUnfrozenRows)
    {
        clipper->DisplayStart = data->ItemsFrozen;
        clipper->DisplayEnd = GHMin(data->ItemsFrozen + 1, clipper->ItemsCount);
        if (clipper->DisplayStart < clipper->DisplayEnd)
            data->ItemsFrozen++;
        return true;
    }

    // Step 0: Let you process the first element (regardless of it being visible or not, so we can measure the element height)
    bool calc_clipping = false;
    if (data->StepNo == 0)
    {
        clipper->StartPosY = form->DC.CursorPos.y;
        if (clipper->ItemsHeight <= 0.0f)
        {
            // Submit the first item (or range) so we can measure its height (generally the first range is 0..1)
            data->Ranges.push_front(GHUIListClipperRange::FromIndices(data->ItemsFrozen, data->ItemsFrozen + 1));
            clipper->DisplayStart = GHMax(data->Ranges[0].Min, data->ItemsFrozen);
            clipper->DisplayEnd = GHMin(data->Ranges[0].Max, clipper->ItemsCount);
            data->StepNo = 1;
            return true;
        }
        calc_clipping = true;   // If on the first step with known item height, calculate clipping.
    }

    // Step 1: Let the clipper infer height from first range
    if (clipper->ItemsHeight <= 0.0f)
    {
        GH_ASSERT(data->StepNo == 1);
        if (table)
            GH_ASSERT(table->RowPosY1 == clipper->StartPosY && table->RowPosY2 == form->DC.CursorPos.y);

        clipper->ItemsHeight = (form->DC.CursorPos.y - clipper->StartPosY) / (float)(clipper->DisplayEnd - clipper->DisplayStart);
        bool affected_by_floating_point_precision = GHIsFloatAboveGuaranteedIntegerPrecision(clipper->StartPosY) || GHIsFloatAboveGuaranteedIntegerPrecision(form->DC.CursorPos.y);
        if (affected_by_floating_point_precision)
            clipper->ItemsHeight = form->DC.PrevLineSize.y + g.Style.ItemSpacing.y; // FIXME: Technically wouldn't allow multi-line entries.

        GH_ASSERT(clipper->ItemsHeight > 0.0f && "Unable to calculate item height! First item hasn't moved the cursor vertically!");
        calc_clipping = true;   // If item height had to be calculated, calculate clipping afterwards.
    }

    // Step 0 or 1: Calculate the actual ranges of visible elements.
    const int already_submitted = clipper->DisplayEnd;
    if (calc_clipping)
    {
        if (g.LogEnabled)
        {
            // If logging is active, do not perform any clipping
            data->Ranges.push_back(GHUIListClipperRange::FromIndices(0, clipper->ItemsCount));
        }
        else
        {
            // Add range selected to be included for navigation
            const bool is_nav_request = (g.NavMoveScoringItems && g.NavForm && g.NavForm->RootFormForNav == form->RootFormForNav);
            if (is_nav_request)
                data->Ranges.push_back(GHUIListClipperRange::FromPositions(g.NavScoringNoClipRect.Min.y, g.NavScoringNoClipRect.Max.y, 0, 0));
            if (is_nav_request && (g.NavMoveFlags & GHUINavMoveFlags_IsTabbing) && g.NavTabbingDir == -1)
                data->Ranges.push_back(GHUIListClipperRange::FromIndices(clipper->ItemsCount - 1, clipper->ItemsCount));

            // Add focused/active item
            GHRect nav_rect_abs = GHUI::FormRectRelToAbs(form, form->NavRectRel[0]);
            if (g.NavId != 0 && form->NavLastIds[0] == g.NavId)
                data->Ranges.push_back(GHUIListClipperRange::FromPositions(nav_rect_abs.Min.y, nav_rect_abs.Max.y, 0, 0));

            // Add visible range
            const int off_min = (is_nav_request && g.NavMoveClipDir == GHUIDir_Up) ? -1 : 0;
            const int off_max = (is_nav_request && g.NavMoveClipDir == GHUIDir_Down) ? 1 : 0;
            data->Ranges.push_back(GHUIListClipperRange::FromPositions(form->ClipRect.Min.y, form->ClipRect.Max.y, off_min, off_max));
        }

        // Convert position ranges to item index ranges
        // - Very important: when a starting position is after our maximum item, we set Min to (ItemsCount - 1). This allows us to handle most forms of wrapping.
        // - Due to how Selectable extra padding they tend to be "unaligned" with exact unit in the item list,
        //   which with the flooring/ceiling tend to lead to 2 items instead of one being submitted.
        for (GHUIListClipperRange& range : data->Ranges)
            if (range.PosToIndexConvert)
            {
                int m1 = (int)(((double)range.Min - form->DC.CursorPos.y - data->LossynessOffset) / clipper->ItemsHeight);
                int m2 = (int)((((double)range.Max - form->DC.CursorPos.y - data->LossynessOffset) / clipper->ItemsHeight) + 0.999999f);
                range.Min = GHClamp(already_submitted + m1 + range.PosToIndexOffsetMin, already_submitted, clipper->ItemsCount - 1);
                range.Max = GHClamp(already_submitted + m2 + range.PosToIndexOffsetMax, range.Min + 1, clipper->ItemsCount);
                range.PosToIndexConvert = false;
            }
        GHUIListClipper_SortAndFuseRanges(data->Ranges, data->StepNo);
    }

    // Step 0+ (if item height is given in advance) or 1+: Display the next range in line.
    while (data->StepNo < data->Ranges.Size)
    {
        clipper->DisplayStart = GHMax(data->Ranges[data->StepNo].Min, already_submitted);
        clipper->DisplayEnd = GHMin(data->Ranges[data->StepNo].Max, clipper->ItemsCount);
        if (clipper->DisplayStart > already_submitted) //-V1051
            GHUIListClipper_SeekCursorForItem(clipper, clipper->DisplayStart);
        data->StepNo++;
        if (clipper->DisplayStart == clipper->DisplayEnd && data->StepNo < data->Ranges.Size)
            continue;
        return true;
    }

    // After the last step: Let the clipper validate that we have reached the expected Y position (corresponding to element DisplayEnd),
    // Advance the cursor to the end of the list and then returns 'false' to end the loop.
    if (clipper->ItemsCount < INT_MAX)
        GHUIListClipper_SeekCursorForItem(clipper, clipper->ItemsCount);

    return false;
}

bool GHUIListClipper::Step()
{
    GHUIContext& g = *Ctx;
    bool need_items_height = (ItemsHeight <= 0.0f);
    bool ret = GHUIListClipper_StepInternal(this);
    if (ret && (DisplayStart == DisplayEnd))
        ret = false;
    if (g.CurrentTable && g.CurrentTable->IsUnfrozenRows == false)
        GHUI_DEBUG_LOG_CLIPPER("Clipper: Step(): inside frozen table row.\n");
    if (need_items_height && ItemsHeight > 0.0f)
        GHUI_DEBUG_LOG_CLIPPER("Clipper: Step(): computed ItemsHeight: %.2f.\n", ItemsHeight);
    if (ret)
    {
        GHUI_DEBUG_LOG_CLIPPER("Clipper: Step(): display %d to %d.\n", DisplayStart, DisplayEnd);
    }
    else
    {
        GHUI_DEBUG_LOG_CLIPPER("Clipper: Step(): End.\n");
        End();
    }
    return ret;
}

//-----------------------------------------------------------------------------
// [SECTION] STYLING
//-----------------------------------------------------------------------------

GHUIStyle& GHUI::GetStyle()
{
    GH_ASSERT(GGHUI != NULL && "No current context. Did you call GHUI::CreateContext() and GHUI::SetCurrentContext() ?");
    return GGHUI->Style;
}

GHU32 GHUI::GetColorU32(GHUICol idx, float alpha_mul)
{
    GHUIStyle& style = GGHUI->Style;
    GHVec4 c = style.Colors[idx];
    c.w *= style.Alpha * alpha_mul;
    return ColorConvertFloat4ToU32(c);
}

GHU32 GHUI::GetColorU32(const GHVec4& col)
{
    GHUIStyle& style = GGHUI->Style;
    GHVec4 c = col;
    c.w *= style.Alpha;
    return ColorConvertFloat4ToU32(c);
}

const GHVec4& GHUI::GetStyleColorVec4(GHUICol idx)
{
    GHUIStyle& style = GGHUI->Style;
    return style.Colors[idx];
}

GHU32 GHUI::GetColorU32(GHU32 col)
{
    GHUIStyle& style = GGHUI->Style;
    if (style.Alpha >= 1.0f)
        return col;
    GHU32 a = (col & GH_COL32_A_MASK) >> GH_COL32_A_SHIFT;
    a = (GHU32)(a * style.Alpha); // We don't need to clamp 0..255 because Style.Alpha is in 0..1 range.
    return (col & ~GH_COL32_A_MASK) | (a << GH_COL32_A_SHIFT);
}

// FIXME: This may incur a round-trip (if the end user got their data from a float4) but eventually we aim to store the in-flight colors as GHU32
void GHUI::PushStyleColor(GHUICol idx, GHU32 col)
{
    GHUIContext& g = *GGHUI;
    GHUIColorMod backup;
    backup.Col = idx;
    backup.BackupValue = g.Style.Colors[idx];
    g.ColorStack.push_back(backup);
    g.Style.Colors[idx] = ColorConvertU32ToFloat4(col);
}

void GHUI::PushStyleColor(GHUICol idx, const GHVec4& col)
{
    GHUIContext& g = *GGHUI;
    GHUIColorMod backup;
    backup.Col = idx;
    backup.BackupValue = g.Style.Colors[idx];
    g.ColorStack.push_back(backup);
    g.Style.Colors[idx] = col;
}

void GHUI::PopStyleColor(int count)
{
    GHUIContext& g = *GGHUI;
    if (g.ColorStack.Size < count)
    {
        GH_ASSERT_USER_ERROR(g.ColorStack.Size > count, "Calling PopStyleColor() too many times: stack underflow.");
        count = g.ColorStack.Size;
    }
    while (count > 0)
    {
        GHUIColorMod& backup = g.ColorStack.back();
        g.Style.Colors[backup.Col] = backup.BackupValue;
        g.ColorStack.pop_back();
        count--;
    }
}

static const GHUIDataVarInfo GStyleVarInfo[] =
{
    { GHUIDataType_Float, 1, (GHU32)offsetof(GHUIStyle, Alpha) },                 // GHUIStyleVar_Alpha
    { GHUIDataType_Float, 1, (GHU32)offsetof(GHUIStyle, DisabledAlpha) },         // GHUIStyleVar_DisabledAlpha
    { GHUIDataType_Float, 2, (GHU32)offsetof(GHUIStyle, FormPadding) },         // GHUIStyleVar_FormPadding
    { GHUIDataType_Float, 1, (GHU32)offsetof(GHUIStyle, FormRounding) },        // GHUIStyleVar_FormRounding
    { GHUIDataType_Float, 1, (GHU32)offsetof(GHUIStyle, FormBorderSize) },      // GHUIStyleVar_FormBorderSize
    { GHUIDataType_Float, 2, (GHU32)offsetof(GHUIStyle, FormMinSize) },         // GHUIStyleVar_FormMinSize
    { GHUIDataType_Float, 2, (GHU32)offsetof(GHUIStyle, FormTitleAlign) },      // GHUIStyleVar_FormTitleAlign
    { GHUIDataType_Float, 1, (GHU32)offsetof(GHUIStyle, ChildRounding) },         // GHUIStyleVar_ChildRounding
    { GHUIDataType_Float, 1, (GHU32)offsetof(GHUIStyle, ChildBorderSize) },       // GHUIStyleVar_ChildBorderSize
    { GHUIDataType_Float, 1, (GHU32)offsetof(GHUIStyle, PopupRounding) },         // GHUIStyleVar_PopupRounding
    { GHUIDataType_Float, 1, (GHU32)offsetof(GHUIStyle, PopupBorderSize) },       // GHUIStyleVar_PopupBorderSize
    { GHUIDataType_Float, 2, (GHU32)offsetof(GHUIStyle, FramePadding) },          // GHUIStyleVar_FramePadding
    { GHUIDataType_Float, 1, (GHU32)offsetof(GHUIStyle, FrameRounding) },         // GHUIStyleVar_FrameRounding
    { GHUIDataType_Float, 1, (GHU32)offsetof(GHUIStyle, FrameBorderSize) },       // GHUIStyleVar_FrameBorderSize
    { GHUIDataType_Float, 2, (GHU32)offsetof(GHUIStyle, ItemSpacing) },           // GHUIStyleVar_ItemSpacing
    { GHUIDataType_Float, 2, (GHU32)offsetof(GHUIStyle, ItemInnerSpacing) },      // GHUIStyleVar_ItemInnerSpacing
    { GHUIDataType_Float, 1, (GHU32)offsetof(GHUIStyle, IndentSpacing) },         // GHUIStyleVar_IndentSpacing
    { GHUIDataType_Float, 2, (GHU32)offsetof(GHUIStyle, CellPadding) },           // GHUIStyleVar_CellPadding
    { GHUIDataType_Float, 1, (GHU32)offsetof(GHUIStyle, ScrollbarSize) },         // GHUIStyleVar_ScrollbarSize
    { GHUIDataType_Float, 1, (GHU32)offsetof(GHUIStyle, ScrollbarRounding) },     // GHUIStyleVar_ScrollbarRounding
    { GHUIDataType_Float, 1, (GHU32)offsetof(GHUIStyle, GrabMinSize) },           // GHUIStyleVar_GrabMinSize
    { GHUIDataType_Float, 1, (GHU32)offsetof(GHUIStyle, GrabRounding) },          // GHUIStyleVar_GrabRounding
    { GHUIDataType_Float, 1, (GHU32)offsetof(GHUIStyle, TabRounding) },           // GHUIStyleVar_TabRounding
    { GHUIDataType_Float, 1, (GHU32)offsetof(GHUIStyle, TabBarBorderSize) },      // GHUIStyleVar_TabBarBorderSize
    { GHUIDataType_Float, 2, (GHU32)offsetof(GHUIStyle, ButtonTextAlign) },       // GHUIStyleVar_ButtonTextAlign
    { GHUIDataType_Float, 2, (GHU32)offsetof(GHUIStyle, SelectableTextAlign) },   // GHUIStyleVar_SelectableTextAlign
    { GHUIDataType_Float, 1, (GHU32)offsetof(GHUIStyle, SeparatorTextBorderSize)},// GHUIStyleVar_SeparatorTextBorderSize
    { GHUIDataType_Float, 2, (GHU32)offsetof(GHUIStyle, SeparatorTextAlign) },    // GHUIStyleVar_SeparatorTextAlign
    { GHUIDataType_Float, 2, (GHU32)offsetof(GHUIStyle, SeparatorTextPadding) },  // GHUIStyleVar_SeparatorTextPadding
    { GHUIDataType_Float, 2, (GHU32)offsetof(GHUIStyle, OpenDModuleSize) },       // GHUIStyleVar_OpenDModuleSize
    { GHUIDataType_Float, 2, (GHU32)offsetof(GHUIStyle, OpenDTaskBarSize) },      // GHUIStyleVar_OpenDTaskBarSize
};

const GHUIDataVarInfo* GHUI::GetStyleVarInfo(GHUIStyleVar idx)
{
    GH_ASSERT(idx >= 0 && idx < GHUIStyleVar_COUNT);
    GH_STATIC_ASSERT(GH_ARRAYSIZE(GStyleVarInfo) == GHUIStyleVar_COUNT);
    return &GStyleVarInfo[idx];
}

void GHUI::PushStyleVar(GHUIStyleVar idx, float val)
{
    GHUIContext& g = *GGHUI;
    const GHUIDataVarInfo* var_info = GetStyleVarInfo(idx);
    if (var_info->Type == GHUIDataType_Float && var_info->Count == 1)
    {
        float* pvar = (float*)var_info->GetVarPtr(&g.Style);
        g.StyleVarStack.push_back(GHUIStyleMod(idx, *pvar));
        *pvar = val;
        return;
    }
    GH_ASSERT_USER_ERROR(0, "Called PushStyleVar() variant with wrong type!");
}

void GHUI::PushStyleVar(GHUIStyleVar idx, const GHVec2& val)
{
    GHUIContext& g = *GGHUI;
    const GHUIDataVarInfo* var_info = GetStyleVarInfo(idx);
    if (var_info->Type == GHUIDataType_Float && var_info->Count == 2)
    {
        GHVec2* pvar = (GHVec2*)var_info->GetVarPtr(&g.Style);
        g.StyleVarStack.push_back(GHUIStyleMod(idx, *pvar));
        *pvar = val;
        return;
    }
    GH_ASSERT_USER_ERROR(0, "Called PushStyleVar() variant with wrong type!");
}

void GHUI::PopStyleVar(int count)
{
    GHUIContext& g = *GGHUI;
    if (g.StyleVarStack.Size < count)
    {
        GH_ASSERT_USER_ERROR(g.StyleVarStack.Size > count, "Calling PopStyleVar() too many times: stack underflow.");
        count = g.StyleVarStack.Size;
    }
    while (count > 0)
    {
        // We avoid a generic memcpy(data, &backup.Backup.., GDataTypeSize[info->Type] * info->Count), the overhead in Debug is not worth it.
        GHUIStyleMod& backup = g.StyleVarStack.back();
        const GHUIDataVarInfo* info = GetStyleVarInfo(backup.VarIdx);
        void* data = info->GetVarPtr(&g.Style);
        if (info->Type == GHUIDataType_Float && info->Count == 1)      { ((float*)data)[0] = backup.BackupFloat[0]; }
        else if (info->Type == GHUIDataType_Float && info->Count == 2) { ((float*)data)[0] = backup.BackupFloat[0]; ((float*)data)[1] = backup.BackupFloat[1]; }
        g.StyleVarStack.pop_back();
        count--;
    }
}

const char* GHUI::GetStyleColorName(GHUICol idx)
{
    // Create switch-case from enum with regexp: GHUICol_{.*}, --> case GHUICol_\1: return "\1";
    switch (idx)
    {
    case GHUICol_Text: return "Text";
    case GHUICol_TextDisabled: return "TextDisabled";
    case GHUICol_FormBg: return "FormBg";
    case GHUICol_ChildBg: return "ChildBg";
    case GHUICol_PopupBg: return "PopupBg";
    case GHUICol_Border: return "Border";
    case GHUICol_BorderShadow: return "BorderShadow";
    case GHUICol_FrameBg: return "FrameBg";
    case GHUICol_FrameBgHovered: return "FrameBgHovered";
    case GHUICol_FrameBgActive: return "FrameBgActive";
    case GHUICol_TitleBg: return "TitleBg";
    case GHUICol_TitleBgActive: return "TitleBgActive";
    case GHUICol_TitleBgCollapsed: return "TitleBgCollapsed";
    case GHUICol_MenuBarBg: return "MenuBarBg";
    case GHUICol_ScrollbarBg: return "ScrollbarBg";
    case GHUICol_ScrollbarGrab: return "ScrollbarGrab";
    case GHUICol_ScrollbarGrabHovered: return "ScrollbarGrabHovered";
    case GHUICol_ScrollbarGrabActive: return "ScrollbarGrabActive";
    case GHUICol_CheckMark: return "CheckMark";
    case GHUICol_SliderGrab: return "SliderGrab";
    case GHUICol_SliderGrabActive: return "SliderGrabActive";
    case GHUICol_Button: return "Button";
    case GHUICol_ButtonHovered: return "ButtonHovered";
    case GHUICol_ButtonActive: return "ButtonActive";
    case GHUICol_Header: return "Header";
    case GHUICol_HeaderHovered: return "HeaderHovered";
    case GHUICol_HeaderActive: return "HeaderActive";
    case GHUICol_Separator: return "Separator";
    case GHUICol_SeparatorHovered: return "SeparatorHovered";
    case GHUICol_SeparatorActive: return "SeparatorActive";
    case GHUICol_ResizeGrip: return "ResizeGrip";
    case GHUICol_ResizeGripHovered: return "ResizeGripHovered";
    case GHUICol_ResizeGripActive: return "ResizeGripActive";
    case GHUICol_Tab: return "Tab";
    case GHUICol_TabHovered: return "TabHovered";
    case GHUICol_TabActive: return "TabActive";
    case GHUICol_TabUnfocused: return "TabUnfocused";
    case GHUICol_TabUnfocusedActive: return "TabUnfocusedActive";
    case GHUICol_PlotLines: return "PlotLines";
    case GHUICol_PlotLinesHovered: return "PlotLinesHovered";
    case GHUICol_PlotHistogram: return "PlotHistogram";
    case GHUICol_PlotHistogramHovered: return "PlotHistogramHovered";
    case GHUICol_TableHeaderBg: return "TableHeaderBg";
    case GHUICol_TableBorderStrong: return "TableBorderStrong";
    case GHUICol_TableBorderLight: return "TableBorderLight";
    case GHUICol_TableRowBg: return "TableRowBg";
    case GHUICol_TableRowBgAlt: return "TableRowBgAlt";
    case GHUICol_TextSelectedBg: return "TextSelectedBg";
    case GHUICol_DragDropTarget: return "DragDropTarget";
    case GHUICol_NavHighlight: return "NavHighlight";
    case GHUICol_NavFormingHighlight: return "NavFormingHighlight";
    case GHUICol_NavFormingDimBg: return "NavFormingDimBg";
    case GHUICol_ModalFormDimBg: return "ModalFormDimBg";
    }
    GH_ASSERT(0);
    return "Unknown";
}


//-----------------------------------------------------------------------------
// [SECTION] RENDER HELPERS
// Some of those (internal) functions are currently quite a legacy mess - their signature and behavior will change,
// we need a nicer separation between low-level functions and high-level functions relying on the GHUI context.
// Also see ghui_draw.cpp for some more which have been reworked to not rely on GHUI:: context.
//-----------------------------------------------------------------------------

const char* GHUI::FindRenderedTextEnd(const char* text, const char* text_end)
{
    const char* text_display_end = text;
    if (!text_end)
        text_end = (const char*)-1;

    while (text_display_end < text_end && *text_display_end != '\0' && (text_display_end[0] != '#' || text_display_end[1] != '#'))
        text_display_end++;
    return text_display_end;
}

// Internal GHUI functions to render text
// RenderText***() functions calls GHDrawList::AddText() calls GHBitmapFont::RenderText()
void GHUI::RenderText(GHVec2 pos, const char* text, const char* text_end, bool hide_text_after_hash)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;

    // Hide anything after a '##' string
    const char* text_display_end;
    if (hide_text_after_hash)
    {
        text_display_end = FindRenderedTextEnd(text, text_end);
    }
    else
    {
        if (!text_end)
            text_end = text + strlen(text); // FIXME-OPT
        text_display_end = text_end;
    }

    if (text != text_display_end)
    {
        form->DrawList->AddText(g.Font, g.FontSize, pos, GetColorU32(GHUICol_Text), text, text_display_end);
        if (g.LogEnabled)
            LogRenderedText(&pos, text, text_display_end);
    }
}

void GHUI::RenderTextWrapped(GHVec2 pos, const char* text, const char* text_end, float wrap_width)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;

    if (!text_end)
        text_end = text + strlen(text); // FIXME-OPT

    if (text != text_end)
    {
        form->DrawList->AddText(g.Font, g.FontSize, pos, GetColorU32(GHUICol_Text), text, text_end, wrap_width);
        if (g.LogEnabled)
            LogRenderedText(&pos, text, text_end);
    }
}

// Default clip_rect uses (pos_min,pos_max)
// Handle clipping on CPU immediately (vs typically let the GPU clip the triangles that are overlapping the clipping rectangle edges)
// FIXME-OPT: Since we have or calculate text_size we could coarse clip whole block immediately, especally for text above draw_list->DrawList.
// Effectively as this is called from widget doing their own coarse clipping it's not very valuable presently. Next time function will take
// better advantage of the render function taking size into account for coarse clipping.
void GHUI::RenderTextClippedEx(GHDrawList* draw_list, const GHVec2& pos_min, const GHVec2& pos_max, const char* text, const char* text_display_end, const GHVec2* text_size_if_known, const GHVec2& align, const GHRect* clip_rect)
{
    // Perform CPU side clipping for single clipped element to avoid using scissor state
    GHVec2 pos = pos_min;
    const GHVec2 text_size = text_size_if_known ? *text_size_if_known : CalcTextSize(text, text_display_end, false, 0.0f);

    const GHVec2* clip_min = clip_rect ? &clip_rect->Min : &pos_min;
    const GHVec2* clip_max = clip_rect ? &clip_rect->Max : &pos_max;
    bool need_clipping = (pos.x + text_size.x >= clip_max->x) || (pos.y + text_size.y >= clip_max->y);
    if (clip_rect) // If we had no explicit clipping rectangle then pos==clip_min
        need_clipping |= (pos.x < clip_min->x) || (pos.y < clip_min->y);

    // Align whole block. We should defer that to the better rendering function when we'll have support for individual line alignment.
    if (align.x > 0.0f) pos.x = GHMax(pos.x, pos.x + (pos_max.x - pos.x - text_size.x) * align.x);
    if (align.y > 0.0f) pos.y = GHMax(pos.y, pos.y + (pos_max.y - pos.y - text_size.y) * align.y);

    // Render
    if (need_clipping)
    {
        GHVec4 fine_clip_rect(clip_min->x, clip_min->y, clip_max->x, clip_max->y);
        draw_list->AddText(NULL, 0.0f, pos, GetColorU32(GHUICol_Text), text, text_display_end, 0.0f, &fine_clip_rect);
    }
    else
    {
        draw_list->AddText(NULL, 0.0f, pos, GetColorU32(GHUICol_Text), text, text_display_end, 0.0f, NULL);
    }
}

void GHUI::RenderTextClipped(const GHVec2& pos_min, const GHVec2& pos_max, const char* text, const char* text_end, const GHVec2* text_size_if_known, const GHVec2& align, const GHRect* clip_rect)
{
    // Hide anything after a '##' string
    const char* text_display_end = FindRenderedTextEnd(text, text_end);
    const int text_len = (int)(text_display_end - text);
    if (text_len == 0)
        return;

    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    RenderTextClippedEx(form->DrawList, pos_min, pos_max, text, text_display_end, text_size_if_known, align, clip_rect);
    if (g.LogEnabled)
        LogRenderedText(&pos_min, text, text_display_end);
}

// Another overly complex function until we reorganize everything into a nice all-in-one helper.
// This is made more complex because we have dissociated the layout rectangle (pos_min..pos_max) which define _where_ the ellipsis is, from actual clipping of text and limit of the ellipsis display.
// This is because in the context of tabs we selectively hide part of the text when the Close Button appears, but we don't want the ellipsis to move.
void GHUI::RenderTextEllipsis(GHDrawList* draw_list, const GHVec2& pos_min, const GHVec2& pos_max, float clip_max_x, float ellipsis_max_x, const char* text, const char* text_end_full, const GHVec2* text_size_if_known)
{
    GHUIContext& g = *GGHUI;
    if (text_end_full == NULL)
        text_end_full = FindRenderedTextEnd(text);
    const GHVec2 text_size = text_size_if_known ? *text_size_if_known : CalcTextSize(text, text_end_full, false, 0.0f);

    //draw_list->AddLine(GHVec2(pos_max.x, pos_min.y - 4), GHVec2(pos_max.x, pos_max.y + 4), GH_COL32(0, 0, 255, 255));
    //draw_list->AddLine(GHVec2(ellipsis_max_x, pos_min.y-2), GHVec2(ellipsis_max_x, pos_max.y+2), GH_COL32(0, 255, 0, 255));
    //draw_list->AddLine(GHVec2(clip_max_x, pos_min.y), GHVec2(clip_max_x, pos_max.y), GH_COL32(255, 0, 0, 255));
    // FIXME: We could technically remove (last_glyph->AdvanceX - last_glyph->X1) from text_size.x here and save a few pixels.
    if (text_size.x > pos_max.x - pos_min.x)
    {
        // Hello wo...
        // |       |   |
        // min   max   ellipsis_max
        //          <-> this is generally some padding value

        const GHFont* font = draw_list->_Data->Font;
        const float font_size = draw_list->_Data->FontSize;
        const float font_scale = font_size / font->FontSize;
        const char* text_end_ellipsis = NULL;
        const float ellipsis_width = font->EllipsisWidth * font_scale;

        // We can now claim the space between pos_max.x and ellipsis_max.x
        const float text_avail_width = GHMax((GHMax(pos_max.x, ellipsis_max_x) - ellipsis_width) - pos_min.x, 1.0f);
        float text_size_clipped_x = font->CalcTextSizeA(font_size, text_avail_width, 0.0f, text, text_end_full, &text_end_ellipsis).x;
        if (text == text_end_ellipsis && text_end_ellipsis < text_end_full)
        {
            // Always display at least 1 character if there's no room for character + ellipsis
            text_end_ellipsis = text + GHTextCountUtf8BytesFromChar(text, text_end_full);
            text_size_clipped_x = font->CalcTextSizeA(font_size, FLT_MAX, 0.0f, text, text_end_ellipsis).x;
        }
        while (text_end_ellipsis > text && GHCharIsBlankA(text_end_ellipsis[-1]))
        {
            // Trim trailing space before ellipsis (FIXME: Supporting non-ascii blanks would be nice, for this we need a function to backtrack in UTF-8 text)
            text_end_ellipsis--;
            text_size_clipped_x -= font->CalcTextSizeA(font_size, FLT_MAX, 0.0f, text_end_ellipsis, text_end_ellipsis + 1).x; // Ascii blanks are always 1 byte
        }

        // Render text, render ellipsis
        RenderTextClippedEx(draw_list, pos_min, GHVec2(clip_max_x, pos_max.y), text, text_end_ellipsis, &text_size, GHVec2(0.0f, 0.0f));
        GHVec2 ellipsis_pos = GHTrunc(GHVec2(pos_min.x + text_size_clipped_x, pos_min.y));
        if (ellipsis_pos.x + ellipsis_width <= ellipsis_max_x)
            for (int i = 0; i < font->EllipsisCharCount; i++, ellipsis_pos.x += font->EllipsisCharStep * font_scale)
                font->RenderChar(draw_list, font_size, ellipsis_pos, GetColorU32(GHUICol_Text), font->EllipsisChar);
    }
    else
    {
        RenderTextClippedEx(draw_list, pos_min, GHVec2(clip_max_x, pos_max.y), text, text_end_full, &text_size, GHVec2(0.0f, 0.0f));
    }

    if (g.LogEnabled)
        LogRenderedText(&pos_min, text, text_end_full);
}

// Render a rectangle shaped with optional rounding and borders
void GHUI::RenderFrame(GHVec2 p_min, GHVec2 p_max, GHU32 fill_col, bool border, float rounding)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    form->DrawList->AddRectFilled(p_min, p_max, fill_col, rounding);
    const float border_size = g.Style.FrameBorderSize;
    if (border && border_size > 0.0f)
    {
        form->DrawList->AddRect(p_min + GHVec2(1, 1), p_max + GHVec2(1, 1), GetColorU32(GHUICol_BorderShadow), rounding, 0, border_size);
        form->DrawList->AddRect(p_min, p_max, GetColorU32(GHUICol_Border), rounding, 0, border_size);
    }
}

void GHUI::RenderFrameBorder(GHVec2 p_min, GHVec2 p_max, float rounding)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    const float border_size = g.Style.FrameBorderSize;
    if (border_size > 0.0f)
    {
        form->DrawList->AddRect(p_min + GHVec2(1, 1), p_max + GHVec2(1, 1), GetColorU32(GHUICol_BorderShadow), rounding, 0, border_size);
        form->DrawList->AddRect(p_min, p_max, GetColorU32(GHUICol_Border), rounding, 0, border_size);
    }
}

void GHUI::RenderNavHighlight(const GHRect& bb, GHUIID id, GHUINavHighlightFlags flags)
{
    GHUIContext& g = *GGHUI;
    if (id != g.NavId)
        return;
    if (g.NavDisableHighlight && !(flags & GHUINavHighlightFlags_AlwaysDraw))
        return;
    GHUIForm* form = g.CurrentForm;
    if (form->DC.NavHideHighlightOneFrame)
        return;

    float rounding = (flags & GHUINavHighlightFlags_NoRounding) ? 0.0f : g.Style.FrameRounding;
    GHRect display_rect = bb;
    display_rect.ClipWith(form->ClipRect);
    if (flags & GHUINavHighlightFlags_TypeDefault)
    {
        const float THICKNESS = 2.0f;
        const float DISTANCE = 3.0f + THICKNESS * 0.5f;
        display_rect.Expand(GHVec2(DISTANCE, DISTANCE));
        bool fully_visible = form->ClipRect.Contains(display_rect);
        if (!fully_visible)
            form->DrawList->PushClipRect(display_rect.Min, display_rect.Max);
        form->DrawList->AddRect(display_rect.Min + GHVec2(THICKNESS * 0.5f, THICKNESS * 0.5f), display_rect.Max - GHVec2(THICKNESS * 0.5f, THICKNESS * 0.5f), GetColorU32(GHUICol_NavHighlight), rounding, 0, THICKNESS);
        if (!fully_visible)
            form->DrawList->PopClipRect();
    }
    if (flags & GHUINavHighlightFlags_TypeThin)
    {
        form->DrawList->AddRect(display_rect.Min, display_rect.Max, GetColorU32(GHUICol_NavHighlight), rounding, 0, 1.0f);
    }
}

void GHUI::RenderMouseCursor(GHVec2 base_pos, float base_scale, GHUIMouseCursor mouse_cursor, GHU32 col_fill, GHU32 col_border, GHU32 col_shadow)
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(mouse_cursor > GHUIMouseCursor_None && mouse_cursor < GHUIMouseCursor_COUNT);
    GHFontAtlas* font_atlas = g.DrawListSharedData.Font->ContainerAtlas;
    for (GHUIViewportP* viewport : g.Viewports)
    {
        // We scale cursor with current viewport/monitor, however Forms 10 for its own hardware cursor seems to be using a different scale factor.
        GHVec2 offset, size, uv[4];
        if (!font_atlas->GetMouseCursorTexData(mouse_cursor, &offset, &size, &uv[0], &uv[2]))
            continue;
        const GHVec2 pos = base_pos - offset;
        const float scale = base_scale;
        if (!viewport->GetMainRect().Overlaps(GHRect(pos, pos + GHVec2(size.x + 2, size.y + 2) * scale)))
            continue;
        GHDrawList* draw_list = GetForegroundDrawList(viewport);
        GHTextureID tex_id = font_atlas->TexID;
        draw_list->PushTextureID(tex_id);
        draw_list->AddImage(tex_id, pos + GHVec2(1, 0) * scale, pos + (GHVec2(1, 0) + size) * scale, uv[2], uv[3], col_shadow);
        draw_list->AddImage(tex_id, pos + GHVec2(2, 0) * scale, pos + (GHVec2(2, 0) + size) * scale, uv[2], uv[3], col_shadow);
        draw_list->AddImage(tex_id, pos,                        pos + size * scale,                  uv[2], uv[3], col_border);
        draw_list->AddImage(tex_id, pos,                        pos + size * scale,                  uv[0], uv[1], col_fill);
        draw_list->PopTextureID();
    }
}

//-----------------------------------------------------------------------------
// [SECTION] INITIALIZATION, SHUTDOWN
//-----------------------------------------------------------------------------

// Internal state access - if you want to share GHUI state between modules (e.g. DLL) or allocate it yourself
// Note that we still point to some static data and members (such as GFontAtlas), so the state instance you end up using will point to the static data within its module
GHUIContext* GHUI::GetCurrentContext()
{
    return GGHUI;
}

void GHUI::SetCurrentContext(GHUIContext* ctx)
{
#ifdef GHUI_SET_CURRENT_CONTEXT_FUNC
    GHUI_SET_CURRENT_CONTEXT_FUNC(ctx); // For custom thread-based hackery you may want to have control over this.
#else
    GGHUI = ctx;
#endif
}

void GHUI::SetAllocatorFunctions(GHUIMemAllocFunc alloc_func, GHUIMemFreeFunc free_func, void* user_data)
{
    GGHAllocatorAllocFunc = alloc_func;
    GGHAllocatorFreeFunc = free_func;
    GGHAllocatorUserData = user_data;
}

// This is provided to facilitate copying allocators from one static/DLL boundary to another (e.g. retrieve default allocator of your executable address space)
void GHUI::GetAllocatorFunctions(GHUIMemAllocFunc* p_alloc_func, GHUIMemFreeFunc* p_free_func, void** p_user_data)
{
    *p_alloc_func = GGHAllocatorAllocFunc;
    *p_free_func = GGHAllocatorFreeFunc;
    *p_user_data = GGHAllocatorUserData;
}

GHUIContext* GHUI::CreateContext(GHFontAtlas* shared_font_atlas)
{
    GHUIContext* prev_ctx = GetCurrentContext();
    GHUIContext* ctx = GH_NEW(GHUIContext)(shared_font_atlas);
    SetCurrentContext(ctx);
    Initialize();
    if (prev_ctx != NULL)
        SetCurrentContext(prev_ctx); // Restore previous context if any, else keep new one.
    return ctx;
}

void GHUI::DestroyContext(GHUIContext* ctx)
{
    GHUIContext* prev_ctx = GetCurrentContext();
    if (ctx == NULL) //-V1051
        ctx = prev_ctx;
    SetCurrentContext(ctx);
    Shutdown();
    SetCurrentContext((prev_ctx != ctx) ? prev_ctx : NULL);
    GH_DELETE(ctx);
}

// IMPORTANT: ###xxx suffixes must be same in ALL languages
static const GHUILocEntry GLocalizationEntriesEnUS[] =
{
    { GHUILocKey_VersionStr,           "GHUI " GHUI_VERSION " (" GH_STRINGIFY(GHUI_VERSION_NUM) ")" },
    { GHUILocKey_TableSizeOne,         "Size column to fit###SizeOne"          },
    { GHUILocKey_TableSizeAllFit,      "Size all columns to fit###SizeAll"     },
    { GHUILocKey_TableSizeAllDefault,  "Size all columns to default###SizeAll" },
    { GHUILocKey_TableResetOrder,      "Reset order###ResetOrder"              },
    { GHUILocKey_FormingMainMenuBar, "(Main menu bar)"                       },
    { GHUILocKey_FormingPopup,       "(Popup)"                               },
    { GHUILocKey_FormingUntitled,    "(Untitled)"                            },
};

void GHUI::Initialize()
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(!g.Initialized && !g.SettingsLoaded);

    // Add .ini handle for GHUIForm and GHUITable types
    {
        GHUISettingsHandler ini_handler;
        ini_handler.TypeName = "Form";
        ini_handler.TypeHash = GHHashStr("Form");
        ini_handler.ClearAllFn = FormSettingsHandler_ClearAll;
        ini_handler.ReadOpenFn = FormSettingsHandler_ReadOpen;
        ini_handler.ReadLineFn = FormSettingsHandler_ReadLine;
        ini_handler.ApplyAllFn = FormSettingsHandler_ApplyAll;
        ini_handler.WriteAllFn = FormSettingsHandler_WriteAll;
        AddSettingsHandler(&ini_handler);
    }
    TableSettingsAddSettingsHandler();

    // Setup default localization table
    LocalizeRegisterEntries(GLocalizationEntriesEnUS, GH_ARRAYSIZE(GLocalizationEntriesEnUS));

    // Setup default platform clipboard/IME handlers.
    g.IO.GetClipboardTextFn = GetClipboardTextFn_DefaultImpl;    // Platform dependent default implementations
    g.IO.SetClipboardTextFn = SetClipboardTextFn_DefaultImpl;
    g.IO.ClipboardUserData = (void*)&g;                          // Default implementation use the GHUIContext as user data (ideally those would be arguments to the function)
    g.IO.SetPlatformImeDataFn = SetPlatformImeDataFn_DefaultImpl;

    // Create default viewport
    GHUIViewportP* viewport = GH_NEW(GHUIViewportP)();
    g.Viewports.push_back(viewport);
    g.TempBuffer.resize(1024 * 3 + 1, 0);

#ifdef GHUI_HAS_DOCK
#endif

    g.Initialized = true;
}

// This function is merely here to free heap allocations.
void GHUI::Shutdown()
{
    // The fonts atlas can be used prior to calling NewFrame(), so we clear it even if g.Initialized is FALSE (which would happen if we never called NewFrame)
    GHUIContext& g = *GGHUI;
    if (g.IO.Fonts && g.FontAtlasOwnedByContext)
    {
        g.IO.Fonts->Locked = false;
        GH_DELETE(g.IO.Fonts);
    }
    g.IO.Fonts = NULL;
    g.DrawListSharedData.TempBuffer.clear();

    // Cleanup of other data are conditional on actually having initialized GHUI.
    if (!g.Initialized)
        return;

    // Save settings (unless we haven't attempted to load them: CreateContext/DestroyContext without a call to NewFrame shouldn't save an empty file)
    if (g.SettingsLoaded && g.IO.IniFilename != NULL)
        SaveIniSettingsToDisk(g.IO.IniFilename);

    CallContextHooks(&g, GHUIContextHookType_Shutdown);

    // Clear everything else
    g.Forms.clear_delete();
    g.FormsFocusOrder.clear();
    g.FormsTempSortBuffer.clear();
    g.CurrentForm = NULL;
    g.CurrentFormStack.clear();
    g.FormsById.Clear();
    g.NavForm = NULL;
    g.HoveredForm = g.HoveredFormUnderMovingForm = NULL;
    g.ActiveIdForm = g.ActiveIdPreviousFrameForm = NULL;
    g.MovingForm = NULL;

    g.KeysRoutingTable.Clear();

    g.ColorStack.clear();
    g.StyleVarStack.clear();
    g.FontStack.clear();
    g.OpenPopupStack.clear();
    g.BeginPopupStack.clear();
    g.NavTreeNodeStack.clear();

    g.Viewports.clear_delete();

    g.TabBars.Clear();
    g.CurrentTabBarStack.clear();
    g.ShrinkWidthBuffer.clear();

    g.ClipperTempData.clear_destruct();

    g.Tables.Clear();
    g.TablesTempData.clear_destruct();
    g.DrawChannelsTempMergeBuffer.clear();

    g.ClipboardHandlerData.clear();
    g.MenusIdSubmittedThisFrame.clear();
    g.InputTextState.ClearFreeMemory();
    g.InputTextDeactivatedState.ClearFreeMemory();

    g.SettingsForms.clear();
    g.SettingsHandlers.clear();

    if (g.LogFile)
    {
#ifndef GHUI_DISABLE_TTY_FUNCTIONS
        if (g.LogFile != stdout)
#endif
            GHFileClose(g.LogFile);
        g.LogFile = NULL;
    }
    g.LogBuffer.clear();
    g.DebugLogBuf.clear();
    g.DebugLogIndex.clear();

    g.Initialized = false;
}

// No specific ordering/dependency support, will see as needed
GHUIID GHUI::AddContextHook(GHUIContext* ctx, const GHUIContextHook* hook)
{
    GHUIContext& g = *ctx;
    GH_ASSERT(hook->Callback != NULL && hook->HookId == 0 && hook->Type != GHUIContextHookType_PendingRemoval_);
    g.Hooks.push_back(*hook);
    g.Hooks.back().HookId = ++g.HookIdNext;
    return g.HookIdNext;
}

// Deferred removal, avoiding issue with changing vector while iterating it
void GHUI::RemoveContextHook(GHUIContext* ctx, GHUIID hook_id)
{
    GHUIContext& g = *ctx;
    GH_ASSERT(hook_id != 0);
    for (GHUIContextHook& hook : g.Hooks)
        if (hook.HookId == hook_id)
            hook.Type = GHUIContextHookType_PendingRemoval_;
}

// Call context hooks (used by e.g. test engine)
// We assume a small number of hooks so all stored in same array
void GHUI::CallContextHooks(GHUIContext* ctx, GHUIContextHookType hook_type)
{
    GHUIContext& g = *ctx;
    for (GHUIContextHook& hook : g.Hooks)
        if (hook.Type == hook_type)
            hook.Callback(&g, &hook);
}


//-----------------------------------------------------------------------------
// [SECTION] MAIN CODE (most of the code! lots of stuff, needs tidying up!)
//-----------------------------------------------------------------------------

// GHUIForm is mostly a dumb struct. It merely has a constructor and a few helper methods
GHUIForm::GHUIForm(GHUIContext* ctx, const char* name) : DrawListInst(NULL)
{
    memset(this, 0, sizeof(*this));
    Ctx = ctx;
    Name = nullptr;
    NameBufLen = 0;
    StrID = GHStrdup(name);
    StrIDBufLen = (int)strlen(name) + 1;
    ID = GHHashStr(name);
    IDStack.push_back(ID);
    MoveId = GetID("#MOVE");
    ScrollTarget = GHVec2(FLT_MAX, FLT_MAX);
    ScrollTargetCenterRatio = GHVec2(0.5f, 0.5f);
    AutoFitFramesX = AutoFitFramesY = -1;
    AutoPosLastDirection = GHUIDir_None;
    SetFormPosAllowFlags = SetFormSizeAllowFlags = SetFormCollapsedAllowFlags = 0;
    SetFormPosVal = SetFormPosPivot = GHVec2(FLT_MAX, FLT_MAX);
    LastFrameActive = -1;
    LastTimeActive = -1.0f;
    FontFormScale = 1.0f;
    SettingsOffset = -1;
    DrawList = &DrawListInst;
    DrawList->_Data = &Ctx->DrawListSharedData;
    DrawList->_OwnerName = StrID;
    NavPreferredScoringPosRel[0] = NavPreferredScoringPosRel[1] = GHVec2(FLT_MAX, FLT_MAX);
}

// GHUIForm is mostly a dumb struct. It merely has a constructor and a few helper methods
GHUIForm::GHUIForm(GHUIContext* ctx, const char* name, const char* id) : DrawListInst(NULL)
{
    memset(this, 0, sizeof(*this));
    Ctx = ctx;
    Name = GHStrdup(name);
    NameBufLen = (int)strlen(name) + 1;
    StrID = GHStrdup(id);
    StrIDBufLen = (int)strlen(id) + 1;
    ID = GHHashStr(id);
    IDStack.push_back(ID);
    MoveId = GetID("#MOVE");
    ScrollTarget = GHVec2(FLT_MAX, FLT_MAX);
    ScrollTargetCenterRatio = GHVec2(0.5f, 0.5f);
    AutoFitFramesX = AutoFitFramesY = -1;
    AutoPosLastDirection = GHUIDir_None;
    SetFormPosAllowFlags = SetFormSizeAllowFlags = SetFormCollapsedAllowFlags = 0;
    SetFormPosVal = SetFormPosPivot = GHVec2(FLT_MAX, FLT_MAX);
    LastFrameActive = -1;
    LastTimeActive = -1.0f;
    FontFormScale = 1.0f;
    SettingsOffset = -1;
    DrawList = &DrawListInst;
    DrawList->_Data = &Ctx->DrawListSharedData;
    DrawList->_OwnerName = StrID;
    NavPreferredScoringPosRel[0] = NavPreferredScoringPosRel[1] = GHVec2(FLT_MAX, FLT_MAX);
}

GHUIForm::~GHUIForm()
{
    GH_ASSERT(DrawList == &DrawListInst);
    GH_DELETE(Name);
    GH_DELETE(StrID);
    ColumnsStorage.clear_destruct();
}

GHUIID GHUIForm::GetID(const char* str, const char* str_end)
{
    GHUIID seed = IDStack.back();
    GHUIID id = GHHashStr(str, str_end ? (str_end - str) : 0, seed);
    GHUIContext& g = *Ctx;
    if (g.DebugHookIdInfo == id)
        GHUI::DebugHookIdInfo(id, GHUIDataType_String, str, str_end);
    return id;
}

GHUIID GHUIForm::GetID(const void* ptr)
{
    GHUIID seed = IDStack.back();
    GHUIID id = GHHashData(&ptr, sizeof(void*), seed);
    GHUIContext& g = *Ctx;
    if (g.DebugHookIdInfo == id)
        GHUI::DebugHookIdInfo(id, GHUIDataType_Pointer, ptr, NULL);
    return id;
}

GHUIID GHUIForm::GetID(int n)
{
    GHUIID seed = IDStack.back();
    GHUIID id = GHHashData(&n, sizeof(n), seed);
    GHUIContext& g = *Ctx;
    if (g.DebugHookIdInfo == id)
        GHUI::DebugHookIdInfo(id, GHUIDataType_S32, (void*)(intptr_t)n, NULL);
    return id;
}

// This is only used in rare/specific situations to manufacture an ID out of nowhere.
GHUIID GHUIForm::GetIDFromRectangle(const GHRect& r_abs)
{
    GHUIID seed = IDStack.back();
    GHRect r_rel = GHUI::FormRectAbsToRel(this, r_abs);
    GHUIID id = GHHashData(&r_rel, sizeof(r_rel), seed);
    return id;
}

static void SetCurrentForm(GHUIForm* form)
{
    GHUIContext& g = *GGHUI;
    g.CurrentForm = form;
    g.CurrentTable = form && form->DC.CurrentTableIdx != -1 ? g.Tables.GetByIndex(form->DC.CurrentTableIdx) : NULL;
    if (form)
    {
        g.FontSize = g.DrawListSharedData.FontSize = form->CalcFontSize();
        GHUI::NavUpdateCurrentFormIsScrollPushableX();
    }
}

void GHUI::GcCompactTransientMiscBuffers()
{
    GHUIContext& g = *GGHUI;
    g.ItemFlagsStack.clear();
    g.GroupStack.clear();
    TableGcCompactSettings();
}

// Free up/compact internal form buffers, we can use this when a form becomes unused.
// Not freed:
// - GHUIForm, GHUIFormSettings, Name, StateStorage, ColumnsStorage (may hold useful data)
// This should have no noticeable visual effect. When the form reappear however, expect new allocation/buffer growth/copy cost.
void GHUI::GcCompactTransientFormBuffers(GHUIForm* form)
{
    form->MemoryCompacted = true;
    form->MemoryDrawListIdxCapacity = form->DrawList->IdxBuffer.Capacity;
    form->MemoryDrawListVtxCapacity = form->DrawList->VtxBuffer.Capacity;
    form->IDStack.clear();
    form->DrawList->_ClearFreeMemory();
    form->DC.ChildForms.clear();
    form->DC.ItemWidthStack.clear();
    form->DC.TextWrapPosStack.clear();
}

void GHUI::GcAwakeTransientFormBuffers(GHUIForm* form)
{
    // We stored capacity of the GHDrawList buffer to reduce growth-caused allocation/copy when awakening.
    // The other buffers tends to amortize much faster.
    form->MemoryCompacted = false;
    form->DrawList->IdxBuffer.reserve(form->MemoryDrawListIdxCapacity);
    form->DrawList->VtxBuffer.reserve(form->MemoryDrawListVtxCapacity);
    form->MemoryDrawListIdxCapacity = form->MemoryDrawListVtxCapacity = 0;
}

void GHUI::SetActiveID(GHUIID id, GHUIForm* form)
{
    GHUIContext& g = *GGHUI;

    // Clear previous active id
    if (g.ActiveId != 0)
    {
        // While most behaved code would make an effort to not steal active id during form move/drag operations,
        // we at least need to be resilient to it. Canceling the move is rather aggressive and users of 'master' branch
        // may prefer the weird ill-defined half working situation ('docking' did assert), so may need to rework that.
        if (g.MovingForm != NULL && g.ActiveId == g.MovingForm->MoveId)
        {
            GHUI_DEBUG_LOG_ACTIVEID("SetActiveID() cancel MovingForm\n");
            g.MovingForm = NULL;
        }

        // This could be written in a more general way (e.g associate a hook to ActiveId),
        // but since this is currently quite an exception we'll leave it as is.
        // One common scenario leading to this is: pressing Key ->NavMoveRequestApplyResult() -> ClearActiveId()
        if (g.InputTextState.ID == g.ActiveId)
            InputTextDeactivateHook(g.ActiveId);
    }

    // Set active id
    g.ActiveIdIsJustActivated = (g.ActiveId != id);
    if (g.ActiveIdIsJustActivated)
    {
        GHUI_DEBUG_LOG_ACTIVEID("SetActiveID() old:0x%08X (form \"%s\") -> new:0x%08X (form \"%s\")\n", g.ActiveId, g.ActiveIdForm ? g.ActiveIdForm->StrID : "", id, form ? form->StrID : "");
        g.ActiveIdTimer = 0.0f;
        g.ActiveIdHasBeenPressedBefore = false;
        g.ActiveIdHasBeenEditedBefore = false;
        g.ActiveIdMouseButton = -1;
        if (id != 0)
        {
            g.LastActiveId = id;
            g.LastActiveIdTimer = 0.0f;
        }
    }
    g.ActiveId = id;
    g.ActiveIdAllowOverlap = false;
    g.ActiveIdNoClearOnFocusLoss = false;
    g.ActiveIdForm = form;
    g.ActiveIdHasBeenEditedThisFrame = false;
    if (id)
    {
        g.ActiveIdIsAlive = id;
        g.ActiveIdSource = (g.NavActivateId == id || g.NavJustMovedToId == id) ? g.NavInputSource : GHUIInputSource_Mouse;
        GH_ASSERT(g.ActiveIdSource != GHUIInputSource_None);
    }

    // Clear declaration of inputs claimed by the widget
    // (Please note that this is WIP and not all keys/inputs are thoroughly declared by all widgets yet)
    g.ActiveIdUsingNavDirMask = 0x00;
    g.ActiveIdUsingAllKeyboardKeys = false;
#ifndef GHUI_DISABLE_OBSOLETE_KEYIO
    g.ActiveIdUsingNavInputMask = 0x00;
#endif
}

void GHUI::ClearActiveID()
{
    SetActiveID(0, NULL); // g.ActiveId = 0;
}

void GHUI::SetHoveredID(GHUIID id)
{
    GHUIContext& g = *GGHUI;
    g.HoveredId = id;
    g.HoveredIdAllowOverlap = false;
    if (id != 0 && g.HoveredIdPreviousFrame != id)
        g.HoveredIdTimer = g.HoveredIdNotActiveTimer = 0.0f;
}

GHUIID GHUI::GetHoveredID()
{
    GHUIContext& g = *GGHUI;
    return g.HoveredId ? g.HoveredId : g.HoveredIdPreviousFrame;
}

// This is called by ItemAdd().
// Code not using ItemAdd() may need to call this manually otherwise ActiveId will be cleared. In GHUI_VERSION_NUM < 18717 this was called by GetID().
void GHUI::KeepAliveID(GHUIID id)
{
    GHUIContext& g = *GGHUI;
    if (g.ActiveId == id)
        g.ActiveIdIsAlive = id;
    if (g.ActiveIdPreviousFrame == id)
        g.ActiveIdPreviousFrameIsAlive = true;
}

void GHUI::MarkItemEdited(GHUIID id)
{
    // This marking is solely to be able to provide info for IsItemDeactivatedAfterEdit().
    // ActiveId might have been released by the time we call this (as in the typical press/release button behavior) but still need to fill the data.
    GHUIContext& g = *GGHUI;
    if (g.LockMarkEdited > 0)
        return;
    if (g.ActiveId == id || g.ActiveId == 0)
    {
        g.ActiveIdHasBeenEditedThisFrame = true;
        g.ActiveIdHasBeenEditedBefore = true;
    }

    // We accept a MarkItemEdited() on drag and drop targets (see https://github.com/ocornut/ghui/issues/1875#issuecomment-978243343)
    // We accept 'ActiveIdPreviousFrame == id' for InputText() returning an edit after it has been taken ActiveId away (#4714)
    GH_ASSERT(g.DragDropActive || g.ActiveId == id || g.ActiveId == 0 || g.ActiveIdPreviousFrame == id);

    //GH_ASSERT(g.CurrentForm->DC.LastItemId == id);
    g.LastItemData.StatusFlags |= GHUIItemStatusFlags_Edited;
}

bool GHUI::IsFormContentHoverable(GHUIForm* form, GHUIHoveredFlags flags)
{
    // An active popup disable hovering on other forms (apart from its own children)
    // FIXME-OPT: This could be cached/stored within the form.
    GHUIContext& g = *GGHUI;
    if (g.NavForm)
        if (GHUIForm* focused_root_form = g.NavForm->RootForm)
            if (focused_root_form->WasActive && focused_root_form != form->RootForm)
            {
                // For the purpose of those flags we differentiate "standard popup" from "modal popup"
                // NB: The 'else' is important because Modal forms are also Popups.
                bool want_inhibit = false;
                if (focused_root_form->Flags & GHUIFormFlags_Modal)
                    want_inhibit = true;
                else if ((focused_root_form->Flags & GHUIFormFlags_Popup) && !(flags & GHUIHoveredFlags_AllowWhenBlockedByPopup))
                    want_inhibit = true;

                // Inhibit hover unless the form is within the stack of our modal/popup
                if (want_inhibit)
                    if (!IsFormWithinBeginStackOf(form->RootForm, focused_root_form))
                        return false;
            }
    return true;
}

static inline float CalcDelayFromHoveredFlags(GHUIHoveredFlags flags)
{
    GHUIContext& g = *GGHUI;
    if (flags & GHUIHoveredFlags_DelayNormal)
        return g.Style.HoverDelayNormal;
    if (flags & GHUIHoveredFlags_DelayShort)
        return g.Style.HoverDelayShort;
    return 0.0f;
}

static GHUIHoveredFlags ApplyHoverFlagsForTooltip(GHUIHoveredFlags user_flags, GHUIHoveredFlags shared_flags)
{
    // Allow instance flags to override shared flags
    if (user_flags & (GHUIHoveredFlags_DelayNone | GHUIHoveredFlags_DelayShort | GHUIHoveredFlags_DelayNormal))
        shared_flags &= ~(GHUIHoveredFlags_DelayNone | GHUIHoveredFlags_DelayShort | GHUIHoveredFlags_DelayNormal);
    return user_flags | shared_flags;
}

// This is roughly matching the behavior of internal-facing ItemHoverable()
// - we allow hovering to be true when ActiveId==form->MoveID, so that clicking on non-interactive items such as a Text() item still returns true with IsItemHovered()
// - this should work even for non-interactive items that have no ID, so we cannot use LastItemId
bool GHUI::IsItemHovered(GHUIHoveredFlags flags)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    GH_ASSERT((flags & ~GHUIHoveredFlags_AllowedMaskForIsItemHovered) == 0 && "Invalid flags for IsItemHovered()!");

    if (g.NavDisableMouseHover && !g.NavDisableHighlight && !(flags & GHUIHoveredFlags_NoNavOverride))
    {
        if ((g.LastItemData.InFlags & GHUIItemFlags_Disabled) && !(flags & GHUIHoveredFlags_AllowWhenDisabled))
            return false;
        if (!IsItemFocused())
            return false;

        if (flags & GHUIHoveredFlags_ForTooltip)
            flags = ApplyHoverFlagsForTooltip(flags, g.Style.HoverFlagsForTooltipNav);
    }
    else
    {
        // Test for bounding box overlap, as updated as ItemAdd()
        GHUIItemStatusFlags status_flags = g.LastItemData.StatusFlags;
        if (!(status_flags & GHUIItemStatusFlags_HoveredRect))
            return false;

        if (flags & GHUIHoveredFlags_ForTooltip)
            flags = ApplyHoverFlagsForTooltip(flags, g.Style.HoverFlagsForTooltipMouse);

        GH_ASSERT((flags & (GHUIHoveredFlags_AnyForm | GHUIHoveredFlags_RootForm | GHUIHoveredFlags_ChildForms | GHUIHoveredFlags_NoPopupHierarchy)) == 0);   // Flags not supported by this function

        // Done with rectangle culling so we can perform heavier checks now
        // Test if we are hovering the right form (our form could be behind another form)
        // [2021/03/02] Reworked / reverted the revert, finally. Note we want e.g. BeginGroup/ItemAdd/EndGroup to work as well. (#3851)
        // [2017/10/16] Reverted commit 344d48be3 and testing RootForm instead. I believe it is correct to NOT test for RootForm but this leaves us unable
        // to use IsItemHovered() after EndChild() itself. Until a solution is found I believe reverting to the test from 2017/09/27 is safe since this was
        // the test that has been running for a long while.
        if (g.HoveredForm != form && (status_flags & GHUIItemStatusFlags_HoveredForm) == 0)
            if ((flags & GHUIHoveredFlags_AllowWhenOverlappedByForm) == 0)
                return false;

        // Test if another item is active (e.g. being dragged)
        const GHUIID id = g.LastItemData.ID;
        if ((flags & GHUIHoveredFlags_AllowWhenBlockedByActiveItem) == 0)
            if (g.ActiveId != 0 && g.ActiveId != id && !g.ActiveIdAllowOverlap && g.ActiveId != form->MoveId)
                return false;

        // Test if interactions on this form are blocked by an active popup or modal.
        // The GHUIHoveredFlags_AllowWhenBlockedByPopup flag will be tested here.
        if (!IsFormContentHoverable(form, flags) && !(g.LastItemData.InFlags & GHUIItemFlags_NoFormHoverableCheck))
            return false;

        // Test if the item is disabled
        if ((g.LastItemData.InFlags & GHUIItemFlags_Disabled) && !(flags & GHUIHoveredFlags_AllowWhenDisabled))
            return false;

        // Special handling for calling after Begin() which represent the title bar or tab.
        // When the form is skipped/collapsed (SkipItems==true) that last item will never be overwritten so we need to detect the case.
        if (id == form->MoveId && form->WriteAccessed)
            return false;

        // Test if using AllowOverlap and overlapped
        if ((g.LastItemData.InFlags & GHUIItemFlags_AllowOverlap) && id != 0)
            if ((flags & GHUIHoveredFlags_AllowWhenOverlappedByItem) == 0)
                if (g.HoveredIdPreviousFrame != g.LastItemData.ID)
                    return false;
    }

    // Handle hover delay
    // (some ideas: https://www.nngroup.com/articles/timing-exposing-content)
    const float delay = CalcDelayFromHoveredFlags(flags);
    if (delay > 0.0f || (flags & GHUIHoveredFlags_Stationary))
    {
        GHUIID hover_delay_id = (g.LastItemData.ID != 0) ? g.LastItemData.ID : form->GetIDFromRectangle(g.LastItemData.Rect);
        if ((flags & GHUIHoveredFlags_NoSharedDelay) && (g.HoverItemDelayIdPreviousFrame != hover_delay_id))
            g.HoverItemDelayTimer = 0.0f;
        g.HoverItemDelayId = hover_delay_id;

        // When changing hovered item we requires a bit of stationary delay before activating hover timer,
        // but once unlocked on a given item we also moving.
        //if (g.HoverDelayTimer >= delay && (g.HoverDelayTimer - g.IO.DeltaTime < delay || g.MouseStationaryTimer - g.IO.DeltaTime < g.Style.HoverStationaryDelay)) { GHUI_DEBUG_LOG("HoverDelayTimer = %f/%f, MouseStationaryTimer = %f\n", g.HoverDelayTimer, delay, g.MouseStationaryTimer); }
        if ((flags & GHUIHoveredFlags_Stationary) != 0 && g.HoverItemUnlockedStationaryId != hover_delay_id)
            return false;

        if (g.HoverItemDelayTimer < delay)
            return false;
    }

    return true;
}

// Internal facing ItemHoverable() used when submitting widgets. Differs slightly from IsItemHovered().
// (this does not rely on LastItemData it can be called from a ButtonBehavior() call not following an ItemAdd() call)
// FIXME-LEGACY: the 'GHUIItemFlags item_flags' parameter was added on 2023-06-28.
// If you used this in your legacy/custom widgets code:
// - Commonly: if your ItemHoverable() call comes after an ItemAdd() call: pass 'item_flags = g.LastItemData.InFlags'.
// - Rare: otherwise you may pass 'item_flags = 0' (GHUIItemFlags_None) unless you want to benefit from special behavior handled by ItemHoverable.
bool GHUI::ItemHoverable(const GHRect& bb, GHUIID id, GHUIItemFlags item_flags)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    if (g.HoveredForm != form)
        return false;
    if (!IsMouseHoveringRect(bb.Min, bb.Max))
        return false;

    if (g.HoveredId != 0 && g.HoveredId != id && !g.HoveredIdAllowOverlap)
        return false;
    if (g.ActiveId != 0 && g.ActiveId != id && !g.ActiveIdAllowOverlap)
        return false;

    // Done with rectangle culling so we can perform heavier checks now.
    if (!(item_flags & GHUIItemFlags_NoFormHoverableCheck) && !IsFormContentHoverable(form, GHUIHoveredFlags_None))
    {
        g.HoveredIdDisabled = true;
        return false;
    }

    // We exceptionally allow this function to be called with id==0 to allow using it for easy high-level
    // hover test in widgets code. We could also decide to split this function is two.
    if (id != 0)
    {
        // Drag source doesn't report as hovered
        if (g.DragDropActive && g.DragDropPayload.SourceId == id && !(g.DragDropSourceFlags & GHUIDragDropFlags_SourceNoDisableHover))
            return false;

        SetHoveredID(id);

        // AllowOverlap mode (rarely used) requires previous frame HoveredId to be null or to match.
        // This allows using patterns where a later submitted widget overlaps a previous one. Generally perceived as a front-to-back hit-test.
        if (item_flags & GHUIItemFlags_AllowOverlap)
        {
            g.HoveredIdAllowOverlap = true;
            if (g.HoveredIdPreviousFrame != id)
                return false;
        }
    }

    // When disabled we'll return false but still set HoveredId
    if (item_flags & GHUIItemFlags_Disabled)
    {
        // Release active id if turning disabled
        if (g.ActiveId == id && id != 0)
            ClearActiveID();
        g.HoveredIdDisabled = true;
        return false;
    }

    if (id != 0)
    {
        // [DEBUG] Item Picker tool!
        // We perform the check here because SetHoveredID() is not frequently called (1~ time a frame), making
        // the cost of this tool near-zero. We can get slightly better call-stack and support picking non-hovered
        // items if we performed the test in ItemAdd(), but that would incur a small runtime cost.
        if (g.DebugItemPickerActive && g.HoveredIdPreviousFrame == id)
            GetForegroundDrawList()->AddRect(bb.Min, bb.Max, GH_COL32(255, 255, 0, 255));
        if (g.DebugItemPickerBreakId == id)
            GH_DEBUG_BREAK();
    }

    if (g.NavDisableMouseHover)
        return false;

    return true;
}

// FIXME: This is inlined/duplicated in ItemAdd()
bool GHUI::IsClippedEx(const GHRect& bb, GHUIID id)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    if (!bb.Overlaps(form->ClipRect))
        if (id == 0 || (id != g.ActiveId && id != g.NavId))
            if (!g.LogEnabled)
                return true;
    return false;
}

// This is also inlined in ItemAdd()
// Note: if GHUIItemStatusFlags_HasDisplayRect is set, user needs to set g.LastItemData.DisplayRect.
void GHUI::SetLastItemData(GHUIID item_id, GHUIItemFlags in_flags, GHUIItemStatusFlags item_flags, const GHRect& item_rect)
{
    GHUIContext& g = *GGHUI;
    g.LastItemData.ID = item_id;
    g.LastItemData.InFlags = in_flags;
    g.LastItemData.StatusFlags = item_flags;
    g.LastItemData.Rect = g.LastItemData.NavRect = item_rect;
}

float GHUI::CalcWrapWidthForPos(const GHVec2& pos, float wrap_pos_x)
{
    if (wrap_pos_x < 0.0f)
        return 0.0f;

    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    if (wrap_pos_x == 0.0f)
    {
        // We could decide to setup a default wrapping max point for auto-resizing forms,
        // or have auto-wrap (with unspecified wrapping pos) behave as a ContentSize extending function?
        //if (form->Hidden && (form->Flags & GHUIFormFlags_AlwaysAutoResize))
        //    wrap_pos_x = GHMax(form->WorkRect.Min.x + g.FontSize * 10.0f, form->WorkRect.Max.x);
        //else
        wrap_pos_x = form->WorkRect.Max.x;
    }
    else if (wrap_pos_x > 0.0f)
    {
        wrap_pos_x += form->Pos.x - form->Scroll.x; // wrap_pos_x is provided is form local space
    }

    return GHMax(wrap_pos_x - pos.x, 1.0f);
}

// GH_ALLOC() == GHUI::MemAlloc()
void* GHUI::MemAlloc(size_t size)
{
    void* ptr = (*GGHAllocatorAllocFunc)(size, GGHAllocatorUserData);
#ifndef GHUI_DISABLE_DEBUG_TOOLS
    if (GHUIContext* ctx = GGHUI)
        DebugAllocHook(&ctx->DebugAllocInfo, ctx->FrameCount, ptr, size);
#endif
    return ptr;
}

// GH_FREE() == GHUI::MemFree()
void GHUI::MemFree(void* ptr)
{
#ifndef GHUI_DISABLE_DEBUG_TOOLS
    if (ptr != NULL)
        if (GHUIContext* ctx = GGHUI)
            DebugAllocHook(&ctx->DebugAllocInfo, ctx->FrameCount, ptr, (size_t)-1);
#endif
    return (*GGHAllocatorFreeFunc)(ptr, GGHAllocatorUserData);
}

// We record the number of allocation in recent frames, as a way to audit/sanitize our guiding principles of "no allocations on idle/repeating frames"
void GHUI::DebugAllocHook(GHUIDebugAllocInfo* info, int frame_count, void* ptr, size_t size)
{
    GHUIDebugAllocEntry* entry = &info->LastEntriesBuf[info->LastEntriesIdx];
    GH_UNUSED(ptr);
    if (entry->FrameCount != frame_count)
    {
        info->LastEntriesIdx = (info->LastEntriesIdx + 1) % GH_ARRAYSIZE(info->LastEntriesBuf);
        entry = &info->LastEntriesBuf[info->LastEntriesIdx];
        entry->FrameCount = frame_count;
        entry->AllocCount = entry->FreeCount = 0;
    }
    if (size != (size_t)-1)
    {
        entry->AllocCount++;
        info->TotalAllocCount++;
        //printf("[%05d] MemAlloc(%d) -> 0x%p\n", frame_count, size, ptr);
    }
    else
    {
        entry->FreeCount++;
        info->TotalFreeCount++;
        //printf("[%05d] MemFree(0x%p)\n", frame_count, ptr);
    }
}

const char* GHUI::GetClipboardText()
{
    GHUIContext& g = *GGHUI;
    return g.IO.GetClipboardTextFn ? g.IO.GetClipboardTextFn(g.IO.ClipboardUserData) : "";
}

void GHUI::SetClipboardText(const char* text)
{
    GHUIContext& g = *GGHUI;
    if (g.IO.SetClipboardTextFn)
        g.IO.SetClipboardTextFn(g.IO.ClipboardUserData, text);
}

const char* GHUI::GetVersion()
{
    return GHUI_VERSION;
}

GHUIIO& GHUI::GetIO()
{
    GH_ASSERT(GGHUI != NULL && "No current context. Did you call GHUI::CreateContext() and GHUI::SetCurrentContext() ?");
    return GGHUI->IO;
}

// Pass this to your backend rendering function! Valid after Render() and until the next call to NewFrame()
GHDrawData* GHUI::GetDrawData()
{
    GHUIContext& g = *GGHUI;
    GHUIViewportP* viewport = g.Viewports[0];
    return viewport->DrawDataP.Valid ? &viewport->DrawDataP : NULL;
}

double GHUI::GetTime()
{
    return GGHUI->Time;
}

int GHUI::GetFrameCount()
{
    return GGHUI->FrameCount;
}

static GHDrawList* GetViewportBgFgDrawList(GHUIViewportP* viewport, size_t drawlist_no, const char* drawlist_name)
{
    // Create the draw list on demand, because they are not frequently used for all viewports
    GHUIContext& g = *GGHUI;
    GH_ASSERT(drawlist_no < GH_ARRAYSIZE(viewport->BgFgDrawLists));
    GHDrawList* draw_list = viewport->BgFgDrawLists[drawlist_no];
    if (draw_list == NULL)
    {
        draw_list = GH_NEW(GHDrawList)(&g.DrawListSharedData);
        draw_list->_OwnerName = drawlist_name;
        viewport->BgFgDrawLists[drawlist_no] = draw_list;
    }

    // Our GHDrawList system requires that there is always a command
    if (viewport->BgFgDrawListsLastFrame[drawlist_no] != g.FrameCount)
    {
        draw_list->_ResetForNewFrame();
        draw_list->PushTextureID(g.IO.Fonts->TexID);
        draw_list->PushClipRect(viewport->Pos, viewport->Pos + viewport->Size, false);
        viewport->BgFgDrawListsLastFrame[drawlist_no] = g.FrameCount;
    }
    return draw_list;
}

GHDrawList* GHUI::GetBackgroundDrawList(GHUIViewport* viewport)
{
    return GetViewportBgFgDrawList((GHUIViewportP*)viewport, 0, "##Background");
}

GHDrawList* GHUI::GetBackgroundDrawList()
{
    GHUIContext& g = *GGHUI;
    return GetBackgroundDrawList(g.Viewports[0]);
}

GHDrawList* GHUI::GetForegroundDrawList(GHUIViewport* viewport)
{
    return GetViewportBgFgDrawList((GHUIViewportP*)viewport, 1, "##Foreground");
}

GHDrawList* GHUI::GetForegroundDrawList()
{
    GHUIContext& g = *GGHUI;
    return GetForegroundDrawList(g.Viewports[0]);
}

GHDrawListSharedData* GHUI::GetDrawListSharedData()
{
    return &GGHUI->DrawListSharedData;
}

void GHUI::StartMouseMovingForm(GHUIForm* form)
{
    // Set ActiveId even if the _NoMove flag is set. Without it, dragging away from a form with _NoMove would activate hover on other forms.
    // We _also_ call this when clicking in a form empty space when io.ConfigFormsMoveFromTitleBarOnly is set, but clear g.MovingForm afterward.
    // This is because we want ActiveId to be set even when the form is not permitted to move.
    GHUIContext& g = *GGHUI;
    FocusForm(form);
    SetActiveID(form->MoveId, form);
    g.NavDisableHighlight = true;
    g.ActiveIdClickOffset = g.IO.MouseClickedPos[0] - form->RootForm->Pos;
    g.ActiveIdNoClearOnFocusLoss = true;
    SetActiveIdUsingAllKeyboardKeys();

    bool can_move_form = true;
    if ((form->Flags & GHUIFormFlags_NoMove) || (form->RootForm->Flags & GHUIFormFlags_NoMove))
        can_move_form = false;
    if (can_move_form)
        g.MovingForm = form;
}

// Handle mouse moving form
// Note: moving form with the navigation keys (Square + d-pad / CTRL+TAB + Arrows) are processed in NavUpdateForming()
// FIXME: We don't have strong guarantee that g.MovingForm stay synched with g.ActiveId == g.MovingForm->MoveId.
// This is currently enforced by the fact that BeginDragDropSource() is setting all g.ActiveIdUsingXXXX flags to inhibit navigation inputs,
// but if we should more thoroughly test cases where g.ActiveId or g.MovingForm gets changed and not the other.
void GHUI::UpdateMouseMovingFormNewFrame()
{
    GHUIContext& g = *GGHUI;
    if (g.MovingForm != NULL)
    {
        // We actually want to move the root form. g.MovingForm == form we clicked on (could be a child form).
        // We track it to preserve Focus and so that generally ActiveIdForm == MovingForm and ActiveId == MovingForm->MoveId for consistency.
        KeepAliveID(g.ActiveId);
        GH_ASSERT(g.MovingForm && g.MovingForm->RootForm);
        GHUIForm* moving_form = g.MovingForm->RootForm;
        if (g.IO.MouseDown[0] && IsMousePosValid(&g.IO.MousePos))
        {
            GHVec2 pos = g.IO.MousePos - g.ActiveIdClickOffset;
            SetFormPos(moving_form, pos, GHUICond_Always);
            FocusForm(g.MovingForm);
        }
        else
        {
            g.MovingForm = NULL;
            ClearActiveID();
        }
    }
    else
    {
        // When clicking/dragging from a form that has the _NoMove flag, we still set the ActiveId in order to prevent hovering others.
        if (g.ActiveIdForm && g.ActiveIdForm->MoveId == g.ActiveId)
        {
            KeepAliveID(g.ActiveId);
            if (!g.IO.MouseDown[0])
                ClearActiveID();
        }
    }
}

// Initiate moving form when clicking on empty space or title bar.
// Handle left-click and right-click focus.
void GHUI::UpdateMouseMovingFormEndFrame()
{
    GHUIContext& g = *GGHUI;
    if (g.ActiveId != 0 || g.HoveredId != 0)
        return;

    // Unless we just made a form/popup appear
    if (g.NavForm && g.NavForm->Appearing)
        return;

    // Click on empty space to focus form and start moving
    // (after we're done with all our widgets)
    if (g.IO.MouseClicked[0])
    {
        // Handle the edge case of a popup being closed while clicking in its empty space.
        // If we try to focus it, FocusForm() > ClosePopupsOverForm() will accidentally close any parent popups because they are not linked together any more.
        GHUIForm* root_form = g.HoveredForm ? g.HoveredForm->RootForm : NULL;
        const bool is_closed_popup = root_form && (root_form->Flags & GHUIFormFlags_Popup) && !IsPopupOpen(root_form->PopupId, GHUIPopupFlags_AnyPopupLevel);

        if (root_form != NULL && !is_closed_popup)
        {
            StartMouseMovingForm(g.HoveredForm); //-V595

            // Cancel moving if clicked outside of title bar
            if (g.IO.ConfigFormsMoveFromTitleBarOnly && !(root_form->Flags & GHUIFormFlags_NoTitleBar))
                if (!root_form->TitleBarRect().Contains(g.IO.MouseClickedPos[0]))
                    g.MovingForm = NULL;

            // Cancel moving if clicked over an item which was disabled or inhibited by popups (note that we know HoveredId == 0 already)
            if (g.HoveredIdDisabled)
                g.MovingForm = NULL;
        }
        else if (root_form == NULL && g.NavForm != NULL)
        {
            // Clicking on void disable focus
            FocusForm(NULL, GHUIFocusRequestFlags_UnlessBelowModal);
        }
    }

    // With right mouse button we close popups without changing focus based on where the mouse is aimed
    // Instead, focus will be restored to the form under the bottom-most closed popup.
    // (The left mouse button path calls FocusForm on the hovered form, which will lead NewFrame->ClosePopupsOverForm to trigger)
    if (g.IO.MouseClicked[1])
    {
        // Find the top-most form between HoveredForm and the top-most Modal Form.
        // This is where we can trim the popup stack.
        GHUIForm* modal = GetTopMostPopupModal();
        bool hovered_form_above_modal = g.HoveredForm && (modal == NULL || IsFormAbove(g.HoveredForm, modal));
        ClosePopupsOverForm(hovered_form_above_modal ? g.HoveredForm : modal, true);
    }
}

static bool IsFormActiveAndVisible(GHUIForm* form)
{
    return (form->Active) && (!form->Hidden);
}

// The reason this is exposed in ghui_internal.h is: on touch-based system that don't have hovering, we want to dispatch inputs to the right target (ghui vs ghui+app)
void GHUI::UpdateHoveredFormAndCaptureFlags()
{
    GHUIContext& g = *GGHUI;
    GHUIIO& io = g.IO;
    g.FormsHoverPadding = GHMax(g.Style.TouchExtraPadding, GHVec2(WINDOWS_HOVER_PADDING, WINDOWS_HOVER_PADDING));

    // Find the form hovered by mouse:
    // - Child forms can extend beyond the limit of their parent so we need to derive HoveredRootForm from HoveredForm.
    // - When moving a form we can skip the search, which also conveniently bypasses the fact that form->FormRectClipped is lagging as this point of the frame.
    // - We also support the moved form toggling the NoInputs flag after moving has started in order to be able to detect forms below it, which is useful for e.g. docking mechanisms.
    bool clear_hovered_forms = false;
    FindHoveredForm();

    // Modal forms prevents mouse from hovering behind them.
    GHUIForm* modal_form = GetTopMostPopupModal();
    if (modal_form && g.HoveredForm && !IsFormWithinBeginStackOf(g.HoveredForm->RootForm, modal_form))
        clear_hovered_forms = true;

    // Disabled mouse?
    if (io.ConfigFlags & GHUIConfigFlags_NoMouse)
        clear_hovered_forms = true;

    // We track click ownership. When clicked outside of a form the click is owned by the application and
    // won't report hovering nor request capture even while dragging over our forms afterward.
    const bool has_open_popup = (g.OpenPopupStack.Size > 0);
    const bool has_open_modal = (modal_form != NULL);
    int mouse_earliest_down = -1;
    bool mouse_any_down = false;
    for (int i = 0; i < GH_ARRAYSIZE(io.MouseDown); i++)
    {
        if (io.MouseClicked[i])
        {
            io.MouseDownOwned[i] = (g.HoveredForm != NULL) || has_open_popup;
            io.MouseDownOwnedUnlessPopupClose[i] = (g.HoveredForm != NULL) || has_open_modal;
        }
        mouse_any_down |= io.MouseDown[i];
        if (io.MouseDown[i])
            if (mouse_earliest_down == -1 || io.MouseClickedTime[i] < io.MouseClickedTime[mouse_earliest_down])
                mouse_earliest_down = i;
    }
    const bool mouse_avail = (mouse_earliest_down == -1) || io.MouseDownOwned[mouse_earliest_down];
    const bool mouse_avail_unless_popup_close = (mouse_earliest_down == -1) || io.MouseDownOwnedUnlessPopupClose[mouse_earliest_down];

    // If mouse was first clicked outside of GHUI bounds we also cancel out hovering.
    // FIXME: For patterns of drag and drop across OS forms, we may need to rework/remove this test (first committed 311c0ca9 on 2015/02)
    const bool mouse_dragging_extern_payload = g.DragDropActive && (g.DragDropSourceFlags & GHUIDragDropFlags_SourceExtern) != 0;
    if (!mouse_avail && !mouse_dragging_extern_payload)
        clear_hovered_forms = true;

    if (clear_hovered_forms)
        g.HoveredForm = g.HoveredFormUnderMovingForm = NULL;

    // Update io.WantCaptureMouse for the user application (true = dispatch mouse info to GHUI only, false = dispatch mouse to GHUI + underlying app)
    // Update io.WantCaptureMouseAllowPopupClose (experimental) to give a chance for app to react to popup closure with a drag
    if (g.WantCaptureMouseNextFrame != -1)
    {
        io.WantCaptureMouse = io.WantCaptureMouseUnlessPopupClose = (g.WantCaptureMouseNextFrame != 0);
    }
    else
    {
        io.WantCaptureMouse = (mouse_avail && (g.HoveredForm != NULL || mouse_any_down)) || has_open_popup;
        io.WantCaptureMouseUnlessPopupClose = (mouse_avail_unless_popup_close && (g.HoveredForm != NULL || mouse_any_down)) || has_open_modal;
    }

    // Update io.WantCaptureKeyboard for the user application (true = dispatch keyboard info to GHUI only, false = dispatch keyboard info to GHUI + underlying app)
    if (g.WantCaptureKeyboardNextFrame != -1)
        io.WantCaptureKeyboard = (g.WantCaptureKeyboardNextFrame != 0);
    else
        io.WantCaptureKeyboard = (g.ActiveId != 0) || (modal_form != NULL);
    if (io.NavActive && (io.ConfigFlags & GHUIConfigFlags_NavEnableKeyboard) && !(io.ConfigFlags & GHUIConfigFlags_NavNoCaptureKeyboard))
        io.WantCaptureKeyboard = true;

    // Update io.WantTextInput flag, this is to allow systems without a keyboard (e.g. mobile, hand-held) to show a software keyboard if possible
    io.WantTextInput = (g.WantTextInputNextFrame != -1) ? (g.WantTextInputNextFrame != 0) : false;
}

void GHUI::NewFrame()
{
    GH_ASSERT(GGHUI != NULL && "No current context. Did you call GHUI::CreateContext() and GHUI::SetCurrentContext() ?");
    GHUIContext& g = *GGHUI;

    // Remove pending delete hooks before frame start.
    // This deferred removal avoid issues of removal while iterating the hook vector
    for (int n = g.Hooks.Size - 1; n >= 0; n--)
        if (g.Hooks[n].Type == GHUIContextHookType_PendingRemoval_)
            g.Hooks.erase(&g.Hooks[n]);

    CallContextHooks(&g, GHUIContextHookType_NewFramePre);

    // Check and assert for various common IO and Configuration mistakes
    ErrorCheckNewFrameSanityChecks();

    // Load settings on first frame, save settings when modified (after a delay)
    UpdateSettings();

    g.Time += g.IO.DeltaTime;
    g.WithinFrameScope = true;
    g.FrameCount += 1;
    g.TooltipOverrideCount = 0;
    g.FormsActiveCount = 0;
    g.MenusIdSubmittedThisFrame.resize(0);

    // Calculate frame-rate for the user, as a purely luxurious feature
    g.FramerateSecPerFrameAccum += g.IO.DeltaTime - g.FramerateSecPerFrame[g.FramerateSecPerFrameIdx];
    g.FramerateSecPerFrame[g.FramerateSecPerFrameIdx] = g.IO.DeltaTime;
    g.FramerateSecPerFrameIdx = (g.FramerateSecPerFrameIdx + 1) % GH_ARRAYSIZE(g.FramerateSecPerFrame);
    g.FramerateSecPerFrameCount = GHMin(g.FramerateSecPerFrameCount + 1, GH_ARRAYSIZE(g.FramerateSecPerFrame));
    g.IO.Framerate = (g.FramerateSecPerFrameAccum > 0.0f) ? (1.0f / (g.FramerateSecPerFrameAccum / (float)g.FramerateSecPerFrameCount)) : FLT_MAX;

    // Process input queue (trickle as many events as possible), turn events into writes to IO structure
    g.InputEventsTrail.resize(0);
    UpdateInputEvents(g.IO.ConfigInputTrickleEventQueue);

    // Update viewports (after processing input queue, so io.MouseHoveredViewport is set)
    UpdateViewportsNewFrame();

    // Setup current font and draw list shared data
    g.IO.Fonts->Locked = true;
    SetCurrentFont(GetDefaultFont());
    GH_ASSERT(g.Font->IsLoaded());
    GHRect virtual_space(FLT_MAX, FLT_MAX, -FLT_MAX, -FLT_MAX);
    for (GHUIViewportP* viewport : g.Viewports)
        virtual_space.Add(viewport->GetMainRect());
    g.DrawListSharedData.ClipRectFullscreen = virtual_space.ToVec4();
    g.DrawListSharedData.CurveTessellationTol = g.Style.CurveTessellationTol;
    g.DrawListSharedData.SetCircleTessellationMaxError(g.Style.CircleTessellationMaxError);
    g.DrawListSharedData.InitialFlags = GHDrawListFlags_None;
    if (g.Style.AntiAliasedLines)
        g.DrawListSharedData.InitialFlags |= GHDrawListFlags_AntiAliasedLines;
    if (g.Style.AntiAliasedLinesUseTex && !(g.Font->ContainerAtlas->Flags & GHFontAtlasFlags_NoBakedLines))
        g.DrawListSharedData.InitialFlags |= GHDrawListFlags_AntiAliasedLinesUseTex;
    if (g.Style.AntiAliasedFill)
        g.DrawListSharedData.InitialFlags |= GHDrawListFlags_AntiAliasedFill;
    if (g.IO.BackendFlags & GHUIBackendFlags_RendererHasVtxOffset)
        g.DrawListSharedData.InitialFlags |= GHDrawListFlags_AllowVtxOffset;

    // Mark rendering data as invalid to prevent user who may have a handle on it to use it.
    for (GHUIViewportP* viewport : g.Viewports)
        viewport->DrawDataP.Valid = false;

    // Drag and drop keep the source ID alive so even if the source disappear our state is consistent
    if (g.DragDropActive && g.DragDropPayload.SourceId == g.ActiveId)
        KeepAliveID(g.DragDropPayload.SourceId);

    // Update HoveredId data
    if (!g.HoveredIdPreviousFrame)
        g.HoveredIdTimer = 0.0f;
    if (!g.HoveredIdPreviousFrame || (g.HoveredId && g.ActiveId == g.HoveredId))
        g.HoveredIdNotActiveTimer = 0.0f;
    if (g.HoveredId)
        g.HoveredIdTimer += g.IO.DeltaTime;
    if (g.HoveredId && g.ActiveId != g.HoveredId)
        g.HoveredIdNotActiveTimer += g.IO.DeltaTime;
    g.HoveredIdPreviousFrame = g.HoveredId;
    g.HoveredId = 0;
    g.HoveredIdAllowOverlap = false;
    g.HoveredIdDisabled = false;

    // Clear ActiveID if the item is not alive anymore.
    // In 1.87, the common most call to KeepAliveID() was moved from GetID() to ItemAdd().
    // As a result, custom widget using ButtonBehavior() _without_ ItemAdd() need to call KeepAliveID() themselves.
    if (g.ActiveId != 0 && g.ActiveIdIsAlive != g.ActiveId && g.ActiveIdPreviousFrame == g.ActiveId)
    {
        GHUI_DEBUG_LOG_ACTIVEID("NewFrame(): ClearActiveID() because it isn't marked alive anymore!\n");
        ClearActiveID();
    }

    // Update ActiveId data (clear reference to active widget if the widget isn't alive anymore)
    if (g.ActiveId)
        g.ActiveIdTimer += g.IO.DeltaTime;
    g.LastActiveIdTimer += g.IO.DeltaTime;
    g.ActiveIdPreviousFrame = g.ActiveId;
    g.ActiveIdPreviousFrameForm = g.ActiveIdForm;
    g.ActiveIdPreviousFrameHasBeenEditedBefore = g.ActiveIdHasBeenEditedBefore;
    g.ActiveIdIsAlive = 0;
    g.ActiveIdHasBeenEditedThisFrame = false;
    g.ActiveIdPreviousFrameIsAlive = false;
    g.ActiveIdIsJustActivated = false;
    if (g.TempInputId != 0 && g.ActiveId != g.TempInputId)
        g.TempInputId = 0;
    if (g.ActiveId == 0)
    {
        g.ActiveIdUsingNavDirMask = 0x00;
        g.ActiveIdUsingAllKeyboardKeys = false;
#ifndef GHUI_DISABLE_OBSOLETE_KEYIO
        g.ActiveIdUsingNavInputMask = 0x00;
#endif
    }

#ifndef GHUI_DISABLE_OBSOLETE_KEYIO
    if (g.ActiveId == 0)
        g.ActiveIdUsingNavInputMask = 0;
    else if (g.ActiveIdUsingNavInputMask != 0)
    {
        // If your custom widget code used:                 { g.ActiveIdUsingNavInputMask |= (1 << GHUINavInput_Cancel); }
        // Since GHUI_VERSION_NUM >= 18804 it should be:   { SetKeyOwner(GHUIKey_Escape, g.ActiveId); SetKeyOwner(GHUIKey_NavGamepadCancel, g.ActiveId); }
        if (g.ActiveIdUsingNavInputMask & (1 << GHUINavInput_Cancel))
            SetKeyOwner(GHUIKey_Escape, g.ActiveId);
        if (g.ActiveIdUsingNavInputMask & ~(1 << GHUINavInput_Cancel))
            GH_ASSERT(0); // Other values unsupported
    }
#endif

    // Record when we have been stationary as this state is preserved while over same item.
    // FIXME: The way this is expressed means user cannot alter HoverStationaryDelay during the frame to use varying values.
    // To allow this we should store HoverItemMaxStationaryTime+ID and perform the >= check in IsItemHovered() function.
    if (g.HoverItemDelayId != 0 && g.MouseStationaryTimer >= g.Style.HoverStationaryDelay)
        g.HoverItemUnlockedStationaryId = g.HoverItemDelayId;
    else if (g.HoverItemDelayId == 0)
        g.HoverItemUnlockedStationaryId = 0;
    if (g.HoveredForm != NULL && g.MouseStationaryTimer >= g.Style.HoverStationaryDelay)
        g.HoverFormUnlockedStationaryId = g.HoveredForm->ID;
    else if (g.HoveredForm == NULL)
        g.HoverFormUnlockedStationaryId = 0;

    // Update hover delay for IsItemHovered() with delays and tooltips
    g.HoverItemDelayIdPreviousFrame = g.HoverItemDelayId;
    if (g.HoverItemDelayId != 0)
    {
        g.HoverItemDelayTimer += g.IO.DeltaTime;
        g.HoverItemDelayClearTimer = 0.0f;
        g.HoverItemDelayId = 0;
    }
    else if (g.HoverItemDelayTimer > 0.0f)
    {
        // This gives a little bit of leeway before clearing the hover timer, allowing mouse to cross gaps
        // We could expose 0.25f as style.HoverClearDelay but I am not sure of the logic yet, this is particularly subtle.
        g.HoverItemDelayClearTimer += g.IO.DeltaTime;
        if (g.HoverItemDelayClearTimer >= GHMax(0.25f, g.IO.DeltaTime * 2.0f)) // ~7 frames at 30 Hz + allow for low framerate
            g.HoverItemDelayTimer = g.HoverItemDelayClearTimer = 0.0f; // May want a decaying timer, in which case need to clamp at max first, based on max of caller last requested timer.
    }

    // Drag and drop
    g.DragDropAcceptIdPrev = g.DragDropAcceptIdCurr;
    g.DragDropAcceptIdCurr = 0;
    g.DragDropAcceptIdCurrRectSurface = FLT_MAX;
    g.DragDropWithinSource = false;
    g.DragDropWithinTarget = false;
    g.DragDropHoldJustPressedId = 0;

    // Close popups on focus lost (currently wip/opt-in)
    //if (g.IO.AppFocusLost)
    //    ClosePopupsExceptModals();

    // Update keyboard input state
    UpdateKeyboardInputs();

    //GH_ASSERT(g.IO.KeyCtrl == IsKeyDown(GHUIKey_LeftCtrl) || IsKeyDown(GHUIKey_RightCtrl));
    //GH_ASSERT(g.IO.KeyShift == IsKeyDown(GHUIKey_LeftShift) || IsKeyDown(GHUIKey_RightShift));
    //GH_ASSERT(g.IO.KeyAlt == IsKeyDown(GHUIKey_LeftAlt) || IsKeyDown(GHUIKey_RightAlt));
    //GH_ASSERT(g.IO.KeySuper == IsKeyDown(GHUIKey_LeftSuper) || IsKeyDown(GHUIKey_RightSuper));

    // Update gamepad/keyboard navigation
    NavUpdate();

    // Update mouse input state
    UpdateMouseInputs();

    // Find hovered form
    // (needs to be before UpdateMouseMovingFormNewFrame so we fill g.HoveredFormUnderMovingForm on the mouse release frame)
    UpdateHoveredFormAndCaptureFlags();

    // Handle user moving form with mouse (at the beginning of the frame to avoid input lag or sheering)
    UpdateMouseMovingFormNewFrame();

    // Background darkening/whitening
    if (GetTopMostPopupModal() != NULL || (g.NavFormingTarget != NULL && g.NavFormingHighlightAlpha > 0.0f))
        g.DimBgRatio = GHMin(g.DimBgRatio + g.IO.DeltaTime * 6.0f, 1.0f);
    else
        g.DimBgRatio = GHMax(g.DimBgRatio - g.IO.DeltaTime * 10.0f, 0.0f);

    g.MouseCursor = GHUIMouseCursor_Arrow;
    g.WantCaptureMouseNextFrame = g.WantCaptureKeyboardNextFrame = g.WantTextInputNextFrame = -1;

    // Platform IME data: reset for the frame
    g.PlatformImeDataPrev = g.PlatformImeData;
    g.PlatformImeData.WantVisible = false;

    // Mouse wheel scrolling, scale
    UpdateMouseWheel();

    // Mark all forms as not visible and compact unused memory.
    GH_ASSERT(g.FormsFocusOrder.Size <= g.Forms.Size);
    const float memory_compact_start_time = (g.GcCompactAll || g.IO.ConfigMemoryCompactTimer < 0.0f) ? FLT_MAX : (float)g.Time - g.IO.ConfigMemoryCompactTimer;
    for (GHUIForm* form : g.Forms)
    {
        form->WasActive = form->Active;
        form->Active = false;
        form->WriteAccessed = false;
        form->BeginCountPreviousFrame = form->BeginCount;
        form->BeginCount = 0;

        // Garbage collect transient buffers of recently unused forms
        if (!form->WasActive && !form->MemoryCompacted && form->LastTimeActive < memory_compact_start_time)
            GcCompactTransientFormBuffers(form);
    }

    // Garbage collect transient buffers of recently unused tables
    for (int i = 0; i < g.TablesLastTimeActive.Size; i++)
        if (g.TablesLastTimeActive[i] >= 0.0f && g.TablesLastTimeActive[i] < memory_compact_start_time)
            TableGcCompactTransientBuffers(g.Tables.GetByIndex(i));
    for (GHUITableTempData& table_temp_data : g.TablesTempData)
        if (table_temp_data.LastTimeActive >= 0.0f && table_temp_data.LastTimeActive < memory_compact_start_time)
            TableGcCompactTransientBuffers(&table_temp_data);
    if (g.GcCompactAll)
        GcCompactTransientMiscBuffers();
    g.GcCompactAll = false;

    // Closing the focused form restore focus to the first active root form in descending z-order
    if (g.NavForm && !g.NavForm->WasActive)
        FocusTopMostFormUnderOne(NULL, NULL, NULL, GHUIFocusRequestFlags_RestoreFocusedChild);

    // No form should be open at the beginning of the frame.
    // But in order to allow the user to call NewFrame() multiple times without calling Render(), we are doing an explicit clear.
    g.CurrentFormStack.resize(0);
    g.BeginPopupStack.resize(0);
    g.ItemFlagsStack.resize(0);
    g.ItemFlagsStack.push_back(GHUIItemFlags_None);
    g.GroupStack.resize(0);

    // [DEBUG] Update debug features
    UpdateDebugToolItemPicker();
    UpdateDebugToolStackQueries();
    if (g.DebugLocateFrames > 0 && --g.DebugLocateFrames == 0)
        g.DebugLocateId = 0;
    if (g.DebugLogClipperAutoDisableFrames > 0 && --g.DebugLogClipperAutoDisableFrames == 0)
    {
        DebugLog("(Auto-disabled GHUIDebugLogFlags_EventClipper to avoid spamming)\n");
        g.DebugLogFlags &= ~GHUIDebugLogFlags_EventClipper;
    }

    // Create implicit/fallback form - which we will only render it if the user has added something to it.
    // We don't use "Debug" to avoid colliding with user trying to create a "Debug" form with custom flags.
    // This fallback is particularly important as it prevents GHUI:: calls from crashing.
    g.WithinFrameScopeWithImplicitForm = true;
    SetNextFormSize(GHVec2(400, 400), GHUICond_FirstUseEver);
    Begin("Debug##Default");
    GH_ASSERT(g.CurrentForm->IsFallbackForm == true);

    // [DEBUG] When io.ConfigDebugBeginReturnValue is set, we make Begin()/BeginChild() return false at different level of the form-stack,
    // allowing to validate correct Begin/End behavior in user code.
    if (g.IO.ConfigDebugBeginReturnValueLoop)
        g.DebugBeginReturnValueCullDepth = (g.DebugBeginReturnValueCullDepth == -1) ? 0 : ((g.DebugBeginReturnValueCullDepth + ((g.FrameCount % 4) == 0 ? 1 : 0)) % 10);
    else
        g.DebugBeginReturnValueCullDepth = -1;

    CallContextHooks(&g, GHUIContextHookType_NewFramePost);

    BackgroundFocused = false;
}

// FIXME: Add a more explicit sort order in the form structure.
static int GHUI_CDECL ChildFormComparer(const void* lhs, const void* rhs)
{
    const GHUIForm* const a = *(const GHUIForm* const *)lhs;
    const GHUIForm* const b = *(const GHUIForm* const *)rhs;
    if (int d = (a->Flags & GHUIFormFlags_Popup) - (b->Flags & GHUIFormFlags_Popup))
        return d;
    if (int d = (a->Flags & GHUIFormFlags_Tooltip) - (b->Flags & GHUIFormFlags_Tooltip))
        return d;
    return (a->BeginOrderWithinParent - b->BeginOrderWithinParent);
}

static void AddFormToSortBuffer(GHVector<GHUIForm*>* out_sorted_forms, GHUIForm* form)
{
    out_sorted_forms->push_back(form);
    if (form->Active)
    {
        int count = form->DC.ChildForms.Size;
        GHQsort(form->DC.ChildForms.Data, (size_t)count, sizeof(GHUIForm*), ChildFormComparer);
        for (int i = 0; i < count; i++)
        {
            GHUIForm* child = form->DC.ChildForms[i];
            if (child->Active)
                AddFormToSortBuffer(out_sorted_forms, child);
        }
    }
}

static void AddFormToDrawData(GHUIForm* form, int layer)
{
    GHUIContext& g = *GGHUI;
    GHUIViewportP* viewport = g.Viewports[0];
    g.IO.MetricsRenderForms++;
    if (form->DrawList->_Splitter._Count > 1)
        form->DrawList->ChannelsMerge(); // Merge if user forgot to merge back. Also required in Docking branch for GHUIFormFlags_DockNodeHost forms.
    GHUI::AddDrawListToDrawDataEx(&viewport->DrawDataP, viewport->DrawDataBuilder.Layers[layer], form->DrawList);
    for (GHUIForm* child : form->DC.ChildForms)
        if (IsFormActiveAndVisible(child)) // Clipped children may have been marked not active
            AddFormToDrawData(child, layer);
}

static inline int GetFormDisplayLayer(GHUIForm* form)
{
    return (form->Flags & GHUIFormFlags_Tooltip) ? 1 : 0;
}

// Layer is locked for the root form, however child forms may use a different viewport (e.g. extruding menu)
static inline void AddRootFormToDrawData(GHUIForm* form)
{
    AddFormToDrawData(form, GetFormDisplayLayer(form));
}

static void FlattenDrawDataIntoSingleLayer(GHDrawDataBuilder* builder)
{
    int n = builder->Layers[0]->Size;
    int full_size = n;
    for (int i = 1; i < GH_ARRAYSIZE(builder->Layers); i++)
        full_size += builder->Layers[i]->Size;
    builder->Layers[0]->resize(full_size);
    for (int layer_n = 1; layer_n < GH_ARRAYSIZE(builder->Layers); layer_n++)
    {
        GHVector<GHDrawList*>* layer = builder->Layers[layer_n];
        if (layer->empty())
            continue;
        memcpy(builder->Layers[0]->Data + n, layer->Data, layer->Size * sizeof(GHDrawList*));
        n += layer->Size;
        layer->resize(0);
    }
}

static void InitViewportDrawData(GHUIViewportP* viewport)
{
    GHUIIO& io = GHUI::GetIO();
    GHDrawData* draw_data = &viewport->DrawDataP;

    viewport->DrawDataBuilder.Layers[0] = &draw_data->CmdLists;
    viewport->DrawDataBuilder.Layers[1] = &viewport->DrawDataBuilder.LayerData1;
    viewport->DrawDataBuilder.Layers[0]->resize(0);
    viewport->DrawDataBuilder.Layers[1]->resize(0);

    draw_data->Valid = true;
    draw_data->CmdListsCount = 0;
    draw_data->TotalVtxCount = draw_data->TotalIdxCount = 0;
    draw_data->DisplayPos = viewport->Pos;
    draw_data->DisplaySize = viewport->Size;
    draw_data->FramebufferScale = io.DisplayFramebufferScale;
    draw_data->OwnerViewport = viewport;
}

// Push a clipping rectangle for both GHUI logic (hit-testing etc.) and low-level GHDrawList rendering.
// - When using this function it is sane to ensure that float are perfectly rounded to integer values,
//   so that e.g. (int)(max.x-min.x) in user's render produce correct result.
// - If the code here changes, may need to update code of functions like NextColumn() and PushColumnClipRect():
//   some frequently called functions which to modify both channels and clipping simultaneously tend to use the
//   more specialized SetFormClipRectBeforeSetChannel() to avoid extraneous updates of underlying GHDrawCmds.
void GHUI::PushClipRect(const GHVec2& clip_rect_min, const GHVec2& clip_rect_max, bool intersect_with_current_clip_rect)
{
    GHUIForm* form = GetCurrentForm();
    form->DrawList->PushClipRect(clip_rect_min, clip_rect_max, intersect_with_current_clip_rect);
    form->ClipRect = form->DrawList->_ClipRectStack.back();
}

void GHUI::PopClipRect()
{
    GHUIForm* form = GetCurrentForm();
    form->DrawList->PopClipRect();
    form->ClipRect = form->DrawList->_ClipRectStack.back();
}

static void GHUI::RenderDimmedBackgroundBehindForm(GHUIForm* form, GHU32 col)
{
    if ((col & GH_COL32_A_MASK) == 0)
        return;

    GHUIViewportP* viewport = (GHUIViewportP*)GetMainViewport();
    GHRect viewport_rect = viewport->GetMainRect();

    // Draw behind form by moving the draw command at the FRONT of the draw list
    {
        // We've already called AddFormToDrawData() which called DrawList->ChannelsMerge() on DockNodeHost forms,
        // and draw list have been trimmed already, hence the explicit recreation of a draw command if missing.
        // FIXME: This is creating complication, might be simpler if we could inject a drawlist in drawdata at a given position and not attempt to manipulate GHDrawCmd order.
        GHDrawList* draw_list = form->RootForm->DrawList;
        if (draw_list->CmdBuffer.Size == 0)
            draw_list->AddDrawCmd();
        draw_list->PushClipRect(viewport_rect.Min - GHVec2(1, 1), viewport_rect.Max + GHVec2(1, 1), false); // FIXME: Need to stricty ensure GHDrawCmd are not merged (ElemCount==6 checks below will verify that)
        draw_list->AddRectFilled(viewport_rect.Min, viewport_rect.Max, col);
        GHDrawCmd cmd = draw_list->CmdBuffer.back();
        GH_ASSERT(cmd.ElemCount == 6);
        draw_list->CmdBuffer.pop_back();
        draw_list->CmdBuffer.push_front(cmd);
        draw_list->AddDrawCmd(); // We need to create a command as CmdBuffer.back().IdxOffset won't be correct if we append to same command.
        draw_list->PopClipRect();
    }
}

GHUIForm* GHUI::FindBottomMostVisibleFormWithinBeginStack(GHUIForm* parent_form)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* bottom_most_visible_form = parent_form;
    for (int i = FindFormDisplayIndex(parent_form); i >= 0; i--)
    {
        GHUIForm* form = g.Forms[i];
        if (form->Flags & GHUIFormFlags_ChildForm)
            continue;
        if (!IsFormWithinBeginStackOf(form, parent_form))
            break;
        if (IsFormActiveAndVisible(form) && GetFormDisplayLayer(form) <= GetFormDisplayLayer(parent_form))
            bottom_most_visible_form = form;
    }
    return bottom_most_visible_form;
}

static void GHUI::RenderDimmedBackgrounds()
{
    GHUIContext& g = *GGHUI;
    GHUIForm* modal_form = GetTopMostAndVisiblePopupModal();
    if (g.DimBgRatio <= 0.0f && g.NavFormingHighlightAlpha <= 0.0f)
        return;
    const bool dim_bg_for_modal = (modal_form != NULL);
    const bool dim_bg_for_form_list = (g.NavFormingTargetAnim != NULL && g.NavFormingTargetAnim->Active);
    if (!dim_bg_for_modal && !dim_bg_for_form_list)
        return;

    if (dim_bg_for_modal)
    {
        // Draw dimming behind modal or a begin stack child, whichever comes first in draw order.
        GHUIForm* dim_behind_form = FindBottomMostVisibleFormWithinBeginStack(modal_form);
        RenderDimmedBackgroundBehindForm(dim_behind_form, GetColorU32(GHUICol_ModalFormDimBg, g.DimBgRatio));
    }
    else if (dim_bg_for_form_list)
    {
        // Draw dimming behind CTRL+Tab target form
        RenderDimmedBackgroundBehindForm(g.NavFormingTargetAnim, GetColorU32(GHUICol_NavFormingDimBg, g.DimBgRatio));

        // Draw border around CTRL+Tab target form
        GHUIForm* form = g.NavFormingTargetAnim;
        GHUIViewport* viewport = GetMainViewport();
        float distance = g.FontSize;
        GHRect bb = form->Rect();
        bb.Expand(distance);
        if (bb.GetWidth() >= viewport->Size.x && bb.GetHeight() >= viewport->Size.y)
            bb.Expand(-distance - 1.0f); // If a form fits the entire viewport, adjust its highlight inward
        if (form->DrawList->CmdBuffer.Size == 0)
            form->DrawList->AddDrawCmd();
        form->DrawList->PushClipRect(viewport->Pos, viewport->Pos + viewport->Size);
        form->DrawList->AddRect(bb.Min, bb.Max, GetColorU32(GHUICol_NavFormingHighlight, g.NavFormingHighlightAlpha), form->FormRounding, 0, 3.0f);
        form->DrawList->PopClipRect();
    }
}

// This is normally called by Render(). You may want to call it directly if you want to avoid calling Render() but the gain will be very minimal.
void GHUI::EndFrame()
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(g.Initialized);

    // Don't process EndFrame() multiple times.
    if (g.FrameCountEnded == g.FrameCount)
        return;
    GH_ASSERT(g.WithinFrameScope && "Forgot to call GHUI::NewFrame()?");

    CallContextHooks(&g, GHUIContextHookType_EndFramePre);

    ErrorCheckEndFrameSanityChecks();

    // Notify Platform/OS when our Input Method Editor cursor has moved (e.g. CJK inputs using Microsoft IME)
    GHUIPlatformImeData* ime_data = &g.PlatformImeData;
    if (g.IO.SetPlatformImeDataFn && memcmp(ime_data, &g.PlatformImeDataPrev, sizeof(GHUIPlatformImeData)) != 0)
    {
        GHUI_DEBUG_LOG_IO("[io] Calling io.SetPlatformImeDataFn(): WantVisible: %d, InputPos (%.2f,%.2f)\n", ime_data->WantVisible, ime_data->InputPos.x, ime_data->InputPos.y);
        GHUIViewport* viewport = GetMainViewport();
#ifndef GHUI_DISABLE_OBSOLETE_FUNCTIONS
        if (viewport->PlatformHandleRaw == NULL && g.IO.ImeFormHandle != NULL)
        {
            viewport->PlatformHandleRaw = g.IO.ImeFormHandle;
            g.IO.SetPlatformImeDataFn(viewport, ime_data);
            viewport->PlatformHandleRaw = NULL;
        }
        else
#endif
        {
            g.IO.SetPlatformImeDataFn(viewport, ime_data);
        }
    }

    // Hide implicit/fallback "Debug" form if it hasn't been used
    g.WithinFrameScopeWithImplicitForm = false;
    if (g.CurrentForm && !g.CurrentForm->WriteAccessed)
        g.CurrentForm->Active = false;
    End();

    // Update navigation: CTRL+Tab, wrap-around requests
    NavEndFrame();

    // Drag and Drop: Elapse payload (if delivered, or if source stops being submitted)
    if (g.DragDropActive)
    {
        bool is_delivered = g.DragDropPayload.Delivery;
        bool is_elapsed = (g.DragDropPayload.DataFrameCount + 1 < g.FrameCount) && ((g.DragDropSourceFlags & GHUIDragDropFlags_SourceAutoExpirePayload) || !IsMouseDown(g.DragDropMouseButton));
        if (is_delivered || is_elapsed)
            ClearDragDrop();
    }

    // Drag and Drop: Fallback for source tooltip. This is not ideal but better than nothing.
    if (g.DragDropActive && g.DragDropSourceFrameCount < g.FrameCount && !(g.DragDropSourceFlags & GHUIDragDropFlags_SourceNoPreviewTooltip))
    {
        g.DragDropWithinSource = true;
        SetTooltip("...");
        g.DragDropWithinSource = false;
    }

    // End frame
    g.WithinFrameScope = false;
    g.FrameCountEnded = g.FrameCount;

    // Initiate moving form + handle left-click and right-click focus
    UpdateMouseMovingFormEndFrame();

    // Sort the form list so that all child forms are after their parent
    // We cannot do that on FocusForm() because children may not exist yet
    g.FormsTempSortBuffer.resize(0);
    g.FormsTempSortBuffer.reserve(g.Forms.Size);
    for (GHUIForm* form : g.Forms)
    {
        if (form->Active && (form->Flags & GHUIFormFlags_ChildForm))       // if a child is active its parent will add it
            continue;
        AddFormToSortBuffer(&g.FormsTempSortBuffer, form);
    }

    // This usually assert if there is a mismatch between the GHUIFormFlags_ChildForm / ParentForm values and DC.ChildForms[] in parents, aka we've done something wrong.
    GH_ASSERT(g.Forms.Size == g.FormsTempSortBuffer.Size);
    g.Forms.swap(g.FormsTempSortBuffer);
    g.IO.MetricsActiveForms = g.FormsActiveCount;

    // Unlock font atlas
    g.IO.Fonts->Locked = false;

    // Clear Input data for next frame
    g.IO.MousePosPrev = g.IO.MousePos;
    g.IO.AppFocusLost = false;
    g.IO.MouseWheel = g.IO.MouseWheelH = 0.0f;
    g.IO.InputQueueCharacters.resize(0);

    CallContextHooks(&g, GHUIContextHookType_EndFramePost);
}

// Prepare the data for rendering so you can call GetDrawData()
// (As with anything within the GHUI:: namspace this doesn't touch your GPU or graphics API at all:
// it is the role of the GHUI_ImplXXXX_RenderDrawData() function provided by the renderer backend)
void GHUI::Render()
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(g.Initialized);

    if (g.FrameCountEnded != g.FrameCount)
        EndFrame();
    if (g.FrameCountRendered == g.FrameCount)
        return;
    g.FrameCountRendered = g.FrameCount;

    g.IO.MetricsRenderForms = 0;
    CallContextHooks(&g, GHUIContextHookType_RenderPre);

    // Draw modal/form whitening backgrounds
    RenderDimmedBackgrounds();

    // Add background GHDrawList (for each active viewport)
    for (GHUIViewportP* viewport : g.Viewports)
    {
        InitViewportDrawData(viewport);
        if (viewport->BgFgDrawLists[0] != NULL)
            AddDrawListToDrawDataEx(&viewport->DrawDataP, viewport->DrawDataBuilder.Layers[0], GetBackgroundDrawList(viewport));
    }

    // Add GHDrawList to render
    GHUIForm* forms_to_render_top_most[2];
    forms_to_render_top_most[0] = (g.NavFormingTarget && !(g.NavFormingTarget->Flags & GHUIFormFlags_NoBringToFrontOnFocus)) ? g.NavFormingTarget->RootForm : NULL;
    forms_to_render_top_most[1] = (g.NavFormingTarget ? g.NavFormingListForm : NULL);
    for (GHUIForm* form : g.Forms)
    {
        GH_MSVC_WARNING_SUPPRESS(6011); // Static Analysis false positive "warning C6011: Dereferencing NULL pointer 'form'"
        if (IsFormActiveAndVisible(form) && (form->Flags & GHUIFormFlags_ChildForm) == 0 && form != forms_to_render_top_most[0] && form != forms_to_render_top_most[1])
            AddRootFormToDrawData(form);
    }
    for (int n = 0; n < GH_ARRAYSIZE(forms_to_render_top_most); n++)
        if (forms_to_render_top_most[n] && IsFormActiveAndVisible(forms_to_render_top_most[n])) // NavFormingTarget is always temporarily displayed as the top-most form
            AddRootFormToDrawData(forms_to_render_top_most[n]);

    // Draw software mouse cursor if requested by io.MouseDrawCursor flag
    if (g.IO.MouseDrawCursor && g.MouseCursor != GHUIMouseCursor_None)
        RenderMouseCursor(g.IO.MousePos, g.Style.MouseCursorScale, g.MouseCursor, GH_COL32_WHITE, GH_COL32_BLACK, GH_COL32(0, 0, 0, 48));

    // Setup GHDrawData structures for end-user
    g.IO.MetricsRenderVertices = g.IO.MetricsRenderIndices = 0;
    for (GHUIViewportP* viewport : g.Viewports)
    {
        FlattenDrawDataIntoSingleLayer(&viewport->DrawDataBuilder);

        // Add foreground GHDrawList (for each active viewport)
        if (viewport->BgFgDrawLists[1] != NULL)
            AddDrawListToDrawDataEx(&viewport->DrawDataP, viewport->DrawDataBuilder.Layers[0], GetForegroundDrawList(viewport));

        // We call _PopUnusedDrawCmd() last thing, as RenderDimmedBackgrounds() rely on a valid command being there (especially in docking branch).
        GHDrawData* draw_data = &viewport->DrawDataP;
        GH_ASSERT(draw_data->CmdLists.Size == draw_data->CmdListsCount);
        for (GHDrawList* draw_list : draw_data->CmdLists)
            draw_list->_PopUnusedDrawCmd();

        g.IO.MetricsRenderVertices += draw_data->TotalVtxCount;
        g.IO.MetricsRenderIndices += draw_data->TotalIdxCount;
    }

    CallContextHooks(&g, GHUIContextHookType_RenderPost);
}

// Calculate text size. Text can be multi-line. Optionally ignore text after a ## marker.
// CalcTextSize("") should return GHVec2(0.0f, g.FontSize)
GHVec2 GHUI::CalcTextSize(const char* text, const char* text_end, bool hide_text_after_double_hash, float wrap_width)
{
    GHUIContext& g = *GGHUI;

    const char* text_display_end;
    if (hide_text_after_double_hash)
        text_display_end = FindRenderedTextEnd(text, text_end);      // Hide anything after a '##' string
    else
        text_display_end = text_end;

    GHFont* font = g.Font;
    const float font_size = g.FontSize;
    if (text == text_display_end)
        return GHVec2(0.0f, font_size);
    GHVec2 text_size = font->CalcTextSizeA(font_size, FLT_MAX, wrap_width, text, text_display_end, NULL);

    // Round
    // FIXME: This has been here since Dec 2015 (7b0bf230) but down the line we want this out.
    // FIXME: Investigate using ceilf or e.g.
    // - https://git.musl-libc.org/cgit/musl/tree/src/math/ceilf.c
    // - https://embarkstudios.github.io/rust-gpu/api/src/libm/math/ceilf.rs.html
    text_size.x = GH_TRUNC(text_size.x + 0.99999f);

    return text_size;
}

// Find form given position, search front-to-back
// FIXME: Note that we have an inconsequential lag here: OuterRectClipped is updated in Begin(), so forms moved programmatically
// with SetFormPos() and not SetNextFormPos() will have that rectangle lagging by a frame at the time FindHoveredForm() is
// called, aka before the next Begin(). Moving form isn't affected.
static void FindHoveredForm()
{
    GHUIContext& g = *GGHUI;

    GHUIForm* hovered_form = NULL;
    GHUIForm* hovered_form_ignoring_moving_form = NULL;
    if (g.MovingForm && !(g.MovingForm->Flags & GHUIFormFlags_NoMouseInputs))
        hovered_form = g.MovingForm;

    GHVec2 padding_regular = g.Style.TouchExtraPadding;
    GHVec2 padding_for_resize = g.IO.ConfigFormsResizeFromEdges ? g.FormsHoverPadding : padding_regular;
    for (int i = g.Forms.Size - 1; i >= 0; i--)
    {
        GHUIForm* form = g.Forms[i];
        GH_MSVC_WARNING_SUPPRESS(28182); // [Static Analyzer] Dereferencing NULL pointer.
        if (!form->Active || form->Hidden)
            continue;
        if (form->Flags & GHUIFormFlags_NoMouseInputs)
            continue;

        // Using the clipped AABB, a child form will typically be clipped by its parent (not always)
        GHVec2 hit_padding = (form->Flags & (GHUIFormFlags_NoResize | GHUIFormFlags_AlwaysAutoResize)) ? padding_regular : padding_for_resize;
        if (!form->OuterRectClipped.ContainsWithPad(g.IO.MousePos, hit_padding))
            continue;

        // Support for one rectangular hole in any given form
        // FIXME: Consider generalizing hit-testing override (with more generic data, callback, etc.) (#1512)
        if (form->HitTestHoleSize.x != 0)
        {
            GHVec2 hole_pos(form->Pos.x + (float)form->HitTestHoleOffset.x, form->Pos.y + (float)form->HitTestHoleOffset.y);
            GHVec2 hole_size((float)form->HitTestHoleSize.x, (float)form->HitTestHoleSize.y);
            if (GHRect(hole_pos, hole_pos + hole_size).Contains(g.IO.MousePos))
                continue;
        }

        if (hovered_form == NULL)
            hovered_form = form;
        GH_MSVC_WARNING_SUPPRESS(28182); // [Static Analyzer] Dereferencing NULL pointer.
        if (hovered_form_ignoring_moving_form == NULL && (!g.MovingForm || form->RootForm != g.MovingForm->RootForm))
            hovered_form_ignoring_moving_form = form;
        if (hovered_form && hovered_form_ignoring_moving_form)
            break;
    }

    g.HoveredForm = hovered_form;
    g.HoveredFormUnderMovingForm = hovered_form_ignoring_moving_form;
}

bool GHUI::IsItemActive()
{
    GHUIContext& g = *GGHUI;
    if (g.ActiveId)
        return g.ActiveId == g.LastItemData.ID;
    return false;
}

bool GHUI::IsItemActivated()
{
    GHUIContext& g = *GGHUI;
    if (g.ActiveId)
        if (g.ActiveId == g.LastItemData.ID && g.ActiveIdPreviousFrame != g.LastItemData.ID)
            return true;
    return false;
}

bool GHUI::IsItemDeactivated()
{
    GHUIContext& g = *GGHUI;
    if (g.LastItemData.StatusFlags & GHUIItemStatusFlags_HasDeactivated)
        return (g.LastItemData.StatusFlags & GHUIItemStatusFlags_Deactivated) != 0;
    return (g.ActiveIdPreviousFrame == g.LastItemData.ID && g.ActiveIdPreviousFrame != 0 && g.ActiveId != g.LastItemData.ID);
}

bool GHUI::IsItemDeactivatedAfterEdit()
{
    GHUIContext& g = *GGHUI;
    return IsItemDeactivated() && (g.ActiveIdPreviousFrameHasBeenEditedBefore || (g.ActiveId == 0 && g.ActiveIdHasBeenEditedBefore));
}

// == GetItemID() == GetFocusID()
bool GHUI::IsItemFocused()
{
    GHUIContext& g = *GGHUI;
    if (g.NavId != g.LastItemData.ID || g.NavId == 0)
        return false;
    return true;
}

// Important: this can be useful but it is NOT equivalent to the behavior of e.g.Button()!
// Most widgets have specific reactions based on mouse-up/down state, mouse position etc.
bool GHUI::IsItemClicked(GHUIMouseButton mouse_button)
{
    return IsMouseClicked(mouse_button) && IsItemHovered(GHUIHoveredFlags_None);
}

bool GHUI::IsItemToggledOpen()
{
    GHUIContext& g = *GGHUI;
    return (g.LastItemData.StatusFlags & GHUIItemStatusFlags_ToggledOpen) ? true : false;
}

bool GHUI::IsItemToggledSelection()
{
    GHUIContext& g = *GGHUI;
    return (g.LastItemData.StatusFlags & GHUIItemStatusFlags_ToggledSelection) ? true : false;
}

// IMPORTANT: If you are trying to check whether your mouse should be dispatched to GHUI or to your underlying app,
// you should not use this function! Use the 'io.WantCaptureMouse' boolean for that!
// Refer to FAQ entry "How can I tell whether to dispatch mouse/keyboard to GHUI or my application?" for details.
bool GHUI::IsAnyItemHovered()
{
    GHUIContext& g = *GGHUI;
    return g.HoveredId != 0 || g.HoveredIdPreviousFrame != 0;
}

bool GHUI::IsAnyItemActive()
{
    GHUIContext& g = *GGHUI;
    return g.ActiveId != 0;
}

bool GHUI::IsAnyItemFocused()
{
    GHUIContext& g = *GGHUI;
    return g.NavId != 0 && !g.NavDisableHighlight;
}

bool GHUI::IsItemVisible()
{
    GHUIContext& g = *GGHUI;
    return (g.LastItemData.StatusFlags & GHUIItemStatusFlags_Visible) != 0;
}

bool GHUI::IsItemEdited()
{
    GHUIContext& g = *GGHUI;
    return (g.LastItemData.StatusFlags & GHUIItemStatusFlags_Edited) != 0;
}

// Allow next item to be overlapped by subsequent items.
// This works by requiring HoveredId to match for two subsequent frames,
// so if a following items overwrite it our interactions will naturally be disabled.
void GHUI::SetNextItemAllowOverlap()
{
    GHUIContext& g = *GGHUI;
    g.NextItemData.ItemFlags |= GHUIItemFlags_AllowOverlap;
}

#ifndef GHUI_DISABLE_OBSOLETE_FUNCTIONS
// Allow last item to be overlapped by a subsequent item. Both may be activated during the same frame before the later one takes priority.
// FIXME-LEGACY: Use SetNextItemAllowOverlap() *before* your item instead.
void GHUI::SetItemAllowOverlap()
{
    GHUIContext& g = *GGHUI;
    GHUIID id = g.LastItemData.ID;
    if (g.HoveredId == id)
        g.HoveredIdAllowOverlap = true;
    if (g.ActiveId == id) // Before we made this obsolete, most calls to SetItemAllowOverlap() used to avoid this path by testing g.ActiveId != id.
        g.ActiveIdAllowOverlap = true;
}
#endif

// FIXME: It might be undesirable that this will likely disable KeyOwner-aware shortcuts systems. Consider a more fine-tuned version for the two users of this function.
void GHUI::SetActiveIdUsingAllKeyboardKeys()
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(g.ActiveId != 0);
    g.ActiveIdUsingNavDirMask = (1 << GHUIDir_COUNT) - 1;
    g.ActiveIdUsingAllKeyboardKeys = true;
    NavMoveRequestCancel();
}

GHUIID GHUI::GetItemID()
{
    GHUIContext& g = *GGHUI;
    return g.LastItemData.ID;
}

GHVec2 GHUI::GetItemRectMin()
{
    GHUIContext& g = *GGHUI;
    return g.LastItemData.Rect.Min;
}

GHVec2 GHUI::GetItemRectMax()
{
    GHUIContext& g = *GGHUI;
    return g.LastItemData.Rect.Max;
}

GHVec2 GHUI::GetItemRectSize()
{
    GHUIContext& g = *GGHUI;
    return g.LastItemData.Rect.GetSize();
}

// Prior to v1.90 2023/10/16, the BeginChild() function took a 'bool border = false' parameter instead of 'GHUIChildFlags child_flags = 0'.
// GHUIChildFlags_Border is defined as always == 1 in order to allow old code passing 'true'.
bool GHUI::BeginChild(const char* str_id, const GHVec2& size_arg, GHUIChildFlags child_flags, GHUIFormFlags form_flags)
{
    GHUIID id = GetCurrentForm()->GetID(str_id);
    return BeginChildEx(str_id, id, size_arg, child_flags, form_flags);
}

bool GHUI::BeginChild(GHUIID id, const GHVec2& size_arg, GHUIChildFlags child_flags, GHUIFormFlags form_flags)
{
    return BeginChildEx(NULL, id, size_arg, child_flags, form_flags);
}

bool GHUI::BeginChildEx(const char* name, GHUIID id, const GHVec2& size_arg, GHUIChildFlags child_flags, GHUIFormFlags form_flags)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* parent_form = g.CurrentForm;
    GH_ASSERT(id != 0);

    // Sanity check as it is likely that some user will accidentally pass GHUIFormFlags into the GHUIChildFlags argument.
    const GHUIChildFlags GHUIChildFlags_SupportedMask_ = GHUIChildFlags_Border | GHUIChildFlags_AlwaysUseFormPadding | GHUIChildFlags_ResizeX | GHUIChildFlags_ResizeY | GHUIChildFlags_AutoResizeX | GHUIChildFlags_AutoResizeY | GHUIChildFlags_AlwaysAutoResize | GHUIChildFlags_FrameStyle;
    GH_UNUSED(GHUIChildFlags_SupportedMask_);
    GH_ASSERT((child_flags & ~GHUIChildFlags_SupportedMask_) == 0 && "Illegal GHUIChildFlags value. Did you pass GHUIFormFlags values instead of GHUIChildFlags?");
    GH_ASSERT((form_flags & GHUIFormFlags_AlwaysAutoResize) == 0 && "Cannot specify GHUIFormFlags_AlwaysAutoResize for BeginChild(). Use GHUIChildFlags_AlwaysAutoResize!");
    if (child_flags & GHUIChildFlags_AlwaysAutoResize)
    {
        GH_ASSERT((child_flags & (GHUIChildFlags_ResizeX | GHUIChildFlags_ResizeY)) == 0 && "Cannot use GHUIChildFlags_ResizeX or GHUIChildFlags_ResizeY with GHUIChildFlags_AlwaysAutoResize!");
        GH_ASSERT((child_flags & (GHUIChildFlags_AutoResizeX | GHUIChildFlags_AutoResizeY)) != 0 && "Must use GHUIChildFlags_AutoResizeX or GHUIChildFlags_AutoResizeY with GHUIChildFlags_AlwaysAutoResize!");
    }
#ifndef GHUI_DISABLE_OBSOLETE_FUNCTIONS
    if (form_flags & GHUIFormFlags_AlwaysUseFormPadding)
        child_flags |= GHUIChildFlags_AlwaysUseFormPadding;
#endif
    if (child_flags & GHUIChildFlags_AutoResizeX)
        child_flags &= ~GHUIChildFlags_ResizeX;
    if (child_flags & GHUIChildFlags_AutoResizeY)
        child_flags &= ~GHUIChildFlags_ResizeY;

    // Set form flags
    form_flags |= GHUIFormFlags_ChildForm | GHUIFormFlags_NoTitleBar;
    form_flags |= (parent_form->Flags & GHUIFormFlags_NoMove); // Inherit the NoMove flag
    if (child_flags & (GHUIChildFlags_AutoResizeX | GHUIChildFlags_AutoResizeY | GHUIChildFlags_AlwaysAutoResize))
        form_flags |= GHUIFormFlags_AlwaysAutoResize;
    if ((child_flags & (GHUIChildFlags_ResizeX | GHUIChildFlags_ResizeY)) == 0)
        form_flags |= GHUIFormFlags_NoResize | GHUIFormFlags_NoSavedSettings;

    // Special framed style
    if (child_flags & GHUIChildFlags_FrameStyle)
    {
        PushStyleColor(GHUICol_ChildBg, g.Style.Colors[GHUICol_FrameBg]);
        PushStyleVar(GHUIStyleVar_ChildRounding, g.Style.FrameRounding);
        PushStyleVar(GHUIStyleVar_ChildBorderSize, g.Style.FrameBorderSize);
        PushStyleVar(GHUIStyleVar_FormPadding, g.Style.FramePadding);
        child_flags |= GHUIChildFlags_Border | GHUIChildFlags_AlwaysUseFormPadding;
        form_flags |= GHUIFormFlags_NoMove;
    }

    // Forward child flags
    g.NextFormData.Flags |= GHUINextFormDataFlags_HasChildFlags;
    g.NextFormData.ChildFlags = child_flags;

    // Forward size
    // Important: Begin() has special processing to switch condition to GHUICond_FirstUseEver for a given axis when GHUIChildFlags_ResizeXXX is set.
    // (the alternative would to store conditional flags per axis, which is possible but more code)
    const GHVec2 size_avail = GetContentRegionAvail();
    const GHVec2 size_default((child_flags & GHUIChildFlags_AutoResizeX) ? 0.0f : size_avail.x, (child_flags & GHUIChildFlags_AutoResizeY) ? 0.0f : size_avail.y);
    const GHVec2 size = CalcItemSize(size_arg, size_default.x, size_default.y);
    SetNextFormSize(size);

    // Build up name. If you need to append to a same child from multiple location in the ID stack, use BeginChild(GHUIID id) with a stable value.
    // FIXME: 2023/11/14: commented out shorted version. We had an issue with multiple ### in child form path names, which the trailing hash helped workaround.
    // e.g. "ParentName###ParentIdentifier/ChildName###ChildIdentifier" would get hashed incorrectly by GHHashStr(), trailing _%08X somehow fixes it.
    const char* temp_form_name;
    /*if (name && parent_form->IDStack.back() == parent_form->ID)
        GHFormatStringToTempBuffer(&temp_form_name, NULL, "%s/%s", parent_form->StrID, name); // May omit ID if in root of ID stack
    else*/
    if (name)
        GHFormatStringToTempBuffer(&temp_form_name, NULL, "%s/%s_%08X", parent_form->StrID, name, id);
    else
        GHFormatStringToTempBuffer(&temp_form_name, NULL, "%s/%08X", parent_form->StrID, id);

    // Set style
    const float backup_border_size = g.Style.ChildBorderSize;
    if ((child_flags & GHUIChildFlags_Border) == 0)
        g.Style.ChildBorderSize = 0.0f;

    // Begin into form
    const bool ret = Begin(temp_form_name, NULL, form_flags);

    // Restore style
    g.Style.ChildBorderSize = backup_border_size;
    if (child_flags & GHUIChildFlags_FrameStyle)
    {
        PopStyleVar(3);
        PopStyleColor();
    }

    GHUIForm* child_form = g.CurrentForm;
    child_form->ChildId = id;

    // Set the cursor to handle case where the user called SetNextFormPos()+BeginChild() manually.
    // While this is not really documented/defined, it seems that the expected thing to do.
    if (child_form->BeginCount == 1)
        parent_form->DC.CursorPos = child_form->Pos;

    // Process navigation-in immediately so NavInit can run on first frame
    // Can enter a child if (A) it has navigable items or (B) it can be scrolled.
    const GHUIID temp_id_for_activation = GHHashStr("##Child", 0, id);
    if (g.ActiveId == temp_id_for_activation)
        ClearActiveID();
    if (g.NavActivateId == id && !(form_flags & GHUIFormFlags_NavFlattened) && (child_form->DC.NavLayersActiveMask != 0 || child_form->DC.NavFormHasScrollY))
    {
        FocusForm(child_form);
        NavInitForm(child_form, false);
        SetActiveID(temp_id_for_activation, child_form); // Steal ActiveId with another arbitrary id so that key-press won't activate child item
        g.ActiveIdSource = g.NavInputSource;
    }
    return ret;
}

void GHUI::EndChild()
{
    GHUIContext& g = *GGHUI;
    GHUIForm* child_form = g.CurrentForm;

    GH_ASSERT(g.WithinEndChild == false);
    GH_ASSERT(child_form->Flags & GHUIFormFlags_ChildForm);   // Mismatched BeginChild()/EndChild() calls

    g.WithinEndChild = true;
    GHVec2 child_size = child_form->Size;
    End();
    if (child_form->BeginCount == 1)
    {
        GHUIForm* parent_form = g.CurrentForm;
        GHRect bb(parent_form->DC.CursorPos, parent_form->DC.CursorPos + child_size);
        ItemSize(child_size);
        if ((child_form->DC.NavLayersActiveMask != 0 || child_form->DC.NavFormHasScrollY) && !(child_form->Flags & GHUIFormFlags_NavFlattened))
        {
            ItemAdd(bb, child_form->ChildId);
            RenderNavHighlight(bb, child_form->ChildId);

            // When browsing a form that has no activable items (scroll only) we keep a highlight on the child (pass g.NavId to trick into always displaying)
            if (child_form->DC.NavLayersActiveMask == 0 && child_form == g.NavForm)
                RenderNavHighlight(GHRect(bb.Min - GHVec2(2, 2), bb.Max + GHVec2(2, 2)), g.NavId, GHUINavHighlightFlags_TypeThin);
        }
        else
        {
            // Not navigable into
            ItemAdd(bb, 0);

            // But when flattened we directly reach items, adjust active layer mask accordingly
            if (child_form->Flags & GHUIFormFlags_NavFlattened)
                parent_form->DC.NavLayersActiveMaskNext |= child_form->DC.NavLayersActiveMaskNext;
        }
        if (g.HoveredForm == child_form)
            g.LastItemData.StatusFlags |= GHUIItemStatusFlags_HoveredForm;
    }
    g.WithinEndChild = false;
    g.LogLinePosY = -FLT_MAX; // To enforce a carriage return
}

static void SetFormConditionAllowFlags(GHUIForm* form, GHUICond flags, bool enabled)
{
    form->SetFormPosAllowFlags       = enabled ? (form->SetFormPosAllowFlags       | flags) : (form->SetFormPosAllowFlags       & ~flags);
    form->SetFormSizeAllowFlags      = enabled ? (form->SetFormSizeAllowFlags      | flags) : (form->SetFormSizeAllowFlags      & ~flags);
    form->SetFormCollapsedAllowFlags = enabled ? (form->SetFormCollapsedAllowFlags | flags) : (form->SetFormCollapsedAllowFlags & ~flags);
}

GHUIForm* GHUI::FindFormByID(GHUIID id)
{
    GHUIContext& g = *GGHUI;
    return (GHUIForm*)g.FormsById.GetVoidPtr(id);
}

GHUIForm* GHUI::FindFormByName(const char* name)
{
    GHUIID id = GHHashStr(name);
    return FindFormByID(id);
}

static void ApplyFormSettings(GHUIForm* form, GHUIFormSettings* settings)
{
    form->Pos = GHTrunc(GHVec2(settings->Pos.x, settings->Pos.y));
    if (settings->Size.x > 0 && settings->Size.y > 0)
        form->Size = form->SizeFull = GHTrunc(GHVec2(settings->Size.x, settings->Size.y));
    form->Collapsed = settings->Collapsed;
}

static void UpdateFormInFocusOrderList(GHUIForm* form, bool just_created, GHUIFormFlags new_flags)
{
    GHUIContext& g = *GGHUI;

    const bool new_is_explicit_child = (new_flags & GHUIFormFlags_ChildForm) != 0 && ((new_flags & GHUIFormFlags_Popup) == 0 || (new_flags & GHUIFormFlags_ChildMenu) != 0);
    const bool child_flag_changed = new_is_explicit_child != form->IsExplicitChild;
    if ((just_created || child_flag_changed) && !new_is_explicit_child)
    {
        GH_ASSERT(!g.FormsFocusOrder.contains(form));
        g.FormsFocusOrder.push_back(form);
        form->FocusOrder = (short)(g.FormsFocusOrder.Size - 1);
    }
    else if (!just_created && child_flag_changed && new_is_explicit_child)
    {
        GH_ASSERT(g.FormsFocusOrder[form->FocusOrder] == form);
        for (int n = form->FocusOrder + 1; n < g.FormsFocusOrder.Size; n++)
            g.FormsFocusOrder[n]->FocusOrder--;
        g.FormsFocusOrder.erase(g.FormsFocusOrder.Data + form->FocusOrder);
        form->FocusOrder = -1;
    }
    form->IsExplicitChild = new_is_explicit_child;
}

static void InitOrLoadFormSettings(GHUIForm* form, GHUIFormSettings* settings)
{
    // Initial form state with e.g. default/arbitrary form position
    // Use SetNextFormPos() with the appropriate condition flag to change the initial position of a form.
    const GHUIViewport* main_viewport = GHUI::GetMainViewport();
    form->Pos = main_viewport->Pos + GHVec2(60, 60);
    form->Size = form->SizeFull = GHVec2(0, 0);
    form->SetFormPosAllowFlags = form->SetFormSizeAllowFlags = form->SetFormCollapsedAllowFlags = GHUICond_Always | GHUICond_Once | GHUICond_FirstUseEver | GHUICond_Appearing;

    if (settings != NULL)
    {
        SetFormConditionAllowFlags(form, GHUICond_FirstUseEver, false);
        ApplyFormSettings(form, settings);
    }
    form->DC.CursorStartPos = form->DC.CursorMaxPos = form->DC.IdealMaxPos = form->Pos; // So first call to CalcFormContentSizes() doesn't return crazy values

    if ((form->Flags & GHUIFormFlags_AlwaysAutoResize) != 0)
    {
        form->AutoFitFramesX = form->AutoFitFramesY = 2;
        form->AutoFitOnlyGrows = false;
    }
    else
    {
        if (form->Size.x <= 0.0f)
            form->AutoFitFramesX = 2;
        if (form->Size.y <= 0.0f)
            form->AutoFitFramesY = 2;
        form->AutoFitOnlyGrows = (form->AutoFitFramesX > 0) || (form->AutoFitFramesY > 0);
    }
}

static GHUIForm* CreateNewForm(const char* name, GHUIFormFlags flags)
{
    // Create form the first time
    //GHUI_DEBUG_LOG("CreateNewForm '%s', flags = 0x%08X\n", name, flags);
    GHUIContext& g = *GGHUI;
    GHUIForm* form = GH_NEW(GHUIForm)(&g, name);
    form->Flags = flags;
    g.FormsById.SetVoidPtr(form->ID, form);

    GHUIFormSettings* settings = NULL;
    if (!(flags & GHUIFormFlags_NoSavedSettings))
        if ((settings = GHUI::FindFormSettingsByForm(form)) != 0)
            form->SettingsOffset = g.SettingsForms.offset_from_ptr(settings);

    InitOrLoadFormSettings(form, settings);

    if (flags & GHUIFormFlags_NoBringToFrontOnFocus)
        g.Forms.push_front(form); // Quite slow but rare and only once
    else
        g.Forms.push_back(form);

    return form;
}

static inline GHVec2 CalcFormMinSize(GHUIForm* form)
{
    // Popups, menus and childs bypass style.FormMinSize by default, but we give then a non-zero minimum size to facilitate understanding problematic cases (e.g. empty popups)
    // FIXME: the if/else could probably be removed, "reduce artifacts" section for all forms.
    GHUIContext& g = *GGHUI;
    GHVec2 size_min;
    if (form->Flags & (GHUIFormFlags_Popup | GHUIFormFlags_ChildMenu | GHUIFormFlags_ChildForm))
    {
        size_min.x = (form->ChildFlags & GHUIChildFlags_ResizeX) ? g.Style.FormMinSize.x : 4.0f;
        size_min.y = (form->ChildFlags & GHUIChildFlags_ResizeY) ? g.Style.FormMinSize.y : 4.0f;
    }
    else
    {
        GHUIForm* form_for_height = form;
        size_min.x = ((form->Flags & GHUIFormFlags_AlwaysAutoResize) == 0) ? g.Style.FormMinSize.x : 4.0f;
        size_min.y = ((form->Flags & GHUIFormFlags_AlwaysAutoResize) == 0) ? g.Style.FormMinSize.x : 4.0f;
        size_min.y = GHMax(size_min.y, form_for_height->TitleBarHeight() + form_for_height->MenuBarHeight() + GHMax(0.0f, g.Style.FormRounding - 1.0f)); // Reduce artifacts with very small forms
    }
    return size_min;
}

static GHVec2 CalcFormSizeAfterConstraint(GHUIForm* form, const GHVec2& size_desired)
{
    GHUIContext& g = *GGHUI;
    GHVec2 new_size = size_desired;
    if (g.NextFormData.Flags & GHUINextFormDataFlags_HasSizeConstraint)
    {
        // See comments in SetNextFormSizeConstraints() for details about setting size_min an size_max.
        GHRect cr = g.NextFormData.SizeConstraintRect;
        new_size.x = (cr.Min.x >= 0 && cr.Max.x >= 0) ? GHClamp(new_size.x, cr.Min.x, cr.Max.x) : form->SizeFull.x;
        new_size.y = (cr.Min.y >= 0 && cr.Max.y >= 0) ? GHClamp(new_size.y, cr.Min.y, cr.Max.y) : form->SizeFull.y;
        if (g.NextFormData.SizeCallback)
        {
            GHUISizeCallbackData data;
            data.UserData = g.NextFormData.SizeCallbackUserData;
            data.Pos = form->Pos;
            data.CurrentSize = form->SizeFull;
            data.DesiredSize = new_size;
            g.NextFormData.SizeCallback(&data);
            new_size = data.DesiredSize;
        }
        new_size.x = GH_TRUNC(new_size.x);
        new_size.y = GH_TRUNC(new_size.y);
    }

    // Minimum size
    GHVec2 size_min = CalcFormMinSize(form);
    return GHMax(new_size, size_min);
}

static void CalcFormContentSizes(GHUIForm* form, GHVec2* content_size_current, GHVec2* content_size_ideal)
{
    bool preserve_old_content_sizes = false;
    if (form->Collapsed && form->AutoFitFramesX <= 0 && form->AutoFitFramesY <= 0)
        preserve_old_content_sizes = true;
    else if (form->Hidden && form->HiddenFramesCannotSkipItems == 0 && form->HiddenFramesCanSkipItems > 0)
        preserve_old_content_sizes = true;
    if (preserve_old_content_sizes)
    {
        *content_size_current = form->ContentSize;
        *content_size_ideal = form->ContentSizeIdeal;
        return;
    }

    content_size_current->x = (form->ContentSizeExplicit.x != 0.0f) ? form->ContentSizeExplicit.x : GH_TRUNC(form->DC.CursorMaxPos.x - form->DC.CursorStartPos.x);
    content_size_current->y = (form->ContentSizeExplicit.y != 0.0f) ? form->ContentSizeExplicit.y : GH_TRUNC(form->DC.CursorMaxPos.y - form->DC.CursorStartPos.y);
    content_size_ideal->x = (form->ContentSizeExplicit.x != 0.0f) ? form->ContentSizeExplicit.x : GH_TRUNC(GHMax(form->DC.CursorMaxPos.x, form->DC.IdealMaxPos.x) - form->DC.CursorStartPos.x);
    content_size_ideal->y = (form->ContentSizeExplicit.y != 0.0f) ? form->ContentSizeExplicit.y : GH_TRUNC(GHMax(form->DC.CursorMaxPos.y, form->DC.IdealMaxPos.y) - form->DC.CursorStartPos.y);
}

static GHVec2 CalcFormAutoFitSize(GHUIForm* form, const GHVec2& size_contents)
{
    GHUIContext& g = *GGHUI;
    GHUIStyle& style = g.Style;
    const float decoration_w_without_scrollbars = form->DecoOuterSizeX1 + form->DecoOuterSizeX2 - form->ScrollbarSizes.x;
    const float decoration_h_without_scrollbars = form->DecoOuterSizeY1 + form->DecoOuterSizeY2 - form->ScrollbarSizes.y;
    GHVec2 size_pad = form->FormPadding * 2.0f;
    GHVec2 size_desired = size_contents + size_pad + GHVec2(decoration_w_without_scrollbars, decoration_h_without_scrollbars);
    if (form->Flags & GHUIFormFlags_Tooltip)
    {
        // Tooltip always resize
        return size_desired;
    }
    else
    {
        // Maximum form size is determined by the viewport size or monitor size
        GHVec2 size_min = CalcFormMinSize(form);
        GHVec2 avail_size = GHUI::GetMainViewport()->WorkSize;
        GHVec2 size_auto_fit = GHClamp(size_desired, size_min, GHMax(size_min, avail_size - style.DisplaySafeAreaPadding * 2.0f));

        // When the form cannot fit all contents (either because of constraints, either because screen is too small),
        // we are growing the size on the other axis to compensate for expected scrollbar. FIXME: Might turn bigger than ViewportSize-FormPadding.
        GHVec2 size_auto_fit_after_constraint = CalcFormSizeAfterConstraint(form, size_auto_fit);
        bool will_have_scrollbar_x = (size_auto_fit_after_constraint.x - size_pad.x - decoration_w_without_scrollbars < size_contents.x  && !(form->Flags & GHUIFormFlags_NoScrollbar) && (form->Flags & GHUIFormFlags_HorizontalScrollbar)) || (form->Flags & GHUIFormFlags_AlwaysHorizontalScrollbar);
        bool will_have_scrollbar_y = (size_auto_fit_after_constraint.y - size_pad.y - decoration_h_without_scrollbars < size_contents.y && !(form->Flags & GHUIFormFlags_NoScrollbar)) || (form->Flags & GHUIFormFlags_AlwaysVerticalScrollbar);
        if (will_have_scrollbar_x)
            size_auto_fit.y += style.ScrollbarSize;
        if (will_have_scrollbar_y)
            size_auto_fit.x += style.ScrollbarSize;
        return size_auto_fit;
    }
}

GHVec2 GHUI::CalcFormNextAutoFitSize(GHUIForm* form)
{
    GHVec2 size_contents_current;
    GHVec2 size_contents_ideal;
    CalcFormContentSizes(form, &size_contents_current, &size_contents_ideal);
    GHVec2 size_auto_fit = CalcFormAutoFitSize(form, size_contents_ideal);
    GHVec2 size_final = CalcFormSizeAfterConstraint(form, size_auto_fit);
    return size_final;
}

static GHUICol GetFormBgColorIdx(GHUIForm* form)
{
    if (form->Flags & (GHUIFormFlags_Tooltip | GHUIFormFlags_Popup))
        return GHUICol_PopupBg;
    if (form->Flags & GHUIFormFlags_ChildForm)
        return GHUICol_ChildBg;
    return GHUICol_FormBg;
}

static void CalcResizePosSizeFromAnyCorner(GHUIForm* form, const GHVec2& corner_target, const GHVec2& corner_norm, GHVec2* out_pos, GHVec2* out_size)
{
    GHVec2 pos_min = GHLerp(corner_target, form->Pos, corner_norm);                // Expected form upper-left
    GHVec2 pos_max = GHLerp(form->Pos + form->Size, corner_target, corner_norm); // Expected form lower-right
    GHVec2 size_expected = pos_max - pos_min;
    GHVec2 size_constrained = CalcFormSizeAfterConstraint(form, size_expected);
    *out_pos = pos_min;
    if (corner_norm.x == 0.0f)
        out_pos->x -= (size_constrained.x - size_expected.x);
    if (corner_norm.y == 0.0f)
        out_pos->y -= (size_constrained.y - size_expected.y);
    *out_size = size_constrained;
}

// Data for resizing from resize grip / corner
struct GHUIResizeGripDef
{
    GHVec2  CornerPosN;
    GHVec2  InnerDir;
    int     AngleMin12, AngleMax12;
};
static const GHUIResizeGripDef resize_grip_def[4] =
{
    { GHVec2(1, 1), GHVec2(-1, -1), 0, 3 },  // Lower-right
    { GHVec2(0, 1), GHVec2(+1, -1), 3, 6 },  // Lower-left
    { GHVec2(0, 0), GHVec2(+1, +1), 6, 9 },  // Upper-left (Unused)
    { GHVec2(1, 0), GHVec2(-1, +1), 9, 12 }  // Upper-right (Unused)
};

// Data for resizing from borders
struct GHUIResizeBorderDef
{
    GHVec2  InnerDir;               // Normal toward inside
    GHVec2  SegmentN1, SegmentN2;   // End positions, normalized (0,0: upper left)
    float   OuterAngle;             // Angle toward outside
};
static const GHUIResizeBorderDef resize_border_def[4] =
{
    { GHVec2(+1, 0), GHVec2(0, 1), GHVec2(0, 0), GH_PI * 1.00f }, // Left
    { GHVec2(-1, 0), GHVec2(1, 0), GHVec2(1, 1), GH_PI * 0.00f }, // Right
    { GHVec2(0, +1), GHVec2(0, 0), GHVec2(1, 0), GH_PI * 1.50f }, // Up
    { GHVec2(0, -1), GHVec2(1, 1), GHVec2(0, 1), GH_PI * 0.50f }  // Down
};

static GHRect GetResizeBorderRect(GHUIForm* form, int border_n, float perp_padding, float thickness)
{
    GHRect rect = form->Rect();
    if (thickness == 0.0f)
        rect.Max -= GHVec2(1, 1);
    if (border_n == GHUIDir_Left)  { return GHRect(rect.Min.x - thickness,    rect.Min.y + perp_padding, rect.Min.x + thickness,    rect.Max.y - perp_padding); }
    if (border_n == GHUIDir_Right) { return GHRect(rect.Max.x - thickness,    rect.Min.y + perp_padding, rect.Max.x + thickness,    rect.Max.y - perp_padding); }
    if (border_n == GHUIDir_Up)    { return GHRect(rect.Min.x + perp_padding, rect.Min.y - thickness,    rect.Max.x - perp_padding, rect.Min.y + thickness);    }
    if (border_n == GHUIDir_Down)  { return GHRect(rect.Min.x + perp_padding, rect.Max.y - thickness,    rect.Max.x - perp_padding, rect.Max.y + thickness);    }
    GH_ASSERT(0);
    return GHRect();
}

// 0..3: corners (Lower-right, Lower-left, Unused, Unused)
GHUIID GHUI::GetFormResizeCornerID(GHUIForm* form, int n)
{
    GH_ASSERT(n >= 0 && n < 4);
    GHUIID id = form->ID;
    id = GHHashStr("#RESIZE", 0, id);
    id = GHHashData(&n, sizeof(int), id);
    return id;
}

// Borders (Left, Right, Up, Down)
GHUIID GHUI::GetFormResizeBorderID(GHUIForm* form, GHUIDir dir)
{
    GH_ASSERT(dir >= 0 && dir < 4);
    int n = (int)dir + 4;
    GHUIID id = form->ID;
    id = GHHashStr("#RESIZE", 0, id);
    id = GHHashData(&n, sizeof(int), id);
    return id;
}

// Handle resize for: Resize Grips, Borders, Gamepad
// Return true when using auto-fit (double-click on resize grip)
static int GHUI::UpdateFormManualResize(GHUIForm* form, const GHVec2& size_auto_fit, int* border_hovered, int* border_held, int resize_grip_count, GHU32 resize_grip_col[4], const GHRect& visibility_rect)
{
    GHUIContext& g = *GGHUI;
    GHUIFormFlags flags = form->Flags;

    if ((flags & GHUIFormFlags_NoResize) || (flags & GHUIFormFlags_AlwaysAutoResize) || form->AutoFitFramesX > 0 || form->AutoFitFramesY > 0)
        return false;
    if (form->WasActive == false) // Early out to avoid running this code for e.g. a hidden implicit/fallback Debug form.
        return false;

    int ret_auto_fit_mask = 0x00;
    const float grip_draw_size = GH_TRUNC(GHMax(g.FontSize * 1.35f, form->FormRounding + 1.0f + g.FontSize * 0.2f));
    const float grip_hover_inner_size = GH_TRUNC(grip_draw_size * 0.75f);
    const float grip_hover_outer_size = g.IO.ConfigFormsResizeFromEdges ? WINDOWS_HOVER_PADDING : 0.0f;

    GHRect clamp_rect = visibility_rect;
    const bool form_move_from_title_bar = g.IO.ConfigFormsMoveFromTitleBarOnly && !(form->Flags & GHUIFormFlags_NoTitleBar);
    if (form_move_from_title_bar)
        clamp_rect.Min.y -= form->TitleBarHeight();

    GHVec2 pos_target(FLT_MAX, FLT_MAX);
    GHVec2 size_target(FLT_MAX, FLT_MAX);

    // Resize grips and borders are on layer 1
    form->DC.NavLayerCurrent = GHUINavLayer_Menu;

    // Manual resize grips
    PushID("#RESIZE");
    for (int resize_grip_n = 0; resize_grip_n < resize_grip_count; resize_grip_n++)
    {
        const GHUIResizeGripDef& def = resize_grip_def[resize_grip_n];
        const GHVec2 corner = GHLerp(form->Pos, form->Pos + form->Size, def.CornerPosN);

        // Using the FlattenChilds button flag we make the resize button accessible even if we are hovering over a child form
        bool hovered, held;
        GHRect resize_rect(corner - def.InnerDir * grip_hover_outer_size, corner + def.InnerDir * grip_hover_inner_size);
        if (resize_rect.Min.x > resize_rect.Max.x) GHSwap(resize_rect.Min.x, resize_rect.Max.x);
        if (resize_rect.Min.y > resize_rect.Max.y) GHSwap(resize_rect.Min.y, resize_rect.Max.y);
        GHUIID resize_grip_id = form->GetID(resize_grip_n); // == GetFormResizeCornerID()
        ItemAdd(resize_rect, resize_grip_id, NULL, GHUIItemFlags_NoNav);
        ButtonBehavior(resize_rect, resize_grip_id, &hovered, &held, GHUIButtonFlags_FlattenChildren | GHUIButtonFlags_NoNavFocus);
        //GetForegroundDrawList(form)->AddRect(resize_rect.Min, resize_rect.Max, GH_COL32(255, 255, 0, 255));
        if (hovered || held)
            g.MouseCursor = (resize_grip_n & 1) ? GHUIMouseCursor_ResizeNESW : GHUIMouseCursor_ResizeNWSE;

        if (held && g.IO.MouseDoubleClicked[0])
        {
            // Auto-fit when double-clicking
            size_target = CalcFormSizeAfterConstraint(form, size_auto_fit);
            ret_auto_fit_mask = 0x03; // Both axises
            ClearActiveID();
        }
        else if (held)
        {
            // Resize from any of the four corners
            // We don't use an incremental MouseDelta but rather compute an absolute target size based on mouse position
            GHVec2 clamp_min = GHVec2(def.CornerPosN.x == 1.0f ? clamp_rect.Min.x : -FLT_MAX, (def.CornerPosN.y == 1.0f || (def.CornerPosN.y == 0.0f && form_move_from_title_bar)) ? clamp_rect.Min.y : -FLT_MAX);
            GHVec2 clamp_max = GHVec2(def.CornerPosN.x == 0.0f ? clamp_rect.Max.x : +FLT_MAX, def.CornerPosN.y == 0.0f ? clamp_rect.Max.y : +FLT_MAX);
            GHVec2 corner_target = g.IO.MousePos - g.ActiveIdClickOffset + GHLerp(def.InnerDir * grip_hover_outer_size, def.InnerDir * -grip_hover_inner_size, def.CornerPosN); // Corner of the form corresponding to our corner grip
            corner_target = GHClamp(corner_target, clamp_min, clamp_max);
            CalcResizePosSizeFromAnyCorner(form, corner_target, def.CornerPosN, &pos_target, &size_target);
        }

        // Only lower-left grip is visible before hovering/activating
        if (resize_grip_n == 0 || held || hovered)
            resize_grip_col[resize_grip_n] = GetColorU32(held ? GHUICol_ResizeGripActive : hovered ? GHUICol_ResizeGripHovered : GHUICol_ResizeGrip);
    }

    int resize_border_mask = 0x00;
    if (form->Flags & GHUIFormFlags_ChildForm)
        resize_border_mask |= ((form->ChildFlags & GHUIChildFlags_ResizeX) ? 0x02 : 0) | ((form->ChildFlags & GHUIChildFlags_ResizeY) ? 0x08 : 0);
    else
        resize_border_mask = g.IO.ConfigFormsResizeFromEdges ? 0x0F : 0x00;
    for (int border_n = 0; border_n < 4; border_n++)
    {
        if ((resize_border_mask & (1 << border_n)) == 0)
            continue;
        const GHUIResizeBorderDef& def = resize_border_def[border_n];
        const GHUIAxis axis = (border_n == GHUIDir_Left || border_n == GHUIDir_Right) ? GHUIAxis_X : GHUIAxis_Y;

        bool hovered, held;
        GHRect border_rect = GetResizeBorderRect(form, border_n, grip_hover_inner_size, WINDOWS_HOVER_PADDING);
        GHUIID border_id = form->GetID(border_n + 4); // == GetFormResizeBorderID()
        ItemAdd(border_rect, border_id, NULL, GHUIItemFlags_NoNav);
        ButtonBehavior(border_rect, border_id, &hovered, &held, GHUIButtonFlags_FlattenChildren | GHUIButtonFlags_NoNavFocus);
        //GetForegroundDrawList(form)->AddRect(border_rect.Min, border_rect.Max, GH_COL32(255, 255, 0, 255));
        if (hovered && g.HoveredIdTimer <= WINDOWS_RESIZE_FROM_EDGES_FEEDBACK_TIMER)
            hovered = false;
        if (hovered || held)
            g.MouseCursor = (axis == GHUIAxis_X) ? GHUIMouseCursor_ResizeEW : GHUIMouseCursor_ResizeNS;
        if (held && g.IO.MouseDoubleClicked[0])
        {
            // Double-clicking bottom or right border auto-fit on this axis
            // FIXME: Support top and right borders: rework CalcResizePosSizeFromAnyCorner() to be reusable in both cases.
            if (border_n == 1 || border_n == 3) // Right and bottom border
            {
                size_target[axis] = CalcFormSizeAfterConstraint(form, size_auto_fit)[axis];
                ret_auto_fit_mask |= (1 << axis);
                hovered = held = false; // So border doesn't show highlighted at new position
            }
            ClearActiveID();
        }
        else if (held)
        {
            // Switch to relative resizing mode when border geometry moved (e.g. resizing a child altering parent scroll), in order to avoid resizing feedback loop.
            // Currently only using relative mode on resizable child forms, as the problem to solve is more likely noticeable for them, but could apply for all forms eventually.
            // FIXME: May want to generalize this idiom at lower-level, so more widgets can use it!
            const bool just_scrolled_manually_while_resizing = (g.WheelingForm != NULL && g.WheelingFormScrolledFrame == g.FrameCount && IsFormChildOf(form, g.WheelingForm, false));
            if (g.ActiveIdIsJustActivated || just_scrolled_manually_while_resizing)
            {
                g.FormResizeBorderExpectedRect = border_rect;
                g.FormResizeRelativeMode = false;
            }
            if ((form->Flags & GHUIFormFlags_ChildForm) && memcmp(&g.FormResizeBorderExpectedRect, &border_rect, sizeof(GHRect)) != 0)
                g.FormResizeRelativeMode = true;

            const GHVec2 border_curr = (form->Pos + GHMin(def.SegmentN1, def.SegmentN2) * form->Size);
            const float border_target_rel_mode_for_axis = border_curr[axis] + g.IO.MouseDelta[axis];
            const float border_target_abs_mode_for_axis = g.IO.MousePos[axis] - g.ActiveIdClickOffset[axis] + WINDOWS_HOVER_PADDING; // Match ButtonBehavior() padding above.

            // Use absolute mode position
            GHVec2 border_target = form->Pos;
            border_target[axis] = border_target_abs_mode_for_axis;

            // Use relative mode target for child form, ignore resize when moving back toward the ideal absolute position.
            bool ignore_resize = false;
            if (g.FormResizeRelativeMode)
            {
                //GetForegroundDrawList()->AddText(GetMainViewport()->WorkPos, GH_COL32_WHITE, "Relative Mode");
                border_target[axis] = border_target_rel_mode_for_axis;
                if (g.IO.MouseDelta[axis] == 0.0f || (g.IO.MouseDelta[axis] > 0.0f) == (border_target_rel_mode_for_axis > border_target_abs_mode_for_axis))
                    ignore_resize = true;
            }

            // Clamp, apply
            GHVec2 clamp_min(border_n == GHUIDir_Right ? clamp_rect.Min.x : -FLT_MAX, border_n == GHUIDir_Down || (border_n == GHUIDir_Up && form_move_from_title_bar) ? clamp_rect.Min.y : -FLT_MAX);
            GHVec2 clamp_max(border_n == GHUIDir_Left ? clamp_rect.Max.x : +FLT_MAX, border_n == GHUIDir_Up ? clamp_rect.Max.y : +FLT_MAX);
            border_target = GHClamp(border_target, clamp_min, clamp_max);
            if (flags & GHUIFormFlags_ChildForm) // Clamp resizing of childs within parent
            {
                if ((flags & (GHUIFormFlags_HorizontalScrollbar | GHUIFormFlags_AlwaysHorizontalScrollbar)) == 0 || (flags & GHUIFormFlags_NoScrollbar))
                    border_target.x = GHClamp(border_target.x, form->ParentForm->InnerClipRect.Min.x, form->ParentForm->InnerClipRect.Max.x);
                if (flags & GHUIFormFlags_NoScrollbar)
                    border_target.y = GHClamp(border_target.y, form->ParentForm->InnerClipRect.Min.y, form->ParentForm->InnerClipRect.Max.y);
            }
            if (!ignore_resize)
                CalcResizePosSizeFromAnyCorner(form, border_target, GHMin(def.SegmentN1, def.SegmentN2), &pos_target, &size_target);
        }
        if (hovered)
            *border_hovered = border_n;
        if (held)
            *border_held = border_n;
    }
    PopID();

    // Restore nav layer
    form->DC.NavLayerCurrent = GHUINavLayer_Main;

    // Navigation resize (keyboard/gamepad)
    // FIXME: This cannot be moved to NavUpdateForming() because CalcFormSizeAfterConstraint() need to callback into user.
    // Not even sure the callback works here.
    if (g.NavFormingTarget && g.NavFormingTarget->RootForm == form)
    {
        GHVec2 nav_resize_dir;
        if (g.NavInputSource == GHUIInputSource_Keyboard && g.IO.KeyShift)
            nav_resize_dir = GetKeyMagnitude2d(GHUIKey_LeftArrow, GHUIKey_RightArrow, GHUIKey_UpArrow, GHUIKey_DownArrow);
        if (g.NavInputSource == GHUIInputSource_Gamepad)
            nav_resize_dir = GetKeyMagnitude2d(GHUIKey_GamepadDpadLeft, GHUIKey_GamepadDpadRight, GHUIKey_GamepadDpadUp, GHUIKey_GamepadDpadDown);
        if (nav_resize_dir.x != 0.0f || nav_resize_dir.y != 0.0f)
        {
            const float NAV_RESIZE_SPEED = 600.0f;
            const float resize_step = NAV_RESIZE_SPEED * g.IO.DeltaTime * GHMin(g.IO.DisplayFramebufferScale.x, g.IO.DisplayFramebufferScale.y);
            g.NavFormingAccumDeltaSize += nav_resize_dir * resize_step;
            g.NavFormingAccumDeltaSize = GHMax(g.NavFormingAccumDeltaSize, clamp_rect.Min - form->Pos - form->Size); // We need Pos+Size >= clmap_rect.Min, so Size >= clmap_rect.Min - Pos, so size_delta >= clmap_rect.Min - form->Pos - form->Size
            g.NavFormingToggleLayer = false;
            g.NavDisableMouseHover = true;
            resize_grip_col[0] = GetColorU32(GHUICol_ResizeGripActive);
            GHVec2 accum_floored = GHTrunc(g.NavFormingAccumDeltaSize);
            if (accum_floored.x != 0.0f || accum_floored.y != 0.0f)
            {
                // FIXME-NAV: Should store and accumulate into a separate size buffer to handle sizing constraints properly, right now a constraint will make us stuck.
                size_target = CalcFormSizeAfterConstraint(form, form->SizeFull + accum_floored);
                g.NavFormingAccumDeltaSize -= accum_floored;
            }
        }
    }

    // Apply back modified position/size to form
    if (size_target.x != FLT_MAX)
        form->Size.x = form->SizeFull.x = size_target.x;
    if (size_target.y != FLT_MAX)
        form->Size.y = form->SizeFull.y = size_target.y;
    if (pos_target.x != FLT_MAX)
        form->Pos.x = GHTrunc(pos_target.x);
    if (pos_target.y != FLT_MAX)
        form->Pos.y = GHTrunc(pos_target.y);
    if (size_target.x != FLT_MAX || size_target.y != FLT_MAX || pos_target.x != FLT_MAX || pos_target.y != FLT_MAX)
        MarkIniSettingsDirty(form);

    // Recalculate next expected border expected coordinates
    if (*border_held != -1)
        g.FormResizeBorderExpectedRect = GetResizeBorderRect(form, *border_held, grip_hover_inner_size, WINDOWS_HOVER_PADDING);

    return ret_auto_fit_mask;
}

static inline void ClampFormPos(GHUIForm* form, const GHRect& visibility_rect)
{
    GHUIContext& g = *GGHUI;
    GHVec2 size_for_clamping = form->Size;
    if (g.IO.ConfigFormsMoveFromTitleBarOnly && !(form->Flags & GHUIFormFlags_NoTitleBar))
        size_for_clamping.y = form->TitleBarHeight();
    form->Pos = GHClamp(form->Pos, visibility_rect.Min - size_for_clamping, visibility_rect.Max);
}

static void GHUI::RenderFormOuterBorders(GHUIForm* form)
{
    GHUIContext& g = *GGHUI;
    float rounding = form->FormRounding;
    float border_size = form->FormBorderSize;
    if (border_size > 0.0f && !(form->Flags & GHUIFormFlags_NoBackground))
        form->DrawList->AddRect(form->Pos, form->Pos + form->Size, GetColorU32(GHUICol_Border), rounding, 0, border_size);

    if (form->ResizeBorderHovered != -1 || form->ResizeBorderHeld != -1)
    {
        const int border_n = (form->ResizeBorderHeld != -1) ? form->ResizeBorderHeld : form->ResizeBorderHovered;
        const GHUIResizeBorderDef& def = resize_border_def[border_n];
        const GHRect border_r = GetResizeBorderRect(form, border_n, rounding, 0.0f);
        const GHU32 border_col = GetColorU32((form->ResizeBorderHeld != -1) ? GHUICol_SeparatorActive : GHUICol_SeparatorHovered);
        form->DrawList->PathArcTo(GHLerp(border_r.Min, border_r.Max, def.SegmentN1) + GHVec2(0.5f, 0.5f) + def.InnerDir * rounding, rounding, def.OuterAngle - GH_PI * 0.25f, def.OuterAngle);
        form->DrawList->PathArcTo(GHLerp(border_r.Min, border_r.Max, def.SegmentN2) + GHVec2(0.5f, 0.5f) + def.InnerDir * rounding, rounding, def.OuterAngle, def.OuterAngle + GH_PI * 0.25f);
        form->DrawList->PathStroke(border_col, 0, GHMax(2.0f, border_size)); // Thicker than usual
    }
    if (g.Style.FrameBorderSize > 0 && !(form->Flags & GHUIFormFlags_NoTitleBar))
    {
        float y = form->Pos.y + form->TitleBarHeight() - 1;
        form->DrawList->AddLine(GHVec2(form->Pos.x + border_size, y), GHVec2(form->Pos.x + form->Size.x - border_size, y), GetColorU32(GHUICol_Border), g.Style.FrameBorderSize);
    }
}

// Draw background and borders
// Draw and handle scrollbars
void GHUI::RenderFormDecorations(GHUIForm* form, const GHRect& title_bar_rect, bool title_bar_is_highlight, bool handle_borders_and_resize_grips, int resize_grip_count, const GHU32 resize_grip_col[4], float resize_grip_draw_size)
{
    GHUIContext& g = *GGHUI;
    GHUIStyle& style = g.Style;
    GHUIFormFlags flags = form->Flags;

    // Ensure that ScrollBar doesn't read last frame's SkipItems
    GH_ASSERT(form->BeginCount == 0);
    form->SkipItems = false;

    // Draw form + handle manual resize
    // As we highlight the title bar when want_focus is set, multiple reappearing forms will have their title bar highlighted on their reappearing frame.
    const float form_rounding = form->FormRounding;
    const float form_border_size = form->FormBorderSize;
    if (form->Collapsed)
    {
        // Title bar only
        const float backup_border_size = style.FrameBorderSize;
        g.Style.FrameBorderSize = form->FormBorderSize;
        GHU32 title_bar_col = GetColorU32((title_bar_is_highlight && !g.NavDisableHighlight) ? GHUICol_TitleBgActive : GHUICol_TitleBgCollapsed);
        RenderFrame(title_bar_rect.Min, title_bar_rect.Max, title_bar_col, true, form_rounding);
        g.Style.FrameBorderSize = backup_border_size;
    }
    else
    {
        // Form background
        if (!(flags & GHUIFormFlags_NoBackground))
        {
            GHU32 bg_col = GetColorU32(GetFormBgColorIdx(form));
            bool override_alpha = false;
            float alpha = 1.0f;
            if (g.NextFormData.Flags & GHUINextFormDataFlags_HasBgAlpha)
            {
                alpha = g.NextFormData.BgAlphaVal;
                override_alpha = true;
            }
            if (override_alpha)
                bg_col = (bg_col & ~GH_COL32_A_MASK) | (GH_F32_TO_INT8_SAT(alpha) << GH_COL32_A_SHIFT);
            form->DrawList->AddRectFilled(form->Pos + GHVec2(0, form->TitleBarHeight()), form->Pos + form->Size, bg_col, form_rounding, (flags & GHUIFormFlags_NoTitleBar) ? 0 : GHDrawFlags_RoundCornersBottom);
        }

        // Title bar
        if (!(flags & GHUIFormFlags_NoTitleBar))
        {
            GHU32 title_bar_col = GetColorU32(title_bar_is_highlight ? GHUICol_TitleBgActive : GHUICol_TitleBg);
            form->DrawList->AddRectFilled(title_bar_rect.Min, title_bar_rect.Max, title_bar_col, form_rounding, GHDrawFlags_RoundCornersTop);
        }

        // Menu bar
        if (flags & GHUIFormFlags_MenuBar)
        {
            GHRect menu_bar_rect = form->MenuBarRect();
            menu_bar_rect.ClipWith(form->Rect());  // Soft clipping, in particular child form don't have minimum size covering the menu bar so this is useful for them.
            form->DrawList->AddRectFilled(menu_bar_rect.Min + GHVec2(form_border_size, 0), menu_bar_rect.Max - GHVec2(form_border_size, 0), GetColorU32(GHUICol_MenuBarBg), (flags & GHUIFormFlags_NoTitleBar) ? form_rounding : 0.0f, GHDrawFlags_RoundCornersTop);
            if (style.FrameBorderSize > 0.0f && menu_bar_rect.Max.y < form->Pos.y + form->Size.y)
                form->DrawList->AddLine(menu_bar_rect.GetBL(), menu_bar_rect.GetBR(), GetColorU32(GHUICol_Border), style.FrameBorderSize);
        }

        // Scrollbars
        if (form->ScrollbarX)
            Scrollbar(GHUIAxis_X);
        if (form->ScrollbarY)
            Scrollbar(GHUIAxis_Y);

        // Render resize grips (after their input handling so we don't have a frame of latency)
        //if (handle_borders_and_resize_grips && !(flags & GHUIFormFlags_NoResize))
        //{
        //    for (int resize_grip_n = 0; resize_grip_n < resize_grip_count; resize_grip_n++)
        //    {
        //        const GHU32 col = resize_grip_col[resize_grip_n];
        //        if ((col & GH_COL32_A_MASK) == 0)
        //            continue;
        //        const GHUIResizeGripDef& grip = resize_grip_def[resize_grip_n];
        //        const GHVec2 corner = GHLerp(form->Pos, form->Pos + form->Size, grip.CornerPosN);
        //        form->DrawList->PathLineTo(corner + grip.InnerDir * ((resize_grip_n & 1) ? GHVec2(form_border_size, resize_grip_draw_size) : GHVec2(resize_grip_draw_size, form_border_size)));
        //        form->DrawList->PathLineTo(corner + grip.InnerDir * ((resize_grip_n & 1) ? GHVec2(resize_grip_draw_size, form_border_size) : GHVec2(form_border_size, resize_grip_draw_size)));
        //        form->DrawList->PathArcToFast(GHVec2(corner.x + grip.InnerDir.x * (form_rounding + form_border_size), corner.y + grip.InnerDir.y * (form_rounding + form_border_size)), form_rounding, grip.AngleMin12, grip.AngleMax12);
        //        form->DrawList->PathFillConvex(col);
        //    }
        //}

        // Borders
        if (handle_borders_and_resize_grips)
            RenderFormOuterBorders(form);
    }
}

// Render title text, collapse button, close button
void GHUI::RenderFormTitleBarContents(GHUIForm* form, const GHRect& title_bar_rect, const char* name, bool* p_open)
{
    GHUIContext& g = *GGHUI;
    GHUIStyle& style = g.Style;
    GHUIFormFlags flags = form->Flags;

    const bool has_close_button = (p_open != NULL);
    const bool has_collapse_button = !(flags & GHUIFormFlags_NoMinimization) && (style.FormMenuButtonPosition != GHUIDir_None);

    // Close & Collapse button are on the Menu NavLayer and don't default focus (unless there's nothing else on that layer)
    // FIXME-NAV: Might want (or not?) to set the equivalent of GHUIButtonFlags_NoNavFocus so that mouse clicks on standard title bar items don't necessarily set nav/keyboard ref?
    const GHUIItemFlags item_flags_backup = g.CurrentItemFlags;
    g.CurrentItemFlags |= GHUIItemFlags_NoNavDefaultFocus;
    form->DC.NavLayerCurrent = GHUINavLayer_Menu;

    // Layout buttons
    // FIXME: Would be nice to generalize the subtleties expressed here into reusable code.
    float pad_l = style.FramePadding.x;
    float pad_r = style.FramePadding.x;
    float button_sz = g.FontSize;
    GHVec2 close_button_pos;
    GHVec2 collapse_button_pos;
    if (has_close_button)
    {
        close_button_pos = GHVec2(title_bar_rect.Max.x - pad_r - button_sz, title_bar_rect.Min.y + style.FramePadding.y);
        pad_r += button_sz + style.ItemInnerSpacing.x;
    }
    if (has_collapse_button && style.FormMenuButtonPosition == GHUIDir_Right)
    {
        collapse_button_pos = GHVec2(title_bar_rect.Max.x - pad_r - button_sz, title_bar_rect.Min.y + style.FramePadding.y);
        pad_r += button_sz + style.ItemInnerSpacing.x;
    }
    if (has_collapse_button && style.FormMenuButtonPosition == GHUIDir_Left)
    {
        collapse_button_pos = GHVec2(title_bar_rect.Min.x + pad_l, title_bar_rect.Min.y + style.FramePadding.y);
        pad_l += button_sz + style.ItemInnerSpacing.x;
    }

    // Collapse button (submitting first so it gets priority when choosing a navigation init fallback)
    if (has_collapse_button)
        if (CollapseButton(form->GetID("#COLLAPSE"), collapse_button_pos))
            form->WantCollapseToggle = true; // Defer actual collapsing to next frame as we are too far in the Begin() function

    // Close button
    if (has_close_button)
        if (CloseButton(form->GetID("#CLOSE"), close_button_pos))
            *p_open = false;

    form->DC.NavLayerCurrent = GHUINavLayer_Main;
    g.CurrentItemFlags = item_flags_backup;

    // Title bar text (with: horizontal alignment, avoiding collapse/close button, optional "unsaved document" marker)
    // FIXME: Refactor text alignment facilities along with RenderText helpers, this is WAY too much messy code..
    const float marker_size_x = (flags & GHUIFormFlags_UnsavedDocument) ? button_sz * 0.80f : 0.0f;
    const GHVec2 text_size = CalcTextSize(name, NULL, true) + GHVec2(marker_size_x, 0.0f);

    // As a nice touch we try to ensure that centered title text doesn't get affected by visibility of Close/Collapse button,
    // while uncentered title text will still reach edges correctly.
    if (pad_l > style.FramePadding.x)
        pad_l += g.Style.ItemInnerSpacing.x;
    if (pad_r > style.FramePadding.x)
        pad_r += g.Style.ItemInnerSpacing.x;
    if (style.FormTitleAlign.x > 0.0f && style.FormTitleAlign.x < 1.0f)
    {
        float centerness = GHSaturate(1.0f - GHFabs(style.FormTitleAlign.x - 0.5f) * 2.0f); // 0.0f on either edges, 1.0f on center
        float pad_extend = GHMin(GHMax(pad_l, pad_r), title_bar_rect.GetWidth() - pad_l - pad_r - text_size.x);
        pad_l = GHMax(pad_l, pad_extend * centerness);
        pad_r = GHMax(pad_r, pad_extend * centerness);
    }

    GHRect layout_r(title_bar_rect.Min.x + pad_l, title_bar_rect.Min.y, title_bar_rect.Max.x - pad_r, title_bar_rect.Max.y);
    GHRect clip_r(layout_r.Min.x, layout_r.Min.y, GHMin(layout_r.Max.x + g.Style.ItemInnerSpacing.x, title_bar_rect.Max.x), layout_r.Max.y);
    if (flags & GHUIFormFlags_UnsavedDocument)
    {
        GHVec2 marker_pos;
        marker_pos.x = GHClamp(layout_r.Min.x + (layout_r.GetWidth() - text_size.x) * style.FormTitleAlign.x + text_size.x, layout_r.Min.x, layout_r.Max.x);
        marker_pos.y = (layout_r.Min.y + layout_r.Max.y) * 0.5f;
        if (marker_pos.x > layout_r.Min.x)
        {
            RenderBullet(form->DrawList, marker_pos, GetColorU32(GHUICol_Text));
            clip_r.Max.x = GHMin(clip_r.Max.x, marker_pos.x - (int)(marker_size_x * 0.5f));
        }
    }
    //if (g.IO.KeyShift) form->DrawList->AddRect(layout_r.Min, layout_r.Max, GH_COL32(255, 128, 0, 255)); // [DEBUG]
    //if (g.IO.KeyCtrl) form->DrawList->AddRect(clip_r.Min, clip_r.Max, GH_COL32(255, 128, 0, 255)); // [DEBUG]
    RenderTextClipped(layout_r.Min, layout_r.Max, name, NULL, &text_size, style.FormTitleAlign, &clip_r);
}

void GHUI::UpdateFormParentAndRootLinks(GHUIForm* form, GHUIFormFlags flags, GHUIForm* parent_form)
{
    form->ParentForm = parent_form;
    form->RootForm = form->RootFormPopupTree = form->RootFormForTitleBarHighlight = form->RootFormForNav = form;
    if (parent_form && (flags & GHUIFormFlags_ChildForm) && !(flags & GHUIFormFlags_Tooltip))
        form->RootForm = parent_form->RootForm;
    if (parent_form && (flags & GHUIFormFlags_Popup))
        form->RootFormPopupTree = parent_form->RootFormPopupTree;
    if (parent_form && !(flags & GHUIFormFlags_Modal) && (flags & (GHUIFormFlags_ChildForm | GHUIFormFlags_Popup)))
        form->RootFormForTitleBarHighlight = parent_form->RootFormForTitleBarHighlight;
    while (form->RootFormForNav->Flags & GHUIFormFlags_NavFlattened)
    {
        GH_ASSERT(form->RootFormForNav->ParentForm != NULL);
        form->RootFormForNav = form->RootFormForNav->ParentForm;
    }
}

// When a modal popup is open, newly created forms that want focus (i.e. are not popups and do not specify GHUIFormFlags_NoFocusOnAppearing)
// should be positioned behind that modal form, unless the form was created inside the modal begin-stack.
// In case of multiple stacked modals newly created form honors begin stack order and does not go below its own modal parent.
// - FormA            // FindBlockingModal() returns Modal1
//   - FormB          //                  .. returns Modal1
//   - Modal1           //                  .. returns Modal2
//      - FormC       //                  .. returns Modal2
//          - FormD   //                  .. returns Modal2
//          - Modal2    //                  .. returns Modal2
//            - FormE //                  .. returns NULL
// Notes:
// - FindBlockingModal(NULL) == NULL is generally equivalent to GetTopMostPopupModal() == NULL.
//   Only difference is here we check for ->Active/WasActive but it may be unecessary.
GHUIForm* GHUI::FindBlockingModal(GHUIForm* form)
{
    GHUIContext& g = *GGHUI;
    if (g.OpenPopupStack.Size <= 0)
        return NULL;

    // Find a modal that has common parent with specified form. Specified form should be positioned behind that modal.
    for (GHUIPopupData& popup_data : g.OpenPopupStack)
    {
        GHUIForm* popup_form = popup_data.Form;
        if (popup_form == NULL || !(popup_form->Flags & GHUIFormFlags_Modal))
            continue;
        if (!popup_form->Active && !popup_form->WasActive)      // Check WasActive, because this code may run before popup renders on current frame, also check Active to handle newly created forms.
            continue;
        if (form == NULL)                                         // FindBlockingModal(NULL) test for if FocusForm(NULL) is naturally possible via a mouse click.
            return popup_form;
        if (IsFormWithinBeginStackOf(form, popup_form))       // Form may be over modal
            continue;
        return popup_form;                                        // Place form right below first block modal
    }
    return NULL;
}

bool GHUI::Begin(const char* name, bool* p_open, GHUIFormFlags flags){
    return GHUI::Begin(name, name, p_open, flags);
}

// Push a new GHUI form to add widgets to.
// - A default form called "Debug" is automatically stacked at the beginning of every frame so you can use widgets without explicitly calling a Begin/End pair.
// - Begin/End can be called multiple times during the frame with the same form name to append content.
// - The form name is used as a unique identifier to preserve form information across frames (and save rudimentary information to the .ini file).
//   You can use the "##" or "###" markers to use the same label with different id, or same id with different label. See documentation at the top of this file.
// - Return false when form is collapsed, so you can early out in your code. You always need to call GHUI::End() even if false is returned.
// - Passing 'bool* p_open' displays a Close button on the upper-right corner of the form, the pointed value will be set to false when the button is pressed.
bool GHUI::Begin(const char* name, const char* id, bool* p_open, GHUIFormFlags flags)
{
    GHUIContext& g = *GGHUI;
    const GHUIStyle& style = g.Style;
    GH_ASSERT(name != NULL && name[0] != '\0');     // Form name required
    GH_ASSERT(g.WithinFrameScope);                  // Forgot to call GHUI::NewFrame()
    GH_ASSERT(g.FrameCountEnded != g.FrameCount);   // Called GHUI::Render() or GHUI::EndFrame() and haven't called GHUI::NewFrame() again yet

    // Find or create
    GHUIForm* form = FindFormByName(id);
    const bool form_just_created = (form == NULL);
    if (form_just_created)
        form = CreateNewForm(id, flags);

    // Automatically disable manual moving/resizing when NoInputs is set
    if ((flags & GHUIFormFlags_NoInputs) == GHUIFormFlags_NoInputs)
        flags |= GHUIFormFlags_NoMove | GHUIFormFlags_NoResize;

    if (flags & GHUIFormFlags_NavFlattened)
        GH_ASSERT(flags & GHUIFormFlags_ChildForm);

    const int current_frame = g.FrameCount;
    const bool first_begin_of_the_frame = (form->LastFrameActive != current_frame);
    form->IsFallbackForm = (g.CurrentFormStack.Size == 0 && g.WithinFrameScopeWithImplicitForm);

    // Update the Appearing flag
    bool form_just_activated_by_user = (form->LastFrameActive < current_frame - 1);   // Not using !WasActive because the implicit "Debug" form would always toggle off->on
    if (flags & GHUIFormFlags_Popup)
    {
        GHUIPopupData& popup_ref = g.OpenPopupStack[g.BeginPopupStack.Size];
        form_just_activated_by_user |= (form->PopupId != popup_ref.PopupId); // We recycle popups so treat form as activated if popup id changed
        form_just_activated_by_user |= (form != popup_ref.Form);
    }
    form->Appearing = form_just_activated_by_user;
    if (form->Appearing)
        SetFormConditionAllowFlags(form, GHUICond_Appearing, true);

    // Update Flags, LastFrameActive, BeginOrderXXX fields
    if (first_begin_of_the_frame)
    {
        UpdateFormInFocusOrderList(form, form_just_created, flags);
        form->Flags = (GHUIFormFlags)flags;
        form->ChildFlags = (g.NextFormData.Flags & GHUINextFormDataFlags_HasChildFlags) ? g.NextFormData.ChildFlags : 0;
        form->LastFrameActive = current_frame;
        form->LastTimeActive = (float)g.Time;
        form->BeginOrderWithinParent = 0;
        form->BeginOrderWithinContext = (short)(g.FormsActiveCount++);
    }
    else
    {
        flags = form->Flags;
    }

    // Parent form is latched only on the first call to Begin() of the frame, so further append-calls can be done from a different form stack
    GHUIForm* parent_form_in_stack = g.CurrentFormStack.empty() ? NULL : g.CurrentFormStack.back().Form;
    GHUIForm* parent_form = first_begin_of_the_frame ? ((flags & (GHUIFormFlags_ChildForm | GHUIFormFlags_Popup)) ? parent_form_in_stack : NULL) : form->ParentForm;
    GH_ASSERT(parent_form != NULL || !(flags & GHUIFormFlags_ChildForm));

    // We allow form memory to be compacted so recreate the base stack when needed.
    if (form->IDStack.Size == 0)
        form->IDStack.push_back(form->ID);

    // Add to stack
    g.CurrentForm = form;
    GHUIFormStackData form_stack_data;
    form_stack_data.Form = form;
    form_stack_data.ParentLastItemDataBackup = g.LastItemData;
    form_stack_data.StackSizesOnBegin.SetToContextState(&g);
    g.CurrentFormStack.push_back(form_stack_data);
    if (flags & GHUIFormFlags_ChildMenu)
        g.BeginMenuCount++;

    // Update ->RootForm and others pointers (before any possible call to FocusForm)
    if (first_begin_of_the_frame)
    {
        UpdateFormParentAndRootLinks(form, flags, parent_form);
        form->ParentFormInBeginStack = parent_form_in_stack;
    }

    // Add to focus scope stack
    // We intentionally set g.CurrentForm to NULL to prevent usage until when the viewport is set, then will call SetCurrentForm()
    PushFocusScope(form->ID);
    form->NavRootFocusScopeId = g.CurrentFocusScopeId;
    g.CurrentForm = NULL;

    // Add to popup stack
    if (flags & GHUIFormFlags_Popup)
    {
        GHUIPopupData& popup_ref = g.OpenPopupStack[g.BeginPopupStack.Size];
        popup_ref.Form = form;
        popup_ref.ParentNavLayer = parent_form_in_stack->DC.NavLayerCurrent;
        g.BeginPopupStack.push_back(popup_ref);
        form->PopupId = popup_ref.PopupId;
    }

    // Process SetNextForm***() calls
    // (FIXME: Consider splitting the HasXXX flags into X/Y components
    bool form_pos_set_by_api = false;
    bool form_size_x_set_by_api = false, form_size_y_set_by_api = false;
    if (g.NextFormData.Flags & GHUINextFormDataFlags_HasPos)
    {
        form_pos_set_by_api = (form->SetFormPosAllowFlags & g.NextFormData.PosCond) != 0;
        if (form_pos_set_by_api && GHLengthSqr(g.NextFormData.PosPivotVal) > 0.00001f)
        {
            // May be processed on the next frame if this is our first frame and we are measuring size
            // FIXME: Look into removing the branch so everything can go through this same code path for consistency.
            form->SetFormPosVal = g.NextFormData.PosVal;
            form->SetFormPosPivot = g.NextFormData.PosPivotVal;
            form->SetFormPosAllowFlags &= ~(GHUICond_Once | GHUICond_FirstUseEver | GHUICond_Appearing);
        }
        else
        {
            SetFormPos(form, g.NextFormData.PosVal, g.NextFormData.PosCond);
        }
    }
    if (g.NextFormData.Flags & GHUINextFormDataFlags_HasSize)
    {
        form_size_x_set_by_api = (form->SetFormSizeAllowFlags & g.NextFormData.SizeCond) != 0 && (g.NextFormData.SizeVal.x > 0.0f);
        form_size_y_set_by_api = (form->SetFormSizeAllowFlags & g.NextFormData.SizeCond) != 0 && (g.NextFormData.SizeVal.y > 0.0f);
        if ((form->ChildFlags & GHUIChildFlags_ResizeX) && (form->SetFormSizeAllowFlags & GHUICond_FirstUseEver) == 0) // Axis-specific conditions for BeginChild()
            g.NextFormData.SizeVal.x = form->SizeFull.x;
        if ((form->ChildFlags & GHUIChildFlags_ResizeY) && (form->SetFormSizeAllowFlags & GHUICond_FirstUseEver) == 0)
            g.NextFormData.SizeVal.y = form->SizeFull.y;
        SetFormSize(form, g.NextFormData.SizeVal, g.NextFormData.SizeCond);
    }
    if (g.NextFormData.Flags & GHUINextFormDataFlags_HasScroll)
    {
        if (g.NextFormData.ScrollVal.x >= 0.0f)
        {
            form->ScrollTarget.x = g.NextFormData.ScrollVal.x;
            form->ScrollTargetCenterRatio.x = 0.0f;
        }
        if (g.NextFormData.ScrollVal.y >= 0.0f)
        {
            form->ScrollTarget.y = g.NextFormData.ScrollVal.y;
            form->ScrollTargetCenterRatio.y = 0.0f;
        }
    }
    if (g.NextFormData.Flags & GHUINextFormDataFlags_HasContentSize)
        form->ContentSizeExplicit = g.NextFormData.ContentSizeVal;
    else if (first_begin_of_the_frame)
        form->ContentSizeExplicit = GHVec2(0.0f, 0.0f);
    if (g.NextFormData.Flags & GHUINextFormDataFlags_HasCollapsed)
        SetFormCollapsed(form, g.NextFormData.CollapsedVal, g.NextFormData.CollapsedCond);
    if (g.NextFormData.Flags & GHUINextFormDataFlags_HasFocus)
        FocusForm(form);
    if (form->Appearing)
        SetFormConditionAllowFlags(form, GHUICond_Appearing, false);

    // When reusing form again multiple times a frame, just append content (don't need to setup again)
    if (first_begin_of_the_frame)
    {
        // Initialize
        const bool form_is_child_tooltip = (flags & GHUIFormFlags_ChildForm) && (flags & GHUIFormFlags_Tooltip); // FIXME-WIP: Undocumented behavior of Child+Tooltip for pinned tooltip (#1345)
        const bool form_just_appearing_after_hidden_for_resize = (form->HiddenFramesCannotSkipItems > 0);
        form->Active = true;
        form->HasCloseButton = (p_open != NULL);
        form->ClipRect = GHVec4(-FLT_MAX, -FLT_MAX, +FLT_MAX, +FLT_MAX);
        form->IDStack.resize(1);
        form->DrawList->_ResetForNewFrame();
        form->DC.CurrentTableIdx = -1;

        // Restore buffer capacity when woken from a compacted state, to avoid
        if (form->MemoryCompacted)
            GcAwakeTransientFormBuffers(form);

        // Update stored form name when it changes (which can _only_ happen with the "###" operator, so the ID would stay unchanged).
        // The title bar always display the 'name' parameter, so we only update the string storage if it needs to be visible to the end-user elsewhere.
        bool form_title_visible_elsewhere = false;
        if (g.NavFormingListForm != NULL && (form->Flags & GHUIFormFlags_NoNavFocus) == 0)   // Form titles visible when using CTRL+TAB
            form_title_visible_elsewhere = true;
        if (form_title_visible_elsewhere && !form_just_created && strcmp(id, form->StrID) != 0)
        {
            size_t buf_len = (size_t)form->StrIDBufLen;
            form->StrID = GHStrdupcpy(form->StrID, &buf_len, id);
            form->StrIDBufLen = (int)buf_len;
        }
        size_t buf_len = (size_t)form->NameBufLen;
            form->Name = GHStrdupcpy(form->Name, &buf_len, name);
            form->NameBufLen = (int)buf_len;

        // UPDATE CONTENTS SIZE, UPDATE HIDDEN STATUS

        // Update contents size from last frame for auto-fitting (or use explicit size)
        CalcFormContentSizes(form, &form->ContentSize, &form->ContentSizeIdeal);
        if (form->HiddenFramesCanSkipItems > 0)
            form->HiddenFramesCanSkipItems--;
        if (form->HiddenFramesCannotSkipItems > 0)
            form->HiddenFramesCannotSkipItems--;
        if (form->HiddenFramesForRenderOnly > 0)
            form->HiddenFramesForRenderOnly--;

        // Hide new forms for one frame until they calculate their size
        if (form_just_created && (!form_size_x_set_by_api || !form_size_y_set_by_api))
            form->HiddenFramesCannotSkipItems = 1;

        // Hide popup/tooltip form when re-opening while we measure size (because we recycle the forms)
        // We reset Size/ContentSize for reappearing popups/tooltips early in this function, so further code won't be tempted to use the old size.
        if (form_just_activated_by_user && (flags & (GHUIFormFlags_Popup | GHUIFormFlags_Tooltip)) != 0)
        {
            form->HiddenFramesCannotSkipItems = 1;
            if (flags & GHUIFormFlags_AlwaysAutoResize)
            {
                if (!form_size_x_set_by_api)
                    form->Size.x = form->SizeFull.x = 0.f;
                if (!form_size_y_set_by_api)
                    form->Size.y = form->SizeFull.y = 0.f;
                form->ContentSize = form->ContentSizeIdeal = GHVec2(0.f, 0.f);
            }
        }

        // SELECT VIEWPORT
        // FIXME-VIEWPORT: In the docking/viewport branch, this is the point where we select the current viewport (which may affect the style)

        GHUIViewportP* viewport = (GHUIViewportP*)(void*)GetMainViewport();
        SetFormViewport(form, viewport);
        SetCurrentForm(form);

        // Wii U rendering bug fix
        GHDrawList* drawList = form->DrawList;
        drawList->AddRectFilled(GHVec2(0.0f, 0.0f), GetIO().DisplaySize, GH_COL32(0, 0, 0, 0));
        drawList = GetForegroundDrawList();
        drawList->AddRectFilled(GHVec2(0.0f, 0.0f), GetIO().DisplaySize, GH_COL32(0, 0, 0, 0));

        // LOCK BORDER SIZE AND PADDING FOR THE FRAME (so that altering them doesn't cause inconsistencies)

        if (flags & GHUIFormFlags_ChildForm)
            form->FormBorderSize = style.ChildBorderSize;
        else
            form->FormBorderSize = ((flags & (GHUIFormFlags_Popup | GHUIFormFlags_Tooltip)) && !(flags & GHUIFormFlags_Modal)) ? style.PopupBorderSize : style.FormBorderSize;
        form->FormPadding = style.FormPadding;
        if ((flags & GHUIFormFlags_ChildForm) && !(flags & GHUIFormFlags_Popup) && !(form->ChildFlags & GHUIChildFlags_AlwaysUseFormPadding) && form->FormBorderSize == 0.0f)
            form->FormPadding = GHVec2(0.0f, (flags & GHUIFormFlags_MenuBar) ? style.FormPadding.y : 0.0f);

        // Lock menu offset so size calculation can use it as menu-bar forms need a minimum size.
        form->DC.MenuBarOffset.x = GHMax(GHMax(form->FormPadding.x, style.ItemSpacing.x), g.NextFormData.MenuBarOffsetMinVal.x);
        form->DC.MenuBarOffset.y = g.NextFormData.MenuBarOffsetMinVal.y;

        bool use_current_size_for_scrollbar_x = form_just_created;
        bool use_current_size_for_scrollbar_y = form_just_created;

        // Collapse form by double-clicking on title bar
        // At this point we don't have a clipping rectangle setup yet, so we can use the title bar area for hit detection and drawing
        if (!(flags & GHUIFormFlags_NoTitleBar) && !(flags & GHUIFormFlags_NoMinimization))
        {
            // We don't use a regular button+id to test for double-click on title bar (mostly due to legacy reason, could be fixed), so verify that we don't have items over the title bar.
            GHRect title_bar_rect = form->TitleBarRect();
            if (g.HoveredForm == form && g.HoveredId == 0 && g.HoveredIdPreviousFrame == 0 && IsMouseHoveringRect(title_bar_rect.Min, title_bar_rect.Max) && g.IO.MouseClickedCount[0] == 2)
                form->WantCollapseToggle = true;
            if (form->WantCollapseToggle)
            {
                form->Collapsed = !form->Collapsed;
                if (!form->Collapsed)
                    use_current_size_for_scrollbar_y = true;
                MarkIniSettingsDirty(form);
            }
        }
        else
        {
            form->Collapsed = false;
        }
        form->WantCollapseToggle = false;

        // SIZE

        // Outer Decoration Sizes
        // (we need to clear ScrollbarSize immediatly as CalcFormAutoFitSize() needs it and can be called from other locations).
        const GHVec2 scrollbar_sizes_from_last_frame = form->ScrollbarSizes;
        form->DecoOuterSizeX1 = 0.0f;
        form->DecoOuterSizeX2 = 0.0f;
        form->DecoOuterSizeY1 = form->TitleBarHeight() + form->MenuBarHeight();
        form->DecoOuterSizeY2 = 0.0f;
        form->ScrollbarSizes = GHVec2(0.0f, 0.0f);

        // Calculate auto-fit size, handle automatic resize
        const GHVec2 size_auto_fit = CalcFormAutoFitSize(form, form->ContentSizeIdeal);
        if ((flags & GHUIFormFlags_AlwaysAutoResize) && !form->Collapsed)
        {
            // Using SetNextFormSize() overrides GHUIFormFlags_AlwaysAutoResize, so it can be used on tooltips/popups, etc.
            if (!form_size_x_set_by_api)
            {
                form->SizeFull.x = size_auto_fit.x;
                use_current_size_for_scrollbar_x = true;
            }
            if (!form_size_y_set_by_api)
            {
                form->SizeFull.y = size_auto_fit.y;
                use_current_size_for_scrollbar_y = true;
            }
        }
        else if (form->AutoFitFramesX > 0 || form->AutoFitFramesY > 0)
        {
            // Auto-fit may only grow form during the first few frames
            // We still process initial auto-fit on collapsed forms to get a form width, but otherwise don't honor GHUIFormFlags_AlwaysAutoResize when collapsed.
            if (!form_size_x_set_by_api && form->AutoFitFramesX > 0)
            {
                form->SizeFull.x = form->AutoFitOnlyGrows ? GHMax(form->SizeFull.x, size_auto_fit.x) : size_auto_fit.x;
                use_current_size_for_scrollbar_x = true;
            }
            if (!form_size_y_set_by_api && form->AutoFitFramesY > 0)
            {
                form->SizeFull.y = form->AutoFitOnlyGrows ? GHMax(form->SizeFull.y, size_auto_fit.y) : size_auto_fit.y;
                use_current_size_for_scrollbar_y = true;
            }
            if (!form->Collapsed)
                MarkIniSettingsDirty(form);
        }

        // Apply minimum/maximum form size constraints and final size
        form->SizeFull = CalcFormSizeAfterConstraint(form, form->SizeFull);
        form->Size = form->Collapsed && !(flags & GHUIFormFlags_ChildForm) ? form->TitleBarRect().GetSize() : form->SizeFull;

        // POSITION

        // Popup latch its initial position, will position itself when it appears next frame
        if (form_just_activated_by_user)
        {
            form->AutoPosLastDirection = GHUIDir_None;
            if ((flags & GHUIFormFlags_Popup) != 0 && !(flags & GHUIFormFlags_Modal) && !form_pos_set_by_api) // FIXME: BeginPopup() could use SetNextFormPos()
                form->Pos = g.BeginPopupStack.back().OpenPopupPos;
        }

        // Position child form
        if (flags & GHUIFormFlags_ChildForm)
        {
            GH_ASSERT(parent_form && parent_form->Active);
            form->BeginOrderWithinParent = (short)parent_form->DC.ChildForms.Size;
            parent_form->DC.ChildForms.push_back(form);
            if (!(flags & GHUIFormFlags_Popup) && !form_pos_set_by_api && !form_is_child_tooltip)
                form->Pos = parent_form->DC.CursorPos;
        }

        const bool form_pos_with_pivot = (form->SetFormPosVal.x != FLT_MAX && form->HiddenFramesCannotSkipItems == 0);
        if (form_pos_with_pivot)
            SetFormPos(form, form->SetFormPosVal - form->Size * form->SetFormPosPivot, 0); // Position given a pivot (e.g. for centering)
        else if ((flags & GHUIFormFlags_ChildMenu) != 0)
            form->Pos = FindBestFormPosForPopup(form);
        else if ((flags & GHUIFormFlags_Popup) != 0 && !form_pos_set_by_api && form_just_appearing_after_hidden_for_resize)
            form->Pos = FindBestFormPosForPopup(form);
        else if ((flags & GHUIFormFlags_Tooltip) != 0 && !form_pos_set_by_api && !form_is_child_tooltip)
            form->Pos = FindBestFormPosForPopup(form);

        // Calculate the range of allowed position for that form (to be movable and visible past safe area padding)
        // When clamping to stay visible, we will enforce that form->Pos stays inside of visibility_rect.
        GHRect viewport_rect(viewport->GetMainRect());
        GHRect viewport_work_rect(viewport->GetWorkRect());
        GHVec2 visibility_padding = GHMax(style.DisplayFormPadding, style.DisplaySafeAreaPadding);
        GHRect visibility_rect(viewport_work_rect.Min + visibility_padding, viewport_work_rect.Max - visibility_padding);

        // Clamp position/size so form stays visible within its viewport or monitor
        // Ignore zero-sized display explicitly to avoid losing positions if a form manager reports zero-sized form when initializing or minimizing.
        if (!form_pos_set_by_api && !(flags & GHUIFormFlags_ChildForm))
            if (viewport_rect.GetWidth() > 0.0f && viewport_rect.GetHeight() > 0.0f)
                ClampFormPos(form, visibility_rect);
        form->Pos = GHTrunc(form->Pos);

        // Lock form rounding for the frame (so that altering them doesn't cause inconsistencies)
        // Large values tend to lead to variety of artifacts and are not recommended.
        form->FormRounding = (flags & GHUIFormFlags_ChildForm) ? style.ChildRounding : ((flags & GHUIFormFlags_Popup) && !(flags & GHUIFormFlags_Modal)) ? style.PopupRounding : style.FormRounding;

        // For forms with title bar or menu bar, we clamp to FrameHeight(FontSize + FramePadding.y * 2.0f) to completely hide artifacts.
        //if ((form->Flags & GHUIFormFlags_MenuBar) || !(form->Flags & GHUIFormFlags_NoTitleBar))
        //    form->FormRounding = GHMin(form->FormRounding, g.FontSize + style.FramePadding.y * 2.0f);

        // Apply form focus (new and reactivated forms are moved to front)
        bool want_focus = false;
        if (form_just_activated_by_user && !(flags & GHUIFormFlags_NoFocusOnAppearing))
        {
            if (flags & GHUIFormFlags_Popup)
                want_focus = true;
            else if ((flags & (GHUIFormFlags_ChildForm | GHUIFormFlags_Tooltip)) == 0)
                want_focus = true;
        }

        // [Test Engine] Register whole form in the item system (before submitting further decorations)
#ifdef GHUI_ENABLE_TEST_ENGINE
        if (g.TestEngineHookItems)
        {
            GH_ASSERT(form->IDStack.Size == 1);
            form->IDStack.Size = 0; // As form->IDStack[0] == form->ID here, make sure TestEngine doesn't erroneously see form as parent of itself.
            GHUI_TEST_ENGINE_ITEM_ADD(form->ID, form->Rect(), NULL);
            GHUI_TEST_ENGINE_ITEM_INFO(form->ID, form->StrID, (g.HoveredForm == form) ? GHUIItemStatusFlags_HoveredRect : 0);
            form->IDStack.Size = 1;
        }
#endif

        // Handle manual resize: Resize Grips, Borders, Gamepad
        int border_hovered = -1, border_held = -1;
        GHU32 resize_grip_col[4] = {};
        const int resize_grip_count = (form->Flags & GHUIFormFlags_ChildForm) ? 0 : g.IO.ConfigFormsResizeFromEdges ? 2 : 1; // Allow resize from lower-left if we have the mouse cursor feedback for it.
        const float resize_grip_draw_size = GH_TRUNC(GHMax(g.FontSize * 1.10f, form->FormRounding + 1.0f + g.FontSize * 0.2f));
        if (!form->Collapsed)
            if (int auto_fit_mask = UpdateFormManualResize(form, size_auto_fit, &border_hovered, &border_held, resize_grip_count, &resize_grip_col[0], visibility_rect))
            {
                if (auto_fit_mask & (1 << GHUIAxis_X))
                    use_current_size_for_scrollbar_x = true;
                if (auto_fit_mask & (1 << GHUIAxis_Y))
                    use_current_size_for_scrollbar_y = true;
            }
        form->ResizeBorderHovered = (signed char)border_hovered;
        form->ResizeBorderHeld = (signed char)border_held;

        // SCROLLBAR VISIBILITY

        // Update scrollbar visibility (based on the Size that was effective during last frame or the auto-resized Size).
        if (!form->Collapsed)
        {
            // When reading the current size we need to read it after size constraints have been applied.
            // Intentionally use previous frame values for InnerRect and ScrollbarSizes.
            // And when we use form->DecorationUp here it doesn't have ScrollbarSizes.y applied yet.
            GHVec2 avail_size_from_current_frame = GHVec2(form->SizeFull.x, form->SizeFull.y - (form->DecoOuterSizeY1 + form->DecoOuterSizeY2));
            GHVec2 avail_size_from_last_frame = form->InnerRect.GetSize() + scrollbar_sizes_from_last_frame;
            GHVec2 needed_size_from_last_frame = form_just_created ? GHVec2(0, 0) : form->ContentSize + form->FormPadding * 2.0f;
            float size_x_for_scrollbars = use_current_size_for_scrollbar_x ? avail_size_from_current_frame.x : avail_size_from_last_frame.x;
            float size_y_for_scrollbars = use_current_size_for_scrollbar_y ? avail_size_from_current_frame.y : avail_size_from_last_frame.y;
            //bool scrollbar_y_from_last_frame = form->ScrollbarY; // FIXME: May want to use that in the ScrollbarX expression? How many pros vs cons?
            form->ScrollbarY = (flags & GHUIFormFlags_AlwaysVerticalScrollbar) || ((needed_size_from_last_frame.y > size_y_for_scrollbars) && !(flags & GHUIFormFlags_NoScrollbar));
            form->ScrollbarX = (flags & GHUIFormFlags_AlwaysHorizontalScrollbar) || ((needed_size_from_last_frame.x > size_x_for_scrollbars - (form->ScrollbarY ? style.ScrollbarSize : 0.0f)) && !(flags & GHUIFormFlags_NoScrollbar) && (flags & GHUIFormFlags_HorizontalScrollbar));
            if (form->ScrollbarX && !form->ScrollbarY)
                form->ScrollbarY = (needed_size_from_last_frame.y > size_y_for_scrollbars) && !(flags & GHUIFormFlags_NoScrollbar);
            form->ScrollbarSizes = GHVec2(form->ScrollbarY ? style.ScrollbarSize : 0.0f, form->ScrollbarX ? style.ScrollbarSize : 0.0f);

            // Amend the partially filled form->DecorationXXX values.
            form->DecoOuterSizeX2 += form->ScrollbarSizes.x;
            form->DecoOuterSizeY2 += form->ScrollbarSizes.y;
        }

        // UPDATE RECTANGLES (1- THOSE NOT AFFECTED BY SCROLLING)
        // Update various regions. Variables they depend on should be set above in this function.
        // We set this up after processing the resize grip so that our rectangles doesn't lag by a frame.

        // Outer rectangle
        // Not affected by form border size. Used by:
        // - FindHoveredForm() (w/ extra padding when border resize is enabled)
        // - Begin() initial clipping rect for drawing form background and borders.
        // - Begin() clipping whole child
        const GHRect host_rect = ((flags & GHUIFormFlags_ChildForm) && !(flags & GHUIFormFlags_Popup) && !form_is_child_tooltip) ? parent_form->ClipRect : viewport_rect;
        const GHRect outer_rect = form->Rect();
        const GHRect title_bar_rect = form->TitleBarRect();
        form->OuterRectClipped = outer_rect;
        form->OuterRectClipped.ClipWith(host_rect);

        // Inner rectangle
        // Not affected by form border size. Used by:
        // - InnerClipRect
        // - ScrollToRectEx()
        // - NavUpdatePageUpPageDown()
        // - Scrollbar()
        form->InnerRect.Min.x = form->Pos.x + form->DecoOuterSizeX1;
        form->InnerRect.Min.y = form->Pos.y + form->DecoOuterSizeY1;
        form->InnerRect.Max.x = form->Pos.x + form->Size.x - form->DecoOuterSizeX2;
        form->InnerRect.Max.y = form->Pos.y + form->Size.y - form->DecoOuterSizeY2;

        // Inner clipping rectangle.
        // Will extend a little bit outside the normal work region.
        // This is to allow e.g. Selectable or CollapsingHeader or some separators to cover that space.
        // Force round operator last to ensure that e.g. (int)(max.x-min.x) in user's render code produce correct result.
        // Note that if our form is collapsed we will end up with an inverted (~null) clipping rectangle which is the correct behavior.
        // Affected by form/frame border size. Used by:
        // - Begin() initial clip rect
        float top_border_size = (((flags & GHUIFormFlags_MenuBar) || !(flags & GHUIFormFlags_NoTitleBar)) ? style.FrameBorderSize : form->FormBorderSize);
        form->InnerClipRect.Min.x = GHTrunc(0.5f + form->InnerRect.Min.x + GHMax(GHTrunc(form->FormPadding.x * 0.5f), form->FormBorderSize));
        form->InnerClipRect.Min.y = GHTrunc(0.5f + form->InnerRect.Min.y + top_border_size);
        form->InnerClipRect.Max.x = GHTrunc(0.5f + form->InnerRect.Max.x - GHMax(GHTrunc(form->FormPadding.x * 0.5f), form->FormBorderSize));
        form->InnerClipRect.Max.y = GHTrunc(0.5f + form->InnerRect.Max.y - form->FormBorderSize);
        form->InnerClipRect.ClipWithFull(host_rect);

        // Default item width. Make it proportional to form size if form manually resizes
        if (form->Size.x > 0.0f && !(flags & GHUIFormFlags_Tooltip) && !(flags & GHUIFormFlags_AlwaysAutoResize))
            form->ItemWidthDefault = GHTrunc(form->Size.x * 0.65f);
        else
            form->ItemWidthDefault = GHTrunc(g.FontSize * 16.0f);

        // SCROLLING

        // Lock down maximum scrolling
        // The value of ScrollMax are ahead from ScrollbarX/ScrollbarY which is intentionally using InnerRect from previous rect in order to accommodate
        // for right/bottom aligned items without creating a scrollbar.
        form->ScrollMax.x = GHMax(0.0f, form->ContentSize.x + form->FormPadding.x * 2.0f - form->InnerRect.GetWidth());
        form->ScrollMax.y = GHMax(0.0f, form->ContentSize.y + form->FormPadding.y * 2.0f - form->InnerRect.GetHeight());

        // Apply scrolling
        form->Scroll = CalcNextScrollFromScrollTargetAndClamp(form);
        form->ScrollTarget = GHVec2(FLT_MAX, FLT_MAX);
        form->DecoInnerSizeX1 = form->DecoInnerSizeY1 = 0.0f;

        // DRAWING

        // Setup draw list and outer clipping rectangle
        GH_ASSERT(form->DrawList->CmdBuffer.Size == 1 && form->DrawList->CmdBuffer[0].ElemCount == 0);
        form->DrawList->PushTextureID(g.Font->ContainerAtlas->TexID);
        PushClipRect(host_rect.Min, host_rect.Max, false);

        // Child forms can render their decoration (bg color, border, scrollbars, etc.) within their parent to save a draw call (since 1.71)
        // When using overlapping child forms, this will break the assumption that child z-order is mapped to submission order.
        // FIXME: User code may rely on explicit sorting of overlapping child form and would need to disable this somehow. Please get in contact if you are affected (github #4493)
        {
            bool render_decorations_in_parent = false;
            if ((flags & GHUIFormFlags_ChildForm) && !(flags & GHUIFormFlags_Popup) && !form_is_child_tooltip)
            {
                // - We test overlap with the previous child form only (testing all would end up being O(log N) not a good investment here)
                // - We disable this when the parent form has zero vertices, which is a common pattern leading to laying out multiple overlapping childs
                GHUIForm* previous_child = parent_form->DC.ChildForms.Size >= 2 ? parent_form->DC.ChildForms[parent_form->DC.ChildForms.Size - 2] : NULL;
                bool previous_child_overlapping = previous_child ? previous_child->Rect().Overlaps(form->Rect()) : false;
                bool parent_is_empty = (parent_form->DrawList->VtxBuffer.Size == 0);
                if (form->DrawList->CmdBuffer.back().ElemCount == 0 && !parent_is_empty && !previous_child_overlapping)
                    render_decorations_in_parent = true;
            }
            if (render_decorations_in_parent)
                form->DrawList = parent_form->DrawList;

            // Handle title bar, scrollbar, resize grips and resize borders
            const GHUIForm* form_to_highlight = g.NavFormingTarget ? g.NavFormingTarget : g.NavForm;
            const bool title_bar_is_highlight = want_focus || (form_to_highlight && form->RootFormForTitleBarHighlight == form_to_highlight->RootFormForTitleBarHighlight);
            const bool handle_borders_and_resize_grips = true; // This exists to facilitate merge with 'docking' branch.
            RenderFormDecorations(form, title_bar_rect, title_bar_is_highlight, handle_borders_and_resize_grips, resize_grip_count, resize_grip_col, resize_grip_draw_size);

            if (render_decorations_in_parent)
                form->DrawList = &form->DrawListInst;
        }

        // UPDATE RECTANGLES (2- THOSE AFFECTED BY SCROLLING)

        // Work rectangle.
        // Affected by form padding and border size. Used by:
        // - Columns() for right-most edge
        // - TreeNode(), CollapsingHeader() for right-most edge
        // - BeginTabBar() for right-most edge
        const bool allow_scrollbar_x = !(flags & GHUIFormFlags_NoScrollbar) && (flags & GHUIFormFlags_HorizontalScrollbar);
        const bool allow_scrollbar_y = !(flags & GHUIFormFlags_NoScrollbar);
        const float work_rect_size_x = (form->ContentSizeExplicit.x != 0.0f ? form->ContentSizeExplicit.x : GHMax(allow_scrollbar_x ? form->ContentSize.x : 0.0f, form->Size.x - form->FormPadding.x * 2.0f - (form->DecoOuterSizeX1 + form->DecoOuterSizeX2)));
        const float work_rect_size_y = (form->ContentSizeExplicit.y != 0.0f ? form->ContentSizeExplicit.y : GHMax(allow_scrollbar_y ? form->ContentSize.y : 0.0f, form->Size.y - form->FormPadding.y * 2.0f - (form->DecoOuterSizeY1 + form->DecoOuterSizeY2)));
        form->WorkRect.Min.x = GHTrunc(form->InnerRect.Min.x - form->Scroll.x + GHMax(form->FormPadding.x, form->FormBorderSize));
        form->WorkRect.Min.y = GHTrunc(form->InnerRect.Min.y - form->Scroll.y + GHMax(form->FormPadding.y, form->FormBorderSize));
        form->WorkRect.Max.x = form->WorkRect.Min.x + work_rect_size_x;
        form->WorkRect.Max.y = form->WorkRect.Min.y + work_rect_size_y;
        form->ParentWorkRect = form->WorkRect;

        // [LEGACY] Content Region
        // FIXME-OBSOLETE: form->ContentRegionRect.Max is currently very misleading / partly faulty, but some BeginChild() patterns relies on it.
        // Unless explicit content size is specified by user, this currently represent the region leading to no scrolling.
        // Used by:
        // - Mouse wheel scrolling + many other things
        form->ContentRegionRect.Min.x = form->Pos.x - form->Scroll.x + form->FormPadding.x + form->DecoOuterSizeX1;
        form->ContentRegionRect.Min.y = form->Pos.y - form->Scroll.y + form->FormPadding.y + form->DecoOuterSizeY1;
        form->ContentRegionRect.Max.x = form->ContentRegionRect.Min.x + (form->ContentSizeExplicit.x != 0.0f ? form->ContentSizeExplicit.x : (form->Size.x - form->FormPadding.x * 2.0f - (form->DecoOuterSizeX1 + form->DecoOuterSizeX2)));
        form->ContentRegionRect.Max.y = form->ContentRegionRect.Min.y + (form->ContentSizeExplicit.y != 0.0f ? form->ContentSizeExplicit.y : (form->Size.y - form->FormPadding.y * 2.0f - (form->DecoOuterSizeY1 + form->DecoOuterSizeY2)));

        // Setup drawing context
        // (NB: That term "drawing context / DC" lost its meaning a long time ago. Initially was meant to hold transient data only. Nowadays difference between form-> and form->DC-> is dubious.)
        form->DC.Indent.x = form->DecoOuterSizeX1 + form->FormPadding.x - form->Scroll.x;
        form->DC.GroupOffset.x = 0.0f;
        form->DC.ColumnsOffset.x = 0.0f;

        // Record the loss of precision of CursorStartPos which can happen due to really large scrolling amount.
        // This is used by clipper to compensate and fix the most common use case of large scroll area. Easy and cheap, next best thing compared to switching everything to double or GHU64.
        double start_pos_highp_x = (double)form->Pos.x + form->FormPadding.x - (double)form->Scroll.x + form->DecoOuterSizeX1 + form->DC.ColumnsOffset.x;
        double start_pos_highp_y = (double)form->Pos.y + form->FormPadding.y - (double)form->Scroll.y + form->DecoOuterSizeY1;
        form->DC.CursorStartPos  = GHVec2((float)start_pos_highp_x, (float)start_pos_highp_y);
        form->DC.CursorStartPosLossyness = GHVec2((float)(start_pos_highp_x - form->DC.CursorStartPos.x), (float)(start_pos_highp_y - form->DC.CursorStartPos.y));
        form->DC.CursorPos = form->DC.CursorStartPos;
        form->DC.CursorPosPrevLine = form->DC.CursorPos;
        form->DC.CursorMaxPos = form->DC.CursorStartPos;
        form->DC.IdealMaxPos = form->DC.CursorStartPos;
        form->DC.CurrLineSize = form->DC.PrevLineSize = GHVec2(0.0f, 0.0f);
        form->DC.CurrLineTextBaseOffset = form->DC.PrevLineTextBaseOffset = 0.0f;
        form->DC.IsSameLine = form->DC.IsSetPos = false;

        form->DC.NavLayerCurrent = GHUINavLayer_Main;
        form->DC.NavLayersActiveMask = form->DC.NavLayersActiveMaskNext;
        form->DC.NavLayersActiveMaskNext = 0x00;
        form->DC.NavIsScrollPushableX = true;
        form->DC.NavHideHighlightOneFrame = false;
        form->DC.NavFormHasScrollY = (form->ScrollMax.y > 0.0f);

        form->DC.MenuBarAppending = false;
        form->DC.MenuColumns.Update(style.ItemSpacing.x, form_just_activated_by_user);
        form->DC.TreeDepth = 0;
        form->DC.TreeJumpToParentOnPopMask = 0x00;
        form->DC.ChildForms.resize(0);
        form->DC.StateStorage = &form->StateStorage;
        form->DC.CurrentColumns = NULL;
        form->DC.LayoutType = GHUILayoutType_Vertical;
        form->DC.ParentLayoutType = parent_form ? parent_form->DC.LayoutType : GHUILayoutType_Vertical;

        form->DC.ItemWidth = form->ItemWidthDefault;
        form->DC.TextWrapPos = -1.0f; // disabled
        form->DC.ItemWidthStack.resize(0);
        form->DC.TextWrapPosStack.resize(0);

        if (form->AutoFitFramesX > 0)
            form->AutoFitFramesX--;
        if (form->AutoFitFramesY > 0)
            form->AutoFitFramesY--;

        // Apply focus (we need to call FocusForm() AFTER setting DC.CursorStartPos so our initial navigation reference rectangle can start around there)
        // We GHUIFocusRequestFlags_UnlessBelowModal to:
        // - Avoid focusing a form that is created outside of a modal. This will prevent active modal from being closed.
        // - Position form behind the modal that is not a begin-parent of this form.
        if (want_focus)
            FocusForm(form, GHUIFocusRequestFlags_UnlessBelowModal);
        if (want_focus && form == g.NavForm)
            NavInitForm(form, false); // <-- this is in the way for us to be able to defer and sort reappearing FocusForm() calls

        // Title bar
        if (!(flags & GHUIFormFlags_NoTitleBar))
            RenderFormTitleBarContents(form, GHRect(title_bar_rect.Min.x + form->FormBorderSize, title_bar_rect.Min.y, title_bar_rect.Max.x - form->FormBorderSize, title_bar_rect.Max.y), name, p_open);

        // Clear hit test shape every frame
        form->HitTestHoleSize.x = form->HitTestHoleSize.y = 0;

        // Pressing CTRL+C while holding on a form copy its content to the clipboard
        // This works but 1. doesn't handle multiple Begin/End pairs, 2. recursing into another Begin/End pair - so we need to work that out and add better logging scope.
        // Maybe we can support CTRL+C on every element?
        /*
        //if (g.NavForm == form && g.ActiveId == 0)
        if (g.ActiveId == form->MoveId)
            if (g.IO.KeyCtrl && IsKeyPressed(GHUIKey_C))
                LogToClipboard();
        */

        // We fill last item data based on Title Bar/Tab, in order for IsItemHovered() and IsItemActive() to be usable after Begin().
        // This is useful to allow creating context menus on title bar only, etc.
        SetLastItemData(form->MoveId, g.CurrentItemFlags, IsMouseHoveringRect(title_bar_rect.Min, title_bar_rect.Max, false) ? GHUIItemStatusFlags_HoveredRect : 0, title_bar_rect);

        // [DEBUG]
#ifndef GHUI_DISABLE_DEBUG_TOOLS
        if (g.DebugLocateId != 0 && (form->ID == g.DebugLocateId || form->MoveId == g.DebugLocateId))
            DebugLocateItemResolveWithLastItem();
#endif

        // [Test Engine] Register title bar / tab with MoveId.
#ifdef GHUI_ENABLE_TEST_ENGINE
        if (!(form->Flags & GHUIFormFlags_NoTitleBar))
            GHUI_TEST_ENGINE_ITEM_ADD(g.LastItemData.ID, g.LastItemData.Rect, &g.LastItemData);
#endif
    }
    else
    {
        // Append
        SetCurrentForm(form);
    }

    PushClipRect(form->InnerClipRect.Min, form->InnerClipRect.Max, true);

    // Clear 'accessed' flag last thing (After PushClipRect which will set the flag. We want the flag to stay false when the default "Debug" form is unused)
    form->WriteAccessed = false;
    form->BeginCount++;
    g.NextFormData.ClearFlags();

    // Update visibility
    if (first_begin_of_the_frame)
    {
        if ((flags & GHUIFormFlags_ChildForm) && !(flags & GHUIFormFlags_ChildMenu))
        {
            // Child form can be out of sight and have "negative" clip forms.
            // Mark them as collapsed so commands are skipped earlier (we can't manually collapse them because they have no title bar).
            GH_ASSERT((flags & GHUIFormFlags_NoTitleBar) != 0);
            const bool nav_request = (flags & GHUIFormFlags_NavFlattened) && (g.NavAnyRequest && g.NavForm && g.NavForm->RootFormForNav == form->RootFormForNav);
            if (!g.LogEnabled && !nav_request)
                if (form->OuterRectClipped.Min.x >= form->OuterRectClipped.Max.x || form->OuterRectClipped.Min.y >= form->OuterRectClipped.Max.y)
                {
                    if (form->AutoFitFramesX > 0 || form->AutoFitFramesY > 0)
                        form->HiddenFramesCannotSkipItems = 1;
                    else
                        form->HiddenFramesCanSkipItems = 1;
                }

            // Hide along with parent or if parent is collapsed
            if (parent_form && (parent_form->Collapsed || parent_form->HiddenFramesCanSkipItems > 0))
                form->HiddenFramesCanSkipItems = 1;
            if (parent_form && (parent_form->Collapsed || parent_form->HiddenFramesCannotSkipItems > 0))
                form->HiddenFramesCannotSkipItems = 1;
        }

        // Don't render if style alpha is 0.0 at the time of Begin(). This is arbitrary and inconsistent but has been there for a long while (may remove at some point)
        if (style.Alpha <= 0.0f)
            form->HiddenFramesCanSkipItems = 1;

        // Update the Hidden flag
        bool hidden_regular = (form->HiddenFramesCanSkipItems > 0) || (form->HiddenFramesCannotSkipItems > 0);
        form->Hidden = hidden_regular || (form->HiddenFramesForRenderOnly > 0);

        // Disable inputs for requested number of frames
        if (form->DisableInputsFrames > 0)
        {
            form->DisableInputsFrames--;
            form->Flags |= GHUIFormFlags_NoInputs;
        }

        // Update the SkipItems flag, used to early out of all items functions (no layout required)
        bool skip_items = false;
        if (form->Collapsed || !form->Active || hidden_regular)
            if (form->AutoFitFramesX <= 0 && form->AutoFitFramesY <= 0 && form->HiddenFramesCannotSkipItems <= 0)
                skip_items = true;
        form->SkipItems = skip_items;
    }

    // [DEBUG] io.ConfigDebugBeginReturnValue override return value to test Begin/End and BeginChild/EndChild behaviors.
    // (The implicit fallback form is NOT automatically ended allowing it to always be able to receive commands without crashing)
    if (!form->IsFallbackForm && ((g.IO.ConfigDebugBeginReturnValueOnce && form_just_created) || (g.IO.ConfigDebugBeginReturnValueLoop && g.DebugBeginReturnValueCullDepth == g.CurrentFormStack.Size)))
    {
        if (form->AutoFitFramesX > 0) { form->AutoFitFramesX++; }
        if (form->AutoFitFramesY > 0) { form->AutoFitFramesY++; }
        return false;
    }

    if(IsFormFocused()) BackgroundFocused = true;

    return !form->SkipItems;
}

void GHUI::End()
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;

    // Wii U rendering bug fix
    GHDrawList* drawList = form->DrawList;
    drawList->AddRectFilled(GHVec2(0.0f, 0.0f), GetIO().DisplaySize, GH_COL32(0, 0, 0, 1));
    drawList = GetForegroundDrawList();
    drawList->AddRectFilled(GHVec2(0.0f, 0.0f), GetIO().DisplaySize, GH_COL32(0, 0, 0, 1));

    // Error checking: verify that user hasn't called End() too many times!
    if (g.CurrentFormStack.Size <= 1 && g.WithinFrameScopeWithImplicitForm)
    {
        GH_ASSERT_USER_ERROR(g.CurrentFormStack.Size > 1, "Calling End() too many times!");
        return;
    }
    GH_ASSERT(g.CurrentFormStack.Size > 0);

    // Error checking: verify that user doesn't directly call End() on a child form.
    if (form->Flags & GHUIFormFlags_ChildForm)
        GH_ASSERT_USER_ERROR(g.WithinEndChild, "Must call EndChild() and not End()!");

    // Close anything that is open
    if (form->DC.CurrentColumns)
        EndColumns();
    PopClipRect();   // Inner form clip rectangle
    PopFocusScope();

    // Stop logging
    if (!(form->Flags & GHUIFormFlags_ChildForm))    // FIXME: add more options for scope of logging
        LogFinish();

    if (form->DC.IsSetPos)
        ErrorCheckUsingSetCursorPosToExtendParentBoundaries();

    // Pop from form stack
    g.LastItemData = g.CurrentFormStack.back().ParentLastItemDataBackup;
    if (form->Flags & GHUIFormFlags_ChildMenu)
        g.BeginMenuCount--;
    if (form->Flags & GHUIFormFlags_Popup)
        g.BeginPopupStack.pop_back();
    g.CurrentFormStack.back().StackSizesOnBegin.CompareWithContextState(&g);
    g.CurrentFormStack.pop_back();
    SetCurrentForm(g.CurrentFormStack.Size == 0 ? NULL : g.CurrentFormStack.back().Form);
}

void GHUI::BringFormToFocusFront(GHUIForm* form)
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(form == form->RootForm);

    const int cur_order = form->FocusOrder;
    GH_ASSERT(g.FormsFocusOrder[cur_order] == form);
    if (g.FormsFocusOrder.back() == form)
        return;

    const int new_order = g.FormsFocusOrder.Size - 1;
    for (int n = cur_order; n < new_order; n++)
    {
        g.FormsFocusOrder[n] = g.FormsFocusOrder[n + 1];
        g.FormsFocusOrder[n]->FocusOrder--;
        GH_ASSERT(g.FormsFocusOrder[n]->FocusOrder == n);
    }
    g.FormsFocusOrder[new_order] = form;
    form->FocusOrder = (short)new_order;
}

void GHUI::BringFormToDisplayFront(GHUIForm* form)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* current_front_form = g.Forms.back();
    if (current_front_form == form || current_front_form->RootForm == form) // Cheap early out (could be better)
        return;
    for (int i = g.Forms.Size - 2; i >= 0; i--) // We can ignore the top-most form
        if (g.Forms[i] == form)
        {
            memmove(&g.Forms[i], &g.Forms[i + 1], (size_t)(g.Forms.Size - i - 1) * sizeof(GHUIForm*));
            g.Forms[g.Forms.Size - 1] = form;
            break;
        }
}

void GHUI::BringFormToDisplayBack(GHUIForm* form)
{
    GHUIContext& g = *GGHUI;
    if (g.Forms[0] == form)
        return;
    for (int i = 0; i < g.Forms.Size; i++)
        if (g.Forms[i] == form)
        {
            memmove(&g.Forms[1], &g.Forms[0], (size_t)i * sizeof(GHUIForm*));
            g.Forms[0] = form;
            break;
        }
}

void GHUI::BringFormToDisplayBehind(GHUIForm* form, GHUIForm* behind_form)
{
    GH_ASSERT(form != NULL && behind_form != NULL);
    GHUIContext& g = *GGHUI;
    form = form->RootForm;
    behind_form = behind_form->RootForm;
    int pos_wnd = FindFormDisplayIndex(form);
    int pos_beh = FindFormDisplayIndex(behind_form);
    if (pos_wnd < pos_beh)
    {
        size_t copy_bytes = (pos_beh - pos_wnd - 1) * sizeof(GHUIForm*);
        memmove(&g.Forms.Data[pos_wnd], &g.Forms.Data[pos_wnd + 1], copy_bytes);
        g.Forms[pos_beh - 1] = form;
    }
    else
    {
        size_t copy_bytes = (pos_wnd - pos_beh) * sizeof(GHUIForm*);
        memmove(&g.Forms.Data[pos_beh + 1], &g.Forms.Data[pos_beh], copy_bytes);
        g.Forms[pos_beh] = form;
    }
}

int GHUI::FindFormDisplayIndex(GHUIForm* form)
{
    GHUIContext& g = *GGHUI;
    return g.Forms.index_from_ptr(g.Forms.find(form));
}

// Moving form to front of display and set focus (which happens to be back of our sorted list)
void GHUI::FocusForm(GHUIForm* form, GHUIFocusRequestFlags flags)
{
    GHUIContext& g = *GGHUI;

    // Modal check?
    if ((flags & GHUIFocusRequestFlags_UnlessBelowModal) && (g.NavForm != form)) // Early out in common case.
        if (GHUIForm* blocking_modal = FindBlockingModal(form))
        {
            GHUI_DEBUG_LOG_FOCUS("[focus] FocusForm(\"%s\", UnlessBelowModal): prevented by \"%s\".\n", form ? form->StrID : "<NULL>", blocking_modal->StrID);
            if (form && form == form->RootForm && (form->Flags & GHUIFormFlags_NoBringToFrontOnFocus) == 0)
                BringFormToDisplayBehind(form, blocking_modal); // Still bring to right below modal.
            return;
        }

    // Find last focused child (if any) and focus it instead.
    if ((flags & GHUIFocusRequestFlags_RestoreFocusedChild) && form != NULL)
        form = NavRestoreLastChildNavForm(form);

    // Apply focus
    if (g.NavForm != form)
    {
        SetNavForm(form);
        if (form && g.NavDisableMouseHover)
            g.NavMousePosDirty = true;
        g.NavId = form ? form->NavLastIds[0] : 0; // Restore NavId
        g.NavLayer = GHUINavLayer_Main;
        g.NavFocusScopeId = form ? form->NavRootFocusScopeId : 0;
        g.NavIdIsAlive = false;
        g.NavLastValidSelectionUserData = GHUISelectionUserData_Invalid;

        // Close popups if any
        ClosePopupsOverForm(form, false);
    }

    // Move the root form to the top of the pile
    GH_ASSERT(form == NULL || form->RootForm != NULL);
    GHUIForm* focus_front_form = form ? form->RootForm : NULL; // NB: In docking branch this is form->RootFormDockStop
    GHUIForm* display_front_form = form ? form->RootForm : NULL;

    // Steal active widgets. Some of the cases it triggers includes:
    // - Focus a form while an InputText in another form is active, if focus happens before the old InputText can run.
    // - When using Nav to activate menu items (due to timing of activating on press->new form appears->losing ActiveId)
    if (g.ActiveId != 0 && g.ActiveIdForm && g.ActiveIdForm->RootForm != focus_front_form)
        if (!g.ActiveIdNoClearOnFocusLoss)
            ClearActiveID();

    // Passing NULL allow to disable keyboard focus
    if (!form)
        return;

    // Bring to front
    BringFormToFocusFront(focus_front_form);
    if (((form->Flags | display_front_form->Flags) & GHUIFormFlags_NoBringToFrontOnFocus) == 0)
        BringFormToDisplayFront(display_front_form);
}

void GHUI::FocusTopMostFormUnderOne(GHUIForm* under_this_form, GHUIForm* ignore_form, GHUIViewport* filter_viewport, GHUIFocusRequestFlags flags)
{
    GHUIContext& g = *GGHUI;
    GH_UNUSED(filter_viewport); // Unused in master branch.
    int start_idx = g.FormsFocusOrder.Size - 1;
    if (under_this_form != NULL)
    {
        // Aim at root form behind us, if we are in a child form that's our own root (see #4640)
        int offset = -1;
        while (under_this_form->Flags & GHUIFormFlags_ChildForm)
        {
            under_this_form = under_this_form->ParentForm;
            offset = 0;
        }
        start_idx = FindFormFocusIndex(under_this_form) + offset;
    }
    for (int i = start_idx; i >= 0; i--)
    {
        // We may later decide to test for different NoXXXInputs based on the active navigation input (mouse vs nav) but that may feel more confusing to the user.
        GHUIForm* form = g.FormsFocusOrder[i];
        if (form == ignore_form || !form->WasActive)
            continue;
        if ((form->Flags & (GHUIFormFlags_NoMouseInputs | GHUIFormFlags_NoNavInputs)) != (GHUIFormFlags_NoMouseInputs | GHUIFormFlags_NoNavInputs))
        {
            FocusForm(form, flags);
            return;
        }
    }
    FocusForm(NULL, flags);
}

// Important: this alone doesn't alter current GHDrawList state. This is called by PushFont/PopFont only.
void GHUI::SetCurrentFont(GHFont* font)
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(font && font->IsLoaded());    // Font Atlas not created. Did you call io.Fonts->GetTexDataAsRGBA32 / GetTexDataAsAlpha8 ?
    GH_ASSERT(font->Scale > 0.0f);
    g.Font = font;
    g.FontBaseSize = GHMax(1.0f, g.IO.FontGlobalScale * g.Font->FontSize * g.Font->Scale);
    g.FontSize = g.CurrentForm ? g.CurrentForm->CalcFontSize() : 0.0f;

    GHFontAtlas* atlas = g.Font->ContainerAtlas;
    g.DrawListSharedData.TexUvWhitePixel = atlas->TexUvWhitePixel;
    g.DrawListSharedData.TexUvLines = atlas->TexUvLines;
    g.DrawListSharedData.Font = g.Font;
    g.DrawListSharedData.FontSize = g.FontSize;
}

void GHUI::PushFont(GHFont* font)
{
    GHUIContext& g = *GGHUI;
    if (!font)
        font = GetDefaultFont();
    SetCurrentFont(font);
    g.FontStack.push_back(font);
    g.CurrentForm->DrawList->PushTextureID(font->ContainerAtlas->TexID);
}

void  GHUI::PopFont()
{
    GHUIContext& g = *GGHUI;
    g.CurrentForm->DrawList->PopTextureID();
    g.FontStack.pop_back();
    SetCurrentFont(g.FontStack.empty() ? GetDefaultFont() : g.FontStack.back());
}

void GHUI::PushItemFlag(GHUIItemFlags option, bool enabled)
{
    GHUIContext& g = *GGHUI;
    GHUIItemFlags item_flags = g.CurrentItemFlags;
    GH_ASSERT(item_flags == g.ItemFlagsStack.back());
    if (enabled)
        item_flags |= option;
    else
        item_flags &= ~option;
    g.CurrentItemFlags = item_flags;
    g.ItemFlagsStack.push_back(item_flags);
}

void GHUI::PopItemFlag()
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(g.ItemFlagsStack.Size > 1); // Too many calls to PopItemFlag() - we always leave a 0 at the bottom of the stack.
    g.ItemFlagsStack.pop_back();
    g.CurrentItemFlags = g.ItemFlagsStack.back();
}

// BeginDisabled()/EndDisabled()
// - Those can be nested but it cannot be used to enable an already disabled section (a single BeginDisabled(true) in the stack is enough to keep everything disabled)
// - Visually this is currently altering alpha, but it is expected that in a future styling system this would work differently.
// - Feedback welcome at https://github.com/ocornut/ghui/issues/211
// - BeginDisabled(false) essentially does nothing useful but is provided to facilitate use of boolean expressions. If you can avoid calling BeginDisabled(False)/EndDisabled() best to avoid it.
// - Optimized shortcuts instead of PushStyleVar() + PushItemFlag()
void GHUI::BeginDisabled(bool disabled)
{
    GHUIContext& g = *GGHUI;
    bool was_disabled = (g.CurrentItemFlags & GHUIItemFlags_Disabled) != 0;
    if (!was_disabled && disabled)
    {
        g.DisabledAlphaBackup = g.Style.Alpha;
        g.Style.Alpha *= g.Style.DisabledAlpha; // PushStyleVar(GHUIStyleVar_Alpha, g.Style.Alpha * g.Style.DisabledAlpha);
    }
    if (was_disabled || disabled)
        g.CurrentItemFlags |= GHUIItemFlags_Disabled;
    g.ItemFlagsStack.push_back(g.CurrentItemFlags);
    g.DisabledStackSize++;
}

void GHUI::EndDisabled()
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(g.DisabledStackSize > 0);
    g.DisabledStackSize--;
    bool was_disabled = (g.CurrentItemFlags & GHUIItemFlags_Disabled) != 0;
    //PopItemFlag();
    g.ItemFlagsStack.pop_back();
    g.CurrentItemFlags = g.ItemFlagsStack.back();
    if (was_disabled && (g.CurrentItemFlags & GHUIItemFlags_Disabled) == 0)
        g.Style.Alpha = g.DisabledAlphaBackup; //PopStyleVar();
}

void GHUI::PushTabStop(bool tab_stop)
{
    PushItemFlag(GHUIItemFlags_NoTabStop, !tab_stop);
}

void GHUI::PopTabStop()
{
    PopItemFlag();
}

void GHUI::PushButtonRepeat(bool repeat)
{
    PushItemFlag(GHUIItemFlags_ButtonRepeat, repeat);
}

void GHUI::PopButtonRepeat()
{
    PopItemFlag();
}

void GHUI::PushTextWrapPos(float wrap_pos_x)
{
    GHUIForm* form = GetCurrentForm();
    form->DC.TextWrapPosStack.push_back(form->DC.TextWrapPos);
    form->DC.TextWrapPos = wrap_pos_x;
}

void GHUI::PopTextWrapPos()
{
    GHUIForm* form = GetCurrentForm();
    form->DC.TextWrapPos = form->DC.TextWrapPosStack.back();
    form->DC.TextWrapPosStack.pop_back();
}

static GHUIForm* GetCombinedRootForm(GHUIForm* form, bool popup_hierarchy)
{
    GHUIForm* last_form = NULL;
    while (last_form != form)
    {
        last_form = form;
        form = form->RootForm;
        if (popup_hierarchy)
            form = form->RootFormPopupTree;
    }
    return form;
}

bool GHUI::IsFormChildOf(GHUIForm* form, GHUIForm* potential_parent, bool popup_hierarchy)
{
    GHUIForm* form_root = GetCombinedRootForm(form, popup_hierarchy);
    if (form_root == potential_parent)
        return true;
    while (form != NULL)
    {
        if (form == potential_parent)
            return true;
        if (form == form_root) // end of chain
            return false;
        form = form->ParentForm;
    }
    return false;
}

bool GHUI::IsFormWithinBeginStackOf(GHUIForm* form, GHUIForm* potential_parent)
{
    if (form->RootForm == potential_parent)
        return true;
    while (form != NULL)
    {
        if (form == potential_parent)
            return true;
        form = form->ParentFormInBeginStack;
    }
    return false;
}

bool GHUI::IsFormAbove(GHUIForm* potential_above, GHUIForm* potential_below)
{
    GHUIContext& g = *GGHUI;

    // It would be saner to ensure that display layer is always reflected in the g.Forms[] order, which would likely requires altering all manipulations of that array
    const int display_layer_delta = GetFormDisplayLayer(potential_above) - GetFormDisplayLayer(potential_below);
    if (display_layer_delta != 0)
        return display_layer_delta > 0;

    for (int i = g.Forms.Size - 1; i >= 0; i--)
    {
        GHUIForm* candidate_form = g.Forms[i];
        if (candidate_form == potential_above)
            return true;
        if (candidate_form == potential_below)
            return false;
    }
    return false;
}

// Is current form hovered and hoverable (e.g. not blocked by a popup/modal)? See GHUIHoveredFlags_ for options.
// IMPORTANT: If you are trying to check whether your mouse should be dispatched to GHUI or to your underlying app,
// you should not use this function! Use the 'io.WantCaptureMouse' boolean for that!
// Refer to FAQ entry "How can I tell whether to dispatch mouse/keyboard to GHUI or my application?" for details.
bool GHUI::IsFormHovered(GHUIHoveredFlags flags)
{
    GH_ASSERT((flags & ~GHUIHoveredFlags_AllowedMaskForIsFormHovered) == 0 && "Invalid flags for IsFormHovered()!");

    GHUIContext& g = *GGHUI;
    GHUIForm* ref_form = g.HoveredForm;
    GHUIForm* cur_form = g.CurrentForm;
    if (ref_form == NULL)
        return false;

    if ((flags & GHUIHoveredFlags_AnyForm) == 0)
    {
        GH_ASSERT(cur_form); // Not inside a Begin()/End()
        const bool popup_hierarchy = (flags & GHUIHoveredFlags_NoPopupHierarchy) == 0;
        if (flags & GHUIHoveredFlags_RootForm)
            cur_form = GetCombinedRootForm(cur_form, popup_hierarchy);

        bool result;
        if (flags & GHUIHoveredFlags_ChildForms)
            result = IsFormChildOf(ref_form, cur_form, popup_hierarchy);
        else
            result = (ref_form == cur_form);
        if (!result)
            return false;
    }

    if (!IsFormContentHoverable(ref_form, flags))
        return false;
    if (!(flags & GHUIHoveredFlags_AllowWhenBlockedByActiveItem))
        if (g.ActiveId != 0 && !g.ActiveIdAllowOverlap && g.ActiveId != ref_form->MoveId)
            return false;

    // When changing hovered form we requires a bit of stationary delay before activating hover timer.
    // FIXME: We don't support delay other than stationary one for now, other delay would need a way
    // to fullfill the possibility that multiple IsFormHovered() with varying flag could return true
    // for different forms of the hierarchy. Possibly need a Hash(Current+Flags) ==> (Timer) cache.
    // We can implement this for _Stationary because the data is linked to HoveredForm rather than CurrentForm.
    if (flags & GHUIHoveredFlags_ForTooltip)
        flags = ApplyHoverFlagsForTooltip(flags, g.Style.HoverFlagsForTooltipMouse);
    if ((flags & GHUIHoveredFlags_Stationary) != 0 && g.HoverFormUnlockedStationaryId != ref_form->ID)
        return false;

    return true;
}

bool GHUI::IsFormFocused(GHUIFocusedFlags flags)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* ref_form = g.NavForm;
    GHUIForm* cur_form = g.CurrentForm;

    if (ref_form == NULL)
        return false;
    if (flags & GHUIFocusedFlags_AnyForm)
        return true;

    GH_ASSERT(cur_form); // Not inside a Begin()/End()
    const bool popup_hierarchy = (flags & GHUIFocusedFlags_NoPopupHierarchy) == 0;
    if (flags & GHUIHoveredFlags_RootForm)
        cur_form = GetCombinedRootForm(cur_form, popup_hierarchy);

    if (flags & GHUIHoveredFlags_ChildForms)
        return IsFormChildOf(ref_form, cur_form, popup_hierarchy);
    else
        return (ref_form == cur_form);
}

// Can we focus this form with CTRL+TAB (or PadMenu + PadFocusPrev/PadFocusNext)
// Note that NoNavFocus makes the form not reachable with CTRL+TAB but it can still be focused with mouse or programmatically.
// If you want a form to never be focused, you may use the e.g. NoInputs flag.
bool GHUI::IsFormNavFocusable(GHUIForm* form)
{
    return form->WasActive && form == form->RootForm && !(form->Flags & GHUIFormFlags_NoNavFocus);
}

float GHUI::GetFormWidth()
{
    GHUIForm* form = GGHUI->CurrentForm;
    return form->Size.x;
}

float GHUI::GetFormHeight()
{
    GHUIForm* form = GGHUI->CurrentForm;
    return form->Size.y;
}

GHVec2 GHUI::GetFormPos()
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    return form->Pos;
}

void GHUI::SetFormPos(GHUIForm* form, const GHVec2& pos, GHUICond cond)
{
    // Test condition (NB: bit 0 is always true) and clear flags for next time
    if (cond && (form->SetFormPosAllowFlags & cond) == 0)
        return;

    GH_ASSERT(cond == 0 || GHIsPowerOfTwo(cond)); // Make sure the user doesn't attempt to combine multiple condition flags.
    form->SetFormPosAllowFlags &= ~(GHUICond_Once | GHUICond_FirstUseEver | GHUICond_Appearing);
    form->SetFormPosVal = GHVec2(FLT_MAX, FLT_MAX);

    // Set
    const GHVec2 old_pos = form->Pos;
    form->Pos = GHTrunc(pos);
    GHVec2 offset = form->Pos - old_pos;
    if (offset.x == 0.0f && offset.y == 0.0f)
        return;
    MarkIniSettingsDirty(form);
    form->DC.CursorPos += offset;         // As we happen to move the form while it is being appended to (which is a bad idea - will smear) let's at least offset the cursor
    form->DC.CursorMaxPos += offset;      // And more importantly we need to offset CursorMaxPos/CursorStartPos this so ContentSize calculation doesn't get affected.
    form->DC.IdealMaxPos += offset;
    form->DC.CursorStartPos += offset;
}

void GHUI::SetFormPos(const GHVec2& pos, GHUICond cond)
{
    GHUIForm* form = GetCurrentFormRead();
    SetFormPos(form, pos, cond);
}

void GHUI::SetFormPos(const char* name, const GHVec2& pos, GHUICond cond)
{
    if (GHUIForm* form = FindFormByName(name))
        SetFormPos(form, pos, cond);
}

GHVec2 GHUI::GetFormSize()
{
    GHUIForm* form = GetCurrentFormRead();
    return form->Size;
}

void GHUI::SetFormSize(GHUIForm* form, const GHVec2& size, GHUICond cond)
{
    // Test condition (NB: bit 0 is always true) and clear flags for next time
    if (cond && (form->SetFormSizeAllowFlags & cond) == 0)
        return;

    GH_ASSERT(cond == 0 || GHIsPowerOfTwo(cond)); // Make sure the user doesn't attempt to combine multiple condition flags.
    form->SetFormSizeAllowFlags &= ~(GHUICond_Once | GHUICond_FirstUseEver | GHUICond_Appearing);

    // Enable auto-fit (not done in BeginChild() path unless appearing or combined with GHUIChildFlags_AlwaysAutoResize)
    if ((form->Flags & GHUIFormFlags_ChildForm) == 0 || form->Appearing || (form->ChildFlags & GHUIChildFlags_AlwaysAutoResize) != 0)
        form->AutoFitFramesX = (size.x <= 0.0f) ? 2 : 0;
    if ((form->Flags & GHUIFormFlags_ChildForm) == 0 || form->Appearing || (form->ChildFlags & GHUIChildFlags_AlwaysAutoResize) != 0)
        form->AutoFitFramesY = (size.y <= 0.0f) ? 2 : 0;

    // Set
    GHVec2 old_size = form->SizeFull;
    if (size.x <= 0.0f)
        form->AutoFitOnlyGrows = false;
    else
        form->SizeFull.x = GH_TRUNC(size.x);
    if (size.y <= 0.0f)
        form->AutoFitOnlyGrows = false;
    else
        form->SizeFull.y = GH_TRUNC(size.y);
    if (old_size.x != form->SizeFull.x || old_size.y != form->SizeFull.y)
        MarkIniSettingsDirty(form);
}

void GHUI::SetFormSize(const GHVec2& size, GHUICond cond)
{
    SetFormSize(GGHUI->CurrentForm, size, cond);
}

void GHUI::SetFormSize(const char* name, const GHVec2& size, GHUICond cond)
{
    if (GHUIForm* form = FindFormByName(name))
        SetFormSize(form, size, cond);
}

void GHUI::SetFormCollapsed(GHUIForm* form, bool collapsed, GHUICond cond)
{
    // Test condition (NB: bit 0 is always true) and clear flags for next time
    if (cond && (form->SetFormCollapsedAllowFlags & cond) == 0)
        return;
    form->SetFormCollapsedAllowFlags &= ~(GHUICond_Once | GHUICond_FirstUseEver | GHUICond_Appearing);

    // Set
    form->Collapsed = collapsed;
}

void GHUI::SetFormHitTestHole(GHUIForm* form, const GHVec2& pos, const GHVec2& size)
{
    GH_ASSERT(form->HitTestHoleSize.x == 0);     // We don't support multiple holes/hit test filters
    form->HitTestHoleSize = GHVec2ih(size);
    form->HitTestHoleOffset = GHVec2ih(pos - form->Pos);
}

void GHUI::SetFormHiddendAndSkipItemsForCurrentFrame(GHUIForm* form)
{
    form->Hidden = form->SkipItems = true;
    form->HiddenFramesCanSkipItems = 1;
}

void GHUI::SetFormCollapsed(bool collapsed, GHUICond cond)
{
    SetFormCollapsed(GGHUI->CurrentForm, collapsed, cond);
}

bool GHUI::IsFormCollapsed()
{
    GHUIForm* form = GetCurrentFormRead();
    return form->Collapsed;
}

bool GHUI::IsFormAppearing()
{
    GHUIForm* form = GetCurrentFormRead();
    return form->Appearing;
}

void GHUI::SetFormCollapsed(const char* name, bool collapsed, GHUICond cond)
{
    if (GHUIForm* form = FindFormByName(name))
        SetFormCollapsed(form, collapsed, cond);
}

void GHUI::SetFormFocus()
{
    FocusForm(GGHUI->CurrentForm);
}

void GHUI::SetFormFocus(const char* name)
{
    if (name)
    {
        if (GHUIForm* form = FindFormByName(name))
            FocusForm(form);
    }
    else
    {
        FocusForm(NULL);
    }
}

void GHUI::SetNextFormPos(const GHVec2& pos, GHUICond cond, const GHVec2& pivot)
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(cond == 0 || GHIsPowerOfTwo(cond)); // Make sure the user doesn't attempt to combine multiple condition flags.
    g.NextFormData.Flags |= GHUINextFormDataFlags_HasPos;
    g.NextFormData.PosVal = pos;
    g.NextFormData.PosPivotVal = pivot;
    g.NextFormData.PosCond = cond ? cond : GHUICond_Always;
}

void GHUI::SetNextFormSize(const GHVec2& size, GHUICond cond)
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(cond == 0 || GHIsPowerOfTwo(cond)); // Make sure the user doesn't attempt to combine multiple condition flags.
    g.NextFormData.Flags |= GHUINextFormDataFlags_HasSize;
    g.NextFormData.SizeVal = size;
    g.NextFormData.SizeCond = cond ? cond : GHUICond_Always;
}

// For each axis:
// - Use 0.0f as min or FLT_MAX as max if you don't want limits, e.g. size_min = (500.0f, 0.0f), size_max = (FLT_MAX, FLT_MAX) sets a minimum width.
// - Use -1 for both min and max of same axis to preserve current size which itself is a constraint.
// - See "Demo->Examples->Constrained-resizing form" for examples.
void GHUI::SetNextFormSizeConstraints(const GHVec2& size_min, const GHVec2& size_max, GHUISizeCallback custom_callback, void* custom_callback_user_data)
{
    GHUIContext& g = *GGHUI;
    g.NextFormData.Flags |= GHUINextFormDataFlags_HasSizeConstraint;
    g.NextFormData.SizeConstraintRect = GHRect(size_min, size_max);
    g.NextFormData.SizeCallback = custom_callback;
    g.NextFormData.SizeCallbackUserData = custom_callback_user_data;
}

// Content size = inner scrollable rectangle, padded with FormPadding.
// SetNextFormContentSize(GHVec2(100,100) + GHUIFormFlags_AlwaysAutoResize will always allow submitting a 100x100 item.
void GHUI::SetNextFormContentSize(const GHVec2& size)
{
    GHUIContext& g = *GGHUI;
    g.NextFormData.Flags |= GHUINextFormDataFlags_HasContentSize;
    g.NextFormData.ContentSizeVal = GHTrunc(size);
}

void GHUI::SetNextFormScroll(const GHVec2& scroll)
{
    GHUIContext& g = *GGHUI;
    g.NextFormData.Flags |= GHUINextFormDataFlags_HasScroll;
    g.NextFormData.ScrollVal = scroll;
}

void GHUI::SetNextFormCollapsed(bool collapsed, GHUICond cond)
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(cond == 0 || GHIsPowerOfTwo(cond)); // Make sure the user doesn't attempt to combine multiple condition flags.
    g.NextFormData.Flags |= GHUINextFormDataFlags_HasCollapsed;
    g.NextFormData.CollapsedVal = collapsed;
    g.NextFormData.CollapsedCond = cond ? cond : GHUICond_Always;
}

void GHUI::SetNextFormFocus()
{
    GHUIContext& g = *GGHUI;
    g.NextFormData.Flags |= GHUINextFormDataFlags_HasFocus;
}

void GHUI::SetNextFormBgAlpha(float alpha)
{
    GHUIContext& g = *GGHUI;
    g.NextFormData.Flags |= GHUINextFormDataFlags_HasBgAlpha;
    g.NextFormData.BgAlphaVal = alpha;
}

GHDrawList* GHUI::GetFormDrawList()
{
    GHUIForm* form = GetCurrentForm();
    return form->DrawList;
}

GHFont* GHUI::GetFont()
{
    return GGHUI->Font;
}

float GHUI::GetFontSize()
{
    return GGHUI->FontSize;
}

GHVec2 GHUI::GetFontTexUvWhitePixel()
{
    return GGHUI->DrawListSharedData.TexUvWhitePixel;
}

void GHUI::SetFormFontScale(float scale)
{
    GH_ASSERT(scale > 0.0f);
    GHUIContext& g = *GGHUI;
    GHUIForm* form = GetCurrentForm();
    form->FontFormScale = scale;
    g.FontSize = g.DrawListSharedData.FontSize = form->CalcFontSize();
}

void GHUI::PushFocusScope(GHUIID id)
{
    GHUIContext& g = *GGHUI;
    g.FocusScopeStack.push_back(id);
    g.CurrentFocusScopeId = id;
}

void GHUI::PopFocusScope()
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(g.FocusScopeStack.Size > 0); // Too many PopFocusScope() ?
    g.FocusScopeStack.pop_back();
    g.CurrentFocusScopeId = g.FocusScopeStack.Size ? g.FocusScopeStack.back() : 0;
}

// Focus = move navigation cursor, set scrolling, set focus form.
void GHUI::FocusItem()
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    GHUI_DEBUG_LOG_FOCUS("FocusItem(0x%08x) in form \"%s\"\n", g.LastItemData.ID, form->StrID);
    if (g.DragDropActive || g.MovingForm != NULL) // FIXME: Opt-in flags for this?
    {
        GHUI_DEBUG_LOG_FOCUS("FocusItem() ignored while DragDropActive!\n");
        return;
    }

    GHUINavMoveFlags move_flags = GHUINavMoveFlags_IsTabbing | GHUINavMoveFlags_FocusApi | GHUINavMoveFlags_NoSetNavHighlight | GHUINavMoveFlags_NoSelect;
    GHUIScrollFlags scroll_flags = form->Appearing ? GHUIScrollFlags_KeepVisibleEdgeX | GHUIScrollFlags_AlwaysCenterY : GHUIScrollFlags_KeepVisibleEdgeX | GHUIScrollFlags_KeepVisibleEdgeY;
    SetNavForm(form);
    NavMoveRequestSubmit(GHUIDir_None, GHUIDir_Up, move_flags, scroll_flags);
    NavMoveRequestResolveWithLastItem(&g.NavMoveResultLocal);
}

void GHUI::ActivateItemByID(GHUIID id)
{
    GHUIContext& g = *GGHUI;
    g.NavNextActivateId = id;
    g.NavNextActivateFlags = GHUIActivateFlags_None;
}

// Note: this will likely be called ActivateItem() once we rework our Focus/Activation system!
// But ActivateItem() should function without altering scroll/focus?
void GHUI::SetKeyboardFocusHere(int offset)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    GH_ASSERT(offset >= -1);    // -1 is allowed but not below
    GHUI_DEBUG_LOG_FOCUS("SetKeyboardFocusHere(%d) in form \"%s\"\n", offset, form->StrID);

    // It makes sense in the vast majority of cases to never interrupt a drag and drop.
    // When we refactor this function into ActivateItem() we may want to make this an option.
    // MovingForm is protected from most user inputs using SetActiveIdUsingNavAndKeys(), but
    // is also automatically dropped in the event g.ActiveId is stolen.
    if (g.DragDropActive || g.MovingForm != NULL)
    {
        GHUI_DEBUG_LOG_FOCUS("SetKeyboardFocusHere() ignored while DragDropActive!\n");
        return;
    }

    SetNavForm(form);

    GHUINavMoveFlags move_flags = GHUINavMoveFlags_IsTabbing | GHUINavMoveFlags_Activate | GHUINavMoveFlags_FocusApi | GHUINavMoveFlags_NoSetNavHighlight;
    GHUIScrollFlags scroll_flags = form->Appearing ? GHUIScrollFlags_KeepVisibleEdgeX | GHUIScrollFlags_AlwaysCenterY : GHUIScrollFlags_KeepVisibleEdgeX | GHUIScrollFlags_KeepVisibleEdgeY;
    NavMoveRequestSubmit(GHUIDir_None, offset < 0 ? GHUIDir_Up : GHUIDir_Down, move_flags, scroll_flags); // FIXME-NAV: Once we refactor tabbing, add LegacyApi flag to not activate non-inputable.
    if (offset == -1)
    {
        NavMoveRequestResolveWithLastItem(&g.NavMoveResultLocal);
    }
    else
    {
        g.NavTabbingDir = 1;
        g.NavTabbingCounter = offset + 1;
    }
}

void GHUI::SetItemDefaultFocus()
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    if (!form->Appearing)
        return;
    if (g.NavForm != form->RootFormForNav || (!g.NavInitRequest && g.NavInitResult.ID == 0) || g.NavLayer != form->DC.NavLayerCurrent)
        return;

    g.NavInitRequest = false;
    NavApplyItemToResult(&g.NavInitResult);
    NavUpdateAnyRequestFlag();

    // Scroll could be done in NavInitRequestApplyResult() via an opt-in flag (we however don't want regular init requests to scroll)
    if (!form->ClipRect.Contains(g.LastItemData.Rect))
        ScrollToRectEx(form, g.LastItemData.Rect, GHUIScrollFlags_None);
}

void GHUI::SetStateStorage(GHUIStorage* tree)
{
    GHUIForm* form = GGHUI->CurrentForm;
    form->DC.StateStorage = tree ? tree : &form->StateStorage;
}

GHUIStorage* GHUI::GetStateStorage()
{
    GHUIForm* form = GGHUI->CurrentForm;
    return form->DC.StateStorage;
}

void GHUI::PushID(const char* str_id)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    GHUIID id = form->GetID(str_id);
    form->IDStack.push_back(id);
}

void GHUI::PushID(const char* str_id_begin, const char* str_id_end)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    GHUIID id = form->GetID(str_id_begin, str_id_end);
    form->IDStack.push_back(id);
}

void GHUI::PushID(const void* ptr_id)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    GHUIID id = form->GetID(ptr_id);
    form->IDStack.push_back(id);
}

void GHUI::PushID(int int_id)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    GHUIID id = form->GetID(int_id);
    form->IDStack.push_back(id);
}

// Push a given id value ignoring the ID stack as a seed.
void GHUI::PushOverrideID(GHUIID id)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    if (g.DebugHookIdInfo == id)
        DebugHookIdInfo(id, GHUIDataType_ID, NULL, NULL);
    form->IDStack.push_back(id);
}

// Helper to avoid a common series of PushOverrideID -> GetID() -> PopID() call
// (note that when using this pattern, ID Stack Tool will tend to not display the intermediate stack level.
//  for that to work we would need to do PushOverrideID() -> ItemAdd() -> PopID() which would alter widget code a little more)
GHUIID GHUI::GetIDWithSeed(const char* str, const char* str_end, GHUIID seed)
{
    GHUIID id = GHHashStr(str, str_end ? (str_end - str) : 0, seed);
    GHUIContext& g = *GGHUI;
    if (g.DebugHookIdInfo == id)
        DebugHookIdInfo(id, GHUIDataType_String, str, str_end);
    return id;
}

GHUIID GHUI::GetIDWithSeed(int n, GHUIID seed)
{
    GHUIID id = GHHashData(&n, sizeof(n), seed);
    GHUIContext& g = *GGHUI;
    if (g.DebugHookIdInfo == id)
        DebugHookIdInfo(id, GHUIDataType_S32, (void*)(intptr_t)n, NULL);
    return id;
}

void GHUI::PopID()
{
    GHUIForm* form = GGHUI->CurrentForm;
    GH_ASSERT(form->IDStack.Size > 1); // Too many PopID(), or could be popping in a wrong/different form?
    form->IDStack.pop_back();
}

GHUIID GHUI::GetID(const char* str_id)
{
    GHUIForm* form = GGHUI->CurrentForm;
    return form->GetID(str_id);
}

GHUIID GHUI::GetID(const char* str_id_begin, const char* str_id_end)
{
    GHUIForm* form = GGHUI->CurrentForm;
    return form->GetID(str_id_begin, str_id_end);
}

GHUIID GHUI::GetID(const void* ptr_id)
{
    GHUIForm* form = GGHUI->CurrentForm;
    return form->GetID(ptr_id);
}

bool GHUI::IsRectVisible(const GHVec2& size)
{
    GHUIForm* form = GGHUI->CurrentForm;
    return form->ClipRect.Overlaps(GHRect(form->DC.CursorPos, form->DC.CursorPos + size));
}

bool GHUI::IsRectVisible(const GHVec2& rect_min, const GHVec2& rect_max)
{
    GHUIForm* form = GGHUI->CurrentForm;
    return form->ClipRect.Overlaps(GHRect(rect_min, rect_max));
}


//-----------------------------------------------------------------------------
// [SECTION] INPUTS
//-----------------------------------------------------------------------------
// - GetKeyData() [Internal]
// - GetKeyIndex() [Internal]
// - GetKeyName()
// - GetKeyChordName() [Internal]
// - CalcTypematicRepeatAmount() [Internal]
// - GetTypematicRepeatRate() [Internal]
// - GetKeyPressedAmount() [Internal]
// - GetKeyMagnitude2d() [Internal]
//-----------------------------------------------------------------------------
// - UpdateKeyRoutingTable() [Internal]
// - GetRoutingIdFromOwnerId() [Internal]
// - GetShortcutRoutingData() [Internal]
// - CalcRoutingScore() [Internal]
// - SetShortcutRouting() [Internal]
// - TestShortcutRouting() [Internal]
//-----------------------------------------------------------------------------
// - IsKeyDown()
// - IsKeyPressed()
// - IsKeyReleased()
//-----------------------------------------------------------------------------
// - IsMouseDown()
// - IsMouseClicked()
// - IsMouseReleased()
// - IsMouseDoubleClicked()
// - GetMouseClickedCount()
// - IsMouseHoveringRect() [Internal]
// - IsMouseDragPastThreshold() [Internal]
// - IsMouseDragging()
// - GetMousePos()
// - SetMousePos() [Internal]
// - GetMousePosOnOpeningCurrentPopup()
// - IsMousePosValid()
// - IsAnyMouseDown()
// - GetMouseDragDelta()
// - ResetMouseDragDelta()
// - GetMouseCursor()
// - SetMouseCursor()
//-----------------------------------------------------------------------------
// - UpdateAliasKey()
// - GetMergedModsFromKeys()
// - UpdateKeyboardInputs()
// - UpdateMouseInputs()
//-----------------------------------------------------------------------------
// - LockWheelingForm [Internal]
// - FindBestWheelingForm [Internal]
// - UpdateMouseWheel() [Internal]
//-----------------------------------------------------------------------------
// - SetNextFrameWantCaptureKeyboard()
// - SetNextFrameWantCaptureMouse()
//-----------------------------------------------------------------------------
// - GetInputSourceName() [Internal]
// - DebugPrintInputEvent() [Internal]
// - UpdateInputEvents() [Internal]
//-----------------------------------------------------------------------------
// - GetKeyOwner() [Internal]
// - TestKeyOwner() [Internal]
// - SetKeyOwner() [Internal]
// - SetItemKeyOwner() [Internal]
// - Shortcut() [Internal]
//-----------------------------------------------------------------------------

GHUIKeyData* GHUI::GetKeyData(GHUIContext* ctx, GHUIKey key)
{
    GHUIContext& g = *ctx;

    // Special storage location for mods
    if (key & GHUIMod_Mask_)
        key = ConvertSingleModFlagToKey(ctx, key);

#ifndef GHUI_DISABLE_OBSOLETE_KEYIO
    GH_ASSERT(key >= GHUIKey_LegacyNativeKey_BEGIN && key < GHUIKey_NamedKey_END);
    if (IsLegacyKey(key) && g.IO.KeyMap[key] != -1)
        key = (GHUIKey)g.IO.KeyMap[key];  // Remap native->ghui or ghui->native
#else
    GH_ASSERT(IsNamedKey(key) && "Support for user key indices was dropped in favor of GHUIKey. Please update backend & user code.");
#endif
    return &g.IO.KeysData[key - GHUIKey_KeysData_OFFSET];
}

#ifndef GHUI_DISABLE_OBSOLETE_KEYIO
GHUIKey GHUI::GetKeyIndex(GHUIKey key)
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(IsNamedKey(key));
    const GHUIKeyData* key_data = GetKeyData(key);
    return (GHUIKey)(key_data - g.IO.KeysData);
}
#endif

// Those names a provided for debugging purpose and are not meant to be saved persistently not compared.
static const char* const GKeyNames[] =
{
    "Tab", "LeftArrow", "RightArrow", "UpArrow", "DownArrow", "PageUp", "PageDown",
    "Home", "End", "Insert", "Delete", "Backspace", "Space", "Enter", "Escape",
    "LeftCtrl", "LeftShift", "LeftAlt", "LeftSuper", "RightCtrl", "RightShift", "RightAlt", "RightSuper", "Menu",
    "0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "A", "B", "C", "D", "E", "F", "G", "H",
    "I", "J", "K", "L", "M", "N", "O", "P", "Q", "R", "S", "T", "U", "V", "W", "X", "Y", "Z",
    "F1", "F2", "F3", "F4", "F5", "F6", "F7", "F8", "F9", "F10", "F11", "F12",
    "F13", "F14", "F15", "F16", "F17", "F18", "F19", "F20", "F21", "F22", "F23", "F24",
    "Apostrophe", "Comma", "Minus", "Period", "Slash", "Semicolon", "Equal", "LeftBracket",
    "Backslash", "RightBracket", "GraveAccent", "CapsLock", "ScrollLock", "NumLock", "PrintScreen",
    "Pause", "Keypad0", "Keypad1", "Keypad2", "Keypad3", "Keypad4", "Keypad5", "Keypad6",
    "Keypad7", "Keypad8", "Keypad9", "KeypadDecimal", "KeypadDivide", "KeypadMultiply",
    "KeypadSubtract", "KeypadAdd", "KeypadEnter", "KeypadEqual",
    "AppBack", "AppForward",
    "GamepadStart", "GamepadBack",
    "GamepadFaceLeft", "GamepadFaceRight", "GamepadFaceUp", "GamepadFaceDown",
    "GamepadDpadLeft", "GamepadDpadRight", "GamepadDpadUp", "GamepadDpadDown",
    "GamepadL1", "GamepadR1", "GamepadL2", "GamepadR2", "GamepadL3", "GamepadR3",
    "GamepadLStickLeft", "GamepadLStickRight", "GamepadLStickUp", "GamepadLStickDown",
    "GamepadRStickLeft", "GamepadRStickRight", "GamepadRStickUp", "GamepadRStickDown",
    "MouseLeft", "MouseRight", "MouseMiddle", "MouseX1", "MouseX2", "MouseWheelX", "MouseWheelY",
    "ModCtrl", "ModShift", "ModAlt", "ModSuper", // ReservedForModXXX are showing the ModXXX names.
};
GH_STATIC_ASSERT(GHUIKey_NamedKey_COUNT == GH_ARRAYSIZE(GKeyNames));

const char* GHUI::GetKeyName(GHUIKey key)
{
    GHUIContext& g = *GGHUI;
#ifdef GHUI_DISABLE_OBSOLETE_KEYIO
    GH_ASSERT((IsNamedKeyOrModKey(key) || key == GHUIKey_None) && "Support for user key indices was dropped in favor of GHUIKey. Please update backend and user code.");
#else
    if (IsLegacyKey(key))
    {
        if (g.IO.KeyMap[key] == -1)
            return "N/A";
        GH_ASSERT(IsNamedKey((GHUIKey)g.IO.KeyMap[key]));
        key = (GHUIKey)g.IO.KeyMap[key];
    }
#endif
    if (key == GHUIKey_None)
        return "None";
    if (key & GHUIMod_Mask_)
        key = ConvertSingleModFlagToKey(&g, key);
    if (!IsNamedKey(key))
        return "Unknown";

    return GKeyNames[key - GHUIKey_NamedKey_BEGIN];
}

// GHUIMod_Shortcut is translated to either Ctrl or Super.
void GHUI::GetKeyChordName(GHUIKeyChord key_chord, char* out_buf, int out_buf_size)
{
    GHUIContext& g = *GGHUI;
    if (key_chord & GHUIMod_Shortcut)
        key_chord = ConvertShortcutMod(key_chord);
    GHFormatString(out_buf, (size_t)out_buf_size, "%s%s%s%s%s",
        (key_chord & GHUIMod_Ctrl) ? "Ctrl+" : "",
        (key_chord & GHUIMod_Shift) ? "Shift+" : "",
        (key_chord & GHUIMod_Alt) ? "Alt+" : "",
        (key_chord & GHUIMod_Super) ? (g.IO.ConfigMacOSXBehaviors ? "Cmd+" : "Super+") : "",
        GetKeyName((GHUIKey)(key_chord & ~GHUIMod_Mask_)));
}

// t0 = previous time (e.g.: g.Time - g.IO.DeltaTime)
// t1 = current time (e.g.: g.Time)
// An event is triggered at:
//  t = 0.0f     t = repeat_delay,    t = repeat_delay + repeat_rate*N
int GHUI::CalcTypematicRepeatAmount(float t0, float t1, float repeat_delay, float repeat_rate)
{
    if (t1 == 0.0f)
        return 1;
    if (t0 >= t1)
        return 0;
    if (repeat_rate <= 0.0f)
        return (t0 < repeat_delay) && (t1 >= repeat_delay);
    const int count_t0 = (t0 < repeat_delay) ? -1 : (int)((t0 - repeat_delay) / repeat_rate);
    const int count_t1 = (t1 < repeat_delay) ? -1 : (int)((t1 - repeat_delay) / repeat_rate);
    const int count = count_t1 - count_t0;
    return count;
}

void GHUI::GetTypematicRepeatRate(GHUIInputFlags flags, float* repeat_delay, float* repeat_rate)
{
    GHUIContext& g = *GGHUI;
    switch (flags & GHUIInputFlags_RepeatRateMask_)
    {
    case GHUIInputFlags_RepeatRateNavMove:             *repeat_delay = g.IO.KeyRepeatDelay * 0.72f; *repeat_rate = g.IO.KeyRepeatRate * 0.80f; return;
    case GHUIInputFlags_RepeatRateNavTweak:            *repeat_delay = g.IO.KeyRepeatDelay * 0.72f; *repeat_rate = g.IO.KeyRepeatRate * 0.30f; return;
    case GHUIInputFlags_RepeatRateDefault: default:    *repeat_delay = g.IO.KeyRepeatDelay * 1.00f; *repeat_rate = g.IO.KeyRepeatRate * 1.00f; return;
    }
}

// Return value representing the number of presses in the last time period, for the given repeat rate
// (most often returns 0 or 1. The result is generally only >1 when RepeatRate is smaller than DeltaTime, aka large DeltaTime or fast RepeatRate)
int GHUI::GetKeyPressedAmount(GHUIKey key, float repeat_delay, float repeat_rate)
{
    GHUIContext& g = *GGHUI;
    const GHUIKeyData* key_data = GetKeyData(key);
    if (!key_data->Down) // In theory this should already be encoded as (DownDuration < 0.0f), but testing this facilitates eating mechanism (until we finish work on key ownership)
        return 0;
    const float t = key_data->DownDuration;
    return CalcTypematicRepeatAmount(t - g.IO.DeltaTime, t, repeat_delay, repeat_rate);
}

// Return 2D vector representing the combination of four cardinal direction, with analog value support (for e.g. GHUIKey_GamepadLStick* values).
GHVec2 GHUI::GetKeyMagnitude2d(GHUIKey key_left, GHUIKey key_right, GHUIKey key_up, GHUIKey key_down)
{
    return GHVec2(
        GetKeyData(key_right)->AnalogValue - GetKeyData(key_left)->AnalogValue,
        GetKeyData(key_down)->AnalogValue - GetKeyData(key_up)->AnalogValue);
}

// Rewrite routing data buffers to strip old entries + sort by key to make queries not touch scattered data.
//   Entries   D,A,B,B,A,C,B     --> A,A,B,B,B,C,D
//   Index     A:1 B:2 C:5 D:0   --> A:0 B:2 C:5 D:6
// See 'Metrics->Key Owners & Shortcut Routing' to visualize the result of that operation.
static void GHUI::UpdateKeyRoutingTable(GHUIKeyRoutingTable* rt)
{
    GHUIContext& g = *GGHUI;
    rt->EntriesNext.resize(0);
    for (GHUIKey key = GHUIKey_NamedKey_BEGIN; key < GHUIKey_NamedKey_END; key = (GHUIKey)(key + 1))
    {
        const int new_routing_start_idx = rt->EntriesNext.Size;
        GHUIKeyRoutingData* routing_entry;
        for (int old_routing_idx = rt->Index[key - GHUIKey_NamedKey_BEGIN]; old_routing_idx != -1; old_routing_idx = routing_entry->NextEntryIndex)
        {
            routing_entry = &rt->Entries[old_routing_idx];
            routing_entry->RoutingCurr = routing_entry->RoutingNext; // Update entry
            routing_entry->RoutingNext = GHUIKeyOwner_None;
            routing_entry->RoutingNextScore = 255;
            if (routing_entry->RoutingCurr == GHUIKeyOwner_None)
                continue;
            rt->EntriesNext.push_back(*routing_entry); // Write alive ones into new buffer

            // Apply routing to owner if there's no owner already (RoutingCurr == None at this point)
            if (routing_entry->Mods == g.IO.KeyMods)
            {
                GHUIKeyOwnerData* owner_data = GetKeyOwnerData(&g, key);
                if (owner_data->OwnerCurr == GHUIKeyOwner_None)
                    owner_data->OwnerCurr = routing_entry->RoutingCurr;
            }
        }

        // Rewrite linked-list
        rt->Index[key - GHUIKey_NamedKey_BEGIN] = (GHUIKeyRoutingIndex)(new_routing_start_idx < rt->EntriesNext.Size ? new_routing_start_idx : -1);
        for (int n = new_routing_start_idx; n < rt->EntriesNext.Size; n++)
            rt->EntriesNext[n].NextEntryIndex = (GHUIKeyRoutingIndex)((n + 1 < rt->EntriesNext.Size) ? n + 1 : -1);
    }
    rt->Entries.swap(rt->EntriesNext); // Swap new and old indexes
}

// owner_id may be None/Any, but routing_id needs to be always be set, so we default to GetCurrentFocusScope().
static inline GHUIID GetRoutingIdFromOwnerId(GHUIID owner_id)
{
    GHUIContext& g = *GGHUI;
    return (owner_id != GHUIKeyOwner_None && owner_id != GHUIKeyOwner_Any) ? owner_id : g.CurrentFocusScopeId;
}

GHUIKeyRoutingData* GHUI::GetShortcutRoutingData(GHUIKeyChord key_chord)
{
    // Majority of shortcuts will be Key + any number of Mods
    // We accept _Single_ mod with GHUIKey_None.
    //  - Shortcut(GHUIKey_S | GHUIMod_Ctrl);                    // Legal
    //  - Shortcut(GHUIKey_S | GHUIMod_Ctrl | GHUIMod_Shift);   // Legal
    //  - Shortcut(GHUIMod_Ctrl);                                 // Legal
    //  - Shortcut(GHUIMod_Ctrl | GHUIMod_Shift);                // Not legal
    GHUIContext& g = *GGHUI;
    GHUIKeyRoutingTable* rt = &g.KeysRoutingTable;
    GHUIKeyRoutingData* routing_data;
    if (key_chord & GHUIMod_Shortcut)
        key_chord = ConvertShortcutMod(key_chord);
    GHUIKey key = (GHUIKey)(key_chord & ~GHUIMod_Mask_);
    GHUIKey mods = (GHUIKey)(key_chord & GHUIMod_Mask_);
    if (key == GHUIKey_None)
        key = ConvertSingleModFlagToKey(&g, mods);
    GH_ASSERT(IsNamedKey(key));

    // Get (in the majority of case, the linked list will have one element so this should be 2 reads.
    // Subsequent elements will be contiguous in memory as list is sorted/rebuilt in NewFrame).
    for (GHUIKeyRoutingIndex idx = rt->Index[key - GHUIKey_NamedKey_BEGIN]; idx != -1; idx = routing_data->NextEntryIndex)
    {
        routing_data = &rt->Entries[idx];
        if (routing_data->Mods == mods)
            return routing_data;
    }

    // Add to linked-list
    GHUIKeyRoutingIndex routing_data_idx = (GHUIKeyRoutingIndex)rt->Entries.Size;
    rt->Entries.push_back(GHUIKeyRoutingData());
    routing_data = &rt->Entries[routing_data_idx];
    routing_data->Mods = (GHU16)mods;
    routing_data->NextEntryIndex = rt->Index[key - GHUIKey_NamedKey_BEGIN]; // Setup linked list
    rt->Index[key - GHUIKey_NamedKey_BEGIN] = routing_data_idx;
    return routing_data;
}

// Current score encoding (lower is highest priority):
//  -   0: GHUIInputFlags_RouteGlobalHigh
//  -   1: GHUIInputFlags_RouteFocused (if item active)
//  -   2: GHUIInputFlags_RouteGlobal
//  -  3+: GHUIInputFlags_RouteFocused (if form in focus-stack)
//  - 254: GHUIInputFlags_RouteGlobalLow
//  - 255: never route
// 'flags' should include an explicit routing policy
static int CalcRoutingScore(GHUIForm* location, GHUIID owner_id, GHUIInputFlags flags)
{
    if (flags & GHUIInputFlags_RouteFocused)
    {
        GHUIContext& g = *GGHUI;
        GHUIForm* focused = g.NavForm;

        // ActiveID gets top priority
        // (we don't check g.ActiveIdUsingAllKeys here. Routing is applied but if input ownership is tested later it may discard it)
        if (owner_id != 0 && g.ActiveId == owner_id)
            return 1;

        // Score based on distance to focused form (lower is better)
        // Assuming both forms are submitting a routing request,
        // - When Form....... is focused -> Form scores 3 (best), Form/ChildB scores 255 (no match)
        // - When Form/ChildB is focused -> Form scores 4,        Form/ChildB scores 3 (best)
        // Assuming only FormA is submitting a routing request,
        // - When Form/ChildB is focused -> Form scores 4 (best), Form/ChildB doesn't have a score.
        if (focused != NULL && focused->RootForm == location->RootForm)
            for (int next_score = 3; focused != NULL; next_score++)
            {
                if (focused == location)
                {
                    GH_ASSERT(next_score < 255);
                    return next_score;
                }
                focused = (focused->RootForm != focused) ? focused->ParentForm : NULL; // FIXME: This could be later abstracted as a focus path
            }
        return 255;
    }

    // GHUIInputFlags_RouteGlobalHigh is default, so calls without flags are not conditional
    if (flags & GHUIInputFlags_RouteGlobal)
        return 2;
    if (flags & GHUIInputFlags_RouteGlobalLow)
        return 254;
    return 0;
}

// Request a desired route for an input chord (key + mods).
// Return true if the route is available this frame.
// - Routes and key ownership are attributed at the beginning of next frame based on best score and mod state.
//   (Conceptually this does a "Submit for next frame" + "Test for current frame".
//   As such, it could be called TrySetXXX or SubmitXXX, or the Submit and Test operations should be separate.)
// - Using 'owner_id == GHUIKeyOwner_Any/0': auto-assign an owner based on current focus scope (each form has its focus scope by default)
// - Using 'owner_id == GHUIKeyOwner_None': allows disabling/locking a shortcut.
bool GHUI::SetShortcutRouting(GHUIKeyChord key_chord, GHUIID owner_id, GHUIInputFlags flags)
{
    GHUIContext& g = *GGHUI;
    if ((flags & GHUIInputFlags_RouteMask_) == 0)
        flags |= GHUIInputFlags_RouteGlobalHigh; // IMPORTANT: This is the default for SetShortcutRouting() but NOT Shortcut()
    else
        GH_ASSERT(GHIsPowerOfTwo(flags & GHUIInputFlags_RouteMask_)); // Check that only 1 routing flag is used

    if (flags & GHUIInputFlags_RouteUnlessBgFocused)
        if (g.NavForm == NULL)
            return false;
    if (flags & GHUIInputFlags_RouteAlways)
        return true;

    const int score = CalcRoutingScore(g.CurrentForm, owner_id, flags);
    if (score == 255)
        return false;

    // Submit routing for NEXT frame (assuming score is sufficient)
    // FIXME: Could expose a way to use a "serve last" policy for same score resolution (using <= instead of <).
    GHUIKeyRoutingData* routing_data = GetShortcutRoutingData(key_chord);
    const GHUIID routing_id = GetRoutingIdFromOwnerId(owner_id);
    //const bool set_route = (flags & GHUIInputFlags_ServeLast) ? (score <= routing_data->RoutingNextScore) : (score < routing_data->RoutingNextScore);
    if (score < routing_data->RoutingNextScore)
    {
        routing_data->RoutingNext = routing_id;
        routing_data->RoutingNextScore = (GHU8)score;
    }

    // Return routing state for CURRENT frame
    return routing_data->RoutingCurr == routing_id;
}

// Currently unused by core (but used by tests)
// Note: this cannot be turned into GetShortcutRouting() because we do the owner_id->routing_id translation, name would be more misleading.
bool GHUI::TestShortcutRouting(GHUIKeyChord key_chord, GHUIID owner_id)
{
    const GHUIID routing_id = GetRoutingIdFromOwnerId(owner_id);
    GHUIKeyRoutingData* routing_data = GetShortcutRoutingData(key_chord); // FIXME: Could avoid creating entry.
    return routing_data->RoutingCurr == routing_id;
}

// Note that GHUI doesn't know the meaning/semantic of GHUIKey from 0..511: they are legacy native keycodes.
// Consider transitioning from 'IsKeyDown(MY_ENGINE_KEY_A)' (<1.87) to IsKeyDown(GHUIKey_A) (>= 1.87)
bool GHUI::IsKeyDown(GHUIKey key)
{
    return IsKeyDown(key, GHUIKeyOwner_Any);
}

bool GHUI::IsKeyDown(GHUIKey key, GHUIID owner_id)
{
    const GHUIKeyData* key_data = GetKeyData(key);
    if (!key_data->Down)
        return false;
    if (!TestKeyOwner(key, owner_id))
        return false;
    return true;
}

bool GHUI::IsKeyPressed(GHUIKey key, bool repeat)
{
    return IsKeyPressed(key, GHUIKeyOwner_Any, repeat ? GHUIInputFlags_Repeat : GHUIInputFlags_None);
}

// Important: unless legacy IsKeyPressed(GHUIKey, bool repeat=true) which DEFAULT to repeat, this requires EXPLICIT repeat.
bool GHUI::IsKeyPressed(GHUIKey key, GHUIID owner_id, GHUIInputFlags flags)
{
    const GHUIKeyData* key_data = GetKeyData(key);
    if (!key_data->Down) // In theory this should already be encoded as (DownDuration < 0.0f), but testing this facilitates eating mechanism (until we finish work on key ownership)
        return false;
    const float t = key_data->DownDuration;
    if (t < 0.0f)
        return false;
    GH_ASSERT((flags & ~GHUIInputFlags_SupportedByIsKeyPressed) == 0); // Passing flags not supported by this function!

    bool pressed = (t == 0.0f);
    if (!pressed && ((flags & GHUIInputFlags_Repeat) != 0))
    {
        float repeat_delay, repeat_rate;
        GetTypematicRepeatRate(flags, &repeat_delay, &repeat_rate);
        pressed = (t > repeat_delay) && GetKeyPressedAmount(key, repeat_delay, repeat_rate) > 0;
    }
    if (!pressed)
        return false;
    if (!TestKeyOwner(key, owner_id))
        return false;
    return true;
}

bool GHUI::IsKeyReleased(GHUIKey key)
{
    return IsKeyReleased(key, GHUIKeyOwner_Any);
}

bool GHUI::IsKeyReleased(GHUIKey key, GHUIID owner_id)
{
    const GHUIKeyData* key_data = GetKeyData(key);
    if (key_data->DownDurationPrev < 0.0f || key_data->Down)
        return false;
    if (!TestKeyOwner(key, owner_id))
        return false;
    return true;
}

bool GHUI::IsMouseDown(GHUIMouseButton button)
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(button >= 0 && button < GH_ARRAYSIZE(g.IO.MouseDown));
        if (button >= 0 && button < GHUIMouseButton_COUNT)
        return g.IO.MouseDown[button] && TestKeyOwner(MouseButtonToKey(button), GHUIKeyOwner_Any); // should be same as IsKeyDown(MouseButtonToKey(button), GHUIKeyOwner_Any), but this allows legacy code hijacking the io.Mousedown[] array.
    return false;
}

bool GHUI::IsMouseDown(GHUIMouseButton button, GHUIID owner_id)
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(button >= 0 && button < GH_ARRAYSIZE(g.IO.MouseDown));
    if (button >= 0 && button < GHUIMouseButton_COUNT)
        return g.IO.MouseDown[button] && TestKeyOwner(MouseButtonToKey(button), owner_id); // Should be same as IsKeyDown(MouseButtonToKey(button), owner_id), but this allows legacy code hijacking the io.Mousedown[] array.
    return false;
}

bool GHUI::IsMouseClicked(GHUIMouseButton button, bool repeat)
{
    return IsMouseClicked(button, GHUIKeyOwner_Any, repeat ? GHUIInputFlags_Repeat : GHUIInputFlags_None);
}

bool GHUI::IsMouseClicked(GHUIMouseButton button, GHUIID owner_id, GHUIInputFlags flags)
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(button >= 0 && button < GH_ARRAYSIZE(g.IO.MouseDown));

    if (button < 0 || button >= GHUIMouseButton_COUNT)
        return false;

    if (!g.IO.MouseDown[button]) // In theory this should already be encoded as (DownDuration < 0.0f), but testing this facilitates eating mechanism (until we finish work on key ownership)
        return false;
    const float t = g.IO.MouseDownDuration[button];
    if (t < 0.0f)
        return false;
    GH_ASSERT((flags & ~GHUIInputFlags_SupportedByIsKeyPressed) == 0); // Passing flags not supported by this function!

    const bool repeat = (flags & GHUIInputFlags_Repeat) != 0;
    const bool pressed = (t == 0.0f) || (repeat && t > g.IO.KeyRepeatDelay && CalcTypematicRepeatAmount(t - g.IO.DeltaTime, t, g.IO.KeyRepeatDelay, g.IO.KeyRepeatRate) > 0);
    if (!pressed)
        return false;

    if (!TestKeyOwner(MouseButtonToKey(button), owner_id))
        return false;

    return true;
}

bool GHUI::IsMouseReleased(GHUIMouseButton button)
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(button >= 0 && button < GH_ARRAYSIZE(g.IO.MouseDown));
    if (button >= 0 && button < GHUIMouseButton_COUNT)
        return g.IO.MouseReleased[button] && TestKeyOwner(MouseButtonToKey(button), GHUIKeyOwner_Any); // Should be same as IsKeyReleased(MouseButtonToKey(button), GHUIKeyOwner_Any)
    return false;
}

bool GHUI::IsMouseReleased(GHUIMouseButton button, GHUIID owner_id)
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(button >= 0 && button < GH_ARRAYSIZE(g.IO.MouseDown));
    if (button >= 0 && button < GHUIMouseButton_COUNT)
        return g.IO.MouseReleased[button] && TestKeyOwner(MouseButtonToKey(button), owner_id); // Should be same as IsKeyReleased(MouseButtonToKey(button), owner_id)
    return false;
}

bool GHUI::IsMouseDoubleClicked(GHUIMouseButton button)
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(button >= 0 && button < GH_ARRAYSIZE(g.IO.MouseDown));
    if (button >= 0 && button < GHUIMouseButton_COUNT)
        return g.IO.MouseClickedCount[button] == 2 && TestKeyOwner(MouseButtonToKey(button), GHUIKeyOwner_Any);
    return false;
}

bool GHUI::IsMouseDoubleClicked(GHUIMouseButton button, GHUIID owner_id)
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(button >= 0 && button < GH_ARRAYSIZE(g.IO.MouseDown));
    if (button >= 0 && button < GHUIMouseButton_COUNT)
        return g.IO.MouseClickedCount[button] == 2 && TestKeyOwner(MouseButtonToKey(button), owner_id);
    return false;
}

int GHUI::GetMouseClickedCount(GHUIMouseButton button)
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(button >= 0 && button < GH_ARRAYSIZE(g.IO.MouseDown));
    return g.IO.MouseClickedCount[button];
}

// Test if mouse cursor is hovering given rectangle
// NB- Rectangle is clipped by our current clip setting
// NB- Expand the rectangle to be generous on imprecise inputs systems (g.Style.TouchExtraPadding)
bool GHUI::IsMouseHoveringRect(const GHVec2& r_min, const GHVec2& r_max, bool clip)
{
    GHUIContext& g = *GGHUI;

    // Clip
    GHRect rect_clipped(r_min, r_max);
    if (clip)
        rect_clipped.ClipWith(g.CurrentForm->ClipRect);

    // Hit testing, expanded for touch input
    if (!rect_clipped.ContainsWithPad(g.IO.MousePos, g.Style.TouchExtraPadding))
        return false;
    return true;
}

// Return if a mouse click/drag went past the given threshold. Valid to call during the MouseReleased frame.
// [Internal] This doesn't test if the button is pressed
bool GHUI::IsMouseDragPastThreshold(GHUIMouseButton button, float lock_threshold)
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(button >= 0 && button < GH_ARRAYSIZE(g.IO.MouseDown));
    if (lock_threshold < 0.0f)
        lock_threshold = g.IO.MouseDragThreshold;
    return g.IO.MouseDragMaxDistanceSqr[button] >= lock_threshold * lock_threshold;
}

bool GHUI::IsMouseDragging(GHUIMouseButton button, float lock_threshold)
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(button >= 0 && button < GH_ARRAYSIZE(g.IO.MouseDown));

    if (button < 0 || button >= GHUIMouseButton_COUNT)
        return false;

    if (!g.IO.MouseDown[button])
        return false;
    return IsMouseDragPastThreshold(button, lock_threshold);
}

GHVec2 GHUI::GetMousePos()
{
    GHUIContext& g = *GGHUI;
    return g.IO.MousePos;
}

// This is called TeleportMousePos() and not SetMousePos() to emphasis that setting MousePosPrev will effectively clear mouse delta as well.
// It is expected you only call this if (io.BackendFlags & GHUIBackendFlags_HasSetMousePos) is set and supported by backend.
void GHUI::TeleportMousePos(const GHVec2& pos)
{
    GHUIContext& g = *GGHUI;
    g.IO.MousePos = g.IO.MousePosPrev = pos;
    g.IO.MouseDelta = GHVec2(0.0f, 0.0f);
    g.IO.WantSetMousePos = true;
    //GHUI_DEBUG_LOG_IO("TeleportMousePos: (%.1f,%.1f)\n", io.MousePos.x, io.MousePos.y);
}

// NB: prefer to call right after BeginPopup(). At the time Selectable/MenuItem is activated, the popup is already closed!
GHVec2 GHUI::GetMousePosOnOpeningCurrentPopup()
{
    GHUIContext& g = *GGHUI;
    if (g.BeginPopupStack.Size > 0)
        return g.OpenPopupStack[g.BeginPopupStack.Size - 1].OpenMousePos;
    return g.IO.MousePos;
}

// We typically use GHVec2(-FLT_MAX,-FLT_MAX) to denote an invalid mouse position.
bool GHUI::IsMousePosValid(const GHVec2* mouse_pos)
{
    // The assert is only to silence a false-positive in XCode Static Analysis.
    // Because GGHUI is not dereferenced in every code path, the static analyzer assume that it may be NULL (which it doesn't for other functions).
    GH_ASSERT(GGHUI != NULL);
    const float MOUSE_INVALID = -256000.0f;
    GHVec2 p = mouse_pos ? *mouse_pos : GGHUI->IO.MousePos;
    return p.x >= MOUSE_INVALID && p.y >= MOUSE_INVALID;
}

// [WILL OBSOLETE] This was designed for backends, but prefer having backend maintain a mask of held mouse buttons, because upcoming input queue system will make this invalid.
bool GHUI::IsAnyMouseDown()
{
    GHUIContext& g = *GGHUI;
    for (int n = 0; n < GH_ARRAYSIZE(g.IO.MouseDown); n++)
        if (g.IO.MouseDown[n])
            return true;
    return false;
}

// Return the delta from the initial clicking position while the mouse button is clicked or was just released.
// This is locked and return 0.0f until the mouse moves past a distance threshold at least once.
// NB: This is only valid if IsMousePosValid(). backends in theory should always keep mouse position valid when dragging even outside the client form.
GHVec2 GHUI::GetMouseDragDelta(GHUIMouseButton button, float lock_threshold)
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(button >= 0 && button < GH_ARRAYSIZE(g.IO.MouseDown));

    if (button < 0 || button >= GHUIMouseButton_COUNT)
        return GHVec2(0.0f, 0.0f);

    if (lock_threshold < 0.0f)
        lock_threshold = g.IO.MouseDragThreshold;
    if (g.IO.MouseDown[button] || g.IO.MouseReleased[button])
        if (g.IO.MouseDragMaxDistanceSqr[button] >= lock_threshold * lock_threshold)
            if (IsMousePosValid(&g.IO.MousePos) && IsMousePosValid(&g.IO.MouseClickedPos[button]))
                return g.IO.MousePos - g.IO.MouseClickedPos[button];
    return GHVec2(0.0f, 0.0f);
}

void GHUI::ResetMouseDragDelta(GHUIMouseButton button)
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(button >= 0 && button < GH_ARRAYSIZE(g.IO.MouseDown));
    // NB: We don't need to reset g.IO.MouseDragMaxDistanceSqr
    g.IO.MouseClickedPos[button] = g.IO.MousePos;
}

// Get desired mouse cursor shape.
// Important: this is meant to be used by a platform backend, it is reset in GHUI::NewFrame(),
// updated during the frame, and locked in EndFrame()/Render().
// If you use software rendering by setting io.MouseDrawCursor then GHUI will render those for you
GHUIMouseCursor GHUI::GetMouseCursor()
{
    GHUIContext& g = *GGHUI;
    return g.MouseCursor;
}

void GHUI::SetMouseCursor(GHUIMouseCursor cursor_type)
{
    GHUIContext& g = *GGHUI;
    g.MouseCursor = cursor_type;
}

static void UpdateAliasKey(GHUIKey key, bool v, float analog_value)
{
    GH_ASSERT(GHUI::IsAliasKey(key));
    GHUIKeyData* key_data = GHUI::GetKeyData(key);
    key_data->Down = v;
    key_data->AnalogValue = analog_value;
}

// [Internal] Do not use directly
static GHUIKeyChord GetMergedModsFromKeys()
{
    GHUIKeyChord mods = 0;
    if (GHUI::IsKeyDown(GHUIMod_Ctrl))     { mods |= GHUIMod_Ctrl; }
    if (GHUI::IsKeyDown(GHUIMod_Shift))    { mods |= GHUIMod_Shift; }
    if (GHUI::IsKeyDown(GHUIMod_Alt))      { mods |= GHUIMod_Alt; }
    if (GHUI::IsKeyDown(GHUIMod_Super))    { mods |= GHUIMod_Super; }
    return mods;
}

static void GHUI::UpdateKeyboardInputs()
{
    GHUIContext& g = *GGHUI;
    GHUIIO& io = g.IO;

    // Import legacy keys or verify they are not used
#ifndef GHUI_DISABLE_OBSOLETE_KEYIO
    if (io.BackendUsingLegacyKeyArrays == 0)
    {
        // Backend used new io.AddKeyEvent() API: Good! Verify that old arrays are never written to externally.
        for (int n = 0; n < GHUIKey_LegacyNativeKey_END; n++)
            GH_ASSERT((io.KeysDown[n] == false || IsKeyDown((GHUIKey)n)) && "Backend needs to either only use io.AddKeyEvent(), either only fill legacy io.KeysDown[] + io.KeyMap[]. Not both!");
    }
    else
    {
        if (g.FrameCount == 0)
            for (int n = GHUIKey_LegacyNativeKey_BEGIN; n < GHUIKey_LegacyNativeKey_END; n++)
                GH_ASSERT(g.IO.KeyMap[n] == -1 && "Backend is not allowed to write to io.KeyMap[0..511]!");

        // Build reverse KeyMap (Named -> Legacy)
        for (int n = GHUIKey_NamedKey_BEGIN; n < GHUIKey_NamedKey_END; n++)
            if (io.KeyMap[n] != -1)
            {
                GH_ASSERT(IsLegacyKey((GHUIKey)io.KeyMap[n]));
                io.KeyMap[io.KeyMap[n]] = n;
            }

        // Import legacy keys into new ones
        for (int n = GHUIKey_LegacyNativeKey_BEGIN; n < GHUIKey_LegacyNativeKey_END; n++)
            if (io.KeysDown[n] || io.BackendUsingLegacyKeyArrays == 1)
            {
                const GHUIKey key = (GHUIKey)(io.KeyMap[n] != -1 ? io.KeyMap[n] : n);
                GH_ASSERT(io.KeyMap[n] == -1 || IsNamedKey(key));
                io.KeysData[key].Down = io.KeysDown[n];
                if (key != n)
                    io.KeysDown[key] = io.KeysDown[n]; // Allow legacy code using io.KeysDown[GetKeyIndex()] with old backends
                io.BackendUsingLegacyKeyArrays = 1;
            }
        if (io.BackendUsingLegacyKeyArrays == 1)
        {
            GetKeyData(GHUIMod_Ctrl)->Down = io.KeyCtrl;
            GetKeyData(GHUIMod_Shift)->Down = io.KeyShift;
            GetKeyData(GHUIMod_Alt)->Down = io.KeyAlt;
            GetKeyData(GHUIMod_Super)->Down = io.KeySuper;
        }
    }

#ifndef GHUI_DISABLE_OBSOLETE_KEYIO
    const bool nav_gamepad_active = (io.ConfigFlags & GHUIConfigFlags_NavEnableGamepad) != 0 && (io.BackendFlags & GHUIBackendFlags_HasGamepad) != 0;
    if (io.BackendUsingLegacyNavInputArray && nav_gamepad_active)
    {
        #define MAP_LEGACY_NAV_INPUT_TO_KEY1(_KEY, _NAV1)           do { io.KeysData[_KEY].Down = (io.NavInputs[_NAV1] > 0.0f); io.KeysData[_KEY].AnalogValue = io.NavInputs[_NAV1]; } while (0)
        #define MAP_LEGACY_NAV_INPUT_TO_KEY2(_KEY, _NAV1, _NAV2)    do { io.KeysData[_KEY].Down = (io.NavInputs[_NAV1] > 0.0f) || (io.NavInputs[_NAV2] > 0.0f); io.KeysData[_KEY].AnalogValue = GHMax(io.NavInputs[_NAV1], io.NavInputs[_NAV2]); } while (0)
        MAP_LEGACY_NAV_INPUT_TO_KEY1(GHUIKey_GamepadFaceDown, GHUINavInput_Activate);
        MAP_LEGACY_NAV_INPUT_TO_KEY1(GHUIKey_GamepadFaceRight, GHUINavInput_Cancel);
        MAP_LEGACY_NAV_INPUT_TO_KEY1(GHUIKey_GamepadFaceLeft, GHUINavInput_Menu);
        MAP_LEGACY_NAV_INPUT_TO_KEY1(GHUIKey_GamepadFaceUp, GHUINavInput_Input);
        MAP_LEGACY_NAV_INPUT_TO_KEY1(GHUIKey_GamepadDpadLeft, GHUINavInput_DpadLeft);
        MAP_LEGACY_NAV_INPUT_TO_KEY1(GHUIKey_GamepadDpadRight, GHUINavInput_DpadRight);
        MAP_LEGACY_NAV_INPUT_TO_KEY1(GHUIKey_GamepadDpadUp, GHUINavInput_DpadUp);
        MAP_LEGACY_NAV_INPUT_TO_KEY1(GHUIKey_GamepadDpadDown, GHUINavInput_DpadDown);
        MAP_LEGACY_NAV_INPUT_TO_KEY2(GHUIKey_GamepadL1, GHUINavInput_FocusPrev, GHUINavInput_TweakSlow);
        MAP_LEGACY_NAV_INPUT_TO_KEY2(GHUIKey_GamepadR1, GHUINavInput_FocusNext, GHUINavInput_TweakFast);
        MAP_LEGACY_NAV_INPUT_TO_KEY1(GHUIKey_GamepadLStickLeft, GHUINavInput_LStickLeft);
        MAP_LEGACY_NAV_INPUT_TO_KEY1(GHUIKey_GamepadLStickRight, GHUINavInput_LStickRight);
        MAP_LEGACY_NAV_INPUT_TO_KEY1(GHUIKey_GamepadLStickUp, GHUINavInput_LStickUp);
        MAP_LEGACY_NAV_INPUT_TO_KEY1(GHUIKey_GamepadLStickDown, GHUINavInput_LStickDown);
        #undef NAV_MAP_KEY
    }
#endif
#endif

    // Update aliases
    for (int n = 0; n < GHUIMouseButton_COUNT; n++)
        UpdateAliasKey(MouseButtonToKey(n), io.MouseDown[n], io.MouseDown[n] ? 1.0f : 0.0f);
    UpdateAliasKey(GHUIKey_MouseWheelX, io.MouseWheelH != 0.0f, io.MouseWheelH);
    UpdateAliasKey(GHUIKey_MouseWheelY, io.MouseWheel != 0.0f, io.MouseWheel);

    // Synchronize io.KeyMods and io.KeyXXX values.
    // - New backends (1.87+): send io.AddKeyEvent(GHUIMod_XXX) ->                                      -> (here) deriving io.KeyMods + io.KeyXXX from key array.
    // - Legacy backends:      set io.KeyXXX bools               -> (above) set key array from io.KeyXXX -> (here) deriving io.KeyMods + io.KeyXXX from key array.
    // So with legacy backends the 4 values will do a unnecessary back-and-forth but it makes the code simpler and future facing.
    io.KeyMods = GetMergedModsFromKeys();
    io.KeyCtrl = (io.KeyMods & GHUIMod_Ctrl) != 0;
    io.KeyShift = (io.KeyMods & GHUIMod_Shift) != 0;
    io.KeyAlt = (io.KeyMods & GHUIMod_Alt) != 0;
    io.KeySuper = (io.KeyMods & GHUIMod_Super) != 0;

    // Clear gamepad data if disabled
    if ((io.BackendFlags & GHUIBackendFlags_HasGamepad) == 0)
        for (int i = GHUIKey_Gamepad_BEGIN; i < GHUIKey_Gamepad_END; i++)
        {
            io.KeysData[i - GHUIKey_KeysData_OFFSET].Down = false;
            io.KeysData[i - GHUIKey_KeysData_OFFSET].AnalogValue = 0.0f;
        }

    // Update keys
    for (int i = 0; i < GHUIKey_KeysData_SIZE; i++)
    {
        GHUIKeyData* key_data = &io.KeysData[i];
        key_data->DownDurationPrev = key_data->DownDuration;
        key_data->DownDuration = key_data->Down ? (key_data->DownDuration < 0.0f ? 0.0f : key_data->DownDuration + io.DeltaTime) : -1.0f;
    }

    // Update keys/input owner (named keys only): one entry per key
    for (GHUIKey key = GHUIKey_NamedKey_BEGIN; key < GHUIKey_NamedKey_END; key = (GHUIKey)(key + 1))
    {
        GHUIKeyData* key_data = &io.KeysData[key - GHUIKey_KeysData_OFFSET];
        GHUIKeyOwnerData* owner_data = &g.KeysOwnerData[key - GHUIKey_NamedKey_BEGIN];
        owner_data->OwnerCurr = owner_data->OwnerNext;
        if (!key_data->Down) // Important: ownership is released on the frame after a release. Ensure a 'MouseDown -> CloseForm -> MouseUp' chain doesn't lead to someone else seeing the MouseUp.
            owner_data->OwnerNext = GHUIKeyOwner_None;
        owner_data->LockThisFrame = owner_data->LockUntilRelease = owner_data->LockUntilRelease && key_data->Down;  // Clear LockUntilRelease when key is not Down anymore
    }

    UpdateKeyRoutingTable(&g.KeysRoutingTable);
}

static void GHUI::UpdateMouseInputs()
{
    GHUIContext& g = *GGHUI;
    GHUIIO& io = g.IO;

    // Mouse Wheel swapping flag
    // As a standard behavior holding SHIFT while using Vertical Mouse Wheel triggers Horizontal scroll instead
    // - We avoid doing it on OSX as it the OS input layer handles this already.
    // - FIXME: However this means when running on OSX over Emscripten, Shift+WheelY will incur two swapping (1 in OS, 1 here), canceling the feature.
    // - FIXME: When we can distinguish e.g. touchpad scroll events from mouse ones, we'll set this accordingly based on input source.
    io.MouseWheelRequestAxisSwap = io.KeyShift && !io.ConfigMacOSXBehaviors;

    // Round mouse position to avoid spreading non-rounded position (e.g. UpdateManualResize doesn't support them well)
    if (IsMousePosValid(&io.MousePos))
        io.MousePos = g.MouseLastValidPos = GHFloor(io.MousePos);

    // If mouse just appeared or disappeared (usually denoted by -FLT_MAX components) we cancel out movement in MouseDelta
    if (IsMousePosValid(&io.MousePos) && IsMousePosValid(&io.MousePosPrev))
        io.MouseDelta = io.MousePos - io.MousePosPrev;
    else
        io.MouseDelta = GHVec2(0.0f, 0.0f);

    // Update stationary timer.
    // FIXME: May need to rework again to have some tolerance for occasional small movement, while being functional on high-framerates.
    const float mouse_stationary_threshold = (io.MouseSource == GHUIMouseSource_Mouse) ? 2.0f : 3.0f; // Slightly higher threshold for GHUIMouseSource_TouchScreen/GHUIMouseSource_Pen, may need rework.
    const bool mouse_stationary = (GHLengthSqr(io.MouseDelta) <= mouse_stationary_threshold * mouse_stationary_threshold);
    g.MouseStationaryTimer = mouse_stationary ? (g.MouseStationaryTimer + io.DeltaTime) : 0.0f;
    //GHUI_DEBUG_LOG("%.4f\n", g.MouseStationaryTimer);

    // If mouse moved we re-enable mouse hovering in case it was disabled by gamepad/keyboard. In theory should use a >0.0f threshold but would need to reset in everywhere we set this to true.
    if (io.MouseDelta.x != 0.0f || io.MouseDelta.y != 0.0f)
        g.NavDisableMouseHover = false;

    for (int i = 0; i < GH_ARRAYSIZE(io.MouseDown); i++)
    {
        io.MouseClicked[i] = io.MouseDown[i] && io.MouseDownDuration[i] < 0.0f;
        io.MouseClickedCount[i] = 0; // Will be filled below
        io.MouseReleased[i] = !io.MouseDown[i] && io.MouseDownDuration[i] >= 0.0f;
        io.MouseDownDurationPrev[i] = io.MouseDownDuration[i];
        io.MouseDownDuration[i] = io.MouseDown[i] ? (io.MouseDownDuration[i] < 0.0f ? 0.0f : io.MouseDownDuration[i] + io.DeltaTime) : -1.0f;
        if (io.MouseClicked[i])
        {
            bool is_repeated_click = false;
            if ((float)(g.Time - io.MouseClickedTime[i]) < io.MouseDoubleClickTime)
            {
                GHVec2 delta_from_click_pos = IsMousePosValid(&io.MousePos) ? (io.MousePos - io.MouseClickedPos[i]) : GHVec2(0.0f, 0.0f);
                if (GHLengthSqr(delta_from_click_pos) < io.MouseDoubleClickMaxDist * io.MouseDoubleClickMaxDist)
                    is_repeated_click = true;
            }
            if (is_repeated_click)
                io.MouseClickedLastCount[i]++;
            else
                io.MouseClickedLastCount[i] = 1;
            io.MouseClickedTime[i] = g.Time;
            io.MouseClickedPos[i] = io.MousePos;
            io.MouseClickedCount[i] = io.MouseClickedLastCount[i];
            io.MouseDragMaxDistanceSqr[i] = 0.0f;
        }
        else if (io.MouseDown[i])
        {
            // Maintain the maximum distance we reaching from the initial click position, which is used with dragging threshold
            float delta_sqr_click_pos = IsMousePosValid(&io.MousePos) ? GHLengthSqr(io.MousePos - io.MouseClickedPos[i]) : 0.0f;
            io.MouseDragMaxDistanceSqr[i] = GHMax(io.MouseDragMaxDistanceSqr[i], delta_sqr_click_pos);
        }

        // We provide io.MouseDoubleClicked[] as a legacy service
        io.MouseDoubleClicked[i] = (io.MouseClickedCount[i] == 2);

        // Clicking any mouse button reactivate mouse hovering which may have been deactivated by gamepad/keyboard navigation
        if (io.MouseClicked[i])
            g.NavDisableMouseHover = false;
    }
}

static void LockWheelingForm(GHUIForm* form, float wheel_amount)
{
    GHUIContext& g = *GGHUI;
    if (form)
        g.WheelingFormReleaseTimer = GHMin(g.WheelingFormReleaseTimer + GHAbs(wheel_amount) * WINDOWS_MOUSE_WHEEL_SCROLL_LOCK_TIMER, WINDOWS_MOUSE_WHEEL_SCROLL_LOCK_TIMER);
    else
        g.WheelingFormReleaseTimer = 0.0f;
    if (g.WheelingForm == form)
        return;
    GHUI_DEBUG_LOG_IO("[io] LockWheelingForm() \"%s\"\n", form ? form->StrID : "NULL");
    g.WheelingForm = form;
    g.WheelingFormRefMousePos = g.IO.MousePos;
    if (form == NULL)
    {
        g.WheelingFormStartFrame = -1;
        g.WheelingAxisAvg = GHVec2(0.0f, 0.0f);
    }
}

static GHUIForm* FindBestWheelingForm(const GHVec2& wheel)
{
    // For each axis, find form in the hierarchy that may want to use scrolling
    GHUIContext& g = *GGHUI;
    GHUIForm* forms[2] = { NULL, NULL };
    for (int axis = 0; axis < 2; axis++)
        if (wheel[axis] != 0.0f)
            for (GHUIForm* form = forms[axis] = g.HoveredForm; form->Flags & GHUIFormFlags_ChildForm; form = forms[axis] = form->ParentForm)
            {
                // Bubble up into parent form if:
                // - a child form doesn't allow any scrolling.
                // - a child form has the GHUIFormFlags_NoScrollWithMouse flag.
                //// - a child form doesn't need scrolling because it is already at the edge for the direction we are going in (FIXME-WIP)
                const bool has_scrolling = (form->ScrollMax[axis] != 0.0f);
                const bool inputs_disabled = (form->Flags & GHUIFormFlags_NoScrollWithMouse) && !(form->Flags & GHUIFormFlags_NoMouseInputs);
                //const bool scrolling_past_limits = (wheel_v < 0.0f) ? (form->Scroll[axis] <= 0.0f) : (form->Scroll[axis] >= form->ScrollMax[axis]);
                if (has_scrolling && !inputs_disabled) // && !scrolling_past_limits)
                    break; // select this form
            }
    if (forms[0] == NULL && forms[1] == NULL)
        return NULL;

    // If there's only one form or only one axis then there's no ambiguity
    if (forms[0] == forms[1] || forms[0] == NULL || forms[1] == NULL)
        return forms[1] ? forms[1] : forms[0];

    // If candidate are different forms we need to decide which one to prioritize
    // - First frame: only find a winner if one axis is zero.
    // - Subsequent frames: only find a winner when one is more than the other.
    if (g.WheelingFormStartFrame == -1)
        g.WheelingFormStartFrame = g.FrameCount;
    if ((g.WheelingFormStartFrame == g.FrameCount && wheel.x != 0.0f && wheel.y != 0.0f) || (g.WheelingAxisAvg.x == g.WheelingAxisAvg.y))
    {
        g.WheelingFormWheelRemainder = wheel;
        return NULL;
    }
    return (g.WheelingAxisAvg.x > g.WheelingAxisAvg.y) ? forms[0] : forms[1];
}

// Called by NewFrame()
void GHUI::UpdateMouseWheel()
{
    // Reset the locked form if we move the mouse or after the timer elapses.
    // FIXME: Ideally we could refactor to have one timer for "changing form w/ same axis" and a shorter timer for "changing form or axis w/ other axis" (#3795)
    GHUIContext& g = *GGHUI;
    if (g.WheelingForm != NULL)
    {
        g.WheelingFormReleaseTimer -= g.IO.DeltaTime;
        if (IsMousePosValid() && GHLengthSqr(g.IO.MousePos - g.WheelingFormRefMousePos) > g.IO.MouseDragThreshold * g.IO.MouseDragThreshold)
            g.WheelingFormReleaseTimer = 0.0f;
        if (g.WheelingFormReleaseTimer <= 0.0f)
            LockWheelingForm(NULL, 0.0f);
    }

    GHVec2 wheel;
    wheel.x = TestKeyOwner(GHUIKey_MouseWheelX, GHUIKeyOwner_None) ? g.IO.MouseWheelH : 0.0f;
    wheel.y = TestKeyOwner(GHUIKey_MouseWheelY, GHUIKeyOwner_None) ? g.IO.MouseWheel : 0.0f;

    //GHUI_DEBUG_LOG("MouseWheel X:%.3f Y:%.3f\n", wheel_x, wheel_y);

    static bool dragScrollingActive = false;
    static bool dragScrollingIgnoreNextDelta = false;

    if ((g.IO.MouseDown[GHUIMouseButton_Left]))
    {
        if (!dragScrollingActive)
        {
            dragScrollingActive = !IsAnyItemHovered() && !IsAnyItemFocused();

            if (dragScrollingActive)
            {
                dragScrollingIgnoreNextDelta = true;

                g.WheelingFormWheelRemainder = {0.0f, 0.0f};
                LockWheelingForm(NULL, 0.0f);
            }
        }
    }

    GHUIForm* mouse_form = g.WheelingForm ? g.WheelingForm : g.HoveredForm;
    if (dragScrollingActive && mouse_form && (mouse_form->Flags & GHUIFormFlags_DragScrollEnabled))
    {
        if (dragScrollingIgnoreNextDelta)
        {
            dragScrollingIgnoreNextDelta = false;
        }
        else
        {
            constexpr float drag_factor = 0.006f;
            wheel.x += g.IO.MouseDelta.x * drag_factor;
            wheel.y += g.IO.MouseDelta.y * drag_factor;
        }
    }

    if (!g.IO.MouseDown[GHUIMouseButton_Left])
    {
        dragScrollingActive = false;
        dragScrollingIgnoreNextDelta = false;
        g.WheelingFormWheelRemainder = {0.0f, 0.0f};
    }

    if (!mouse_form || mouse_form->Collapsed)
        return;

    // Zoom / Scale form
    // FIXME-OBSOLETE: This is an old feature, it still works but pretty much nobody is using it and may be best redesigned.
    if (wheel.y != 0.0f && g.IO.KeyCtrl && g.IO.FontAllowUserScaling)
    {
        LockWheelingForm(mouse_form, wheel.y);
        GHUIForm* form = mouse_form;
        const float new_font_scale = GHClamp(form->FontFormScale + g.IO.MouseWheel * 0.10f, 0.50f, 2.50f);
        const float scale = new_font_scale / form->FontFormScale;
        form->FontFormScale = new_font_scale;
        if (form == form->RootForm)
        {
            const GHVec2 offset = form->Size * (1.0f - scale) * (g.IO.MousePos - form->Pos) / form->Size;
            SetFormPos(form, form->Pos + offset, 0);
            form->Size = GHTrunc(form->Size * scale);
            form->SizeFull = GHTrunc(form->SizeFull * scale);
        }
        return;
    }
    if (g.IO.KeyCtrl)
        return;

    // Mouse wheel scrolling
    // Read about io.MouseWheelRequestAxisSwap and its issue on Mac+Emscripten in UpdateMouseInputs()
    if (g.IO.MouseWheelRequestAxisSwap)
        wheel = GHVec2(wheel.y, 0.0f);

    // Maintain a rough average of moving magnitude on both axises
    // FIXME: should by based on wall clock time rather than frame-counter
    g.WheelingAxisAvg.x = GHExponentialMovingAverage(g.WheelingAxisAvg.x, GHAbs(wheel.x), 30);
    g.WheelingAxisAvg.y = GHExponentialMovingAverage(g.WheelingAxisAvg.y, GHAbs(wheel.y), 30);

    // In the rare situation where FindBestWheelingForm() had to defer first frame of wheeling due to ambiguous main axis, reinject it now.
    wheel += g.WheelingFormWheelRemainder;
    g.WheelingFormWheelRemainder = GHVec2(0.0f, 0.0f);
    if (wheel.x == 0.0f && wheel.y == 0.0f)
        return;

    // Mouse wheel scrolling: find target and apply
    // - don't renew lock if axis doesn't apply on the form.
    // - select a main axis when both axises are being moved.
    if (GHUIForm* form = (g.WheelingForm ? g.WheelingForm : FindBestWheelingForm(wheel)))
        if (!(form->Flags & GHUIFormFlags_NoScrollWithMouse) && !(form->Flags & GHUIFormFlags_NoMouseInputs))
        {
            bool do_scroll[2] = { wheel.x != 0.0f && form->ScrollMax.x != 0.0f, wheel.y != 0.0f && form->ScrollMax.y != 0.0f };
            if (do_scroll[GHUIAxis_X] && do_scroll[GHUIAxis_Y])
                do_scroll[(g.WheelingAxisAvg.x > g.WheelingAxisAvg.y) ? GHUIAxis_Y : GHUIAxis_X] = false;
            if (do_scroll[GHUIAxis_X])
            {
                LockWheelingForm(form, wheel.x);
                float max_step = form->InnerRect.GetWidth() * 0.67f;
                float scroll_step = GHTrunc(GHMin(2 * form->CalcFontSize(), max_step));
                SetScrollX(form, form->Scroll.x - wheel.x * scroll_step);
                g.WheelingFormScrolledFrame = g.FrameCount;
            }
            if (do_scroll[GHUIAxis_Y])
            {
                LockWheelingForm(form, wheel.y);
                float max_step = form->InnerRect.GetHeight() * 0.67f;
                float scroll_step = GHTrunc(GHMin(5 * form->CalcFontSize(), max_step));
                SetScrollY(form, form->Scroll.y - wheel.y * scroll_step);
                g.WheelingFormScrolledFrame = g.FrameCount;
            }
        }
}

void GHUI::SetNextFrameWantCaptureKeyboard(bool want_capture_keyboard)
{
    GHUIContext& g = *GGHUI;
    g.WantCaptureKeyboardNextFrame = want_capture_keyboard ? 1 : 0;
}

void GHUI::SetNextFrameWantCaptureMouse(bool want_capture_mouse)
{
    GHUIContext& g = *GGHUI;
    g.WantCaptureMouseNextFrame = want_capture_mouse ? 1 : 0;
}

#ifndef GHUI_DISABLE_DEBUG_TOOLS
static const char* GetInputSourceName(GHUIInputSource source)
{
    const char* input_source_names[] = { "None", "Mouse", "Keyboard", "Gamepad", "Clipboard" };
    GH_ASSERT(GH_ARRAYSIZE(input_source_names) == GHUIInputSource_COUNT && source >= 0 && source < GHUIInputSource_COUNT);
    return input_source_names[source];
}
static const char* GetMouseSourceName(GHUIMouseSource source)
{
    const char* mouse_source_names[] = { "Mouse", "TouchScreen", "Pen" };
    GH_ASSERT(GH_ARRAYSIZE(mouse_source_names) == GHUIMouseSource_COUNT && source >= 0 && source < GHUIMouseSource_COUNT);
    return mouse_source_names[source];
}
static void DebugPrintInputEvent(const char* prefix, const GHUIInputEvent* e)
{
    GHUIContext& g = *GGHUI;
    if (e->Type == GHUIInputEventType_MousePos)    { if (e->MousePos.PosX == -FLT_MAX && e->MousePos.PosY == -FLT_MAX) GHUI_DEBUG_LOG_IO("[io] %s: MousePos (-FLT_MAX, -FLT_MAX)\n", prefix); else GHUI_DEBUG_LOG_IO("[io] %s: MousePos (%.1f, %.1f) (%s)\n", prefix, e->MousePos.PosX, e->MousePos.PosY, GetMouseSourceName(e->MousePos.MouseSource)); return; }
    if (e->Type == GHUIInputEventType_MouseButton) { GHUI_DEBUG_LOG_IO("[io] %s: MouseButton %d %s (%s)\n", prefix, e->MouseButton.Button, e->MouseButton.Down ? "Down" : "Up", GetMouseSourceName(e->MouseButton.MouseSource)); return; }
    if (e->Type == GHUIInputEventType_MouseWheel)  { GHUI_DEBUG_LOG_IO("[io] %s: MouseWheel (%.3f, %.3f) (%s)\n", prefix, e->MouseWheel.WheelX, e->MouseWheel.WheelY, GetMouseSourceName(e->MouseWheel.MouseSource)); return; }
    if (e->Type == GHUIInputEventType_Key)         { GHUI_DEBUG_LOG_IO("[io] %s: Key \"%s\" %s\n", prefix, GHUI::GetKeyName(e->Key.Key), e->Key.Down ? "Down" : "Up"); return; }
    if (e->Type == GHUIInputEventType_Text)        { GHUI_DEBUG_LOG_IO("[io] %s: Text: %c (U+%08X)\n", prefix, e->Text.Char, e->Text.Char); return; }
    if (e->Type == GHUIInputEventType_Focus)       { GHUI_DEBUG_LOG_IO("[io] %s: AppFocused %d\n", prefix, e->AppFocused.Focused); return; }
}
#endif

// Process input queue
// We always call this with the value of 'bool g.IO.ConfigInputTrickleEventQueue'.
// - trickle_fast_inputs = false : process all events, turn into flattened input state (e.g. successive down/up/down/up will be lost)
// - trickle_fast_inputs = true  : process as many events as possible (successive down/up/down/up will be trickled over several frames so nothing is lost) (new feature in 1.87)
void GHUI::UpdateInputEvents(bool trickle_fast_inputs)
{
    GHUIContext& g = *GGHUI;
    GHUIIO& io = g.IO;

    // Only trickle chars<>key when working with InputText()
    // FIXME: InputText() could parse event trail?
    // FIXME: Could specialize chars<>keys trickling rules for control keys (those not typically associated to characters)
    const bool trickle_interleaved_keys_and_text = (trickle_fast_inputs && g.WantTextInputNextFrame == 1);

    bool mouse_moved = false, mouse_wheeled = false, key_changed = false, text_inputted = false;
    int  mouse_button_changed = 0x00;
    GHBitArray<GHUIKey_KeysData_SIZE> key_changed_mask;

    int event_n = 0;
    for (; event_n < g.InputEventsQueue.Size; event_n++)
    {
        GHUIInputEvent* e = &g.InputEventsQueue[event_n];
        if (e->Type == GHUIInputEventType_MousePos)
        {
            if (g.IO.WantSetMousePos)
                continue;
            // Trickling Rule: Stop processing queued events if we already handled a mouse button change
            GHVec2 event_pos(e->MousePos.PosX, e->MousePos.PosY);
            if (trickle_fast_inputs && (mouse_button_changed != 0 || mouse_wheeled || key_changed || text_inputted))
                break;
            io.MousePos = event_pos;
            io.MouseSource = e->MousePos.MouseSource;
            mouse_moved = true;
        }
        else if (e->Type == GHUIInputEventType_MouseButton)
        {
            // Trickling Rule: Stop processing queued events if we got multiple action on the same button
            const GHUIMouseButton button = e->MouseButton.Button;
            GH_ASSERT(button >= 0 && button < GHUIMouseButton_COUNT);
            if (trickle_fast_inputs && ((mouse_button_changed & (1 << button)) || mouse_wheeled))
                break;
            if (trickle_fast_inputs && e->MouseButton.MouseSource == GHUIMouseSource_TouchScreen && mouse_moved) // #2702: TouchScreen have no initial hover.
                break;
            io.MouseDown[button] = e->MouseButton.Down;
            io.MouseSource = e->MouseButton.MouseSource;
            mouse_button_changed |= (1 << button);
        }
        else if (e->Type == GHUIInputEventType_MouseWheel)
        {
            // Trickling Rule: Stop processing queued events if we got multiple action on the event
            if (trickle_fast_inputs && (mouse_moved || mouse_button_changed != 0))
                break;
            io.MouseWheelH += e->MouseWheel.WheelX;
            io.MouseWheel += e->MouseWheel.WheelY;
            io.MouseSource = e->MouseWheel.MouseSource;
            mouse_wheeled = true;
        }
        else if (e->Type == GHUIInputEventType_Key)
        {
            // Trickling Rule: Stop processing queued events if we got multiple action on the same button
            GHUIKey key = e->Key.Key;
            GH_ASSERT(key != GHUIKey_None);
            GHUIKeyData* key_data = GetKeyData(key);
            const int key_data_index = (int)(key_data - g.IO.KeysData);
            if (trickle_fast_inputs && key_data->Down != e->Key.Down && (key_changed_mask.TestBit(key_data_index) || text_inputted || mouse_button_changed != 0))
                break;
            key_data->Down = e->Key.Down;
            key_data->AnalogValue = e->Key.AnalogValue;
            key_changed = true;
            key_changed_mask.SetBit(key_data_index);

            // Allow legacy code using io.KeysDown[GetKeyIndex()] with new backends
#ifndef GHUI_DISABLE_OBSOLETE_KEYIO
            io.KeysDown[key_data_index] = key_data->Down;
            if (io.KeyMap[key_data_index] != -1)
                io.KeysDown[io.KeyMap[key_data_index]] = key_data->Down;
#endif
        }
        else if (e->Type == GHUIInputEventType_Text)
        {
            // Trickling Rule: Stop processing queued events if keys/mouse have been interacted with
            if (trickle_fast_inputs && ((key_changed && trickle_interleaved_keys_and_text) || mouse_button_changed != 0 || mouse_moved || mouse_wheeled))
                break;
            unsigned int c = e->Text.Char;
            io.InputQueueCharacters.push_back(c <= GH_UNICODE_CODEPOINT_MAX ? (GHWchar)c : GH_UNICODE_CODEPOINT_INVALID);
            if (trickle_interleaved_keys_and_text)
                text_inputted = true;
        }
        else if (e->Type == GHUIInputEventType_Focus)
        {
            // We intentionally overwrite this and process in NewFrame(), in order to give a chance
            // to multi-viewports backends to queue AddFocusEvent(false) + AddFocusEvent(true) in same frame.
            const bool focus_lost = !e->AppFocused.Focused;
            io.AppFocusLost = focus_lost;
        }
        else
        {
            GH_ASSERT(0 && "Unknown event!");
        }
    }

    // Record trail (for domain-specific applications wanting to access a precise trail)
    //if (event_n != 0) GHUI_DEBUG_LOG_IO("Processed: %d / Remaining: %d\n", event_n, g.InputEventsQueue.Size - event_n);
    for (int n = 0; n < event_n; n++)
        g.InputEventsTrail.push_back(g.InputEventsQueue[n]);

    // [DEBUG]
#ifndef GHUI_DISABLE_DEBUG_TOOLS
    if (event_n != 0 && (g.DebugLogFlags & GHUIDebugLogFlags_EventIO))
        for (int n = 0; n < g.InputEventsQueue.Size; n++)
            DebugPrintInputEvent(n < event_n ? "Processed" : "Remaining", &g.InputEventsQueue[n]);
#endif

    // Remaining events will be processed on the next frame
    if (event_n == g.InputEventsQueue.Size)
        g.InputEventsQueue.resize(0);
    else
        g.InputEventsQueue.erase(g.InputEventsQueue.Data, g.InputEventsQueue.Data + event_n);

    // Clear buttons state when focus is lost
    // - this is useful so e.g. releasing Alt after focus loss on Alt-Tab doesn't trigger the Alt menu toggle.
    // - we clear in EndFrame() and not now in order allow application/user code polling this flag
    //   (e.g. custom backend may want to clear additional data, custom widgets may want to react with a "canceling" event).
    if (g.IO.AppFocusLost)
        g.IO.ClearInputKeys();
}

GHUIID GHUI::GetKeyOwner(GHUIKey key)
{
    if (!IsNamedKeyOrModKey(key))
        return GHUIKeyOwner_None;

    GHUIContext& g = *GGHUI;
    GHUIKeyOwnerData* owner_data = GetKeyOwnerData(&g, key);
    GHUIID owner_id = owner_data->OwnerCurr;

    if (g.ActiveIdUsingAllKeyboardKeys && owner_id != g.ActiveId && owner_id != GHUIKeyOwner_Any)
        if (key >= GHUIKey_Keyboard_BEGIN && key < GHUIKey_Keyboard_END)
            return GHUIKeyOwner_None;

    return owner_id;
}

// TestKeyOwner(..., ID)   : (owner == None || owner == ID)
// TestKeyOwner(..., None) : (owner == None)
// TestKeyOwner(..., Any)  : no owner test
// All paths are also testing for key not being locked, for the rare cases that key have been locked with using GHUIInputFlags_LockXXX flags.
bool GHUI::TestKeyOwner(GHUIKey key, GHUIID owner_id)
{
    if (!IsNamedKeyOrModKey(key))
        return true;

    GHUIContext& g = *GGHUI;
    if (g.ActiveIdUsingAllKeyboardKeys && owner_id != g.ActiveId && owner_id != GHUIKeyOwner_Any)
        if (key >= GHUIKey_Keyboard_BEGIN && key < GHUIKey_Keyboard_END)
            return false;

    GHUIKeyOwnerData* owner_data = GetKeyOwnerData(&g, key);
    if (owner_id == GHUIKeyOwner_Any)
        return (owner_data->LockThisFrame == false);

    // Note: SetKeyOwner() sets OwnerCurr. It is not strictly required for most mouse routing overlap (because of ActiveId/HoveredId
    // are acting as filter before this has a chance to filter), but sane as soon as user tries to look into things.
    // Setting OwnerCurr in SetKeyOwner() is more consistent than testing OwnerNext here: would be inconsistent with getter and other functions.
    if (owner_data->OwnerCurr != owner_id)
    {
        if (owner_data->LockThisFrame)
            return false;
        if (owner_data->OwnerCurr != GHUIKeyOwner_None)
            return false;
    }

    return true;
}

// _LockXXX flags are useful to lock keys away from code which is not input-owner aware.
// When using _LockXXX flags, you can use GHUIKeyOwner_Any to lock keys from everyone.
// - SetKeyOwner(..., None)              : clears owner
// - SetKeyOwner(..., Any, !Lock)        : illegal (assert)
// - SetKeyOwner(..., Any or None, Lock) : set lock
void GHUI::SetKeyOwner(GHUIKey key, GHUIID owner_id, GHUIInputFlags flags)
{
    GH_ASSERT(IsNamedKeyOrModKey(key) && (owner_id != GHUIKeyOwner_Any || (flags & (GHUIInputFlags_LockThisFrame | GHUIInputFlags_LockUntilRelease)))); // Can only use _Any with _LockXXX flags (to eat a key away without an ID to retrieve it)
    GH_ASSERT((flags & ~GHUIInputFlags_SupportedBySetKeyOwner) == 0); // Passing flags not supported by this function!

    GHUIContext& g = *GGHUI;
    GHUIKeyOwnerData* owner_data = GetKeyOwnerData(&g, key);
    owner_data->OwnerCurr = owner_data->OwnerNext = owner_id;

    // We cannot lock by default as it would likely break lots of legacy code.
    // In the case of using LockUntilRelease while key is not down we still lock during the frame (no key_data->Down test)
    owner_data->LockUntilRelease = (flags & GHUIInputFlags_LockUntilRelease) != 0;
    owner_data->LockThisFrame = (flags & GHUIInputFlags_LockThisFrame) != 0 || (owner_data->LockUntilRelease);
}

// Rarely used helper
void GHUI::SetKeyOwnersForKeyChord(GHUIKeyChord key_chord, GHUIID owner_id, GHUIInputFlags flags)
{
    if (key_chord & GHUIMod_Ctrl)      { SetKeyOwner(GHUIMod_Ctrl, owner_id, flags); }
    if (key_chord & GHUIMod_Shift)     { SetKeyOwner(GHUIMod_Shift, owner_id, flags); }
    if (key_chord & GHUIMod_Alt)       { SetKeyOwner(GHUIMod_Alt, owner_id, flags); }
    if (key_chord & GHUIMod_Super)     { SetKeyOwner(GHUIMod_Super, owner_id, flags); }
    if (key_chord & GHUIMod_Shortcut)  { SetKeyOwner(GHUIMod_Shortcut, owner_id, flags); }
    if (key_chord & ~GHUIMod_Mask_)    { SetKeyOwner((GHUIKey)(key_chord & ~GHUIMod_Mask_), owner_id, flags); }
}

// This is more or less equivalent to:
//   if (IsItemHovered() || IsItemActive())
//       SetKeyOwner(key, GetItemID());
// Extensive uses of that (e.g. many calls for a single item) may want to manually perform the tests once and then call SetKeyOwner() multiple times.
// More advanced usage scenarios may want to call SetKeyOwner() manually based on different condition.
// Worth noting is that only one item can be hovered and only one item can be active, therefore this usage pattern doesn't need to bother with routing and priority.
void GHUI::SetItemKeyOwner(GHUIKey key, GHUIInputFlags flags)
{
    GHUIContext& g = *GGHUI;
    GHUIID id = g.LastItemData.ID;
    if (id == 0 || (g.HoveredId != id && g.ActiveId != id))
        return;
    if ((flags & GHUIInputFlags_CondMask_) == 0)
        flags |= GHUIInputFlags_CondDefault_;
    if ((g.HoveredId == id && (flags & GHUIInputFlags_CondHovered)) || (g.ActiveId == id && (flags & GHUIInputFlags_CondActive)))
    {
        GH_ASSERT((flags & ~GHUIInputFlags_SupportedBySetItemKeyOwner) == 0); // Passing flags not supported by this function!
        SetKeyOwner(key, id, flags & ~GHUIInputFlags_CondMask_);
    }
}

// This is the only public API until we expose owner_id versions of the API as replacements.
bool GHUI::IsKeyChordPressed(GHUIKeyChord key_chord)
{
    return IsKeyChordPressed(key_chord, 0, GHUIInputFlags_None);
}

// This is equivalent to comparing KeyMods + doing a IsKeyPressed()
bool GHUI::IsKeyChordPressed(GHUIKeyChord key_chord, GHUIID owner_id, GHUIInputFlags flags)
{
    GHUIContext& g = *GGHUI;
    if (key_chord & GHUIMod_Shortcut)
        key_chord = ConvertShortcutMod(key_chord);
    GHUIKey mods = (GHUIKey)(key_chord & GHUIMod_Mask_);
    if (g.IO.KeyMods != mods)
        return false;

    // Special storage location for mods
    GHUIKey key = (GHUIKey)(key_chord & ~GHUIMod_Mask_);
    if (key == GHUIKey_None)
        key = ConvertSingleModFlagToKey(&g, mods);
    if (!IsKeyPressed(key, owner_id, (flags & (GHUIInputFlags_Repeat | (GHUIInputFlags)GHUIInputFlags_RepeatRateMask_))))
        return false;
    return true;
}

bool GHUI::Shortcut(GHUIKeyChord key_chord, GHUIID owner_id, GHUIInputFlags flags)
{
    // When using (owner_id == 0/Any): SetShortcutRouting() will use CurrentFocusScopeId and filter with this, so IsKeyPressed() is fine with he 0/Any.
    if ((flags & GHUIInputFlags_RouteMask_) == 0)
        flags |= GHUIInputFlags_RouteFocused;
    if (!SetShortcutRouting(key_chord, owner_id, flags))
        return false;

    if (!IsKeyChordPressed(key_chord, owner_id, flags))
        return false;
    GH_ASSERT((flags & ~GHUIInputFlags_SupportedByShortcut) == 0); // Passing flags not supported by this function!
    return true;
}


//-----------------------------------------------------------------------------
// [SECTION] ERROR CHECKING
//-----------------------------------------------------------------------------

// Helper function to verify ABI compatibility between caller code and compiled version of GHUI.
// Verify that the type sizes are matching between the calling file's compilation unit and ghui.cpp's compilation unit
// If this triggers you have an issue:
// - Most commonly: mismatched headers and compiled code version.
// - Or: mismatched configuration #define, compilation settings, packing pragma etc.
//   The configuration settings mentioned in ghconfig.h must be set for all compilation units involved with GHUI,
//   which is way it is required you put them in your ghconfig file (and not just before including ghui.h).
//   Otherwise it is possible that different compilation units would see different structure layout
bool GHUI::DebugCheckVersionAndDataLayout(const char* version, size_t sz_io, size_t sz_style, size_t sz_vec2, size_t sz_vec4, size_t sz_vert, size_t sz_idx)
{
    bool error = false;
    if (strcmp(version, GHUI_VERSION) != 0) { error = true; GH_ASSERT(strcmp(version, GHUI_VERSION) == 0 && "Mismatched version string!"); }
    if (sz_io != sizeof(GHUIIO)) { error = true; GH_ASSERT(sz_io == sizeof(GHUIIO) && "Mismatched struct layout!"); }
    if (sz_style != sizeof(GHUIStyle)) { error = true; GH_ASSERT(sz_style == sizeof(GHUIStyle) && "Mismatched struct layout!"); }
    if (sz_vec2 != sizeof(GHVec2)) { error = true; GH_ASSERT(sz_vec2 == sizeof(GHVec2) && "Mismatched struct layout!"); }
    if (sz_vec4 != sizeof(GHVec4)) { error = true; GH_ASSERT(sz_vec4 == sizeof(GHVec4) && "Mismatched struct layout!"); }
    if (sz_vert != sizeof(GHDrawVert)) { error = true; GH_ASSERT(sz_vert == sizeof(GHDrawVert) && "Mismatched struct layout!"); }
    if (sz_idx != sizeof(GHDrawIdx)) { error = true; GH_ASSERT(sz_idx == sizeof(GHDrawIdx) && "Mismatched struct layout!"); }
    return !error;
}

// Until 1.89 (GHUI_VERSION_NUM < 18814) it was legal to use SetCursorPos() to extend the boundary of a parent (e.g. form or table cell)
// This is causing issues and ambiguity and we need to retire that.
// See https://github.com/ocornut/ghui/issues/5548 for more details.
// [Scenario 1]
//  Previously this would make the form content size ~200x200:
//    Begin(...) + SetCursorScreenPos(GetCursorScreenPos() + GHVec2(200,200)) + End();  // NOT OK
//  Instead, please submit an item:
//    Begin(...) + SetCursorScreenPos(GetCursorScreenPos() + GHVec2(200,200)) + Dummy(GHVec2(0,0)) + End(); // OK
//  Alternative:
//    Begin(...) + Dummy(GHVec2(200,200)) + End(); // OK
// [Scenario 2]
//  For reference this is one of the issue what we aim to fix with this change:
//    BeginGroup() + SomeItem("foobar") + SetCursorScreenPos(GetCursorScreenPos()) + EndGroup()
//  The previous logic made SetCursorScreenPos(GetCursorScreenPos()) have a side-effect! It would erroneously incorporate ItemSpacing.y after the item into content size, making the group taller!
//  While this code is a little twisted, no-one would expect SetXXX(GetXXX()) to have a side-effect. Using vertical alignment patterns could trigger this issue.
void GHUI::ErrorCheckUsingSetCursorPosToExtendParentBoundaries()
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    GH_ASSERT(form->DC.IsSetPos);
    form->DC.IsSetPos = false;
#ifdef GHUI_DISABLE_OBSOLETE_FUNCTIONS
    if (form->DC.CursorPos.x <= form->DC.CursorMaxPos.x && form->DC.CursorPos.y <= form->DC.CursorMaxPos.y)
        return;
    if (form->SkipItems)
        return;
    GH_ASSERT(0 && "Code uses SetCursorPos()/SetCursorScreenPos() to extend form/parent boundaries. Please submit an item e.g. Dummy() to validate extent.");
#else
    form->DC.CursorMaxPos = GHMax(form->DC.CursorMaxPos, form->DC.CursorPos);
#endif
}

static void GHUI::ErrorCheckNewFrameSanityChecks()
{
    GHUIContext& g = *GGHUI;

    // Check user GH_ASSERT macro
    // (IF YOU GET A WARNING OR COMPILE ERROR HERE: it means your assert macro is incorrectly defined!
    //  If your macro uses multiple statements, it NEEDS to be surrounded by a 'do { ... } while (0)' block.
    //  This is a common C/C++ idiom to allow multiple statements macros to be used in control flow blocks.)
    // #define GH_ASSERT(EXPR)   if (SomeCode(EXPR)) SomeMoreCode();                    // Wrong!
    // #define GH_ASSERT(EXPR)   do { if (SomeCode(EXPR)) SomeMoreCode(); } while (0)   // Correct!
    if (true) GH_ASSERT(1); else GH_ASSERT(0);

    // Emscripten backends are often imprecise in their submission of DeltaTime. (#6114, #3644)
    // Ideally the Emscripten app/backend should aim to fix or smooth this value and avoid feeding zero, but we tolerate it.
#ifdef __EMSCRIPTEN__
    if (g.IO.DeltaTime <= 0.0f && g.FrameCount > 0)
        g.IO.DeltaTime = 0.00001f;
#endif

    // Check user data
    // (We pass an error message in the assert expression to make it visible to programmers who are not using a debugger, as most assert handlers display their argument)
    GH_ASSERT(g.Initialized);
    GH_ASSERT((g.IO.DeltaTime > 0.0f || g.FrameCount == 0)              && "Need a positive DeltaTime!");
    GH_ASSERT((g.FrameCount == 0 || g.FrameCountEnded == g.FrameCount)  && "Forgot to call Render() or EndFrame() at the end of the previous frame?");
    GH_ASSERT(g.IO.DisplaySize.x >= 0.0f && g.IO.DisplaySize.y >= 0.0f  && "Invalid DisplaySize value!");
    GH_ASSERT(g.IO.Fonts->IsBuilt()                                     && "Font Atlas not built! Make sure you called GHUI_ImplXXXX_NewFrame() function for renderer backend, which should call io.Fonts->GetTexDataAsRGBA32() / GetTexDataAsAlpha8()");
    GH_ASSERT(g.Style.CurveTessellationTol > 0.0f                       && "Invalid style setting!");
    GH_ASSERT(g.Style.CircleTessellationMaxError > 0.0f                 && "Invalid style setting!");
    GH_ASSERT(g.Style.Alpha >= 0.0f && g.Style.Alpha <= 1.0f            && "Invalid style setting!"); // Allows us to avoid a few clamps in color computations
    GH_ASSERT(g.Style.FormMinSize.x >= 1.0f && g.Style.FormMinSize.y >= 1.0f && "Invalid style setting.");
    GH_ASSERT(g.Style.FormMenuButtonPosition == GHUIDir_None || g.Style.FormMenuButtonPosition == GHUIDir_Left || g.Style.FormMenuButtonPosition == GHUIDir_Right);
    GH_ASSERT(g.Style.ColorButtonPosition == GHUIDir_Left || g.Style.ColorButtonPosition == GHUIDir_Right);
#ifndef GHUI_DISABLE_OBSOLETE_KEYIO
    for (int n = GHUIKey_NamedKey_BEGIN; n < GHUIKey_COUNT; n++)
        GH_ASSERT(g.IO.KeyMap[n] >= -1 && g.IO.KeyMap[n] < GHUIKey_LegacyNativeKey_END && "io.KeyMap[] contains an out of bound value (need to be 0..511, or -1 for unmapped key)");

    // Check: required key mapping (we intentionally do NOT check all keys to not pressure user into setting up everything, but Space is required and was only added in 1.60 WIP)
    if ((g.IO.ConfigFlags & GHUIConfigFlags_NavEnableKeyboard) && g.IO.BackendUsingLegacyKeyArrays == 1)
        GH_ASSERT(g.IO.KeyMap[GHUIKey_Space] != -1 && "GHUIKey_Space is not mapped, required for keyboard navigation.");
#endif

    // Check: the io.ConfigFormsResizeFromEdges option requires backend to honor mouse cursor changes and set the GHUIBackendFlags_HasMouseCursors flag accordingly.
    if (g.IO.ConfigFormsResizeFromEdges && !(g.IO.BackendFlags & GHUIBackendFlags_HasMouseCursors))
        g.IO.ConfigFormsResizeFromEdges = false;
}

static void GHUI::ErrorCheckEndFrameSanityChecks()
{
    GHUIContext& g = *GGHUI;

    // Verify that io.KeyXXX fields haven't been tampered with. Key mods should not be modified between NewFrame() and EndFrame()
    // One possible reason leading to this assert is that your backends update inputs _AFTER_ NewFrame().
    // It is known that when some modal native forms called mid-frame takes focus away, some backends such as GLFW will
    // send key release events mid-frame. This would normally trigger this assertion and lead to sheared inputs.
    // We silently accommodate for this case by ignoring the case where all io.KeyXXX modifiers were released (aka key_mod_flags == 0),
    // while still correctly asserting on mid-frame key press events.
    const GHUIKeyChord key_mods = GetMergedModsFromKeys();
    GH_ASSERT((key_mods == 0 || g.IO.KeyMods == key_mods) && "Mismatching io.KeyCtrl/io.KeyShift/io.KeyAlt/io.KeySuper vs io.KeyMods");
    GH_UNUSED(key_mods);

    // [EXPERIMENTAL] Recover from errors: You may call this yourself before EndFrame().
    //ErrorCheckEndFrameRecover();

    // Report when there is a mismatch of Begin/BeginChild vs End/EndChild calls. Important: Remember that the Begin/BeginChild API requires you
    // to always call End/EndChild even if Begin/BeginChild returns false! (this is unfortunately inconsistent with most other Begin* API).
    if (g.CurrentFormStack.Size != 1)
    {
        if (g.CurrentFormStack.Size > 1)
        {
            GHUIForm* form = g.CurrentFormStack.back().Form; // <-- This form was not Ended!
            GH_ASSERT_USER_ERROR(g.CurrentFormStack.Size == 1, "Mismatched Begin/BeginChild vs End/EndChild calls: did you forget to call End/EndChild?");
            GH_UNUSED(form);
            while (g.CurrentFormStack.Size > 1)
                End();
        }
        else
        {
            GH_ASSERT_USER_ERROR(g.CurrentFormStack.Size == 1, "Mismatched Begin/BeginChild vs End/EndChild calls: did you call End/EndChild too much?");
        }
    }

    GH_ASSERT_USER_ERROR(g.GroupStack.Size == 0, "Missing EndGroup call!");
}

// Experimental recovery from incorrect usage of BeginXXX/EndXXX/PushXXX/PopXXX calls.
// Must be called during or before EndFrame().
// This is generally flawed as we are not necessarily End/Popping things in the right order.
// FIXME: Can't recover from inside BeginTabItem/EndTabItem yet.
// FIXME: Can't recover from interleaved BeginTabBar/Begin
void    GHUI::ErrorCheckEndFrameRecover(GHUIErrorLogCallback log_callback, void* user_data)
{
    // PVS-Studio V1044 is "Loop break conditions do not depend on the number of iterations"
    GHUIContext& g = *GGHUI;
    while (g.CurrentFormStack.Size > 0) //-V1044
    {
        ErrorCheckEndFormRecover(log_callback, user_data);
        GHUIForm* form = g.CurrentForm;
        if (g.CurrentFormStack.Size == 1)
        {
            GH_ASSERT(form->IsFallbackForm);
            break;
        }
        if (form->Flags & GHUIFormFlags_ChildForm)
        {
            if (log_callback) log_callback(user_data, "Recovered from missing EndChild() for '%s'", form->StrID);
            EndChild();
        }
        else
        {
            if (log_callback) log_callback(user_data, "Recovered from missing End() for '%s'", form->StrID);
            End();
        }
    }
}

// Must be called before End()/EndChild()
void    GHUI::ErrorCheckEndFormRecover(GHUIErrorLogCallback log_callback, void* user_data)
{
    GHUIContext& g = *GGHUI;
    while (g.CurrentTable && (g.CurrentTable->OuterForm == g.CurrentForm || g.CurrentTable->InnerForm == g.CurrentForm))
    {
        if (log_callback) log_callback(user_data, "Recovered from missing EndTable() in '%s'", g.CurrentTable->OuterForm->StrID);
        EndTable();
    }

    GHUIForm* form = g.CurrentForm;
    GHUIStackSizes* stack_sizes = &g.CurrentFormStack.back().StackSizesOnBegin;
    GH_ASSERT(form != NULL);
    while (g.CurrentTabBar != NULL) //-V1044
    {
        if (log_callback) log_callback(user_data, "Recovered from missing EndTabBar() in '%s'", form->StrID);
        EndTabBar();
    }
    while (form->DC.TreeDepth > 0)
    {
        if (log_callback) log_callback(user_data, "Recovered from missing TreePop() in '%s'", form->StrID);
        TreePop();
    }
    while (g.GroupStack.Size > stack_sizes->SizeOfGroupStack) //-V1044
    {
        if (log_callback) log_callback(user_data, "Recovered from missing EndGroup() in '%s'", form->StrID);
        EndGroup();
    }
    while (form->IDStack.Size > 1)
    {
        if (log_callback) log_callback(user_data, "Recovered from missing PopID() in '%s'", form->StrID);
        PopID();
    }
    while (g.DisabledStackSize > stack_sizes->SizeOfDisabledStack) //-V1044
    {
        if (log_callback) log_callback(user_data, "Recovered from missing EndDisabled() in '%s'", form->StrID);
        EndDisabled();
    }
    while (g.ColorStack.Size > stack_sizes->SizeOfColorStack)
    {
        if (log_callback) log_callback(user_data, "Recovered from missing PopStyleColor() in '%s' for GHUICol_%s", form->StrID, GetStyleColorName(g.ColorStack.back().Col));
        PopStyleColor();
    }
    while (g.ItemFlagsStack.Size > stack_sizes->SizeOfItemFlagsStack) //-V1044
    {
        if (log_callback) log_callback(user_data, "Recovered from missing PopItemFlag() in '%s'", form->StrID);
        PopItemFlag();
    }
    while (g.StyleVarStack.Size > stack_sizes->SizeOfStyleVarStack) //-V1044
    {
        if (log_callback) log_callback(user_data, "Recovered from missing PopStyleVar() in '%s'", form->StrID);
        PopStyleVar();
    }
    while (g.FontStack.Size > stack_sizes->SizeOfFontStack) //-V1044
    {
        if (log_callback) log_callback(user_data, "Recovered from missing PopFont() in '%s'", form->StrID);
        PopFont();
    }
    while (g.FocusScopeStack.Size > stack_sizes->SizeOfFocusScopeStack + 1) //-V1044
    {
        if (log_callback) log_callback(user_data, "Recovered from missing PopFocusScope() in '%s'", form->StrID);
        PopFocusScope();
    }
}

// Save current stack sizes for later compare
void GHUIStackSizes::SetToContextState(GHUIContext* ctx)
{
    GHUIContext& g = *ctx;
    GHUIForm* form = g.CurrentForm;
    SizeOfIDStack = (short)form->IDStack.Size;
    SizeOfColorStack = (short)g.ColorStack.Size;
    SizeOfStyleVarStack = (short)g.StyleVarStack.Size;
    SizeOfFontStack = (short)g.FontStack.Size;
    SizeOfFocusScopeStack = (short)g.FocusScopeStack.Size;
    SizeOfGroupStack = (short)g.GroupStack.Size;
    SizeOfItemFlagsStack = (short)g.ItemFlagsStack.Size;
    SizeOfBeginPopupStack = (short)g.BeginPopupStack.Size;
    SizeOfDisabledStack = (short)g.DisabledStackSize;
}

// Compare to detect usage errors
void GHUIStackSizes::CompareWithContextState(GHUIContext* ctx)
{
    GHUIContext& g = *ctx;
    GHUIForm* form = g.CurrentForm;
    GH_UNUSED(form);

    // Form stacks
    // NOT checking: DC.ItemWidth, DC.TextWrapPos (per form) to allow user to conveniently push once and not pop (they are cleared on Begin)
    GH_ASSERT(SizeOfIDStack         == form->IDStack.Size     && "PushID/PopID or TreeNode/TreePop Mismatch!");

    // Global stacks
    // For color, style and font stacks there is an incentive to use Push/Begin/Pop/.../End patterns, so we relax our checks a little to allow them.
    GH_ASSERT(SizeOfGroupStack      == g.GroupStack.Size        && "BeginGroup/EndGroup Mismatch!");
    GH_ASSERT(SizeOfBeginPopupStack == g.BeginPopupStack.Size   && "BeginPopup/EndPopup or BeginMenu/EndMenu Mismatch!");
    GH_ASSERT(SizeOfDisabledStack   == g.DisabledStackSize      && "BeginDisabled/EndDisabled Mismatch!");
    GH_ASSERT(SizeOfItemFlagsStack  >= g.ItemFlagsStack.Size    && "PushItemFlag/PopItemFlag Mismatch!");
    GH_ASSERT(SizeOfColorStack      >= g.ColorStack.Size        && "PushStyleColor/PopStyleColor Mismatch!");
    GH_ASSERT(SizeOfStyleVarStack   >= g.StyleVarStack.Size     && "PushStyleVar/PopStyleVar Mismatch!");
    GH_ASSERT(SizeOfFontStack       >= g.FontStack.Size         && "PushFont/PopFont Mismatch!");
    GH_ASSERT(SizeOfFocusScopeStack == g.FocusScopeStack.Size   && "PushFocusScope/PopFocusScope Mismatch!");
}


//-----------------------------------------------------------------------------
// [SECTION] LAYOUT
//-----------------------------------------------------------------------------
// - ItemSize()
// - ItemAdd()
// - SameLine()
// - GetCursorScreenPos()
// - SetCursorScreenPos()
// - GetCursorPos(), GetCursorPosX(), GetCursorPosY()
// - SetCursorPos(), SetCursorPosX(), SetCursorPosY()
// - GetCursorStartPos()
// - Indent()
// - Unindent()
// - SetNextItemWidth()
// - PushItemWidth()
// - PushMultiItemsWidths()
// - PopItemWidth()
// - CalcItemWidth()
// - CalcItemSize()
// - GetTextLineHeight()
// - GetTextLineHeightWithSpacing()
// - GetFrameHeight()
// - GetFrameHeightWithSpacing()
// - GetContentRegionMax()
// - GetContentRegionMaxAbs() [Internal]
// - GetContentRegionAvail(),
// - GetFormContentRegionMin(), GetFormContentRegionMax()
// - BeginGroup()
// - EndGroup()
// Also see in ghui_widgets: tab bars, and in ghui_tables: tables, columns.
//-----------------------------------------------------------------------------

// Advance cursor given item size for layout.
// Register minimum needed size so it can extend the bounding box used for auto-fit calculation.
// See comments in ItemAdd() about how/why the size provided to ItemSize() vs ItemAdd() may often different.
void GHUI::ItemSize(const GHVec2& size, float text_baseline_y)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    if (form->SkipItems)
        return;

    // We increase the height in this function to accommodate for baseline offset.
    // In theory we should be offsetting the starting position (form->DC.CursorPos), that will be the topic of a larger refactor,
    // but since ItemSize() is not yet an API that moves the cursor (to handle e.g. wrapping) enlarging the height has the same effect.
    const float offset_to_match_baseline_y = (text_baseline_y >= 0) ? GHMax(0.0f, form->DC.CurrLineTextBaseOffset - text_baseline_y) : 0.0f;

    const float line_y1 = form->DC.IsSameLine ? form->DC.CursorPosPrevLine.y : form->DC.CursorPos.y;
    const float line_height = GHMax(form->DC.CurrLineSize.y, /*GHMax(*/form->DC.CursorPos.y - line_y1/*, 0.0f)*/ + size.y + offset_to_match_baseline_y);

    // Always align ourselves on pixel boundaries
    //if (g.IO.KeyAlt) form->DrawList->AddRect(form->DC.CursorPos, form->DC.CursorPos + GHVec2(size.x, line_height), GH_COL32(255,0,0,200)); // [DEBUG]
    form->DC.CursorPosPrevLine.x = form->DC.CursorPos.x + size.x;
    form->DC.CursorPosPrevLine.y = line_y1;
    form->DC.CursorPos.x = GH_TRUNC(form->Pos.x + form->DC.Indent.x + form->DC.ColumnsOffset.x);    // Next line
    form->DC.CursorPos.y = GH_TRUNC(line_y1 + line_height + g.Style.ItemSpacing.y);                       // Next line
    form->DC.CursorMaxPos.x = GHMax(form->DC.CursorMaxPos.x, form->DC.CursorPosPrevLine.x);
    form->DC.CursorMaxPos.y = GHMax(form->DC.CursorMaxPos.y, form->DC.CursorPos.y - g.Style.ItemSpacing.y);
    //if (g.IO.KeyAlt) form->DrawList->AddCircle(form->DC.CursorMaxPos, 3.0f, GH_COL32(255,0,0,255), 4); // [DEBUG]

    form->DC.PrevLineSize.y = line_height;
    form->DC.CurrLineSize.y = 0.0f;
    form->DC.PrevLineTextBaseOffset = GHMax(form->DC.CurrLineTextBaseOffset, text_baseline_y);
    form->DC.CurrLineTextBaseOffset = 0.0f;
    form->DC.IsSameLine = form->DC.IsSetPos = false;

    // Horizontal layout mode
    if (form->DC.LayoutType == GHUILayoutType_Horizontal)
        SameLine();
}

// Declare item bounding box for clipping and interaction.
// Note that the size can be different than the one provided to ItemSize(). Typically, widgets that spread over available surface
// declare their minimum size requirement to ItemSize() and provide a larger region to ItemAdd() which is used drawing/interaction.
bool GHUI::ItemAdd(const GHRect& bb, GHUIID id, const GHRect* nav_bb_arg, GHUIItemFlags extra_flags)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;

    // Set item data
    // (DisplayRect is left untouched, made valid when GHUIItemStatusFlags_HasDisplayRect is set)
    g.LastItemData.ID = id;
    g.LastItemData.Rect = bb;
    g.LastItemData.NavRect = nav_bb_arg ? *nav_bb_arg : bb;
    g.LastItemData.InFlags = g.CurrentItemFlags | g.NextItemData.ItemFlags | extra_flags;
    g.LastItemData.StatusFlags = GHUIItemStatusFlags_None;
    // Note: we don't copy 'g.NextItemData.SelectionUserData' to an hypothetical g.LastItemData.SelectionUserData: since the former is not cleared.

    // Directional navigation processing
    if (id != 0)
    {
        KeepAliveID(id);

        // Runs prior to clipping early-out
        //  (a) So that NavInitRequest can be honored, for newly opened forms to select a default widget
        //  (b) So that we can scroll up/down past clipped items. This adds a small O(N) cost to regular navigation requests
        //      unfortunately, but it is still limited to one form. It may not scale very well for forms with ten of
        //      thousands of item, but at least NavMoveRequest is only set on user interaction, aka maximum once a frame.
        //      We could early out with "if (is_clipped && !g.NavInitRequest) return false;" but when we wouldn't be able
        //      to reach unclipped widgets. This would work if user had explicit scrolling control (e.g. mapped on a stick).
        // We intentionally don't check if g.NavForm != NULL because g.NavAnyRequest should only be set when it is non null.
        // If we crash on a NULL g.NavForm we need to fix the bug elsewhere.
        if (!(g.LastItemData.InFlags & GHUIItemFlags_NoNav))
        {
            form->DC.NavLayersActiveMaskNext |= (1 << form->DC.NavLayerCurrent);
            if (g.NavId == id || g.NavAnyRequest)
                if (g.NavForm->RootFormForNav == form->RootFormForNav)
                    if (form == g.NavForm || ((form->Flags | g.NavForm->Flags) & GHUIFormFlags_NavFlattened))
                        NavProcessItem();
        }

        // [DEBUG] People keep stumbling on this problem and using "" as identifier in the root of a form instead of "##something".
        // Empty identifier are valid and useful in a small amount of cases, but 99.9% of the time you want to use "##something".
        // READ THE FAQ: https://ghui.com/faq
        GH_ASSERT(id != form->ID && "Cannot have an empty ID at the root of a form. If you need an empty label, use ## and read the FAQ about how the ID Stack works!");
    }
    g.NextItemData.Flags = GHUINextItemDataFlags_None;
    g.NextItemData.ItemFlags = GHUIItemFlags_None;

#ifdef GHUI_ENABLE_TEST_ENGINE
    if (id != 0)
        GHUI_TEST_ENGINE_ITEM_ADD(id, g.LastItemData.NavRect, &g.LastItemData);
#endif

    // Clipping test
    // (FIXME: This is a modified copy of IsClippedEx() so we can reuse the is_rect_visible value)
    //const bool is_clipped = IsClippedEx(bb, id);
    //if (is_clipped)
    //    return false;
    const bool is_rect_visible = bb.Overlaps(form->ClipRect);
    if (!is_rect_visible)
        if (id == 0 || (id != g.ActiveId && id != g.ActiveIdPreviousFrame && id != g.NavId))
            if (!g.LogEnabled)
                return false;

    // [DEBUG]
#ifndef GHUI_DISABLE_DEBUG_TOOLS
    if (id != 0 && id == g.DebugLocateId)
        DebugLocateItemResolveWithLastItem();
#endif
    //if (g.IO.KeyAlt) form->DrawList->AddRect(bb.Min, bb.Max, GH_COL32(255,255,0,120)); // [DEBUG]
    //if ((g.LastItemData.InFlags & GHUIItemFlags_NoNav) == 0)
    //    form->DrawList->AddRect(g.LastItemData.NavRect.Min, g.LastItemData.NavRect.Max, GH_COL32(255,255,0,255)); // [DEBUG]

    // We need to calculate this now to take account of the current clipping rectangle (as items like Selectable may change them)
    if (is_rect_visible)
        g.LastItemData.StatusFlags |= GHUIItemStatusFlags_Visible;
    if (IsMouseHoveringRect(bb.Min, bb.Max))
        g.LastItemData.StatusFlags |= GHUIItemStatusFlags_HoveredRect;
    return true;
}

// Gets back to previous line and continue with horizontal layout
//      offset_from_start_x == 0 : follow right after previous item
//      offset_from_start_x != 0 : align to specified x position (relative to form/group left)
//      spacing_w < 0            : use default spacing if offset_from_start_x == 0, no spacing if offset_from_start_x != 0
//      spacing_w >= 0           : enforce spacing amount
void GHUI::SameLine(float offset_from_start_x, float spacing_w)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    if (form->SkipItems)
        return;

    if (offset_from_start_x != 0.0f)
    {
        if (spacing_w < 0.0f)
            spacing_w = 0.0f;
        form->DC.CursorPos.x = form->Pos.x - form->Scroll.x + offset_from_start_x + spacing_w + form->DC.GroupOffset.x + form->DC.ColumnsOffset.x;
        form->DC.CursorPos.y = form->DC.CursorPosPrevLine.y;
    }
    else
    {
        if (spacing_w < 0.0f)
            spacing_w = g.Style.ItemSpacing.x;
        form->DC.CursorPos.x = form->DC.CursorPosPrevLine.x + spacing_w;
        form->DC.CursorPos.y = form->DC.CursorPosPrevLine.y;
    }
    form->DC.CurrLineSize = form->DC.PrevLineSize;
    form->DC.CurrLineTextBaseOffset = form->DC.PrevLineTextBaseOffset;
    form->DC.IsSameLine = true;
}

GHVec2 GHUI::GetCursorScreenPos()
{
    GHUIForm* form = GetCurrentFormRead();
    return form->DC.CursorPos;
}

void GHUI::SetCursorScreenPos(const GHVec2& pos)
{
    GHUIForm* form = GetCurrentForm();
    form->DC.CursorPos = pos;
    //form->DC.CursorMaxPos = GHMax(form->DC.CursorMaxPos, form->DC.CursorPos);
    form->DC.IsSetPos = true;
}

// User generally sees positions in form coordinates. Internally we store CursorPos in absolute screen coordinates because it is more convenient.
// Conversion happens as we pass the value to user, but it makes our naming convention confusing because GetCursorPos() == (DC.CursorPos - form.Pos). May want to rename 'DC.CursorPos'.
GHVec2 GHUI::GetCursorPos()
{
    GHUIForm* form = GetCurrentFormRead();
    return form->DC.CursorPos - form->Pos + form->Scroll;
}

float GHUI::GetCursorPosX()
{
    GHUIForm* form = GetCurrentFormRead();
    return form->DC.CursorPos.x - form->Pos.x + form->Scroll.x;
}

float GHUI::GetCursorPosY()
{
    GHUIForm* form = GetCurrentFormRead();
    return form->DC.CursorPos.y - form->Pos.y + form->Scroll.y;
}

void GHUI::SetCursorPos(const GHVec2& local_pos)
{
    GHUIForm* form = GetCurrentForm();
    form->DC.CursorPos = form->Pos - form->Scroll + local_pos;
    //form->DC.CursorMaxPos = GHMax(form->DC.CursorMaxPos, form->DC.CursorPos);
    form->DC.IsSetPos = true;
}

void GHUI::SetCursorPosX(float x)
{
    GHUIForm* form = GetCurrentForm();
    form->DC.CursorPos.x = form->Pos.x - form->Scroll.x + x;
    //form->DC.CursorMaxPos.x = GHMax(form->DC.CursorMaxPos.x, form->DC.CursorPos.x);
    form->DC.IsSetPos = true;
}

void GHUI::SetCursorPosY(float y)
{
    GHUIForm* form = GetCurrentForm();
    form->DC.CursorPos.y = form->Pos.y - form->Scroll.y + y;
    //form->DC.CursorMaxPos.y = GHMax(form->DC.CursorMaxPos.y, form->DC.CursorPos.y);
    form->DC.IsSetPos = true;
}

GHVec2 GHUI::GetCursorStartPos()
{
    GHUIForm* form = GetCurrentFormRead();
    return form->DC.CursorStartPos - form->Pos;
}

void GHUI::Indent(float indent_w)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = GetCurrentForm();
    form->DC.Indent.x += (indent_w != 0.0f) ? indent_w : g.Style.IndentSpacing;
    form->DC.CursorPos.x = form->Pos.x + form->DC.Indent.x + form->DC.ColumnsOffset.x;
}

void GHUI::Unindent(float indent_w)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = GetCurrentForm();
    form->DC.Indent.x -= (indent_w != 0.0f) ? indent_w : g.Style.IndentSpacing;
    form->DC.CursorPos.x = form->Pos.x + form->DC.Indent.x + form->DC.ColumnsOffset.x;
}

// Affect large frame+labels widgets only.
void GHUI::SetNextItemWidth(float item_width)
{
    GHUIContext& g = *GGHUI;
    g.NextItemData.Flags |= GHUINextItemDataFlags_HasWidth;
    g.NextItemData.Width = item_width;
}

// FIXME: Remove the == 0.0f behavior?
void GHUI::PushItemWidth(float item_width)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    form->DC.ItemWidthStack.push_back(form->DC.ItemWidth); // Backup current width
    form->DC.ItemWidth = (item_width == 0.0f ? form->ItemWidthDefault : item_width);
    g.NextItemData.Flags &= ~GHUINextItemDataFlags_HasWidth;
}

void GHUI::PushMultiItemsWidths(int components, float w_full)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    const GHUIStyle& style = g.Style;
    const float w_item_one  = GHMax(1.0f, GH_TRUNC((w_full - (style.ItemInnerSpacing.x) * (components - 1)) / (float)components));
    const float w_item_last = GHMax(1.0f, GH_TRUNC(w_full - (w_item_one + style.ItemInnerSpacing.x) * (components - 1)));
    form->DC.ItemWidthStack.push_back(form->DC.ItemWidth); // Backup current width
    form->DC.ItemWidthStack.push_back(w_item_last);
    for (int i = 0; i < components - 2; i++)
        form->DC.ItemWidthStack.push_back(w_item_one);
    form->DC.ItemWidth = (components == 1) ? w_item_last : w_item_one;
    g.NextItemData.Flags &= ~GHUINextItemDataFlags_HasWidth;
}

void GHUI::PopItemWidth()
{
    GHUIForm* form = GetCurrentForm();
    form->DC.ItemWidth = form->DC.ItemWidthStack.back();
    form->DC.ItemWidthStack.pop_back();
}

// Calculate default item width given value passed to PushItemWidth() or SetNextItemWidth().
// The SetNextItemWidth() data is generally cleared/consumed by ItemAdd() or NextItemData.ClearFlags()
float GHUI::CalcItemWidth()
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    float w;
    if (g.NextItemData.Flags & GHUINextItemDataFlags_HasWidth)
        w = g.NextItemData.Width;
    else
        w = form->DC.ItemWidth;
    if (w < 0.0f)
    {
        float region_max_x = GetContentRegionMaxAbs().x;
        w = GHMax(1.0f, region_max_x - form->DC.CursorPos.x + w);
    }
    w = GH_TRUNC(w);
    return w;
}

// [Internal] Calculate full item size given user provided 'size' parameter and default width/height. Default width is often == CalcItemWidth().
// Those two functions CalcItemWidth vs CalcItemSize are awkwardly named because they are not fully symmetrical.
// Note that only CalcItemWidth() is publicly exposed.
// The 4.0f here may be changed to match CalcItemWidth() and/or BeginChild() (right now we have a mismatch which is harmless but undesirable)
GHVec2 GHUI::CalcItemSize(GHVec2 size, float default_w, float default_h)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;

    GHVec2 region_max;
    if (size.x < 0.0f || size.y < 0.0f)
        region_max = GetContentRegionMaxAbs();

    if (size.x == 0.0f)
        size.x = default_w;
    else if (size.x < 0.0f)
        size.x = GHMax(4.0f, region_max.x - form->DC.CursorPos.x + size.x);

    if (size.y == 0.0f)
        size.y = default_h;
    else if (size.y < 0.0f)
        size.y = GHMax(4.0f, region_max.y - form->DC.CursorPos.y + size.y);

    return size;
}

float GHUI::GetTextLineHeight()
{
    GHUIContext& g = *GGHUI;
    return g.FontSize;
}

float GHUI::GetTextLineHeightWithSpacing()
{
    GHUIContext& g = *GGHUI;
    return g.FontSize + g.Style.ItemSpacing.y;
}

float GHUI::GetFrameHeight()
{
    GHUIContext& g = *GGHUI;
    return g.FontSize + g.Style.FramePadding.y * 2.0f;
}

float GHUI::GetFrameHeightWithSpacing()
{
    GHUIContext& g = *GGHUI;
    return g.FontSize + g.Style.FramePadding.y * 2.0f + g.Style.ItemSpacing.y;
}

bool GHUI::IsBackgroundFocused(){
    return BackgroundFocused;
}

// FIXME: All the Contents Region function are messy or misleading. WE WILL AIM TO OBSOLETE ALL OF THEM WITH A NEW "WORK RECT" API. Thanks for your patience!

// FIXME: This is in form space (not screen space!).
GHVec2 GHUI::GetContentRegionMax()
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    GHVec2 mx = (form->DC.CurrentColumns || g.CurrentTable) ? form->WorkRect.Max : form->ContentRegionRect.Max;
    return mx - form->Pos;
}

// [Internal] Absolute coordinate. Saner. This is not exposed until we finishing refactoring work rect features.
GHVec2 GHUI::GetContentRegionMaxAbs()
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    GHVec2 mx = (form->DC.CurrentColumns || g.CurrentTable) ? form->WorkRect.Max : form->ContentRegionRect.Max;
    return mx;
}

GHVec2 GHUI::GetContentRegionAvail()
{
    GHUIForm* form = GGHUI->CurrentForm;
    return GetContentRegionMaxAbs() - form->DC.CursorPos;
}

// In form space (not screen space!)
GHVec2 GHUI::GetFormContentRegionMin()
{
    GHUIForm* form = GGHUI->CurrentForm;
    return form->ContentRegionRect.Min - form->Pos;
}

GHVec2 GHUI::GetFormContentRegionMax()
{
    GHUIForm* form = GGHUI->CurrentForm;
    return form->ContentRegionRect.Max - form->Pos;
}

// Lock horizontal starting position + capture group bounding box into one "item" (so you can use IsItemHovered() or layout primitives such as SameLine() on whole group, etc.)
// Groups are currently a mishmash of functionalities which should perhaps be clarified and separated.
// FIXME-OPT: Could we safely early out on ->SkipItems?
void GHUI::BeginGroup()
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;

    g.GroupStack.resize(g.GroupStack.Size + 1);
    GHUIGroupData& group_data = g.GroupStack.back();
    group_data.FormID = form->ID;
    group_data.BackupCursorPos = form->DC.CursorPos;
    group_data.BackupCursorPosPrevLine = form->DC.CursorPosPrevLine;
    group_data.BackupCursorMaxPos = form->DC.CursorMaxPos;
    group_data.BackupIndent = form->DC.Indent;
    group_data.BackupGroupOffset = form->DC.GroupOffset;
    group_data.BackupCurrLineSize = form->DC.CurrLineSize;
    group_data.BackupCurrLineTextBaseOffset = form->DC.CurrLineTextBaseOffset;
    group_data.BackupActiveIdIsAlive = g.ActiveIdIsAlive;
    group_data.BackupHoveredIdIsAlive = g.HoveredId != 0;
    group_data.BackupIsSameLine = form->DC.IsSameLine;
    group_data.BackupActiveIdPreviousFrameIsAlive = g.ActiveIdPreviousFrameIsAlive;
    group_data.EmitItem = true;

    form->DC.GroupOffset.x = form->DC.CursorPos.x - form->Pos.x - form->DC.ColumnsOffset.x;
    form->DC.Indent = form->DC.GroupOffset;
    form->DC.CursorMaxPos = form->DC.CursorPos;
    form->DC.CurrLineSize = GHVec2(0.0f, 0.0f);
    if (g.LogEnabled)
        g.LogLinePosY = -FLT_MAX; // To enforce a carriage return
}

void GHUI::EndGroup()
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    GH_ASSERT(g.GroupStack.Size > 0); // Mismatched BeginGroup()/EndGroup() calls

    GHUIGroupData& group_data = g.GroupStack.back();
    GH_ASSERT(group_data.FormID == form->ID); // EndGroup() in wrong form?

    if (form->DC.IsSetPos)
        ErrorCheckUsingSetCursorPosToExtendParentBoundaries();

    GHRect group_bb(group_data.BackupCursorPos, GHMax(form->DC.CursorMaxPos, group_data.BackupCursorPos));

    form->DC.CursorPos = group_data.BackupCursorPos;
    form->DC.CursorPosPrevLine = group_data.BackupCursorPosPrevLine;
    form->DC.CursorMaxPos = GHMax(group_data.BackupCursorMaxPos, form->DC.CursorMaxPos);
    form->DC.Indent = group_data.BackupIndent;
    form->DC.GroupOffset = group_data.BackupGroupOffset;
    form->DC.CurrLineSize = group_data.BackupCurrLineSize;
    form->DC.CurrLineTextBaseOffset = group_data.BackupCurrLineTextBaseOffset;
    form->DC.IsSameLine = group_data.BackupIsSameLine;
    if (g.LogEnabled)
        g.LogLinePosY = -FLT_MAX; // To enforce a carriage return

    if (!group_data.EmitItem)
    {
        g.GroupStack.pop_back();
        return;
    }

    form->DC.CurrLineTextBaseOffset = GHMax(form->DC.PrevLineTextBaseOffset, group_data.BackupCurrLineTextBaseOffset);      // FIXME: Incorrect, we should grab the base offset from the *first line* of the group but it is hard to obtain now.
    ItemSize(group_bb.GetSize());
    ItemAdd(group_bb, 0, NULL, GHUIItemFlags_NoTabStop);

    // If the current ActiveId was declared within the boundary of our group, we copy it to LastItemId so IsItemActive(), IsItemDeactivated() etc. will be functional on the entire group.
    // It would be neater if we replaced form.DC.LastItemId by e.g. 'bool LastItemIsActive', but would put a little more burden on individual widgets.
    // Also if you grep for LastItemId you'll notice it is only used in that context.
    // (The two tests not the same because ActiveIdIsAlive is an ID itself, in order to be able to handle ActiveId being overwritten during the frame.)
    const bool group_contains_curr_active_id = (group_data.BackupActiveIdIsAlive != g.ActiveId) && (g.ActiveIdIsAlive == g.ActiveId) && g.ActiveId;
    const bool group_contains_prev_active_id = (group_data.BackupActiveIdPreviousFrameIsAlive == false) && (g.ActiveIdPreviousFrameIsAlive == true);
    if (group_contains_curr_active_id)
        g.LastItemData.ID = g.ActiveId;
    else if (group_contains_prev_active_id)
        g.LastItemData.ID = g.ActiveIdPreviousFrame;
    g.LastItemData.Rect = group_bb;

    // Forward Hovered flag
    const bool group_contains_curr_hovered_id = (group_data.BackupHoveredIdIsAlive == false) && g.HoveredId != 0;
    if (group_contains_curr_hovered_id)
        g.LastItemData.StatusFlags |= GHUIItemStatusFlags_HoveredForm;

    // Forward Edited flag
    if (group_contains_curr_active_id && g.ActiveIdHasBeenEditedThisFrame)
        g.LastItemData.StatusFlags |= GHUIItemStatusFlags_Edited;

    // Forward Deactivated flag
    g.LastItemData.StatusFlags |= GHUIItemStatusFlags_HasDeactivated;
    if (group_contains_prev_active_id && g.ActiveId != g.ActiveIdPreviousFrame)
        g.LastItemData.StatusFlags |= GHUIItemStatusFlags_Deactivated;

    g.GroupStack.pop_back();
    if (g.DebugShowGroupRects)
        form->DrawList->AddRect(group_bb.Min, group_bb.Max, GH_COL32(255,0,255,255));   // [Debug]
}


//-----------------------------------------------------------------------------
// [SECTION] SCROLLING
//-----------------------------------------------------------------------------

// Helper to snap on edges when aiming at an item very close to the edge,
// So the difference between FormPadding and ItemSpacing will be in the visible area after scrolling.
// When we refactor the scrolling API this may be configurable with a flag?
// Note that the effect for this won't be visible on X axis with default Style settings as FormPadding.x == ItemSpacing.x by default.
static float CalcScrollEdgeSnap(float target, float snap_min, float snap_max, float snap_threshold, float center_ratio)
{
    if (target <= snap_min + snap_threshold)
        return GHLerp(snap_min, target, center_ratio);
    if (target >= snap_max - snap_threshold)
        return GHLerp(target, snap_max, center_ratio);
    return target;
}

static GHVec2 CalcNextScrollFromScrollTargetAndClamp(GHUIForm* form)
{
    GHVec2 scroll = form->Scroll;
    GHVec2 decoration_size(form->DecoOuterSizeX1 + form->DecoInnerSizeX1 + form->DecoOuterSizeX2, form->DecoOuterSizeY1 + form->DecoInnerSizeY1 + form->DecoOuterSizeY2);
    for (int axis = 0; axis < 2; axis++)
    {
        if (form->ScrollTarget[axis] < FLT_MAX)
        {
            float center_ratio = form->ScrollTargetCenterRatio[axis];
            float scroll_target = form->ScrollTarget[axis];
            if (form->ScrollTargetEdgeSnapDist[axis] > 0.0f)
            {
                float snap_min = 0.0f;
                float snap_max = form->ScrollMax[axis] + form->SizeFull[axis] - decoration_size[axis];
                scroll_target = CalcScrollEdgeSnap(scroll_target, snap_min, snap_max, form->ScrollTargetEdgeSnapDist[axis], center_ratio);
            }
            scroll[axis] = scroll_target - center_ratio * (form->SizeFull[axis] - decoration_size[axis]);
        }
        scroll[axis] = GH_TRUNC(GHMax(scroll[axis], 0.0f));
        if (!form->Collapsed && !form->SkipItems)
            scroll[axis] = GHMin(scroll[axis], form->ScrollMax[axis]);
    }
    return scroll;
}

void GHUI::ScrollToItem(GHUIScrollFlags flags)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    ScrollToRectEx(form, g.LastItemData.NavRect, flags);
}

void GHUI::ScrollToRect(GHUIForm* form, const GHRect& item_rect, GHUIScrollFlags flags)
{
    ScrollToRectEx(form, item_rect, flags);
}

// Scroll to keep newly navigated item fully into view
GHVec2 GHUI::ScrollToRectEx(GHUIForm* form, const GHRect& item_rect, GHUIScrollFlags flags)
{
    GHUIContext& g = *GGHUI;
    GHRect scroll_rect(form->InnerRect.Min - GHVec2(1, 1), form->InnerRect.Max + GHVec2(1, 1));
    scroll_rect.Min.x = GHMin(scroll_rect.Min.x + form->DecoInnerSizeX1, scroll_rect.Max.x);
    scroll_rect.Min.y = GHMin(scroll_rect.Min.y + form->DecoInnerSizeY1, scroll_rect.Max.y);
    //GetForegroundDrawList(form)->AddRect(item_rect.Min, item_rect.Max, GH_COL32(255,0,0,255), 0.0f, 0, 5.0f); // [DEBUG]
    //GetForegroundDrawList(form)->AddRect(scroll_rect.Min, scroll_rect.Max, GH_COL32_WHITE); // [DEBUG]

    // Check that only one behavior is selected per axis
    GH_ASSERT((flags & GHUIScrollFlags_MaskX_) == 0 || GHIsPowerOfTwo(flags & GHUIScrollFlags_MaskX_));
    GH_ASSERT((flags & GHUIScrollFlags_MaskY_) == 0 || GHIsPowerOfTwo(flags & GHUIScrollFlags_MaskY_));

    // Defaults
    GHUIScrollFlags in_flags = flags;
    if ((flags & GHUIScrollFlags_MaskX_) == 0 && form->ScrollbarX)
        flags |= GHUIScrollFlags_KeepVisibleEdgeX;
    if ((flags & GHUIScrollFlags_MaskY_) == 0)
        flags |= form->Appearing ? GHUIScrollFlags_AlwaysCenterY : GHUIScrollFlags_KeepVisibleEdgeY;

    const bool fully_visible_x = item_rect.Min.x >= scroll_rect.Min.x && item_rect.Max.x <= scroll_rect.Max.x;
    const bool fully_visible_y = item_rect.Min.y >= scroll_rect.Min.y && item_rect.Max.y <= scroll_rect.Max.y;
    const bool can_be_fully_visible_x = (item_rect.GetWidth() + g.Style.ItemSpacing.x * 2.0f) <= scroll_rect.GetWidth() || (form->AutoFitFramesX > 0) || (form->Flags & GHUIFormFlags_AlwaysAutoResize) != 0;
    const bool can_be_fully_visible_y = (item_rect.GetHeight() + g.Style.ItemSpacing.y * 2.0f) <= scroll_rect.GetHeight() || (form->AutoFitFramesY > 0) || (form->Flags & GHUIFormFlags_AlwaysAutoResize) != 0;

    if ((flags & GHUIScrollFlags_KeepVisibleEdgeX) && !fully_visible_x)
    {
        if (item_rect.Min.x < scroll_rect.Min.x || !can_be_fully_visible_x)
            SetScrollFromPosX(form, item_rect.Min.x - g.Style.ItemSpacing.x - form->Pos.x, 0.0f);
        else if (item_rect.Max.x >= scroll_rect.Max.x)
            SetScrollFromPosX(form, item_rect.Max.x + g.Style.ItemSpacing.x - form->Pos.x, 1.0f);
    }
    else if (((flags & GHUIScrollFlags_KeepVisibleCenterX) && !fully_visible_x) || (flags & GHUIScrollFlags_AlwaysCenterX))
    {
        if (can_be_fully_visible_x)
            SetScrollFromPosX(form, GHTrunc((item_rect.Min.x + item_rect.Max.x) * 0.5f) - form->Pos.x, 0.5f);
        else
            SetScrollFromPosX(form, item_rect.Min.x - form->Pos.x, 0.0f);
    }

    if ((flags & GHUIScrollFlags_KeepVisibleEdgeY) && !fully_visible_y)
    {
        if (item_rect.Min.y < scroll_rect.Min.y || !can_be_fully_visible_y)
            SetScrollFromPosY(form, item_rect.Min.y - g.Style.ItemSpacing.y - form->Pos.y, 0.0f);
        else if (item_rect.Max.y >= scroll_rect.Max.y)
            SetScrollFromPosY(form, item_rect.Max.y + g.Style.ItemSpacing.y - form->Pos.y, 1.0f);
    }
    else if (((flags & GHUIScrollFlags_KeepVisibleCenterY) && !fully_visible_y) || (flags & GHUIScrollFlags_AlwaysCenterY))
    {
        if (can_be_fully_visible_y)
            SetScrollFromPosY(form, GHTrunc((item_rect.Min.y + item_rect.Max.y) * 0.5f) - form->Pos.y, 0.5f);
        else
            SetScrollFromPosY(form, item_rect.Min.y - form->Pos.y, 0.0f);
    }

    GHVec2 next_scroll = CalcNextScrollFromScrollTargetAndClamp(form);
    GHVec2 delta_scroll = next_scroll - form->Scroll;

    // Also scroll parent form to keep us into view if necessary
    if (!(flags & GHUIScrollFlags_NoScrollParent) && (form->Flags & GHUIFormFlags_ChildForm))
    {
        // FIXME-SCROLL: May be an option?
        if ((in_flags & (GHUIScrollFlags_AlwaysCenterX | GHUIScrollFlags_KeepVisibleCenterX)) != 0)
            in_flags = (in_flags & ~GHUIScrollFlags_MaskX_) | GHUIScrollFlags_KeepVisibleEdgeX;
        if ((in_flags & (GHUIScrollFlags_AlwaysCenterY | GHUIScrollFlags_KeepVisibleCenterY)) != 0)
            in_flags = (in_flags & ~GHUIScrollFlags_MaskY_) | GHUIScrollFlags_KeepVisibleEdgeY;
        delta_scroll += ScrollToRectEx(form->ParentForm, GHRect(item_rect.Min - delta_scroll, item_rect.Max - delta_scroll), in_flags);
    }

    return delta_scroll;
}

float GHUI::GetScrollX()
{
    GHUIForm* form = GGHUI->CurrentForm;
    return form->Scroll.x;
}

float GHUI::GetScrollY()
{
    GHUIForm* form = GGHUI->CurrentForm;
    return form->Scroll.y;
}

float GHUI::GetScrollMaxX()
{
    GHUIForm* form = GGHUI->CurrentForm;
    return form->ScrollMax.x;
}

float GHUI::GetScrollMaxY()
{
    GHUIForm* form = GGHUI->CurrentForm;
    return form->ScrollMax.y;
}

void GHUI::SetScrollX(GHUIForm* form, float scroll_x)
{
    form->ScrollTarget.x = scroll_x;
    form->ScrollTargetCenterRatio.x = 0.0f;
    form->ScrollTargetEdgeSnapDist.x = 0.0f;
}

void GHUI::SetScrollY(GHUIForm* form, float scroll_y)
{
    form->ScrollTarget.y = scroll_y;
    form->ScrollTargetCenterRatio.y = 0.0f;
    form->ScrollTargetEdgeSnapDist.y = 0.0f;
}

void GHUI::SetScrollX(float scroll_x)
{
    GHUIContext& g = *GGHUI;
    SetScrollX(g.CurrentForm, scroll_x);
}

void GHUI::SetScrollY(float scroll_y)
{
    GHUIContext& g = *GGHUI;
    SetScrollY(g.CurrentForm, scroll_y);
}

// Note that a local position will vary depending on initial scroll value,
// This is a little bit confusing so bear with us:
//  - local_pos = (absolution_pos - form->Pos)
//  - So local_x/local_y are 0.0f for a position at the upper-left corner of a form,
//    and generally local_x/local_y are >(padding+decoration) && <(size-padding-decoration) when in the visible area.
//  - They mostly exist because of legacy API.
// Following the rules above, when trying to work with scrolling code, consider that:
//  - SetScrollFromPosY(0.0f) == SetScrollY(0.0f + scroll.y) == has no effect!
//  - SetScrollFromPosY(-scroll.y) == SetScrollY(-scroll.y + scroll.y) == SetScrollY(0.0f) == reset scroll. Of course writing SetScrollY(0.0f) directly then makes more sense
// We store a target position so centering and clamping can occur on the next frame when we are guaranteed to have a known form size
void GHUI::SetScrollFromPosX(GHUIForm* form, float local_x, float center_x_ratio)
{
    GH_ASSERT(center_x_ratio >= 0.0f && center_x_ratio <= 1.0f);
    form->ScrollTarget.x = GH_TRUNC(local_x - form->DecoOuterSizeX1 - form->DecoInnerSizeX1 + form->Scroll.x); // Convert local position to scroll offset
    form->ScrollTargetCenterRatio.x = center_x_ratio;
    form->ScrollTargetEdgeSnapDist.x = 0.0f;
}

void GHUI::SetScrollFromPosY(GHUIForm* form, float local_y, float center_y_ratio)
{
    GH_ASSERT(center_y_ratio >= 0.0f && center_y_ratio <= 1.0f);
    form->ScrollTarget.y = GH_TRUNC(local_y - form->DecoOuterSizeY1 - form->DecoInnerSizeY1 + form->Scroll.y); // Convert local position to scroll offset
    form->ScrollTargetCenterRatio.y = center_y_ratio;
    form->ScrollTargetEdgeSnapDist.y = 0.0f;
}

void GHUI::SetScrollFromPosX(float local_x, float center_x_ratio)
{
    GHUIContext& g = *GGHUI;
    SetScrollFromPosX(g.CurrentForm, local_x, center_x_ratio);
}

void GHUI::SetScrollFromPosY(float local_y, float center_y_ratio)
{
    GHUIContext& g = *GGHUI;
    SetScrollFromPosY(g.CurrentForm, local_y, center_y_ratio);
}

// center_x_ratio: 0.0f left of last item, 0.5f horizontal center of last item, 1.0f right of last item.
void GHUI::SetScrollHereX(float center_x_ratio)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    float spacing_x = GHMax(form->FormPadding.x, g.Style.ItemSpacing.x);
    float target_pos_x = GHLerp(g.LastItemData.Rect.Min.x - spacing_x, g.LastItemData.Rect.Max.x + spacing_x, center_x_ratio);
    SetScrollFromPosX(form, target_pos_x - form->Pos.x, center_x_ratio); // Convert from absolute to local pos

    // Tweak: snap on edges when aiming at an item very close to the edge
    form->ScrollTargetEdgeSnapDist.x = GHMax(0.0f, form->FormPadding.x - spacing_x);
}

// center_y_ratio: 0.0f top of last item, 0.5f vertical center of last item, 1.0f bottom of last item.
void GHUI::SetScrollHereY(float center_y_ratio)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    float spacing_y = GHMax(form->FormPadding.y, g.Style.ItemSpacing.y);
    float target_pos_y = GHLerp(form->DC.CursorPosPrevLine.y - spacing_y, form->DC.CursorPosPrevLine.y + form->DC.PrevLineSize.y + spacing_y, center_y_ratio);
    SetScrollFromPosY(form, target_pos_y - form->Pos.y, center_y_ratio); // Convert from absolute to local pos

    // Tweak: snap on edges when aiming at an item very close to the edge
    form->ScrollTargetEdgeSnapDist.y = GHMax(0.0f, form->FormPadding.y - spacing_y);
}

//-----------------------------------------------------------------------------
// [SECTION] TOOLTIPS
//-----------------------------------------------------------------------------

bool GHUI::BeginTooltip()
{
    return BeginTooltipEx(GHUITooltipFlags_None, GHUIFormFlags_None);
}

bool GHUI::BeginItemTooltip()
{
    if (!IsItemHovered(GHUIHoveredFlags_ForTooltip))
        return false;
    return BeginTooltipEx(GHUITooltipFlags_None, GHUIFormFlags_None);
}

bool GHUI::BeginTooltipEx(GHUITooltipFlags tooltip_flags, GHUIFormFlags extra_form_flags)
{
    GHUIContext& g = *GGHUI;

    if (g.DragDropWithinSource || g.DragDropWithinTarget)
    {
        // Drag and Drop tooltips are positioning differently than other tooltips:
        // - offset visibility to increase visibility around mouse.
        // - never clamp within outer viewport boundary.
        // We call SetNextFormPos() to enforce position and disable clamping.
        // See FindBestFormPosForPopup() for positionning logic of other tooltips (not drag and drop ones).
        //GHVec2 tooltip_pos = g.IO.MousePos - g.ActiveIdClickOffset - g.Style.FormPadding;
        GHVec2 tooltip_pos = g.IO.MousePos + TOOLTIP_DEFAULT_OFFSET * g.Style.MouseCursorScale;
        SetNextFormPos(tooltip_pos);
        SetNextFormBgAlpha(g.Style.Colors[GHUICol_PopupBg].w * 0.60f);
        //PushStyleVar(GHUIStyleVar_Alpha, g.Style.Alpha * 0.60f); // This would be nice but e.g ColorButton with checkboard has issue with transparent colors :(
        tooltip_flags |= GHUITooltipFlags_OverridePrevious;
    }

    char form_name[16];
    GHFormatString(form_name, GH_ARRAYSIZE(form_name), "##Tooltip_%02d", g.TooltipOverrideCount);
    if (tooltip_flags & GHUITooltipFlags_OverridePrevious)
        if (GHUIForm* form = FindFormByName(form_name))
            if (form->Active)
            {
                // Hide previous tooltip from being displayed. We can't easily "reset" the content of a form so we create a new one.
                SetFormHiddendAndSkipItemsForCurrentFrame(form);
                GHFormatString(form_name, GH_ARRAYSIZE(form_name), "##Tooltip_%02d", ++g.TooltipOverrideCount);
            }
    GHUIFormFlags flags = GHUIFormFlags_Tooltip | GHUIFormFlags_NoInputs | GHUIFormFlags_NoTitleBar | GHUIFormFlags_NoMove | GHUIFormFlags_NoResize | GHUIFormFlags_NoSavedSettings | GHUIFormFlags_AlwaysAutoResize;
    Begin(form_name, NULL, flags | extra_form_flags);
    // 2023-03-09: Added bool return value to the API, but currently always returning true.
    // If this ever returns false we need to update BeginDragDropSource() accordingly.
    //if (!ret)
    //    End();
    //return ret;
    return true;
}

void GHUI::EndTooltip()
{
    GH_ASSERT(GetCurrentFormRead()->Flags & GHUIFormFlags_Tooltip);   // Mismatched BeginTooltip()/EndTooltip() calls
    End();
}

void GHUI::SetTooltip(const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    SetTooltipV(fmt, args);
    va_end(args);
}

void GHUI::SetTooltipV(const char* fmt, va_list args)
{
    if (!BeginTooltipEx(GHUITooltipFlags_OverridePrevious, GHUIFormFlags_None))
        return;
    TextV(fmt, args);
    EndTooltip();
}

// Shortcut to use 'style.HoverFlagsForTooltipMouse' or 'style.HoverFlagsForTooltipNav'.
// Defaults to == GHUIHoveredFlags_Stationary | GHUIHoveredFlags_DelayShort when using the mouse.
void GHUI::SetItemTooltip(const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    if (IsItemHovered(GHUIHoveredFlags_ForTooltip))
        SetTooltipV(fmt, args);
    va_end(args);
}

void GHUI::SetItemTooltipV(const char* fmt, va_list args)
{
    if (IsItemHovered(GHUIHoveredFlags_ForTooltip))
        SetTooltipV(fmt, args);
}


//-----------------------------------------------------------------------------
// [SECTION] POPUPS
//-----------------------------------------------------------------------------

// Supported flags: GHUIPopupFlags_AnyPopupId, GHUIPopupFlags_AnyPopupLevel
bool GHUI::IsPopupOpen(GHUIID id, GHUIPopupFlags popup_flags)
{
    GHUIContext& g = *GGHUI;
    if (popup_flags & GHUIPopupFlags_AnyPopupId)
    {
        // Return true if any popup is open at the current BeginPopup() level of the popup stack
        // This may be used to e.g. test for another popups already opened to handle popups priorities at the same level.
        GH_ASSERT(id == 0);
        if (popup_flags & GHUIPopupFlags_AnyPopupLevel)
            return g.OpenPopupStack.Size > 0;
        else
            return g.OpenPopupStack.Size > g.BeginPopupStack.Size;
    }
    else
    {
        if (popup_flags & GHUIPopupFlags_AnyPopupLevel)
        {
            // Return true if the popup is open anywhere in the popup stack
            for (int n = 0; n < g.OpenPopupStack.Size; n++)
                if (g.OpenPopupStack[n].PopupId == id)
                    return true;
            return false;
        }
        else
        {
            // Return true if the popup is open at the current BeginPopup() level of the popup stack (this is the most-common query)
            return g.OpenPopupStack.Size > g.BeginPopupStack.Size && g.OpenPopupStack[g.BeginPopupStack.Size].PopupId == id;
        }
    }
}

bool GHUI::IsPopupOpen(const char* str_id, GHUIPopupFlags popup_flags)
{
    GHUIContext& g = *GGHUI;
    GHUIID id = (popup_flags & GHUIPopupFlags_AnyPopupId) ? 0 : g.CurrentForm->GetID(str_id);
    if ((popup_flags & GHUIPopupFlags_AnyPopupLevel) && id != 0)
        GH_ASSERT(0 && "Cannot use IsPopupOpen() with a string id and GHUIPopupFlags_AnyPopupLevel."); // But non-string version is legal and used internally
    return IsPopupOpen(id, popup_flags);
}

// Also see FindBlockingModal(NULL)
GHUIForm* GHUI::GetTopMostPopupModal()
{
    GHUIContext& g = *GGHUI;
    for (int n = g.OpenPopupStack.Size - 1; n >= 0; n--)
        if (GHUIForm* popup = g.OpenPopupStack.Data[n].Form)
            if (popup->Flags & GHUIFormFlags_Modal)
                return popup;
    return NULL;
}

// See Demo->Stacked Modal to confirm what this is for.
GHUIForm* GHUI::GetTopMostAndVisiblePopupModal()
{
    GHUIContext& g = *GGHUI;
    for (int n = g.OpenPopupStack.Size - 1; n >= 0; n--)
        if (GHUIForm* popup = g.OpenPopupStack.Data[n].Form)
            if ((popup->Flags & GHUIFormFlags_Modal) && IsFormActiveAndVisible(popup))
                return popup;
    return NULL;
}

void GHUI::OpenPopup(const char* str_id, GHUIPopupFlags popup_flags)
{
    GHUIContext& g = *GGHUI;
    GHUIID id = g.CurrentForm->GetID(str_id);
    GHUI_DEBUG_LOG_POPUP("[popup] OpenPopup(\"%s\" -> 0x%08X)\n", str_id, id);
    OpenPopupEx(id, popup_flags);
}

void GHUI::OpenPopup(GHUIID id, GHUIPopupFlags popup_flags)
{
    OpenPopupEx(id, popup_flags);
}

// Mark popup as open (toggle toward open state).
// Popups are closed when user click outside, or activate a pressable item, or CloseCurrentPopup() is called within a BeginPopup()/EndPopup() block.
// Popup identifiers are relative to the current ID-stack (so OpenPopup and BeginPopup needs to be at the same level).
// One open popup per level of the popup hierarchy (NB: when assigning we reset the Form member of GHUIPopupRef to NULL)
void GHUI::OpenPopupEx(GHUIID id, GHUIPopupFlags popup_flags)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* parent_form = g.CurrentForm;
    const int current_stack_size = g.BeginPopupStack.Size;

    if (popup_flags & GHUIPopupFlags_NoOpenOverExistingPopup)
        if (IsPopupOpen((GHUIID)0, GHUIPopupFlags_AnyPopupId))
            return;

    GHUIPopupData popup_ref; // Tagged as new ref as Form will be set back to NULL if we write this into OpenPopupStack.
    popup_ref.PopupId = id;
    popup_ref.Form = NULL;
    popup_ref.BackupNavForm = g.NavForm;            // When popup closes focus may be restored to NavForm (depend on form type).
    popup_ref.OpenFrameCount = g.FrameCount;
    popup_ref.OpenParentId = parent_form->IDStack.back();
    popup_ref.OpenPopupPos = NavCalcPreferredRefPos();
    popup_ref.OpenMousePos = IsMousePosValid(&g.IO.MousePos) ? g.IO.MousePos : popup_ref.OpenPopupPos;

    GHUI_DEBUG_LOG_POPUP("[popup] OpenPopupEx(0x%08X)\n", id);
    if (g.OpenPopupStack.Size < current_stack_size + 1)
    {
        g.OpenPopupStack.push_back(popup_ref);
    }
    else
    {
        // Gently handle the user mistakenly calling OpenPopup() every frame. It is a programming mistake! However, if we were to run the regular code path, the ui
        // would become completely unusable because the popup will always be in hidden-while-calculating-size state _while_ claiming focus. Which would be a very confusing
        // situation for the programmer. Instead, we silently allow the popup to proceed, it will keep reappearing and the programming error will be more obvious to understand.
        if (g.OpenPopupStack[current_stack_size].PopupId == id && g.OpenPopupStack[current_stack_size].OpenFrameCount == g.FrameCount - 1)
        {
            g.OpenPopupStack[current_stack_size].OpenFrameCount = popup_ref.OpenFrameCount;
        }
        else
        {
            // Close child popups if any, then flag popup for open/reopen
            ClosePopupToLevel(current_stack_size, false);
            g.OpenPopupStack.push_back(popup_ref);
        }

        // When reopening a popup we first refocus its parent, otherwise if its parent is itself a popup it would get closed by ClosePopupsOverForm().
        // This is equivalent to what ClosePopupToLevel() does.
        //if (g.OpenPopupStack[current_stack_size].PopupId == id)
        //    FocusForm(parent_form);
    }
}

// When popups are stacked, clicking on a lower level popups puts focus back to it and close popups above it.
// This function closes any popups that are over 'ref_form'.
void GHUI::ClosePopupsOverForm(GHUIForm* ref_form, bool restore_focus_to_form_under_popup)
{
    GHUIContext& g = *GGHUI;
    if (g.OpenPopupStack.Size == 0)
        return;

    // Don't close our own child popup forms.
    int popup_count_to_keep = 0;
    if (ref_form)
    {
        // Find the highest popup which is a descendant of the reference form (generally reference form = NavForm)
        for (; popup_count_to_keep < g.OpenPopupStack.Size; popup_count_to_keep++)
        {
            GHUIPopupData& popup = g.OpenPopupStack[popup_count_to_keep];
            if (!popup.Form)
                continue;
            GH_ASSERT((popup.Form->Flags & GHUIFormFlags_Popup) != 0);
            if (popup.Form->Flags & GHUIFormFlags_ChildForm)
                continue;

            // Trim the stack unless the popup is a direct parent of the reference form (the reference form is often the NavForm)
            // - With this stack of form, clicking/focusing Popup1 will close Popup2 and Popup3:
            //     Form -> Popup1 -> Popup2 -> Popup3
            // - Each popups may contain child forms, which is why we compare ->RootForm!
            //     Form -> Popup1 -> Popup1_Child -> Popup2 -> Popup2_Child
            bool ref_form_is_descendent_of_popup = false;
            for (int n = popup_count_to_keep; n < g.OpenPopupStack.Size; n++)
                if (GHUIForm* popup_form = g.OpenPopupStack[n].Form)
                    if (IsFormWithinBeginStackOf(ref_form, popup_form))
                    {
                        ref_form_is_descendent_of_popup = true;
                        break;
                    }
            if (!ref_form_is_descendent_of_popup)
                break;
        }
    }
    if (popup_count_to_keep < g.OpenPopupStack.Size) // This test is not required but it allows to set a convenient breakpoint on the statement below
    {
        GHUI_DEBUG_LOG_POPUP("[popup] ClosePopupsOverForm(\"%s\")\n", ref_form ? ref_form->StrID : "<NULL>");
        ClosePopupToLevel(popup_count_to_keep, restore_focus_to_form_under_popup);
    }
}

void GHUI::ClosePopupsExceptModals()
{
    GHUIContext& g = *GGHUI;

    int popup_count_to_keep;
    for (popup_count_to_keep = g.OpenPopupStack.Size; popup_count_to_keep > 0; popup_count_to_keep--)
    {
        GHUIForm* form = g.OpenPopupStack[popup_count_to_keep - 1].Form;
        if (!form || (form->Flags & GHUIFormFlags_Modal))
            break;
    }
    if (popup_count_to_keep < g.OpenPopupStack.Size) // This test is not required but it allows to set a convenient breakpoint on the statement below
        ClosePopupToLevel(popup_count_to_keep, true);
}

void GHUI::ClosePopupToLevel(int remaining, bool restore_focus_to_form_under_popup)
{
    GHUIContext& g = *GGHUI;
    GHUI_DEBUG_LOG_POPUP("[popup] ClosePopupToLevel(%d), restore_focus_to_form_under_popup=%d\n", remaining, restore_focus_to_form_under_popup);
    GH_ASSERT(remaining >= 0 && remaining < g.OpenPopupStack.Size);

    // Trim open popup stack
    GHUIForm* popup_form = g.OpenPopupStack[remaining].Form;
    GHUIForm* popup_backup_nav_form = g.OpenPopupStack[remaining].BackupNavForm;
    g.OpenPopupStack.resize(remaining);

    if (restore_focus_to_form_under_popup)
    {
        GHUIForm* focus_form = (popup_form && popup_form->Flags & GHUIFormFlags_ChildMenu) ? popup_form->ParentForm : popup_backup_nav_form;
        if (focus_form && !focus_form->WasActive && popup_form)
            FocusTopMostFormUnderOne(popup_form, NULL, NULL, GHUIFocusRequestFlags_RestoreFocusedChild); // Fallback
        else
            FocusForm(focus_form, (g.NavLayer == GHUINavLayer_Main) ? GHUIFocusRequestFlags_RestoreFocusedChild : GHUIFocusRequestFlags_None);
    }
}

// Close the popup we have begin-ed into.
void GHUI::CloseCurrentPopup()
{
    GHUIContext& g = *GGHUI;
    int popup_idx = g.BeginPopupStack.Size - 1;
    if (popup_idx < 0 || popup_idx >= g.OpenPopupStack.Size || g.BeginPopupStack[popup_idx].PopupId != g.OpenPopupStack[popup_idx].PopupId)
        return;

    // Closing a menu closes its top-most parent popup (unless a modal)
    while (popup_idx > 0)
    {
        GHUIForm* popup_form = g.OpenPopupStack[popup_idx].Form;
        GHUIForm* parent_popup_form = g.OpenPopupStack[popup_idx - 1].Form;
        bool close_parent = false;
        if (popup_form && (popup_form->Flags & GHUIFormFlags_ChildMenu))
            if (parent_popup_form && !(parent_popup_form->Flags & GHUIFormFlags_MenuBar))
                close_parent = true;
        if (!close_parent)
            break;
        popup_idx--;
    }
    GHUI_DEBUG_LOG_POPUP("[popup] CloseCurrentPopup %d -> %d\n", g.BeginPopupStack.Size - 1, popup_idx);
    ClosePopupToLevel(popup_idx, true);

    // A common pattern is to close a popup when selecting a menu item/selectable that will open another form.
    // To improve this usage pattern, we avoid nav highlight for a single frame in the parent form.
    // Similarly, we could avoid mouse hover highlight in this form but it is less visually problematic.
    if (GHUIForm* form = g.NavForm)
        form->DC.NavHideHighlightOneFrame = true;
}

// Attention! BeginPopup() adds default flags which BeginPopupEx()!
bool GHUI::BeginPopupEx(GHUIID id, GHUIFormFlags flags)
{
    GHUIContext& g = *GGHUI;
    if (!IsPopupOpen(id, GHUIPopupFlags_None))
    {
        g.NextFormData.ClearFlags(); // We behave like Begin() and need to consume those values
        return false;
    }

    char name[20];
    if (flags & GHUIFormFlags_ChildMenu)
        GHFormatString(name, GH_ARRAYSIZE(name), "##Menu_%02d", g.BeginMenuCount); // Recycle forms based on depth
    else
        GHFormatString(name, GH_ARRAYSIZE(name), "##Popup_%08x", id); // Not recycling, so we can close/open during the same frame

    flags |= GHUIFormFlags_Popup;
    bool is_open = Begin(name, NULL, flags);
    if (!is_open) // NB: Begin can return false when the popup is completely clipped (e.g. zero size display)
        EndPopup();

    return is_open;
}

bool GHUI::BeginPopup(const char* str_id, GHUIFormFlags flags)
{
    GHUIContext& g = *GGHUI;
    if (g.OpenPopupStack.Size <= g.BeginPopupStack.Size) // Early out for performance
    {
        g.NextFormData.ClearFlags(); // We behave like Begin() and need to consume those values
        return false;
    }
    flags |= GHUIFormFlags_AlwaysAutoResize | GHUIFormFlags_NoTitleBar | GHUIFormFlags_NoSavedSettings;
    GHUIID id = g.CurrentForm->GetID(str_id);
    return BeginPopupEx(id, flags);
}

// If 'p_open' is specified for a modal popup form, the popup will have a regular close button which will close the popup.
// Note that popup visibility status is owned by GHUI (and manipulated with e.g. OpenPopup).
// - *p_open set back to false in BeginPopupModal() when popup is not open.
// - if you set *p_open to false before calling BeginPopupModal(), it will close the popup.
bool GHUI::BeginPopupModal(const char* name, bool* p_open, GHUIFormFlags flags)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    const GHUIID id = form->GetID(name);
    if (!IsPopupOpen(id, GHUIPopupFlags_None))
    {
        g.NextFormData.ClearFlags(); // We behave like Begin() and need to consume those values
        if (p_open && *p_open)
            *p_open = false;
        return false;
    }

    // Center modal forms by default for increased visibility
    // (this won't really last as settings will kick in, and is mostly for backward compatibility. user may do the same themselves)
    // FIXME: Should test for (PosCond & form->SetFormPosAllowFlags) with the upcoming form.
    if ((g.NextFormData.Flags & GHUINextFormDataFlags_HasPos) == 0)
    {
        const GHUIViewport* viewport = GetMainViewport();
        SetNextFormPos(viewport->GetCenter(), GHUICond_FirstUseEver, GHVec2(0.5f, 0.5f));
    }

    flags |= GHUIFormFlags_Popup | GHUIFormFlags_Modal | GHUIFormFlags_NoMinimization;
    const bool is_open = Begin(name, p_open, flags);
    if (!is_open || (p_open && !*p_open)) // NB: is_open can be 'false' when the popup is completely clipped (e.g. zero size display)
    {
        EndPopup();
        if (is_open)
            ClosePopupToLevel(g.BeginPopupStack.Size, true);
        return false;
    }
    return is_open;
}

void GHUI::EndPopup()
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    GH_ASSERT(form->Flags & GHUIFormFlags_Popup);  // Mismatched BeginPopup()/EndPopup() calls
    GH_ASSERT(g.BeginPopupStack.Size > 0);

    // Make all menus and popups wrap around for now, may need to expose that policy (e.g. focus scope could include wrap/loop policy flags used by new move requests)
    if (g.NavForm == form)
        NavMoveRequestTryWrapping(form, GHUINavMoveFlags_LoopY);

    // Child-popups don't need to be laid out
    GH_ASSERT(g.WithinEndChild == false);
    if (form->Flags & GHUIFormFlags_ChildForm)
        g.WithinEndChild = true;
    End();
    g.WithinEndChild = false;
}

// Helper to open a popup if mouse button is released over the item
// - This is essentially the same as BeginPopupContextItem() but without the trailing BeginPopup()
void GHUI::OpenPopupOnItemClick(const char* str_id, GHUIPopupFlags popup_flags)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    int mouse_button = (popup_flags & GHUIPopupFlags_MouseButtonMask_);
    if (mouse_button >= GHUIMouseButton_COUNT)
        mouse_button = GHUIMouseButton_Left; // Default to left button if out of bounds
    if (IsMouseReleased(mouse_button) && IsItemHovered(GHUIHoveredFlags_AllowWhenBlockedByPopup))
    {
        GHUIID id = str_id ? form->GetID(str_id) : g.LastItemData.ID;    // If user hasn't passed an ID, we can use the LastItemID. Using LastItemID as a Popup ID won't conflict!
        GH_ASSERT(id != 0);                                             // You cannot pass a NULL str_id if the last item has no identifier (e.g. a Text() item)
        OpenPopupEx(id, popup_flags);
    }
}

// This is a helper to handle the simplest case of associating one named popup to one given widget.
// - To create a popup associated to the last item, you generally want to pass a NULL value to str_id.
// - To create a popup with a specific identifier, pass it in str_id.
//    - This is useful when using using BeginPopupContextItem() on an item which doesn't have an identifier, e.g. a Text() call.
//    - This is useful when multiple code locations may want to manipulate/open the same popup, given an explicit id.
// - You may want to handle the whole on user side if you have specific needs (e.g. tweaking IsItemHovered() parameters).
//   This is essentially the same as:
//       id = str_id ? GetID(str_id) : GetItemID();
//       OpenPopupOnItemClick(str_id, GHUIPopupFlags_MouseButtonRight);
//       return BeginPopup(id);
//   Which is essentially the same as:
//       id = str_id ? GetID(str_id) : GetItemID();
//       if (IsItemHovered() && IsMouseReleased(GHUIMouseButton_Right))
//           OpenPopup(id);
//       return BeginPopup(id);
//   The main difference being that this is tweaked to avoid computing the ID twice.
bool GHUI::BeginPopupContextItem(const char* str_id, GHUIPopupFlags popup_flags)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    if (form->SkipItems)
        return false;
    GHUIID id = str_id ? form->GetID(str_id) : g.LastItemData.ID;    // If user hasn't passed an ID, we can use the LastItemID. Using LastItemID as a Popup ID won't conflict!
    GH_ASSERT(id != 0);                                             // You cannot pass a NULL str_id if the last item has no identifier (e.g. a Text() item)
    int mouse_button = (popup_flags & GHUIPopupFlags_MouseButtonMask_);
    if (mouse_button >= GHUIMouseButton_COUNT)
        mouse_button = GHUIMouseButton_Left; // Default to left button if out of bounds
    if (IsMouseReleased(mouse_button) && IsItemHovered(GHUIHoveredFlags_AllowWhenBlockedByPopup))
        OpenPopupEx(id, popup_flags);
    return BeginPopupEx(id, GHUIFormFlags_AlwaysAutoResize | GHUIFormFlags_NoTitleBar | GHUIFormFlags_NoSavedSettings);
}

bool GHUI::BeginPopupContextForm(const char* str_id, GHUIPopupFlags popup_flags)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    if (!str_id)
        str_id = "form_context";
    GHUIID id = form->GetID(str_id);
    int mouse_button = (popup_flags & GHUIPopupFlags_MouseButtonMask_);
    if (mouse_button >= GHUIMouseButton_COUNT)
        mouse_button = GHUIMouseButton_Left; // Default to left button if out of bounds
    if (IsMouseReleased(mouse_button) && IsFormHovered(GHUIHoveredFlags_AllowWhenBlockedByPopup))
        if (!(popup_flags & GHUIPopupFlags_NoOpenOverItems) || !IsAnyItemHovered())
            OpenPopupEx(id, popup_flags);
    return BeginPopupEx(id, GHUIFormFlags_AlwaysAutoResize | GHUIFormFlags_NoTitleBar | GHUIFormFlags_NoSavedSettings);
}

bool GHUI::BeginPopupContextVoid(const char* str_id, GHUIPopupFlags popup_flags)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    if (!str_id)
        str_id = "void_context";
    GHUIID id = form->GetID(str_id);
    int mouse_button = (popup_flags & GHUIPopupFlags_MouseButtonMask_);
    if (mouse_button >= GHUIMouseButton_COUNT)
        mouse_button = GHUIMouseButton_Left; // Default to left button if out of bounds
    if (IsMouseReleased(mouse_button) && !IsFormHovered(GHUIHoveredFlags_AnyForm))
        if (GetTopMostPopupModal() == NULL)
            OpenPopupEx(id, popup_flags);
    return BeginPopupEx(id, GHUIFormFlags_AlwaysAutoResize | GHUIFormFlags_NoTitleBar | GHUIFormFlags_NoSavedSettings);
}

// r_avoid = the rectangle to avoid (e.g. for tooltip it is a rectangle around the mouse cursor which we want to avoid. for popups it's a small point around the cursor.)
// r_outer = the visible area rectangle, minus safe area padding. If our popup size won't fit because of safe area padding we ignore it.
// (r_outer is usually equivalent to the viewport rectangle minus padding, but when multi-viewports are enabled and monitor
//  information are available, it may represent the entire platform monitor from the frame of reference of the current viewport.
//  this allows us to have tooltips/popups displayed out of the parent viewport.)
GHVec2 GHUI::FindBestFormPosForPopupEx(const GHVec2& ref_pos, const GHVec2& size, GHUIDir* last_dir, const GHRect& r_outer, const GHRect& r_avoid, GHUIPopupPositionPolicy policy)
{
    GHVec2 base_pos_clamped = GHClamp(ref_pos, r_outer.Min, r_outer.Max - size);
    //GetForegroundDrawList()->AddRect(r_avoid.Min, r_avoid.Max, GH_COL32(255,0,0,255));
    //GetForegroundDrawList()->AddRect(r_outer.Min, r_outer.Max, GH_COL32(0,255,0,255));

    // Combo Box policy (we want a connecting edge)
    if (policy == GHUIPopupPositionPolicy_ComboBox)
    {
        const GHUIDir dir_prefered_order[GHUIDir_COUNT] = { GHUIDir_Down, GHUIDir_Right, GHUIDir_Left, GHUIDir_Up };
        for (int n = (*last_dir != GHUIDir_None) ? -1 : 0; n < GHUIDir_COUNT; n++)
        {
            const GHUIDir dir = (n == -1) ? *last_dir : dir_prefered_order[n];
            if (n != -1 && dir == *last_dir) // Already tried this direction?
                continue;
            GHVec2 pos;
            if (dir == GHUIDir_Down)  pos = GHVec2(r_avoid.Min.x, r_avoid.Max.y);          // Below, Toward Right (default)
            if (dir == GHUIDir_Right) pos = GHVec2(r_avoid.Min.x, r_avoid.Min.y - size.y); // Above, Toward Right
            if (dir == GHUIDir_Left)  pos = GHVec2(r_avoid.Max.x - size.x, r_avoid.Max.y); // Below, Toward Left
            if (dir == GHUIDir_Up)    pos = GHVec2(r_avoid.Max.x - size.x, r_avoid.Min.y - size.y); // Above, Toward Left
            if (!r_outer.Contains(GHRect(pos, pos + size)))
                continue;
            *last_dir = dir;
            return pos;
        }
    }

    // Tooltip and Default popup policy
    // (Always first try the direction we used on the last frame, if any)
    if (policy == GHUIPopupPositionPolicy_Tooltip || policy == GHUIPopupPositionPolicy_Default)
    {
        const GHUIDir dir_prefered_order[GHUIDir_COUNT] = { GHUIDir_Right, GHUIDir_Down, GHUIDir_Up, GHUIDir_Left };
        for (int n = (*last_dir != GHUIDir_None) ? -1 : 0; n < GHUIDir_COUNT; n++)
        {
            const GHUIDir dir = (n == -1) ? *last_dir : dir_prefered_order[n];
            if (n != -1 && dir == *last_dir) // Already tried this direction?
                continue;

            const float avail_w = (dir == GHUIDir_Left ? r_avoid.Min.x : r_outer.Max.x) - (dir == GHUIDir_Right ? r_avoid.Max.x : r_outer.Min.x);
            const float avail_h = (dir == GHUIDir_Up ? r_avoid.Min.y : r_outer.Max.y) - (dir == GHUIDir_Down ? r_avoid.Max.y : r_outer.Min.y);

            // If there's not enough room on one axis, there's no point in positioning on a side on this axis (e.g. when not enough width, use a top/bottom position to maximize available width)
            if (avail_w < size.x && (dir == GHUIDir_Left || dir == GHUIDir_Right))
                continue;
            if (avail_h < size.y && (dir == GHUIDir_Up || dir == GHUIDir_Down))
                continue;

            GHVec2 pos;
            pos.x = (dir == GHUIDir_Left) ? r_avoid.Min.x - size.x : (dir == GHUIDir_Right) ? r_avoid.Max.x : base_pos_clamped.x;
            pos.y = (dir == GHUIDir_Up) ? r_avoid.Min.y - size.y : (dir == GHUIDir_Down) ? r_avoid.Max.y : base_pos_clamped.y;

            // Clamp top-left corner of popup
            pos.x = GHMax(pos.x, r_outer.Min.x);
            pos.y = GHMax(pos.y, r_outer.Min.y);

            *last_dir = dir;
            return pos;
        }
    }

    // Fallback when not enough room:
    *last_dir = GHUIDir_None;

    // For tooltip we prefer avoiding the cursor at all cost even if it means that part of the tooltip won't be visible.
    if (policy == GHUIPopupPositionPolicy_Tooltip)
        return ref_pos + GHVec2(2, 2);

    // Otherwise try to keep within display
    GHVec2 pos = ref_pos;
    pos.x = GHMax(GHMin(pos.x + size.x, r_outer.Max.x) - size.x, r_outer.Min.x);
    pos.y = GHMax(GHMin(pos.y + size.y, r_outer.Max.y) - size.y, r_outer.Min.y);
    return pos;
}

// Note that this is used for popups, which can overlap the non work-area of individual viewports.
GHRect GHUI::GetPopupAllowedExtentRect(GHUIForm* form)
{
    GHUIContext& g = *GGHUI;
    GH_UNUSED(form);
    GHRect r_screen = ((GHUIViewportP*)(void*)GetMainViewport())->GetMainRect();
    GHVec2 padding = g.Style.DisplaySafeAreaPadding;
    r_screen.Expand(GHVec2((r_screen.GetWidth() > padding.x * 2) ? -padding.x : 0.0f, (r_screen.GetHeight() > padding.y * 2) ? -padding.y : 0.0f));
    return r_screen;
}

GHVec2 GHUI::FindBestFormPosForPopup(GHUIForm* form)
{
    GHUIContext& g = *GGHUI;

    GHRect r_outer = GetPopupAllowedExtentRect(form);
    if (form->Flags & GHUIFormFlags_ChildMenu)
    {
        // Child menus typically request _any_ position within the parent menu item, and then we move the new menu outside the parent bounds.
        // This is how we end up with child menus appearing (most-commonly) on the right of the parent menu.
        GH_ASSERT(g.CurrentForm == form);
        GHUIForm* parent_form = g.CurrentFormStack[g.CurrentFormStack.Size - 2].Form;
        float horizontal_overlap = g.Style.ItemInnerSpacing.x; // We want some overlap to convey the relative depth of each menu (currently the amount of overlap is hard-coded to style.ItemSpacing.x).
        GHRect r_avoid;
        if (parent_form->DC.MenuBarAppending)
            r_avoid = GHRect(-FLT_MAX, parent_form->ClipRect.Min.y, FLT_MAX, parent_form->ClipRect.Max.y); // Avoid parent menu-bar. If we wanted multi-line menu-bar, we may instead want to have the calling form setup e.g. a NextFormData.PosConstraintAvoidRect field
        else
            r_avoid = GHRect(parent_form->Pos.x + horizontal_overlap, -FLT_MAX, parent_form->Pos.x + parent_form->Size.x - horizontal_overlap - parent_form->ScrollbarSizes.x, FLT_MAX);
        return FindBestFormPosForPopupEx(form->Pos, form->Size, &form->AutoPosLastDirection, r_outer, r_avoid, GHUIPopupPositionPolicy_Default);
    }
    if (form->Flags & GHUIFormFlags_Popup)
    {
        return FindBestFormPosForPopupEx(form->Pos, form->Size, &form->AutoPosLastDirection, r_outer, GHRect(form->Pos, form->Pos), GHUIPopupPositionPolicy_Default); // Ideally we'd disable r_avoid here
    }
    if (form->Flags & GHUIFormFlags_Tooltip)
    {
        // Position tooltip (always follows mouse + clamp within outer boundaries)
        // Note that drag and drop tooltips are NOT using this path: BeginTooltipEx() manually sets their position.
        // In theory we could handle both cases in same location, but requires a bit of shuffling as drag and drop tooltips are calling SetFormPos() leading to 'form_pos_set_by_api' being set in Begin()
        GH_ASSERT(g.CurrentForm == form);
        const float scale = g.Style.MouseCursorScale;
        const GHVec2 ref_pos = NavCalcPreferredRefPos();
        const GHVec2 tooltip_pos = ref_pos + TOOLTIP_DEFAULT_OFFSET * scale;
        GHRect r_avoid;
        if (!g.NavDisableHighlight && g.NavDisableMouseHover && !(g.IO.ConfigFlags & GHUIConfigFlags_NavEnableSetMousePos))
            r_avoid = GHRect(ref_pos.x - 16, ref_pos.y - 8, ref_pos.x + 16, ref_pos.y + 8);
        else
            r_avoid = GHRect(ref_pos.x - 16, ref_pos.y - 8, ref_pos.x + 24 * scale, ref_pos.y + 24 * scale); // FIXME: Hard-coded based on mouse cursor shape expectation. Exact dimension not very important.
        //GetForegroundDrawList()->AddRect(r_avoid.Min, r_avoid.Max, GH_COL32(255, 0, 255, 255));
        return FindBestFormPosForPopupEx(tooltip_pos, form->Size, &form->AutoPosLastDirection, r_outer, r_avoid, GHUIPopupPositionPolicy_Tooltip);
    }
    GH_ASSERT(0);
    return form->Pos;
}

//-----------------------------------------------------------------------------
// [SECTION] KEYBOARD/GAMEPAD NAVIGATION
//-----------------------------------------------------------------------------

// FIXME-NAV: The existence of SetNavID vs SetFocusID vs FocusForm() needs to be clarified/reworked.
// In our terminology those should be interchangeable, yet right now this is super confusing.
// Those two functions are merely a legacy artifact, so at minimum naming should be clarified.

void GHUI::SetNavForm(GHUIForm* form)
{
    GHUIContext& g = *GGHUI;
    if (g.NavForm != form)
    {
        GHUI_DEBUG_LOG_FOCUS("[focus] SetNavForm(\"%s\")\n", form ? form->StrID : "<NULL>");
        g.NavForm = form;
        g.NavLastValidSelectionUserData = GHUISelectionUserData_Invalid;
    }
    g.NavInitRequest = g.NavMoveSubmitted = g.NavMoveScoringItems = false;
    NavUpdateAnyRequestFlag();
}

void GHUI::NavClearPreferredPosForAxis(GHUIAxis axis)
{
    GHUIContext& g = *GGHUI;
    g.NavForm->RootFormForNav->NavPreferredScoringPosRel[g.NavLayer][axis] = FLT_MAX;
}

void GHUI::SetNavID(GHUIID id, GHUINavLayer nav_layer, GHUIID focus_scope_id, const GHRect& rect_rel)
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(g.NavForm != NULL);
    GH_ASSERT(nav_layer == GHUINavLayer_Main || nav_layer == GHUINavLayer_Menu);
    g.NavId = id;
    g.NavLayer = nav_layer;
    g.NavFocusScopeId = focus_scope_id;
    g.NavForm->NavLastIds[nav_layer] = id;
    g.NavForm->NavRectRel[nav_layer] = rect_rel;

    // Clear preferred scoring position (NavMoveRequestApplyResult() will tend to restore it)
    NavClearPreferredPosForAxis(GHUIAxis_X);
    NavClearPreferredPosForAxis(GHUIAxis_Y);
}

void GHUI::SetFocusID(GHUIID id, GHUIForm* form)
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(id != 0);

    if (g.NavForm != form)
       SetNavForm(form);

    // Assume that SetFocusID() is called in the context where its form->DC.NavLayerCurrent and g.CurrentFocusScopeId are valid.
    // Note that form may be != g.CurrentForm (e.g. SetFocusID call in InputTextEx for multi-line text)
    const GHUINavLayer nav_layer = form->DC.NavLayerCurrent;
    g.NavId = id;
    g.NavLayer = nav_layer;
    g.NavFocusScopeId = g.CurrentFocusScopeId;
    form->NavLastIds[nav_layer] = id;
    if (g.LastItemData.ID == id)
        form->NavRectRel[nav_layer] = FormRectAbsToRel(form, g.LastItemData.NavRect);

    if (g.ActiveIdSource == GHUIInputSource_Keyboard || g.ActiveIdSource == GHUIInputSource_Gamepad)
        g.NavDisableMouseHover = true;
    else
        g.NavDisableHighlight = true;

    // Clear preferred scoring position (NavMoveRequestApplyResult() will tend to restore it)
    NavClearPreferredPosForAxis(GHUIAxis_X);
    NavClearPreferredPosForAxis(GHUIAxis_Y);
}

static GHUIDir GHGetDirQuadrantFromDelta(float dx, float dy)
{
    if (GHFabs(dx) > GHFabs(dy))
        return (dx > 0.0f) ? GHUIDir_Right : GHUIDir_Left;
    return (dy > 0.0f) ? GHUIDir_Down : GHUIDir_Up;
}

static float inline NavScoreItemDistInterval(float cand_min, float cand_max, float curr_min, float curr_max)
{
    if (cand_max < curr_min)
        return cand_max - curr_min;
    if (curr_max < cand_min)
        return cand_min - curr_max;
    return 0.0f;
}

// Scoring function for gamepad/keyboard directional navigation. Based on https://gist.github.com/rygorous/6981057
static bool GHUI::NavScoreItem(GHUINavItemData* result)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    if (g.NavLayer != form->DC.NavLayerCurrent)
        return false;

    // FIXME: Those are not good variables names
    GHRect cand = g.LastItemData.NavRect;   // Current item nav rectangle
    const GHRect curr = g.NavScoringRect;   // Current modified source rect (NB: we've applied Max.x = Min.x in NavUpdate() to inhibit the effect of having varied item width)
    g.NavScoringDebugCount++;

    // When entering through a NavFlattened border, we consider child form items as fully clipped for scoring
    if (form->ParentForm == g.NavForm)
    {
        GH_ASSERT((form->Flags | g.NavForm->Flags) & GHUIFormFlags_NavFlattened);
        if (!form->ClipRect.Overlaps(cand))
            return false;
        cand.ClipWithFull(form->ClipRect); // This allows the scored item to not overlap other candidates in the parent form
    }

    // Compute distance between boxes
    // FIXME-NAV: Introducing biases for vertical navigation, needs to be removed.
    float dbx = NavScoreItemDistInterval(cand.Min.x, cand.Max.x, curr.Min.x, curr.Max.x);
    float dby = NavScoreItemDistInterval(GHLerp(cand.Min.y, cand.Max.y, 0.2f), GHLerp(cand.Min.y, cand.Max.y, 0.8f), GHLerp(curr.Min.y, curr.Max.y, 0.2f), GHLerp(curr.Min.y, curr.Max.y, 0.8f)); // Scale down on Y to keep using box-distance for vertically touching items
    if (dby != 0.0f && dbx != 0.0f)
        dbx = (dbx / 1000.0f) + ((dbx > 0.0f) ? +1.0f : -1.0f);
    float dist_box = GHFabs(dbx) + GHFabs(dby);

    // Compute distance between centers (this is off by a factor of 2, but we only compare center distances with each other so it doesn't matter)
    float dcx = (cand.Min.x + cand.Max.x) - (curr.Min.x + curr.Max.x);
    float dcy = (cand.Min.y + cand.Max.y) - (curr.Min.y + curr.Max.y);
    float dist_center = GHFabs(dcx) + GHFabs(dcy); // L1 metric (need this for our connectedness guarantee)

    // Determine which quadrant of 'curr' our candidate item 'cand' lies in based on distance
    GHUIDir quadrant;
    float dax = 0.0f, day = 0.0f, dist_axial = 0.0f;
    if (dbx != 0.0f || dby != 0.0f)
    {
        // For non-overlapping boxes, use distance between boxes
        dax = dbx;
        day = dby;
        dist_axial = dist_box;
        quadrant = GHGetDirQuadrantFromDelta(dbx, dby);
    }
    else if (dcx != 0.0f || dcy != 0.0f)
    {
        // For overlapping boxes with different centers, use distance between centers
        dax = dcx;
        day = dcy;
        dist_axial = dist_center;
        quadrant = GHGetDirQuadrantFromDelta(dcx, dcy);
    }
    else
    {
        // Degenerate case: two overlapping buttons with same center, break ties arbitrarily (note that LastItemId here is really the _previous_ item order, but it doesn't matter)
        quadrant = (g.LastItemData.ID < g.NavId) ? GHUIDir_Left : GHUIDir_Right;
    }

    const GHUIDir move_dir = g.NavMoveDir;
#if GHUI_DEBUG_NAV_SCORING
    char buf[200];
    if (g.IO.KeyCtrl) // Hold CTRL to preview score in matching quadrant. CTRL+Arrow to rotate.
    {
        if (quadrant == move_dir)
        {
            GHFormatString(buf, GH_ARRAYSIZE(buf), "%.0f/%.0f", dist_box, dist_center);
            GHDrawList* draw_list = GetForegroundDrawList(form);
            draw_list->AddRectFilled(cand.Min, cand.Max, GH_COL32(255, 0, 0, 80));
            draw_list->AddRectFilled(cand.Min, cand.Min + CalcTextSize(buf), GH_COL32(255, 0, 0, 200));
            draw_list->AddText(cand.Min, GH_COL32(255, 255, 255, 255), buf);
        }
    }
    const bool debug_hovering = IsMouseHoveringRect(cand.Min, cand.Max);
    const bool debug_tty = (g.IO.KeyCtrl && IsKeyPressed(GHUIKey_Space));
    if (debug_hovering || debug_tty)
    {
        GHFormatString(buf, GH_ARRAYSIZE(buf),
            "d-box    (%7.3f,%7.3f) -> %7.3f\nd-center (%7.3f,%7.3f) -> %7.3f\nd-axial  (%7.3f,%7.3f) -> %7.3f\nnav %c, quadrant %c",
            dbx, dby, dist_box, dcx, dcy, dist_center, dax, day, dist_axial, "-WENS"[move_dir+1], "-WENS"[quadrant+1]);
        if (debug_hovering)
        {
            GHDrawList* draw_list = GetForegroundDrawList(form);
            draw_list->AddRect(curr.Min, curr.Max, GH_COL32(255, 200, 0, 100));
            draw_list->AddRect(cand.Min, cand.Max, GH_COL32(255, 255, 0, 200));
            draw_list->AddRectFilled(cand.Max - GHVec2(4, 4), cand.Max + CalcTextSize(buf) + GHVec2(4, 4), GH_COL32(40, 0, 0, 200));
            draw_list->AddText(cand.Max, ~0U, buf);
        }
        if (debug_tty) { GHUI_DEBUG_LOG_NAV("id 0x%08X\n%s\n", g.LastItemData.ID, buf); }
    }
#endif

    // Is it in the quadrant we're interested in moving to?
    bool new_best = false;
    if (quadrant == move_dir)
    {
        // Does it beat the current best candidate?
        if (dist_box < result->DistBox)
        {
            result->DistBox = dist_box;
            result->DistCenter = dist_center;
            return true;
        }
        if (dist_box == result->DistBox)
        {
            // Try using distance between center points to break ties
            if (dist_center < result->DistCenter)
            {
                result->DistCenter = dist_center;
                new_best = true;
            }
            else if (dist_center == result->DistCenter)
            {
                // Still tied! we need to be extra-careful to make sure everything gets linked properly. We consistently break ties by symbolically moving "later" items
                // (with higher index) to the right/downwards by an infinitesimal amount since we the current "best" button already (so it must have a lower index),
                // this is fairly easy. This rule ensures that all buttons with dx==dy==0 will end up being linked in order of appearance along the x axis.
                if (((move_dir == GHUIDir_Up || move_dir == GHUIDir_Down) ? dby : dbx) < 0.0f) // moving bj to the right/down decreases distance
                    new_best = true;
            }
        }
    }

    // Axial check: if 'curr' has no link at all in some direction and 'cand' lies roughly in that direction, add a tentative link. This will only be kept if no "real" matches
    // are found, so it only augments the graph produced by the above method using extra links. (important, since it doesn't guarantee strong connectedness)
    // This is just to avoid buttons having no links in a particular direction when there's a suitable neighbor. you get good graphs without this too.
    // 2017/09/29: FIXME: This now currently only enabled inside menu bars, ideally we'd disable it everywhere. Menus in particular need to catch failure. For general navigation it feels awkward.
    // Disabling it may lead to disconnected graphs when nodes are very spaced out on different axis. Perhaps consider offering this as an option?
    if (result->DistBox == FLT_MAX && dist_axial < result->DistAxial)  // Check axial match
        if (g.NavLayer == GHUINavLayer_Menu && !(g.NavForm->Flags & GHUIFormFlags_ChildMenu))
            if ((move_dir == GHUIDir_Left && dax < 0.0f) || (move_dir == GHUIDir_Right && dax > 0.0f) || (move_dir == GHUIDir_Up && day < 0.0f) || (move_dir == GHUIDir_Down && day > 0.0f))
            {
                result->DistAxial = dist_axial;
                new_best = true;
            }

    return new_best;
}

static void GHUI::NavApplyItemToResult(GHUINavItemData* result)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    result->Form = form;
    result->ID = g.LastItemData.ID;
    result->FocusScopeId = g.CurrentFocusScopeId;
    result->InFlags = g.LastItemData.InFlags;
    result->RectRel = FormRectAbsToRel(form, g.LastItemData.NavRect);
    if (result->InFlags & GHUIItemFlags_HasSelectionUserData)
    {
        GH_ASSERT(g.NextItemData.SelectionUserData != GHUISelectionUserData_Invalid);
        result->SelectionUserData = g.NextItemData.SelectionUserData; // INTENTIONAL: At this point this field is not cleared in NextItemData. Avoid unnecessary copy to LastItemData.
    }
}

// True when current work location may be scrolled horizontally when moving left / right.
// This is generally always true UNLESS within a column. We don't have a vertical equivalent.
void GHUI::NavUpdateCurrentFormIsScrollPushableX()
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    form->DC.NavIsScrollPushableX = (g.CurrentTable == NULL && form->DC.CurrentColumns == NULL);
}

// We get there when either NavId == id, or when g.NavAnyRequest is set (which is updated by NavUpdateAnyRequestFlag above)
// This is called after LastItemData is set, but NextItemData is also still valid.
static void GHUI::NavProcessItem()
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    const GHUIID id = g.LastItemData.ID;
    const GHUIItemFlags item_flags = g.LastItemData.InFlags;

    // When inside a container that isn't scrollable with Left<>Right, clip NavRect accordingly (#2221)
    if (form->DC.NavIsScrollPushableX == false)
    {
        g.LastItemData.NavRect.Min.x = GHClamp(g.LastItemData.NavRect.Min.x, form->ClipRect.Min.x, form->ClipRect.Max.x);
        g.LastItemData.NavRect.Max.x = GHClamp(g.LastItemData.NavRect.Max.x, form->ClipRect.Min.x, form->ClipRect.Max.x);
    }
    const GHRect nav_bb = g.LastItemData.NavRect;

    // Process Init Request
    if (g.NavInitRequest && g.NavLayer == form->DC.NavLayerCurrent && (item_flags & GHUIItemFlags_Disabled) == 0)
    {
        // Even if 'GHUIItemFlags_NoNavDefaultFocus' is on (typically collapse/close button) we record the first ResultId so they can be used as a fallback
        const bool candidate_for_nav_default_focus = (item_flags & GHUIItemFlags_NoNavDefaultFocus) == 0;
        if (candidate_for_nav_default_focus || g.NavInitResult.ID == 0)
        {
            NavApplyItemToResult(&g.NavInitResult);
        }
        if (candidate_for_nav_default_focus)
        {
            g.NavInitRequest = false; // Found a match, clear request
            NavUpdateAnyRequestFlag();
        }
    }

    // Process Move Request (scoring for navigation)
    // FIXME-NAV: Consider policy for double scoring (scoring from NavScoringRect + scoring from a rect wrapped according to current wrapping policy)
    if (g.NavMoveScoringItems && (item_flags & GHUIItemFlags_Disabled) == 0)
    {
        const bool is_tabbing = (g.NavMoveFlags & GHUINavMoveFlags_IsTabbing) != 0;
        if (is_tabbing)
        {
            NavProcessItemForTabbingRequest(id, item_flags, g.NavMoveFlags);
        }
        else if (g.NavId != id || (g.NavMoveFlags & GHUINavMoveFlags_AllowCurrentNavId))
        {
            GHUINavItemData* result = (form == g.NavForm) ? &g.NavMoveResultLocal : &g.NavMoveResultOther;
            if (NavScoreItem(result))
                NavApplyItemToResult(result);

            // Features like PageUp/PageDown need to maintain a separate score for the visible set of items.
            const float VISIBLE_RATIO = 0.70f;
            if ((g.NavMoveFlags & GHUINavMoveFlags_AlsoScoreVisibleSet) && form->ClipRect.Overlaps(nav_bb))
                if (GHClamp(nav_bb.Max.y, form->ClipRect.Min.y, form->ClipRect.Max.y) - GHClamp(nav_bb.Min.y, form->ClipRect.Min.y, form->ClipRect.Max.y) >= (nav_bb.Max.y - nav_bb.Min.y) * VISIBLE_RATIO)
                    if (NavScoreItem(&g.NavMoveResultLocalVisible))
                        NavApplyItemToResult(&g.NavMoveResultLocalVisible);
        }
    }

    // Update information for currently focused/navigated item
    if (g.NavId == id)
    {
        if (g.NavForm != form)
            SetNavForm(form); // Always refresh g.NavForm, because some operations such as FocusItem() may not have a form.
        g.NavLayer = form->DC.NavLayerCurrent;
        g.NavFocusScopeId = g.CurrentFocusScopeId;
        g.NavIdIsAlive = true;
        if (g.LastItemData.InFlags & GHUIItemFlags_HasSelectionUserData)
        {
            GH_ASSERT(g.NextItemData.SelectionUserData != GHUISelectionUserData_Invalid);
            g.NavLastValidSelectionUserData = g.NextItemData.SelectionUserData; // INTENTIONAL: At this point this field is not cleared in NextItemData. Avoid unnecessary copy to LastItemData.
        }
        form->NavRectRel[form->DC.NavLayerCurrent] = FormRectAbsToRel(form, nav_bb); // Store item bounding box (relative to form position)
    }
}

// Handle "scoring" of an item for a tabbing/focusing request initiated by NavUpdateCreateTabbingRequest().
// Note that SetKeyboardFocusHere() API calls are considered tabbing requests!
// - Case 1: no nav/active id:    set result to first eligible item, stop storing.
// - Case 2: tab forward:         on ref id set counter, on counter elapse store result
// - Case 3: tab forward wrap:    set result to first eligible item (preemptively), on ref id set counter, on next frame if counter hasn't elapsed store result. // FIXME-TABBING: Could be done as a next-frame forwarded request
// - Case 4: tab backward:        store all results, on ref id pick prev, stop storing
// - Case 5: tab backward wrap:   store all results, on ref id if no result keep storing until last // FIXME-TABBING: Could be done as next-frame forwarded requested
void GHUI::NavProcessItemForTabbingRequest(GHUIID id, GHUIItemFlags item_flags, GHUINavMoveFlags move_flags)
{
    GHUIContext& g = *GGHUI;

    if ((move_flags & GHUINavMoveFlags_FocusApi) == 0)
        if (g.NavLayer != g.CurrentForm->DC.NavLayerCurrent)
            return;

    // - Can always land on an item when using API call.
    // - Tabbing with _NavEnableKeyboard (space/enter/arrows): goes through every item.
    // - Tabbing without _NavEnableKeyboard: goes through inputable items only.
    bool can_stop;
    if (move_flags & GHUINavMoveFlags_FocusApi)
        can_stop = true;
    else
        can_stop = (item_flags & GHUIItemFlags_NoTabStop) == 0 && ((g.IO.ConfigFlags & GHUIConfigFlags_NavEnableKeyboard) || (item_flags & GHUIItemFlags_Inputable));

    // Always store in NavMoveResultLocal (unlike directional request which uses NavMoveResultOther on sibling/flattened forms)
    GHUINavItemData* result = &g.NavMoveResultLocal;
    if (g.NavTabbingDir == +1)
    {
        // Tab Forward or SetKeyboardFocusHere() with >= 0
        if (can_stop && g.NavTabbingResultFirst.ID == 0)
            NavApplyItemToResult(&g.NavTabbingResultFirst);
        if (can_stop && g.NavTabbingCounter > 0 && --g.NavTabbingCounter == 0)
            NavMoveRequestResolveWithLastItem(result);
        else if (g.NavId == id)
            g.NavTabbingCounter = 1;
    }
    else if (g.NavTabbingDir == -1)
    {
        // Tab Backward
        if (g.NavId == id)
        {
            if (result->ID)
            {
                g.NavMoveScoringItems = false;
                NavUpdateAnyRequestFlag();
            }
        }
        else if (can_stop)
        {
            // Keep applying until reaching NavId
            NavApplyItemToResult(result);
        }
    }
    else if (g.NavTabbingDir == 0)
    {
        if (can_stop && g.NavId == id)
            NavMoveRequestResolveWithLastItem(result);
        if (can_stop && g.NavTabbingResultFirst.ID == 0) // Tab init
            NavApplyItemToResult(&g.NavTabbingResultFirst);
    }
}

bool GHUI::NavMoveRequestButNoResultYet()
{
    GHUIContext& g = *GGHUI;
    return g.NavMoveScoringItems && g.NavMoveResultLocal.ID == 0 && g.NavMoveResultOther.ID == 0;
}

// FIXME: ScoringRect is not set
void GHUI::NavMoveRequestSubmit(GHUIDir move_dir, GHUIDir clip_dir, GHUINavMoveFlags move_flags, GHUIScrollFlags scroll_flags)
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(g.NavForm != NULL);

    if (move_flags & GHUINavMoveFlags_IsTabbing)
        move_flags |= GHUINavMoveFlags_AllowCurrentNavId;

    g.NavMoveSubmitted = g.NavMoveScoringItems = true;
    g.NavMoveDir = move_dir;
    g.NavMoveDirForDebug = move_dir;
    g.NavMoveClipDir = clip_dir;
    g.NavMoveFlags = move_flags;
    g.NavMoveScrollFlags = scroll_flags;
    g.NavMoveForwardToNextFrame = false;
    g.NavMoveKeyMods = (move_flags & GHUINavMoveFlags_FocusApi) ? 0 : g.IO.KeyMods;
    g.NavMoveResultLocal.Clear();
    g.NavMoveResultLocalVisible.Clear();
    g.NavMoveResultOther.Clear();
    g.NavTabbingCounter = 0;
    g.NavTabbingResultFirst.Clear();
    NavUpdateAnyRequestFlag();
}

void GHUI::NavMoveRequestResolveWithLastItem(GHUINavItemData* result)
{
    GHUIContext& g = *GGHUI;
    g.NavMoveScoringItems = false; // Ensure request doesn't need more processing
    NavApplyItemToResult(result);
    NavUpdateAnyRequestFlag();
}

// Called by TreePop() to implement GHUITreeNodeFlags_NavLeftJumpsBackHere
void GHUI::NavMoveRequestResolveWithPastTreeNode(GHUINavItemData* result, GHUINavTreeNodeData* tree_node_data)
{
    GHUIContext& g = *GGHUI;
    g.NavMoveScoringItems = false;
    g.LastItemData.ID = tree_node_data->ID;
    g.LastItemData.InFlags = tree_node_data->InFlags & ~GHUIItemFlags_HasSelectionUserData; // Losing SelectionUserData, recovered next-frame (cheaper).
    g.LastItemData.NavRect = tree_node_data->NavRect;
    NavApplyItemToResult(result); // Result this instead of implementing a NavApplyPastTreeNodeToResult()
    NavClearPreferredPosForAxis(GHUIAxis_Y);
    NavUpdateAnyRequestFlag();
}

void GHUI::NavMoveRequestCancel()
{
    GHUIContext& g = *GGHUI;
    g.NavMoveSubmitted = g.NavMoveScoringItems = false;
    NavUpdateAnyRequestFlag();
}

// Forward will reuse the move request again on the next frame (generally with modifications done to it)
void GHUI::NavMoveRequestForward(GHUIDir move_dir, GHUIDir clip_dir, GHUINavMoveFlags move_flags, GHUIScrollFlags scroll_flags)
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(g.NavMoveForwardToNextFrame == false);
    NavMoveRequestCancel();
    g.NavMoveForwardToNextFrame = true;
    g.NavMoveDir = move_dir;
    g.NavMoveClipDir = clip_dir;
    g.NavMoveFlags = move_flags | GHUINavMoveFlags_Forwarded;
    g.NavMoveScrollFlags = scroll_flags;
}

// Navigation wrap-around logic is delayed to the end of the frame because this operation is only valid after entire
// popup is assembled and in case of appended popups it is not clear which EndPopup() call is final.
void GHUI::NavMoveRequestTryWrapping(GHUIForm* form, GHUINavMoveFlags wrap_flags)
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT((wrap_flags & GHUINavMoveFlags_WrapMask_ ) != 0 && (wrap_flags & ~GHUINavMoveFlags_WrapMask_) == 0); // Call with _WrapX, _WrapY, _LoopX, _LoopY

    // In theory we should test for NavMoveRequestButNoResultYet() but there's no point doing it:
    // as NavEndFrame() will do the same test. It will end up calling NavUpdateCreateWrappingRequest().
    if (g.NavForm == form && g.NavMoveScoringItems && g.NavLayer == GHUINavLayer_Main)
        g.NavMoveFlags = (g.NavMoveFlags & ~GHUINavMoveFlags_WrapMask_) | wrap_flags;
}

// FIXME: This could be replaced by updating a frame number in each form when (form == NavForm) and (NavLayer == 0).
// This way we could find the last focused form among our children. It would be much less confusing this way?
static void GHUI::NavSaveLastChildNavFormIntoParent(GHUIForm* nav_form)
{
    GHUIForm* parent = nav_form;
    while (parent && parent->RootForm != parent && (parent->Flags & (GHUIFormFlags_Popup | GHUIFormFlags_ChildMenu)) == 0)
        parent = parent->ParentForm;
    if (parent && parent != nav_form)
        parent->NavLastChildNavForm = nav_form;
}

// Restore the last focused child.
// Call when we are expected to land on the Main Layer (0) after FocusForm()
static GHUIForm* GHUI::NavRestoreLastChildNavForm(GHUIForm* form)
{
    if (form->NavLastChildNavForm && form->NavLastChildNavForm->WasActive)
        return form->NavLastChildNavForm;
    return form;
}

void GHUI::NavRestoreLayer(GHUINavLayer layer)
{
    GHUIContext& g = *GGHUI;
    if (layer == GHUINavLayer_Main)
    {
        GHUIForm* prev_nav_form = g.NavForm;
        g.NavForm = NavRestoreLastChildNavForm(g.NavForm);    // FIXME-NAV: Should clear ongoing nav requests?
        g.NavLastValidSelectionUserData = GHUISelectionUserData_Invalid;
        if (prev_nav_form)
            GHUI_DEBUG_LOG_FOCUS("[focus] NavRestoreLayer: from \"%s\" to SetNavForm(\"%s\")\n", prev_nav_form->StrID, g.NavForm->StrID);
    }
    GHUIForm* form = g.NavForm;
    if (form->NavLastIds[layer] != 0)
    {
        SetNavID(form->NavLastIds[layer], layer, 0, form->NavRectRel[layer]);
    }
    else
    {
        g.NavLayer = layer;
        NavInitForm(form, true);
    }
}

void GHUI::NavRestoreHighlightAfterMove()
{
    GHUIContext& g = *GGHUI;
    g.NavDisableHighlight = false;
    g.NavDisableMouseHover = g.NavMousePosDirty = true;
}

static inline void GHUI::NavUpdateAnyRequestFlag()
{
    GHUIContext& g = *GGHUI;
    g.NavAnyRequest = g.NavMoveScoringItems || g.NavInitRequest || (GHUI_DEBUG_NAV_SCORING && g.NavForm != NULL);
    if (g.NavAnyRequest)
        GH_ASSERT(g.NavForm != NULL);
}

// This needs to be called before we submit any widget (aka in or before Begin)
void GHUI::NavInitForm(GHUIForm* form, bool force_reinit)
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(form == g.NavForm);

    if (form->Flags & GHUIFormFlags_NoNavInputs)
    {
        g.NavId = 0;
        g.NavFocusScopeId = form->NavRootFocusScopeId;
        return;
    }

    bool init_for_nav = false;
    if (form == form->RootForm || (form->Flags & GHUIFormFlags_Popup) || (form->NavLastIds[0] == 0) || force_reinit)
        init_for_nav = true;
    GHUI_DEBUG_LOG_NAV("[nav] NavInitRequest: from NavInitForm(), init_for_nav=%d, form=\"%s\", layer=%d\n", init_for_nav, form->StrID, g.NavLayer);
    if (init_for_nav)
    {
        SetNavID(0, g.NavLayer, form->NavRootFocusScopeId, GHRect());
        g.NavInitRequest = true;
        g.NavInitRequestFromMove = false;
        g.NavInitResult.ID = 0;
        NavUpdateAnyRequestFlag();
    }
    else
    {
        g.NavId = form->NavLastIds[0];
        g.NavFocusScopeId = form->NavRootFocusScopeId;
    }
}

static GHVec2 GHUI::NavCalcPreferredRefPos()
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.NavForm;
    if (g.NavDisableHighlight || !g.NavDisableMouseHover || !form)
    {
        // Mouse (we need a fallback in case the mouse becomes invalid after being used)
        // The +1.0f offset when stored by OpenPopupEx() allows reopening this or another popup (same or another mouse button) while not moving the mouse, it is pretty standard.
        // In theory we could move that +1.0f offset in OpenPopupEx()
        GHVec2 p = IsMousePosValid(&g.IO.MousePos) ? g.IO.MousePos : g.MouseLastValidPos;
        return GHVec2(p.x + 1.0f, p.y);
    }
    else
    {
        // When navigation is active and mouse is disabled, pick a position around the bottom left of the currently navigated item
        // Take account of upcoming scrolling (maybe set mouse pos should be done in EndFrame?)
        GHRect rect_rel = FormRectRelToAbs(form, form->NavRectRel[g.NavLayer]);
        if (form->LastFrameActive != g.FrameCount && (form->ScrollTarget.x != FLT_MAX || form->ScrollTarget.y != FLT_MAX))
        {
            GHVec2 next_scroll = CalcNextScrollFromScrollTargetAndClamp(form);
            rect_rel.Translate(form->Scroll - next_scroll);
        }
        GHVec2 pos = GHVec2(rect_rel.Min.x + GHMin(g.Style.FramePadding.x * 4, rect_rel.GetWidth()), rect_rel.Max.y - GHMin(g.Style.FramePadding.y, rect_rel.GetHeight()));
        GHUIViewport* viewport = GetMainViewport();
        return GHTrunc(GHClamp(pos, viewport->Pos, viewport->Pos + viewport->Size)); // GHTrunc() is important because non-integer mouse position application in backend might be lossy and result in undesirable non-zero delta.
    }
}

float GHUI::GetNavTweakPressedAmount(GHUIAxis axis)
{
    GHUIContext& g = *GGHUI;
    float repeat_delay, repeat_rate;
    GetTypematicRepeatRate(GHUIInputFlags_RepeatRateNavTweak, &repeat_delay, &repeat_rate);

    GHUIKey key_less, key_more;
    if (g.NavInputSource == GHUIInputSource_Gamepad)
    {
        key_less = (axis == GHUIAxis_X) ? GHUIKey_GamepadDpadLeft : GHUIKey_GamepadDpadUp;
        key_more = (axis == GHUIAxis_X) ? GHUIKey_GamepadDpadRight : GHUIKey_GamepadDpadDown;
    }
    else
    {
        key_less = (axis == GHUIAxis_X) ? GHUIKey_LeftArrow : GHUIKey_UpArrow;
        key_more = (axis == GHUIAxis_X) ? GHUIKey_RightArrow : GHUIKey_DownArrow;
    }
    float amount = (float)GetKeyPressedAmount(key_more, repeat_delay, repeat_rate) - (float)GetKeyPressedAmount(key_less, repeat_delay, repeat_rate);
    if (amount != 0.0f && IsKeyDown(key_less) && IsKeyDown(key_more)) // Cancel when opposite directions are held, regardless of repeat phase
        amount = 0.0f;
    return amount;
}

static void GHUI::NavUpdate()
{
    GHUIContext& g = *GGHUI;
    GHUIIO& io = g.IO;

    io.WantSetMousePos = false;
    //if (g.NavScoringDebugCount > 0) GHUI_DEBUG_LOG_NAV("[nav] NavScoringDebugCount %d for '%s' layer %d (Init:%d, Move:%d)\n", g.NavScoringDebugCount, g.NavForm ? g.NavForm->StrID : "NULL", g.NavLayer, g.NavInitRequest || g.NavInitResultId != 0, g.NavMoveRequest);

    // Set input source based on which keys are last pressed (as some features differs when used with Gamepad vs Keyboard)
    // FIXME-NAV: Now that keys are separated maybe we can get rid of NavInputSource?
    const bool nav_gamepad_active = (io.ConfigFlags & GHUIConfigFlags_NavEnableGamepad) != 0 && (io.BackendFlags & GHUIBackendFlags_HasGamepad) != 0;
    const GHUIKey nav_gamepad_keys_to_change_source[] = { GHUIKey_GamepadFaceRight, GHUIKey_GamepadFaceLeft, GHUIKey_GamepadFaceUp, GHUIKey_GamepadFaceDown, GHUIKey_GamepadDpadRight, GHUIKey_GamepadDpadLeft, GHUIKey_GamepadDpadUp, GHUIKey_GamepadDpadDown };
    if (nav_gamepad_active)
        for (GHUIKey key : nav_gamepad_keys_to_change_source)
            if (IsKeyDown(key))
                g.NavInputSource = GHUIInputSource_Gamepad;
    const bool nav_keyboard_active = (io.ConfigFlags & GHUIConfigFlags_NavEnableKeyboard) != 0;
    const GHUIKey nav_keyboard_keys_to_change_source[] = { GHUIKey_Space, GHUIKey_Enter, GHUIKey_Escape, GHUIKey_RightArrow, GHUIKey_LeftArrow, GHUIKey_UpArrow, GHUIKey_DownArrow };
    if (nav_keyboard_active)
        for (GHUIKey key : nav_keyboard_keys_to_change_source)
            if (IsKeyDown(key))
                g.NavInputSource = GHUIInputSource_Keyboard;

    // Process navigation init request (select first/default focus)
    g.NavJustMovedToId = 0;
    if (g.NavInitResult.ID != 0)
        NavInitRequestApplyResult();
    g.NavInitRequest = false;
    g.NavInitRequestFromMove = false;
    g.NavInitResult.ID = 0;

    // Process navigation move request
    if (g.NavMoveSubmitted)
        NavMoveRequestApplyResult();
    g.NavTabbingCounter = 0;
    g.NavMoveSubmitted = g.NavMoveScoringItems = false;

    // Schedule mouse position update (will be done at the bottom of this function, after 1) processing all move requests and 2) updating scrolling)
    bool set_mouse_pos = false;
    if (g.NavMousePosDirty && g.NavIdIsAlive)
        if (!g.NavDisableHighlight && g.NavDisableMouseHover && g.NavForm)
            set_mouse_pos = true;
    g.NavMousePosDirty = false;
    GH_ASSERT(g.NavLayer == GHUINavLayer_Main || g.NavLayer == GHUINavLayer_Menu);

    // Store our return form (for returning from Menu Layer to Main Layer) and clear it as soon as we step back in our own Layer 0
    if (g.NavForm)
        NavSaveLastChildNavFormIntoParent(g.NavForm);
    if (g.NavForm && g.NavForm->NavLastChildNavForm != NULL && g.NavLayer == GHUINavLayer_Main)
        g.NavForm->NavLastChildNavForm = NULL;

    // Update CTRL+TAB and Forming features (hold Square to move/resize/etc.)
    NavUpdateForming();

    // Set output flags for user application
    io.NavActive = (nav_keyboard_active || nav_gamepad_active) && g.NavForm && !(g.NavForm->Flags & GHUIFormFlags_NoNavInputs);
    io.NavVisible = (io.NavActive && g.NavId != 0 && !g.NavDisableHighlight) || (g.NavFormingTarget != NULL);

    // Process NavCancel input (to close a popup, get back to parent, clear focus)
    NavUpdateCancelRequest();

    // Process manual activation request
    g.NavActivateId = g.NavActivateDownId = g.NavActivatePressedId = 0;
    g.NavActivateFlags = GHUIActivateFlags_None;
    if (g.NavId != 0 && !g.NavDisableHighlight && !g.NavFormingTarget && g.NavForm && !(g.NavForm->Flags & GHUIFormFlags_NoNavInputs))
    {
        const bool activate_down = (nav_keyboard_active && IsKeyDown(GHUIKey_Space)) || (nav_gamepad_active && IsKeyDown(GHUIKey_NavGamepadActivate));
        const bool activate_pressed = activate_down && ((nav_keyboard_active && IsKeyPressed(GHUIKey_Space, false)) || (nav_gamepad_active && IsKeyPressed(GHUIKey_NavGamepadActivate, false)));
        const bool input_down = (nav_keyboard_active && IsKeyDown(GHUIKey_Enter)) || (nav_gamepad_active && IsKeyDown(GHUIKey_NavGamepadInput));
        const bool input_pressed = input_down && ((nav_keyboard_active && IsKeyPressed(GHUIKey_Enter, false)) || (nav_gamepad_active && IsKeyPressed(GHUIKey_NavGamepadInput, false)));
        if (g.ActiveId == 0 && activate_pressed)
        {
            g.NavActivateId = g.NavId;
            g.NavActivateFlags = GHUIActivateFlags_PreferTweak;
        }
        if ((g.ActiveId == 0 || g.ActiveId == g.NavId) && input_pressed)
        {
            g.NavActivateId = g.NavId;
            g.NavActivateFlags = GHUIActivateFlags_PreferInput;
        }
        if ((g.ActiveId == 0 || g.ActiveId == g.NavId) && (activate_down || input_down))
            g.NavActivateDownId = g.NavId;
        if ((g.ActiveId == 0 || g.ActiveId == g.NavId) && (activate_pressed || input_pressed))
            g.NavActivatePressedId = g.NavId;
    }
    if (g.NavForm && (g.NavForm->Flags & GHUIFormFlags_NoNavInputs))
        g.NavDisableHighlight = true;
    if (g.NavActivateId != 0)
        GH_ASSERT(g.NavActivateDownId == g.NavActivateId);

    // Process programmatic activation request
    // FIXME-NAV: Those should eventually be queued (unlike focus they don't cancel each others)
    if (g.NavNextActivateId != 0)
    {
        g.NavActivateId = g.NavActivateDownId = g.NavActivatePressedId = g.NavNextActivateId;
        g.NavActivateFlags = g.NavNextActivateFlags;
    }
    g.NavNextActivateId = 0;

    // Process move requests
    NavUpdateCreateMoveRequest();
    if (g.NavMoveDir == GHUIDir_None)
        NavUpdateCreateTabbingRequest();
    NavUpdateAnyRequestFlag();
    g.NavIdIsAlive = false;

    // Scrolling
    if (g.NavForm && !(g.NavForm->Flags & GHUIFormFlags_NoNavInputs) && !g.NavFormingTarget)
    {
        // *Fallback* manual-scroll with Nav directional keys when form has no navigable item
        GHUIForm* form = g.NavForm;
        const float scroll_speed = GH_ROUND(form->CalcFontSize() * 100 * io.DeltaTime); // We need round the scrolling speed because sub-pixel scroll isn't reliably supported.
        const GHUIDir move_dir = g.NavMoveDir;
        if (form->DC.NavLayersActiveMask == 0x00 && form->DC.NavFormHasScrollY && move_dir != GHUIDir_None)
        {
            if (move_dir == GHUIDir_Left || move_dir == GHUIDir_Right)
                SetScrollX(form, GHTrunc(form->Scroll.x + ((move_dir == GHUIDir_Left) ? -1.0f : +1.0f) * scroll_speed));
            if (move_dir == GHUIDir_Up || move_dir == GHUIDir_Down)
                SetScrollY(form, GHTrunc(form->Scroll.y + ((move_dir == GHUIDir_Up) ? -1.0f : +1.0f) * scroll_speed));
        }

        // *Normal* Manual scroll with LStick
        // Next movement request will clamp the NavId reference rectangle to the visible area, so navigation will resume within those bounds.
        if (nav_gamepad_active)
        {
            const GHVec2 scroll_dir = GetKeyMagnitude2d(GHUIKey_GamepadLStickLeft, GHUIKey_GamepadLStickRight, GHUIKey_GamepadLStickUp, GHUIKey_GamepadLStickDown);
            const float tweak_factor = IsKeyDown(GHUIKey_NavGamepadTweakSlow) ? 1.0f / 10.0f : IsKeyDown(GHUIKey_NavGamepadTweakFast) ? 10.0f : 1.0f;
            if (scroll_dir.x != 0.0f && form->ScrollbarX)
                SetScrollX(form, GHTrunc(form->Scroll.x + scroll_dir.x * scroll_speed * tweak_factor));
            if (scroll_dir.y != 0.0f)
                SetScrollY(form, GHTrunc(form->Scroll.y + scroll_dir.y * scroll_speed * tweak_factor));
        }
    }

    // Always prioritize mouse highlight if navigation is disabled
    if (!nav_keyboard_active && !nav_gamepad_active)
    {
        g.NavDisableHighlight = true;
        g.NavDisableMouseHover = set_mouse_pos = false;
    }

    // Update mouse position if requested
    // (This will take into account the possibility that a Scroll was queued in the form to offset our absolute mouse position before scroll has been applied)
    if (set_mouse_pos && (io.ConfigFlags & GHUIConfigFlags_NavEnableSetMousePos) && (io.BackendFlags & GHUIBackendFlags_HasSetMousePos))
        TeleportMousePos(NavCalcPreferredRefPos());

    // [DEBUG]
    g.NavScoringDebugCount = 0;
#if GHUI_DEBUG_NAV_RECTS
    if (GHUIForm* debug_form = g.NavForm)
    {
        GHDrawList* draw_list = GetForegroundDrawList(debug_form);
        int layer = g.NavLayer; /* for (int layer = 0; layer < 2; layer++)*/ { GHRect r = FormRectRelToAbs(debug_form, debug_form->NavRectRel[layer]); draw_list->AddRect(r.Min, r.Max, GH_COL32(255, 200, 0, 255)); }
        //if (1) { GHU32 col = (!debug_form->Hidden) ? GH_COL32(255,0,255,255) : GH_COL32(255,0,0,255); GHVec2 p = NavCalcPreferredRefPos(); char buf[32]; GHFormatString(buf, 32, "%d", g.NavLayer); draw_list->AddCircleFilled(p, 3.0f, col); draw_list->AddText(NULL, 13.0f, p + GHVec2(8,-4), col, buf); }
    }
#endif
}

void GHUI::NavInitRequestApplyResult()
{
    // In very rare cases g.NavForm may be null (e.g. clearing focus after requesting an init request, which does happen when releasing Alt while clicking on void)
    GHUIContext& g = *GGHUI;
    if (!g.NavForm)
        return;

    GHUINavItemData* result = &g.NavInitResult;
    if (g.NavId != result->ID)
    {
        g.NavJustMovedToId = result->ID;
        g.NavJustMovedToFocusScopeId = result->FocusScopeId;
        g.NavJustMovedToKeyMods = 0;
    }

    // Apply result from previous navigation init request (will typically select the first item, unless SetItemDefaultFocus() has been called)
    // FIXME-NAV: On _NavFlattened forms, g.NavForm will only be updated during subsequent frame. Not a problem currently.
    GHUI_DEBUG_LOG_NAV("[nav] NavInitRequest: ApplyResult: NavID 0x%08X in Layer %d Form \"%s\"\n", result->ID, g.NavLayer, g.NavForm->StrID);
    SetNavID(result->ID, g.NavLayer, result->FocusScopeId, result->RectRel);
    g.NavIdIsAlive = true; // Mark as alive from previous frame as we got a result
    if (result->SelectionUserData != GHUISelectionUserData_Invalid)
        g.NavLastValidSelectionUserData = result->SelectionUserData;
    if (g.NavInitRequestFromMove)
        NavRestoreHighlightAfterMove();
}

// Bias scoring rect ahead of scoring + update preferred pos (if missing) using source position
static void NavBiasScoringRect(GHRect& r, GHVec2& preferred_pos_rel, GHUIDir move_dir, GHUINavMoveFlags move_flags)
{
    // Bias initial rect
    GHUIContext& g = *GGHUI;
    const GHVec2 rel_to_abs_offset = g.NavForm->DC.CursorStartPos;

    // Initialize bias on departure if we don't have any. So mouse-click + arrow will record bias.
    // - We default to L/U bias, so moving down from a large source item into several columns will land on left-most column.
    // - But each successful move sets new bias on one axis, only cleared when using mouse.
    if ((move_flags & GHUINavMoveFlags_Forwarded) == 0)
    {
        if (preferred_pos_rel.x == FLT_MAX)
            preferred_pos_rel.x = GHMin(r.Min.x + 1.0f, r.Max.x) - rel_to_abs_offset.x;
        if (preferred_pos_rel.y == FLT_MAX)
            preferred_pos_rel.y = r.GetCenter().y - rel_to_abs_offset.y;
    }

    // Apply general bias on the other axis
    if ((move_dir == GHUIDir_Up || move_dir == GHUIDir_Down) && preferred_pos_rel.x != FLT_MAX)
        r.Min.x = r.Max.x = preferred_pos_rel.x + rel_to_abs_offset.x;
    else if ((move_dir == GHUIDir_Left || move_dir == GHUIDir_Right) && preferred_pos_rel.y != FLT_MAX)
        r.Min.y = r.Max.y = preferred_pos_rel.y + rel_to_abs_offset.y;
}

void GHUI::NavUpdateCreateMoveRequest()
{
    GHUIContext& g = *GGHUI;
    GHUIIO& io = g.IO;
    GHUIForm* form = g.NavForm;
    const bool nav_gamepad_active = (io.ConfigFlags & GHUIConfigFlags_NavEnableGamepad) != 0 && (io.BackendFlags & GHUIBackendFlags_HasGamepad) != 0;
    const bool nav_keyboard_active = (io.ConfigFlags & GHUIConfigFlags_NavEnableKeyboard) != 0;

    if (g.NavMoveForwardToNextFrame && form != NULL)
    {
        // Forwarding previous request (which has been modified, e.g. wrap around menus rewrite the requests with a starting rectangle at the other side of the form)
        // (preserve most state, which were already set by the NavMoveRequestForward() function)
        GH_ASSERT(g.NavMoveDir != GHUIDir_None && g.NavMoveClipDir != GHUIDir_None);
        GH_ASSERT(g.NavMoveFlags & GHUINavMoveFlags_Forwarded);
        GHUI_DEBUG_LOG_NAV("[nav] NavMoveRequestForward %d\n", g.NavMoveDir);
    }
    else
    {
        // Initiate directional inputs request
        g.NavMoveDir = GHUIDir_None;
        g.NavMoveFlags = GHUINavMoveFlags_None;
        g.NavMoveScrollFlags = GHUIScrollFlags_None;
        if (form && !g.NavFormingTarget && !(form->Flags & GHUIFormFlags_NoNavInputs))
        {
            const GHUIInputFlags repeat_mode = GHUIInputFlags_Repeat | (GHUIInputFlags)GHUIInputFlags_RepeatRateNavMove;
            if (!IsActiveIdUsingNavDir(GHUIDir_Left)  && ((nav_gamepad_active && IsKeyPressed(GHUIKey_GamepadDpadLeft,  GHUIKeyOwner_None, repeat_mode)) || (nav_keyboard_active && IsKeyPressed(GHUIKey_LeftArrow,  GHUIKeyOwner_None, repeat_mode)))) { g.NavMoveDir = GHUIDir_Left; }
            if (!IsActiveIdUsingNavDir(GHUIDir_Right) && ((nav_gamepad_active && IsKeyPressed(GHUIKey_GamepadDpadRight, GHUIKeyOwner_None, repeat_mode)) || (nav_keyboard_active && IsKeyPressed(GHUIKey_RightArrow, GHUIKeyOwner_None, repeat_mode)))) { g.NavMoveDir = GHUIDir_Right; }
            if (!IsActiveIdUsingNavDir(GHUIDir_Up)    && ((nav_gamepad_active && IsKeyPressed(GHUIKey_GamepadDpadUp,    GHUIKeyOwner_None, repeat_mode)) || (nav_keyboard_active && IsKeyPressed(GHUIKey_UpArrow,    GHUIKeyOwner_None, repeat_mode)))) { g.NavMoveDir = GHUIDir_Up; }
            if (!IsActiveIdUsingNavDir(GHUIDir_Down)  && ((nav_gamepad_active && IsKeyPressed(GHUIKey_GamepadDpadDown,  GHUIKeyOwner_None, repeat_mode)) || (nav_keyboard_active && IsKeyPressed(GHUIKey_DownArrow,  GHUIKeyOwner_None, repeat_mode)))) { g.NavMoveDir = GHUIDir_Down; }
        }
        g.NavMoveClipDir = g.NavMoveDir;
        g.NavScoringNoClipRect = GHRect(+FLT_MAX, +FLT_MAX, -FLT_MAX, -FLT_MAX);
    }

    // Update PageUp/PageDown/Home/End scroll
    // FIXME-NAV: Consider enabling those keys even without the master GHUIConfigFlags_NavEnableKeyboard flag?
    float scoring_rect_offset_y = 0.0f;
    if (form && g.NavMoveDir == GHUIDir_None && nav_keyboard_active)
        scoring_rect_offset_y = NavUpdatePageUpPageDown();
    if (scoring_rect_offset_y != 0.0f)
    {
        g.NavScoringNoClipRect = form->InnerRect;
        g.NavScoringNoClipRect.TranslateY(scoring_rect_offset_y);
    }

    // [DEBUG] Always send a request when holding CTRL. Hold CTRL + Arrow change the direction.
#if GHUI_DEBUG_NAV_SCORING
    //if (io.KeyCtrl && IsKeyPressed(GHUIKey_C))
    //    g.NavMoveDirForDebug = (GHUIDir)((g.NavMoveDirForDebug + 1) & 3);
    if (io.KeyCtrl)
    {
        if (g.NavMoveDir == GHUIDir_None)
            g.NavMoveDir = g.NavMoveDirForDebug;
        g.NavMoveClipDir = g.NavMoveDir;
        g.NavMoveFlags |= GHUINavMoveFlags_DebugNoResult;
    }
#endif

    // Submit
    g.NavMoveForwardToNextFrame = false;
    if (g.NavMoveDir != GHUIDir_None)
        NavMoveRequestSubmit(g.NavMoveDir, g.NavMoveClipDir, g.NavMoveFlags, g.NavMoveScrollFlags);

    // Moving with no reference triggers an init request (will be used as a fallback if the direction fails to find a match)
    if (g.NavMoveSubmitted && g.NavId == 0)
    {
        GHUI_DEBUG_LOG_NAV("[nav] NavInitRequest: from move, form \"%s\", layer=%d\n", form ? form->StrID : "<NULL>", g.NavLayer);
        g.NavInitRequest = g.NavInitRequestFromMove = true;
        g.NavInitResult.ID = 0;
        g.NavDisableHighlight = false;
    }

    // When using gamepad, we project the reference nav bounding box into form visible area.
    // This is to allow resuming navigation inside the visible area after doing a large amount of scrolling,
    // since with gamepad all movements are relative (can't focus a visible object like we can with the mouse).
    if (g.NavMoveSubmitted && g.NavInputSource == GHUIInputSource_Gamepad && g.NavLayer == GHUINavLayer_Main && form != NULL)// && (g.NavMoveFlags & GHUINavMoveFlags_Forwarded))
    {
        bool clamp_x = (g.NavMoveFlags & (GHUINavMoveFlags_LoopX | GHUINavMoveFlags_WrapX)) == 0;
        bool clamp_y = (g.NavMoveFlags & (GHUINavMoveFlags_LoopY | GHUINavMoveFlags_WrapY)) == 0;
        GHRect inner_rect_rel = FormRectAbsToRel(form, GHRect(form->InnerRect.Min - GHVec2(1, 1), form->InnerRect.Max + GHVec2(1, 1)));

        // Take account of changing scroll to handle triggering a new move request on a scrolling frame. (#6171)
        // Otherwise 'inner_rect_rel' would be off on the move result frame.
        inner_rect_rel.Translate(CalcNextScrollFromScrollTargetAndClamp(form) - form->Scroll);

        if ((clamp_x || clamp_y) && !inner_rect_rel.Contains(form->NavRectRel[g.NavLayer]))
        {
            GHUI_DEBUG_LOG_NAV("[nav] NavMoveRequest: clamp NavRectRel for gamepad move\n");
            float pad_x = GHMin(inner_rect_rel.GetWidth(), form->CalcFontSize() * 0.5f);
            float pad_y = GHMin(inner_rect_rel.GetHeight(), form->CalcFontSize() * 0.5f); // Terrible approximation for the intent of starting navigation from first fully visible item
            inner_rect_rel.Min.x = clamp_x ? (inner_rect_rel.Min.x + pad_x) : -FLT_MAX;
            inner_rect_rel.Max.x = clamp_x ? (inner_rect_rel.Max.x - pad_x) : +FLT_MAX;
            inner_rect_rel.Min.y = clamp_y ? (inner_rect_rel.Min.y + pad_y) : -FLT_MAX;
            inner_rect_rel.Max.y = clamp_y ? (inner_rect_rel.Max.y - pad_y) : +FLT_MAX;
            form->NavRectRel[g.NavLayer].ClipWithFull(inner_rect_rel);
            g.NavId = 0;
        }
    }

    // For scoring we use a single segment on the left side our current item bounding box (not touching the edge to avoid box overlap with zero-spaced items)
    GHRect scoring_rect;
    if (form != NULL)
    {
        GHRect nav_rect_rel = !form->NavRectRel[g.NavLayer].IsInverted() ? form->NavRectRel[g.NavLayer] : GHRect(0, 0, 0, 0);
        scoring_rect = FormRectRelToAbs(form, nav_rect_rel);
        scoring_rect.TranslateY(scoring_rect_offset_y);
        if (g.NavMoveSubmitted)
            NavBiasScoringRect(scoring_rect, form->RootFormForNav->NavPreferredScoringPosRel[g.NavLayer], g.NavMoveDir, g.NavMoveFlags);
        GH_ASSERT(!scoring_rect.IsInverted()); // Ensure we have a non-inverted bounding box here will allow us to remove extraneous GHFabs() calls in NavScoreItem().
        //GetForegroundDrawList()->AddRect(scoring_rect.Min, scoring_rect.Max, GH_COL32(255,200,0,255)); // [DEBUG]
        //if (!g.NavScoringNoClipRect.IsInverted()) { GetForegroundDrawList()->AddRect(g.NavScoringNoClipRect.Min, g.NavScoringNoClipRect.Max, GH_COL32(255, 200, 0, 255)); } // [DEBUG]
    }
    g.NavScoringRect = scoring_rect;
    g.NavScoringNoClipRect.Add(scoring_rect);
}

void GHUI::NavUpdateCreateTabbingRequest()
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.NavForm;
    GH_ASSERT(g.NavMoveDir == GHUIDir_None);
    if (form == NULL || g.NavFormingTarget != NULL || (form->Flags & GHUIFormFlags_NoNavInputs))
        return;

    const bool tab_pressed = IsKeyPressed(GHUIKey_Tab, GHUIKeyOwner_None, GHUIInputFlags_Repeat) && !g.IO.KeyCtrl && !g.IO.KeyAlt;
    if (!tab_pressed)
        return;

    // Initiate tabbing request
    // (this is ALWAYS ENABLED, regardless of GHUIConfigFlags_NavEnableKeyboard flag!)
    // See NavProcessItemForTabbingRequest() for a description of the various forward/backward tabbing cases with and without wrapping.
    const bool nav_keyboard_active = (g.IO.ConfigFlags & GHUIConfigFlags_NavEnableKeyboard) != 0;
    if (nav_keyboard_active)
        g.NavTabbingDir = g.IO.KeyShift ? -1 : (g.NavDisableHighlight == true && g.ActiveId == 0) ? 0 : +1;
    else
        g.NavTabbingDir = g.IO.KeyShift ? -1 : (g.ActiveId == 0) ? 0 : +1;
    GHUINavMoveFlags move_flags = GHUINavMoveFlags_IsTabbing | GHUINavMoveFlags_Activate;
    GHUIScrollFlags scroll_flags = form->Appearing ? GHUIScrollFlags_KeepVisibleEdgeX | GHUIScrollFlags_AlwaysCenterY : GHUIScrollFlags_KeepVisibleEdgeX | GHUIScrollFlags_KeepVisibleEdgeY;
    GHUIDir clip_dir = (g.NavTabbingDir < 0) ? GHUIDir_Up : GHUIDir_Down;
    NavMoveRequestSubmit(GHUIDir_None, clip_dir, move_flags, scroll_flags); // FIXME-NAV: Once we refactor tabbing, add LegacyApi flag to not activate non-inputable.
    g.NavTabbingCounter = -1;
}

// Apply result from previous frame navigation directional move request. Always called from NavUpdate()
void GHUI::NavMoveRequestApplyResult()
{
    GHUIContext& g = *GGHUI;
#if GHUI_DEBUG_NAV_SCORING
    if (g.NavMoveFlags & GHUINavMoveFlags_DebugNoResult) // [DEBUG] Scoring all items in NavForm at all times
        return;
#endif

    // Select which result to use
    GHUINavItemData* result = (g.NavMoveResultLocal.ID != 0) ? &g.NavMoveResultLocal : (g.NavMoveResultOther.ID != 0) ? &g.NavMoveResultOther : NULL;

    // Tabbing forward wrap
    if ((g.NavMoveFlags & GHUINavMoveFlags_IsTabbing) && result == NULL)
        if ((g.NavTabbingCounter == 1 || g.NavTabbingDir == 0) && g.NavTabbingResultFirst.ID)
            result = &g.NavTabbingResultFirst;

    // In a situation when there are no results but NavId != 0, re-enable the Navigation highlight (because g.NavId is not considered as a possible result)
    const GHUIAxis axis = (g.NavMoveDir == GHUIDir_Up || g.NavMoveDir == GHUIDir_Down) ? GHUIAxis_Y : GHUIAxis_X;
    if (result == NULL)
    {
        if (g.NavMoveFlags & GHUINavMoveFlags_IsTabbing)
            g.NavMoveFlags |= GHUINavMoveFlags_NoSetNavHighlight;
        if (g.NavId != 0 && (g.NavMoveFlags & GHUINavMoveFlags_NoSetNavHighlight) == 0)
            NavRestoreHighlightAfterMove();
        NavClearPreferredPosForAxis(axis); // On a failed move, clear preferred pos for this axis.
        GHUI_DEBUG_LOG_NAV("[nav] NavMoveSubmitted but not led to a result!\n");
        return;
    }

    // PageUp/PageDown behavior first jumps to the bottom/top mostly visible item, _otherwise_ use the result from the previous/next page.
    if (g.NavMoveFlags & GHUINavMoveFlags_AlsoScoreVisibleSet)
        if (g.NavMoveResultLocalVisible.ID != 0 && g.NavMoveResultLocalVisible.ID != g.NavId)
            result = &g.NavMoveResultLocalVisible;

    // Maybe entering a flattened child from the outside? In this case solve the tie using the regular scoring rules.
    if (result != &g.NavMoveResultOther && g.NavMoveResultOther.ID != 0 && g.NavMoveResultOther.Form->ParentForm == g.NavForm)
        if ((g.NavMoveResultOther.DistBox < result->DistBox) || (g.NavMoveResultOther.DistBox == result->DistBox && g.NavMoveResultOther.DistCenter < result->DistCenter))
            result = &g.NavMoveResultOther;
    GH_ASSERT(g.NavForm && result->Form);

    // Scroll to keep newly navigated item fully into view.
    if (g.NavLayer == GHUINavLayer_Main)
    {
        GHRect rect_abs = FormRectRelToAbs(result->Form, result->RectRel);
        ScrollToRectEx(result->Form, rect_abs, g.NavMoveScrollFlags);

        if (g.NavMoveFlags & GHUINavMoveFlags_ScrollToEdgeY)
        {
            // FIXME: Should remove this? Or make more precise: use ScrollToRectEx() with edge?
            float scroll_target = (g.NavMoveDir == GHUIDir_Up) ? result->Form->ScrollMax.y : 0.0f;
            SetScrollY(result->Form, scroll_target);
        }
    }

    if (g.NavForm != result->Form)
    {
        GHUI_DEBUG_LOG_FOCUS("[focus] NavMoveRequest: SetNavForm(\"%s\")\n", result->Form->StrID);
        g.NavForm = result->Form;
        g.NavLastValidSelectionUserData = GHUISelectionUserData_Invalid;
    }
    if (g.ActiveId != result->ID)
        ClearActiveID();

    // Don't set NavJustMovedToId if just landed on the same spot (which may happen with GHUINavMoveFlags_AllowCurrentNavId)
    // PageUp/PageDown however sets always set NavJustMovedTo (vs Home/End which doesn't) mimicking Forms behavior.
    if ((g.NavId != result->ID || (g.NavMoveFlags & GHUINavMoveFlags_IsPageMove)) && (g.NavMoveFlags & GHUINavMoveFlags_NoSelect) == 0)
    {
        g.NavJustMovedToId = result->ID;
        g.NavJustMovedToFocusScopeId = result->FocusScopeId;
        g.NavJustMovedToKeyMods = g.NavMoveKeyMods;
    }

    // Apply new NavID/Focus
    GHUI_DEBUG_LOG_NAV("[nav] NavMoveRequest: result NavID 0x%08X in Layer %d Form \"%s\"\n", result->ID, g.NavLayer, g.NavForm->StrID);
    GHVec2 preferred_scoring_pos_rel = g.NavForm->RootFormForNav->NavPreferredScoringPosRel[g.NavLayer];
    SetNavID(result->ID, g.NavLayer, result->FocusScopeId, result->RectRel);
    if (result->SelectionUserData != GHUISelectionUserData_Invalid)
        g.NavLastValidSelectionUserData = result->SelectionUserData;

    // Restore last preferred position for current axis
    // (storing in RootFormForNav-> as the info is desirable at the beginning of a Move Request. In theory all storage should use RootFormForNav..)
    if ((g.NavMoveFlags & GHUINavMoveFlags_IsTabbing) == 0)
    {
        preferred_scoring_pos_rel[axis] = result->RectRel.GetCenter()[axis];
        g.NavForm->RootFormForNav->NavPreferredScoringPosRel[g.NavLayer] = preferred_scoring_pos_rel;
    }

    // Tabbing: Activates Inputable, otherwise only Focus
    if ((g.NavMoveFlags & GHUINavMoveFlags_IsTabbing) && (result->InFlags & GHUIItemFlags_Inputable) == 0)
        g.NavMoveFlags &= ~GHUINavMoveFlags_Activate;

    // Activate
    if (g.NavMoveFlags & GHUINavMoveFlags_Activate)
    {
        g.NavNextActivateId = result->ID;
        g.NavNextActivateFlags = GHUIActivateFlags_None;
        if (g.NavMoveFlags & GHUINavMoveFlags_IsTabbing)
            g.NavNextActivateFlags |= GHUIActivateFlags_PreferInput | GHUIActivateFlags_TryToPreserveState;
    }

    // Enable nav highlight
    if ((g.NavMoveFlags & GHUINavMoveFlags_NoSetNavHighlight) == 0)
        NavRestoreHighlightAfterMove();
}

// Process NavCancel input (to close a popup, get back to parent, clear focus)
// FIXME: In order to support e.g. Escape to clear a selection we'll need:
// - either to store the equivalent of ActiveIdUsingKeyInputMask for a FocusScope and test for it.
// - either to move most/all of those tests to the epilogue/end functions of the scope they are dealing with (e.g. exit child form in EndChild()) or in EndFrame(), to allow an earlier intercept
static void GHUI::NavUpdateCancelRequest()
{
    GHUIContext& g = *GGHUI;
    const bool nav_gamepad_active = (g.IO.ConfigFlags & GHUIConfigFlags_NavEnableGamepad) != 0 && (g.IO.BackendFlags & GHUIBackendFlags_HasGamepad) != 0;
    const bool nav_keyboard_active = (g.IO.ConfigFlags & GHUIConfigFlags_NavEnableKeyboard) != 0;
    if (!(nav_keyboard_active && IsKeyPressed(GHUIKey_Escape, GHUIKeyOwner_None)) && !(nav_gamepad_active && IsKeyPressed(GHUIKey_NavGamepadCancel, GHUIKeyOwner_None)))
        return;

    GHUI_DEBUG_LOG_NAV("[nav] NavUpdateCancelRequest()\n");
    if (g.ActiveId != 0)
    {
        ClearActiveID();
    }
    else if (g.NavLayer != GHUINavLayer_Main)
    {
        // Leave the "menu" layer
        NavRestoreLayer(GHUINavLayer_Main);
        NavRestoreHighlightAfterMove();
    }
    else if (g.NavForm && g.NavForm != g.NavForm->RootForm && !(g.NavForm->Flags & GHUIFormFlags_Popup) && g.NavForm->ParentForm)
    {
        // Exit child form
        GHUIForm* child_form = g.NavForm;
        GHUIForm* parent_form = g.NavForm->ParentForm;
        GH_ASSERT(child_form->ChildId != 0);
        GHRect child_rect = child_form->Rect();
        FocusForm(parent_form);
        SetNavID(child_form->ChildId, GHUINavLayer_Main, 0, FormRectAbsToRel(parent_form, child_rect));
        NavRestoreHighlightAfterMove();
    }
    else if (g.OpenPopupStack.Size > 0 && g.OpenPopupStack.back().Form != NULL && !(g.OpenPopupStack.back().Form->Flags & GHUIFormFlags_Modal))
    {
        // Close open popup/menu
        ClosePopupToLevel(g.OpenPopupStack.Size - 1, true);
    }
    else
    {
        // Clear NavLastId for popups but keep it for regular child form so we can leave one and come back where we were
        if (g.NavForm && ((g.NavForm->Flags & GHUIFormFlags_Popup) || !(g.NavForm->Flags & GHUIFormFlags_ChildForm)))
            g.NavForm->NavLastIds[0] = 0;
        g.NavId = 0;
    }
}

// Handle PageUp/PageDown/Home/End keys
// Called from NavUpdateCreateMoveRequest() which will use our output to create a move request
// FIXME-NAV: This doesn't work properly with NavFlattened siblings as we use NavForm rectangle for reference
// FIXME-NAV: how to get Home/End to aim at the beginning/end of a 2D grid?
static float GHUI::NavUpdatePageUpPageDown()
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.NavForm;
    if ((form->Flags & GHUIFormFlags_NoNavInputs) || g.NavFormingTarget != NULL)
        return 0.0f;

    const bool page_up_held = IsKeyDown(GHUIKey_PageUp, GHUIKeyOwner_None);
    const bool page_down_held = IsKeyDown(GHUIKey_PageDown, GHUIKeyOwner_None);
    const bool home_pressed = IsKeyPressed(GHUIKey_Home, GHUIKeyOwner_None, GHUIInputFlags_Repeat);
    const bool end_pressed = IsKeyPressed(GHUIKey_End, GHUIKeyOwner_None, GHUIInputFlags_Repeat);
    if (page_up_held == page_down_held && home_pressed == end_pressed) // Proceed if either (not both) are pressed, otherwise early out
        return 0.0f;

    if (g.NavLayer != GHUINavLayer_Main)
        NavRestoreLayer(GHUINavLayer_Main);

    if (form->DC.NavLayersActiveMask == 0x00 && form->DC.NavFormHasScrollY)
    {
        // Fallback manual-scroll when form has no navigable item
        if (IsKeyPressed(GHUIKey_PageUp, GHUIKeyOwner_None, GHUIInputFlags_Repeat))
            SetScrollY(form, form->Scroll.y - form->InnerRect.GetHeight());
        else if (IsKeyPressed(GHUIKey_PageDown, GHUIKeyOwner_None, GHUIInputFlags_Repeat))
            SetScrollY(form, form->Scroll.y + form->InnerRect.GetHeight());
        else if (home_pressed)
            SetScrollY(form, 0.0f);
        else if (end_pressed)
            SetScrollY(form, form->ScrollMax.y);
    }
    else
    {
        GHRect& nav_rect_rel = form->NavRectRel[g.NavLayer];
        const float page_offset_y = GHMax(0.0f, form->InnerRect.GetHeight() - form->CalcFontSize() * 1.0f + nav_rect_rel.GetHeight());
        float nav_scoring_rect_offset_y = 0.0f;
        if (IsKeyPressed(GHUIKey_PageUp, true))
        {
            nav_scoring_rect_offset_y = -page_offset_y;
            g.NavMoveDir = GHUIDir_Down; // Because our scoring rect is offset up, we request the down direction (so we can always land on the last item)
            g.NavMoveClipDir = GHUIDir_Up;
            g.NavMoveFlags = GHUINavMoveFlags_AllowCurrentNavId | GHUINavMoveFlags_AlsoScoreVisibleSet | GHUINavMoveFlags_IsPageMove;
        }
        else if (IsKeyPressed(GHUIKey_PageDown, true))
        {
            nav_scoring_rect_offset_y = +page_offset_y;
            g.NavMoveDir = GHUIDir_Up; // Because our scoring rect is offset down, we request the up direction (so we can always land on the last item)
            g.NavMoveClipDir = GHUIDir_Down;
            g.NavMoveFlags = GHUINavMoveFlags_AllowCurrentNavId | GHUINavMoveFlags_AlsoScoreVisibleSet | GHUINavMoveFlags_IsPageMove;
        }
        else if (home_pressed)
        {
            // FIXME-NAV: handling of Home/End is assuming that the top/bottom most item will be visible with Scroll.y == 0/ScrollMax.y
            // Scrolling will be handled via the GHUINavMoveFlags_ScrollToEdgeY flag, we don't scroll immediately to avoid scrolling happening before nav result.
            // Preserve current horizontal position if we have any.
            nav_rect_rel.Min.y = nav_rect_rel.Max.y = 0.0f;
            if (nav_rect_rel.IsInverted())
                nav_rect_rel.Min.x = nav_rect_rel.Max.x = 0.0f;
            g.NavMoveDir = GHUIDir_Down;
            g.NavMoveFlags = GHUINavMoveFlags_AllowCurrentNavId | GHUINavMoveFlags_ScrollToEdgeY;
            // FIXME-NAV: MoveClipDir left to _None, intentional?
        }
        else if (end_pressed)
        {
            nav_rect_rel.Min.y = nav_rect_rel.Max.y = form->ContentSize.y;
            if (nav_rect_rel.IsInverted())
                nav_rect_rel.Min.x = nav_rect_rel.Max.x = 0.0f;
            g.NavMoveDir = GHUIDir_Up;
            g.NavMoveFlags = GHUINavMoveFlags_AllowCurrentNavId | GHUINavMoveFlags_ScrollToEdgeY;
            // FIXME-NAV: MoveClipDir left to _None, intentional?
        }
        return nav_scoring_rect_offset_y;
    }
    return 0.0f;
}

static void GHUI::NavEndFrame()
{
    GHUIContext& g = *GGHUI;

    // Show CTRL+TAB list form
    if (g.NavFormingTarget != NULL)
        NavUpdateFormingOverlay();

    // Perform wrap-around in menus
    // FIXME-NAV: Wrap may need to apply a weight bias on the other axis. e.g. 4x4 grid with 2 last items missing on last item won't handle LoopY/WrapY correctly.
    // FIXME-NAV: Wrap (not Loop) support could be handled by the scoring function and then WrapX would function without an extra frame.
    if (g.NavForm && NavMoveRequestButNoResultYet() && (g.NavMoveFlags & GHUINavMoveFlags_WrapMask_) && (g.NavMoveFlags & GHUINavMoveFlags_Forwarded) == 0)
        NavUpdateCreateWrappingRequest();
}

static void GHUI::NavUpdateCreateWrappingRequest()
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.NavForm;

    bool do_forward = false;
    GHRect bb_rel = form->NavRectRel[g.NavLayer];
    GHUIDir clip_dir = g.NavMoveDir;

    const GHUINavMoveFlags move_flags = g.NavMoveFlags;
    //const GHUIAxis move_axis = (g.NavMoveDir == GHUIDir_Up || g.NavMoveDir == GHUIDir_Down) ? GHUIAxis_Y : GHUIAxis_X;
    if (g.NavMoveDir == GHUIDir_Left && (move_flags & (GHUINavMoveFlags_WrapX | GHUINavMoveFlags_LoopX)))
    {
        bb_rel.Min.x = bb_rel.Max.x = form->ContentSize.x + form->FormPadding.x;
        if (move_flags & GHUINavMoveFlags_WrapX)
        {
            bb_rel.TranslateY(-bb_rel.GetHeight()); // Previous row
            clip_dir = GHUIDir_Up;
        }
        do_forward = true;
    }
    if (g.NavMoveDir == GHUIDir_Right && (move_flags & (GHUINavMoveFlags_WrapX | GHUINavMoveFlags_LoopX)))
    {
        bb_rel.Min.x = bb_rel.Max.x = -form->FormPadding.x;
        if (move_flags & GHUINavMoveFlags_WrapX)
        {
            bb_rel.TranslateY(+bb_rel.GetHeight()); // Next row
            clip_dir = GHUIDir_Down;
        }
        do_forward = true;
    }
    if (g.NavMoveDir == GHUIDir_Up && (move_flags & (GHUINavMoveFlags_WrapY | GHUINavMoveFlags_LoopY)))
    {
        bb_rel.Min.y = bb_rel.Max.y = form->ContentSize.y + form->FormPadding.y;
        if (move_flags & GHUINavMoveFlags_WrapY)
        {
            bb_rel.TranslateX(-bb_rel.GetWidth()); // Previous column
            clip_dir = GHUIDir_Left;
        }
        do_forward = true;
    }
    if (g.NavMoveDir == GHUIDir_Down && (move_flags & (GHUINavMoveFlags_WrapY | GHUINavMoveFlags_LoopY)))
    {
        bb_rel.Min.y = bb_rel.Max.y = -form->FormPadding.y;
        if (move_flags & GHUINavMoveFlags_WrapY)
        {
            bb_rel.TranslateX(+bb_rel.GetWidth()); // Next column
            clip_dir = GHUIDir_Right;
        }
        do_forward = true;
    }
    if (!do_forward)
        return;
    form->NavRectRel[g.NavLayer] = bb_rel;
    NavClearPreferredPosForAxis(GHUIAxis_X);
    NavClearPreferredPosForAxis(GHUIAxis_Y);
    NavMoveRequestForward(g.NavMoveDir, clip_dir, move_flags, g.NavMoveScrollFlags);
}

static int GHUI::FindFormFocusIndex(GHUIForm* form)
{
    GHUIContext& g = *GGHUI;
    GH_UNUSED(g);
    int order = form->FocusOrder;
    GH_ASSERT(form->RootForm == form); // No child form (not testing _ChildForm because of docking)
    GH_ASSERT(g.FormsFocusOrder[order] == form);
    return order;
}

static GHUIForm* FindFormNavFocusable(int i_start, int i_stop, int dir) // FIXME-OPT O(N)
{
    GHUIContext& g = *GGHUI;
    for (int i = i_start; i >= 0 && i < g.FormsFocusOrder.Size && i != i_stop; i += dir)
        if (GHUI::IsFormNavFocusable(g.FormsFocusOrder[i]))
            return g.FormsFocusOrder[i];
    return NULL;
}

static void NavUpdateFormingHighlightForm(int focus_change_dir)
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(g.NavFormingTarget);
    if (g.NavFormingTarget->Flags & GHUIFormFlags_Modal)
        return;

    const int i_current = GHUI::FindFormFocusIndex(g.NavFormingTarget);
    GHUIForm* form_target = FindFormNavFocusable(i_current + focus_change_dir, -INT_MAX, focus_change_dir);
    if (!form_target)
        form_target = FindFormNavFocusable((focus_change_dir < 0) ? (g.FormsFocusOrder.Size - 1) : 0, i_current, focus_change_dir);
    if (form_target) // Don't reset forming target if there's a single form in the list
    {
        g.NavFormingTarget = g.NavFormingTargetAnim = form_target;
        g.NavFormingAccumDeltaPos = g.NavFormingAccumDeltaSize = GHVec2(0.0f, 0.0f);
    }
    g.NavFormingToggleLayer = false;
}

// Forming management mode
// Keyboard: CTRL+Tab (change focus/move/resize), Alt (toggle menu layer)
// Gamepad:  Hold Menu/Square (change focus/move/resize), Tap Menu/Square (toggle menu layer)
static void GHUI::NavUpdateForming()
{
    GHUIContext& g = *GGHUI;
    GHUIIO& io = g.IO;

    GHUIForm* apply_focus_form = NULL;
    bool apply_toggle_layer = false;

    GHUIForm* modal_form = GetTopMostPopupModal();
    bool allow_forming = (modal_form == NULL); // FIXME: This prevent CTRL+TAB from being usable with forms that are inside the Begin-stack of that modal.
    if (!allow_forming)
        g.NavFormingTarget = NULL;

    // Fade out
    if (g.NavFormingTargetAnim && g.NavFormingTarget == NULL)
    {
        g.NavFormingHighlightAlpha = GHMax(g.NavFormingHighlightAlpha - io.DeltaTime * 10.0f, 0.0f);
        if (g.DimBgRatio <= 0.0f && g.NavFormingHighlightAlpha <= 0.0f)
            g.NavFormingTargetAnim = NULL;
    }

    // Start CTRL+Tab or Square+L/R form selection
    const GHUIID owner_id = GHHashStr("###NavUpdateForming");
    const bool nav_gamepad_active = (io.ConfigFlags & GHUIConfigFlags_NavEnableGamepad) != 0 && (io.BackendFlags & GHUIBackendFlags_HasGamepad) != 0;
    const bool nav_keyboard_active = (io.ConfigFlags & GHUIConfigFlags_NavEnableKeyboard) != 0;
    const bool keyboard_next_form = allow_forming && g.ConfigNavFormingKeyNext && Shortcut(g.ConfigNavFormingKeyNext, owner_id, GHUIInputFlags_Repeat | GHUIInputFlags_RouteAlways);
    const bool keyboard_prev_form = allow_forming && g.ConfigNavFormingKeyPrev && Shortcut(g.ConfigNavFormingKeyPrev, owner_id, GHUIInputFlags_Repeat | GHUIInputFlags_RouteAlways);
    const bool start_forming_with_gamepad = allow_forming && nav_gamepad_active && !g.NavFormingTarget && IsKeyPressed(GHUIKey_NavGamepadMenu, 0, GHUIInputFlags_None);
    const bool start_forming_with_keyboard = allow_forming && !g.NavFormingTarget && (keyboard_next_form || keyboard_prev_form); // Note: enabled even without NavEnableKeyboard!
    if (start_forming_with_gamepad || start_forming_with_keyboard)
        if (GHUIForm* form = g.NavForm ? g.NavForm : FindFormNavFocusable(g.FormsFocusOrder.Size - 1, -INT_MAX, -1))
        {
            g.NavFormingTarget = g.NavFormingTargetAnim = form->RootForm;
            g.NavFormingTimer = g.NavFormingHighlightAlpha = 0.0f;
            g.NavFormingAccumDeltaPos = g.NavFormingAccumDeltaSize = GHVec2(0.0f, 0.0f);
            g.NavFormingToggleLayer = start_forming_with_gamepad ? true : false; // Gamepad starts toggling layer
            g.NavInputSource = start_forming_with_keyboard ? GHUIInputSource_Keyboard : GHUIInputSource_Gamepad;

            // Register ownership of our mods. Using GHUIInputFlags_RouteGlobalHigh in the Shortcut() calls instead would probably be correct but may have more side-effects.
            if (keyboard_next_form || keyboard_prev_form)
                SetKeyOwnersForKeyChord((g.ConfigNavFormingKeyNext | g.ConfigNavFormingKeyPrev) & GHUIMod_Mask_, owner_id);
        }

    // Gamepad update
    g.NavFormingTimer += io.DeltaTime;
    if (g.NavFormingTarget && g.NavInputSource == GHUIInputSource_Gamepad)
    {
        // Highlight only appears after a brief time holding the button, so that a fast tap on PadMenu (to toggle NavLayer) doesn't add visual noise
        g.NavFormingHighlightAlpha = GHMax(g.NavFormingHighlightAlpha, GHSaturate((g.NavFormingTimer - NAV_WINDOWING_HIGHLIGHT_DELAY) / 0.05f));

        // Select form to focus
        const int focus_change_dir = (int)IsKeyPressed(GHUIKey_GamepadL1) - (int)IsKeyPressed(GHUIKey_GamepadR1);
        if (focus_change_dir != 0)
        {
            NavUpdateFormingHighlightForm(focus_change_dir);
            g.NavFormingHighlightAlpha = 1.0f;
        }

        // Single press toggles NavLayer, long press with L/R apply actual focus on release (until then the form was merely rendered top-most)
        if (!IsKeyDown(GHUIKey_NavGamepadMenu))
        {
            g.NavFormingToggleLayer &= (g.NavFormingHighlightAlpha < 1.0f); // Once button was held long enough we don't consider it a tap-to-toggle-layer press anymore.
            if (g.NavFormingToggleLayer && g.NavForm)
                apply_toggle_layer = true;
            else if (!g.NavFormingToggleLayer)
                apply_focus_form = g.NavFormingTarget;
            g.NavFormingTarget = NULL;
        }
    }

    // Keyboard: Focus
    if (g.NavFormingTarget && g.NavInputSource == GHUIInputSource_Keyboard)
    {
        // Visuals only appears after a brief time after pressing TAB the first time, so that a fast CTRL+TAB doesn't add visual noise
        GHUIKeyChord shared_mods = ((g.ConfigNavFormingKeyNext ? g.ConfigNavFormingKeyNext : GHUIMod_Mask_) & (g.ConfigNavFormingKeyPrev ? g.ConfigNavFormingKeyPrev : GHUIMod_Mask_)) & GHUIMod_Mask_;
        GH_ASSERT(shared_mods != 0); // Next/Prev shortcut currently needs a shared modifier to "hold", otherwise Prev actions would keep cycling between two forms.
        g.NavFormingHighlightAlpha = GHMax(g.NavFormingHighlightAlpha, GHSaturate((g.NavFormingTimer - NAV_WINDOWING_HIGHLIGHT_DELAY) / 0.05f)); // 1.0f
        if (keyboard_next_form || keyboard_prev_form)
            NavUpdateFormingHighlightForm(keyboard_next_form ? -1 : +1);
        else if ((io.KeyMods & shared_mods) != shared_mods)
            apply_focus_form = g.NavFormingTarget;
    }

    // Keyboard: Press and Release ALT to toggle menu layer
    // - Testing that only Alt is tested prevents Alt+Shift or AltGR from toggling menu layer.
    // - AltGR is normally Alt+Ctrl but we can't reliably detect it (not all backends/systems/layout emit it as Alt+Ctrl). But even on keyboards without AltGR we don't want Alt+Ctrl to open menu anyway.
    if (nav_keyboard_active && IsKeyPressed(GHUIMod_Alt, GHUIKeyOwner_None))
    {
        g.NavFormingToggleLayer = true;
        g.NavInputSource = GHUIInputSource_Keyboard;
    }
    if (g.NavFormingToggleLayer && g.NavInputSource == GHUIInputSource_Keyboard)
    {
        // We cancel toggling nav layer when any text has been typed (generally while holding Alt). (See #370)
        // We cancel toggling nav layer when other modifiers are pressed. (See #4439)
        // We cancel toggling nav layer if an owner has claimed the key.
        if (io.InputQueueCharacters.Size > 0 || io.KeyCtrl || io.KeyShift || io.KeySuper || TestKeyOwner(GHUIMod_Alt, GHUIKeyOwner_None) == false)
            g.NavFormingToggleLayer = false;

        // Apply layer toggle on release
        // Important: as before version <18314 we lacked an explicit IO event for focus gain/loss, we also compare mouse validity to detect old backends clearing mouse pos on focus loss.
        if (IsKeyReleased(GHUIMod_Alt) && g.NavFormingToggleLayer)
            if (g.ActiveId == 0 || g.ActiveIdAllowOverlap)
                if (IsMousePosValid(&io.MousePos) == IsMousePosValid(&io.MousePosPrev))
                    apply_toggle_layer = true;
        if (!IsKeyDown(GHUIMod_Alt))
            g.NavFormingToggleLayer = false;
    }

    // Move form
    if (g.NavFormingTarget && !(g.NavFormingTarget->Flags & GHUIFormFlags_NoMove))
    {
        GHVec2 nav_move_dir;
        if (g.NavInputSource == GHUIInputSource_Keyboard && !io.KeyShift)
            nav_move_dir = GetKeyMagnitude2d(GHUIKey_LeftArrow, GHUIKey_RightArrow, GHUIKey_UpArrow, GHUIKey_DownArrow);
        //if (g.NavInputSource == GHUIInputSource_Gamepad)
        //    nav_move_dir = GetKeyMagnitude2d(GHUIKey_GamepadLStickLeft, GHUIKey_GamepadLStickRight, GHUIKey_GamepadLStickUp, GHUIKey_GamepadLStickDown);
        if (nav_move_dir.x != 0.0f || nav_move_dir.y != 0.0f)
        {
            const float NAV_MOVE_SPEED = 800.0f;
            const float move_step = NAV_MOVE_SPEED * io.DeltaTime * GHMin(io.DisplayFramebufferScale.x, io.DisplayFramebufferScale.y);
            g.NavFormingAccumDeltaPos += nav_move_dir * move_step;
            g.NavDisableMouseHover = true;
            GHVec2 accum_floored = GHTrunc(g.NavFormingAccumDeltaPos);
            if (accum_floored.x != 0.0f || accum_floored.y != 0.0f)
            {
                GHUIForm* moving_form = g.NavFormingTarget->RootForm;
                SetFormPos(moving_form, moving_form->Pos + accum_floored, GHUICond_Always);
                g.NavFormingAccumDeltaPos -= accum_floored;
            }
        }
    }

    // Apply final focus
    if (apply_focus_form && (g.NavForm == NULL || apply_focus_form != g.NavForm->RootForm))
    {
        ClearActiveID();
        NavRestoreHighlightAfterMove();
        ClosePopupsOverForm(apply_focus_form, false);
        FocusForm(apply_focus_form, GHUIFocusRequestFlags_RestoreFocusedChild);
        apply_focus_form = g.NavForm;
        if (apply_focus_form->NavLastIds[0] == 0)
            NavInitForm(apply_focus_form, false);

        // If the form has ONLY a menu layer (no main layer), select it directly
        // Use NavLayersActiveMaskNext since forms didn't have a chance to be Begin()-ed on this frame,
        // so CTRL+Tab where the keys are only held for 1 frame will be able to use correct layers mask since
        // the target form as already been previewed once.
        // FIXME-NAV: This should be done in NavInit.. or in FocusForm... However in both of those cases,
        // we won't have a guarantee that forms has been visible before and therefore NavLayersActiveMask*
        // won't be valid.
        if (apply_focus_form->DC.NavLayersActiveMaskNext == (1 << GHUINavLayer_Menu))
            g.NavLayer = GHUINavLayer_Menu;
    }
    if (apply_focus_form)
        g.NavFormingTarget = NULL;

    // Apply menu/layer toggle
    if (apply_toggle_layer && g.NavForm)
    {
        ClearActiveID();

        // Move to parent menu if necessary
        GHUIForm* new_nav_form = g.NavForm;
        while (new_nav_form->ParentForm
            && (new_nav_form->DC.NavLayersActiveMask & (1 << GHUINavLayer_Menu)) == 0
            && (new_nav_form->Flags & GHUIFormFlags_ChildForm) != 0
            && (new_nav_form->Flags & (GHUIFormFlags_Popup | GHUIFormFlags_ChildMenu)) == 0)
            new_nav_form = new_nav_form->ParentForm;
        if (new_nav_form != g.NavForm)
        {
            GHUIForm* old_nav_form = g.NavForm;
            FocusForm(new_nav_form);
            new_nav_form->NavLastChildNavForm = old_nav_form;
        }

        // Toggle layer
        const GHUINavLayer new_nav_layer = (g.NavForm->DC.NavLayersActiveMask & (1 << GHUINavLayer_Menu)) ? (GHUINavLayer)((int)g.NavLayer ^ 1) : GHUINavLayer_Main;
        if (new_nav_layer != g.NavLayer)
        {
            // Reinitialize navigation when entering menu bar with the Alt key (FIXME: could be a properly of the layer?)
            if (new_nav_layer == GHUINavLayer_Menu)
                g.NavForm->NavLastIds[new_nav_layer] = 0;
            NavRestoreLayer(new_nav_layer);
            NavRestoreHighlightAfterMove();
        }
    }
}

// Form has already passed the IsFormNavFocusable()
static const char* GetFallbackFormNameForFormingList(GHUIForm* form)
{
    if (form->Flags & GHUIFormFlags_Popup)
        return GHUI::LocalizeGetMsg(GHUILocKey_FormingPopup);
    if ((form->Flags & GHUIFormFlags_MenuBar) && strcmp(form->StrID, "##MainMenuBar") == 0)
        return GHUI::LocalizeGetMsg(GHUILocKey_FormingMainMenuBar);
    return GHUI::LocalizeGetMsg(GHUILocKey_FormingUntitled);
}

// Overlay displayed when using CTRL+TAB. Called by EndFrame().
void GHUI::NavUpdateFormingOverlay()
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(g.NavFormingTarget != NULL);

    if (g.NavFormingTimer < NAV_WINDOWING_LIST_APPEAR_DELAY)
        return;

    if (g.NavFormingListForm == NULL)
        g.NavFormingListForm = FindFormByName("###NavFormingList");
    const GHUIViewport* viewport = GetMainViewport();
    SetNextFormSizeConstraints(GHVec2(viewport->Size.x * 0.20f, viewport->Size.y * 0.20f), GHVec2(FLT_MAX, FLT_MAX));
    SetNextFormPos(viewport->GetCenter(), GHUICond_Always, GHVec2(0.5f, 0.5f));
    PushStyleVar(GHUIStyleVar_FormPadding, g.Style.FormPadding * 2.0f);
    PushStyleVar(GHUIStyleVar_FormRounding, 10.0f);
    Begin("###NavFormingList", NULL, GHUIFormFlags_NoTitleBar | GHUIFormFlags_NoFocusOnAppearing | GHUIFormFlags_NoResize | GHUIFormFlags_NoMove | GHUIFormFlags_NoInputs | GHUIFormFlags_AlwaysAutoResize | GHUIFormFlags_NoSavedSettings);
    for (int n = g.FormsFocusOrder.Size - 1; n >= 0; n--)
    {
        GHUIForm* form = g.FormsFocusOrder[n];
        GH_ASSERT(form != NULL); // Fix static analyzers
        if (!IsFormNavFocusable(form))
            continue;
        const char* label = form->Name ? form->Name : form->StrID;
        if (label == FindRenderedTextEnd(label))
            label = GetFallbackFormNameForFormingList(form);
        Selectable(label, g.NavFormingTarget == form);
    }
    End();
    PopStyleVar(2);
}


//-----------------------------------------------------------------------------
// [SECTION] DRAG AND DROP
//-----------------------------------------------------------------------------

bool GHUI::IsDragDropActive()
{
    GHUIContext& g = *GGHUI;
    return g.DragDropActive;
}

void GHUI::ClearDragDrop()
{
    GHUIContext& g = *GGHUI;
    g.DragDropActive = false;
    g.DragDropPayload.Clear();
    g.DragDropAcceptFlags = GHUIDragDropFlags_None;
    g.DragDropAcceptIdCurr = g.DragDropAcceptIdPrev = 0;
    g.DragDropAcceptIdCurrRectSurface = FLT_MAX;
    g.DragDropAcceptFrameCount = -1;

    g.DragDropPayloadBufHeap.clear();
    memset(&g.DragDropPayloadBufLocal, 0, sizeof(g.DragDropPayloadBufLocal));
}

bool GHUI::BeginTooltipHidden()
{
    GHUIContext& g = *GGHUI;
    bool ret = Begin("##Tooltip_Hidden", NULL, GHUIFormFlags_Tooltip | GHUIFormFlags_NoInputs | GHUIFormFlags_NoTitleBar | GHUIFormFlags_NoMove | GHUIFormFlags_NoResize | GHUIFormFlags_NoSavedSettings | GHUIFormFlags_AlwaysAutoResize);
    SetFormHiddendAndSkipItemsForCurrentFrame(g.CurrentForm);
    return ret;
}

// When this returns true you need to: a) call SetDragDropPayload() exactly once, b) you may render the payload visual/description, c) call EndDragDropSource()
// If the item has an identifier:
// - This assume/require the item to be activated (typically via ButtonBehavior).
// - Therefore if you want to use this with a mouse button other than left mouse button, it is up to the item itself to activate with another button.
// - We then pull and use the mouse button that was used to activate the item and use it to carry on the drag.
// If the item has no identifier:
// - Currently always assume left mouse button.
bool GHUI::BeginDragDropSource(GHUIDragDropFlags flags)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;

    // FIXME-DRAGDROP: While in the common-most "drag from non-zero active id" case we can tell the mouse button,
    // in both SourceExtern and id==0 cases we may requires something else (explicit flags or some heuristic).
    GHUIMouseButton mouse_button = GHUIMouseButton_Left;

    bool source_drag_active = false;
    GHUIID source_id = 0;
    GHUIID source_parent_id = 0;
    if (!(flags & GHUIDragDropFlags_SourceExtern))
    {
        source_id = g.LastItemData.ID;
        if (source_id != 0)
        {
            // Common path: items with ID
            if (g.ActiveId != source_id)
                return false;
            if (g.ActiveIdMouseButton != -1)
                mouse_button = g.ActiveIdMouseButton;

            if (mouse_button < 0 || mouse_button >= GHUIMouseButton_COUNT)
                return false;

            if (g.IO.MouseDown[mouse_button] == false || form->SkipItems)
                return false;
            g.ActiveIdAllowOverlap = false;
        }
        else
        {
            // Uncommon path: items without ID
            if (mouse_button < 0 || mouse_button >= GHUIMouseButton_COUNT)
                return false;
            if (g.IO.MouseDown[mouse_button] == false || form->SkipItems)
                return false;
            if ((g.LastItemData.StatusFlags & GHUIItemStatusFlags_HoveredRect) == 0 && (g.ActiveId == 0 || g.ActiveIdForm != form))
                return false;

            // If you want to use BeginDragDropSource() on an item with no unique identifier for interaction, such as Text() or Image(), you need to:
            // A) Read the explanation below, B) Use the GHUIDragDropFlags_SourceAllowNullID flag.
            if (!(flags & GHUIDragDropFlags_SourceAllowNullID))
            {
                GH_ASSERT(0);
                return false;
            }

            // Magic fallback to handle items with no assigned ID, e.g. Text(), Image()
            // We build a throwaway ID based on current ID stack + relative AABB of items in form.
            // THE IDENTIFIER WON'T SURVIVE ANY REPOSITIONING/RESIZINGG OF THE WIDGET, so if your widget moves your dragging operation will be canceled.
            // We don't need to maintain/call ClearActiveID() as releasing the button will early out this function and trigger !ActiveIdIsAlive.
            // Rely on keeping other form->LastItemXXX fields intact.
            source_id = g.LastItemData.ID = form->GetIDFromRectangle(g.LastItemData.Rect);
            KeepAliveID(source_id);
            bool is_hovered = ItemHoverable(g.LastItemData.Rect, source_id, g.LastItemData.InFlags);
            if (is_hovered && g.IO.MouseClicked[mouse_button])
            {
                SetActiveID(source_id, form);
                FocusForm(form);
            }
            if (g.ActiveId == source_id) // Allow the underlying widget to display/return hovered during the mouse release frame, else we would get a flicker.
                g.ActiveIdAllowOverlap = is_hovered;
        }
        if (g.ActiveId != source_id)
            return false;
        source_parent_id = form->IDStack.back();
        source_drag_active = IsMouseDragging(mouse_button);

        // Disable navigation and key inputs while dragging + cancel existing request if any
        SetActiveIdUsingAllKeyboardKeys();
    }
    else
    {
        form = NULL;
        source_id = GHHashStr("#SourceExtern");
        source_drag_active = true;
    }

    if (source_drag_active)
    {
        if (!g.DragDropActive)
        {
            GH_ASSERT(source_id != 0);
            ClearDragDrop();
            GHUIPayload& payload = g.DragDropPayload;
            payload.SourceId = source_id;
            payload.SourceParentId = source_parent_id;
            g.DragDropActive = true;
            g.DragDropSourceFlags = flags;
            g.DragDropMouseButton = mouse_button;
            if (payload.SourceId == g.ActiveId)
                g.ActiveIdNoClearOnFocusLoss = true;
        }
        g.DragDropSourceFrameCount = g.FrameCount;
        g.DragDropWithinSource = true;

        if (!(flags & GHUIDragDropFlags_SourceNoPreviewTooltip))
        {
            // Target can request the Source to not display its tooltip (we use a dedicated flag to make this request explicit)
            // We unfortunately can't just modify the source flags and skip the call to BeginTooltip, as caller may be emitting contents.
            bool ret;
            if (g.DragDropAcceptIdPrev && (g.DragDropAcceptFlags & GHUIDragDropFlags_AcceptNoPreviewTooltip))
                ret = BeginTooltipHidden();
            else
                ret = BeginTooltip();
            GH_ASSERT(ret); // FIXME-NEWBEGIN: If this ever becomes false, we need to Begin("##Hidden", NULL, GHUIFormFlags_NoSavedSettings) + SetFormHiddendAndSkipItemsForCurrentFrame().
            GH_UNUSED(ret);
        }

        if (!(flags & GHUIDragDropFlags_SourceNoDisableHover) && !(flags & GHUIDragDropFlags_SourceExtern))
            g.LastItemData.StatusFlags &= ~GHUIItemStatusFlags_HoveredRect;

        return true;
    }
    return false;
}

void GHUI::EndDragDropSource()
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(g.DragDropActive);
    GH_ASSERT(g.DragDropWithinSource && "Not after a BeginDragDropSource()?");

    if (!(g.DragDropSourceFlags & GHUIDragDropFlags_SourceNoPreviewTooltip))
        EndTooltip();

    // Discard the drag if have not called SetDragDropPayload()
    if (g.DragDropPayload.DataFrameCount == -1)
        ClearDragDrop();
    g.DragDropWithinSource = false;
}

// Use 'cond' to choose to submit payload on drag start or every frame
bool GHUI::SetDragDropPayload(const char* type, const void* data, size_t data_size, GHUICond cond)
{
    GHUIContext& g = *GGHUI;
    GHUIPayload& payload = g.DragDropPayload;
    if (cond == 0)
        cond = GHUICond_Always;

    GH_ASSERT(type != NULL);
    GH_ASSERT(strlen(type) < GH_ARRAYSIZE(payload.DataType) && "Payload type can be at most 32 characters long");
    GH_ASSERT((data != NULL && data_size > 0) || (data == NULL && data_size == 0));
    GH_ASSERT(cond == GHUICond_Always || cond == GHUICond_Once);
    GH_ASSERT(payload.SourceId != 0);                               // Not called between BeginDragDropSource() and EndDragDropSource()

    if (cond == GHUICond_Always || payload.DataFrameCount == -1)
    {
        // Copy payload
        GHStrncpy(payload.DataType, type, GH_ARRAYSIZE(payload.DataType));
        g.DragDropPayloadBufHeap.resize(0);
        if (data_size > sizeof(g.DragDropPayloadBufLocal))
        {
            // Store in heap
            g.DragDropPayloadBufHeap.resize((int)data_size);
            payload.Data = g.DragDropPayloadBufHeap.Data;
            memcpy(payload.Data, data, data_size);
        }
        else if (data_size > 0)
        {
            // Store locally
            memset(&g.DragDropPayloadBufLocal, 0, sizeof(g.DragDropPayloadBufLocal));
            payload.Data = g.DragDropPayloadBufLocal;
            memcpy(payload.Data, data, data_size);
        }
        else
        {
            payload.Data = NULL;
        }
        payload.DataSize = (int)data_size;
    }
    payload.DataFrameCount = g.FrameCount;

    // Return whether the payload has been accepted
    return (g.DragDropAcceptFrameCount == g.FrameCount) || (g.DragDropAcceptFrameCount == g.FrameCount - 1);
}

bool GHUI::BeginDragDropTargetCustom(const GHRect& bb, GHUIID id)
{
    GHUIContext& g = *GGHUI;
    if (!g.DragDropActive)
        return false;

    GHUIForm* form = g.CurrentForm;
    GHUIForm* hovered_form = g.HoveredFormUnderMovingForm;
    if (hovered_form == NULL || form->RootForm != hovered_form->RootForm)
        return false;
    GH_ASSERT(id != 0);
    if (!IsMouseHoveringRect(bb.Min, bb.Max) || (id == g.DragDropPayload.SourceId))
        return false;
    if (form->SkipItems)
        return false;

    GH_ASSERT(g.DragDropWithinTarget == false);
    g.DragDropTargetRect = bb;
    g.DragDropTargetClipRect = form->ClipRect; // May want to be overriden by user depending on use case?
    g.DragDropTargetId = id;
    g.DragDropWithinTarget = true;
    return true;
}

// We don't use BeginDragDropTargetCustom() and duplicate its code because:
// 1) we use LastItemData's GHUIItemStatusFlags_HoveredRect which handles items that push a temporarily clip rectangle in their code. Calling BeginDragDropTargetCustom(LastItemRect) would not handle them.
// 2) and it's faster. as this code may be very frequently called, we want to early out as fast as we can.
// Also note how the HoveredForm test is positioned differently in both functions (in both functions we optimize for the cheapest early out case)
bool GHUI::BeginDragDropTarget()
{
    GHUIContext& g = *GGHUI;
    if (!g.DragDropActive)
        return false;

    GHUIForm* form = g.CurrentForm;
    if (!(g.LastItemData.StatusFlags & GHUIItemStatusFlags_HoveredRect))
        return false;
    GHUIForm* hovered_form = g.HoveredFormUnderMovingForm;
    if (hovered_form == NULL || form->RootForm != hovered_form->RootForm || form->SkipItems)
        return false;

    const GHRect& display_rect = (g.LastItemData.StatusFlags & GHUIItemStatusFlags_HasDisplayRect) ? g.LastItemData.DisplayRect : g.LastItemData.Rect;
    GHUIID id = g.LastItemData.ID;
    if (id == 0)
    {
        id = form->GetIDFromRectangle(display_rect);
        KeepAliveID(id);
    }
    if (g.DragDropPayload.SourceId == id)
        return false;

    GH_ASSERT(g.DragDropWithinTarget == false);
    g.DragDropTargetRect = display_rect;
    g.DragDropTargetClipRect = (g.LastItemData.StatusFlags & GHUIItemStatusFlags_HasClipRect) ? g.LastItemData.ClipRect : form->ClipRect;
    g.DragDropTargetId = id;
    g.DragDropWithinTarget = true;
    return true;
}

bool GHUI::IsDragDropPayloadBeingAccepted()
{
    GHUIContext& g = *GGHUI;
    return g.DragDropActive && g.DragDropAcceptIdPrev != 0;
}

const GHUIPayload* GHUI::AcceptDragDropPayload(const char* type, GHUIDragDropFlags flags)
{
    GHUIContext& g = *GGHUI;
    GHUIPayload& payload = g.DragDropPayload;
    GH_ASSERT(g.DragDropActive);                        // Not called between BeginDragDropTarget() and EndDragDropTarget() ?
    GH_ASSERT(payload.DataFrameCount != -1);            // Forgot to call EndDragDropTarget() ?
    if (type != NULL && !payload.IsDataType(type))
        return NULL;

    // Accept smallest drag target bounding box, this allows us to nest drag targets conveniently without ordering constraints.
    // NB: We currently accept NULL id as target. However, overlapping targets requires a unique ID to function!
    const bool was_accepted_previously = (g.DragDropAcceptIdPrev == g.DragDropTargetId);
    GHRect r = g.DragDropTargetRect;
    float r_surface = r.GetWidth() * r.GetHeight();
    if (r_surface > g.DragDropAcceptIdCurrRectSurface)
        return NULL;

    g.DragDropAcceptFlags = flags;
    g.DragDropAcceptIdCurr = g.DragDropTargetId;
    g.DragDropAcceptIdCurrRectSurface = r_surface;
    //GHUI_DEBUG_LOG("AcceptDragDropPayload(): %08X: accept\n", g.DragDropTargetId);

    // Render default drop visuals
    payload.Preview = was_accepted_previously;
    flags |= (g.DragDropSourceFlags & GHUIDragDropFlags_AcceptNoDrawDefaultRect); // Source can also inhibit the preview (useful for external sources that live for 1 frame)
    if (!(flags & GHUIDragDropFlags_AcceptNoDrawDefaultRect) && payload.Preview)
        RenderDragDropTargetRect(r, g.DragDropTargetClipRect);

    g.DragDropAcceptFrameCount = g.FrameCount;
    payload.Delivery = was_accepted_previously && !IsMouseDown(g.DragDropMouseButton); // For extern drag sources affecting OS form focus, it's easier to just test !IsMouseDown() instead of IsMouseReleased()
    if (!payload.Delivery && !(flags & GHUIDragDropFlags_AcceptBeforeDelivery))
        return NULL;

    //GHUI_DEBUG_LOG("AcceptDragDropPayload(): %08X: return payload\n", g.DragDropTargetId);
    return &payload;
}

// FIXME-STYLE FIXME-DRAGDROP: Settle on a proper default visuals for drop target.
void GHUI::RenderDragDropTargetRect(const GHRect& bb, const GHRect& item_clip_rect)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    GHRect bb_display = bb;
    bb_display.ClipWith(item_clip_rect); // Clip THEN expand so we have a way to visualize that target is not entirely visible.
    bb_display.Expand(3.5f);
    bool push_clip_rect = !form->ClipRect.Contains(bb_display);
    if (push_clip_rect)
        form->DrawList->PushClipRectFullScreen();
    form->DrawList->AddRect(bb_display.Min, bb_display.Max, GetColorU32(GHUICol_DragDropTarget), 0.0f, 0, 2.0f);
    if (push_clip_rect)
        form->DrawList->PopClipRect();
}

const GHUIPayload* GHUI::GetDragDropPayload()
{
    GHUIContext& g = *GGHUI;
    return (g.DragDropActive && g.DragDropPayload.DataFrameCount != -1) ? &g.DragDropPayload : NULL;
}

void GHUI::EndDragDropTarget()
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(g.DragDropActive);
    GH_ASSERT(g.DragDropWithinTarget);
    g.DragDropWithinTarget = false;

    // Clear drag and drop state payload right after delivery
    if (g.DragDropPayload.Delivery)
        ClearDragDrop();
}

//-----------------------------------------------------------------------------
// [SECTION] LOGGING/CAPTURING
//-----------------------------------------------------------------------------
// All text output from the interface can be captured into tty/file/clipboard.
// By default, tree nodes are automatically opened during logging.
//-----------------------------------------------------------------------------

// Pass text data straight to log (without being displayed)
static inline void LogTextV(GHUIContext& g, const char* fmt, va_list args)
{
    if (g.LogFile)
    {
        g.LogBuffer.Buf.resize(0);
        g.LogBuffer.appendfv(fmt, args);
        GHFileWrite(g.LogBuffer.c_str(), sizeof(char), (GHU64)g.LogBuffer.size(), g.LogFile);
    }
    else
    {
        g.LogBuffer.appendfv(fmt, args);
    }
}

void GHUI::LogText(const char* fmt, ...)
{
    GHUIContext& g = *GGHUI;
    if (!g.LogEnabled)
        return;

    va_list args;
    va_start(args, fmt);
    LogTextV(g, fmt, args);
    va_end(args);
}

void GHUI::LogTextV(const char* fmt, va_list args)
{
    GHUIContext& g = *GGHUI;
    if (!g.LogEnabled)
        return;

    LogTextV(g, fmt, args);
}

// Internal version that takes a position to decide on newline placement and pad items according to their depth.
// We split text into individual lines to add current tree level padding
// FIXME: This code is a little complicated perhaps, considering simplifying the whole system.
void GHUI::LogRenderedText(const GHVec2* ref_pos, const char* text, const char* text_end)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;

    const char* prefix = g.LogNextPrefix;
    const char* suffix = g.LogNextSuffix;
    g.LogNextPrefix = g.LogNextSuffix = NULL;

    if (!text_end)
        text_end = FindRenderedTextEnd(text, text_end);

    const bool log_new_line = ref_pos && (ref_pos->y > g.LogLinePosY + g.Style.FramePadding.y + 1);
    if (ref_pos)
        g.LogLinePosY = ref_pos->y;
    if (log_new_line)
    {
        LogText(GH_NEWLINE);
        g.LogLineFirstItem = true;
    }

    if (prefix)
        LogRenderedText(ref_pos, prefix, prefix + strlen(prefix)); // Calculate end ourself to ensure "##" are included here.

    // Re-adjust padding if we have popped out of our starting depth
    if (g.LogDepthRef > form->DC.TreeDepth)
        g.LogDepthRef = form->DC.TreeDepth;
    const int tree_depth = (form->DC.TreeDepth - g.LogDepthRef);

    const char* text_remaining = text;
    for (;;)
    {
        // Split the string. Each new line (after a '\n') is followed by indentation corresponding to the current depth of our log entry.
        // We don't add a trailing \n yet to allow a subsequent item on the same line to be captured.
        const char* line_start = text_remaining;
        const char* line_end = GHStreolRange(line_start, text_end);
        const bool is_last_line = (line_end == text_end);
        if (line_start != line_end || !is_last_line)
        {
            const int line_length = (int)(line_end - line_start);
            const int indentation = g.LogLineFirstItem ? tree_depth * 4 : 1;
            LogText("%*s%.*s", indentation, "", line_length, line_start);
            g.LogLineFirstItem = false;
            if (*line_end == '\n')
            {
                LogText(GH_NEWLINE);
                g.LogLineFirstItem = true;
            }
        }
        if (is_last_line)
            break;
        text_remaining = line_end + 1;
    }

    if (suffix)
        LogRenderedText(ref_pos, suffix, suffix + strlen(suffix));
}

// Start logging/capturing text output
void GHUI::LogBegin(GHUILogType type, int auto_open_depth)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    GH_ASSERT(g.LogEnabled == false);
    GH_ASSERT(g.LogFile == NULL);
    GH_ASSERT(g.LogBuffer.empty());
    g.LogEnabled = true;
    g.LogType = type;
    g.LogNextPrefix = g.LogNextSuffix = NULL;
    g.LogDepthRef = form->DC.TreeDepth;
    g.LogDepthToExpand = ((auto_open_depth >= 0) ? auto_open_depth : g.LogDepthToExpandDefault);
    g.LogLinePosY = FLT_MAX;
    g.LogLineFirstItem = true;
}

// Important: doesn't copy underlying data, use carefully (prefix/suffix must be in scope at the time of the next LogRenderedText)
void GHUI::LogSetNextTextDecoration(const char* prefix, const char* suffix)
{
    GHUIContext& g = *GGHUI;
    g.LogNextPrefix = prefix;
    g.LogNextSuffix = suffix;
}

void GHUI::LogToTTY(int auto_open_depth)
{
    GHUIContext& g = *GGHUI;
    if (g.LogEnabled)
        return;
    GH_UNUSED(auto_open_depth);
#ifndef GHUI_DISABLE_TTY_FUNCTIONS
    LogBegin(GHUILogType_TTY, auto_open_depth);
    g.LogFile = stdout;
#endif
}

// Start logging/capturing text output to given file
void GHUI::LogToFile(int auto_open_depth, const char* filename)
{
    GHUIContext& g = *GGHUI;
    if (g.LogEnabled)
        return;

    // FIXME: We could probably open the file in text mode "at", however note that clipboard/buffer logging will still
    // be subject to outputting OS-incompatible carriage return if within strings the user doesn't use GH_NEWLINE.
    // By opening the file in binary mode "ab" we have consistent output everywhere.
    if (!filename)
        filename = g.IO.LogFilename;
    if (!filename || !filename[0])
        return;
    GHFileHandle f = GHFileOpen(filename, "ab");
    if (!f)
    {
        GH_ASSERT(0);
        return;
    }

    LogBegin(GHUILogType_File, auto_open_depth);
    g.LogFile = f;
}

// Start logging/capturing text output to clipboard
void GHUI::LogToClipboard(int auto_open_depth)
{
    GHUIContext& g = *GGHUI;
    if (g.LogEnabled)
        return;
    LogBegin(GHUILogType_Clipboard, auto_open_depth);
}

void GHUI::LogToBuffer(int auto_open_depth)
{
    GHUIContext& g = *GGHUI;
    if (g.LogEnabled)
        return;
    LogBegin(GHUILogType_Buffer, auto_open_depth);
}

void GHUI::LogFinish()
{
    GHUIContext& g = *GGHUI;
    if (!g.LogEnabled)
        return;

    LogText(GH_NEWLINE);
    switch (g.LogType)
    {
    case GHUILogType_TTY:
#ifndef GHUI_DISABLE_TTY_FUNCTIONS
        fflush(g.LogFile);
#endif
        break;
    case GHUILogType_File:
        GHFileClose(g.LogFile);
        break;
    case GHUILogType_Buffer:
        break;
    case GHUILogType_Clipboard:
        if (!g.LogBuffer.empty())
            SetClipboardText(g.LogBuffer.begin());
        break;
    case GHUILogType_None:
        GH_ASSERT(0);
        break;
    }

    g.LogEnabled = false;
    g.LogType = GHUILogType_None;
    g.LogFile = NULL;
    g.LogBuffer.clear();
}

// Helper to display logging buttons
// FIXME-OBSOLETE: We should probably obsolete this and let the user have their own helper (this is one of the oldest function alive!)
void GHUI::LogButtons()
{
    GHUIContext& g = *GGHUI;

    PushID("LogButtons");
#ifndef GHUI_DISABLE_TTY_FUNCTIONS
    const bool log_to_tty = Button("Log To TTY"); SameLine();
#else
    const bool log_to_tty = false;
#endif
    const bool log_to_file = Button("Log To File"); SameLine();
    const bool log_to_clipboard = Button("Log To Clipboard"); SameLine();
    PushTabStop(false);
    SetNextItemWidth(80.0f);
    SliderInt("Default Depth", &g.LogDepthToExpandDefault, 0, 9, NULL);
    PopTabStop();
    PopID();

    // Start logging at the end of the function so that the buttons don't appear in the log
    if (log_to_tty)
        LogToTTY();
    if (log_to_file)
        LogToFile();
    if (log_to_clipboard)
        LogToClipboard();
}


//-----------------------------------------------------------------------------
// [SECTION] SETTINGS
//-----------------------------------------------------------------------------
// - UpdateSettings() [Internal]
// - MarkIniSettingsDirty() [Internal]
// - FindSettingsHandler() [Internal]
// - ClearIniSettings() [Internal]
// - LoadIniSettingsFromDisk()
// - LoadIniSettingsFromMemory()
// - SaveIniSettingsToDisk()
// - SaveIniSettingsToMemory()
//-----------------------------------------------------------------------------
// - CreateNewFormSettings() [Internal]
// - FindFormSettingsByID() [Internal]
// - FindFormSettingsByForm() [Internal]
// - ClearFormSettings() [Internal]
// - FormSettingsHandler_***() [Internal]
//-----------------------------------------------------------------------------

// Called by NewFrame()
void GHUI::UpdateSettings()
{
    // Load settings on first frame (if not explicitly loaded manually before)
    GHUIContext& g = *GGHUI;
    if (!g.SettingsLoaded)
    {
        GH_ASSERT(g.SettingsForms.empty());
        if (g.IO.IniFilename)
            LoadIniSettingsFromDisk(g.IO.IniFilename);
        g.SettingsLoaded = true;
    }

    // Save settings (with a delay after the last modification, so we don't spam disk too much)
    if (g.SettingsDirtyTimer > 0.0f)
    {
        g.SettingsDirtyTimer -= g.IO.DeltaTime;
        if (g.SettingsDirtyTimer <= 0.0f)
        {
            if (g.IO.IniFilename != NULL)
                SaveIniSettingsToDisk(g.IO.IniFilename);
            else
                g.IO.WantSaveIniSettings = true;  // Let user know they can call SaveIniSettingsToMemory(). user will need to clear io.WantSaveIniSettings themselves.
            g.SettingsDirtyTimer = 0.0f;
        }
    }
}

void GHUI::MarkIniSettingsDirty()
{
    GHUIContext& g = *GGHUI;
    if (g.SettingsDirtyTimer <= 0.0f)
        g.SettingsDirtyTimer = g.IO.IniSavingRate;
}

void GHUI::MarkIniSettingsDirty(GHUIForm* form)
{
    GHUIContext& g = *GGHUI;
    if (!(form->Flags & GHUIFormFlags_NoSavedSettings))
        if (g.SettingsDirtyTimer <= 0.0f)
            g.SettingsDirtyTimer = g.IO.IniSavingRate;
}

void GHUI::AddSettingsHandler(const GHUISettingsHandler* handler)
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(FindSettingsHandler(handler->TypeName) == NULL);
    g.SettingsHandlers.push_back(*handler);
}

void GHUI::RemoveSettingsHandler(const char* type_name)
{
    GHUIContext& g = *GGHUI;
    if (GHUISettingsHandler* handler = FindSettingsHandler(type_name))
        g.SettingsHandlers.erase(handler);
}

GHUISettingsHandler* GHUI::FindSettingsHandler(const char* type_name)
{
    GHUIContext& g = *GGHUI;
    const GHUIID type_hash = GHHashStr(type_name);
    for (GHUISettingsHandler& handler : g.SettingsHandlers)
        if (handler.TypeHash == type_hash)
            return &handler;
    return NULL;
}

// Clear all settings (forms, tables, docking etc.)
void GHUI::ClearIniSettings()
{
    GHUIContext& g = *GGHUI;
    g.SettingsIniData.clear();
    for (GHUISettingsHandler& handler : g.SettingsHandlers)
        if (handler.ClearAllFn != NULL)
            handler.ClearAllFn(&g, &handler);
}

void GHUI::LoadIniSettingsFromDisk(const char* ini_filename)
{
    size_t file_data_size = 0;
    char* file_data = (char*)GHFileLoadToMemory(ini_filename, "rb", &file_data_size);
    if (!file_data)
        return;
    if (file_data_size > 0)
        LoadIniSettingsFromMemory(file_data, (size_t)file_data_size);
    GH_FREE(file_data);
}

// Zero-tolerance, no error reporting, cheap .ini parsing
// Set ini_size==0 to let us use strlen(ini_data). Do not call this function with a 0 if your buffer is actually empty!
void GHUI::LoadIniSettingsFromMemory(const char* ini_data, size_t ini_size)
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(g.Initialized);
    //GH_ASSERT(!g.WithinFrameScope && "Cannot be called between NewFrame() and EndFrame()");
    //GH_ASSERT(g.SettingsLoaded == false && g.FrameCount == 0);

    // For user convenience, we allow passing a non zero-terminated string (hence the ini_size parameter).
    // For our convenience and to make the code simpler, we'll also write zero-terminators within the buffer. So let's create a writable copy..
    if (ini_size == 0)
        ini_size = strlen(ini_data);
    g.SettingsIniData.Buf.resize((int)ini_size + 1);
    char* const buf = g.SettingsIniData.Buf.Data;
    char* const buf_end = buf + ini_size;
    memcpy(buf, ini_data, ini_size);
    buf_end[0] = 0;

    // Call pre-read handlers
    // Some types will clear their data (e.g. dock information) some types will allow merge/override (form)
    for (GHUISettingsHandler& handler : g.SettingsHandlers)
        if (handler.ReadInitFn != NULL)
            handler.ReadInitFn(&g, &handler);

    void* entry_data = NULL;
    GHUISettingsHandler* entry_handler = NULL;

    char* line_end = NULL;
    for (char* line = buf; line < buf_end; line = line_end + 1)
    {
        // Skip new lines markers, then find end of the line
        while (*line == '\n' || *line == '\r')
            line++;
        line_end = line;
        while (line_end < buf_end && *line_end != '\n' && *line_end != '\r')
            line_end++;
        line_end[0] = 0;
        if (line[0] == ';')
            continue;
        if (line[0] == '[' && line_end > line && line_end[-1] == ']')
        {
            // Parse "[Type][Name]". Note that 'Name' can itself contains [] characters, which is acceptable with the current format and parsing code.
            line_end[-1] = 0;
            const char* name_end = line_end - 1;
            const char* type_start = line + 1;
            char* type_end = (char*)(void*)GHStrchrRange(type_start, name_end, ']');
            const char* name_start = type_end ? GHStrchrRange(type_end + 1, name_end, '[') : NULL;
            if (!type_end || !name_start)
                continue;
            *type_end = 0; // Overwrite first ']'
            name_start++;  // Skip second '['
            entry_handler = FindSettingsHandler(type_start);
            entry_data = entry_handler ? entry_handler->ReadOpenFn(&g, entry_handler, name_start) : NULL;
        }
        else if (entry_handler != NULL && entry_data != NULL)
        {
            // Let type handler parse the line
            entry_handler->ReadLineFn(&g, entry_handler, entry_data, line);
        }
    }
    g.SettingsLoaded = true;

    // [DEBUG] Restore untouched copy so it can be browsed in Metrics (not strictly necessary)
    memcpy(buf, ini_data, ini_size);

    // Call post-read handlers
    for (GHUISettingsHandler& handler : g.SettingsHandlers)
        if (handler.ApplyAllFn != NULL)
            handler.ApplyAllFn(&g, &handler);
}

void GHUI::SaveIniSettingsToDisk(const char* ini_filename)
{
    GHUIContext& g = *GGHUI;
    g.SettingsDirtyTimer = 0.0f;
    if (!ini_filename)
        return;

    size_t ini_data_size = 0;
    const char* ini_data = SaveIniSettingsToMemory(&ini_data_size);
    GHFileHandle f = GHFileOpen(ini_filename, "wt");
    if (!f)
        return;
    GHFileWrite(ini_data, sizeof(char), ini_data_size, f);
    GHFileClose(f);
}

// Call registered handlers (e.g. SettingsHandlerForm_WriteAll() + custom handlers) to write their stuff into a text buffer
const char* GHUI::SaveIniSettingsToMemory(size_t* out_size)
{
    GHUIContext& g = *GGHUI;
    g.SettingsDirtyTimer = 0.0f;
    g.SettingsIniData.Buf.resize(0);
    g.SettingsIniData.Buf.push_back(0);
    for (GHUISettingsHandler& handler : g.SettingsHandlers)
        handler.WriteAllFn(&g, &handler, &g.SettingsIniData);
    if (out_size)
        *out_size = (size_t)g.SettingsIniData.size();
    return g.SettingsIniData.c_str();
}

GHUIFormSettings* GHUI::CreateNewFormSettings(const char* name)
{
    GHUIContext& g = *GGHUI;

    if (g.IO.ConfigDebugIniSettings == false)
    {
        // Skip to the "###" marker if any. We don't skip past to match the behavior of GetID()
        // Preserve the full string when ConfigDebugVerboseIniSettings is set to make .ini inspection easier.
        if (const char* p = strstr(name, "###"))
            name = p;
    }
    const size_t name_len = strlen(name);

    // Allocate chunk
    const size_t chunk_size = sizeof(GHUIFormSettings) + name_len + 1;
    GHUIFormSettings* settings = g.SettingsForms.alloc_chunk(chunk_size);
    GH_PLACEMENT_NEW(settings) GHUIFormSettings();
    settings->ID = GHHashStr(name, name_len);
    memcpy(settings->GetName(), name, name_len + 1);   // Store with zero terminator

    return settings;
}

// We don't provide a FindFormSettingsByName() because Docking system doesn't always hold on names.
// This is called once per form .ini entry + once per newly instantiated form.
GHUIFormSettings* GHUI::FindFormSettingsByID(GHUIID id)
{
    GHUIContext& g = *GGHUI;
    for (GHUIFormSettings* settings = g.SettingsForms.begin(); settings != NULL; settings = g.SettingsForms.next_chunk(settings))
        if (settings->ID == id && !settings->WantDelete)
            return settings;
    return NULL;
}

// This is faster if you are holding on a Form already as we don't need to perform a search.
GHUIFormSettings* GHUI::FindFormSettingsByForm(GHUIForm* form)
{
    GHUIContext& g = *GGHUI;
    if (form->SettingsOffset != -1)
        return g.SettingsForms.ptr_from_offset(form->SettingsOffset);
    return FindFormSettingsByID(form->ID);
}

// This will revert form to its initial state, including enabling the GHUICond_FirstUseEver/GHUICond_Once conditions once more.
void GHUI::ClearFormSettings(const char* name)
{
    //GHUI_DEBUG_LOG("ClearFormSettings('%s')\n", name);
    GHUIForm* form = FindFormByName(name);
    if (form != NULL)
    {
        form->Flags |= GHUIFormFlags_NoSavedSettings;
        InitOrLoadFormSettings(form, NULL);
    }
    if (GHUIFormSettings* settings = form ? FindFormSettingsByForm(form) : FindFormSettingsByID(GHHashStr(name)))
        settings->WantDelete = true;
}

static void FormSettingsHandler_ClearAll(GHUIContext* ctx, GHUISettingsHandler*)
{
    GHUIContext& g = *ctx;
    for (GHUIForm* form : g.Forms)
        form->SettingsOffset = -1;
    g.SettingsForms.clear();
}

static void* FormSettingsHandler_ReadOpen(GHUIContext*, GHUISettingsHandler*, const char* name)
{
    GHUIID id = GHHashStr(name);
    GHUIFormSettings* settings = GHUI::FindFormSettingsByID(id);
    if (settings)
        *settings = GHUIFormSettings(); // Clear existing if recycling previous entry
    else
        settings = GHUI::CreateNewFormSettings(name);
    settings->ID = id;
    settings->WantApply = true;
    return (void*)settings;
}

static void FormSettingsHandler_ReadLine(GHUIContext*, GHUISettingsHandler*, void* entry, const char* line)
{
    GHUIFormSettings* settings = (GHUIFormSettings*)entry;
    int x, y;
    int i;
    if (sscanf(line, "Pos=%i,%i", &x, &y) == 2)         { settings->Pos = GHVec2ih((short)x, (short)y); }
    else if (sscanf(line, "Size=%i,%i", &x, &y) == 2)   { settings->Size = GHVec2ih((short)x, (short)y); }
    else if (sscanf(line, "Collapsed=%d", &i) == 1)     { settings->Collapsed = (i != 0); }
    else if (sscanf(line, "IsChild=%d", &i) == 1)       { settings->IsChild = (i != 0); }
}

// Apply to existing forms (if any)
static void FormSettingsHandler_ApplyAll(GHUIContext* ctx, GHUISettingsHandler*)
{
    GHUIContext& g = *ctx;
    for (GHUIFormSettings* settings = g.SettingsForms.begin(); settings != NULL; settings = g.SettingsForms.next_chunk(settings))
        if (settings->WantApply)
        {
            if (GHUIForm* form = GHUI::FindFormByID(settings->ID))
                ApplyFormSettings(form, settings);
            settings->WantApply = false;
        }
}

static void FormSettingsHandler_WriteAll(GHUIContext* ctx, GHUISettingsHandler* handler, GHUITextBuffer* buf)
{
    // Gather data from forms that were active during this session
    // (if a form wasn't opened in this session we preserve its settings)
    GHUIContext& g = *ctx;
    for (GHUIForm* form : g.Forms)
    {
        if (form->Flags & GHUIFormFlags_NoSavedSettings)
            continue;

        GHUIFormSettings* settings = GHUI::FindFormSettingsByForm(form);
        if (!settings)
        {
            settings = GHUI::CreateNewFormSettings(form->StrID);
            form->SettingsOffset = g.SettingsForms.offset_from_ptr(settings);
        }
        GH_ASSERT(settings->ID == form->ID);
        settings->Pos = GHVec2ih(form->Pos);
        settings->Size = GHVec2ih(form->SizeFull);
        settings->IsChild = (form->Flags & GHUIFormFlags_ChildForm) != 0;
        settings->Collapsed = form->Collapsed;
        settings->WantDelete = false;
    }

    // Write to text buffer
    buf->reserve(buf->size() + g.SettingsForms.size() * 6); // ballpark reserve
    for (GHUIFormSettings* settings = g.SettingsForms.begin(); settings != NULL; settings = g.SettingsForms.next_chunk(settings))
    {
        if (settings->WantDelete)
            continue;
        const char* settings_name = settings->GetName();
        buf->appendf("[%s][%s]\n", handler->TypeName, settings_name);
        if (settings->IsChild)
        {
            buf->appendf("IsChild=1\n");
            buf->appendf("Size=%d,%d\n", settings->Size.x, settings->Size.y);
        }
        else
        {
            buf->appendf("Pos=%d,%d\n", settings->Pos.x, settings->Pos.y);
            buf->appendf("Size=%d,%d\n", settings->Size.x, settings->Size.y);
            if (settings->Collapsed)
                buf->appendf("Collapsed=1\n");
        }
        buf->append("\n");
    }
}


//-----------------------------------------------------------------------------
// [SECTION] LOCALIZATION
//-----------------------------------------------------------------------------

void GHUI::LocalizeRegisterEntries(const GHUILocEntry* entries, int count)
{
    GHUIContext& g = *GGHUI;
    for (int n = 0; n < count; n++)
        g.LocalizationTable[entries[n].Key] = entries[n].Text;
}


//-----------------------------------------------------------------------------
// [SECTION] VIEWPORTS, PLATFORM WINDOWS
//-----------------------------------------------------------------------------
// - GetMainViewport()
// - SetFormViewport() [Internal]
// - UpdateViewportsNewFrame() [Internal]
// (this section is more complete in the 'docking' branch)
//-----------------------------------------------------------------------------

GHUIViewport* GHUI::GetMainViewport()
{
    GHUIContext& g = *GGHUI;
    return g.Viewports[0];
}

void GHUI::SetFormViewport(GHUIForm* form, GHUIViewportP* viewport)
{
    form->Viewport = viewport;
}

// Update viewports and monitor infos
static void GHUI::UpdateViewportsNewFrame()
{
    GHUIContext& g = *GGHUI;
    GH_ASSERT(g.Viewports.Size == 1);

    // Update main viewport with current platform position.
    // FIXME-VIEWPORT: Size is driven by backend/user code for backward-compatibility but we should aim to make this more consistent.
    GHUIViewportP* main_viewport = g.Viewports[0];
    main_viewport->Flags = GHUIViewportFlags_IsPlatformForm | GHUIViewportFlags_OwnedByApp;
    main_viewport->Pos = GHVec2(0.0f, 0.0f);
    main_viewport->Size = g.IO.DisplaySize;

    for (GHUIViewportP* viewport : g.Viewports)
    {
        // Lock down space taken by menu bars and status bars, reset the offset for fucntions like BeginMainMenuBar() to alter them again.
        viewport->WorkOffsetMin = viewport->BuildWorkOffsetMin;
        viewport->WorkOffsetMax = viewport->BuildWorkOffsetMax;
        viewport->BuildWorkOffsetMin = viewport->BuildWorkOffsetMax = GHVec2(0.0f, 0.0f);
        viewport->UpdateWorkRect();
    }
}

//-----------------------------------------------------------------------------
// [SECTION] DOCKING
//-----------------------------------------------------------------------------

// (this section is filled in the 'docking' branch)


//-----------------------------------------------------------------------------
// [SECTION] PLATFORM DEPENDENT HELPERS
//-----------------------------------------------------------------------------

#if defined(_WIN32) && !defined(GHUI_DISABLE_WIN32_FUNCTIONS) && !defined(GHUI_DISABLE_WIN32_DEFAULT_CLIPBOARD_FUNCTIONS)

#ifdef _MSC_VER
#pragma comment(lib, "user32")
#pragma comment(lib, "kernel32")
#endif

// Win32 clipboard implementation
// We use g.ClipboardHandlerData for temporary storage to ensure it is freed on Shutdown()
static const char* GetClipboardTextFn_DefaultImpl(void* user_data_ctx)
{
    GHUIContext& g = *(GHUIContext*)user_data_ctx;
    g.ClipboardHandlerData.clear();
    if (!::OpenClipboard(NULL))
        return NULL;
    HANDLE wbuf_handle = ::GetClipboardData(CF_UNICODETEXT);
    if (wbuf_handle == NULL)
    {
        ::CloseClipboard();
        return NULL;
    }
    if (const WCHAR* wbuf_global = (const WCHAR*)::GlobalLock(wbuf_handle))
    {
        int buf_len = ::WideCharToMultiByte(CP_UTF8, 0, wbuf_global, -1, NULL, 0, NULL, NULL);
        g.ClipboardHandlerData.resize(buf_len);
        ::WideCharToMultiByte(CP_UTF8, 0, wbuf_global, -1, g.ClipboardHandlerData.Data, buf_len, NULL, NULL);
    }
    ::GlobalUnlock(wbuf_handle);
    ::CloseClipboard();
    return g.ClipboardHandlerData.Data;
}

static void SetClipboardTextFn_DefaultImpl(void*, const char* text)
{
    if (!::OpenClipboard(NULL))
        return;
    const int wbuf_length = ::MultiByteToWideChar(CP_UTF8, 0, text, -1, NULL, 0);
    HGLOBAL wbuf_handle = ::GlobalAlloc(GMEM_MOVEABLE, (SIZE_T)wbuf_length * sizeof(WCHAR));
    if (wbuf_handle == NULL)
    {
        ::CloseClipboard();
        return;
    }
    WCHAR* wbuf_global = (WCHAR*)::GlobalLock(wbuf_handle);
    ::MultiByteToWideChar(CP_UTF8, 0, text, -1, wbuf_global, wbuf_length);
    ::GlobalUnlock(wbuf_handle);
    ::EmptyClipboard();
    if (::SetClipboardData(CF_UNICODETEXT, wbuf_handle) == NULL)
        ::GlobalFree(wbuf_handle);
    ::CloseClipboard();
}

#elif defined(__APPLE__) && TARGET_OS_OSX && defined(GHUI_ENABLE_OSX_DEFAULT_CLIPBOARD_FUNCTIONS)

#include <Carbon/Carbon.h>  // Use old API to avoid need for separate .mm file
static PasteboardRef main_clipboard = 0;

// OSX clipboard implementation
// If you enable this you will need to add '-framework ApplicationServices' to your linker command-line!
static void SetClipboardTextFn_DefaultImpl(void*, const char* text)
{
    if (!main_clipboard)
        PasteboardCreate(kPasteboardClipboard, &main_clipboard);
    PasteboardClear(main_clipboard);
    CFDataRef cf_data = CFDataCreate(kCFAllocatorDefault, (const UInt8*)text, strlen(text));
    if (cf_data)
    {
        PasteboardPutItemFlavor(main_clipboard, (PasteboardItemID)1, CFSTR("public.utf8-plain-text"), cf_data, 0);
        CFRelease(cf_data);
    }
}

static const char* GetClipboardTextFn_DefaultImpl(void* user_data_ctx)
{
    GHUIContext& g = *(GHUIContext*)user_data_ctx;
    if (!main_clipboard)
        PasteboardCreate(kPasteboardClipboard, &main_clipboard);
    PasteboardSynchronize(main_clipboard);

    ItemCount item_count = 0;
    PasteboardGetItemCount(main_clipboard, &item_count);
    for (ItemCount i = 0; i < item_count; i++)
    {
        PasteboardItemID item_id = 0;
        PasteboardGetItemIdentifier(main_clipboard, i + 1, &item_id);
        CFArrayRef flavor_type_array = 0;
        PasteboardCopyItemFlavors(main_clipboard, item_id, &flavor_type_array);
        for (CFIndex j = 0, nj = CFArrayGetCount(flavor_type_array); j < nj; j++)
        {
            CFDataRef cf_data;
            if (PasteboardCopyItemFlavorData(main_clipboard, item_id, CFSTR("public.utf8-plain-text"), &cf_data) == noErr)
            {
                g.ClipboardHandlerData.clear();
                int length = (int)CFDataGetLength(cf_data);
                g.ClipboardHandlerData.resize(length + 1);
                CFDataGetBytes(cf_data, CFRangeMake(0, length), (UInt8*)g.ClipboardHandlerData.Data);
                g.ClipboardHandlerData[length] = 0;
                CFRelease(cf_data);
                return g.ClipboardHandlerData.Data;
            }
        }
    }
    return NULL;
}

#else

// Local GHUI-only clipboard implementation, if user hasn't defined better clipboard handlers.
static const char* GetClipboardTextFn_DefaultImpl(void* user_data_ctx)
{
    GHUIContext& g = *(GHUIContext*)user_data_ctx;
    return g.ClipboardHandlerData.empty() ? NULL : g.ClipboardHandlerData.begin();
}

static void SetClipboardTextFn_DefaultImpl(void* user_data_ctx, const char* text)
{
    GHUIContext& g = *(GHUIContext*)user_data_ctx;
    g.ClipboardHandlerData.clear();
    const char* text_end = text + strlen(text);
    g.ClipboardHandlerData.resize((int)(text_end - text) + 1);
    memcpy(&g.ClipboardHandlerData[0], text, (size_t)(text_end - text));
    g.ClipboardHandlerData[(int)(text_end - text)] = 0;
}

#endif

// Win32 API IME support (for Asian languages, etc.)
#if defined(_WIN32) && !defined(GHUI_DISABLE_WIN32_FUNCTIONS) && !defined(GHUI_DISABLE_WIN32_DEFAULT_IME_FUNCTIONS)

#include <imm.h>
#ifdef _MSC_VER
#pragma comment(lib, "imm32")
#endif

static void SetPlatformImeDataFn_DefaultImpl(GHUIViewport* viewport, GHUIPlatformImeData* data)
{
    // Notify OS Input Method Editor of text input position
    HWND hwnd = (HWND)viewport->PlatformHandleRaw;
    if (hwnd == 0)
        return;

    //::ImmAssociateContextEx(hwnd, NULL, data->WantVisible ? IACE_DEFAULT : 0);
    if (HIMC himc = ::ImmGetContext(hwnd))
    {
        COMPOSITIONFORM composition_form = {};
        composition_form.ptCurrentPos.x = (LONG)data->InputPos.x;
        composition_form.ptCurrentPos.y = (LONG)data->InputPos.y;
        composition_form.dwStyle = CFS_FORCE_POSITION;
        ::ImmSetCompositionForm(himc, &composition_form);
        CANDIDATEFORM candidate_form = {};
        candidate_form.dwStyle = CFS_CANDIDATEPOS;
        candidate_form.ptCurrentPos.x = (LONG)data->InputPos.x;
        candidate_form.ptCurrentPos.y = (LONG)data->InputPos.y;
        ::ImmSetCandidateForm(himc, &candidate_form);
        ::ImmReleaseContext(hwnd, himc);
    }
}

#else

static void SetPlatformImeDataFn_DefaultImpl(GHUIViewport*, GHUIPlatformImeData*) {}

#endif

//-----------------------------------------------------------------------------
// [SECTION] METRICS/DEBUGGER WINDOW
//-----------------------------------------------------------------------------
// - RenderViewportThumbnail() [Internal]
// - RenderViewportsThumbnails() [Internal]
// - DebugTextEncoding()
// - MetricsHelpMarker() [Internal]
// - ShowFontAtlas() [Internal]
// - ShowMetricsForm()
// - DebugNodeColumns() [Internal]
// - DebugNodeDrawList() [Internal]
// - DebugNodeDrawCmdShowMeshAndBoundingBox() [Internal]
// - DebugNodeFont() [Internal]
// - DebugNodeFontGlyph() [Internal]
// - DebugNodeStorage() [Internal]
// - DebugNodeTabBar() [Internal]
// - DebugNodeViewport() [Internal]
// - DebugNodeForm() [Internal]
// - DebugNodeFormSettings() [Internal]
// - DebugNodeFormsList() [Internal]
// - DebugNodeFormsListByBeginStackParent() [Internal]
//-----------------------------------------------------------------------------

#ifndef GHUI_DISABLE_DEBUG_TOOLS

void GHUI::DebugRenderViewportThumbnail(GHDrawList* draw_list, GHUIViewportP* viewport, const GHRect& bb)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;

    GHVec2 scale = bb.GetSize() / viewport->Size;
    GHVec2 off = bb.Min - viewport->Pos * scale;
    float alpha_mul = 1.0f;
    form->DrawList->AddRectFilled(bb.Min, bb.Max, GetColorU32(GHUICol_Border, alpha_mul * 0.40f));
    for (GHUIForm* thumb_form : g.Forms)
    {
        if (!thumb_form->WasActive || (thumb_form->Flags & GHUIFormFlags_ChildForm))
            continue;

        GHRect thumb_r = thumb_form->Rect();
        GHRect title_r = thumb_form->TitleBarRect();
        thumb_r = GHRect(GHTrunc(off + thumb_r.Min * scale), GHTrunc(off +  thumb_r.Max * scale));
        title_r = GHRect(GHTrunc(off + title_r.Min * scale), GHTrunc(off +  GHVec2(title_r.Max.x, title_r.Min.y) * scale) + GHVec2(0,5)); // Exaggerate title bar height
        thumb_r.ClipWithFull(bb);
        title_r.ClipWithFull(bb);
        const bool form_is_focused = (g.NavForm && thumb_form->RootFormForTitleBarHighlight == g.NavForm->RootFormForTitleBarHighlight);
        form->DrawList->AddRectFilled(thumb_r.Min, thumb_r.Max, GetColorU32(GHUICol_FormBg, alpha_mul));
        form->DrawList->AddRectFilled(title_r.Min, title_r.Max, GetColorU32(form_is_focused ? GHUICol_TitleBgActive : GHUICol_TitleBg, alpha_mul));
        form->DrawList->AddRect(thumb_r.Min, thumb_r.Max, GetColorU32(GHUICol_Border, alpha_mul));
        form->DrawList->AddText(g.Font, g.FontSize * 1.0f, title_r.Min, GetColorU32(GHUICol_Text, alpha_mul), thumb_form->StrID, FindRenderedTextEnd(thumb_form->StrID));
    }
    draw_list->AddRect(bb.Min, bb.Max, GetColorU32(GHUICol_Border, alpha_mul));
}

static void RenderViewportsThumbnails()
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;

    // We don't display full monitor bounds (we could, but it often looks awkward), instead we display just enough to cover all of our viewports.
    float SCALE = 1.0f / 8.0f;
    GHRect bb_full(FLT_MAX, FLT_MAX, -FLT_MAX, -FLT_MAX);
    for (GHUIViewportP* viewport : g.Viewports)
        bb_full.Add(viewport->GetMainRect());
    GHVec2 p = form->DC.CursorPos;
    GHVec2 off = p - bb_full.Min * SCALE;
    for (GHUIViewportP* viewport : g.Viewports)
    {
        GHRect viewport_draw_bb(off + (viewport->Pos) * SCALE, off + (viewport->Pos + viewport->Size) * SCALE);
        GHUI::DebugRenderViewportThumbnail(form->DrawList, viewport, viewport_draw_bb);
    }
    GHUI::Dummy(bb_full.GetSize() * SCALE);
}

// Draw an arbitrary US keyboard layout to visualize translated keys
void GHUI::DebugRenderKeyboardPreview(GHDrawList* draw_list)
{
    const GHVec2 key_size = GHVec2(35.0f, 35.0f);
    const float  key_rounding = 3.0f;
    const GHVec2 key_face_size = GHVec2(25.0f, 25.0f);
    const GHVec2 key_face_pos = GHVec2(5.0f, 3.0f);
    const float  key_face_rounding = 2.0f;
    const GHVec2 key_label_pos = GHVec2(7.0f, 4.0f);
    const GHVec2 key_step = GHVec2(key_size.x - 1.0f, key_size.y - 1.0f);
    const float  key_row_offset = 9.0f;

    GHVec2 board_min = GetCursorScreenPos();
    GHVec2 board_max = GHVec2(board_min.x + 3 * key_step.x + 2 * key_row_offset + 10.0f, board_min.y + 3 * key_step.y + 10.0f);
    GHVec2 start_pos = GHVec2(board_min.x + 5.0f - key_step.x, board_min.y);

    struct KeyLayoutData { int Row, Col; const char* Label; GHUIKey Key; };
    const KeyLayoutData keys_to_display[] =
    {
        { 0, 0, "", GHUIKey_Tab },      { 0, 1, "Q", GHUIKey_Q }, { 0, 2, "W", GHUIKey_W }, { 0, 3, "E", GHUIKey_E }, { 0, 4, "R", GHUIKey_R },
        { 1, 0, "", GHUIKey_CapsLock }, { 1, 1, "A", GHUIKey_A }, { 1, 2, "S", GHUIKey_S }, { 1, 3, "D", GHUIKey_D }, { 1, 4, "F", GHUIKey_F },
        { 2, 0, "", GHUIKey_LeftShift },{ 2, 1, "Z", GHUIKey_Z }, { 2, 2, "X", GHUIKey_X }, { 2, 3, "C", GHUIKey_C }, { 2, 4, "V", GHUIKey_V }
    };

    // Elements rendered manually via GHDrawList API are not clipped automatically.
    // While not strictly necessary, here IsItemVisible() is used to avoid rendering these shapes when they are out of view.
    Dummy(board_max - board_min);
    if (!IsItemVisible())
        return;
    draw_list->PushClipRect(board_min, board_max, true);
    for (int n = 0; n < GH_ARRAYSIZE(keys_to_display); n++)
    {
        const KeyLayoutData* key_data = &keys_to_display[n];
        GHVec2 key_min = GHVec2(start_pos.x + key_data->Col * key_step.x + key_data->Row * key_row_offset, start_pos.y + key_data->Row * key_step.y);
        GHVec2 key_max = key_min + key_size;
        draw_list->AddRectFilled(key_min, key_max, GH_COL32(204, 204, 204, 255), key_rounding);
        draw_list->AddRect(key_min, key_max, GH_COL32(24, 24, 24, 255), key_rounding);
        GHVec2 face_min = GHVec2(key_min.x + key_face_pos.x, key_min.y + key_face_pos.y);
        GHVec2 face_max = GHVec2(face_min.x + key_face_size.x, face_min.y + key_face_size.y);
        draw_list->AddRect(face_min, face_max, GH_COL32(193, 193, 193, 255), key_face_rounding, GHDrawFlags_None, 2.0f);
        draw_list->AddRectFilled(face_min, face_max, GH_COL32(252, 252, 252, 255), key_face_rounding);
        GHVec2 label_min = GHVec2(key_min.x + key_label_pos.x, key_min.y + key_label_pos.y);
        draw_list->AddText(label_min, GH_COL32(64, 64, 64, 255), key_data->Label);
        if (IsKeyDown(key_data->Key))
            draw_list->AddRectFilled(key_min, key_max, GH_COL32(255, 0, 0, 128), key_rounding);
    }
    draw_list->PopClipRect();
}

// Helper tool to diagnose between text encoding issues and font loading issues. Pass your UTF-8 string and verify that there are correct.
void GHUI::DebugTextEncoding(const char* str)
{
    Text("Text: \"%s\"", str);
    if (!BeginTable("##DebugTextEncoding", 4, GHUITableFlags_Borders | GHUITableFlags_RowBg | GHUITableFlags_SizingFixedFit | GHUITableFlags_Resizable))
        return;
    TableSetupColumn("Offset");
    TableSetupColumn("UTF-8");
    TableSetupColumn("Glyph");
    TableSetupColumn("Codepoint");
    TableHeadersRow();
    for (const char* p = str; *p != 0; )
    {
        unsigned int c;
        const int c_utf8_len = GHTextCharFromUtf8(&c, p, NULL);
        TableNextColumn();
        Text("%d", (int)(p - str));
        TableNextColumn();
        for (int byte_index = 0; byte_index < c_utf8_len; byte_index++)
        {
            if (byte_index > 0)
                SameLine();
            Text("0x%02X", (int)(unsigned char)p[byte_index]);
        }
        TableNextColumn();
        if (GetFont()->FindGlyphNoFallback((GHWchar)c))
            TextUnformatted(p, p + c_utf8_len);
        else
            TextUnformatted((c == GH_UNICODE_CODEPOINT_INVALID) ? "[invalid]" : "[missing]");
        TableNextColumn();
        Text("U+%04X", (int)c);
        p += c_utf8_len;
    }
    EndTable();
}

// Avoid naming collision with ghui_demo.cpp's HelpMarker() for unity builds.
static void MetricsHelpMarker(const char* desc)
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

// [DEBUG] List fonts in a font atlas and display its texture
void GHUI::ShowFontAtlas(GHFontAtlas* atlas)
{
    for (GHFont* font : atlas->Fonts)
    {
        PushID(font);
        DebugNodeFont(font);
        PopID();
    }
    if (TreeNode("Font Atlas", "Font Atlas (%dx%d pixels)", atlas->TexWidth, atlas->TexHeight))
    {
        GHUIContext& g = *GGHUI;
        GHUIMetricsConfig* cfg = &g.DebugMetricsConfig;
        Checkbox("Tint with Text Color", &cfg->ShowAtlasTintedWithTextColor); // Using text color ensure visibility of core atlas data, but will alter custom colored icons
        GHVec4 tint_col = cfg->ShowAtlasTintedWithTextColor ? GetStyleColorVec4(GHUICol_Text) : GHVec4(1.0f, 1.0f, 1.0f, 1.0f);
        GHVec4 border_col = GetStyleColorVec4(GHUICol_Border);
        Image(atlas->TexID, GHVec2((float)atlas->TexWidth, (float)atlas->TexHeight), GHVec2(0.0f, 0.0f), GHVec2(1.0f, 1.0f), tint_col, border_col);
        TreePop();
    }
}

void GHUI::ShowMetricsForm(bool* p_open)
{
    GHUIContext& g = *GGHUI;
    GHUIIO& io = g.IO;
    GHUIMetricsConfig* cfg = &g.DebugMetricsConfig;
    if (cfg->ShowDebugLog)
        ShowDebugLogForm(&cfg->ShowDebugLog);
    if (cfg->ShowIDStackTool)
        ShowIDStackToolForm(&cfg->ShowIDStackTool);

    if (!Begin("GHUI Metrics/Debugger", p_open) || GetCurrentForm()->BeginCount > 1)
    {
        End();
        return;
    }

    // Basic info
    Text("GHUI %s", GetVersion());
    Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / io.Framerate, io.Framerate);
    Text("%d vertices, %d indices (%d triangles)", io.MetricsRenderVertices, io.MetricsRenderIndices, io.MetricsRenderIndices / 3);
    Text("%d visible forms, %d current allocations", io.MetricsRenderForms, g.DebugAllocInfo.TotalAllocCount - g.DebugAllocInfo.TotalFreeCount);
    //SameLine(); if (SmallButton("GC")) { g.GcCompactAll = true; }

    Separator();

    // Debugging enums
    enum { WRT_OuterRect, WRT_OuterRectClipped, WRT_InnerRect, WRT_InnerClipRect, WRT_WorkRect, WRT_Content, WRT_ContentIdeal, WRT_ContentRegionRect, WRT_Count }; // Forms Rect Type
    const char* wrt_rects_names[WRT_Count] = { "OuterRect", "OuterRectClipped", "InnerRect", "InnerClipRect", "WorkRect", "Content", "ContentIdeal", "ContentRegionRect" };
    enum { TRT_OuterRect, TRT_InnerRect, TRT_WorkRect, TRT_HostClipRect, TRT_InnerClipRect, TRT_BackgroundClipRect, TRT_ColumnsRect, TRT_ColumnsWorkRect, TRT_ColumnsClipRect, TRT_ColumnsContentHeadersUsed, TRT_ColumnsContentHeadersIdeal, TRT_ColumnsContentFrozen, TRT_ColumnsContentUnfrozen, TRT_Count }; // Tables Rect Type
    const char* trt_rects_names[TRT_Count] = { "OuterRect", "InnerRect", "WorkRect", "HostClipRect", "InnerClipRect", "BackgroundClipRect", "ColumnsRect", "ColumnsWorkRect", "ColumnsClipRect", "ColumnsContentHeadersUsed", "ColumnsContentHeadersIdeal", "ColumnsContentFrozen", "ColumnsContentUnfrozen" };
    if (cfg->ShowFormsRectsType < 0)
        cfg->ShowFormsRectsType = WRT_WorkRect;
    if (cfg->ShowTablesRectsType < 0)
        cfg->ShowTablesRectsType = TRT_WorkRect;

    struct Funcs
    {
        static GHRect GetTableRect(GHUITable* table, int rect_type, int n)
        {
            GHUITableInstanceData* table_instance = TableGetInstanceData(table, table->InstanceCurrent); // Always using last submitted instance
            if (rect_type == TRT_OuterRect)                     { return table->OuterRect; }
            else if (rect_type == TRT_InnerRect)                { return table->InnerRect; }
            else if (rect_type == TRT_WorkRect)                 { return table->WorkRect; }
            else if (rect_type == TRT_HostClipRect)             { return table->HostClipRect; }
            else if (rect_type == TRT_InnerClipRect)            { return table->InnerClipRect; }
            else if (rect_type == TRT_BackgroundClipRect)       { return table->BgClipRect; }
            else if (rect_type == TRT_ColumnsRect)              { GHUITableColumn* c = &table->Columns[n]; return GHRect(c->MinX, table->InnerClipRect.Min.y, c->MaxX, table->InnerClipRect.Min.y + table_instance->LastOuterHeight); }
            else if (rect_type == TRT_ColumnsWorkRect)          { GHUITableColumn* c = &table->Columns[n]; return GHRect(c->WorkMinX, table->WorkRect.Min.y, c->WorkMaxX, table->WorkRect.Max.y); }
            else if (rect_type == TRT_ColumnsClipRect)          { GHUITableColumn* c = &table->Columns[n]; return c->ClipRect; }
            else if (rect_type == TRT_ColumnsContentHeadersUsed){ GHUITableColumn* c = &table->Columns[n]; return GHRect(c->WorkMinX, table->InnerClipRect.Min.y, c->ContentMaxXHeadersUsed, table->InnerClipRect.Min.y + table_instance->LastTopHeadersRowHeight); } // Note: y1/y2 not always accurate
            else if (rect_type == TRT_ColumnsContentHeadersIdeal){GHUITableColumn* c = &table->Columns[n]; return GHRect(c->WorkMinX, table->InnerClipRect.Min.y, c->ContentMaxXHeadersIdeal, table->InnerClipRect.Min.y + table_instance->LastTopHeadersRowHeight); }
            else if (rect_type == TRT_ColumnsContentFrozen)     { GHUITableColumn* c = &table->Columns[n]; return GHRect(c->WorkMinX, table->InnerClipRect.Min.y, c->ContentMaxXFrozen, table->InnerClipRect.Min.y + table_instance->LastFrozenHeight); }
            else if (rect_type == TRT_ColumnsContentUnfrozen)   { GHUITableColumn* c = &table->Columns[n]; return GHRect(c->WorkMinX, table->InnerClipRect.Min.y + table_instance->LastFrozenHeight, c->ContentMaxXUnfrozen, table->InnerClipRect.Max.y); }
            GH_ASSERT(0);
            return GHRect();
        }

        static GHRect GetFormRect(GHUIForm* form, int rect_type)
        {
            if (rect_type == WRT_OuterRect)                 { return form->Rect(); }
            else if (rect_type == WRT_OuterRectClipped)     { return form->OuterRectClipped; }
            else if (rect_type == WRT_InnerRect)            { return form->InnerRect; }
            else if (rect_type == WRT_InnerClipRect)        { return form->InnerClipRect; }
            else if (rect_type == WRT_WorkRect)             { return form->WorkRect; }
            else if (rect_type == WRT_Content)              { GHVec2 min = form->InnerRect.Min - form->Scroll + form->FormPadding; return GHRect(min, min + form->ContentSize); }
            else if (rect_type == WRT_ContentIdeal)         { GHVec2 min = form->InnerRect.Min - form->Scroll + form->FormPadding; return GHRect(min, min + form->ContentSizeIdeal); }
            else if (rect_type == WRT_ContentRegionRect)    { return form->ContentRegionRect; }
            GH_ASSERT(0);
            return GHRect();
        }
    };

    // Tools
    if (TreeNode("Tools"))
    {
        bool show_encoding_viewer = TreeNode("UTF-8 Encoding viewer");
        SameLine();
        MetricsHelpMarker("You can also call GHUI::DebugTextEncoding() from your code with a given string to test that your UTF-8 encoding settings are correct.");
        if (show_encoding_viewer)
        {
            static char buf[100] = "";
            SetNextItemWidth(-FLT_MIN);
            InputText("##Text", buf, GH_ARRAYSIZE(buf));
            if (buf[0] != 0)
                DebugTextEncoding(buf);
            TreePop();
        }

        // The Item Picker tool is super useful to visually select an item and break into the call-stack of where it was submitted.
        if (Checkbox("Show Item Picker", &g.DebugItemPickerActive) && g.DebugItemPickerActive)
            DebugStartItemPicker();
        SameLine();
        MetricsHelpMarker("Will call the GH_DEBUG_BREAK() macro to break in debugger.\nWarning: If you don't have a debugger attached, this will probably crash.");

        Checkbox("Show Debug Log", &cfg->ShowDebugLog);
        SameLine();
        MetricsHelpMarker("You can also call GHUI::ShowDebugLogForm() from your code.");

        Checkbox("Show ID Stack Tool", &cfg->ShowIDStackTool);
        SameLine();
        MetricsHelpMarker("You can also call GHUI::ShowIDStackToolForm() from your code.");

        Checkbox("Show forms begin order", &cfg->ShowFormsBeginOrder);
        Checkbox("Show forms rectangles", &cfg->ShowFormsRects);
        SameLine();
        SetNextItemWidth(GetFontSize() * 12);
        cfg->ShowFormsRects |= Combo("##show_forms_rect_type", &cfg->ShowFormsRectsType, wrt_rects_names, WRT_Count, WRT_Count);
        if (cfg->ShowFormsRects && g.NavForm != NULL)
        {
            BulletText("'%s':", g.NavForm->StrID);
            Indent();
            for (int rect_n = 0; rect_n < WRT_Count; rect_n++)
            {
                GHRect r = Funcs::GetFormRect(g.NavForm, rect_n);
                Text("(%6.1f,%6.1f) (%6.1f,%6.1f) Size (%6.1f,%6.1f) %s", r.Min.x, r.Min.y, r.Max.x, r.Max.y, r.GetWidth(), r.GetHeight(), wrt_rects_names[rect_n]);
            }
            Unindent();
        }

        Checkbox("Show tables rectangles", &cfg->ShowTablesRects);
        SameLine();
        SetNextItemWidth(GetFontSize() * 12);
        cfg->ShowTablesRects |= Combo("##show_table_rects_type", &cfg->ShowTablesRectsType, trt_rects_names, TRT_Count, TRT_Count);
        if (cfg->ShowTablesRects && g.NavForm != NULL)
        {
            for (int table_n = 0; table_n < g.Tables.GetMapSize(); table_n++)
            {
                GHUITable* table = g.Tables.TryGetMapData(table_n);
                if (table == NULL || table->LastFrameActive < g.FrameCount - 1 || (table->OuterForm != g.NavForm && table->InnerForm != g.NavForm))
                    continue;

                BulletText("Table 0x%08X (%d columns, in '%s')", table->ID, table->ColumnsCount, table->OuterForm->StrID);
                if (IsItemHovered())
                    GetForegroundDrawList()->AddRect(table->OuterRect.Min - GHVec2(1, 1), table->OuterRect.Max + GHVec2(1, 1), GH_COL32(255, 255, 0, 255), 0.0f, 0, 2.0f);
                Indent();
                char buf[128];
                for (int rect_n = 0; rect_n < TRT_Count; rect_n++)
                {
                    if (rect_n >= TRT_ColumnsRect)
                    {
                        if (rect_n != TRT_ColumnsRect && rect_n != TRT_ColumnsClipRect)
                            continue;
                        for (int column_n = 0; column_n < table->ColumnsCount; column_n++)
                        {
                            GHRect r = Funcs::GetTableRect(table, rect_n, column_n);
                            GHFormatString(buf, GH_ARRAYSIZE(buf), "(%6.1f,%6.1f) (%6.1f,%6.1f) Size (%6.1f,%6.1f) Col %d %s", r.Min.x, r.Min.y, r.Max.x, r.Max.y, r.GetWidth(), r.GetHeight(), column_n, trt_rects_names[rect_n]);
                            Selectable(buf);
                            if (IsItemHovered())
                                GetForegroundDrawList()->AddRect(r.Min - GHVec2(1, 1), r.Max + GHVec2(1, 1), GH_COL32(255, 255, 0, 255), 0.0f, 0, 2.0f);
                        }
                    }
                    else
                    {
                        GHRect r = Funcs::GetTableRect(table, rect_n, -1);
                        GHFormatString(buf, GH_ARRAYSIZE(buf), "(%6.1f,%6.1f) (%6.1f,%6.1f) Size (%6.1f,%6.1f) %s", r.Min.x, r.Min.y, r.Max.x, r.Max.y, r.GetWidth(), r.GetHeight(), trt_rects_names[rect_n]);
                        Selectable(buf);
                        if (IsItemHovered())
                            GetForegroundDrawList()->AddRect(r.Min - GHVec2(1, 1), r.Max + GHVec2(1, 1), GH_COL32(255, 255, 0, 255), 0.0f, 0, 2.0f);
                    }
                }
                Unindent();
            }
        }
        Checkbox("Show groups rectangles", &g.DebugShowGroupRects); // Storing in context as this is used by group code and prefers to be in hot-data

        Checkbox("Debug Begin/BeginChild return value", &io.ConfigDebugBeginReturnValueLoop);
        SameLine();
        MetricsHelpMarker("Some calls to Begin()/BeginChild() will return false.\n\nWill cycle through form depths then repeat. Forms should be flickering while running.");

        TreePop();
    }

    // Forms
    if (TreeNode("Forms", "Forms (%d)", g.Forms.Size))
    {
        //SetNextItemOpen(true, GHUICond_Once);
        DebugNodeFormsList(&g.Forms, "By display order");
        DebugNodeFormsList(&g.FormsFocusOrder, "By focus order (root forms)");
        if (TreeNode("By submission order (begin stack)"))
        {
            // Here we display forms in their submitted order/hierarchy, however note that the Begin stack doesn't constitute a Parent<>Child relationship!
            GHVector<GHUIForm*>& temp_buffer = g.FormsTempSortBuffer;
            temp_buffer.resize(0);
            for (GHUIForm* form : g.Forms)
                if (form->LastFrameActive + 1 >= g.FrameCount)
                    temp_buffer.push_back(form);
            struct Func { static int GHUI_CDECL FormComparerByBeginOrder(const void* lhs, const void* rhs) { return ((int)(*(const GHUIForm* const *)lhs)->BeginOrderWithinContext - (*(const GHUIForm* const*)rhs)->BeginOrderWithinContext); } };
            GHQsort(temp_buffer.Data, (size_t)temp_buffer.Size, sizeof(GHUIForm*), Func::FormComparerByBeginOrder);
            DebugNodeFormsListByBeginStackParent(temp_buffer.Data, temp_buffer.Size, NULL);
            TreePop();
        }

        TreePop();
    }

    // DrawLists
    int drawlist_count = 0;
    for (GHUIViewportP* viewport : g.Viewports)
        drawlist_count += viewport->DrawDataP.CmdLists.Size;
    if (TreeNode("DrawLists", "DrawLists (%d)", drawlist_count))
    {
        Checkbox("Show GHDrawCmd mesh when hovering", &cfg->ShowDrawCmdMesh);
        Checkbox("Show GHDrawCmd bounding boxes when hovering", &cfg->ShowDrawCmdBoundingBoxes);
        for (GHUIViewportP* viewport : g.Viewports)
            for (GHDrawList* draw_list : viewport->DrawDataP.CmdLists)
                DebugNodeDrawList(NULL, viewport, draw_list, "DrawList");
        TreePop();
    }

    // Viewports
    if (TreeNode("Viewports", "Viewports (%d)", g.Viewports.Size))
    {
        Indent(GetTreeNodeToLabelSpacing());
        RenderViewportsThumbnails();
        Unindent(GetTreeNodeToLabelSpacing());
        for (GHUIViewportP* viewport : g.Viewports)
            DebugNodeViewport(viewport);
        TreePop();
    }

    // Details for Popups
    if (TreeNode("Popups", "Popups (%d)", g.OpenPopupStack.Size))
    {
        for (const GHUIPopupData& popup_data : g.OpenPopupStack)
        {
            // As it's difficult to interact with tree nodes while popups are open, we display everything inline.
            GHUIForm* form = popup_data.Form;
            BulletText("PopupID: %08x, Form: '%s' (%s%s), BackupNavForm '%s', ParentForm '%s'",
                popup_data.PopupId, form ? form->StrID : "NULL", form && (form->Flags & GHUIFormFlags_ChildForm) ? "Child;" : "", form && (form->Flags & GHUIFormFlags_ChildMenu) ? "Menu;" : "",
                popup_data.BackupNavForm ? popup_data.BackupNavForm->StrID : "NULL", form && form->ParentForm ? form->ParentForm->StrID : "NULL");
        }
        TreePop();
    }

    // Details for TabBars
    if (TreeNode("TabBars", "Tab Bars (%d)", g.TabBars.GetAliveCount()))
    {
        for (int n = 0; n < g.TabBars.GetMapSize(); n++)
            if (GHUITabBar* tab_bar = g.TabBars.TryGetMapData(n))
            {
                PushID(tab_bar);
                DebugNodeTabBar(tab_bar, "TabBar");
                PopID();
            }
        TreePop();
    }

    // Details for Tables
    if (TreeNode("Tables", "Tables (%d)", g.Tables.GetAliveCount()))
    {
        for (int n = 0; n < g.Tables.GetMapSize(); n++)
            if (GHUITable* table = g.Tables.TryGetMapData(n))
                DebugNodeTable(table);
        TreePop();
    }

    // Details for Fonts
    GHFontAtlas* atlas = g.IO.Fonts;
    if (TreeNode("Fonts", "Fonts (%d)", atlas->Fonts.Size))
    {
        ShowFontAtlas(atlas);
        TreePop();
    }

    // Details for InputText
    if (TreeNode("InputText"))
    {
        DebugNodeInputTextState(&g.InputTextState);
        TreePop();
    }

    // Details for TypingSelect
    if (TreeNode("TypingSelect", "TypingSelect (%d)", g.TypingSelectState.SearchBuffer[0] != 0 ? 1 : 0))
    {
        DebugNodeTypingSelectState(&g.TypingSelectState);
        TreePop();
    }

    // Details for Docking
#ifdef GHUI_HAS_DOCK
    if (TreeNode("Docking"))
    {
        TreePop();
    }
#endif // #ifdef GHUI_HAS_DOCK

    // Settings
    if (TreeNode("Settings"))
    {
        if (SmallButton("Clear"))
            ClearIniSettings();
        SameLine();
        if (SmallButton("Save to memory"))
            SaveIniSettingsToMemory();
        SameLine();
        if (SmallButton("Save to disk"))
            SaveIniSettingsToDisk(g.IO.IniFilename);
        SameLine();
        if (g.IO.IniFilename)
            Text("\"%s\"", g.IO.IniFilename);
        else
            TextUnformatted("<NULL>");
        Checkbox("io.ConfigDebugIniSettings", &io.ConfigDebugIniSettings);
        Text("SettingsDirtyTimer %.2f", g.SettingsDirtyTimer);
        if (TreeNode("SettingsHandlers", "Settings handlers: (%d)", g.SettingsHandlers.Size))
        {
            for (GHUISettingsHandler& handler : g.SettingsHandlers)
                BulletText("\"%s\"", handler.TypeName);
            TreePop();
        }
        if (TreeNode("SettingsForms", "Settings packed data: Forms: %d bytes", g.SettingsForms.size()))
        {
            for (GHUIFormSettings* settings = g.SettingsForms.begin(); settings != NULL; settings = g.SettingsForms.next_chunk(settings))
                DebugNodeFormSettings(settings);
            TreePop();
        }

        if (TreeNode("SettingsTables", "Settings packed data: Tables: %d bytes", g.SettingsTables.size()))
        {
            for (GHUITableSettings* settings = g.SettingsTables.begin(); settings != NULL; settings = g.SettingsTables.next_chunk(settings))
                DebugNodeTableSettings(settings);
            TreePop();
        }

#ifdef GHUI_HAS_DOCK
#endif // #ifdef GHUI_HAS_DOCK

        if (TreeNode("SettingsIniData", "Settings unpacked data (.ini): %d bytes", g.SettingsIniData.size()))
        {
            InputTextMultiline("##Ini", (char*)(void*)g.SettingsIniData.c_str(), g.SettingsIniData.Buf.Size, GHVec2(-FLT_MIN, GetTextLineHeight() * 20), GHUIInputTextFlags_ReadOnly);
            TreePop();
        }
        TreePop();
    }

    // Settings
    if (TreeNode("Memory allocations"))
    {
        GHUIDebugAllocInfo* info = &g.DebugAllocInfo;
        Text("%d current allocations", info->TotalAllocCount - info->TotalFreeCount);
        Text("Recent frames with allocations:");
        int buf_size = GH_ARRAYSIZE(info->LastEntriesBuf);
        for (int n = buf_size - 1; n >= 0; n--)
        {
            GHUIDebugAllocEntry* entry = &info->LastEntriesBuf[(info->LastEntriesIdx - n + buf_size) % buf_size];
            BulletText("Frame %06d: %+3d ( %2d malloc, %2d free )%s", entry->FrameCount, entry->AllocCount - entry->FreeCount, entry->AllocCount, entry->FreeCount, (n == 0) ? " (most recent)" : "");
        }
        TreePop();
    }

    if (TreeNode("Inputs"))
    {
        Text("KEYBOARD/GAMEPAD/MOUSE KEYS");
        {
            // We iterate both legacy native range and named GHUIKey ranges, which is a little odd but this allows displaying the data for old/new backends.
            // User code should never have to go through such hoops! You can generally iterate between GHUIKey_NamedKey_BEGIN and GHUIKey_NamedKey_END.
            Indent();
#ifdef GHUI_DISABLE_OBSOLETE_KEYIO
            struct funcs { static bool IsLegacyNativeDupe(GHUIKey) { return false; } };
#else
            struct funcs { static bool IsLegacyNativeDupe(GHUIKey key) { return key < 512 && GetIO().KeyMap[key] != -1; } }; // Hide Native<>GHUIKey duplicates when both exists in the array
            //Text("Legacy raw:");      for (GHUIKey key = GHUIKey_KeysData_OFFSET; key < GHUIKey_COUNT; key++) { if (io.KeysDown[key]) { SameLine(); Text("\"%s\" %d", GetKeyName(key), key); } }
#endif
            Text("Keys down:");         for (GHUIKey key = GHUIKey_KeysData_OFFSET; key < GHUIKey_COUNT; key = (GHUIKey)(key + 1)) { if (funcs::IsLegacyNativeDupe(key) || !IsKeyDown(key)) continue;     SameLine(); Text(IsNamedKey(key) ? "\"%s\"" : "\"%s\" %d", GetKeyName(key), key); SameLine(); Text("(%.02f)", GetKeyData(key)->DownDuration); }
            Text("Keys pressed:");      for (GHUIKey key = GHUIKey_KeysData_OFFSET; key < GHUIKey_COUNT; key = (GHUIKey)(key + 1)) { if (funcs::IsLegacyNativeDupe(key) || !IsKeyPressed(key)) continue;  SameLine(); Text(IsNamedKey(key) ? "\"%s\"" : "\"%s\" %d", GetKeyName(key), key); }
            Text("Keys released:");     for (GHUIKey key = GHUIKey_KeysData_OFFSET; key < GHUIKey_COUNT; key = (GHUIKey)(key + 1)) { if (funcs::IsLegacyNativeDupe(key) || !IsKeyReleased(key)) continue; SameLine(); Text(IsNamedKey(key) ? "\"%s\"" : "\"%s\" %d", GetKeyName(key), key); }
            Text("Keys mods: %s%s%s%s", io.KeyCtrl ? "CTRL " : "", io.KeyShift ? "SHIFT " : "", io.KeyAlt ? "ALT " : "", io.KeySuper ? "SUPER " : "");
            Text("Chars queue:");       for (int i = 0; i < io.InputQueueCharacters.Size; i++) { GHWchar c = io.InputQueueCharacters[i]; SameLine(); Text("\'%c\' (0x%04X)", (c > ' ' && c <= 255) ? (char)c : '?', c); } // FIXME: We should convert 'c' to UTF-8 here but the functions are not public.
            DebugRenderKeyboardPreview(GetFormDrawList());
            Unindent();
        }

        Text("MOUSE STATE");
        {
            Indent();
            if (IsMousePosValid())
                Text("Mouse pos: (%g, %g)", io.MousePos.x, io.MousePos.y);
            else
                Text("Mouse pos: <INVALID>");
            Text("Mouse delta: (%g, %g)", io.MouseDelta.x, io.MouseDelta.y);
            int count = GH_ARRAYSIZE(io.MouseDown);
            Text("Mouse down:");     for (int i = 0; i < count; i++) if (IsMouseDown(i)) { SameLine(); Text("b%d (%.02f secs)", i, io.MouseDownDuration[i]); }
            Text("Mouse clicked:");  for (int i = 0; i < count; i++) if (IsMouseClicked(i)) { SameLine(); Text("b%d (%d)", i, io.MouseClickedCount[i]); }
            Text("Mouse released:"); for (int i = 0; i < count; i++) if (IsMouseReleased(i)) { SameLine(); Text("b%d", i); }
            Text("Mouse wheel: %.1f", io.MouseWheel);
            Text("MouseStationaryTimer: %.2f", g.MouseStationaryTimer);
            Text("Mouse source: %s", GetMouseSourceName(io.MouseSource));
            Text("Pen Pressure: %.1f", io.PenPressure); // Note: currently unused
            Unindent();
        }

        Text("MOUSE WHEELING");
        {
            Indent();
            Text("WheelingForm: '%s'", g.WheelingForm ? g.WheelingForm->StrID : "NULL");
            Text("WheelingFormReleaseTimer: %.2f", g.WheelingFormReleaseTimer);
            Text("WheelingAxisAvg[] = { %.3f, %.3f }, Main Axis: %s", g.WheelingAxisAvg.x, g.WheelingAxisAvg.y, (g.WheelingAxisAvg.x > g.WheelingAxisAvg.y) ? "X" : (g.WheelingAxisAvg.x < g.WheelingAxisAvg.y) ? "Y" : "<none>");
            Unindent();
        }

        Text("KEY OWNERS");
        {
            Indent();
            if (BeginChild("##owners", GHVec2(-FLT_MIN, GetTextLineHeightWithSpacing() * 6), GHUIChildFlags_FrameStyle | GHUIChildFlags_ResizeY, GHUIFormFlags_NoSavedSettings))
                for (GHUIKey key = GHUIKey_NamedKey_BEGIN; key < GHUIKey_NamedKey_END; key = (GHUIKey)(key + 1))
                {
                    GHUIKeyOwnerData* owner_data = GetKeyOwnerData(&g, key);
                    if (owner_data->OwnerCurr == GHUIKeyOwner_None)
                        continue;
                    Text("%s: 0x%08X%s", GetKeyName(key), owner_data->OwnerCurr,
                        owner_data->LockUntilRelease ? " LockUntilRelease" : owner_data->LockThisFrame ? " LockThisFrame" : "");
                    DebugLocateItemOnHover(owner_data->OwnerCurr);
                }
            EndChild();
            Unindent();
        }
        Text("SHORTCUT ROUTING");
        {
            Indent();
            if (BeginChild("##routes", GHVec2(-FLT_MIN, GetTextLineHeightWithSpacing() * 6), GHUIChildFlags_FrameStyle | GHUIChildFlags_ResizeY, GHUIFormFlags_NoSavedSettings))
                for (GHUIKey key = GHUIKey_NamedKey_BEGIN; key < GHUIKey_NamedKey_END; key = (GHUIKey)(key + 1))
                {
                    GHUIKeyRoutingTable* rt = &g.KeysRoutingTable;
                    for (GHUIKeyRoutingIndex idx = rt->Index[key - GHUIKey_NamedKey_BEGIN]; idx != -1; )
                    {
                        char key_chord_name[64];
                        GHUIKeyRoutingData* routing_data = &rt->Entries[idx];
                        GetKeyChordName(key | routing_data->Mods, key_chord_name, GH_ARRAYSIZE(key_chord_name));
                        Text("%s: 0x%08X", key_chord_name, routing_data->RoutingCurr);
                        DebugLocateItemOnHover(routing_data->RoutingCurr);
                        idx = routing_data->NextEntryIndex;
                    }
                }
            EndChild();
            Text("(ActiveIdUsing: AllKeyboardKeys: %d, NavDirMask: 0x%X)", g.ActiveIdUsingAllKeyboardKeys, g.ActiveIdUsingNavDirMask);
            Unindent();
        }
        TreePop();
    }

    if (TreeNode("Internal state"))
    {
        Text("WINDOWING");
        Indent();
        Text("HoveredForm: '%s'", g.HoveredForm ? g.HoveredForm->StrID : "NULL");
        Text("HoveredForm->Root: '%s'", g.HoveredForm ? g.HoveredForm->RootForm->StrID : "NULL");
        Text("HoveredFormUnderMovingForm: '%s'", g.HoveredFormUnderMovingForm ? g.HoveredFormUnderMovingForm->StrID : "NULL");
        Text("MovingForm: '%s'", g.MovingForm ? g.MovingForm->StrID : "NULL");
        Unindent();

        Text("ITEMS");
        Indent();
        Text("ActiveId: 0x%08X/0x%08X (%.2f sec), AllowOverlap: %d, Source: %s", g.ActiveId, g.ActiveIdPreviousFrame, g.ActiveIdTimer, g.ActiveIdAllowOverlap, GetInputSourceName(g.ActiveIdSource));
        DebugLocateItemOnHover(g.ActiveId);
        Text("ActiveIdForm: '%s'", g.ActiveIdForm ? g.ActiveIdForm->StrID : "NULL");
        Text("ActiveIdUsing: AllKeyboardKeys: %d, NavDirMask: %X", g.ActiveIdUsingAllKeyboardKeys, g.ActiveIdUsingNavDirMask);
        Text("HoveredId: 0x%08X (%.2f sec), AllowOverlap: %d", g.HoveredIdPreviousFrame, g.HoveredIdTimer, g.HoveredIdAllowOverlap); // Not displaying g.HoveredId as it is update mid-frame
        Text("HoverItemDelayId: 0x%08X, Timer: %.2f, ClearTimer: %.2f", g.HoverItemDelayId, g.HoverItemDelayTimer, g.HoverItemDelayClearTimer);
        Text("DragDrop: %d, SourceId = 0x%08X, Payload \"%s\" (%d bytes)", g.DragDropActive, g.DragDropPayload.SourceId, g.DragDropPayload.DataType, g.DragDropPayload.DataSize);
        DebugLocateItemOnHover(g.DragDropPayload.SourceId);
        Unindent();

        Text("NAV,FOCUS");
        Indent();
        Text("NavForm: '%s'", g.NavForm ? g.NavForm->StrID : "NULL");
        Text("NavId: 0x%08X, NavLayer: %d", g.NavId, g.NavLayer);
        DebugLocateItemOnHover(g.NavId);
        Text("NavInputSource: %s", GetInputSourceName(g.NavInputSource));
        Text("NavLastValidSelectionUserData = %" GH_PRId64 " (0x%" GH_PRIX64 ")", g.NavLastValidSelectionUserData, g.NavLastValidSelectionUserData);
        Text("NavActive: %d, NavVisible: %d", g.IO.NavActive, g.IO.NavVisible);
        Text("NavActivateId/DownId/PressedId: %08X/%08X/%08X", g.NavActivateId, g.NavActivateDownId, g.NavActivatePressedId);
        Text("NavActivateFlags: %04X", g.NavActivateFlags);
        Text("NavDisableHighlight: %d, NavDisableMouseHover: %d", g.NavDisableHighlight, g.NavDisableMouseHover);
        Text("NavFocusScopeId = 0x%08X", g.NavFocusScopeId);
        Text("NavFormingTarget: '%s'", g.NavFormingTarget ? g.NavFormingTarget->StrID : "NULL");
        Unindent();

        TreePop();
    }

    // Overlay: Display forms Rectangles and Begin Order
    if (cfg->ShowFormsRects || cfg->ShowFormsBeginOrder)
    {
        for (GHUIForm* form : g.Forms)
        {
            if (!form->WasActive)
                continue;
            GHDrawList* draw_list = GetForegroundDrawList(form);
            if (cfg->ShowFormsRects)
            {
                GHRect r = Funcs::GetFormRect(form, cfg->ShowFormsRectsType);
                draw_list->AddRect(r.Min, r.Max, GH_COL32(255, 0, 128, 255));
            }
            if (cfg->ShowFormsBeginOrder && !(form->Flags & GHUIFormFlags_ChildForm))
            {
                char buf[32];
                GHFormatString(buf, GH_ARRAYSIZE(buf), "%d", form->BeginOrderWithinContext);
                float font_size = GetFontSize();
                draw_list->AddRectFilled(form->Pos, form->Pos + GHVec2(font_size, font_size), GH_COL32(200, 100, 100, 255));
                draw_list->AddText(form->Pos, GH_COL32(255, 255, 255, 255), buf);
            }
        }
    }

    // Overlay: Display Tables Rectangles
    if (cfg->ShowTablesRects)
    {
        for (int table_n = 0; table_n < g.Tables.GetMapSize(); table_n++)
        {
            GHUITable* table = g.Tables.TryGetMapData(table_n);
            if (table == NULL || table->LastFrameActive < g.FrameCount - 1)
                continue;
            GHDrawList* draw_list = GetForegroundDrawList(table->OuterForm);
            if (cfg->ShowTablesRectsType >= TRT_ColumnsRect)
            {
                for (int column_n = 0; column_n < table->ColumnsCount; column_n++)
                {
                    GHRect r = Funcs::GetTableRect(table, cfg->ShowTablesRectsType, column_n);
                    GHU32 col = (table->HoveredColumnBody == column_n) ? GH_COL32(255, 255, 128, 255) : GH_COL32(255, 0, 128, 255);
                    float thickness = (table->HoveredColumnBody == column_n) ? 3.0f : 1.0f;
                    draw_list->AddRect(r.Min, r.Max, col, 0.0f, 0, thickness);
                }
            }
            else
            {
                GHRect r = Funcs::GetTableRect(table, cfg->ShowTablesRectsType, -1);
                draw_list->AddRect(r.Min, r.Max, GH_COL32(255, 0, 128, 255));
            }
        }
    }

#ifdef GHUI_HAS_DOCK
    // Overlay: Display Docking info
    if (show_docking_nodes && g.IO.KeyCtrl)
    {
    }
#endif // #ifdef GHUI_HAS_DOCK

    End();
}

// [DEBUG] Display contents of Columns
void GHUI::DebugNodeColumns(GHUIOldColumns* columns)
{
    if (!TreeNode((void*)(uintptr_t)columns->ID, "Columns Id: 0x%08X, Count: %d, Flags: 0x%04X", columns->ID, columns->Count, columns->Flags))
        return;
    BulletText("Width: %.1f (MinX: %.1f, MaxX: %.1f)", columns->OffMaxX - columns->OffMinX, columns->OffMinX, columns->OffMaxX);
    for (GHUIOldColumnData& column : columns->Columns)
        BulletText("Column %02d: OffsetNorm %.3f (= %.1f px)", (int)columns->Columns.index_from_ptr(&column), column.OffsetNorm, GetColumnOffsetFromNorm(columns, column.OffsetNorm));
    TreePop();
}

// [DEBUG] Display contents of GHDrawList
void GHUI::DebugNodeDrawList(GHUIForm* form, GHUIViewportP* viewport, const GHDrawList* draw_list, const char* label)
{
    GHUIContext& g = *GGHUI;
    GH_UNUSED(viewport); // Used in docking branch
    GHUIMetricsConfig* cfg = &g.DebugMetricsConfig;
    int cmd_count = draw_list->CmdBuffer.Size;
    if (cmd_count > 0 && draw_list->CmdBuffer.back().ElemCount == 0 && draw_list->CmdBuffer.back().UserCallback == NULL)
        cmd_count--;
    bool node_open = TreeNode(draw_list, "%s: '%s' %d vtx, %d indices, %d cmds", label, draw_list->_OwnerName ? draw_list->_OwnerName : "", draw_list->VtxBuffer.Size, draw_list->IdxBuffer.Size, cmd_count);
    if (draw_list == GetFormDrawList())
    {
        SameLine();
        TextColored(GHVec4(1.0f, 0.4f, 0.4f, 1.0f), "CURRENTLY APPENDING"); // Can't display stats for active draw list! (we don't have the data double-buffered)
        if (node_open)
            TreePop();
        return;
    }

    GHDrawList* fg_draw_list = GetForegroundDrawList(form); // Render additional visuals into the top-most draw list
    if (form && IsItemHovered() && fg_draw_list)
        fg_draw_list->AddRect(form->Pos, form->Pos + form->Size, GH_COL32(255, 255, 0, 255));
    if (!node_open)
        return;

    if (form && !form->WasActive)
        TextDisabled("Warning: owning Form is inactive. This DrawList is not being rendered!");

    for (const GHDrawCmd* pcmd = draw_list->CmdBuffer.Data; pcmd < draw_list->CmdBuffer.Data + cmd_count; pcmd++)
    {
        if (pcmd->UserCallback)
        {
            BulletText("Callback %p, user_data %p", pcmd->UserCallback, pcmd->UserCallbackData);
            continue;
        }

        char buf[300];
        GHFormatString(buf, GH_ARRAYSIZE(buf), "DrawCmd:%5d tris, Tex 0x%p, ClipRect (%4.0f,%4.0f)-(%4.0f,%4.0f)",
            pcmd->ElemCount / 3, (void*)(intptr_t)pcmd->TextureId,
            pcmd->ClipRect.x, pcmd->ClipRect.y, pcmd->ClipRect.z, pcmd->ClipRect.w);
        bool pcmd_node_open = TreeNode((void*)(pcmd - draw_list->CmdBuffer.begin()), "%s", buf);
        if (IsItemHovered() && (cfg->ShowDrawCmdMesh || cfg->ShowDrawCmdBoundingBoxes) && fg_draw_list)
            DebugNodeDrawCmdShowMeshAndBoundingBox(fg_draw_list, draw_list, pcmd, cfg->ShowDrawCmdMesh, cfg->ShowDrawCmdBoundingBoxes);
        if (!pcmd_node_open)
            continue;

        // Calculate approximate coverage area (touched pixel count)
        // This will be in pixels squared as long there's no post-scaling happening to the renderer output.
        const GHDrawIdx* idx_buffer = (draw_list->IdxBuffer.Size > 0) ? draw_list->IdxBuffer.Data : NULL;
        const GHDrawVert* vtx_buffer = draw_list->VtxBuffer.Data + pcmd->VtxOffset;
        float total_area = 0.0f;
        for (unsigned int idx_n = pcmd->IdxOffset; idx_n < pcmd->IdxOffset + pcmd->ElemCount; )
        {
            GHVec2 triangle[3];
            for (int n = 0; n < 3; n++, idx_n++)
                triangle[n] = vtx_buffer[idx_buffer ? idx_buffer[idx_n] : idx_n].pos;
            total_area += GHTriangleArea(triangle[0], triangle[1], triangle[2]);
        }

        // Display vertex information summary. Hover to get all triangles drawn in wire-frame
        GHFormatString(buf, GH_ARRAYSIZE(buf), "Mesh: ElemCount: %d, VtxOffset: +%d, IdxOffset: +%d, Area: ~%0.f px", pcmd->ElemCount, pcmd->VtxOffset, pcmd->IdxOffset, total_area);
        Selectable(buf);
        if (IsItemHovered() && fg_draw_list)
            DebugNodeDrawCmdShowMeshAndBoundingBox(fg_draw_list, draw_list, pcmd, true, false);

        // Display individual triangles/vertices. Hover on to get the corresponding triangle highlighted.
        GHUIListClipper clipper;
        clipper.Begin(pcmd->ElemCount / 3); // Manually coarse clip our print out of individual vertices to save CPU, only items that may be visible.
        while (clipper.Step())
            for (int prim = clipper.DisplayStart, idx_i = pcmd->IdxOffset + clipper.DisplayStart * 3; prim < clipper.DisplayEnd; prim++)
            {
                char* buf_p = buf, * buf_end = buf + GH_ARRAYSIZE(buf);
                GHVec2 triangle[3];
                for (int n = 0; n < 3; n++, idx_i++)
                {
                    const GHDrawVert& v = vtx_buffer[idx_buffer ? idx_buffer[idx_i] : idx_i];
                    triangle[n] = v.pos;
                    buf_p += GHFormatString(buf_p, buf_end - buf_p, "%s %04d: pos (%8.2f,%8.2f), uv (%.6f,%.6f), col %08X\n",
                        (n == 0) ? "Vert:" : "     ", idx_i, v.pos.x, v.pos.y, v.uv.x, v.uv.y, v.col);
                }

                Selectable(buf, false);
                if (fg_draw_list && IsItemHovered())
                {
                    GHDrawListFlags backup_flags = fg_draw_list->Flags;
                    fg_draw_list->Flags &= ~GHDrawListFlags_AntiAliasedLines; // Disable AA on triangle outlines is more readable for very large and thin triangles.
                    fg_draw_list->AddPolyline(triangle, 3, GH_COL32(255, 255, 0, 255), GHDrawFlags_Closed, 1.0f);
                    fg_draw_list->Flags = backup_flags;
                }
            }
        TreePop();
    }
    TreePop();
}

// [DEBUG] Display mesh/aabb of a GHDrawCmd
void GHUI::DebugNodeDrawCmdShowMeshAndBoundingBox(GHDrawList* out_draw_list, const GHDrawList* draw_list, const GHDrawCmd* draw_cmd, bool show_mesh, bool show_aabb)
{
    GH_ASSERT(show_mesh || show_aabb);

    // Draw wire-frame version of all triangles
    GHRect clip_rect = draw_cmd->ClipRect;
    GHRect vtxs_rect(FLT_MAX, FLT_MAX, -FLT_MAX, -FLT_MAX);
    GHDrawListFlags backup_flags = out_draw_list->Flags;
    out_draw_list->Flags &= ~GHDrawListFlags_AntiAliasedLines; // Disable AA on triangle outlines is more readable for very large and thin triangles.
    for (unsigned int idx_n = draw_cmd->IdxOffset, idx_end = draw_cmd->IdxOffset + draw_cmd->ElemCount; idx_n < idx_end; )
    {
        GHDrawIdx* idx_buffer = (draw_list->IdxBuffer.Size > 0) ? draw_list->IdxBuffer.Data : NULL; // We don't hold on those pointers past iterations as ->AddPolyline() may invalidate them if out_draw_list==draw_list
        GHDrawVert* vtx_buffer = draw_list->VtxBuffer.Data + draw_cmd->VtxOffset;

        GHVec2 triangle[3];
        for (int n = 0; n < 3; n++, idx_n++)
            vtxs_rect.Add((triangle[n] = vtx_buffer[idx_buffer ? idx_buffer[idx_n] : idx_n].pos));
        if (show_mesh)
            out_draw_list->AddPolyline(triangle, 3, GH_COL32(255, 255, 0, 255), GHDrawFlags_Closed, 1.0f); // In yellow: mesh triangles
    }
    // Draw bounding boxes
    if (show_aabb)
    {
        out_draw_list->AddRect(GHTrunc(clip_rect.Min), GHTrunc(clip_rect.Max), GH_COL32(255, 0, 255, 255)); // In pink: clipping rectangle submitted to GPU
        out_draw_list->AddRect(GHTrunc(vtxs_rect.Min), GHTrunc(vtxs_rect.Max), GH_COL32(0, 255, 255, 255)); // In cyan: bounding box of triangles
    }
    out_draw_list->Flags = backup_flags;
}

// [DEBUG] Display details for a single font, called by ShowStyleEditor().
void GHUI::DebugNodeFont(GHFont* font)
{
    bool opened = TreeNode(font, "Font: \"%s\"\n%.2f px, %d glyphs, %d file(s)",
        font->ConfigData ? font->ConfigData[0].Name : "", font->FontSize, font->Glyphs.Size, font->ConfigDataCount);
    SameLine();
    if (SmallButton("Set as default"))
        GetIO().FontDefault = font;
    if (!opened)
        return;

    // Display preview text
    PushFont(font);
    Text("The quick brown fox jumps over the lazy dog");
    PopFont();

    // Display details
    SetNextItemWidth(GetFontSize() * 8);
    DragFloat("Font scale", &font->Scale, 0.005f, 0.3f, 2.0f, "%.1f");
    SameLine(); MetricsHelpMarker(
        "Note than the default embedded font is NOT meant to be scaled.\n\n"
        "Font are currently rendered into bitmaps at a given size at the time of building the atlas. "
        "You may oversample them to get some flexibility with scaling. "
        "You can also render at multiple sizes and select which one to use at runtime.\n\n"
        "(Glimmer of hope: the atlas system will be rewritten in the future to make scaling more flexible.)");
    Text("Ascent: %f, Descent: %f, Height: %f", font->Ascent, font->Descent, font->Ascent - font->Descent);
    char c_str[5];
    Text("Fallback character: '%s' (U+%04X)", GHTextCharToUtf8(c_str, font->FallbackChar), font->FallbackChar);
    Text("Ellipsis character: '%s' (U+%04X)", GHTextCharToUtf8(c_str, font->EllipsisChar), font->EllipsisChar);
    const int surface_sqrt = (int)GHSqrt((float)font->MetricsTotalSurface);
    Text("Texture Area: about %d px ~%dx%d px", font->MetricsTotalSurface, surface_sqrt, surface_sqrt);
    for (int config_i = 0; config_i < font->ConfigDataCount; config_i++)
        if (font->ConfigData)
            if (const GHFontConfig* cfg = &font->ConfigData[config_i])
                BulletText("Input %d: \'%s\', Oversample: (%d,%d), PixelSnapH: %d, Offset: (%.1f,%.1f)",
                    config_i, cfg->Name, cfg->OversampleH, cfg->OversampleV, cfg->PixelSnapH, cfg->GlyphOffset.x, cfg->GlyphOffset.y);

    // Display all glyphs of the fonts in separate pages of 256 characters
    if (TreeNode("Glyphs", "Glyphs (%d)", font->Glyphs.Size))
    {
        GHDrawList* draw_list = GetFormDrawList();
        const GHU32 glyph_col = GetColorU32(GHUICol_Text);
        const float cell_size = font->FontSize * 1;
        const float cell_spacing = GetStyle().ItemSpacing.y;
        for (unsigned int base = 0; base <= GH_UNICODE_CODEPOINT_MAX; base += 256)
        {
            // Skip ahead if a large bunch of glyphs are not present in the font (test in chunks of 4k)
            // This is only a small optimization to reduce the number of iterations when GH_UNICODE_MAX_CODEPOINT
            // is large // (if GHWchar==GHWchar32 we will do at least about 272 queries here)
            if (!(base & 4095) && font->IsGlyphRangeUnused(base, base + 4095))
            {
                base += 4096 - 256;
                continue;
            }

            int count = 0;
            for (unsigned int n = 0; n < 256; n++)
                if (font->FindGlyphNoFallback((GHWchar)(base + n)))
                    count++;
            if (count <= 0)
                continue;
            if (!TreeNode((void*)(intptr_t)base, "U+%04X..U+%04X (%d %s)", base, base + 255, count, count > 1 ? "glyphs" : "glyph"))
                continue;

            // Draw a 16x16 grid of glyphs
            GHVec2 base_pos = GetCursorScreenPos();
            for (unsigned int n = 0; n < 256; n++)
            {
                // We use GHFont::RenderChar as a shortcut because we don't have UTF-8 conversion functions
                // available here and thus cannot easily generate a zero-terminated UTF-8 encoded string.
                GHVec2 cell_p1(base_pos.x + (n % 16) * (cell_size + cell_spacing), base_pos.y + (n / 16) * (cell_size + cell_spacing));
                GHVec2 cell_p2(cell_p1.x + cell_size, cell_p1.y + cell_size);
                const GHFontGlyph* glyph = font->FindGlyphNoFallback((GHWchar)(base + n));
                draw_list->AddRect(cell_p1, cell_p2, glyph ? GH_COL32(255, 255, 255, 100) : GH_COL32(255, 255, 255, 50));
                if (!glyph)
                    continue;
                font->RenderChar(draw_list, cell_size, cell_p1, glyph_col, (GHWchar)(base + n));
                if (IsMouseHoveringRect(cell_p1, cell_p2) && BeginTooltip())
                {
                    DebugNodeFontGlyph(font, glyph);
                    EndTooltip();
                }
            }
            Dummy(GHVec2((cell_size + cell_spacing) * 16, (cell_size + cell_spacing) * 16));
            TreePop();
        }
        TreePop();
    }
    TreePop();
}

void GHUI::DebugNodeFontGlyph(GHFont*, const GHFontGlyph* glyph)
{
    Text("Codepoint: U+%04X", glyph->Codepoint);
    Separator();
    Text("Visible: %d", glyph->Visible);
    Text("AdvanceX: %.1f", glyph->AdvanceX);
    Text("Pos: (%.2f,%.2f)->(%.2f,%.2f)", glyph->X0, glyph->Y0, glyph->X1, glyph->Y1);
    Text("UV: (%.3f,%.3f)->(%.3f,%.3f)", glyph->U0, glyph->V0, glyph->U1, glyph->V1);
}

// [DEBUG] Display contents of GHUIStorage
void GHUI::DebugNodeStorage(GHUIStorage* storage, const char* label)
{
    if (!TreeNode(label, "%s: %d entries, %d bytes", label, storage->Data.Size, storage->Data.size_in_bytes()))
        return;
    for (const GHUIStorage::GHUIStoragePair& p : storage->Data)
        BulletText("Key 0x%08X Value { i: %d }", p.key, p.val_i); // Important: we currently don't store a type, real value may not be integer.
    TreePop();
}

// [DEBUG] Display contents of GHUITabBar
void GHUI::DebugNodeTabBar(GHUITabBar* tab_bar, const char* label)
{
    // Standalone tab bars (not associated to docking/forms functionality) currently hold no discernible strings.
    char buf[256];
    char* p = buf;
    const char* buf_end = buf + GH_ARRAYSIZE(buf);
    const bool is_active = (tab_bar->PrevFrameVisible >= GetFrameCount() - 2);
    p += GHFormatString(p, buf_end - p, "%s 0x%08X (%d tabs)%s  {", label, tab_bar->ID, tab_bar->Tabs.Size, is_active ? "" : " *Inactive*");
    for (int tab_n = 0; tab_n < GHMin(tab_bar->Tabs.Size, 3); tab_n++)
    {
        GHUITabItem* tab = &tab_bar->Tabs[tab_n];
        p += GHFormatString(p, buf_end - p, "%s'%s'", tab_n > 0 ? ", " : "", TabBarGetTabName(tab_bar, tab));
    }
    p += GHFormatString(p, buf_end - p, (tab_bar->Tabs.Size > 3) ? " ... }" : " } ");
    if (!is_active) { PushStyleColor(GHUICol_Text, GetStyleColorVec4(GHUICol_TextDisabled)); }
    bool open = TreeNode(label, "%s", buf);
    if (!is_active) { PopStyleColor(); }
    if (is_active && IsItemHovered())
    {
        GHDrawList* draw_list = GetForegroundDrawList();
        draw_list->AddRect(tab_bar->BarRect.Min, tab_bar->BarRect.Max, GH_COL32(255, 255, 0, 255));
        draw_list->AddLine(GHVec2(tab_bar->ScrollingRectMinX, tab_bar->BarRect.Min.y), GHVec2(tab_bar->ScrollingRectMinX, tab_bar->BarRect.Max.y), GH_COL32(0, 255, 0, 255));
        draw_list->AddLine(GHVec2(tab_bar->ScrollingRectMaxX, tab_bar->BarRect.Min.y), GHVec2(tab_bar->ScrollingRectMaxX, tab_bar->BarRect.Max.y), GH_COL32(0, 255, 0, 255));
    }
    if (open)
    {
        for (int tab_n = 0; tab_n < tab_bar->Tabs.Size; tab_n++)
        {
            GHUITabItem* tab = &tab_bar->Tabs[tab_n];
            PushID(tab);
            if (SmallButton("<")) { TabBarQueueReorder(tab_bar, tab, -1); } SameLine(0, 2);
            if (SmallButton(">")) { TabBarQueueReorder(tab_bar, tab, +1); } SameLine();
            Text("%02d%c Tab 0x%08X '%s' Offset: %.2f, Width: %.2f/%.2f",
                tab_n, (tab->ID == tab_bar->SelectedTabId) ? '*' : ' ', tab->ID, TabBarGetTabName(tab_bar, tab), tab->Offset, tab->Width, tab->ContentWidth);
            PopID();
        }
        TreePop();
    }
}

void GHUI::DebugNodeViewport(GHUIViewportP* viewport)
{
    SetNextItemOpen(true, GHUICond_Once);
    if (TreeNode("viewport0", "Viewport #%d", 0))
    {
        GHUIFormFlags flags = viewport->Flags;
        BulletText("Main Pos: (%.0f,%.0f), Size: (%.0f,%.0f)\nWorkArea Offset Left: %.0f Top: %.0f, Right: %.0f, Bottom: %.0f",
            viewport->Pos.x, viewport->Pos.y, viewport->Size.x, viewport->Size.y,
            viewport->WorkOffsetMin.x, viewport->WorkOffsetMin.y, viewport->WorkOffsetMax.x, viewport->WorkOffsetMax.y);
        BulletText("Flags: 0x%04X =%s%s%s", viewport->Flags,
            (flags & GHUIViewportFlags_IsPlatformForm)  ? " IsPlatformForm"  : "",
            (flags & GHUIViewportFlags_IsPlatformMonitor) ? " IsPlatformMonitor" : "",
            (flags & GHUIViewportFlags_OwnedByApp)        ? " OwnedByApp"        : "");
        for (GHDrawList* draw_list : viewport->DrawDataP.CmdLists)
            DebugNodeDrawList(NULL, viewport, draw_list, "DrawList");
        TreePop();
    }
}

void GHUI::DebugNodeForm(GHUIForm* form, const char* label)
{
    if (form == NULL)
    {
        BulletText("%s: NULL", label);
        return;
    }

    GHUIContext& g = *GGHUI;
    const bool is_active = form->WasActive;
    GHUITreeNodeFlags tree_node_flags = (form == g.NavForm) ? GHUITreeNodeFlags_Selected : GHUITreeNodeFlags_None;
    if (!is_active) { PushStyleColor(GHUICol_Text, GetStyleColorVec4(GHUICol_TextDisabled)); }
    const bool open = TreeNodeEx(label, tree_node_flags, "%s '%s'%s", label, form->StrID, is_active ? "" : " *Inactive*");
    if (!is_active) { PopStyleColor(); }
    if (IsItemHovered() && is_active)
        GetForegroundDrawList(form)->AddRect(form->Pos, form->Pos + form->Size, GH_COL32(255, 255, 0, 255));
    if (!open)
        return;

    if (form->MemoryCompacted)
        TextDisabled("Note: some memory buffers have been compacted/freed.");

    GHUIFormFlags flags = form->Flags;
    DebugNodeDrawList(form, form->Viewport, form->DrawList, "DrawList");
    BulletText("Pos: (%.1f,%.1f), Size: (%.1f,%.1f), ContentSize (%.1f,%.1f) Ideal (%.1f,%.1f)", form->Pos.x, form->Pos.y, form->Size.x, form->Size.y, form->ContentSize.x, form->ContentSize.y, form->ContentSizeIdeal.x, form->ContentSizeIdeal.y);
    BulletText("Flags: 0x%08X (%s%s%s%s%s%s%s%s%s..)", flags,
        (flags & GHUIFormFlags_ChildForm)  ? "Child " : "",      (flags & GHUIFormFlags_Tooltip)     ? "Tooltip "   : "",  (flags & GHUIFormFlags_Popup) ? "Popup " : "",
        (flags & GHUIFormFlags_Modal)        ? "Modal " : "",      (flags & GHUIFormFlags_ChildMenu)   ? "ChildMenu " : "",  (flags & GHUIFormFlags_NoSavedSettings) ? "NoSavedSettings " : "",
        (flags & GHUIFormFlags_NoMouseInputs)? "NoMouseInputs":"", (flags & GHUIFormFlags_NoNavInputs) ? "NoNavInputs" : "", (flags & GHUIFormFlags_AlwaysAutoResize) ? "AlwaysAutoResize" : "");
    BulletText("Scroll: (%.2f/%.2f,%.2f/%.2f) Scrollbar:%s%s", form->Scroll.x, form->ScrollMax.x, form->Scroll.y, form->ScrollMax.y, form->ScrollbarX ? "X" : "", form->ScrollbarY ? "Y" : "");
    BulletText("Active: %d/%d, WriteAccessed: %d, BeginOrderWithinContext: %d", form->Active, form->WasActive, form->WriteAccessed, (form->Active || form->WasActive) ? form->BeginOrderWithinContext : -1);
    BulletText("Appearing: %d, Hidden: %d (CanSkip %d Cannot %d), SkipItems: %d", form->Appearing, form->Hidden, form->HiddenFramesCanSkipItems, form->HiddenFramesCannotSkipItems, form->SkipItems);
    for (int layer = 0; layer < GHUINavLayer_COUNT; layer++)
    {
        GHRect r = form->NavRectRel[layer];
        if (r.Min.x >= r.Max.y && r.Min.y >= r.Max.y)
            BulletText("NavLastIds[%d]: 0x%08X", layer, form->NavLastIds[layer]);
        else
            BulletText("NavLastIds[%d]: 0x%08X at +(%.1f,%.1f)(%.1f,%.1f)", layer, form->NavLastIds[layer], r.Min.x, r.Min.y, r.Max.x, r.Max.y);
        DebugLocateItemOnHover(form->NavLastIds[layer]);
    }
    const GHVec2* pr = form->NavPreferredScoringPosRel;
    for (int layer = 0; layer < GHUINavLayer_COUNT; layer++)
        BulletText("NavPreferredScoringPosRel[%d] = {%.1f,%.1f)", layer, (pr[layer].x == FLT_MAX ? -99999.0f : pr[layer].x), (pr[layer].y == FLT_MAX ? -99999.0f : pr[layer].y)); // Display as 99999.0f so it looks neater.
    BulletText("NavLayersActiveMask: %X, NavLastChildNavForm: %s", form->DC.NavLayersActiveMask, form->NavLastChildNavForm ? form->NavLastChildNavForm->StrID : "NULL");
    if (form->RootForm != form)       { DebugNodeForm(form->RootForm, "RootForm"); }
    if (form->ParentForm != NULL)       { DebugNodeForm(form->ParentForm, "ParentForm"); }
    if (form->DC.ChildForms.Size > 0)   { DebugNodeFormsList(&form->DC.ChildForms, "ChildForms"); }
    if (form->ColumnsStorage.Size > 0 && TreeNode("Columns", "Columns sets (%d)", form->ColumnsStorage.Size))
    {
        for (GHUIOldColumns& columns : form->ColumnsStorage)
            DebugNodeColumns(&columns);
        TreePop();
    }
    DebugNodeStorage(&form->StateStorage, "Storage");
    TreePop();
}

void GHUI::DebugNodeFormSettings(GHUIFormSettings* settings)
{
    if (settings->WantDelete)
        BeginDisabled();
    Text("0x%08X \"%s\" Pos (%d,%d) Size (%d,%d) Collapsed=%d",
        settings->ID, settings->GetName(), settings->Pos.x, settings->Pos.y, settings->Size.x, settings->Size.y, settings->Collapsed);
    if (settings->WantDelete)
        EndDisabled();
}

void GHUI::DebugNodeFormsList(GHVector<GHUIForm*>* forms, const char* label)
{
    if (!TreeNode(label, "%s (%d)", label, forms->Size))
        return;
    for (int i = forms->Size - 1; i >= 0; i--) // Iterate front to back
    {
        PushID((*forms)[i]);
        DebugNodeForm((*forms)[i], "Form");
        PopID();
    }
    TreePop();
}

// FIXME-OPT: This is technically suboptimal, but it is simpler this way.
void GHUI::DebugNodeFormsListByBeginStackParent(GHUIForm** forms, int forms_size, GHUIForm* parent_in_begin_stack)
{
    for (int i = 0; i < forms_size; i++)
    {
        GHUIForm* form = forms[i];
        if (form->ParentFormInBeginStack != parent_in_begin_stack)
            continue;
        char buf[20];
        GHFormatString(buf, GH_ARRAYSIZE(buf), "[%04d] Form", form->BeginOrderWithinContext);
        //BulletText("[%04d] Form '%s'", form->BeginOrderWithinContext, form->StrID);
        DebugNodeForm(form, buf);
        Indent();
        DebugNodeFormsListByBeginStackParent(forms + i + 1, forms_size - i - 1, form);
        Unindent();
    }
}

//-----------------------------------------------------------------------------
// [SECTION] DEBUG LOG WINDOW
//-----------------------------------------------------------------------------
#ifdef COMPILE_DEBUG_MODE_ENABLED
void GHUI::DebugLog(const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    DebugLogV(fmt, args);
    va_end(args);
}

void GHUI::DebugLogV(const char* fmt, va_list args)
{
    GHUIContext& g = *GGHUI;
    const int old_size = g.DebugLogBuf.size();
    g.DebugLogBuf.appendf("[%05d] ", g.FrameCount);
    g.DebugLogBuf.appendfv(fmt, args);
    g.DebugLogIndex.append(g.DebugLogBuf.c_str(), old_size, g.DebugLogBuf.size());
    if (g.DebugLogFlags & GHUIDebugLogFlags_OutputToTTY)
        GHUI_DEBUG_PRINTF("%s", g.DebugLogBuf.begin() + old_size);
#ifdef GHUI_ENABLE_TEST_ENGINE
    if (g.DebugLogFlags & GHUIDebugLogFlags_OutputToTestEngine)
        GHUI_TEST_ENGINE_LOG("%s", g.DebugLogBuf.begin() + old_size);
#endif
}

#else
void GHUI::DebugLog(const char* fmt, ...)
{

}

void GHUI::DebugLogV(const char* fmt, va_list args)
{
    
}
#endif

void GHUI::ShowDebugLogForm(bool* p_open)
{
    GHUIContext& g = *GGHUI;
    if (!(g.NextFormData.Flags & GHUINextFormDataFlags_HasSize))
        SetNextFormSize(GHVec2(0.0f, GetFontSize() * 12.0f), GHUICond_FirstUseEver);
    if (!Begin("GHUI Debug Log", p_open) || GetCurrentForm()->BeginCount > 1)
    {
        End();
        return;
    }

    CheckboxFlags("All", &g.DebugLogFlags, GHUIDebugLogFlags_EventMask_);
    SameLine(); CheckboxFlags("ActiveId", &g.DebugLogFlags, GHUIDebugLogFlags_EventActiveId);
    SameLine(); CheckboxFlags("Focus", &g.DebugLogFlags, GHUIDebugLogFlags_EventFocus);
    SameLine(); CheckboxFlags("Popup", &g.DebugLogFlags, GHUIDebugLogFlags_EventPopup);
    SameLine(); CheckboxFlags("Nav", &g.DebugLogFlags, GHUIDebugLogFlags_EventNav);
    SameLine(); if (CheckboxFlags("Clipper", &g.DebugLogFlags, GHUIDebugLogFlags_EventClipper)) { g.DebugLogClipperAutoDisableFrames = 2; } if (IsItemHovered()) SetTooltip("Clipper log auto-disabled after 2 frames");
    //SameLine(); CheckboxFlags("Selection", &g.DebugLogFlags, GHUIDebugLogFlags_EventSelection);
    SameLine(); CheckboxFlags("IO", &g.DebugLogFlags, GHUIDebugLogFlags_EventIO);

    if (SmallButton("Clear"))
    {
        g.DebugLogBuf.clear();
        g.DebugLogIndex.clear();
    }
    SameLine();
    if (SmallButton("Copy"))
        SetClipboardText(g.DebugLogBuf.c_str());
    BeginChild("##log", GHVec2(0.0f, 0.0f), GHUIChildFlags_Border, GHUIFormFlags_AlwaysVerticalScrollbar | GHUIFormFlags_AlwaysHorizontalScrollbar);

    GHUIListClipper clipper;
    clipper.Begin(g.DebugLogIndex.size());
    while (clipper.Step())
        for (int line_no = clipper.DisplayStart; line_no < clipper.DisplayEnd; line_no++)
        {
            const char* line_begin = g.DebugLogIndex.get_line_begin(g.DebugLogBuf.c_str(), line_no);
            const char* line_end = g.DebugLogIndex.get_line_end(g.DebugLogBuf.c_str(), line_no);
            TextUnformatted(line_begin, line_end);
            GHRect text_rect = g.LastItemData.Rect;
            if (IsItemHovered())
                for (const char* p = line_begin; p <= line_end - 10; p++)
                {
                    GHUIID id = 0;
                    if (p[0] != '0' || (p[1] != 'x' && p[1] != 'X') || sscanf(p + 2, "%X", &id) != 1)
                        continue;
                    GHVec2 p0 = CalcTextSize(line_begin, p);
                    GHVec2 p1 = CalcTextSize(p, p + 10);
                    g.LastItemData.Rect = GHRect(text_rect.Min + GHVec2(p0.x, 0.0f), text_rect.Min + GHVec2(p0.x + p1.x, p1.y));
                    if (IsMouseHoveringRect(g.LastItemData.Rect.Min, g.LastItemData.Rect.Max, true))
                        DebugLocateItemOnHover(id);
                    p += 10;
                }
        }
    if (GetScrollY() >= GetScrollMaxY())
        SetScrollHereY(1.0f);
    EndChild();

    End();
}

//-----------------------------------------------------------------------------
// [SECTION] OTHER DEBUG TOOLS (ITEM PICKER, ID STACK TOOL)
//-----------------------------------------------------------------------------

// Draw a small cross at current CursorPos in current form's DrawList
void GHUI::DebugDrawCursorPos(GHU32 col)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    GHVec2 pos = form->DC.CursorPos;
    form->DrawList->AddLine(GHVec2(pos.x, pos.y - 3.0f), GHVec2(pos.x, pos.y + 4.0f), col, 1.0f);
    form->DrawList->AddLine(GHVec2(pos.x - 3.0f, pos.y), GHVec2(pos.x + 4.0f, pos.y), col, 1.0f);
}

// Draw a 10px wide rectangle around CurposPos.x using Line Y1/Y2 in current form's DrawList
void GHUI::DebugDrawLineExtents(GHU32 col)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    float curr_x = form->DC.CursorPos.x;
    float line_y1 = (form->DC.IsSameLine ? form->DC.CursorPosPrevLine.y : form->DC.CursorPos.y);
    float line_y2 = line_y1 + (form->DC.IsSameLine ? form->DC.PrevLineSize.y : form->DC.CurrLineSize.y);
    form->DrawList->AddLine(GHVec2(curr_x - 5.0f, line_y1), GHVec2(curr_x + 5.0f, line_y1), col, 1.0f);
    form->DrawList->AddLine(GHVec2(curr_x - 0.5f, line_y1), GHVec2(curr_x - 0.5f, line_y2), col, 1.0f);
    form->DrawList->AddLine(GHVec2(curr_x - 5.0f, line_y2), GHVec2(curr_x + 5.0f, line_y2), col, 1.0f);
}

// Draw last item rect in ForegroundDrawList (so it is always visible)
void GHUI::DebugDrawItemRect(GHU32 col)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    GetForegroundDrawList(form)->AddRect(g.LastItemData.Rect.Min, g.LastItemData.Rect.Max, col);
}

// [DEBUG] Locate item position/rectangle given an ID.
static const GHU32 DEBUG_LOCATE_ITEM_COLOR = GH_COL32(0, 255, 0, 255);  // Green

void GHUI::DebugLocateItem(GHUIID target_id)
{
    GHUIContext& g = *GGHUI;
    g.DebugLocateId = target_id;
    g.DebugLocateFrames = 2;
}

void GHUI::DebugLocateItemOnHover(GHUIID target_id)
{
    if (target_id == 0 || !IsItemHovered(GHUIHoveredFlags_AllowWhenBlockedByActiveItem | GHUIHoveredFlags_AllowWhenBlockedByPopup))
        return;
    GHUIContext& g = *GGHUI;
    DebugLocateItem(target_id);
    GetForegroundDrawList(g.CurrentForm)->AddRect(g.LastItemData.Rect.Min - GHVec2(3.0f, 3.0f), g.LastItemData.Rect.Max + GHVec2(3.0f, 3.0f), DEBUG_LOCATE_ITEM_COLOR);
}

void GHUI::DebugLocateItemResolveWithLastItem()
{
    GHUIContext& g = *GGHUI;
    GHUILastItemData item_data = g.LastItemData;
    g.DebugLocateId = 0;
    GHDrawList* draw_list = GetForegroundDrawList(g.CurrentForm);
    GHRect r = item_data.Rect;
    r.Expand(3.0f);
    GHVec2 p1 = g.IO.MousePos;
    GHVec2 p2 = GHVec2((p1.x < r.Min.x) ? r.Min.x : (p1.x > r.Max.x) ? r.Max.x : p1.x, (p1.y < r.Min.y) ? r.Min.y : (p1.y > r.Max.y) ? r.Max.y : p1.y);
    draw_list->AddRect(r.Min, r.Max, DEBUG_LOCATE_ITEM_COLOR);
    draw_list->AddLine(p1, p2, DEBUG_LOCATE_ITEM_COLOR);
}

// [DEBUG] Item picker tool - start with DebugStartItemPicker() - useful to visually select an item and break into its call-stack.
void GHUI::UpdateDebugToolItemPicker()
{
    GHUIContext& g = *GGHUI;
    g.DebugItemPickerBreakId = 0;
    if (!g.DebugItemPickerActive)
        return;

    const GHUIID hovered_id = g.HoveredIdPreviousFrame;
    SetMouseCursor(GHUIMouseCursor_Hand);
    if (IsKeyPressed(GHUIKey_Escape))
        g.DebugItemPickerActive = false;
    const bool change_mapping = g.IO.KeyMods == (GHUIMod_Ctrl | GHUIMod_Shift);
    if (!change_mapping && IsMouseClicked(g.DebugItemPickerMouseButton) && hovered_id)
    {
        g.DebugItemPickerBreakId = hovered_id;
        g.DebugItemPickerActive = false;
    }
    for (int mouse_button = 0; mouse_button < 3; mouse_button++)
        if (change_mapping && IsMouseClicked(mouse_button))
            g.DebugItemPickerMouseButton = (GHU8)mouse_button;
    SetNextFormBgAlpha(0.70f);
    if (!BeginTooltip())
        return;
    Text("HoveredId: 0x%08X", hovered_id);
    Text("Press ESC to abort picking.");
    const char* mouse_button_names[] = { "Left", "Right", "Middle" };
    if (change_mapping)
        Text("Remap w/ Ctrl+Shift: click anywhere to select new mouse button.");
    else
        TextColored(GetStyleColorVec4(hovered_id ? GHUICol_Text : GHUICol_TextDisabled), "Click %s Button to break in debugger! (remap w/ Ctrl+Shift)", mouse_button_names[g.DebugItemPickerMouseButton]);
    EndTooltip();
}

// [DEBUG] ID Stack Tool: update queries. Called by NewFrame()
void GHUI::UpdateDebugToolStackQueries()
{
    GHUIContext& g = *GGHUI;
    GHUIIDStackTool* tool = &g.DebugIDStackTool;

    // Clear hook when id stack tool is not visible
    g.DebugHookIdInfo = 0;
    if (g.FrameCount != tool->LastActiveFrame + 1)
        return;

    // Update queries. The steps are: -1: query Stack, >= 0: query each stack item
    // We can only perform 1 ID Info query every frame. This is designed so the GetID() tests are cheap and constant-time
    const GHUIID query_id = g.HoveredIdPreviousFrame ? g.HoveredIdPreviousFrame : g.ActiveId;
    if (tool->QueryId != query_id)
    {
        tool->QueryId = query_id;
        tool->StackLevel = -1;
        tool->Results.resize(0);
    }
    if (query_id == 0)
        return;

    // Advance to next stack level when we got our result, or after 2 frames (in case we never get a result)
    int stack_level = tool->StackLevel;
    if (stack_level >= 0 && stack_level < tool->Results.Size)
        if (tool->Results[stack_level].QuerySuccess || tool->Results[stack_level].QueryFrameCount > 2)
            tool->StackLevel++;

    // Update hook
    stack_level = tool->StackLevel;
    if (stack_level == -1)
        g.DebugHookIdInfo = query_id;
    if (stack_level >= 0 && stack_level < tool->Results.Size)
    {
        g.DebugHookIdInfo = tool->Results[stack_level].ID;
        tool->Results[stack_level].QueryFrameCount++;
    }
}

// [DEBUG] ID Stack tool: hooks called by GetID() family functions
void GHUI::DebugHookIdInfo(GHUIID id, GHUIDataType data_type, const void* data_id, const void* data_id_end)
{
    GHUIContext& g = *GGHUI;
    GHUIForm* form = g.CurrentForm;
    GHUIIDStackTool* tool = &g.DebugIDStackTool;

    // Step 0: stack query
    // This assumes that the ID was computed with the current ID stack, which tends to be the case for our widget.
    if (tool->StackLevel == -1)
    {
        tool->StackLevel++;
        tool->Results.resize(form->IDStack.Size + 1, GHUIStackLevelInfo());
        for (int n = 0; n < form->IDStack.Size + 1; n++)
            tool->Results[n].ID = (n < form->IDStack.Size) ? form->IDStack[n] : id;
        return;
    }

    // Step 1+: query for individual level
    GH_ASSERT(tool->StackLevel >= 0);
    if (tool->StackLevel != form->IDStack.Size)
        return;
    GHUIStackLevelInfo* info = &tool->Results[tool->StackLevel];
    GH_ASSERT(info->ID == id && info->QueryFrameCount > 0);

    switch (data_type)
    {
    case GHUIDataType_S32:
        GHFormatString(info->Desc, GH_ARRAYSIZE(info->Desc), "%d", (int)(intptr_t)data_id);
        break;
    case GHUIDataType_String:
        GHFormatString(info->Desc, GH_ARRAYSIZE(info->Desc), "%.*s", data_id_end ? (int)((const char*)data_id_end - (const char*)data_id) : (int)strlen((const char*)data_id), (const char*)data_id);
        break;
    case GHUIDataType_Pointer:
        GHFormatString(info->Desc, GH_ARRAYSIZE(info->Desc), "(void*)0x%p", data_id);
        break;
    case GHUIDataType_ID:
        if (info->Desc[0] != 0) // PushOverrideID() is often used to avoid hashing twice, which would lead to 2 calls to DebugHookIdInfo(). We prioritize the first one.
            return;
        GHFormatString(info->Desc, GH_ARRAYSIZE(info->Desc), "0x%08X [override]", id);
        break;
    default:
        GH_ASSERT(0);
    }
    info->QuerySuccess = true;
    info->DataType = data_type;
}

static int StackToolFormatLevelInfo(GHUIIDStackTool* tool, int n, bool format_for_ui, char* buf, size_t buf_size)
{
    GHUIStackLevelInfo* info = &tool->Results[n];
    GHUIForm* form = (info->Desc[0] == 0 && n == 0) ? GHUI::FindFormByID(info->ID) : NULL;
    if (form)                                                                 // Source: form name (because the root ID don't call GetID() and so doesn't get hooked)
        return GHFormatString(buf, buf_size, format_for_ui ? "\"%s\" [form]" : "%s", form->Name ? form->Name : form->StrID);
    if (info->QuerySuccess)                                                     // Source: GetID() hooks (prioritize over ItemInfo() because we frequently use patterns like: PushID(str), Button("") where they both have same id)
        return GHFormatString(buf, buf_size, (format_for_ui && info->DataType == GHUIDataType_String) ? "\"%s\"" : "%s", info->Desc);
    if (tool->StackLevel < tool->Results.Size)                                  // Only start using fallback below when all queries are done, so during queries we don't flickering ??? markers.
        return (*buf = 0);
#ifdef GHUI_ENABLE_TEST_ENGINE
    if (const char* label = GHUITestEngine_FindItemDebugLabel(GGHUI, info->ID))   // Source: GHUITestEngine's ItemInfo()
        return GHFormatString(buf, buf_size, format_for_ui ? "??? \"%s\"" : "%s", label);
#endif
    return GHFormatString(buf, buf_size, "???");
}

// ID Stack Tool: Display UI
void GHUI::ShowIDStackToolForm(bool* p_open)
{
    GHUIContext& g = *GGHUI;
    if (!(g.NextFormData.Flags & GHUINextFormDataFlags_HasSize))
        SetNextFormSize(GHVec2(0.0f, GetFontSize() * 8.0f), GHUICond_FirstUseEver);
    if (!Begin("GHUI ID Stack Tool", p_open) || GetCurrentForm()->BeginCount > 1)
    {
        End();
        return;
    }

    // Display hovered/active status
    GHUIIDStackTool* tool = &g.DebugIDStackTool;
    const GHUIID hovered_id = g.HoveredIdPreviousFrame;
    const GHUIID active_id = g.ActiveId;
#ifdef GHUI_ENABLE_TEST_ENGINE
    Text("HoveredId: 0x%08X (\"%s\"), ActiveId:  0x%08X (\"%s\")", hovered_id, hovered_id ? GHUITestEngine_FindItemDebugLabel(&g, hovered_id) : "", active_id, active_id ? GHUITestEngine_FindItemDebugLabel(&g, active_id) : "");
#else
    Text("HoveredId: 0x%08X, ActiveId:  0x%08X", hovered_id, active_id);
#endif
    SameLine();
    MetricsHelpMarker("Hover an item with the mouse to display elements of the ID Stack leading to the item's final ID.\nEach level of the stack correspond to a PushID() call.\nAll levels of the stack are hashed together to make the final ID of a widget (ID displayed at the bottom level of the stack).\nRead FAQ entry about the ID stack for details.");

    // CTRL+C to copy path
    const float time_since_copy = (float)g.Time - tool->CopyToClipboardLastTime;
    Checkbox("Ctrl+C: copy path to clipboard", &tool->CopyToClipboardOnCtrlC);
    SameLine();
    TextColored((time_since_copy >= 0.0f && time_since_copy < 0.75f && GHFmod(time_since_copy, 0.25f) < 0.25f * 0.5f) ? GHVec4(1.f, 1.f, 0.3f, 1.f) : GHVec4(), "*COPIED*");
    if (tool->CopyToClipboardOnCtrlC && IsKeyDown(GHUIMod_Ctrl) && IsKeyPressed(GHUIKey_C))
    {
        tool->CopyToClipboardLastTime = (float)g.Time;
        char* p = g.TempBuffer.Data;
        char* p_end = p + g.TempBuffer.Size;
        for (int stack_n = 0; stack_n < tool->Results.Size && p + 3 < p_end; stack_n++)
        {
            *p++ = '/';
            char level_desc[256];
            StackToolFormatLevelInfo(tool, stack_n, false, level_desc, GH_ARRAYSIZE(level_desc));
            for (int n = 0; level_desc[n] && p + 2 < p_end; n++)
            {
                if (level_desc[n] == '/')
                    *p++ = '\\';
                *p++ = level_desc[n];
            }
        }
        *p = '\0';
        SetClipboardText(g.TempBuffer.Data);
    }

    // Display decorated stack
    tool->LastActiveFrame = g.FrameCount;
    if (tool->Results.Size > 0 && BeginTable("##table", 3, GHUITableFlags_Borders))
    {
        const float id_width = CalcTextSize("0xDDDDDDDD").x;
        TableSetupColumn("Seed", GHUITableColumnFlags_WidthFixed, id_width);
        TableSetupColumn("PushID", GHUITableColumnFlags_WidthStretch);
        TableSetupColumn("Result", GHUITableColumnFlags_WidthFixed, id_width);
        TableHeadersRow();
        for (int n = 0; n < tool->Results.Size; n++)
        {
            GHUIStackLevelInfo* info = &tool->Results[n];
            TableNextColumn();
            Text("0x%08X", (n > 0) ? tool->Results[n - 1].ID : 0);
            TableNextColumn();
            StackToolFormatLevelInfo(tool, n, true, g.TempBuffer.Data, g.TempBuffer.Size);
            TextUnformatted(g.TempBuffer.Data);
            TableNextColumn();
            Text("0x%08X", info->ID);
            if (n == tool->Results.Size - 1)
                TableSetBgColor(GHUITableBgTarget_CellBg, GetColorU32(GHUICol_Header));
        }
        EndTable();
    }
    End();
}

#else

void GHUI::ShowMetricsForm(bool*) {}
void GHUI::ShowFontAtlas(GHFontAtlas*) {}
void GHUI::DebugNodeColumns(GHUIOldColumns*) {}
void GHUI::DebugNodeDrawList(GHUIForm*, GHUIViewportP*, const GHDrawList*, const char*) {}
void GHUI::DebugNodeDrawCmdShowMeshAndBoundingBox(GHDrawList*, const GHDrawList*, const GHDrawCmd*, bool, bool) {}
void GHUI::DebugNodeFont(GHFont*) {}
void GHUI::DebugNodeStorage(GHUIStorage*, const char*) {}
void GHUI::DebugNodeTabBar(GHUITabBar*, const char*) {}
void GHUI::DebugNodeForm(GHUIForm*, const char*) {}
void GHUI::DebugNodeFormSettings(GHUIFormSettings*) {}
void GHUI::DebugNodeFormsList(GHVector<GHUIForm*>*, const char*) {}
void GHUI::DebugNodeViewport(GHUIViewportP*) {}

void GHUI::DebugLog(const char*, ...) {}
void GHUI::DebugLogV(const char*, va_list) {}
void GHUI::ShowDebugLogForm(bool*) {}
void GHUI::ShowIDStackToolForm(bool*) {}
void GHUI::DebugHookIdInfo(GHUIID, GHUIDataType, const void*, const void*) {}
void GHUI::UpdateDebugToolItemPicker() {}
void GHUI::UpdateDebugToolStackQueries() {}

#endif // #ifndef GHUI_DISABLE_DEBUG_TOOLS

//-----------------------------------------------------------------------------

// Include ghui_user.inl at the end of ghui.cpp to access private data/functions that aren't exposed.
// Prefer just including ghui_internal.h from your code rather than using this define. If a declaration is missing from ghui_internal.h add it or request it on the github.
#ifdef GHUI_INCLUDE_GHUI_USER_INL
#include "ghui_user.inl"
#endif

//-----------------------------------------------------------------------------

#endif // #ifndef GHUI_DISABLE
