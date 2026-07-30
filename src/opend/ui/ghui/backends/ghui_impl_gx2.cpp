// ghui: Renderer Backend for the Nintendo Wii U using GX2
#include "../ghui.h"
#include "ghui_impl_gx2.h"
#include <stdio.h>
#include <stdint.h>     // intptr_t
#include <malloc.h>     // mc_allocator::memalign

// GX2 includes
#include <whb/gfx.h>
#include <gx2/registers.h>
#include <gx2/draw.h>
#include <gx2/utils.h>
#include <gx2/mem.h>
#include <gx2r/surface.h>

#include <libs/mc/internal/mc_allocator.h>

#include <utils/logger.h>

// Include shader data
#include "shaders/shader.h"

// GX2 Data
struct GHUI_ImplGX2_Data
{
    uint32_t VertexBufferSize;
    void* VertexBuffer;
    uint32_t IndexBufferSize;
    void* IndexBuffer;

    GHUI_ImplGX2_Texture* FontTexture;

    WHBGfxShaderGroup* ShaderGroup;

    GHUI_ImplGX2_Data() { memset(this, 0, sizeof(*this)); }
};

// Backend data stored in io.BackendRendererUserData
static GHUI_ImplGX2_Data* GHUI_ImplGX2_GetBackendData()
{
    return GHUI::GetCurrentContext() ? (GHUI_ImplGX2_Data*)GHUI::GetIO().BackendRendererUserData : NULL;
}

// Functions
bool    GHUI_ImplGX2_Init()
{
    GHUIIO& io = GHUI::GetIO();
    GH_ASSERT(io.BackendRendererUserData == NULL && "Already initialized a renderer backend!");

    GHUI_ImplGX2_Data* bd = GH_NEW(GHUI_ImplGX2_Data)();
    io.BackendRendererUserData = (void*)bd;
    io.BackendRendererName = "ghui_impl_gx2";

    io.BackendFlags |= GHUIBackendFlags_RendererHasVtxOffset;  // We can honor the GHDrawCmd::VtxOffset field, allowing for large meshes.

    return true;
}

void    GHUI_ImplGX2_Shutdown()
{
    GHUI_ImplGX2_Data* bd = GHUI_ImplGX2_GetBackendData();
    GH_ASSERT(bd != NULL && "No renderer backend to shutdown, or already shutdown?");
    GHUIIO& io = GHUI::GetIO();

    GHUI_ImplGX2_DestroyDeviceObjects();
    io.BackendRendererName = NULL;
    io.BackendRendererUserData = NULL;
    GH_DELETE(bd);
}

void    GHUI_ImplGX2_NewFrame()
{
    GHUI_ImplGX2_Data* bd = GHUI_ImplGX2_GetBackendData();
    GH_ASSERT(bd != NULL && "Did you call GHUI_ImplGX2_Init()?");

    if (!bd->ShaderGroup)
        GHUI_ImplGX2_CreateDeviceObjects();
}

static void GHUI_ImplGX2_SetupRenderState(GHDrawData* draw_data, int fb_width, int fb_height)
{
    GHUI_ImplGX2_Data* bd = GHUI_ImplGX2_GetBackendData();

    // Setup render state: alpha-blending enabled, no face culling, no depth testing
    GX2SetColorControl(GX2_LOGIC_OP_COPY, 0xFF, FALSE, TRUE);
    GX2SetBlendControl(GX2_RENDER_TARGET_0,
                GX2_BLEND_MODE_SRC_ALPHA,
                GX2_BLEND_MODE_INV_SRC_ALPHA,
                GX2_BLEND_COMBINE_MODE_ADD,
                TRUE,
                GX2_BLEND_MODE_ONE,
                GX2_BLEND_MODE_INV_SRC_ALPHA,
                GX2_BLEND_COMBINE_MODE_ADD);
    GX2SetCullOnlyControl(GX2_FRONT_FACE_CCW, FALSE, FALSE);
    GX2SetDepthOnlyControl(FALSE, FALSE, GX2_COMPARE_FUNC_NEVER);

    // Setup viewport, orthographic projection matrix
    // Our visible ghui space lies from draw_data->DisplayPos (top left) to draw_data->DisplayPos+data_data->DisplaySize (bottom right). DisplayPos is (0,0) for single viewport apps.
    GX2SetViewport(0, 0, (float)fb_width, (float)fb_height, 0.0f, 1.0f);

    GX2SetFetchShader(&bd->ShaderGroup->fetchShader);
    GX2SetVertexShader(bd->ShaderGroup->vertexShader);
    GX2SetPixelShader(bd->ShaderGroup->pixelShader);

    float L = draw_data->DisplayPos.x;
    float R = draw_data->DisplayPos.x + draw_data->DisplaySize.x;
    float T = draw_data->DisplayPos.y;
    float B = draw_data->DisplayPos.y + draw_data->DisplaySize.y;
    const float ortho_projection[4][4] =
    {
        { 2.0f/(R-L),   0.0f,         0.0f,   0.0f },
        { 0.0f,         2.0f/(T-B),   0.0f,   0.0f },
        { 0.0f,         0.0f,        -1.0f,   0.0f },
        { (R+L)/(L-R),  (T+B)/(B-T),  0.0f,   1.0f },
    };

    GX2SetVertexUniformReg(0, sizeof(ortho_projection) / sizeof(float), &ortho_projection[0][0]);
}

