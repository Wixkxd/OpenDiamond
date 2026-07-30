#include "TextureDataDevice.h"

#include <mutex>
#include <thread>

#include <malloc.h>

#include <gx2/draw.h>
#include <gx2/event.h>
#include <gx2/mem.h>
#include <gx2/registers.h>
#include <gx2/state.h>
#include <gx2/swap.h>
#include <gx2/utils.h>
#include <gx2r/surface.h>

#include <libs/mc/internal/mc_allocator.h>
#include <libs/stb_image.h>
#include <libs/stb_image_write.h>

#include <tcpgecko/libs/gx2/GX2InitTexture.h>

#include <utils/logger.h>

bool TextureDataDevice::empty(GHTextureData *ghTextureData)
{
    if (!ghTextureData)
        return true;
    if (!TextureData::ghTextureDataToTextureData(ghTextureData))
        return true;
    return TextureData::ghTextureDataToTextureData(ghTextureData)->isEmpty;
}

void convertImg(GHTextureData *ghTextureData, std::vector<char> &imgBuffer, int imgType, int quality)
{
    auto surface = &((TextureData *) ghTextureData->getTextureData())->texture->surface;

    if (!surface || !surface->image)
    {
        DEBUG_FUNCTION_LINE("Invalid GX2Surface pointer or no image data.");
        return;
    }

    // 対応フォーマットの確認
    if (surface->format != GX2_SURFACE_FORMAT_UNORM_R8_G8_B8_A8)
    {
        DEBUG_FUNCTION_LINE("Unsupported surface format. Only RGBA8 is supported.");
        return;
    }

    // 画像情報
    uint32_t width = surface->width;
    uint32_t height = surface->height;
    uint32_t pitch = surface->pitch; // pitch はピクセル数単位

    // GPUメモリからデータをコピー
    GX2Invalidate(GX2_INVALIDATE_MODE_CPU | GX2_INVALIDATE_MODE_COLOR_BUFFER, surface->image, surface->imageSize);

    // ピクセルデータを RGB データに変換
    uint8_t *buffer = (uint8_t *) GX2RLockSurfaceEx(surface, 0, GX2R_RESOURCE_BIND_NONE);
    GX2DrawDone();
    std::vector<uint8_t> imageData(width * height * 3); // RGB フォーマット用バッファ

    for (uint32_t y = 0; y < height; ++y)
    {
        for (uint32_t x = 0; x < width; ++x)
        {
            // ピクセルを取得
            uint32_t pixelIndex = (y * pitch + x) * 4; // RGBA の場合1ピクセル = 4バイト
            uint8_t r = buffer[pixelIndex + 0];
            uint8_t g = buffer[pixelIndex + 1];
            uint8_t b = buffer[pixelIndex + 2];

            // RGB データを設定 (stb_image_write は RGB フォーマットを想定)
            size_t index = (y * width + x) * 3;
            imageData[index + 0] = r;
            imageData[index + 1] = g;
            imageData[index + 2] = b;
        }
    }

    // PNG として保存
    auto WriteToVector = [](void *context, void *data, int size) {
        auto *buffer = static_cast<std::vector<char> *>(context);
        buffer->insert(buffer->end(), static_cast<char *>(data), static_cast<char *>(data) + size);
    };

    bool success{false};

    if (imgType == 0)
    {
        success = stbi_write_jpg_to_func(
                          WriteToVector,    // カスタム書き込み関数
                          &imgBuffer,       // コンテキストとしてバッファを渡す
                          width,            // 画像の幅
                          height,           // 画像の高さ
                          3,                // チャンネル数 (RGB=3)
                          imageData.data(), // ピクセルデータ
                          quality           // quality
                          ) != 0;
    }
    else if (imgType == 1)
    {
        success = stbi_write_png_to_func(
                          WriteToVector,    // カスタム書き込み関数
                          &imgBuffer,       // コンテキストとしてバッファを渡す
                          width,            // 画像の幅
                          height,           // 画像の高さ
                          3,                // チャンネル数 (RGB=3)
                          imageData.data(), // ピクセルデータ
                          width * 3         // 1行のバイト数 (幅 × 3バイト)
                          ) != 0;
    }

    if (!success)
    {
        DEBUG_FUNCTION_LINE("Failed to encode %s to memory.", imgType == 0 ? "JPG" : imgType == 1 ? "PNG"
                                                                                                  : "NULL");
    }
    else
    {
        DEBUG_FUNCTION_LINE("Successfully encoded %s to memory. Buffer size: %d bytes.", imgType == 0 ? "JPG" : imgType == 1 ? "PNG"
                                                                                                                             : "NULL",
                            imgBuffer.size());
    }
}

