#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>
#include <chrono>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCNoDynamicFov : public OpenDToggleModule
{
    bool isChangeFovExecuted = false;
    bool isZoomExecuted = false;
    bool prevChangeFovState = false;
    bool prevZoomState = false;
    std::chrono::steady_clock::time_point lastStateChangeTime;
    bool stateJustChanged = false;
    
public:
    inline MCNoDynamicFov(OpenD *opend)
        : OpenDToggleModule(opend, ("NoDynamicFOV"), OPEN_D_MESSAGE_RENDER_NO_DYNAMIC_FOV, OPEN_D_TEXTURE_NULL)
    {
        lastStateChangeTime = std::chrono::steady_clock::now();
    }

    inline void SyncConfig(toml::table &config) override
    {
    }

    inline void Main() override
    {
        if(opend->getToggleModule().count("ChangeFov")){
            bool currentChangeFovState = opend->getToggleModule().at("ChangeFov")->IsEnable();
            
            if(currentChangeFovState != prevChangeFovState){
                kernel_write_value(0x030FCA14, 0x7C0802A6);
                DEBUG_FUNCTION_LINE("ChangeFov state changed");
                prevChangeFovState = currentChangeFovState;
                lastStateChangeTime = std::chrono::steady_clock::now();
                stateJustChanged = true;
                return;
            }
        }
        
        if(opend->getToggleModule().count("Zoom")){
            bool currentZoomState = opend->getToggleModule().at("Zoom")->IsEnable();
            
            // 状態が変わった時のみ実行
            if(currentZoomState != prevZoomState){
                kernel_write_value(0x030FCA14, 0x7C0802A6);
                DEBUG_FUNCTION_LINE("Zoom state changed");
                prevZoomState = currentZoomState;
                lastStateChangeTime = std::chrono::steady_clock::now();
                stateJustChanged = true;
                return;
            }
        }
        
        if(stateJustChanged){
            auto now = std::chrono::steady_clock::now();
            auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastStateChangeTime).count();
            if(elapsed >= 300){
                stateJustChanged = false;
            }
        }
        
        // 状態変更後1秒間はスキップ
        if(!stateJustChanged){
            if (IsEnable()){
                kernel_write_value(0x030FCA14, 0x4E800020);
                if(IsActive()){
                    opend->getNoticeUI()->notify(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_NO_DYNAMIC_FOV_WARNING], opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_NO_DYNAMIC_FOV_WARNING_MSG], 5.0f);
                }
            }
            else if (IsActive())
                kernel_write_value(0x030FCA14, 0x7C0802A6);
        }
        
        DisableActive();
    }
};