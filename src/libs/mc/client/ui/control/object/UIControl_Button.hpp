#ifndef __UI_CONTROL_BUTTON_H__
#define __UI_CONTROL_BUTTON_H__

#include <cstdint>
#include <net/minecraft/ui/control/util/UIString.hpp>
#include <net/minecraft/ui/control/UIControl_Base.hpp>

namespace net_link {
    static const unsigned int __ct__16UIControl_ButtonFv          = 0x02DBE7B0;
    static const unsigned int init__16UIControl_ButtonF8UIStringi = 0x02DBE848;
}

class UIControl_Button : public UIControl_Base {
public:

    static inline UIControl_Button *Ctor(UIControl_Button *ptr) {
        return ((UIControl_Button*(*)(UIControl_Button*))net_link::__ct__16UIControl_ButtonFv)
        (ptr);
    }

    inline void init(UIString uiString, int unk) {
        return ((void(*)(UIControl_Button*, UIString, int))net_link::init__16UIControl_ButtonF8UIStringi)
        (this, uiString, unk);
    }

};

#endif