void    GHUI_ImplGX2_RenderDrawData(GHDrawData* draw_data)
{
    // Avoid rendering when minimized, scale coordinates for retina displays (screen coordinates != framebuffer coordinates)
    int fb_width = (int)(draw_data->DisplaySize.x * draw_data->FramebufferScale.x);
    int fb_height = (int)(draw_data->DisplaySize.y * draw_data->FramebufferScale.y);
    if (fb_width <= 0 || fb_height <= 0)
        return;

    GHUI_ImplGX2_Data* bd = GHUI_ImplGX2_GetBackendData();

    GHUI_ImplGX2_SetupRenderState(draw_data, fb_width, fb_height);

    // Will project scissor/clipping rectangles into framebuffer space
    GHVec2 clip_off = draw_data->DisplayPos;         // (0,0) unless using multi-viewports
    GHVec2 clip_scale = draw_data->FramebufferScale; // (1,1) unless using retina display which are often (2,2)

    // Create continuous vertex/index buffers
    uint32_t vtx_buffer_size = (uint32_t)draw_data->TotalVtxCount * (int)sizeof(GHDrawVert);
    uint32_t idx_buffer_size = (uint32_t)draw_data->TotalIdxCount * (int)sizeof(GHDrawIdx);

    // Grow buffers if needed
    if (bd->VertexBufferSize < vtx_buffer_size)
    {
        bd->VertexBufferSize = vtx_buffer_size;
        free(bd->VertexBuffer);
        bd->VertexBuffer = mc_allocator::memalign(GX2_VERTEX_BUFFER_ALIGNMENT, vtx_buffer_size);
    }
    if (bd->IndexBufferSize < idx_buffer_size)
    {
        bd->IndexBufferSize = idx_buffer_size;
        free(bd->IndexBuffer);
        bd->IndexBuffer = mc_allocator::memalign(GX2_INDEX_BUFFER_ALIGNMENT, idx_buffer_size);
    }

    // Copy data into continuous buffers
    uint8_t* vtx_dst = (uint8_t*)bd->VertexBuffer;
    uint8_t* idx_dst = (uint8_t*)bd->IndexBuffer;
    for (int n = 0; n < draw_data->CmdListsCount; n++)
    {
        const GHDrawList* cmd_list = draw_data->CmdLists[n];

        memcpy(vtx_dst, cmd_list->VtxBuffer.Data, cmd_list->VtxBuffer.Size * sizeof(GHDrawVert));
        vtx_dst += cmd_list->VtxBuffer.Size * sizeof(GHDrawVert);

        memcpy(idx_dst, cmd_list->IdxBuffer.Data, cmd_list->IdxBuffer.Size * sizeof(GHDrawIdx));
        idx_dst += cmd_list->IdxBuffer.Size * sizeof(GHDrawIdx);
    }

    // Flush memory
    GX2Invalidate(GX2_INVALIDATE_MODE_CPU_ATTRIBUTE_BUFFER, bd->VertexBuffer, vtx_buffer_size);
    GX2Invalidate(GX2_INVALIDATE_MODE_CPU, bd->IndexBuffer, idx_buffer_size);

    GX2SetAttribBuffer(0, vtx_buffer_size, sizeof(GHDrawVert), bd->VertexBuffer);

    // Render command lists
    // (Because we merged all buffers into a single one, we maintain our own offset into them)
    int global_vtx_offset = 0;
    int global_idx_offset = 0;
    for (int n = 0; n < draw_data->CmdListsCount; n++)
    {
        const GHDrawList* cmd_list = draw_data->CmdLists[n];

        for (int cmd_i = 0; cmd_i < cmd_list->CmdBuffer.Size; cmd_i++)
        {
            const GHDrawCmd* pcmd = &cmd_list->CmdBuffer[cmd_i];
            if (pcmd->UserCallback != NULL)
            {
                // User callback, registered via GHDrawList::AddCallback()
                // (GHDrawCallback_ResetRenderState is a special callback value used by the user to request the renderer to reset render state.)
                if (pcmd->UserCallback == GHDrawCallback_ResetRenderState)
                    GHUI_ImplGX2_SetupRenderState(draw_data, fb_width, fb_height);
                else
                    pcmd->UserCallback(cmd_list, pcmd);
            }
            else
            {
                // Project scissor/clipping rectangles into framebuffer space
                GHVec2 clip_min((pcmd->ClipRect.x - clip_off.x) * clip_scale.x, (pcmd->ClipRect.y - clip_off.y) * clip_scale.y);
                GHVec2 clip_max((pcmd->ClipRect.z - clip_off.x) * clip_scale.x, (pcmd->ClipRect.w - clip_off.y) * clip_scale.y);
                if (clip_max.x <= clip_min.x || clip_max.y <= clip_min.y)
                    continue;

                // Discard invalid draws to avoid GPU crash
                if (clip_min.x < 0.0f || clip_min.y < 0.0f || clip_max.x > fb_width || clip_max.y > fb_height || !pcmd->ElemCount)
                    continue;

                // Apply scissor/clipping rectangle
                GX2SetScissor((uint32_t)clip_min.x, (uint32_t)clip_min.y, (uint32_t)(clip_max.x - clip_min.x), (uint32_t)(clip_max.y - clip_min.y));

                // Bind texture, Draw
                GHUI_ImplGX2_Texture* tex = (GHUI_ImplGX2_Texture*) pcmd->GetTexID();
                GH_ASSERT(tex && "TextureID cannot be NULL");

                GX2SetPixelTexture(tex->Texture, 0);
                GX2SetPixelSampler(tex->Sampler, 0);

                GX2DrawIndexedEx(GX2_PRIMITIVE_MODE_TRIANGLES, pcmd->ElemCount,
                    sizeof(GHDrawIdx) == 2 ? GX2_INDEX_TYPE_U16 : GX2_INDEX_TYPE_U32,
                    (uint8_t*) bd->IndexBuffer + (pcmd->IdxOffset + global_idx_offset) * sizeof(GHDrawIdx),
                    global_vtx_offset + pcmd->VtxOffset, 1);
            }
        }
        global_idx_offset += cmd_list->IdxBuffer.Size;
        global_vtx_offset += cmd_list->VtxBuffer.Size;
    }
}

