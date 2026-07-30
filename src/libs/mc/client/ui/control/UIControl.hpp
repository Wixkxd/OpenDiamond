#ifndef __UI_CONTROL_H__
#define __UI_CONTROL_H__

#include <cstdint>

namespace net_link {
    static const unsigned int __ct__9UIControlFv       = 0x02DBD7E0;
    static const unsigned int setWidth__9UIControlFf   = 0x02DBDAC0;
    static const unsigned int setOpacity__9UIControlFf = 0x02DBDB28;
}

class UIControl {
public:

    static inline UIControl *Ctor(UIControl *ptr) {
        return ((UIControl*(*)(UIControl*))net_link::__ct__9UIControlFv)
        (ptr);
    }

    inline void setWidth(float width) {
        return ((void(*)(UIControl*, float))net_link::setWidth__9UIControlFf)
        (this, width);
    }

    inline void setOpacity(float opacity) {
        return ((void(*)(UIControl*, float))net_link::setOpacity__9UIControlFf)
        (this, opacity);
    }

};

#endif