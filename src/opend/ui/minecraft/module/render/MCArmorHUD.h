#if OPEND_EDITION == OPEND_EDITION_DEV
#pragma once
#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/client/file/File.hpp>
#include <libs/mc/client/file/FileInputStream.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/container/Inventory.hpp>
#include <libs/mc/item/Items.hpp>
#include <libs/mc/item/Items.hpp>
#include <libs/mc/item/ItemInstance.hpp>
#include <libs/mc/rendering/TextureAtlasSprite.hpp>
#include <libs/mc/rendering/Renderer.hpp>

#include <opend/infrastructure/resource/TextureData.h>
#include <opend/grape_hyacinth/GHFW.h>
#include <opend/ui/ghui/ghui.h>

#include "../../../interfaces/module/OpenDOverlayModule.h"

class OpenD;

class MCArmorHUD : public OpenDOverlayModule
{
private:
    bool initialized = false;
    GHTextureData *m_ghTextureData[2];

    float backgroundColor[4] = {0.0f, 0.0f, 0.0f, 0.5f};
    float scale = 50.0f;
    float padding = 25.0f;
    float rounding = 0.0f;
    bool vertical = false;
    bool damage = true;
    
public:
    MCArmorHUD(OpenD *opend)
        : OpenDOverlayModule(opend, ("ArmorHUD"), OPEN_D_MESSAGE_RENDER_ARMOR_HUD, OPEN_D_TEXTURE_NULL)
    {
    }

    ~MCArmorHUD()
    {
        ReleaseTexture(&m_ghTextureData[0]);
        ReleaseTexture(&m_ghTextureData[1]);
    }

    void ModuleConfigMenu() override
    {
        OpenDOverlayModule::ModuleConfigMenu();
        GHUI::ColorEdit4("BackgroundColor", backgroundColor, GHUIColorEditFlags_NoInputs);
        GHUI::SliderFloat("Scale", &scale, 0.0f, 100.0f);
        GHUI::SliderFloat("Rounding", &rounding, 0.0f, 10.0f);
        GHUI::ToggleSwitch("Vertical", &vertical);
        GHUI::ToggleSwitch("Show Damage", &damage);

        InsertConfig("background_color", (int) uint(GHColor(backgroundColor[0], backgroundColor[1], backgroundColor[2], backgroundColor[3])));
        InsertConfig("scale", scale);
        InsertConfig("rounding", rounding);
        InsertConfig("vertical", vertical);
        InsertConfig("damage", damage);
    }

    void SyncConfig(toml::table &config) override
    {
        OpenDOverlayModule::SyncConfig(config);
        
        auto ibackgroundColor = GetConfig("background_color", (int) uint(GHColor(backgroundColor[0], backgroundColor[1], backgroundColor[2], backgroundColor[3])));
        GHVec4 v4backgroundColor = GHColor(ibackgroundColor);
        backgroundColor[0] = v4backgroundColor.x; backgroundColor[1] = v4backgroundColor.y;
        backgroundColor[2] = v4backgroundColor.z; backgroundColor[3] = v4backgroundColor.w;

        scale = GetConfig("scale", 50.0f);
        rounding = GetConfig("rounding", 0.0f);
        vertical = GetConfig("vertical", false);
        damage = GetConfig("damage", true);
    }

    bool LoadTexture(const mstd::wstring &path, GHTextureData **ghTextureData)
    {
        mc::File file(path);
        if (!file.exists())
            return false;
        
        mc::Renderer *renderer = mc::Renderer::instance;
        if (!renderer)
            return false;
        
        mc::FileInputStream in(file);
        int size = in.filesize();
        unsigned char *buffer = reinterpret_cast<unsigned char*>(renderer->MemoryAllocMEM2(size + 1, 64));
        for (int i = 0; i < size; i++)
            buffer[i] = in.read();
        in.close();

        if (buffer)
        {
            *ghTextureData = opend->getGHFW().createTextureData(buffer, size);
            renderer->MemoryFreeMEM2(buffer);
            return true;
        }
        return false;
    }

    bool ReleaseTexture(GHTextureData **ghTextureData)
    {
        if (*ghTextureData)
        {
            delete *ghTextureData;
            *ghTextureData = nullptr;
            return true;
        }
        return false;
    }

