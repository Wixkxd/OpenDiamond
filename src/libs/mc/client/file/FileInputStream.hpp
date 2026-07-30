#pragma once

#include <libs/mc/internal/std/string.hpp>

#include "File.hpp"

namespace mc {

class FileInputStream {
public:
    unsigned int field_0x0;
    unsigned int field_0x4;
    unsigned int field_0x8;

    static FileInputStream *__ct(void *ptr, File const &arg2) {
        return ((FileInputStream*(*)(void*,File const&))0x023204A4)(ptr, arg2);
    }
    FileInputStream(File const &arg1) {
        ((void(*)(FileInputStream*,File const&))0x023204A4)(this, arg1);
    }
    static FileInputStream *__dt(bool disposing = false) {
        return ((FileInputStream*(*)(bool))0x02320630)(disposing);
    }
    ~FileInputStream() {
        ((void(*)(FileInputStream*))0x02320630)(this);
    }
    unsigned char read() {
        return ((unsigned char(*)(FileInputStream*))0x023206AC)(this);
    }
    // unsigned int read(arrayWithLength<unsigned char> arg1) {
    //     return ((unsigned int(*)(FileInputStream*,arrayWithLength<unsigned char>))0x02320788)(this, arg1);
    // }
    // unsigned int read(arrayWithLength<unsigned char> arg1, unsigned int arg2, unsigned int arg3) {
    //     return ((unsigned int(*)(FileInputStream*,arrayWithLength<unsigned char>,unsigned int,unsigned int))0x0232085C)(this, arg1, arg2, arg3);
    // }
    void close() {
        return ((void(*)(FileInputStream*))0x02320938)(this);
    }
    void skip(long long arg1) {
        return ((void(*)(FileInputStream*,long long))0x02320984)(this, arg1);
    }
    int filesize() {
        return ((int(*)(FileInputStream*))0x02320990)(this);
    }
};
    
}