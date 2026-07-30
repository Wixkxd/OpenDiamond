#pragma once
#ifndef __MC_ABSTRACTCLIENTPLAYER_H_
#define __MC_ABSTRACTCLIENTPLAYER_H_

#include <cstdint>
#include "Player.hpp"

namespace mc {

class AbstractClientPlayer : public Player {
public:
	unsigned int field_0x868;
    unsigned int field_0x86C;
    unsigned int field_0x870;
    unsigned int field_0x874;
};

}

#endif //__MC_ABSTRACTCLIENTPLAYER_H_