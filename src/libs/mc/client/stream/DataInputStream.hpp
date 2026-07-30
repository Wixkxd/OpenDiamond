#pragma once

#include "InputStream.hpp"
#include "DataInput.hpp"

namespace mc
{

class DataInputStream;

} // namespace mc

namespace mc_vtbl
{

struct VTable_DataInputStream_Functions
{
    MC_VFUNC(void, mc::DataInputStream, __dt__Fv, bool);
    MC_VFUNC(unsigned char, mc::DataInputStream, read__Fv);
    MC_VFUNC(void, mc::DataInputStream, read__F25arrayWithLength__tm__3_Uc, mc::arrayWithLength<unsigned char>);
    MC_VFUNC(void, mc::DataInputStream, read__F25arrayWithLength__tm__3_UcUiT2, mc::arrayWithLength<unsigned char>, unsigned int, unsigned int);
    MC_VFUNC(void, mc::DataInputStream, close__Fv);
    MC_VFUNC(void, mc::DataInputStream, skip__FL, long long);
    MC_VFUNC(bool, mc::DataInputStream, readBoolean__Fv);
    MC_VFUNC(char, mc::DataInputStream, readByte__Fv);
    MC_VFUNC(unsigned char, mc::DataInputStream, readUnsignedByte__Fv);
    MC_VFUNC(unsigned short, mc::DataInputStream, readUnsignedShort__Fv);
    MC_VFUNC(wchar_t, mc::DataInputStream, readChar__Fv);
    MC_VFUNC(void, mc::DataInputStream, readFully__F25arrayWithLength__tm__3_Uc, mc::arrayWithLength<unsigned char>);
    MC_VFUNC(void, mc::DataInputStream, readFully__F24arrayWithLength__tm__2_c, mc::arrayWithLength<char>);
    MC_VFUNC(void, mc::DataInputStream, readBytes__F25arrayWithLength__tm__3_Uc, mc::arrayWithLength<unsigned char>);
    MC_VFUNC(double, mc::DataInputStream, readDouble__Fv);
    MC_VFUNC(float, mc::DataInputStream, readFloat__Fv);
    MC_VFUNC(int, mc::DataInputStream, readInt__Fv);
    MC_VFUNC(long long, mc::DataInputStream, readLong__Fv);
    MC_VFUNC(short, mc::DataInputStream, readShort__Fv);
    MC_VFUNC(void, mc::DataInputStream, readUTF__Fv, mstd::wstring&);
    MC_VFUNC(void, mc::DataInputStream, readUTFChar__Fv);
    MC_VFUNC(void, mc::DataInputStream, readPlayerUID__Fv);
    MC_VFUNC(void, mc::DataInputStream, skipBytes__FL, long long);
};

struct VTable_DataInputStream : public mc_ghs::VTable, public VTable_DataInputStream_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class DataInputStream : public DataInput
{
public:
    mc_ghs::VTable *vtableGhs;
    InputStream *inputStream;

    mc_vtbl::VTable_DataInputStream *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_DataInputStream*>(vtable);
    }

