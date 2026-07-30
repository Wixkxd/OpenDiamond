#pragma once

namespace mc
{

class fuiFile;
class fuiMatrix;
class fuiObject;
class fuiRect;
class fuiRGBA;

enum class eFuiObjectType
{
    STAGE,
    SHAPE,
    TIMELINE,
    BITMAP,
    UNKNOWN,
    EDITTEXT
};

class fuiRenderNode
{
public:
    unsigned int field_0x0;
    unsigned char field_0x4;
    unsigned char field_0x5;
    unsigned int field_0x8;
    unsigned int field_0xC;
    fuiObject *field_0x10;
    eFuiObjectType field_0x14;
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
    float cursorX;
    float cursorY;
    fuiFile *field_0x48;
    unsigned int field_0x4C;
    unsigned int field_0x50;
    unsigned int field_0x54;
    unsigned int field_0x58;
    unsigned int field_0x5C;
    unsigned int field_0x60;
    unsigned int field_0x64;
    unsigned int field_0x68;
    unsigned int field_0x6C;
    unsigned int field_0x70;
    unsigned int field_0x74;
    unsigned int field_0x78;
    unsigned int field_0x7C;
    unsigned int field_0x80;
    unsigned int field_0x84;
    unsigned int field_0x88;
    unsigned int field_0x8C;
    unsigned int field_0x90;
    unsigned int field_0x94;
    unsigned int field_0x98;
    unsigned int field_0x9C;
    unsigned int field_0xA0;
    unsigned int field_0xA4;
    unsigned int field_0xA8;
    unsigned int field_0xAC;
    unsigned int field_0xB0;
    unsigned int field_0xB4;
    unsigned int field_0xB8;
    unsigned int field_0xBC;
    unsigned int field_0xC0;
    unsigned int field_0xC4;
    unsigned int field_0xC8;
    fuiRGBA *field_0xCC;
    unsigned char field_0xD0;
    fuiRenderNode *field_0xD4;
    fuiRenderNode *field_0xD8;
    unsigned int field_0xDC; // parent?
    unsigned int field_0xE0;

    void generateGlobalMatrix()
    {
        ((void(*)(fuiRenderNode*))0x02BA814C)(this);
    }
    static fuiRenderNode *__ct(fuiRenderNode *ptr, fuiRenderNode *arg2, fuiRenderNode *arg3, fuiObject *arg4, unsigned int arg5, eFuiObjectType arg6, unsigned char arg7, fuiRGBA *arg8, unsigned char arg9, bool arg10, fuiFile *arg11)
    {
        return ((fuiRenderNode*(*)(fuiRenderNode*,fuiRenderNode*,fuiRenderNode*,fuiObject*,unsigned int,eFuiObjectType,unsigned char,fuiRGBA*,unsigned char,bool,fuiFile*))0x02BA8210)(ptr, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11);
    }
    void disableCtor()
    {
        ((void(*)(fuiRenderNode*))0x02BA8BA8)(this);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(fuiRenderNode*,bool))0x02BAF014)(this, disposing);
    }
    void shutdown()
    {
        ((void(*)(fuiRenderNode*))0x02BAF09C)(this);
    }
    void handleAddedToStage()
    {
        ((void(*)(fuiRenderNode*))0x02BAF0A0)(this);
    }
    void findNode(char const *arg1)
    {
        ((void(*)(fuiRenderNode*,char const*))0x02BAF108)(this, arg1);
    }
    void getNodeFromPath(char const *arg1)
    {
        ((void(*)(fuiRenderNode*,char const*))0x02BAF130)(this, arg1);
    }
    void pushMatrix(fuiMatrix &arg1)
    {
        ((void(*)(fuiRenderNode*,fuiMatrix&))0x02BAF18C)(this, arg1);
    }
    void setScrollRectViewport()
    {
        ((void(*)(fuiRenderNode*))0x02BAF29C)(this);
    }
    void popMatrix()
    {
        ((void(*)(fuiRenderNode*))0x02BAF564)(this);
    }
    void clearScrollRectViewport()
    {
        ((void(*)(fuiRenderNode*))0x02BAF590)(this);
    }
    void setVisibility(bool arg1)
    {
        ((void(*)(fuiRenderNode*,bool))0x02BAF628)(this, arg1);
    }
    bool isVisible()
    {
        return ((bool(*)(fuiRenderNode*))0x02BAF64C)(this);
    }
    void setAlpha(float arg1)
    {
        ((void(*)(fuiRenderNode*,float))0x02BAF658)(this, arg1);
    }
    void getAlpha()
    {
        ((void(*)(fuiRenderNode*))0x02BAF660)(this);
    }
    void asTimeline()
    {
        ((void(*)(fuiRenderNode*))0x02BAF668)(this);
    }
    void progogateBounds()
    {
        ((void(*)(fuiRenderNode*))0x02BAF804)(this);
    }
    void setX(float arg1)
    {
        ((void(*)(fuiRenderNode*,float))0x02BAF854)(this, arg1);
    }
    void setY(float arg1)
    {
        ((void(*)(fuiRenderNode*,float))0x02BAF8A4)(this, arg1);
    }
    float getX()
    {
        return ((float(*)(fuiRenderNode*))0x02BAF8F4)(this);
    }
    float getY()
    {
        return ((float(*)(fuiRenderNode*))0x02BAF8FC)(this);
    }
    float getScaleX()
    {
        return ((float(*)(fuiRenderNode*))0x02BAF904)(this);
    }
    void setScaleX(float arg1)
    {
        ((void(*)(fuiRenderNode*,float))0x02BAF924)(this, arg1);
    }
    void setWidth(float arg1)
    {
        ((void(*)(fuiRenderNode*,float))0x02BAF9BC)(this, arg1);
    }
    float getScaleY()
    {
        return ((float(*)(fuiRenderNode*))0x02BAFA98)(this);
    }
    void setScaleY(float arg1)
    {
        ((void(*)(fuiRenderNode*,float))0x02BAFAB8)(this, arg1);
    }
    void setHeight(float arg1)
    {
        ((void(*)(fuiRenderNode*,float))0x02BAFB50)(this, arg1);
    }
    float getWidth()
    {
        return ((float(*)(fuiRenderNode*))0x02BAFBE4)(this);
    }
    float getHeight()
    {
        return ((float(*)(fuiRenderNode*))0x02BAFC20)(this);
    }
    void getParentSpaceBounds(fuiRect *arg1)
    {
        ((void(*)(fuiRenderNode*,fuiRect*))0x02BAFC5C)(this, arg1);
    }
    void getStage()
    {
        ((void(*)(fuiRenderNode*))0x02BAFCA0)(this);
    }
    void getRoot()
    {
        ((void(*)(fuiRenderNode*))0x02BAFCB0)(this);
    }
    void pushMatrix()
    {
        ((void(*)(fuiRenderNode*))0x02BAFCC4)(this);
    }
    void pushColor()
    {
        ((void(*)(fuiRenderNode*))0x02BAFCD8)(this);
    }
    void popColor()
    {
        ((void(*)(fuiRenderNode*))0x02BAFDB8)(this);
    }
    void pushFilterFlags()
    {
        ((void(*)(fuiRenderNode*))0x02BAFDD0)(this);
    }
    void popFilterFlags()
    {
        ((void(*)(fuiRenderNode*))0x02BAFE00)(this);
    }
    void asEditText()
    {
        ((void(*)(fuiRenderNode*))0x02BAFE18)(this);
    }
};
MC_CHECK_SIZE(fuiRenderNode, 0xE4);

} // namespace mc
