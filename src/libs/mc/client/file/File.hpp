#pragma once

#include <libs/mc/internal/std/string.hpp>

namespace mstd { template <typename T> class vector; }

namespace mc
{

class FileFilter;

class File
{
public:
    unsigned int field_0x0;
    unsigned int field_0x4;
    unsigned int field_0x8;
    unsigned int field_0xC;
    unsigned int field_0x10;
    unsigned int field_0x14;
    unsigned int field_0x18;
    unsigned int field_0x1C;

    void getPath(mstd::wstring &result)
    {
        ((void(*)(File*,mstd::wstring&))0x0232042C)(this, result);
    }
    mstd::wstring getPath()
    {
        mstd::wstring result;
        getPath(result);
        return result;
    }
    bool exists()
    {
        return ((bool(*)(File*))0x023209B8)(this);
    }
    bool isDirectory()
    {
        return ((bool(*)(File*))0x02320A4C)(this);
    }
    static File *__ct(File *ptr)
    {
        return ((File*(*)(File*))0x02323234)(ptr);
    }
    static File *__ct(File *ptr, File const &arg2, mstd::wstring const &arg3)
    {
        return ((File*(*)(File*,File const&,mstd::wstring const&))0x023234C0)(ptr, arg2, arg3);
    }
    static File *__ct(File *ptr, mstd::wstring const &arg2)
    {
        return ((File*(*)(File*,mstd::wstring const&))0x023237C0)(ptr, arg2);
    }
    File()
    {
        __ct(this);
    }
    File(File const &arg2, mstd::wstring const &arg3)
    {
        __ct(this, arg2, arg3);
    }
    File(mstd::wstring const &arg2)
    {
        __ct(this, arg2);
    }
    bool _delete()
    {
        return ((bool(*)(File*))0x023238E4)(this);
    }
    bool mkdir()
    {
        return ((bool(*)(File*))0x023239B0)(this);
    }
    bool isFile()
    {
        return ((bool(*)(File*))0x02323A40)(this);
    }
    mstd::vector<File*> *listFiles()
    {
        return ((mstd::vector<File*>*(*)(File*))0x02324220)(this);
    }
    mstd::vector<File*> *listFiles(FileFilter *arg1)
    {
        return ((mstd::vector<File*>*(*)(File*,FileFilter*))0x02324404)(this, arg1);
    }
    unsigned long long length()
    {
        return ((unsigned long long(*)(File*))0x023246B0)(this);
    }
    void getName(mstd::wstring &result)
    {
        ((void(*)(File*,mstd::wstring&))0x02324904)(this, result);
    }
    mstd::wstring getName()
    {
        mstd::wstring result;
        getName(result);
        return result;
    }
    void ext(mstd::wstring &result)
    {
        ((void(*)(File*,mstd::wstring&))0x023249F8)(this, result);
    }
    mstd::wstring ext()
    {
        mstd::wstring result;
        ext(result);
        return result;
    }
    static int hash_fnct(File const &arg1)
    {
        return ((int(*)(File const&))0x02324C0C)(arg1);
    }
    static unsigned int eq_test(File const &arg1, File const &arg2)
    {
        return ((unsigned int(*)(File const&,File const&))0x02324E00)(arg1, arg2);
    }
    void __dt(bool disposing = false)
    {
        ((void(*)(File*,bool))0x0323ED84)(this, disposing);
    }
    ~File()
    {
        __dt();
    }
};

} // namespace mc
