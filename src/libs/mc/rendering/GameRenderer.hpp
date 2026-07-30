#pragma once

#include <libs/mc/internal/boost/shared_ptr.hpp>
#include <libs/mc/internal/std/string.hpp>

namespace mc
{

class BlockPos;
class Cullder;
class Culler;
class ElementStorage;
class Entity;
class Font;
class ItemInstance;
class Level;
class LevelChunk;
class LevelRenderer;
class LevelRenderer;
class LivingEntity;
class Minecraft;
class Player;
class ResourceManager;
class SparseLightStorage;

class GameRenderer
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
    unsigned int tickCount;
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
    unsigned int field_0xCC;
    unsigned int field_0xD0;
    unsigned int field_0xD4;
    unsigned int field_0xD8;
    unsigned int field_0xDC;
    unsigned int field_0xE0;
    unsigned int field_0xE4;
    unsigned int field_0xE8;
    unsigned int field_0xEC;
    unsigned int field_0xF0;
    unsigned int field_0xF4;
    unsigned int field_0xF8;
    unsigned int field_0xFC;
    unsigned int field_0x100;
    unsigned int field_0x104;
    unsigned int field_0x108;
    unsigned int field_0x10C;
    float fovValue;
    unsigned int field_0x114;
    unsigned int field_0x118;
    unsigned int field_0x11C;
    unsigned int field_0x120;
    unsigned int field_0x124;
    unsigned int field_0x128;
    unsigned int field_0x12C;
    unsigned int field_0x130;
    unsigned int field_0x134;
    unsigned int field_0x138;
    unsigned int field_0x13C;
    unsigned int field_0x140;
    unsigned int field_0x144;
    unsigned int field_0x148;
    unsigned int field_0x14C;
    unsigned int field_0x150;
    unsigned int field_0x154;
    unsigned int field_0x158;
    unsigned int field_0x15C;
    unsigned int field_0x160;
    unsigned int field_0x164;
    unsigned int field_0x168;
    unsigned int field_0x16C;
    unsigned int field_0x170;
    unsigned int field_0x174;
    unsigned int field_0x178;
    unsigned int field_0x17C;
    unsigned int field_0x180;
    unsigned int field_0x184;
    unsigned int field_0x188;
    unsigned int field_0x18C;
    unsigned int field_0x190;
    unsigned int field_0x194;
    unsigned int field_0x198;
    unsigned int field_0x19C;
    unsigned int field_0x1A0;
    unsigned int field_0x1A4;
    unsigned int field_0x1A8;
    unsigned int field_0x1AC;
    unsigned int field_0x1B0;
    unsigned int field_0x1B4;
    unsigned int field_0x1B8;
    unsigned int field_0x1BC;
    unsigned int field_0x1C0;
    unsigned int field_0x1C4;
    unsigned int field_0x1C8;
    unsigned int field_0x1CC;
    unsigned int field_0x1D0;
    unsigned int field_0x1D4;
    unsigned int field_0x1D8;
    unsigned int field_0x1DC;
    unsigned int field_0x1E0;
    unsigned int field_0x1E4;
    unsigned int field_0x1E8;
    unsigned int field_0x1EC;
    unsigned int field_0x1F0;
    unsigned int field_0x1F4;
    unsigned int field_0x1F8;
    unsigned int field_0x1FC;

