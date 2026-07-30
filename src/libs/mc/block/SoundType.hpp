#pragma once

namespace mc {
    class SoundEvent;
}

namespace mc_link {
    static const unsigned int getPlaceSound__9SoundTypeCFv = 0x0290670C;
    static const unsigned int getVolume__9SoundTypeCFv     = 0x02906714;
    static const unsigned int getPitch__9SoundTypeCFv      = 0x0290671C;
    static const unsigned int getBreakSound__9SoundTypeCFv = 0x029498A4;
    static const unsigned int getStepSound__9SoundTypeCFv  = 0x029498AC;
    static const unsigned int getHitSound__9SoundTypeCFv   = 0x029498B4;
    static const unsigned int getFallSound__9SoundTypeCFv  = 0x029498BC;
}

namespace mc{
    class SoundType{
    public:
        SoundEvent* getPlaceSound(){
            return ((SoundEvent*(*)(void*))mc_link::getPlaceSound__9SoundTypeCFv)((void*)this);
        }
        double getVolume(){
            return ((double(*)(void*))mc_link::getVolume__9SoundTypeCFv)((void*)this);
        }
        double getPitch(){
            return ((double(*)(void*))mc_link::getPitch__9SoundTypeCFv)((void*)this);
        }
        SoundEvent* getBreakSound(){
            return ((SoundEvent*(*)(void*))mc_link::getBreakSound__9SoundTypeCFv)((void*)this);
        }
        SoundEvent* getStepSound(){
            return ((SoundEvent*(*)(void*))mc_link::getStepSound__9SoundTypeCFv)((void*)this);
        }
        SoundEvent* getHitSound(){
            return ((SoundEvent*(*)(void*))mc_link::getHitSound__9SoundTypeCFv)((void*)this);
        }
        SoundEvent* getFallSound(){
            return ((SoundEvent*(*)(void*))mc_link::getFallSound__9SoundTypeCFv)((void*)this);
        }
    };
}