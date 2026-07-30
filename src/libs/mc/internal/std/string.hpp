#pragma once

#include <string>

#include <libs/mc/internal/common.h>
#include <libs/mc/internal/UseInternalAllocator.hpp>

namespace mstd
{

template <typename charT>
class basic_string : public mc::UseInternalAllocator
{
private:
    int field_0x0;
    char buffer[16];
    const charT *heap;
    unsigned int size_;
    int capacity;

public:
    basic_string()
    {
        __ct(this);
    }

    template <typename T = charT, typename = std::enable_if_t<std::is_same<T, char>::value || std::is_same<T, wchar_t>::value>>
    basic_string(const T *str)
    {
        __ct(this, str);
    }

    basic_string(const basic_string &other) = delete;

    basic_string(basic_string &&other) noexcept
    : field_0x0(other.field_0x0), heap(other.heap), size_(other.size_), capacity(other.capacity)
    {
        for(size_t i = 0; i < sizeof(buffer) / sizeof(buffer[0]); i++) buffer[i] = other.buffer[i];
        other.heap = nullptr;
        other.size_ = 0;
        other.capacity = 0;
    }

    ~basic_string()
    {
        __dt(this);
    }

    const charT *c_str() const
    {
        if (size_ > (16 / sizeof(charT) - 1))
        {
            return heap;
        }
        return (const charT *)buffer;
    }
    int size() const
    {
        return size_;
    }

    static basic_string<charT> *__ct(basic_string<charT> *this_, const charT *str);

    static void __dt(basic_string<charT> *this_, bool disposing = false);

    static inline void __ct(basic_string<charT> *this_)
    {
        return ((void(*)(basic_string<charT>*))0x020B3F10)(this_);
    }

    operator std::basic_string<charT>()
    {
        std::basic_string<charT> tmp;
        for(int i = 0; c_str()[i]; i++)
            tmp.push_back(c_str()[i]);
        return tmp;
    }

    bool operator==(const basic_string<charT> &other) const
    {
        if (size_ != other.size_)
            return false;

        for (unsigned int i = 0; i < size_; i++)
        {
            if (c_str()[i] != other.c_str()[i])
                return false;
        }
        return true;
    }

    bool operator!=(const basic_string<charT> &other) const
    {
        return !(*this == other);
    }

    basic_string &operator=(const charT *str)
    {
        assign(this, str);
        return *this;
    }

    basic_string &operator=(const basic_string &other)
    {
        if (this != &other)
        {
            assign(this, other.c_str());
        }
        return *this;
    }

    void clear()
    {
        __dt(this);
        __ct(this);
    }

    bool empty() const
    {
        return size_ == 0;
    }

    static void assign(basic_string<charT> *this_, const charT *str);
};

using string = basic_string<char>;
using wstring = basic_string<wchar_t>;

template <>
inline mstd::string *string::__ct(mstd::string *this_, const char *str)
{
    return ((mstd::string*(*)(mstd::string*,const char*))0x027B0A40)(this_, str);
}

template <>
inline void string::__dt(mstd::string *this_, bool disposing)
{
    return ((void(*)(mstd::string*,bool))0x02B248B0)(this_, disposing);
}

template <>
inline mstd::wstring *wstring::__ct(mstd::wstring *this_, const wchar_t *str)
{
    return ((mstd::wstring*(*)(mstd::wstring*,const wchar_t*))0x020B08D4)(this_, str);
}

template <>
inline void wstring::__dt(mstd::wstring *this_, bool disposing)
{
    return ((void(*)(mstd::wstring*,bool))0x020B53B8)(this_, disposing);
}

template <>
inline void string::assign(mstd::string *this_, const char *str)
{
    // This is a placeholder, actual address would be needed
    // ((void(*)(mstd::string*,const char*))0xADDRESS_HERE)(this_, str);
    __dt(this_, false);
    __ct(this_, str);
}

template <>
inline void basic_string<wchar_t>::assign(mstd::wstring *this_, const wchar_t *str)
{
    __dt(this_, false);
    __ct(this_, str);
}

} // namespace mstd