    static void renderNameTagInWorld(Font *arg1, mstd::wstring &arg2, float arg3, float arg4, float arg5, int arg6, float arg7, float arg8, bool arg9, bool arg10, int arg11, float arg12)
    {
        ((void(*)(Font*,mstd::wstring&,float,float,float,int,float,float,bool,bool,int,float))0x030E9C14)(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12);
    }
    int getLightTexture(int arg1, Level *arg2)
    {
        return ((int(*)(GameRenderer*,int,Level*))0x030FB3E4)(this, arg1, arg2);
    }
    static void runUpdate(void *arg1)
    {
        ((void(*)(void*))0x030FB454)(arg1);
    }
    static GameRenderer *__ct(void *ptr, Minecraft *arg2, ResourceManager *arg3)
    {
        return ((GameRenderer*(*)(void*,Minecraft*,ResourceManager*))0x030FB90C)(ptr, arg2, arg3);
    }
    void __dt(bool disposing = false)
    {
        ((void(*)(GameRenderer*,bool))0x030FC6A8)(this, disposing);
    }
    int getTickCount()
    {
        return ((int(*)(GameRenderer*))0x030FC80C)(this);
    }
    void postEffectActive()
    {
        ((void(*)(GameRenderer*))0x030FC814)(this);
    }
    void shutdownEffect()
    {
        ((void(*)(GameRenderer*))0x030FC81C)(this);
    }
    void checkEntityPostEffect(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(GameRenderer*,mc_boost::shared_ptr<Entity>))0x030FC870)(this, arg1);
    }
    void cycleEffect()
    {
        ((void(*)(GameRenderer*))0x030FC874)(this);
    }
    void onResourceManagerReload(ResourceManager *arg1)
    {
        ((void(*)(GameRenderer*,ResourceManager*))0x030FC878)(this, arg1);
    }
    float GetFovVal()
    {
        return ((float(*)(GameRenderer*))0x030FC984)(this);
    }
    static void UpdateElementStorageDeleteTicks()
    {
        ((void(*)())0x030FC98C)();
    }
    void tickFov()
    {
        ((void(*)(GameRenderer*))0x030FCA14)(this);
    }
    void tickLightTexture()
    {
        ((void(*)(GameRenderer*))0x030FCBE4)(this);
    }
    int getCamera()
    {
        return ((int(*)(GameRenderer*))0x030FCCD4)(this);
    }
    void tickRain()
    {
        ((void(*)(GameRenderer*))0x030FCD20)(this);
    }
    void tick(bool arg1)
    {
        ((void(*)(GameRenderer*,bool))0x030FD600)(this, arg1);
    }
    void pick(float arg1)
    {
        ((void(*)(GameRenderer*,float))0x030FE784)(this, arg1);
    }
    int getFov(float arg1, bool arg2)
    {
        return ((int(*)(GameRenderer*,float,bool))0x031000C8)(this, arg1, arg2);
    }
    void bobHurt(float arg1)
    {
        ((void(*)(GameRenderer*,float))0x0310048C)(this, arg1);
    }
    void bobView(float arg1)
    {
        ((void(*)(GameRenderer*,float))0x03100A9C)(this, arg1);
    }
    int getCameraThirdPerson()
    {
        return ((int(*)(GameRenderer*))0x0310107C)(this);
    }
    float getCameraYRot(float arg1)
    {
        return ((float(*)(GameRenderer*,float))0x031011A0)(this, arg1);
    }
    float getCameraXRot(float arg1)
    {
        return ((float(*)(GameRenderer*,float))0x031012AC)(this, arg1);
    }
    void moveCameraToPlayer(float arg1)
    {
        ((void(*)(GameRenderer*,float))0x031013B8)(this, arg1);
    }
    void getFovAndAspect(float &fov, float &aspect, float partialTicks, bool arg4)
    {
        ((void(*)(GameRenderer*,float&,float&,float,bool))0x03102E68)(this, fov, aspect, partialTicks, arg4);
    }
    void setupCamera(float arg1, int arg2)
    {
        ((void(*)(GameRenderer*,float,int))0x031030D4)(this, arg1, arg2);
    }
    void turnOnLightLayer(double arg1)
    {
        ((void(*)(GameRenderer*,double))0x031038A8)(this, arg1);
    }
    void turnOffLightLayer(double arg1)
    {
        ((void(*)(GameRenderer*,double))0x031039CC)(this, arg1);
    }
    void renderItemInHand(float arg1, int arg2)
    {
        ((void(*)(GameRenderer*,float,int))0x031039E8)(this, arg1, arg2);
    }
    int getNightVisionScale(mc_boost::shared_ptr<LivingEntity> arg1, float arg2)
    {
        return ((int(*)(GameRenderer*,mc_boost::shared_ptr<LivingEntity>,float))0x03104618)(this, arg1, arg2);
    }
    int getUnderWaterVisionScale(mc_boost::shared_ptr<Player> const &arg1, float arg2)
    {
        return ((int(*)(GameRenderer*,mc_boost::shared_ptr<Player> const&,float))0x03104814)(this, arg1, arg2);
    }
    void updateLightTexture(float arg1)
    {
        ((void(*)(GameRenderer*,float))0x03104BF0)(this, arg1);
    }
    static void fjGetFpsCap(int arg1)
    {
        ((void(*)(int))0x03105690)(arg1);
    }
    int getFogOffsets()
    {
        return ((int(*)(GameRenderer*))0x03105750)(this);
    }
    int getTargetFogDistance(BlockPos const &arg1)
    {
        return ((int(*)(GameRenderer*,BlockPos const&))0x031057C4)(this, arg1);
    }
    int getTargetFogColor(BlockPos const &arg1, float &arg2, float &arg3, float &arg4)
    {
        return ((int(*)(GameRenderer*,BlockPos const&,float&,float&,float&))0x03105A58)(this, arg1, arg2, arg3, arg4);
    }
    void modifyFogDistance(BlockPos const &arg1, float arg2, float arg3)
    {
        ((void(*)(GameRenderer*,BlockPos const&,float,float))0x03105DA8)(this, arg1, arg2, arg3);
    }
    void setupClearColor(float arg1)
    {
        ((void(*)(GameRenderer*,float))0x03105F30)(this, arg1);
    }
    int getBuffer(float arg1, float arg2, float arg3, float arg4)
    {
        return ((int(*)(GameRenderer*,float,float,float,float))0x031080EC)(this, arg1, arg2, arg3, arg4);
    }
    void resetFogColor(bool arg1)
    {
        ((void(*)(GameRenderer*,bool))0x031081F8)(this, arg1);
    }
    void setupFog(int arg1, float arg2)
    {
        ((void(*)(GameRenderer*,int,float))0x031082EC)(this, arg1, arg2);
    }
    void prepareAndRenderClouds(LevelRenderer *arg1, float arg2, int arg3, double arg4, double arg5, double arg6)
    {
        ((void(*)(GameRenderer*,LevelRenderer*,float,int,double,double,double))0x03108C60)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    void renderThermal(Culler *arg1, float arg2)
    {
        ((void(*)(GameRenderer*,Culler*,float))0x03109050)(this, arg1, arg2);
    }
    void renderGhost(float arg1, mc_boost::shared_ptr<Entity> arg2)
    {
        ((void(*)(GameRenderer*,float,mc_boost::shared_ptr<Entity>))0x0310B494)(this, arg1, arg2);
    }
    void renderGhostPath(float arg1, mc_boost::shared_ptr<Entity> arg2)
    {
        ((void(*)(GameRenderer*,float,mc_boost::shared_ptr<Entity>))0x0310CEF8)(this, arg1, arg2);
    }
    void renderSnowAndRain(float arg1)
    {
        ((void(*)(GameRenderer*,float))0x0310D8E0)(this, arg1);
    }
    void renderEyePass(int arg1, float arg2, long long arg3, bool arg4)
    {
        ((void(*)(GameRenderer*,int,float,long long,bool))0x0310EDD0)(this, arg1, arg2, arg3, arg4);
    }
    void renderLevel(float arg1, long long arg2)
    {
        ((void(*)(GameRenderer*,float,long long))0x03110B78)(this, arg1, arg2);
    }
    void setupGuiScreen(int arg1)
    {
        ((void(*)(GameRenderer*,int))0x03110D7C)(this, arg1);
    }
    void renderItemActivationAnimation(int arg1, int arg2, float arg3)
    {
        ((void(*)(GameRenderer*,int,int,float))0x03110E60)(this, arg1, arg2, arg3);
    }
    void render(float arg1, long long arg2, bool arg3)
    {
        ((void(*)(GameRenderer*,float,long long,bool))0x03114504)(this, arg1, arg2, arg3);
    }
    bool shouldRenderBlockOutline()
    {
        return ((bool(*)(GameRenderer*))0x03114818)(this);
    }
    void resetData()
    {
        ((void(*)(GameRenderer*))0x03114E04)(this);
    }
    int getMapRenderer()
    {
        return ((int(*)(GameRenderer*))0x031151E4)(this);
    }
    static void AddForDelete(SparseLightStorage *arg1)
    {
        ((void(*)(SparseLightStorage*))0x0311578C)(arg1);
    }
    static void AddForDelete(LevelChunk *arg1)
    {
        ((void(*)(LevelChunk*))0x03115D80)(arg1);
    }
    static void AddForDelete(ElementStorage *arg1)
    {
        ((void(*)(ElementStorage*))0x03116418)(arg1);
    }
    static void FinishedReassigning()
    {
        ((void(*)())0x03116480)();
    }
    void EnableUpdateThread(int arg1)
    {
        ((void(*)(GameRenderer*,int))0x03116498)(this, arg1);
    }
    void DisableUpdateThread(int arg1)
    {
        ((void(*)(GameRenderer*,int))0x0311655C)(this, arg1);
    }
    static void EnterDeleteThreadCS()
    {
        ((void(*)())0x03116618)();
    }
    static void LeaveDeleteThreadCS()
    {
        ((void(*)())0x03116630)();
    }
    void displayItemActivation(mc_boost::shared_ptr<ItemInstance> arg1, int arg2)
    {
        ((void(*)(GameRenderer*,mc_boost::shared_ptr<ItemInstance>,int))0x03116648)(this, arg1, arg2);
    }
};

}