    int read()
    {
        return ((int(*)(DataInputStream*))0x0220B78C)(this);
    }
    void read(arrayWithLength<unsigned char> arg1)
    {
        ((void(*)(DataInputStream*,arrayWithLength<unsigned char>))0x0220B7B4)(this, arg1);
    }
    void read(arrayWithLength<unsigned char> arg1, unsigned int arg2, unsigned int arg3)
    {
        ((void(*)(DataInputStream*,arrayWithLength<unsigned char>,unsigned int,unsigned int))0x0220B818)(this, arg1, arg2, arg3);
    }
    bool readBoolean()
    {
        return ((bool(*)(DataInputStream*))0x0220B874)(this);
    }
    char readByte()
    {
        return ((char(*)(DataInputStream*))0x0220B8C0)(this);
    }
    unsigned char readUnsignedByte()
    {
        return ((unsigned char(*)(DataInputStream*))0x0220B908)(this);
    }
    void readFully(arrayWithLength<unsigned char> arg1)
    {
        ((void(*)(DataInputStream*,arrayWithLength<unsigned char>))0x0220B950)(this, arg1);
    }
    void readBytes(arrayWithLength<unsigned char> arg1)
    {
        ((void(*)(DataInputStream*,arrayWithLength<unsigned char>))0x0220BB54)(this, arg1);
    }
    double readDouble()
    {
        return ((double(*)(DataInputStream*))0x0220BBAC)(this);
    }
    float readFloat()
    {
        return ((float(*)(DataInputStream*))0x0220BBF8)(this);
    }
    int readInt()
    {
        return ((int(*)(DataInputStream*))0x0220BC40)(this);
    }
    long long readLong()
    {
        return ((long long(*)(DataInputStream*))0x0220BD04)(this);
    }
    short readShort()
    {
        return ((short(*)(DataInputStream*))0x0220BE44)(this);
    }
    wchar_t readChar()
    {
        return ((wchar_t(*)(DataInputStream*))0x0220BEBC)(this);
    }
    void readUTF(mstd::wstring &name)
    {
        ((void(*)(DataInputStream*,mstd::wstring&))0x0220C1FC)(this, name);
    }
    void readPlayerUID()
    {
        ((void(*)(DataInputStream*))0x0220C518)(this);
    }
    void skipBytes(long long arg1)
    {
        ((void(*)(DataInputStream*,long long))0x0220C6B0)(this, arg1);
    }
    static DataInputStream *__ct(DataInputStream *ptr, InputStream *arg2)
    {
        return ((DataInputStream*(*)(DataInputStream*,InputStream*))0x0221089C)(ptr, arg2);
    }
    void close()
    {
        ((void(*)(DataInputStream*))0x02210904)(this);
    }
    unsigned short readUnsignedShort()
    {
        return ((unsigned short(*)(DataInputStream*))0x02210918)(this);
    }
    void readFully(arrayWithLength<char> arg1)
    {
        ((void(*)(DataInputStream*,arrayWithLength<char>))0x0221097C)(this, arg1);
    }
    void deleteChildStream()
    {
        ((void(*)(DataInputStream*))0x02210B6C)(this);
    }
    void readUTFChar()
    {
        ((void(*)(DataInputStream*))0x02210B8C)(this);
    }
    void readBlockPos()
    {
        ((void(*)(DataInputStream*))0x02210CC8)(this);
    }
    void readBlockPosPointer()
    {
        ((void(*)(DataInputStream*))0x02210D20)(this);
    }
    void readVarInt()
    {
        ((void(*)(DataInputStream*))0x02210D5C)(this);
    }
    void readVarLong()
    {
        ((void(*)(DataInputStream*))0x02210E0C)(this);
    }
    void readNbt()
    {
        ((void(*)(DataInputStream*))0x02210EC4)(this);
    }
    void readCompressedNbt()
    {
        ((void(*)(DataInputStream*))0x0221102C)(this);
    }
    void readItem()
    {
        ((void(*)(DataInputStream*))0x0221126C)(this);
    }
    void readVarIntArray()
    {
        ((void(*)(DataInputStream*))0x022118D0)(this);
    }
    void skip(long long arg1)
    {
        ((void(*)(DataInputStream*,long long))0x02211AC8)(this, arg1);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(DataInputStream*,bool))0x0227FCAC)(this, disposing);
    }
    
    void invoke___dt(bool arg1) { getVTable()->__dt__Fv(this, arg1); }
    unsigned char invoke_read() { return getVTable()->read__Fv(this); }
    void invoke_read(arrayWithLength<unsigned char> arg1) { getVTable()->read__F25arrayWithLength__tm__3_Uc(this, arg1); }
    void invoke_read(arrayWithLength<unsigned char> arg1, unsigned int arg2, unsigned int arg3) { getVTable()->read__F25arrayWithLength__tm__3_UcUiT2(this, arg1, arg2, arg3); }
    void invoke_close() { getVTable()->close__Fv(this); }
    void invoke_skip(long long arg1) { getVTable()->skip__FL(this, arg1); }
    bool invoke_readBoolean() { return getVTable()->readBoolean__Fv(this); }
    char invoke_readByte() { return getVTable()->readByte__Fv(this); }
    unsigned char invoke_readUnsignedByte() { return getVTable()->readUnsignedByte__Fv(this); }
    unsigned short invoke_readUnsignedShort() { return getVTable()->readUnsignedShort__Fv(this); }
    wchar_t invoke_readChar() { return getVTable()->readChar__Fv(this); }
    void invoke_readFully(arrayWithLength<unsigned char> arg1) { getVTable()->readFully__F25arrayWithLength__tm__3_Uc(this, arg1); }
    void invoke_readFully(arrayWithLength<char> arg1) { getVTable()->readFully__F24arrayWithLength__tm__2_c(this, arg1); }
    void invoke_readBytes(arrayWithLength<unsigned char> arg1) { getVTable()->readBytes__F25arrayWithLength__tm__3_Uc(this, arg1); }
    double invoke_readDouble() { return getVTable()->readDouble__Fv(this); }
    float invoke_readFloat() { return getVTable()->readFloat__Fv(this); }
    int invoke_readInt() { return getVTable()->readInt__Fv(this); }
    long long invoke_readLong() { return getVTable()->readLong__Fv(this); }
    short invoke_readShort() { return getVTable()->readShort__Fv(this); }
    void invoke_readUTF(mstd::wstring &arg1) { getVTable()->readUTF__Fv(this, arg1); }
    void invoke_readUTFChar() { getVTable()->readUTFChar__Fv(this); }
    void invoke_readPlayerUID() { getVTable()->readPlayerUID__Fv(this); }
    void invoke_skipBytes(long long arg1) { getVTable()->skipBytes__FL(this, arg1); }
};
MC_CHECK_SIZE(DataInputStream, 0xC);

} // namespace mc