    void Main() override
    {
        if (!IsEnable())
            return;
        
        if (IsActive())
        {
            if (IsEnable())
                kernel_write_value(0x02E9B15C, 0x4E800020);
            else
                kernel_write_value(0x02E9B15C, 0x7C0802A6);
        }
        DisableActive();

        if (!initialized)
        {
            LoadTexture(L"Common/res/TitleUpdate/res/items.png", &m_ghTextureData[0]);
            LoadTexture(L"Common/res/TitleUpdate/res/terrain.png", &m_ghTextureData[1]);
            initialized = true;
        }

        if (!m_ghTextureData[0] || !m_ghTextureData[1])
            return;

        auto drawHUD = [&]() {
            mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
            if (!minecraft)
                return;
            
            mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
            if (!me)
                return;

            GHDrawList *drawList = GHUI::GetFormDrawList();

            GHVec2 hudPos = GHUI::GetFormPos();
            
            for (int i = 0; i < 4; i++)
            {
                mc_boost::shared_ptr<mc::ItemInstance> itemInstance = me->inventory->getArmor(3 - i);
                if (itemInstance->isEmpty())
                    continue;

                mc::Item *item = itemInstance->getItem();
                if (!item)
                    continue;
                
                mc::TextureAtlasSprite *sprite = item->invoke_getIcon(itemInstance);
                if (!sprite)
                    continue;
                
                float u0 = sprite->getU0(true);
                float v0 = sprite->getV0(true);
                float u1 = sprite->getU1(true);
                float v1 = sprite->getV1(true);

                GHVec2 armorPosOffset;
                if (vertical) armorPosOffset.y = scale * i;
                else          armorPosOffset.x = scale * i;

                GHTextureData *ghTextureData = m_ghTextureData[item->isItemABlock() ? 1 : 0];

                if (void *textureData = ghTextureData->getTextureData())
                {
                    GHTextureID textureID = (GHTextureID) textureData;
                    GHVec2 imageSize(scale, scale);
                    GHVec2 imageMinPos = hudPos + armorPosOffset;
                    GHVec2 imageMaxPos = hudPos + armorPosOffset + imageSize;
                    drawList->AddImage(textureID, imageMinPos, imageMaxPos, {u0, v0}, {u1, v1});
                }

                if (damage && itemInstance->isDamageableItem() && itemInstance->isDamaged())
                {
                    int maxDamage = itemInstance->getMaxDamage();
                    int currentDamage = itemInstance->getAuxValue();
                    int durability = maxDamage - currentDamage;
                    if (maxDamage > 0)
                    {
                        float durabilityPercent = (float) durability / (float) maxDamage;
                        GHColor barColor = GHColor::HSV(durabilityPercent * 0.33f, 1.0f, 1.0f);

                        float barPadding = 0.1f * scale;
                        GHVec2 barMinPos = hudPos + armorPosOffset + GHVec2(barPadding, scale);
                        GHVec2 barMaxPos = hudPos + armorPosOffset + GHVec2(scale * durabilityPercent - barPadding, scale + scale * 0.05);
                        drawList->AddRectFilled(barMinPos, barMaxPos, barColor, rounding * 2.0f);
                    }
                }
            }
        };

        GHVec2 hudSize(scale, scale);
        if (vertical) hudSize.y *= 4.0f;
        else          hudSize.x *= 4.0f;
        if (damage) hudSize.y += 0.1 * scale; // bottom padding

        Overlay("armor_hud", drawHUD, hudSize,
                uint(GHColor(backgroundColor[0], backgroundColor[1], backgroundColor[2], backgroundColor[3])),
                {10.0f, 10.0f}, rounding);
    }
};
#else
#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCArmorHUD : public OpenDToggleModule
{
public:
    inline MCArmorHUD(OpenD *opend)
        : OpenDToggleModule(opend, ("ArmorHUD"), OPEN_D_MESSAGE_RENDER_ARMOR_HUD, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        if (IsEnable())
            kernel_write_value(0x02E9B1B0, 0x7FE4FB78);
        else if (IsActive())
            kernel_write_value(0x02E9B1B0, 0x7FC4F378);
        DisableActive();
    }
};
#endif
