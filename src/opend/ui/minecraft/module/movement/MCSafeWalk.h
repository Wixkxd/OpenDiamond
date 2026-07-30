#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class MCSafeWalk : public OpenDToggleModule
{

public:
    MCSafeWalk(OpenD *parent)
        : OpenDToggleModule(parent, ("SafeWalk"), OPEN_D_MESSAGE_MOVEMENT_SAFE_WALK, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        if(!IsEnable()) return;

        mc::Minecraft *minecraft = mc::Minecraft::GetInstance();

        if (!minecraft) return;
        
        mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;

        if (!me) return;

        double &x = me->motion.x;
		double &z = me->motion.z;

		if (me->onGround) {
			double increment;
			for (increment = 0.05D; x != 0.0D;) {
				if (x < increment && x >= -increment) {
					x = 0.0D;
				} else if (x > 0.0D) {
					x -= increment;
				} else {
					x += increment;
				}
			}
			for (; z != 0.0D;) {
				if (z < increment && z >= -increment) {
					z = 0.0D;
				} else if (z > 0.0D) {
					z -= increment;
				} else {
					z += increment;
				}
			}
			for (; x != 0.0D && z != 0.0D;) {
				if (x < increment && x >= -increment) {
					x = 0.0D;
				} else if (x > 0.0D) {
					x -= increment;
				} else {
					x += increment;
				}
				if (z < increment && z >= -increment) {
					z = 0.0D;
				} else if (z > 0.0D) {
					z -= increment;
				} else {
					z += increment;
				}
			}
		}
    }
};