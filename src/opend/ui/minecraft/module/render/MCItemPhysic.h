#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <libs/mc/nbt/CompoundTag.hpp>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"

#include <random>

class OpenD;

class MCItemPhysic : public OpenDToggleModule, public MCHookEvent {
    struct ItemInfo {
        mc::ItemEntity *entity{nullptr};
        float yaw;
    };

    mc_boost::shared_ptr<mc::ItemEntity> *_itemEntity = nullptr;
    float itemRenderYaw = 0.0f;
    float blockRenderYaw = 0.0f;
    
    std::vector<ItemInfo> itemList;

public:
    inline MCItemPhysic(OpenD *opend)
        : OpenDToggleModule(opend, ("ItemPhysic"), OPEN_D_MESSAGE_RENDER_ITEM_PHYSIC, OPEN_D_TEXTURE_NULL) {
    }

    inline mc::ItemEntity *getItemEntity(mc_boost::shared_ptr<mc::ItemEntity> *itemEntity) {
        if (!itemEntity || !(*itemEntity))
            return nullptr;
        return (*itemEntity).get();
    }

    inline ItemInfo *getItemByEntity(mc::ItemEntity *entity) {
        if (!entity)
            return nullptr;
        for (auto &item : itemList) {
            if (item.entity == entity) {
                return &item;
            }
        }
        return nullptr;
    }

    inline void pushItem(mc::ItemEntity *entity, float yaw) {
        if (!entity)
            return;
        if (itemList.size() > 4096)
            itemList.erase(itemList.begin());
        itemList.push_back({entity, yaw});
    }

    inline void Player_reallyDrop_Hook_GetArg(mc::Player *this__, int arg1, mc_boost::shared_ptr<mc::ItemEntity> *droppedItem) override {
        if (!IsEnable() || !this__)
            return;

        mc::ItemEntity *itemEntity = getItemEntity(droppedItem);
        if (!itemEntity)
            return;

        pushItem(itemEntity, this__->yaw);
    }

    inline void ItemEntityRenderer_renderItemBillboard_Hook_GetArg(void *this__, mc_boost::shared_ptr<mc::ItemEntity>* itemEntity, mc::TextureAtlasSprite* textureAtlasSprite, int arg1, float arg2, float arg3, float arg4, float arg5) override
    {
        if (!IsEnable())
            return;

        mc::ItemEntity *item = getItemEntity(itemEntity);
        if (!item)
            return;

        if(auto info = getItemByEntity(item)) {
            itemRenderYaw = info->yaw;
        } else {
            float yaw = (float)(std::atan2(item->motion.z, item->motion.x) * (180.0 / M_PI)) - 90.0f;

            pushItem(item, yaw);
            itemRenderYaw = yaw;
        }
    }

    inline void renderItemBillboard_Hook_Call()
    {
        if (IsEnable()) 
        {
            mc::GlStateManager::rotatef(90.0f,1.0f,0.0f,0.0f);
            mc::GlStateManager::rotatef(itemRenderYaw,0.0f,0.0f,1.0f);
            mc::GlStateManager::translatef(0.0f,-0.25f,0.2f);
        }
    }

    inline void ItemEntityRenderer_render_Hook_GetArg(void* this__, mc_boost::shared_ptr<mc::Entity> *entity, double arg1, double arg2, double arg3, float arg4, float arg5) override
    {
        if (!IsEnable() || !entity || !(*entity) || !mc::Entity::instanceof(*entity, mc::ItemEntity::GetType()))
            return;

        auto itemEntity = static_cast<mc::ItemEntity*>((*entity).get());
        if(auto info = getItemByEntity(itemEntity)) {
            blockRenderYaw = info->yaw;
        } else {
            float yaw = (float)(std::atan2(itemEntity->motion.z, itemEntity->motion.x) * (180.0 / M_PI)) - 90.0f;

            pushItem(itemEntity, yaw);
            blockRenderYaw = yaw;
        }
    }

    inline void ItemEntityRenderer__render_Hook_Call()
    {
        if (IsEnable()) 
        {
            mc::GlStateManager::rotatef(90.0f,1.0f,0.0f,0.0f);
            mc::GlStateManager::rotatef(blockRenderYaw,0.0f,0.0f,1.0f);
        }
    }

    inline void checkItemExist() {
        if(!mc::Minecraft::GetInstance()->thePlayer) return;

        if((int)itemList.size() > 4096) {
            itemList.erase(itemList.begin());
        }
    }

    inline void Main() override
    {
        checkItemExist();

        if (IsEnable()) {
            kernel_write_value(0x03168D50, 0x60000000); //アイテムとブロックの浮くモーションを無効化
            kernel_write_value(0x03168DBC, 0xFD606890); //アイテムとブロックへの初期heightの加算を無効化
            kernel_write_value(0x031690F8, 0x60000000); //ブロックの回転モーションを無効化
            kernel_write_value(0x03167640, 0x60000000); //アイテムの回転モーションを無効化
        } else if (IsActive()) {
            kernel_write_value(0x03168D50, 0xEC0BD82A);
            kernel_write_value(0x03168DBC, 0xED6DD02A);
            kernel_write_value(0x031690F8, 0x4E800421);
            kernel_write_value(0x03167640, 0x4E800421);
        }
        DisableActive();
    }
};
