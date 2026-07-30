#pragma once

namespace mc_boost { template <typename T> class shared_ptr; }

namespace mc
{

class FoodItem;
class ItemInstance;

class FoodData
{
public:
    int foodLevel;
    float saturationLevel;
    int exhaustion;
    unsigned int field_0xC;
    int lastFoodLevel;

    void eat(int foodLevel, float saturationLevel)
    {
        ((void(*)(FoodData*, int, float))0x02402180)(this, foodLevel, saturationLevel);
    }
    void eat(FoodItem *foodItem, mc_boost::shared_ptr<ItemInstance> const &itemInstance)
    {
        ((void(*)(FoodData*, FoodItem*, mc_boost::shared_ptr<ItemInstance> const &))0x02402254)(this, foodItem, itemInstance);
    }
    int getFoodLevel()
    {
        return ((int(*)(FoodData*))0x024038A4)(this);
    }
    int getLastFoodLevel()
    {
        return ((int(*)(FoodData*))0x024038AC)(this);
    }
    bool needsFood()
    {
        return ((bool(*)(FoodData*))0x024038B4)(this);
    }
    bool isStarving()
    {
        return ((bool(*)(FoodData*))0x024038FC)(this);
    }
    float getSaturationLevel()
    {
        return ((float(*)(FoodData*))0x02403948)(this);
    }
    void setFoodLevel(int foodLevel)
    {
        ((void(*)(FoodData*, int))0x02403950)(this, foodLevel);
    }
    void setSaturation(float saturation)
    {
        ((void(*)(FoodData*, float))0x02403958)(this, saturation);
    }
    void setExhaustion(float exhaustion)
    {
        ((void(*)(FoodData*, float))0x02403960)(this, exhaustion);
    }
};
MC_CHECK_SIZE(FoodData, 0x14);

} // namespace mc
