#pragma once
#ifndef MC_TESSELATOR_H_
#define MC_TESSELATOR_H_

#include "../internal/common.h"

// forward declaration
namespace mc {
    class BufferBuilder;
    class Tesselator;
}

// linking for minecraft internal functions
namespace mc_link {
    static const unsigned int getInstance__10TesselatorSFv = 0x03337EF0;
    static const unsigned int getBuilder__10TesselatorFv   = 0x03337EE8;
}

namespace mc {

class Tesselator {
private:
    BufferBuilder *builder;
    unsigned int field_0x4;

public:
    static inline Tesselator *getInstance() {
        return ((Tesselator*(*)())mc_link::getInstance__10TesselatorSFv)
        ();
    }

    inline BufferBuilder *getBuilder() {
        return ((BufferBuilder*(*)(Tesselator*))mc_link::getBuilder__10TesselatorFv)
        (this);
    }
};
MC_CHECK_SIZE(Tesselator, 0x8);

}

#endif