void TextureDataDevice::convertJpg(GHTextureData *ghTextureData, std::vector<char> &jpgBuffer, int quality)
{
    convertImg(ghTextureData, jpgBuffer, 0, quality);
}

void TextureDataDevice::convertPng(GHTextureData *ghTextureData, std::vector<char> &pngBuffer)
{
    convertImg(ghTextureData, pngBuffer, 1, 0);
}

unsigned int TextureDataDevice::getWidth(GHTextureData *ghTextureData)
{
    if (!ghTextureData)
        return 0;
    if (!TextureData::ghTextureDataToTextureData(ghTextureData))
        return 0;
    if (TextureData::ghTextureDataToTextureData(ghTextureData)->isEmpty)
        return 0;
    return TextureData::ghTextureDataToTextureData(ghTextureData)->texture->surface.width;
}

unsigned int TextureDataDevice::getHeight(GHTextureData *ghTextureData)
{
    if (!ghTextureData)
        return 0;
    if (!TextureData::ghTextureDataToTextureData(ghTextureData))
        return 0;
    if (TextureData::ghTextureDataToTextureData(ghTextureData)->isEmpty)
        return 0;
    return TextureData::ghTextureDataToTextureData(ghTextureData)->texture->surface.height;
}

unsigned int TextureDataDevice::getPitch(GHTextureData *ghTextureData)
{
    if (!ghTextureData)
        return 0;
    if (!TextureData::ghTextureDataToTextureData(ghTextureData))
        return 0;
    if (TextureData::ghTextureDataToTextureData(ghTextureData)->isEmpty)
        return 0;
    return TextureData::ghTextureDataToTextureData(ghTextureData)->texture->surface.pitch;
}

unsigned int TextureDataDevice::getFormat(GHTextureData *ghTextureData)
{
    if (!ghTextureData)
        return GX2_SURFACE_FORMAT_INVALID;
    if (!TextureData::ghTextureDataToTextureData(ghTextureData))
        return GX2_SURFACE_FORMAT_INVALID;
    if (TextureData::ghTextureDataToTextureData(ghTextureData)->isEmpty)
        return GX2_SURFACE_FORMAT_INVALID;
    return (unsigned int) TextureData::ghTextureDataToTextureData(ghTextureData)->texture->surface.format;
}

unsigned int TextureDataDevice::getImageSize(GHTextureData *ghTextureData)
{
    if (!ghTextureData)
        return 0;
    if (!TextureData::ghTextureDataToTextureData(ghTextureData))
        return 0;
    if (TextureData::ghTextureDataToTextureData(ghTextureData)->isEmpty)
        return 0;
    return TextureData::ghTextureDataToTextureData(ghTextureData)->texture->surface.imageSize;
}

void *TextureDataDevice::getImage(GHTextureData *ghTextureData)
{
    if (!ghTextureData)
        return nullptr;
    if (!TextureData::ghTextureDataToTextureData(ghTextureData))
        return nullptr;
    if (TextureData::ghTextureDataToTextureData(ghTextureData)->isEmpty)
        return nullptr;
    return TextureData::ghTextureDataToTextureData(ghTextureData)->texture->surface.image;
}

unsigned int TextureDataDevice::getAlignment(GHTextureData *ghTextureData)
{
    if (!ghTextureData)
        return 0;
    if (!TextureData::ghTextureDataToTextureData(ghTextureData))
        return 0;
    if (TextureData::ghTextureDataToTextureData(ghTextureData)->isEmpty)
        return 0;
    return TextureData::ghTextureDataToTextureData(ghTextureData)->texture->surface.alignment;
}

