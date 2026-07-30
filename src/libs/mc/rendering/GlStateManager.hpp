#pragma once

#include <utils/InstanceAddress.h>

#include <libs/mc/internal/common.h>

#define MC_GL_ZERO                  0
#define MC_GL_ONE                   1
#define MC_GL_SRC_ALPHA             4
#define MC_GL_ONE_MINUS_SRC_ALPHA   5

#define MC_GL_TRIANGLES             0
#define MC_GL_TRIANGLE_FAN          1
#define MC_GL_QUADS                 2
#define MC_GL_QUADS_STRIP           3
#define MC_GL_LINES                 4
#define MC_GL_LINES_STRIP           5

#define MC_GL_MODELVIEW             0
#define MC_GL_PROJECTION            1
#define MC_GL_TEXTURE               2

#define MC_GL_BACK                  0
#define MC_GL_FRONT                 1

#define MC_GL_LEQUAL                2
#define MC_GL_LESS                  3

namespace mc
{

class ByteBuffer;
class FloatBuffer;
class IntBuffer;
class Matrix4f;

class GlStateManager
{
public:
    class BooleanState
    {
    public:
        int state;
        bool enabled;
        
        void setEnabled(bool enabled)
        {
            ((void(*)(BooleanState*,bool))0x030E4AE0)(this, enabled);
        }
        void disable()
        {
            ((void(*)(BooleanState*))0x030E4B10)(this);
        }
        void enable()
        {
            ((void(*)(BooleanState*))0x030E4BF0)(this);
        }
        static BooleanState *__ct(BooleanState *ptr, int arg2)
        {
            return ((BooleanState*(*)(BooleanState*,int))0x031253F8)(ptr, arg2);
        }
    };
    MC_CHECK_SIZE(BooleanState, 0x8);

    class TextureState
    {
    public:
        BooleanState *enabled;
        int texture;
        
        static TextureState *__ct(TextureState *ptr)
        {
            return ((TextureState*(*)(TextureState*))0x03125450)(ptr);
        }
    };
    MC_CHECK_SIZE(TextureState, 0x8);

    class ColorMask
    {
    public:
        bool red, green, blue, alpha;
        
        static ColorMask *__ct(ColorMask *ptr)
        {
            return ((ColorMask*(*)(ColorMask*))0x031257D0)(ptr);
        }
    };
    MC_CHECK_SIZE(ColorMask, 0x4);

    class Color
    {
    public:
        float r, g, b, a;
        
        static Color *__ct(Color *ptr)
        {
            return ((Color*(*)(Color*))0x03125824)(ptr);
        }
        static Color *__ct(Color *ptr, float r, float g, float b, float a)
        {
            return ((Color*(*)(Color*,float,float,float,float))0x0312587C)(ptr, r, g, b, a);
        }
    };
    MC_CHECK_SIZE(Color, 0x10);

    class AlphaState
    {
    public:
        BooleanState *mode;
        int func;
        float reference;

        static AlphaState *__ct(AlphaState *ptr)
        {
            return ((AlphaState*(*)(AlphaState*))0x03125930)(ptr);
        }
    };
    MC_CHECK_SIZE(AlphaState, 0xC);

    class ColorMaterialState
    {
    public:
        BooleanState *enabled;
        int face;
        int mode;
        
        static ColorMaterialState *__ct(ColorMaterialState *ptr)
        {
            return ((ColorMaterialState*(*)(ColorMaterialState*))0x031259AC)(ptr);
        }
    };
    MC_CHECK_SIZE(ColorMaterialState, 0xC);
    
    class BlendState
    {
    public:
        BooleanState *mode;
        int srcRgb;
        int dstRgb;
        int srcAlpha;
        int dstAlpha;

        static BlendState *__ct(BlendState *ptr)
        {
            return ((BlendState*(*)(BlendState*))0x03125A24)(ptr);
        }
    };
    MC_CHECK_SIZE(BlendState, 0x14);

    class DepthState
    {
    public:
        BooleanState *mode;
        bool mask;
        int func;

