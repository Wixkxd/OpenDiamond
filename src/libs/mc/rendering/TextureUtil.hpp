#pragma once

#include <libs/mc/internal/common.h>
#include <libs/mc/util/ArrayWithLength.hpp>

namespace mc
{

class TextureUtil
{
public:
    static void ByteFlipRGBAToARGB(unsigned int &arg1)
    {
        ((void(*)(unsigned int&))0x03400270)(arg1);
    }
    static int generateTextureId()
    {
        return ((int(*)())0x03400370)();
    }
    static void releaseTextureId(int arg1)
    {
        ((void(*)(int))0x03400380)(arg1);
    }
    static void bind(int arg1)
    {
        ((void(*)(int))0x03400390)(arg1);
    }
    static void prepareImage(int arg1, int arg2, int arg3, int arg4)
    {
        ((void(*)(int,int,int,int))0x034003A0)(arg1, arg2, arg3, arg4);
    }
    static void prepareImage(int arg1, int arg2, int arg3)
    {
        ((void(*)(int,int,int))0x0340042C)(arg1, arg2, arg3);
    }
    static void anaglyph(int arg1)
    {
        ((void(*)(int))0x03400448)(arg1);
    }
    static void anaglyph(arrayWithLength<int> arg1)
    {
        ((void(*)(arrayWithLength<int>))0x034004CC)(arg1);
    }
    static void copyToBuffer(arrayWithLength<int> arg1, int arg2, int arg3)
    {
        ((void(*)(arrayWithLength<int>,int,int))0x034006BC)(arg1, arg2, arg3);
    }
    static void uploadImageChunked(int arg1, arrayWithLength<int> arg2, int arg3, int arg4, int arg5, int arg6, bool arg7, bool arg8, bool arg9)
    {
        ((void(*)(int,arrayWithLength<int>,int,int,int,int,bool,bool,bool))0x034007BC)(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    static void uploadImage(int arg1, arrayWithLength<int> arg2, int arg3, int arg4)
    {
        ((void(*)(int,arrayWithLength<int>,int,int))0x0340085C)(arg1, arg2, arg3, arg4);
    }
    static void decodeJpeg(void *arg1, int arg2, int *arg3, int *arg4)
    {
        ((void(*)(void*,int,int*,int*))0x034008F0)(arg1, arg2, arg3, arg4);
    }
    static void insertZlibAlphaChannelData(void *arg1, int arg2, int arg3, void *arg4, int arg5)
    {
        ((void(*)(void*,int,int,void*,int))0x03400BAC)(arg1, arg2, arg3, arg4, arg5);
    }
    static int LoadTextureData(const char* path, int *outWidth, int *outHeight, int** outPixels)
    {
        return ((int(*)(const char*,int*,int*,int**))0x03400EE8)(path, outWidth, outHeight, outPixels);
    }
    static int LoadTextureData(unsigned char *buffer, unsigned int length, int *outWidth, int *outHeight, int **outPixels)
    {
        return ((int(*)(unsigned char*,unsigned int,int*,int*,int**))0x03401030)(buffer, length, outWidth, outHeight, outPixels);
    }
};
MC_CHECK_SIZE(TextureUtil, 0x1);

} // namespace mc
