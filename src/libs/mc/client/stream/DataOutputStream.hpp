#pragma once

#include <libs/mc/internal/std/string.hpp>
#include <libs/mc/entity/player/PlayerUID.hpp>
#include "OutputStream.hpp"
#include "DataOutput.hpp"


namespace mc
{

class CompoundTag;
class DataOutputStream;

} // namespace mc

namespace mc_vtbl
{

struct VTable_DataOutputStream_Functions
{
};

struct VTable_DataOutputStream : public mc_ghs::VTable, public VTable_DataOutputStream_Functions
{
    MC_VFUNC(void, mc::DataOutputStream, __dt__Fv, bool);
    MC_VFUNC(void, mc::DataOutputStream, write__FUi, unsigned int);
    MC_VFUNC(void, mc::DataOutputStream, write__F25arrayWithLength__tm__3_Uc, mc::arrayWithLength<unsigned char>);
    MC_VFUNC(void, mc::DataOutputStream, write__F25arrayWithLength__tm__3_UcUiT2, mc::arrayWithLength<unsigned char>, unsigned int, unsigned int);
    MC_VFUNC(void, mc::DataOutputStream, close__Fv);
    MC_VFUNC(void, mc::DataOutputStream, flush__Fv);
    MC_VFUNC(void, mc::DataOutputStream, writeBytes__F25arrayWithLength__tm__3_Uc, mc::arrayWithLength<unsigned char>);
    MC_VFUNC(void, mc::DataOutputStream, writeByte__FUc, unsigned char);
    MC_VFUNC(void, mc::DataOutputStream, writeDouble__Fd, double);
    MC_VFUNC(void, mc::DataOutputStream, writeFloat__Ff, float);
    MC_VFUNC(void, mc::DataOutputStream, writeInt__Fi, int);
    MC_VFUNC(void, mc::DataOutputStream, writeLong__FL, long long);
    MC_VFUNC(void, mc::DataOutputStream, writeShort__Fs, short);
    MC_VFUNC(void, mc::DataOutputStream, writeUnsignedShort__FUs, unsigned short);
    MC_VFUNC(void, mc::DataOutputStream, writeChar__Fw, wchar_t);
    MC_VFUNC(void, mc::DataOutputStream, writeChars__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_w, mstd::wstring const&);
    MC_VFUNC(void, mc::DataOutputStream, writeBoolean__Fb, bool);
    MC_VFUNC(void, mc::DataOutputStream, writeUTF__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_w, mstd::wstring const&);
    MC_VFUNC(void, mc::DataOutputStream, writePlayerUID__F9PlayerUID, PlayerUID);
};

} // namespace mc_vtbl

namespace mc
{

class DataOutputStream : public DataOutput
{
public:
    mc_ghs::VTable *vtableGhs;
    OutputStream *outputStream;
    unsigned int field_0xC;
    
    mc_vtbl::VTable_DataOutputStream *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_DataOutputStream*>(vtable);
    }

