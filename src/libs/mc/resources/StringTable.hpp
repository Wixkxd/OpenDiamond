#pragma once

#include <libs/mc/internal/std/string.hpp>
#include <libs/mc/util/ArrayWithLength.hpp>

namespace mc
{

template <typename T> class arrayWithLength;
class DataInputStream;
class DataOutputStream;
class Random;

class StringTable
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
    unsigned int field_0x20;
    unsigned int field_0x24;
    unsigned int field_0x28;
    unsigned int field_0x2C;
    unsigned int field_0x30;
    unsigned int field_0x34;
    unsigned int field_0x38;
    unsigned int field_0x3C;
    unsigned int field_0x40;
    unsigned int field_0x44;
    unsigned int field_0x48;
    unsigned int field_0x4C;
    unsigned int field_0x50;
    unsigned int field_0x54;
    unsigned int field_0x58;

    static StringTable *&instance;

    static StringTable *__ct(StringTable *ptr)
    {
        return ((StringTable*(*)(StringTable*))0x0334231C)(ptr);
    }
    void FindLanguage(mstd::wstring &result, bool &arg1, long long &arg2)
    {
        ((void(*)(StringTable*,mstd::wstring&,bool&,long long&))0x03342D94)(this, result, arg1, arg2);
    }
    mstd::wstring FindLanguage(bool &arg1, long long &arg2)
    {
        mstd::wstring result;
        FindLanguage(result, arg1, arg2);
        return result;
    }
    void ReadLanguageFromStream(mstd::wstring &result, DataInputStream *stream)
    {
        ((void(*)(StringTable*,mstd::wstring&,DataInputStream*))0x03344A5C)(this, result, stream);
    }
    mstd::wstring ReadLanguageFromStream(DataInputStream *stream)
    {
        mstd::wstring result;
        ReadLanguageFromStream(result, stream);
        return result;
    }
    void SelectLanguage(const mstd::wstring &str)
    {
        ((void(*)(StringTable*,const mstd::wstring&))0x033454BC)(this, str);
    }
    void ReadAllFromStream(DataInputStream *stream)
    {
        ((void(*)(StringTable*,DataInputStream*))0x03345504)(this, stream);
    }
    void ProcessStringTableData()
    {
        ((void(*)(StringTable*))0x03346000)(this);
    }
    static StringTable *__ct(StringTable *ptr, arrayWithLength<unsigned char> arg2, bool arg3, bool arg4)
    {
        return ((StringTable*(*)(StringTable*,arrayWithLength<unsigned char>,bool,bool))0x03346178)(ptr, arg2, arg3, arg4);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(StringTable*,bool))0x03346674)(this, disposing);
    }
    void ReloadStringTable()
    {
        ((void(*)(StringTable*))0x033468B4)(this);
    }
    void getData(unsigned char **arg1, unsigned int *arg2)
    {
        ((void(*)(StringTable*,unsigned char**,unsigned int*))0x03346924)(this, arg1, arg2);
    }
    const wchar_t *getString(const mstd::wstring &str)
    {
        return ((const wchar_t*(*)(StringTable*,const mstd::wstring&))0x03346938)(this, str);
    }
    const wchar_t *getString(int id)
    {
        return ((const wchar_t*(*)(StringTable*,int))0x033469B8)(this, id);
    }
    int getRandomStringId(Random *random)
    {
        return ((int(*)(StringTable*,Random*))0x03346A4C)(this, random);
    }
    int getRandomStringIds(int count, Random *random)
    {
        return ((int(*)(StringTable*,int,Random*))0x03346C0C)(this, count, random);
    }
    void copyStringToTable(const mstd::wstring &str, StringTable *table)
    {
        ((void(*)(StringTable*,const mstd::wstring&,StringTable*))0x03346D0C)(this, str, table);
    }
    void write(DataOutputStream *stream)
    {
        ((void(*)(StringTable*,DataOutputStream*))0x03348E14)(this, stream);
    }
};
MC_CHECK_SIZE(StringTable, 0x5C);

} // namespace mc
