/*
しゃるるのDMから保全

NO_INLINE void hookSign(SignBlockEntity* sign){
    std::basic_string<wchar_t> one = sign->str1;
    std::basic_string<wchar_t> two = sign->str2;
    std::basic_string<wchar_t> three = sign->str3;
    std::basic_string<wchar_t> four = sign->str4;
    //1行目
    GlStateManager::disableCull();
    if(one.size() > 0){
        GlStateManager::pushMatrix();
        GlStateManager::translatef(-tofloat(one.size()) / 28.0fl,0.6fl,0.09fl);
        GlStateManager::scalef(0.08fl,-0.08fl,0.08fl);
        GlStateManager::color4f(0.0fl,0.0fl,0.0fl,1.0fl);
        DrawString(one);
        GlStateManager::popMatrix();
    }
    //2行目
    if(two.size() > 0) {
        GlStateManager::pushMatrix();
        GlStateManager::translatef(-tofloat(two.size()) / 28.0fl,0.5fl,0.09fl);
        GlStateManager::scalef(0.08fl,-0.08fl,0.08fl);
        GlStateManager::color4f(0.0fl,0.0fl,0.0fl,1.0fl);
        DrawString(two);
        GlStateManager::popMatrix();
    }
    //3行目
    if(three.size() > 0){
        GlStateManager::pushMatrix();
        GlStateManager::translatef(-tofloat(three.size()) / 28.0fl,0.4fl,0.09fl);
        GlStateManager::scalef(0.08fl,-0.08fl,0.08fl);
        GlStateManager::color4f(0.0fl,0.0fl,0.0fl,1.0fl);
        DrawString(three);
        GlStateManager::popMatrix();
    }
    //4行目
    if(four.size() > 0){
        GlStateManager::pushMatrix();
        GlStateManager::translatef(-tofloat(four.size()) / 28.0fl,0.3fl,0.09fl);
        GlStateManager::scalef(0.08fl,-0.08fl,0.08fl);
        GlStateManager::color4f(0.0fl,0.0fl,0.0fl,1.0fl);
        DrawString(four);
        GlStateManager::popMatrix();
    }
    GlStateManager::enableCull();
}

2
void DrawString(std::basic_string<wchar_t> str){
    CustomFont* font = CustomFont::GetInstance();
    if(!font->isloaded) return;
    Textures* tex = Minecraft::GetInstance()->textures;
    tex->bind(font->textureId);
    BufferBuilder* builder = Tesselator::getInstance()->getBuilder();
    float Xnext = 0.0fl;
    float Ynext = 0.0fl;
    float offset = 1.0fl;
    for(int i = 0; i < str.size(); i++){
        wchar_t chara = str.c_str()[i];
        float Ustart = tofloat((chara % 256) * 16) / 4096.0fl;
        float Uend = Ustart + (16.0fl / 4096.0fl);
        float Vstart = tofloat((chara / 256) * 16) / 4096.0fl;
        float Vend = Vstart + (16.0fl / 4096.0fl);
        builder->begin();
        builder->vertexUV(Xnext,Ynext,0.0fl,Ustart,Vstart);
        builder->vertexUV(Xnext + offset,Ynext,0.0fl,Uend,Vstart);
        builder->vertexUV(Xnext + offset,Ynext + offset,0.0fl,Uend,Vend);
        builder->vertexUV(Xnext,Ynext + offset,0.0fl,Ustart,Vend);
        builder->end();
        Xnext += 0.9fl;
    }
}

class CustomFont{
    public:
    bool isloaded;
    int32_t textureId;


    static inline CustomFont* GetInstance(){
        return (CustomFont*)0x3fff0000;
    }

    inline void LoadPngandGenTexID(){
        File* file = new File("/vol/external01/Sharuru/Font.png"WSTR);
        if(!file->exits()) return;
        FileInputStream* fis = new FileInputStream(*file);
        int filesize = fis->filesize();
        unsigned char* imagebuf = (unsigned char*)mem::malloc(filesize + 1);
        fis->read(arrayWithLength<unsigned char>(imagebuf,filesize));
        fis->close();
        BufferedImage* image = BufferedImage::Ctor(0,imagebuf,filesize);
        this->textureId = GlStateManager::genTexture();
        Minecraft::GetInstance()->textures->loadTexture(image,this->textureId);
        this->isloaded = true;
    }
};

3
void DrawString(std::basic_string<wchar_t> str){
    Fui* fui = Fui::GetInstance();
    FuiTTFFontSet::FontSizeData* sizedata = fui->GetCurrentFontSet()->GetCurrentFontSizeData();
    Textures* tex = Minecraft::GetInstance()->textures;
    tex->bind(sizedata->GetTextureIndex());
    BufferBuilder* builder = Tesselator::getInstance()->getBuilder();
    float Xnext = 0.0fl;
    float Ynext = 0.0fl;
    float offset = 1.0fl;
    for(int i = 0; i < str.size(); i++){
        wchar_t chara = str.c_str()[i];
        float Ustart;
        float Vstart;
        sizedata->GetGlyphTexPos(chara,&Ustart,&Vstart);
        float Uend = Ustart + 0.05fl;
        float Vend = Vstart + 0.05fl;
        builder->begin();
        builder->vertexUV(Xnext,Ynext,0.0fl,Ustart,Vstart);
        builder->vertexUV(Xnext + offset,Ynext,0.0fl,Uend,Vstart);
        builder->vertexUV(Xnext + offset,Ynext + offset,0.0fl,Uend,Vend);
        builder->vertexUV(Xnext,Ynext + offset,0.0fl,Ustart,Vend);
        builder->end();
        Xnext += 0.9fl;
    }
}

Fui.hpp

#ifndef __FUI__HPP
#define __FUI__HPP

#include <net/library/types.hpp>
#include <net/library/vector.hpp>
#include <net/library.h>

class FuiTTFFontSet
{
public:
    class FontSizeData
    {
        public:
        int GetTextureIndex(){
            return ((int(*)(FontSizeData*))0x02BE3CA0)(this);
        }

        void LoadAndUploadGlyph(int chara){
            ((void(*)(FontSizeData*,int))0x02BE5938)(this,chara);
            *(bool*)(this + 0x68) = true;//テクスチャ更新のフラグ?
            ((void(*)(FontSizeData*))0x02BE5B08)(this);
        }

        void GetGlyphTexPos(unsigned short chara,float* u,float* v){
            ((void(*)(FontSizeData*,unsigned short,float*,float*))0x02BE4BF4)
            (this,chara,u,v);
            if(*u < 0.0fl || *v < 0.0fl){
                LoadAndUploadGlyph(chara);
                ((void(*)(FontSizeData*,unsigned short,float*,float*))0x02BE4BF4)(this,chara,u,v);
            }
        }

    };
    uint32_t field_0x0;
    uint32_t field_0x4;
    uint32_t field_0x8;
    uint32_t field_0xc;
    uint32_t field_0x10;
    uint32_t field_0x14;
    uint32_t field_0x18;
    uint32_t field_0x1c;
    uint32_t field_0x20;
    uint32_t field_0x24;
    uint32_t field_0x28;
    uint32_t field_0x2c;
    uint32_t field_0x30;
    uint32_t field_0x34;
    std::vector<FontSizeData*> datalist;
    uint32_t field_0x48;

    FontSizeData *GetCurrentFontSizeData()
    {
        return this->datalist[this->datalist.size() - 1];
    }
};

class Fui
{

public:
    uint32_t field_0x0;
    uint32_t field_0x4;
    uint32_t field_0x8;
    uint32_t field_0xc;
    uint32_t field_0x10;
    uint32_t field_0x14;
    uint32_t field_0x18;
    uint32_t field_0x1c;
    uint32_t field_0x20;
    uint32_t field_0x24;
    uint32_t field_0x28;
    uint32_t field_0x2c;
    uint32_t field_0x30;
    uint32_t field_0x34;
    uint32_t field_0x38;
    uint32_t field_0x3c;
    uint32_t field_0x40;
    uint32_t field_0x44;
    uint32_t field_0x48;
    uint32_t field_0x4c;
    uint32_t field_0x50;
    uint32_t field_0x54;
    uint32_t field_0x58;
    uint32_t field_0x5c;
    uint32_t field_0x60;
    uint32_t field_0x64;
    uint32_t field_0x68;
    uint32_t field_0x6c;
    uint32_t field_0x70;
    uint32_t field_0x74;
    uint32_t field_0x78;
    uint32_t field_0x7c;
    uint32_t field_0x80;
    uint32_t field_0x84;
    uint32_t field_0x88;
    uint32_t field_0x8c;
    uint32_t field_0x90;
    uint32_t field_0x94;
    uint32_t field_0x98;
    uint32_t field_0x9c;
    uint32_t field_0xa0;
    uint32_t field_0xa4;
    uint32_t field_0xa8;
    uint32_t field_0xac;
    uint32_t field_0xb0;
    uint32_t field_0xb4;
    uint32_t field_0xb8;
    uint32_t field_0xbc;
    uint32_t field_0xc0;
    uint32_t field_0xc4;
    uint32_t field_0xc8;
    uint32_t field_0xcc;
    uint32_t field_0xd0;
    uint32_t field_0xd4;
    uint32_t field_0xd8;
    uint32_t field_0xdc;
    uint32_t field_0xe0;
    uint32_t field_0xe4;
    uint32_t field_0xe8;
    uint32_t field_0xec;
    uint32_t field_0xf0;
    uint32_t field_0xf4;
    uint32_t field_0xf8;
    uint32_t field_0xfc;
    uint32_t field_0x100;
    uint32_t field_0x104;
    uint32_t field_0x108;
    uint32_t field_0x10c;
    uint32_t field_0x110;
    uint32_t field_0x114;
    uint32_t field_0x118;
    uint32_t field_0x11c;
    uint32_t field_0x120;
    uint32_t field_0x124;
    uint32_t field_0x128;
    uint32_t field_0x12c;
    uint32_t field_0x130;
    uint32_t field_0x134;
    uint32_t field_0x138;
    uint32_t field_0x13c;
    uint32_t field_0x140;
    uint32_t field_0x144;
    uint32_t field_0x148;
    uint32_t field_0x14c;
    uint32_t field_0x150;
    uint32_t field_0x154;
    uint32_t field_0x158;
    uint32_t field_0x15c;
    uint32_t field_0x160;
    uint32_t field_0x164;
    uint32_t field_0x168;
    uint32_t field_0x16c;
    uint32_t field_0x170;
    uint32_t field_0x174;
    uint32_t field_0x178;
    uint32_t field_0x17c;
    uint32_t field_0x180;
    uint32_t field_0x184;
    uint32_t field_0x188;
    uint32_t field_0x18c;
    uint32_t field_0x190;
    uint32_t field_0x194;
    uint32_t field_0x198;
    uint32_t field_0x19c;
    uint32_t field_0x1a0;
    uint32_t field_0x1a4;
    uint32_t field_0x1a8;
    uint32_t field_0x1ac;
    uint32_t field_0x1b0;
    uint32_t field_0x1b4;
    uint32_t field_0x1b8;
    uint32_t field_0x1bc;
    uint32_t field_0x1c0;
    uint32_t field_0x1c4;
    uint32_t field_0x1c8;
    uint32_t field_0x1cc;
    uint32_t field_0x1d0;
    uint32_t field_0x1d4;
    uint32_t field_0x1d8;
    uint32_t field_0x1dc;
    uint32_t field_0x1e0;
    uint32_t field_0x1e4;
    uint32_t field_0x1e8;
    uint32_t field_0x1ec;
    uint32_t field_0x1f0;
    uint32_t field_0x1f4;
    uint32_t field_0x1f8;
    uint32_t field_0x1fc;
    uint32_t field_0x200;
    uint32_t field_0x204;
    uint32_t field_0x208;
    uint32_t field_0x20c;
    uint32_t field_0x210;
    uint32_t field_0x214;
    uint32_t field_0x218;
    uint32_t field_0x21c;
    uint32_t field_0x220;
    uint32_t field_0x224;
    uint32_t field_0x228;
    uint32_t field_0x22c;
    uint32_t field_0x230;
    uint32_t field_0x234;
    uint32_t field_0x238;
    uint32_t field_0x23c;
    uint32_t field_0x240;
    uint32_t field_0x244;
    uint32_t field_0x248;
    uint32_t field_0x24c;
    uint32_t field_0x250;
    uint32_t field_0x254;
    uint32_t field_0x258;
    uint32_t field_0x25c;
    uint32_t field_0x260;
    uint32_t field_0x264;
    uint32_t field_0x268;
    uint32_t field_0x26c;
    uint32_t field_0x270;
    uint32_t field_0x274;
    uint32_t field_0x278;
    uint32_t field_0x27c;
    uint32_t field_0x280;
    uint32_t field_0x284;
    uint32_t field_0x288;
    uint32_t field_0x28c;
    uint32_t field_0x290;
    uint32_t field_0x294;
    uint32_t field_0x298;
    uint32_t field_0x29c;
    uint32_t field_0x2a0;
    uint32_t field_0x2a4;
    uint32_t field_0x2a8;
    uint32_t field_0x2ac;
    uint32_t field_0x2b0;
    uint32_t field_0x2b4;
    uint32_t field_0x2b8;
    uint32_t field_0x2bc;
    uint32_t field_0x2c0;
    uint32_t field_0x2c4;
    uint32_t field_0x2c8;
    uint32_t field_0x2cc;
    uint32_t field_0x2d0;
    uint32_t field_0x2d4;
    uint32_t field_0x2d8;
    uint32_t field_0x2dc;
    uint32_t field_0x2e0;
    uint32_t field_0x2e4;
    uint32_t field_0x2e8;
    uint32_t field_0x2ec;
    uint32_t field_0x2f0;
    uint32_t field_0x2f4;
    uint32_t field_0x2f8;
    uint32_t field_0x2fc;
    uint32_t field_0x300;
    uint32_t field_0x304;
    uint32_t field_0x308;
    uint32_t field_0x30c;
    uint32_t field_0x310;
    uint32_t field_0x314;
    uint32_t field_0x318;
    uint32_t field_0x31c;
    uint32_t field_0x320;
    uint32_t field_0x324;
    uint32_t field_0x328;
    uint32_t field_0x32c;
    uint32_t field_0x330;
    uint32_t field_0x334;
    uint32_t field_0x338;
    uint32_t field_0x33c;
    uint32_t field_0x340;
    uint32_t field_0x344;
    uint32_t field_0x348;
    uint32_t field_0x34c;
    uint32_t field_0x350;
    uint32_t field_0x354;
    uint32_t field_0x358;
    uint32_t field_0x35c;
    uint32_t field_0x360;
    uint32_t field_0x364;
    uint32_t field_0x368;
    uint32_t field_0x36c;
    uint32_t field_0x370;
    uint32_t field_0x374;
    uint32_t field_0x378;
    uint32_t field_0x37c;
    uint32_t field_0x380;
    uint32_t field_0x384;
    uint32_t field_0x388;
    uint32_t field_0x38c;
    uint32_t field_0x390;
    uint32_t field_0x394;
    uint32_t field_0x398;
    uint32_t field_0x39c;
    uint32_t field_0x3a0;
    uint32_t field_0x3a4;
    uint32_t field_0x3a8;
    uint32_t field_0x3ac;
    uint32_t field_0x3b0;
    uint32_t field_0x3b4;
    uint32_t field_0x3b8;
    uint32_t field_0x3bc;
    uint32_t field_0x3c0;
    uint32_t field_0x3c4;
    uint32_t field_0x3c8;
    uint32_t field_0x3cc;
    std::vector<FuiTTFFontSet *> fontsets;
    uint32_t field_0x3e0;
    uint32_t field_0x3e4;
    uint32_t field_0x3e8;
    uint32_t field_0x3ec;
    uint32_t field_0x3f0;
    uint32_t field_0x3f4;
    uint32_t field_0x3f8;
    uint32_t field_0x3fc;
    uint32_t field_0x400;
    uint32_t field_0x404;
    uint32_t field_0x408;
    uint32_t field_0x40c;
    uint32_t field_0x410;
    uint32_t field_0x414;
    uint32_t field_0x418;
    uint32_t field_0x41c;
    uint32_t field_0x420;
    uint32_t field_0x424;
    uint32_t field_0x428;
    uint32_t field_0x42c;
    uint32_t field_0x430;

    static Fui *GetInstance()
    {
        return *(Fui **)0x109F75A8;
    }

    FuiTTFFontSet *GetCurrentFontSet()
    {
        std::vector<FuiTTFFontSet *> fontsets = this->fontsets;
        return fontsets[fontsets.size() - 1];
    }
};

#endif

hook point memo image url
https://cdn.discordapp.com/attachments/1144602397612716143/1358032752716419082/image.png?ex=67f25e0f&is=67f10c8f&hm=716754f0a2170d67a807a5f7e0e6928a005c05791056ac9ec60e28ca6d5b1b5d&
*/