        static DepthState *__ct(DepthState *ptr)
        {
            return ((DepthState*(*)(DepthState*))0x03125AA4)(ptr);
        }
    };
    MC_CHECK_SIZE(DepthState, 0xC);

    class FogState
    {
    public:
        BooleanState *enabled;
        int mode;
        float intenisty;
        float start;
        float end;

        static FogState *__ct(FogState *ptr)
        {
            return ((FogState*(*)(FogState*))0x03125B1C)(ptr);
        }
    };
    MC_CHECK_SIZE(FogState, 0x14);

    class CullState
    {
    public:
        BooleanState* enabled;
        int mode;

        static CullState *__ct(CullState *ptr)
        {
            return ((CullState*(*)(CullState*))0x03125BA8)(ptr);
        }
    };
    MC_CHECK_SIZE(CullState, 0x8);

    class PolygonOffsetState
    {
    public:
        unsigned int field_0x0;
        unsigned int field_0x4;
        unsigned int field_0x8;
        unsigned int field_0xC;

        static PolygonOffsetState *__ct(PolygonOffsetState *ptr)
        {
            return ((PolygonOffsetState*(*)(PolygonOffsetState*))0x03125C18)(ptr);
        }
    };
    MC_CHECK_SIZE(PolygonOffsetState, 0x10);

    class ColorLogicState
    {
    public:
        unsigned int field_0x0;
        unsigned int field_0x4;

        static ColorLogicState *__ct(ColorLogicState *ptr)
        {
            return ((ColorLogicState*(*)(ColorLogicState*))0x03125CAC)(ptr);
        }
    };
    MC_CHECK_SIZE(ColorLogicState, 0x8);

    class ClearState
    {
    public:
        double depth;
        Color *color;
        int stencil;

        static ClearState *__ct(ClearState *ptr)
        {
            return ((ClearState*(*)(ClearState*))0x03125D1C)(ptr);
        }
    };
    MC_CHECK_SIZE(ClearState, 0x10);

    class StencilFunc
    {
    public:
        unsigned int field_0x0;
        unsigned int field_0x4;
        unsigned int field_0x8;

        static StencilFunc *__ct(StencilFunc *ptr)
        {
            return ((StencilFunc*(*)(StencilFunc*))0x03125DA8)(ptr);
        }
    };
    MC_CHECK_SIZE(StencilFunc, 0xC);

    class StencilState
    {
    public:
        static StencilState *__ct(StencilState *ptr)
        {
            return ((StencilState*(*)(StencilState*))0x03125E00)(ptr);
        }
    };
    MC_CHECK_SIZE(StencilState, 0x1);

    enum TexGen { S, T, R, Q };
    
    class TexGenCoord
    {
    public:
        static TexGenCoord *__ct(TexGenCoord *ptr, int arg2, int arg3)
        {
            return ((TexGenCoord*(*)(TexGenCoord*,int,int))0x03125E94)(ptr, arg2, arg3);
        }
    };
    MC_CHECK_SIZE(TexGenCoord, 0x1);

    class TexGenState
    {
    public:
        static TexGenState *__ct(TexGenState *ptr)
        {
            return ((TexGenState*(*)(TexGenState*))0x03125F20)(ptr);
        }
    };
    MC_CHECK_SIZE(TexGenState, 0x1);

    static TextureState **TEXTURES; // TEXTURES[8]
    static int &sActiveTexture;
    
