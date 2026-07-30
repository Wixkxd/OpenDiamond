#pragma once

namespace mc {

class MobEffect {
public:
    static MobEffect* byId(int id) {
        return ((MobEffect*(*)(int))0x026907A4)(id);
    }

    int getId() {
        return ((int(*)(MobEffect*))0x026907C0)(this);
    }
};

}