    void write(unsigned int arg1)
    {
        ((void(*)(DataOutputStream*,unsigned int))0x0228A6C0)(this, arg1);
    }
    void write(arrayWithLength<unsigned char> arg1)
    {
        ((void(*)(DataOutputStream*,arrayWithLength<unsigned char>))0x0228A71C)(this, arg1);
    }
    void write(arrayWithLength<unsigned char> arg1, unsigned int arg2, unsigned int arg3)
    {
        ((void(*)(DataOutputStream*,arrayWithLength<unsigned char>,unsigned int,unsigned int))0x0228A77C)(this, arg1, arg2, arg3);
    }
    void writeBytes(arrayWithLength<unsigned char> arg1)
    {
        ((void(*)(DataOutputStream*,arrayWithLength<unsigned char>))0x0228A7FC)(this, arg1);
    }
    void writeByte(unsigned char arg1)
    {
        ((void(*)(DataOutputStream*,unsigned char))0x0228A85C)(this, arg1);
    }
    void writeDouble(double arg1)
    {
        ((void(*)(DataOutputStream*,double))0x0228A884)(this, arg1);
    }
    void writeFloat(float arg1)
    {
        ((void(*)(DataOutputStream*,float))0x0228A8F8)(this, arg1);
    }
    void writeInt(int arg1)
    {
        ((void(*)(DataOutputStream*,int))0x0228A958)(this, arg1);
    }
    void writeLong(long long arg1)
    {
        ((void(*)(DataOutputStream*,long long))0x0228AA0C)(this, arg1);
    }
    void writeShort(short arg1)
    {
        ((void(*)(DataOutputStream*,short))0x0228AB48)(this, arg1);
    }
    void writeBoolean(bool arg1)
    {
        ((void(*)(DataOutputStream*,bool))0x0228ABCC)(this, arg1);
    }
    void writeChar(wchar_t arg1)
    {
        ((void(*)(DataOutputStream*,wchar_t))0x0228AC28)(this, arg1);
    }
    void writeChars(const mstd::wstring &arg1)
    {
        ((void(*)(DataOutputStream*,const mstd::wstring&))0x0228ACAC)(this, arg1);
    }
    void writeUTF(const mstd::wstring &arg1)
    {
        ((void(*)(DataOutputStream*,const mstd::wstring&))0x0228AD80)(this, arg1);
    }
    void writePlayerUID(PlayerUID arg1)
    {
        ((void(*)(DataOutputStream*,PlayerUID))0x0228B744)(this, arg1);
    }
    static DataOutputStream *__ct(DataOutputStream *ptr, OutputStream *arg2)
    {
        return ((DataOutputStream*(*)(DataOutputStream*,OutputStream*))0x02293E44)(ptr, arg2);
    }
    static void GetCompressedNbtSize(CompoundTag *arg1)
    {
        ((void(*)(CompoundTag*))0x02296944)(arg1);
    }
    void deleteChildStream()
    {
        ((void(*)(DataOutputStream*))0x022969F8)(this);
    }
    void close()
    {
        ((void(*)(DataOutputStream*))0x02296A18)(this);
    }
    void writeUnsignedShort(unsigned short arg1)
    {
        ((void(*)(DataOutputStream*,unsigned short))0x02296A2C)(this, arg1);
    }
    void writeBlockPos(BlockPos const &arg1)
    {
        ((void(*)(DataOutputStream*,BlockPos const&))0x02296A9C)(this, arg1);
    }
    void writeVarInt(int arg1)
    {
        ((void(*)(DataOutputStream*,int))0x02296AFC)(this, arg1);
    }
    void writeVarLong(long long arg1)
    {
        ((void(*)(DataOutputStream*,long long))0x02296B88)(this, arg1);
    }
    void writeNbt(CompoundTag *arg1)
    {
        ((void(*)(DataOutputStream*,CompoundTag*))0x02296C44)(this, arg1);
    }
    void writeCompressedNbt(CompoundTag *arg1)
    {
        ((void(*)(DataOutputStream*,CompoundTag*))0x02296D0C)(this, arg1);
    }
    void writeItem(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(DataOutputStream*,mc_boost::shared_ptr<ItemInstance>))0x02296F04)(this, arg1);
    }
    void writeVarIntArray(arrayWithLength<int> arg1)
    {
        ((void(*)(DataOutputStream*,arrayWithLength<int>))0x02297128)(this, arg1);
    }
    void flush()
    {
        ((void(*)(DataOutputStream*))0x02297290)(this);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(DataOutputStream*,bool))0x023033B8)(this, disposing);
    }

    void invoke___dt(bool arg1) { getVTable()->__dt__Fv(this, arg1); }
    void invoke_write(unsigned int arg1) { getVTable()->write__FUi(this, arg1); }
    void invoke_write(arrayWithLength<unsigned char> arg1) { getVTable()->write__F25arrayWithLength__tm__3_Uc(this, arg1); }
    void invoke_write(arrayWithLength<unsigned char> arg1, unsigned int arg2, unsigned int arg3) { getVTable()->write__F25arrayWithLength__tm__3_UcUiT2(this, arg1, arg2, arg3); }
    void invoke_close() { getVTable()->close__Fv(this); }
    void invoke_flush() { getVTable()->flush__Fv(this); }
    void invoke_writeBytes(arrayWithLength<unsigned char> arg1) { getVTable()->writeBytes__F25arrayWithLength__tm__3_Uc(this, arg1); }
    void invoke_writeByte(unsigned char arg1) { getVTable()->writeByte__FUc(this, arg1); }
    void invoke_writeDouble(double arg1) { getVTable()->writeDouble__Fd(this, arg1); }
    void invoke_writeFloat(float arg1) { getVTable()->writeFloat__Ff(this, arg1); }
    void invoke_writeInt(int arg1) { getVTable()->writeInt__Fi(this, arg1); }
    void invoke_writeLong(long long arg1) { getVTable()->writeLong__FL(this, arg1); }
    void invoke_writeShort(short arg1) { getVTable()->writeShort__Fs(this, arg1); }
    void invoke_writeUnsignedShort(unsigned short arg1) { getVTable()->writeUnsignedShort__FUs(this, arg1); }
    void invoke_writeChar(wchar_t arg1) { getVTable()->writeChar__Fw(this, arg1); }
    void invoke_writeChars(mstd::wstring const &arg1) { getVTable()->writeChars__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_w(this, arg1); }
    void invoke_writeBoolean(bool arg1) { getVTable()->writeBoolean__Fb(this, arg1); }
    void invoke_writeUTF(mstd::wstring const &arg1) { getVTable()->writeUTF__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_w(this, arg1); }
    void invoke_writePlayerUID(PlayerUID arg1) { getVTable()->writePlayerUID__F9PlayerUID(this, arg1); }
};
MC_CHECK_SIZE(DataOutputStream, 0x10);

} // namespace mc
