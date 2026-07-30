#pragma once

#include <memory>
#include <mutex>
#include <vector>

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>
#include <utils/strUtils.h>

#include "../../../../form/desktop/OpenDKauraDesktopForm.h"
#include "../../../../widget/MCModuleWidget.h"

class MCKaura5 : public MCModuleWidget
{
public:
    enum class KauraMode
    {
        None,
        SingleAura,
        TargetAura,
        InfinityAura,
    };

private:
    OpenDKauraDesktopForm *kauraDesktopForm = nullptr;

    KauraMode kauraMode = KauraMode::None;
    int atkSpeed = 0;
    int multiAtk = 0;
    int hitRate = 0;

    std::vector<std::shared_ptr<unsigned int>> targetsUid;

public:
    inline MCKaura5(OpenDBaseForm *parent)
        : MCModuleWidget(parent, "OPEND_CHEAT_KAURA_5"), OPEN_D_MESSAGE_NULL), OPEN_D_MESSAGE_NULL, false)
    {
        kauraDesktopForm = new OpenDKauraDesktopForm(this, (int *) &kauraMode, &atkSpeed, &multiAtk, &hitRate, &targetsUid);
    }

    inline void moduleBackground() override
    {
        if (!isChangeEnable())
            return;

        if (isEnable())
            opendDesktopUI()->addDesktopWidget(kauraDesktopForm);
        else
            opendDesktopUI()->removeDesktopWidget(kauraDesktopForm);
    }
};