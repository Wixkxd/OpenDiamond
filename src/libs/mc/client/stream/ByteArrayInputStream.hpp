#pragma once

#include "../../internal/std/string.hpp"
#include "../../internal/mc_allocator.h"
#include "../../util/ArrayWithLength.hpp"

#include "InputStream.hpp"

namespace mc {

class ByteArrayInputStream : public InputStream {
    unsigned int field_0x0;
    unsigned int field_0x4;
    unsigned int field_0x8;
public:
    static ByteArrayInputStream *__ct(void *ptr, mc::arrayWithLength<unsigned char> *arg2) {
        return ((ByteArrayInputStream*(*)(void*,mc::arrayWithLength<unsigned char>*))0x0214229C)(ptr, arg2);
    }
    static ByteArrayInputStream *__ct(void *ptr, const std::string& hexStr) {
        if (hexStr.size() % 2 != 0) {
            return nullptr;
        }

        int byteLength = hexStr.size() / 2;
        mc::arrayWithLength<unsigned char> result;

        result.data = (unsigned char*)mc_allocator::malloc(byteLength);
        result.length = byteLength;

        for (int i = 0; i < byteLength; ++i) {
            std::string byteString = hexStr.substr(i * 2, 2);
            result.data[i] = static_cast<unsigned char>(std::stoi(byteString, nullptr, 16));
        }
        return ((ByteArrayInputStream*(*)(void*,mc::arrayWithLength<unsigned char>*))0x0214229C)(ptr, &result);
    }
    ByteArrayInputStream(arrayWithLength<unsigned char> *arg1) {
        __ct(this, arg1);
    }
    ByteArrayInputStream(const std::string& hexStr) {
        __ct(this, hexStr);
    }
    static ByteArrayInputStream *__dt(void *ptr, bool disposing = false) {
        return ((ByteArrayInputStream*(*)(void*, bool))0x0214231C)(ptr, disposing);
    }
    ~ByteArrayInputStream() {
        __dt(this);
    }
};
    
}