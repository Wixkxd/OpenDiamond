// ghui: Renderer Backend for the Nintendo Wii U using GX2
#pragma once
#include "../ghui.h"      // GHUI_IMPL_API

// GX2 Texture / contains a texture and sampler
// Can be used as a GHTextureID with the GX2 backend
struct GHUI_ImplGX2_Texture
{
    struct GX2Texture* Texture;
    struct GX2Sampler* Sampler;

    GHUI_ImplGX2_Texture() { memset(this, 0, sizeof(*this)); }
};

// Backend API
GHUI_IMPL_API bool     GHUI_ImplGX2_Init();
GHUI_IMPL_API void     GHUI_ImplGX2_Shutdown();
GHUI_IMPL_API void     GHUI_ImplGX2_NewFrame();
GHUI_IMPL_API void     GHUI_ImplGX2_RenderDrawData(GHDrawData* draw_data);

// (Optional) Called by Init/NewFrame/Shutdown
GHUI_IMPL_API bool     GHUI_ImplGX2_CreateFontsTexture();
GHUI_IMPL_API void     GHUI_ImplGX2_DestroyFontsTexture();
GHUI_IMPL_API bool     GHUI_ImplGX2_CreateDeviceObjects();
GHUI_IMPL_API void     GHUI_ImplGX2_DestroyDeviceObjects();
