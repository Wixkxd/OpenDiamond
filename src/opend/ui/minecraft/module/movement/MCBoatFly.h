#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <libs/mc/entity/eINSTANCEOF.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class MCBoatFly : public OpenDToggleModule
{
    const unsigned long long int boatType = 0x8000008;
    float speed = 0.5f;

public:
    inline MCBoatFly(OpenD *opend)
        : OpenDToggleModule(opend, ("MCBoatFly"), OPEN_D_MESSAGE_MOVEMENT_BOAT_FLY, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
        GHUI::SliderFloat("speed", &speed, 0.0f, 10.0f);

        InsertConfig("speed", speed);
    }

    inline void SyncConfig(toml::table &config) override
    {
        OpenDToggleModule::SyncConfig(config);
        
        speed = GetConfig("speed", 0.5f);
    }

    inline void Main() override
    {
        if (IsActive())
            kernel_write_value(0x0213C44C, IsEnable() ? 0x4E800020 : 0x7C0802A6);
        
        if (IsEnable())
        {
            mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = mc::Minecraft::GetInstance()->thePlayer;
            if (!me)
                return;
            
            mc_boost::shared_ptr<mc::Entity> boat = me->vehicle;
            if (!boat)
                return;
            
            if (!mc::Entity::instanceof(boat, mc::eBoat))
                return;
            
            float stickXAxis = VPadInputLeftStickX();
            float stickYAxis = VPadInputLeftStickY();

            double yaw = (double) me->yaw;
            double pitch = (double) me->pitch;

            double yawRad = yaw * M_PI / 180;
            double pitchRad = pitch * M_PI / 180;

            boat->yaw = me->yaw;

            mc::Vec3 motion(0.0, 0.0, 0.0);

            if (!operation_prohibited)
            {
                if (stickYAxis)
                {
                    motion.x -= cos(yawRad - M_PI / 2) * stickYAxis;
                    motion.y -= sin(pitchRad) * stickYAxis;
                    motion.z -= sin(yawRad - M_PI / 2) * stickYAxis;
                }

                if (stickXAxis)
                {
                    motion.x -= cos(yawRad) * stickXAxis;
                    motion.z -= sin(yawRad) * stickXAxis;
                }

                motion.x *= speed;
                motion.y *= speed;
                motion.z *= speed;
            }

            if (mc::GameSettings::IsKeyDown(mc::GameSettings::KEY_JUMP))
            {
                motion.x *= 3.2;
                motion.y *= 3.2;
                motion.z *= 3.2;
            }

            motion.y += 0.04;

            boat->motion = motion;
        }
    }
};
