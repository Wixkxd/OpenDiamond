#pragma once

#include <functional>

#include <gx2/sampler.h>
#include <gx2/texture.h>

#include <opend/grape_hyacinth/datas/GHTextureData.h>

typedef void *GHTextureID;

struct TextureData
{
    GX2Texture *texture = nullptr;
    GX2Sampler *sampler = nullptr;
    enum eMemoryTypes
    {
        eMemTypeMEM2,
        eMemTypeMEM1,
        eMemTypeMEMBucket
    };
    unsigned char memoryType = eMemTypeMEM2;

    bool isEmpty = true;
    bool isLoading = false;

    static TextureData *ghTextureDataToTextureData(GHTextureData *ghResourceData);
    static GHTextureID createGHTextureID(void *textureData);

    GHTextureID createGHTextureID();
    void init();
};