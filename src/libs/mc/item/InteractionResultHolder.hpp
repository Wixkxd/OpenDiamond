#pragma once

namespace mc_boost { template <typename T> class shared_ptr; }

namespace mc
{

class ItemInstance;

class InteractionResult
{
public:
    enum class EInteractionResult
    {
        CONSUME,
        CONSUME_PARTIAL,
        FAIL,
        PASS,
        SUCCESS
    };
};

class InteractionResultHolder
{
public:
    unsigned int field_0x0;
    unsigned int field_0x4;
    unsigned int field_0x8;

    static InteractionResultHolder *__ct(InteractionResultHolder *ptr, InteractionResult::EInteractionResult arg2, mc_boost::shared_ptr<ItemInstance> const &arg3)
    {
        return ((InteractionResultHolder*(*)(InteractionResultHolder*,InteractionResult::EInteractionResult,mc_boost::shared_ptr<ItemInstance> const&))0x021A336C)(ptr, arg2, arg3);
    }
};
MC_CHECK_SIZE(InteractionResultHolder, 0xC);

} // namespace mc