    static void bindTexture(int arg1)
    {
        ((void(*)(int))0x030E4750)(arg1);
    }
    static void enableState(int arg1)
    {
        ((void(*)(int))0x030E489C)(arg1);
    }
    static void disableState(int arg1)
    {
        ((void(*)(int))0x030E49B0)(arg1);
    }
    static void disableLighting()
    {
        ((void(*)())0x030E4B24)();
    }
    static void pushMatrix()
    {
        ((void(*)())0x030E4B3C)();
    }
    static void translatef(float x, float y, float z)
    {
        ((void(*)(float,float,float))0x030E4B54)(x, y, z);
    }
    static void scalef(float x, float y, float z)
    {
        ((void(*)(float,float,float))0x030E4B6C)(x, y, z);
    }
    static void rotatef(float angle, float x, float y, float z)
    {
        ((void(*)(float,float,float,float))0x030E4B84)(angle, x, y, z);
    }
    static void color4f(float r, float g, float b, float a)
    {
        ((void(*)(float,float,float,float))0x030E4BA8)(r, g, b, a);
    }
    static void popMatrix()
    {
        ((void(*)())0x030E4BD8)();
    }
    static void enableLighting()
    {
        ((void(*)())0x030E4C04)();
    }
    static void enableBlend()
    {
        ((void(*)())0x030E5284)();
    }
    static void blendFunc(int arg1, int arg2)
    {
        ((void(*)(int,int))0x030E52A0)(arg1, arg2);
    }
    static void polygonOffset(float arg1, float arg2)
    {
        ((void(*)(float,float))0x030E52D4)(arg1, arg2);
    }
    static void depthMask(bool arg1)
    {
        ((void(*)(bool))0x030E52FC)(arg1);
    }
    static void disableBlend()
    {
        ((void(*)())0x030E5328)();
    }
    static void disableTexture()
    {
        ((void(*)())0x030E6268)();
    }
    static void enableTexture()
    {
        ((void(*)())0x030E6294)();
    }
    static void normal3f(float arg1, float arg2, float arg3)
    {
        ((void(*)(float,float,float))0x030E9390)(arg1, arg2, arg3);
    }
    static void color3f(float arg1, float arg2, float arg3)
    {
        ((void(*)(float,float,float))0x030E9394)(arg1, arg2, arg3);
    }
    static void disableDepthTest()
    {
        ((void(*)())0x030E9B9C)();
    }
    static void enableDepthTest()
    {
        ((void(*)())0x030E9BB8)();
    }
    static void depthFunc(int arg1)
    {
        ((void(*)(int))0x030E9BD4)(arg1);
    }
    static void lineWidth(float arg1)
    {
        ((void(*)(float))0x030E9BFC)(arg1);
    }
    static void multiTexCoord2f(float arg1, float arg2)
    {
        ((void(*)(float,float))0x030F9704)(arg1, arg2);
    }
    static void disableCull()
    {
        ((void(*)())0x030F974C)();
    }
    static void enableCull()
    {
        ((void(*)())0x030F9768)();
    }
    static void matrixMode(int mode)
    {
        ((void(*)(int))0x03103064)(mode);
    }
    static void loadIdentity()
    {
        ((void(*)())0x03103080)();
    }
    static void scaled(double arg1, double arg2, double arg3)
    {
        ((void(*)(double,double,double))0x03103098)(arg1, arg2, arg3);
    }
    static void perspective(float arg1, float arg2, float arg3, float arg4)
    {
        ((void(*)(float,float,float,float))0x031030BC)(arg1, arg2, arg3, arg4);
    }
    static void texParameteri(int arg1, int arg2, int arg3)
    {
        ((void(*)(int,int,int))0x03103890)(arg1, arg2, arg3);
    }
    static void viewport(int arg1, int arg2, int arg3, int arg4)
    {
        ((void(*)(int,int,int,int))0x031056B8)(arg1, arg2, arg3, arg4);
    }
    static void enableAlphaTest()
    {
        ((void(*)())0x031056BC)();
    }
    static void alphaFunc(int arg1, float arg2)
    {
        ((void(*)(int,float))0x031056D8)(arg1, arg2);
    }
    static void colorMask(bool arg1, bool arg2, bool arg3, bool arg4)
    {
        ((void(*)(bool,bool,bool,bool))0x03105704)(arg1, arg2, arg3, arg4);
    }
    static void fogStart(float arg1)
    {
        ((void(*)(float))0x03105E60)(arg1);
    }
    static void fogEnd(float arg1)
    {
        ((void(*)(float))0x03105E84)(arg1);
    }
    static void fogDensity(float arg1)
    {
        ((void(*)(float))0x03105EA8)(arg1);
    }
    static void clearColor(float arg1, float arg2, float arg3, float arg4)
    {
        ((void(*)(float,float,float,float))0x03105ECC)(arg1, arg2, arg3, arg4);
    }
    static void clear(int arg1)
    {
        ((void(*)(int))0x031078C8)(arg1);
    }
    static void getMatrix(int arg1, FloatBuffer *arg2)
    {
        ((void(*)(int,FloatBuffer*))0x031078E4)(arg1, arg2);
    }
    static void glFog(int arg1, FloatBuffer *arg2)
    {
        ((void(*)(int,FloatBuffer*))0x031080C4)(arg1, arg2);
    }
    static void fogMode(int arg1)
    {
        ((void(*)(int))0x03108294)(arg1);
    }
    static void enableColorMaterial()
    {
        ((void(*)())0x031082BC)();
    }
    static void colorMaterial(int arg1, int arg2)
    {
        ((void(*)(int,int))0x031082D8)(arg1, arg2);
    }
    static void enableFog()
    {
        ((void(*)())0x03108BA4)();
    }
    static void disableFog()
    {
        ((void(*)())0x03108C44)();
    }
    static void disableAlphaTest()
    {
        ((void(*)())0x03108E10)();
    }
    static void enableRescaleNormal()
    {
        ((void(*)())0x0310B1A8)();
    }
    static void cullFace(int mode)
    {
        ((void(*)(int))0x0310B2BC)(mode);
    }
    static void blendFuncSeparate(int arg1, int arg2, int arg3, int arg4)
    {
        ((void(*)(int,int,int,int))0x0310B478)(arg1, arg2, arg3, arg4);
    }
    static void ortho(double arg1, double arg2, double arg3, double arg4, double arg5, double arg6)
    {
        ((void(*)(double,double,double,double,double,double))0x03110D4C)(arg1, arg2, arg3, arg4, arg5, arg6);
    }
    static void disableRescaleNormal()
    {
        ((void(*)())0x03111FB8)();
    }
    static void setupSolidRenderingTextureCombine(int arg1)
    {
        ((void(*)(int))0x03116AB0)(arg1);
    }
    static void tearDownSolidRenderingTextureCombine()
    {
        ((void(*)())0x03116AB4)();
    }
    static void disableColorMaterial()
    {
        ((void(*)())0x03116AB8)();
    }
    static void texLayerColor3f(int arg1, float arg2, float arg3, float arg4)
    {
        ((void(*)(int,float,float,float))0x0311ECB0)(arg1, arg2, arg3, arg4);
    }
    static void texParameteri(int arg1, int arg2)
    {
        ((void(*)(int,int))0x031216D4)(arg1, arg2);
    }
    static void enableLight(int arg1)
    {
        ((void(*)(int))0x03124BE0)(arg1);
    }
    static void disableLight(int arg1)
    {
        ((void(*)(int))0x03124C04)(arg1);
    }
    static void light(int arg1, int arg2, FloatBuffer *arg3)
    {
        ((void(*)(int,int,FloatBuffer*))0x03124C28)(arg1, arg2, arg3);
    }
    static void lightModel(int arg1, FloatBuffer *arg2)
    {
        ((void(*)(int,FloatBuffer*))0x03124CB4)(arg1, arg2);
    }
    static void getFogStart()
    {
        ((void(*)())0x03124CE4)();
    }
    static void getFogEnd()
    {
        ((void(*)())0x03124CF4)();
    }
    static void enablePolygonOffset()
    {
        ((void(*)())0x03124D04)();
    }
    static void disablePolygonOffset()
    {
        ((void(*)())0x03124D20)();
    }
    static void getTexGen(GlStateManager::TexGen arg1)
    {
        ((void(*)(GlStateManager::TexGen))0x03124D3C)(arg1);
    }
    static void enableTexGen(GlStateManager::TexGen arg1)
    {
        ((void(*)(GlStateManager::TexGen))0x03124D94)(arg1);
    }
    static void disableTexGen(GlStateManager::TexGen arg1)
    {
        ((void(*)(GlStateManager::TexGen))0x03124DD4)(arg1);
    }
    static void texGenMode(GlStateManager::TexGen arg1, int arg2)
    {
        ((void(*)(GlStateManager::TexGen,int))0x03124E14)(arg1, arg2);
    }
    static void texGenParam(GlStateManager::TexGen arg1, int arg2, FloatBuffer *arg3)
    {
        ((void(*)(GlStateManager::TexGen,int,FloatBuffer*))0x03124E5C)(arg1, arg2, arg3);
    }
    static void activeTexture(int arg1)
    {
        ((void(*)(int))0x03124EEC)(arg1);
    }
    static int genTexture()
    {
        return ((int(*)())0x03124EF8)();
    }
    static void deleteTexture(int arg1)
    {
        ((void(*)(int))0x03124F10)(arg1);
    }
    static void deleteTextures(IntBuffer *arg1)
    {
        ((void(*)(IntBuffer*))0x03125018)(arg1);
    }
    static void genTextures(IntBuffer *arg1)
    {
        ((void(*)(IntBuffer*))0x031250B4)(arg1);
    }
    static void texImage2D(int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, ByteBuffer *arg9)
    {
        ((void(*)(int,int,int,int,int,int,int,int,ByteBuffer*))0x03125158)(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    static void enableNormalize()
    {
        ((void(*)())0x031251CC)();
    }
    static void disableNormalize()
    {
        ((void(*)())0x031251E4)();
    }
    static void shadeModel(int arg1)
    {
        ((void(*)(int))0x031251FC)(arg1);
    }
    static void clearDepth(double arg1)
    {
        ((void(*)(double))0x03125214)(arg1);
    }
    static void rotated(double arg1, double arg2, double arg3, double arg4)
    {
        ((void(*)(double,double,double,double))0x03125224)(arg1, arg2, arg3, arg4);
    }
    static void translated(double arg1, double arg2, double arg3)
    {
        ((void(*)(double,double,double))0x03125258)(arg1, arg2, arg3);
    }
    static void multMatrix(FloatBuffer *arg1)
    {
        ((void(*)(FloatBuffer*))0x0312527C)(arg1);
    }
    static void multMatrix(Matrix4f *arg1)
    {
        ((void(*)(Matrix4f*))0x0312529C)(arg1);
    }
    static void callList(int arg1)
    {
        ((void(*)(int))0x031252B8)(arg1);
    }
    static void newList(int arg1, int arg2)
    {
        ((void(*)(int,int))0x031252DC)(arg1, arg2);
    }
    static void endList(int arg1)
    {
        ((void(*)(int))0x031252FC)(arg1);
    }
    static void deleteLists(int arg1, int arg2)
    {
        ((void(*)(int,int))0x03125314)(arg1, arg2);
    }
    static void callLists(IntBuffer *arg1)
    {
        ((void(*)(IntBuffer*))0x03125338)(arg1);
    }
    static void genLists(int arg1)
    {
        ((void(*)(int))0x031253DC)(arg1);
    }
    static void staticCtor()
    {
        ((void(*)())0x031254C0)();
    }
    static void flush()
    {
        ((void(*)())0x03125784)();
    }
    static void disableClientState(int arg1)
    {
        ((void(*)(int))0x03125788)(arg1);
    }
    static void glColor3f(float arg1, float arg2, float arg3)
    {
        ((void(*)(float,float,float))0x0312578C)(arg1, arg2, arg3);
    }
    static void glMultMatrixf(float *arg1)
    {
        ((void(*)(float*))0x031257AC)(arg1);
    }
    static void setProfile()
    {
        ((void(*)())0x031257C8)();
    }
    static void unsetProfile()
    {
        ((void(*)())0x031257CC)();
    }
};
MC_CHECK_SIZE(GlStateManager, 0x1);

} // namespace mc
