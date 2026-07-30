#pragma once

#include <libs/hook/ReplaceFunc.hpp>
#include <libs/mc/mc.h>
#include <libs/mc/rendering/GlStateManager.hpp>
#include <utils/logger.h>

#include "../../ghui/ghui.h"

hook::ReplaceFunc<void, void *, int> Packet_getPacket_Obj;

void Packet_getPacket_Func(void *__this, int id)
{
    DEBUG_FUNCTION_LINE("Packet Id %x", id);
    Packet_getPacket_Obj.real(__this, id);
}

hook::ReplaceFunc<void, void *, mc_boost::shared_ptr<mc::Entity>, int, double, bool> renderChunksHookObj;
GHUIContext *renderChunksHookGhuiContext = nullptr;

void renderChunksHook(void *this__, mc_boost::shared_ptr<mc::Entity> me, int arg3, double arg4, bool arg5)
{
    renderChunksHookObj.real(this__, me, arg3, arg4, arg5);

    // Start the GHUI frame
    GHUI::SetCurrentContext(renderChunksHookGhuiContext);
    GHUI_ImplGX2_NewFrame();
    GHUI::NewFrame();
    GHUI::Begin("GHUI in Minecraft");

    GHUI::End();
    GHUI::Render();
    GHUI_ImplGX2_RenderDrawData(GHUI::GetDrawData());
}

void TestHookPatch()
{
    //Packet_getPacket_Obj.init();
    //Packet_getPacket_Obj.replace(0x02703bd4, Packet_getPacket_Func);
    //GHUI_CHECKVERSION();
    //renderChunksHookGhuiContext = GHUI::CreateContext();
    //GHUI::SetCurrentContext(renderChunksHookGhuiContext);
    //auto io = &GHUI::GetIO(); (void)io;

    //io->ConfigFlags |= GHUIConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls

    // Scale everything by 2 for the Wii U
    //GHUI::GetStyle().ScaleAllSizes(2.0f);
    //io->FontGlobalScale = 1.0f;

    // Setup platform and renderer backends
    //GHUI_ImplWiiU_Init();
    //GHUI_ImplGX2_Init();

    // Setup display sizes and scales
    //io->DisplaySize.x = (float)mc::Renderer::GetInstance()->GetColorBuffer()->surface.width; // set the current display width
    //io->DisplaySize.y = (float)mc::Renderer::GetInstance()->GetColorBuffer()->surface.height; // set the current display height here

    //io->Fonts->AddFontFromFileTTF("fs:/vol/external01/OpenDiamond/res/Fonts/font.ttf", 32.0f, nullptr, io->Fonts->GetGlyphRangesJapanese());
    //renderChunksHookObj.init();
    //renderChunksHookObj.replace(0x031BC358,renderChunksHook);
}