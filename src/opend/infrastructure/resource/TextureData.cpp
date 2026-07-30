#include "TextureData.h"

#include <opend/ui/ghui/backends/ghui_impl_gx2.h>
#include <opend/ui/ghui/ghui.h>

TextureData *TextureData::ghTextureDataToTextureData(GHTextureData *ghResourceData)
{
    if (!ghResourceData)
        return nullptr;
    return (TextureData *) ghResourceData->getTextureData();
}

GHTextureID TextureData::createGHTextureID(void *textureData)
{
    TextureData *texData = (TextureData *) textureData;
    if (!texData)
        return nullptr;
    GHUI_ImplGX2_Texture *ghUITexture = new GHUI_ImplGX2_Texture;
    ghUITexture->Texture = texData->texture;
    ghUITexture->Sampler = texData->sampler;
    return (GHTextureID) ghUITexture;
}

GHTextureID TextureData::createGHTextureID()
{
    GHUI_ImplGX2_Texture *ghUITexture = new GHUI_ImplGX2_Texture;
    ghUITexture->Texture = texture;
    ghUITexture->Sampler = sampler;
    return (GHTextureID) ghUITexture;
}

void TextureData::init()
{
    texture = nullptr;
    sampler = nullptr;
    memoryType = eMemTypeMEM2;
    isEmpty = true;
    isLoading = false;
}