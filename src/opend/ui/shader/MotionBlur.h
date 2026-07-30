#pragma once

//#include <whb/gfx.h>
//#include <gx2/clear.h>
//#include <gx2/mem.h>
//#include <gx2/registers.h>
//#include <gx2/sampler.h>
//#include <gx2/state.h>
//#include <gx2/swap.h>
//#include <gx2/texture.h>
//
//#include <utils/logger.h>
//#include <tcpgecko/libs/gx2/GX2InitTexture.h>
//
//extern unsigned char *motionblur_shader_gsh;
//WHBGfxShaderGroup* ShaderGroup{nullptr};
//GX2PixelShader motionBlurShader;
//GX2Texture colorTexture;
//GX2Texture velocityTexture;

void MotionBlurInit() {
//    ShaderGroup = new WHBGfxShaderGroup;
//    if (!WHBGfxLoadGFDShaderGroup(ShaderGroup, 0, motionblur_shader_gsh))
//    {
//        DEBUG_FUNCTION_LINE("!WHBGfxLoadGFDShaderGroup");
//        delete ShaderGroup;
//        ShaderGroup = nullptr;
//        return;
//    }
//    // カラーバッファーの設定
//    GX2InitTexture(&colorTexture, 1280, 720, 0, 0, GX2_SURFACE_FORMAT_UNORM_R8_G8_B8_A8, GX2_SURFACE_DIM_TEXTURE_2D, GX2_TILE_MODE_LINEAR_ALIGNED);
//    
//    // 速度バッファーの設定 (速度情報を保存する)
//    GX2InitTexture(&velocityTexture, 1280, 720, 0, 0, GX2_SURFACE_FORMAT_FLOAT_R16_G16, GX2_SURFACE_DIM_TEXTURE_2D, GX2_TILE_MODE_LINEAR_ALIGNED);
}

void MotionBlurDraw()
{
//    if(!ShaderGroup) return;
//    // drc
//    //GX2ColorBuffer *sourceBuffer = mc::Renderer::GetInstance()->GetColorBufferDRC();
//    //auto texData = (TextureData*)getGHFW().createTextureData(&mc::Renderer::GetInstance()->GetColorBufferDRC()->surface)->getTextureData();
//
//    GX2SetPixelShader(ShaderGroup->pixelShader);
//
//    GX2SetPixelTexture(&colorTexture, 0);   // 現在のフレーム
//    GX2SetPixelTexture(&velocityTexture, 1); // 速度バッファー
}
