#pragma once


namespace mc {

class Culler {
public:
    void __dt(bool disposing = false) {
        ((void(*)(Culler*,bool))0x03155B94)(this, disposing);
    }
    ~Culler() {
        ((void(*)(Culler*))0x03155B94)(this);
    }
};

}