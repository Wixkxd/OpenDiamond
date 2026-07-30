#pragma once

#include <libs/mc/internal/std/string.hpp>

#include "File.hpp"

namespace mc {

class FileOutputStream {
public:
    unsigned int field_0x0;
    unsigned int field_0x4;
    
    static FileOutputStream *__ct(void *ptr, File const &arg2) {
        return ((FileOutputStream*(*)(void*,File const&))0x02320B24)(ptr, arg2);
    }
    FileOutputStream(File const &arg1) {
        ((void(*)(FileOutputStream*,File const&))0x02320B24)(this, arg1);
    }
    static FileOutputStream *__dt(bool disposing = false) {
        return ((FileOutputStream*(*)(bool))0x02320C44)(disposing);
    }
    ~FileOutputStream() {
        ((void(*)(FileOutputStream*))0x02320C44)(this);
    }
    void write(unsigned char arg1) {
        return ((void(*)(FileOutputStream*,unsigned char))0x02320CC0)(this, arg1);
    }
    // unsigned int write(arrayWithLength<unsigned char> arg1) {
    //     return ((unsigned int(*)(FileOutputStream*,arrayWithLength<unsigned char>))0x02320D04)(this, arg1);
    // }
    // unsigned int write(arrayWithLength<unsigned char> arg1, unsigned int arg2, unsigned int arg3) {
    //     return ((unsigned int(*)(FileOutputStream*,arrayWithLength<unsigned char>,unsigned int,unsigned int))0x02320D44)(this, arg1, arg2, arg3);
    // }
    void close() {
        return ((void(*)(FileOutputStream*))0x02320D8C)(this);
    }
    void flush() {
        return ((void(*)(FileOutputStream*))0x023E3B64)(this);
    }
};

}