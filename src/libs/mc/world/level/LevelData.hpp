#pragma once

#include <libs/mc/internal/std/string.hpp>
#include <libs/mc/internal/boost/shared_ptr.hpp>

namespace mstd { template <typename T> class vector; }

namespace mc
{

class BlockPos;
class CompoundTag;
class DataFixerUpper;
class Difficulty;
class LevelSettings;
class Player;

class LevelData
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
    long long gameTime;
    long long dayTime;
    unsigned int field_0x30;
    unsigned int field_0x34;
    long long field_0x38;
    unsigned int field_0x40;
    unsigned int field_0x44;
    unsigned int field_0x48;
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
    const Difficulty *difficulty;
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
    unsigned char field_0xD0;
    unsigned char biomeScale;
    unsigned char field_0xD2;
    unsigned char field_0xD3;
    unsigned int field_0xD4;
    unsigned int field_0xD8;
    unsigned int field_0xDC;
    unsigned int field_0xE0;
    unsigned int field_0xE4;

    static LevelData *__ct(LevelData *ptr)
    {
        return ((LevelData*(*)(LevelData*))0x025BDC88)(ptr);
    }
    static LevelData *__ct(LevelData *ptr, CompoundTag *arg2)
    {
        return ((LevelData*(*)(LevelData*,CompoundTag*))0x025BEABC)(ptr, arg2);
    }
    static LevelData *__ct(LevelData *ptr, LevelSettings *arg2, mstd::wstring const &arg3)
    {
        return ((LevelData*(*)(LevelData*,LevelSettings*,mstd::wstring const&))0x025C0960)(ptr, arg2, arg3);
    }
    static LevelData *__ct(LevelData *ptr, LevelData *arg2)
    {
        return ((LevelData*(*)(LevelData*,LevelData*))0x025C0CB4)(ptr, arg2);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(LevelData*,bool))0x025C1064)(this, disposing);
    }
    void createTag()
    {
        ((void(*)(LevelData*))0x025C1220)(this);
    }
    void createTag(mstd::vector<mc_boost::shared_ptr<Player>> *arg1)
    {
        ((void(*)(LevelData*,mstd::vector<mc_boost::shared_ptr<Player>>*))0x025C12A0)(this, arg1);
    }
    static void addWalkers(DataFixerUpper *arg1)
    {
        ((void(*)(DataFixerUpper*))0x025C12B0)(arg1);
    }
    void setTagData(CompoundTag *arg1)
    {
        ((void(*)(LevelData*,CompoundTag*))0x025C138C)(this, arg1);
    }
    void getSeed()
    {
        ((void(*)(LevelData*))0x025C28C4)(this);
    }
    void getXSpawn()
    {
        ((void(*)(LevelData*))0x025C28D0)(this);
    }
    void getYSpawn()
    {
        ((void(*)(LevelData*))0x025C28D8)(this);
    }
    void getZSpawn()
    {
        ((void(*)(LevelData*))0x025C28E0)(this);
    }
    void getXStronghold()
    {
        ((void(*)(LevelData*))0x025C28E8)(this);
    }
    void getZStronghold()
    {
        ((void(*)(LevelData*))0x025C28F0)(this);
    }
    void getXStrongholdEndPortal()
    {
        ((void(*)(LevelData*))0x025C28F8)(this);
    }
    void getZStrongholdEndPortal()
    {
        ((void(*)(LevelData*))0x025C2900)(this);
    }
    long long getGameTime()
    {
        return ((long long(*)(LevelData*))0x025C2908)(this);
    }
    long long getDayTime()
    {
        return ((unsigned long long(*)(LevelData*))0x025C2914)(this);
    }
    long long getSizeOnDisk()
    {
        return ((long long(*)(LevelData*))0x025C2920)(this);
    }
    void getLoadedPlayerTag()
    {
        ((void(*)(LevelData*))0x025C292C)(this);
    }
    void setSeed(long long arg1)
    {
        ((void(*)(LevelData*,long long))0x025C2934)(this, arg1);
    }
    void setXSpawn(int arg1)
    {
        ((void(*)(LevelData*,int))0x025C2940)(this, arg1);
    }
    void setYSpawn(int arg1)
    {
        ((void(*)(LevelData*,int))0x025C2948)(this, arg1);
    }
    void setZSpawn(int arg1)
    {
        ((void(*)(LevelData*,int))0x025C2950)(this, arg1);
    }
    void setHasStronghold()
    {
        ((void(*)(LevelData*))0x025C2958)(this);
    }
    void getHasStronghold()
    {
        ((void(*)(LevelData*))0x025C2964)(this);
    }
    void setXStronghold(int arg1)
    {
        ((void(*)(LevelData*,int))0x025C296C)(this, arg1);
    }
    void setZStronghold(int arg1)
    {
        ((void(*)(LevelData*,int))0x025C2974)(this, arg1);
    }
    void setHasStrongholdEndPortal()
    {
        ((void(*)(LevelData*))0x025C297C)(this);
    }
    void getHasStrongholdEndPortal()
    {
        ((void(*)(LevelData*))0x025C2988)(this);
    }
    void setXStrongholdEndPortal(int arg1)
    {
        ((void(*)(LevelData*,int))0x025C2990)(this, arg1);
    }
    void setZStrongholdEndPortal(int arg1)
    {
        ((void(*)(LevelData*,int))0x025C2998)(this, arg1);
    }
    void setGameTime(long long arg1)
    {
        ((void(*)(LevelData*,long long))0x025C29A0)(this, arg1);
    }
    void setDayTime(long long arg1)
    {
        ((void(*)(LevelData*,long long))0x025C29AC)(this, arg1);
    }
    void setSizeOnDisk(long long arg1)
    {
        return ((long long(*)(LevelData*,long long))0x025C29B8)(this, arg1);
    }
    void setLoadedPlayerTag(CompoundTag *arg1)
    {
        ((void(*)(LevelData*,CompoundTag*))0x025C29C4)(this, arg1);
    }
    void setSpawn(BlockPos const &arg1)
    {
        ((void(*)(LevelData*,BlockPos const&))0x025C29C8)(this, arg1);
    }
    void getLevelName(mstd::wstring &result)
    {
        ((void(*)(LevelData*,mstd::wstring&))0x025C29E4)(this, result);
    }
    mstd::wstring getLevelName()
    {
        mstd::wstring result;
        getLevelName(result);
        return result;
    }
    void setLevelName(mstd::wstring const &arg1)
    {
        ((void(*)(LevelData*,mstd::wstring const&))0x025C2A5C)(this, arg1);
    }
    void getVersion()
    {
        ((void(*)(LevelData*))0x025C2A78)(this);
    }
    void setVersion(int arg1)
    {
        ((void(*)(LevelData*,int))0x025C2A80)(this, arg1);
    }
    void getLastPlayed()
    {
        ((void(*)(LevelData*))0x025C2A88)(this);
    }
    void getClearWeatherTime()
    {
        ((void(*)(LevelData*))0x025C2A94)(this);
    }
    void setClearWeatherTime(int arg1)
    {
        ((void(*)(LevelData*,int))0x025C2A9C)(this, arg1);
    }
    bool isThundering()
    {
        return ((bool(*)(LevelData*))0x025C2AA4)(this);
    }
    void setThundering(bool arg1)
    {
        ((void(*)(LevelData*,bool))0x025C2AAC)(this, arg1);
    }
    void getThunderTime()
    {
        ((void(*)(LevelData*))0x025C2AB4)(this);
    }
    void setThunderTime(int arg1)
    {
        ((void(*)(LevelData*,int))0x025C2ABC)(this, arg1);
    }
    bool isRaining()
    {
        return ((bool(*)(LevelData*))0x025C2AC4)(this);
    }
    void setRaining(bool arg1)
    {
        ((void(*)(LevelData*,bool))0x025C2ACC)(this, arg1);
    }
    void getRainTime()
    {
        ((void(*)(LevelData*))0x025C2AD4)(this);
    }
    void setRainTime(int arg1)
    {
        ((void(*)(LevelData*,int))0x025C2ADC)(this, arg1);
    }
    void getGameType()
    {
        ((void(*)(LevelData*))0x025C2AE4)(this);
    }
    bool isGenerateMapFeatures()
    {
        return ((bool(*)(LevelData*))0x025C2AEC)(this);
    }
    void setGenerateMapFeatures(bool arg1)
    {
        ((void(*)(LevelData*,bool))0x025C2AF4)(this, arg1);
    }
    void getSpawnBonusChest()
    {
        ((void(*)(LevelData*))0x025C2AFC)(this);
    }
    void setGameType(GameType const *arg1)
    {
        ((void(*)(LevelData*,GameType const*))0x025C2B04)(this, arg1);
    }
    void useNewSeaLevel()
    {
        ((void(*)(LevelData*))0x025C2B84)(this);
    }
    void getHasBeenInCreative()
    {
        ((void(*)(LevelData*))0x025C2B8C)(this);
    }
    void setHasBeenInCreative(bool arg1)
    {
        ((void(*)(LevelData*,bool))0x025C2B94)(this, arg1);
    }
    void getGeneratorType()
    {
        ((void(*)(LevelData*))0x025C2B9C)(this);
    }
    void setGeneratorType(LevelType *arg1)
    {
        ((void(*)(LevelData*,LevelType*))0x025C2BA4)(this, arg1);
    }
    void getGeneratorOptions()
    {
        ((void(*)(LevelData*))0x025C2BD4)(this);
    }
    void setGeneratorOptions(SuperflatConfig *arg1)
    {
        ((void(*)(LevelData*,SuperflatConfig*))0x025C2BDC)(this, arg1);
    }
    bool isHardcore()
    {
        return ((bool(*)(LevelData*))0x025C2BE4)(this);
    }
    void setHardcore(bool arg1)
    {
        ((void(*)(LevelData*,bool))0x025C2BEC)(this, arg1);
    }
    void getAllowCommands()
    {
        ((void(*)(LevelData*))0x025C2BF4)(this);
    }
    void setAllowCommands(bool arg1)
    {
        ((void(*)(LevelData*,bool))0x025C2BFC)(this, arg1);
    }
    bool isInitialized()
    {
        return ((bool(*)(LevelData*))0x025C2C04)(this);
    }
    void setInitialized(bool arg1)
    {
        ((void(*)(LevelData*,bool))0x025C2C0C)(this, arg1);
    }
    void getGameRules()
    {
        ((void(*)(LevelData*))0x025C2C14)(this);
    }
    const Difficulty *getDifficulty()
    {
        return ((const Difficulty*(*)(LevelData*))0x025C2C1C)(this);
    }
    void setDifficulty(const Difficulty *arg1)
    {
        ((void(*)(LevelData*,const Difficulty*))0x025C2C24)(this, arg1);
    }
    void getCloudHeight()
    {
        ((void(*)(LevelData*))0x025C2C78)(this);
    }
    void setCloudHeight(int arg1)
    {
        ((void(*)(LevelData*,int))0x025C2C80)(this, arg1);
    }
    bool isDifficultyLocked()
    {
        return ((bool(*)(LevelData*))0x025C2C88)(this);
    }
    void setDifficultyLocked(bool arg1)
    {
        ((void(*)(LevelData*,bool))0x025C2C90)(this, arg1);
    }
    void getDimensionData(DimensionType const *arg1)
    {
        ((void(*)(LevelData*,DimensionType const*))0x025C2C98)(this, arg1);
    }
    void setDimensionData(DimensionType const *arg1, CompoundTag *arg2)
    {
        ((void(*)(LevelData*,DimensionType const*,CompoundTag*))0x025C2D0C)(this, arg1, arg2);
    }
    void getXZSize()
    {
        ((void(*)(LevelData*))0x025C2D98)(this);
    }
    void getHellScale()
    {
        ((void(*)(LevelData*))0x025C2DA0)(this);
    }
    void setModernEnd()
    {
        ((void(*)(LevelData*))0x025C2DA8)(this);
    }
    void getModernEnd()
    {
        ((void(*)(LevelData*))0x025C2DB4)(this);
    }
    void getBiomeScale()
    {
        ((void(*)(LevelData*))0x025C2DBC)(this);
    }
    void getBiomeCentreXChunk()
    {
        ((void(*)(LevelData*))0x025C2DC4)(this);
    }
    void getBiomeCentreZChunk()
    {
        ((void(*)(LevelData*))0x025C2DCC)(this);
    }
};
MC_CHECK_SIZE(LevelData, 0xE8);

} // namespace mc