bool GHUI_ImplGX2_CreateFontsTexture()
{
    DEBUG_FUNCTION_LINE("GHUI_ImplGX2_CreateFontsTexture()");

    GHUIIO& io = GHUI::GetIO();
    GHUI_ImplGX2_Data* bd = GHUI_ImplGX2_GetBackendData();

    DEBUG_FUNCTION_LINE("GHUI_ImplGX2_GetBackendData()");

    if (bd->FontTexture)
    {
        DEBUG_FUNCTION_LINE("bd->FontTexture");
        return false;
    }

    DEBUG_FUNCTION_LINE("bd->FontTexture");

    // Build texture atlas
    unsigned char* src_pixels;
    int width, height;
    io.Fonts->GetTexDataAsRGBA32(&src_pixels, &width, &height);   // Load as RGBA 32-bit (75% of the memory is wasted, but default font is so small) because it is more likely to be compatible with user's existing shaders.

    DEBUG_FUNCTION_LINE("GetTexDataAsRGBA32()");

    bd->FontTexture = GH_NEW(GHUI_ImplGX2_Texture)();

    GX2Texture* tex = GH_NEW(GX2Texture)();
    memset(tex, 0, sizeof(GX2Texture));
    bd->FontTexture->Texture = tex;

    tex->surface.dim = GX2_SURFACE_DIM_TEXTURE_2D;
    tex->surface.use = GX2_SURFACE_USE_TEXTURE;
    tex->surface.width = width;
    tex->surface.height = height;
    tex->surface.depth = 1;
    tex->surface.mipLevels = 1;
    tex->surface.format = GX2_SURFACE_FORMAT_UNORM_R8_G8_B8_A8;
    tex->surface.aa = GX2_AA_MODE1X;
    tex->surface.tileMode = GX2_TILE_MODE_LINEAR_ALIGNED;
    tex->viewNumSlices = 1;
    tex->viewNumMips = 1;
    // swapped for endianness
    tex->compMap = GX2_COMP_MAP(GX2_SQ_SEL_A, GX2_SQ_SEL_B, GX2_SQ_SEL_G, GX2_SQ_SEL_R);
    DEBUG_FUNCTION_LINE("surface");

    GX2RCreateSurface(&tex->surface, GX2R_RESOURCE_BIND_TEXTURE | GX2R_RESOURCE_USAGE_CPU_WRITE | GX2R_RESOURCE_USAGE_GPU_READ);
    DEBUG_FUNCTION_LINE("GX2RCreateSurface()");
    GX2InitTextureRegs(tex);
    DEBUG_FUNCTION_LINE("GX2InitTextureRegs()");

    unsigned char* dst_pixels = (unsigned char*) GX2RLockSurfaceEx(&tex->surface, 0, GX2R_RESOURCE_BIND_NONE);

    DEBUG_FUNCTION_LINE("GX2RLockSurfaceEx()");

    for (int y = 0; y < height; y++) {
        memcpy(dst_pixels + (y * tex->surface.pitch * 4), src_pixels + (y * width * 4), width * 4);
    }

    GX2RUnlockSurfaceEx(&tex->surface, 0, GX2R_RESOURCE_BIND_NONE);
    DEBUG_FUNCTION_LINE("GX2RUnlockSurfaceEx()");

    bd->FontTexture->Sampler = GH_NEW(GX2Sampler)();
    GX2InitSampler(bd->FontTexture->Sampler, GX2_TEX_CLAMP_MODE_CLAMP, GX2_TEX_XY_FILTER_MODE_LINEAR);
    DEBUG_FUNCTION_LINE("GX2InitSampler()");

    // Store our identifier
    io.Fonts->SetTexID((GHTextureID) bd->FontTexture);

    return true;
}

