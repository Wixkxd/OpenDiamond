#pragma once
#ifndef MC_BUFFERED_IMAGE_H__
#define MC_BUFFERED_IMAGE_H__

#include "../internal/common.h"

namespace mc_link {
    static const unsigned int __ct__13BufferedImageFPUcUi       = 0x03029A40;
    static const unsigned int getWidth__13BufferedImageFv       = 0x03029C60;
    static const unsigned int getHeight__13BufferedImageFv      = 0x03029C68;
    static const unsigned int getSubimage__13BufferedImageFiN31 = 0x03029D9C;
}

namespace mc {

class BufferedImage {
public:

    static inline BufferedImage *Ctor(BufferedImage *ptr, unsigned char *buffer, unsigned int unk) {
        return ((BufferedImage*(*)(BufferedImage*, unsigned char*, unsigned int))mc_link::__ct__13BufferedImageFPUcUi)
        (ptr, buffer, unk);
    }

    static inline void Dtor(BufferedImage *ptr, bool disposing = false) {
        return ((void(*)(BufferedImage*, bool))0x03029b44)(ptr, disposing);
    }

    BufferedImage *getSubimage(int minX, int minY, int maxX, int maxY){
        return ((BufferedImage*(*)(BufferedImage*, int, int, int, int))mc_link::getSubimage__13BufferedImageFiN31)
        (this, minX, minY, maxX, maxY);
    }

    unsigned int getWidth() {
        return ((unsigned int(*)(BufferedImage*))mc_link::getWidth__13BufferedImageFv)
        (this);
    }

    unsigned int getHeight() {
        return ((unsigned int(*)(BufferedImage*))mc_link::getHeight__13BufferedImageFv)
        (this);
    }

};

}

#endif