void TextureDataDevice::init(GHTextureData *ghTextureData, void *image, unsigned int imageSize, unsigned int format, unsigned int clampMode)
{
    DEBUG_FUNCTION_LINE("TextureDataDevice::init");

    if (!ghTextureData)
        return;

    if (!image || (imageSize < 8))
        return;

    ghTextureData->setTextureData((void *) (new TextureData));

    releaseData(TextureData::ghTextureDataToTextureData(ghTextureData));

    int width, height, channels;
    unsigned char *stbImg = stbi_load_from_memory((const unsigned char *) image, imageSize, &width, &height, &channels, STBI_rgb_alpha);
    if (!stbImg)
    {
        return;
    }

    GX2Texture *tex = new (mc_allocator::malloc(sizeof(GX2Texture))) GX2Texture;
    memset(tex, 0, sizeof(GX2Texture));

    GX2InitTexture(tex, width, height, 1, 1, GX2_SURFACE_FORMAT_UNORM_R8_G8_B8_A8, GX2_SURFACE_DIM_TEXTURE_2D, GX2_TILE_MODE_LINEAR_ALIGNED);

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
    tex->compMap = GX2_COMP_MAP(GX2_SQ_SEL_R, GX2_SQ_SEL_G, GX2_SQ_SEL_B, GX2_SQ_SEL_A);
    DEBUG_FUNCTION_LINE("surface");

    GX2RCreateSurface(&tex->surface, GX2R_RESOURCE_BIND_TEXTURE | GX2R_RESOURCE_USAGE_CPU_WRITE | GX2R_RESOURCE_USAGE_GPU_READ);
    DEBUG_FUNCTION_LINE("GX2RCreateSurface()");
    GX2InitTextureRegs(tex);
    DEBUG_FUNCTION_LINE("GX2InitTextureRegs()");

    unsigned char *dst_pixels = (unsigned char *) GX2RLockSurfaceEx(&tex->surface, 0, GX2R_RESOURCE_BIND_NONE);

    DEBUG_FUNCTION_LINE("GX2RLockSurfaceEx()");

    for (int y = 0; y < height; y++)
    {
        memcpy(dst_pixels + (y * tex->surface.pitch * 4), stbImg + (y * width * 4), width * 4);
    }

    DEBUG_FUNCTION_LINE("surface pitch %08X width %08X", tex->surface.pitch, width);

    GX2RUnlockSurfaceEx(&tex->surface, 0, GX2R_RESOURCE_BIND_NONE);
    DEBUG_FUNCTION_LINE("GX2RUnlockSurfaceEx()");

    GX2Sampler *sampler = new (mc_allocator::malloc(sizeof(GX2Sampler))) GX2Sampler;
    GX2InitSampler(sampler, GX2_TEX_CLAMP_MODE_CLAMP, GX2_TEX_XY_FILTER_MODE_POINT);
    DEBUG_FUNCTION_LINE("GX2InitSampler()");

    TextureData *textureData = TextureData::ghTextureDataToTextureData(ghTextureData);
    if (!textureData)
        return;
    DEBUG_FUNCTION_LINE("Success");
    textureData->texture = tex;
    textureData->sampler = sampler;
    textureData->isEmpty = false;

    free(stbImg);
}

void TextureDataDevice::init(GHTextureData *ghTextureData, void *surface)
{
    DEBUG_FUNCTION_LINE("TextureDataDevice::init");

    auto suf = (GX2Surface *) surface;

    if (!ghTextureData || !suf)
        return;

    ghTextureData->setTextureData((void *) (new TextureData));

    releaseData(TextureData::ghTextureDataToTextureData(ghTextureData));

    GX2Texture *tex = new (mc_allocator::malloc(sizeof(GX2Texture))) GX2Texture;
    memset(tex, 0, sizeof(GX2Texture));

    GX2InitTexture(tex, suf->width, suf->height, 1, 1, GX2_SURFACE_FORMAT_UNORM_R8_G8_B8_A8, GX2_SURFACE_DIM_TEXTURE_2D, GX2_TILE_MODE_LINEAR_ALIGNED);

    GX2Flush();
    GX2DrawDone();

    tex->surface.dim = GX2_SURFACE_DIM_TEXTURE_2D;
    tex->surface.use = GX2_SURFACE_USE_TEXTURE;
    tex->surface.width = suf->width;
    tex->surface.height = suf->height;
    tex->surface.depth = 1;
    tex->surface.mipLevels = 1;
    tex->surface.format = GX2_SURFACE_FORMAT_UNORM_R8_G8_B8_A8;
    tex->surface.aa = GX2_AA_MODE1X;
    tex->surface.tileMode = GX2_TILE_MODE_LINEAR_ALIGNED;
    tex->viewNumSlices = 1;
    tex->viewNumMips = 1;
    // swapped for endianness
    tex->compMap = GX2_COMP_MAP(GX2_SQ_SEL_R, GX2_SQ_SEL_G, GX2_SQ_SEL_B, GX2_SQ_SEL_A);
    DEBUG_FUNCTION_LINE("surface");

    GX2RCreateSurface(&tex->surface, GX2R_RESOURCE_BIND_TEXTURE | GX2R_RESOURCE_USAGE_CPU_WRITE | GX2R_RESOURCE_USAGE_GPU_READ);
    DEBUG_FUNCTION_LINE("GX2RCreateSurface()");
    GX2InitTextureRegs(tex);
    DEBUG_FUNCTION_LINE("GX2InitTextureRegs()");

    GX2RLockSurfaceEx(&tex->surface, 0, GX2R_RESOURCE_BIND_NONE);

    DEBUG_FUNCTION_LINE("GX2RLockSurfaceEx()");

    GX2CopySurface(suf, 0, 0, &tex->surface, 0, 0);

    DEBUG_FUNCTION_LINE("surface pitch %08X width %08X", tex->surface.pitch, suf->width);

    GX2RUnlockSurfaceEx(&tex->surface, 0, GX2R_RESOURCE_BIND_NONE);
    DEBUG_FUNCTION_LINE("GX2RUnlockSurfaceEx()");

    GX2Sampler *sampler = new (mc_allocator::malloc(sizeof(GX2Sampler))) GX2Sampler;
    GX2InitSampler(sampler, GX2_TEX_CLAMP_MODE_CLAMP, GX2_TEX_XY_FILTER_MODE_POINT);
    DEBUG_FUNCTION_LINE("GX2InitSampler()");

    TextureData *textureData = TextureData::ghTextureDataToTextureData(ghTextureData);
    if (!textureData)
        return;
    DEBUG_FUNCTION_LINE("Success");
    textureData->texture = tex;
    textureData->sampler = sampler;
    textureData->isEmpty = false;
}