void GHUI_ImplGX2_DestroyFontsTexture()
{
    GHUIIO& io = GHUI::GetIO();
    GHUI_ImplGX2_Data* bd = GHUI_ImplGX2_GetBackendData();
    if (bd->FontTexture)
    {
        GX2RDestroySurfaceEx(&bd->FontTexture->Texture->surface, GX2R_RESOURCE_BIND_NONE);
        io.Fonts->SetTexID(0);
        GH_DELETE(bd->FontTexture->Texture);
        GH_DELETE(bd->FontTexture->Sampler);
        GH_DELETE(bd->FontTexture);
        bd->FontTexture = NULL;
    }
}

bool    GHUI_ImplGX2_CreateDeviceObjects()
{
    DEBUG_FUNCTION_LINE("Start GHUI_ImplGX2_CreateDeviceObjects() %p %x", shader_gsh, *shader_gsh);
    GHUI_ImplGX2_Data* bd = GHUI_ImplGX2_GetBackendData();
    DEBUG_FUNCTION_LINE("GHUI_ImplGX2_GetBackendData()");
    bd->ShaderGroup = GH_NEW(WHBGfxShaderGroup)();

    if (!WHBGfxLoadGFDShaderGroup(bd->ShaderGroup, 0, shader_gsh))
    {
        DEBUG_FUNCTION_LINE("!WHBGfxLoadGFDShaderGroup()");
        GH_DELETE(bd->ShaderGroup);
        return false;
    }
    DEBUG_FUNCTION_LINE("WHBGfxLoadGFDShaderGroup()");

    if (!WHBGfxInitShaderAttribute(bd->ShaderGroup, "Position", 0, 0, GX2_ATTRIB_FORMAT_FLOAT_32_32)) return false;
    if (!WHBGfxInitShaderAttribute(bd->ShaderGroup, "UV", 0, 8, GX2_ATTRIB_FORMAT_FLOAT_32_32)) return false;
    if (!WHBGfxInitShaderAttribute(bd->ShaderGroup, "Color", 0, 16, GX2_ATTRIB_TYPE_8_8_8_8)) return false;
    DEBUG_FUNCTION_LINE("WHBGfxInitShaderAttribute()");

    if (!WHBGfxInitFetchShader(bd->ShaderGroup))
    {
        GH_DELETE(bd->ShaderGroup);
        return false;
    }
    DEBUG_FUNCTION_LINE("InitFetchShader...");

    void *fetchShader_program = mc_allocator::memalign(GX2_SHADER_PROGRAM_ALIGNMENT, bd->ShaderGroup->fetchShader.size);
    memcpy(fetchShader_program, bd->ShaderGroup->fetchShader.program, bd->ShaderGroup->fetchShader.size);
    bd->ShaderGroup->fetchShader.program = fetchShader_program;
    GX2Invalidate(GX2_INVALIDATE_MODE_CPU_SHADER, bd->ShaderGroup->fetchShader.program, bd->ShaderGroup->fetchShader.size);

    DEBUG_FUNCTION_LINE("GX2Invalidate()");

    GHUI_ImplGX2_CreateFontsTexture();
    DEBUG_FUNCTION_LINE("GHUI_ImplGX2_CreateFontsTexture()");

    return true;
}

void    GHUI_ImplGX2_DestroyDeviceObjects()
{
    GHUI_ImplGX2_Data* bd = GHUI_ImplGX2_GetBackendData();

    free(bd->VertexBuffer);
    bd->VertexBuffer = NULL;

    free(bd->IndexBuffer);
    bd->IndexBuffer = NULL;

    WHBGfxFreeShaderGroup(bd->ShaderGroup);
    GH_DELETE(bd->ShaderGroup);
    bd->ShaderGroup = NULL;

    GHUI_ImplGX2_DestroyFontsTexture();
}
