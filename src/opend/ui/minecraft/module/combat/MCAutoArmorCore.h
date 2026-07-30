#pragma once

#include <libs/mc/internal/boost/shared_ptr.hpp>

namespace mc
{

class ClientPacketListener;
class MultiplayerLocalPlayer;

} // namespace mc

namespace MCAutoArmorCore
{

    class AutoArmor_OB
    {
    public:
        int enableAutoArmor();
        int disableAutoArmor();
        void enableAutoGapple();
        bool isEHArrowEnable{false};

        void craft(mc::ClientPacketListener *listener, int craftId);
        void setCarriedItemSlot(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me, int targetItemSlot);
        void itemUse(mc::ClientPacketListener *listener);
        void autoGapple(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me);
        void autoArmor(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me);
        void fastCraft(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me, bool tmp);

    private:
        bool is_enabled = false;
        int noticeUiId = -1;

        int armorItem[4] = {0, 0, 0, 0};
        bool isExecuted2[4] = {false, false, false, false};
        bool isExecuted3 = false;
        bool isExecuted4 = false;
        bool isExecuted5 = false;
        bool execute = false;
        bool isButton = false;
        bool undoSlotFlag = false;
    };

    extern AutoArmor_OB *Instance;
}