void TextureDataDevice::init(GHTextureData *ghTextureData, void *image, unsigned int imageSize)
{
    init(ghTextureData, image, imageSize, GX2_SURFACE_FORMAT_UNORM_R8_G8_B8_A8, GX2_TEX_CLAMP_MODE_CLAMP);
}

void TextureDataDevice::init(GHTextureData *ghTextureData, void *rgbaUnormRawImage, unsigned int width, unsigned int height)
{
    DEBUG_FUNCTION_LINE("TextureDataDevice::init");

    if (!ghTextureData)
        return;
    
    if (!rgbaUnormRawImage)
    {
        return;
    }

    GX2Texture *tex = new (mc_allocator::malloc(sizeof(GX2Texture))) GX2Texture;
    memset(tex, 0, sizeof(GX2Texture));

    GX2InitTexture(tex, width, height, 1, 1, GX2_SURFACE_FORMAT_UNORM_R8_G8_B8_A8, GX2_SURFACE_DIM_TEXTURE_2D, GX2_TILE_MODE_LINEAR_ALIGNED);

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
    tex->compMap = GX2_COMP_MAP(GX2_SQ_SEL_R, GX2_SQ_SEL_G, GX2_SQ_SEL_B, GX2_SQ_SEL_A);
    DEBUG_FUNCTION_LINE("surface");

    GX2RCreateSurface(&tex->surface, GX2R_RESOURCE_BIND_TEXTURE | GX2R_RESOURCE_USAGE_CPU_WRITE | GX2R_RESOURCE_USAGE_GPU_READ);
    DEBUG_FUNCTION_LINE("GX2RCreateSurface()");
    GX2InitTextureRegs(tex);
    DEBUG_FUNCTION_LINE("GX2InitTextureRegs()");

    unsigned char *dst_pixels = (unsigned char *) GX2RLockSurfaceEx(&tex->surface, 0, GX2R_RESOURCE_BIND_NONE);

    DEBUG_FUNCTION_LINE("GX2RLockSurfaceEx()");

    for (unsigned int y = 0; y < height; y++)
    {
        memcpy(dst_pixels + (y * tex->surface.pitch * 4), (unsigned char *) rgbaUnormRawImage + (y * width * 4), width * 4);
    }

    DEBUG_FUNCTION_LINE("surface pitch %08X width %08X", tex->surface.pitch, width);

    GX2RUnlockSurfaceEx(&tex->surface, 0, GX2R_RESOURCE_BIND_NONE);
    DEBUG_FUNCTION_LINE("GX2RUnlockSurfaceEx()");

    GX2Sampler *sampler = new (mc_allocator::malloc(sizeof(GX2Sampler))) GX2Sampler;
    GX2InitSampler(sampler, GX2_TEX_CLAMP_MODE_CLAMP, GX2_TEX_XY_FILTER_MODE_POINT);
    DEBUG_FUNCTION_LINE("GX2InitSampler()");

    TextureData *textureData = TextureData::ghTextureDataToTextureData(ghTextureData);
    if (!textureData)
        return;
    DEBUG_FUNCTION_LINE("Success");
    textureData->texture = tex;
    textureData->sampler = sampler;
    textureData->isEmpty = false;
}

void TextureDataDevice::deinit(GHTextureData *ghTextureData)
{
    if (!ghTextureData)
        return;
    TextureData *textureData = TextureData::ghTextureDataToTextureData(ghTextureData);
    if (!textureData)
        return;
    releaseData(textureData);
    delete textureData;
}

void TextureDataDevice::initDevice()
{
}

void TextureDataDevice::deinitDevice()
{
}

void TextureDataDevice::releaseData(TextureData *textureData)
{
    if (!textureData)
        return;
    GX2Texture *texture = textureData->texture;
    GX2Sampler *sampler = textureData->sampler;
    if (texture)
    {
        GX2RDestroySurfaceEx(&texture->surface, GX2R_RESOURCE_BIND_TEXTURE);
        delete texture;
        texture = nullptr;
    }
    if (sampler)
    {
        delete sampler;
        sampler = nullptr;
    }
}