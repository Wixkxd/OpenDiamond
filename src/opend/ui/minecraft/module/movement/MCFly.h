#pragma once

#include "../../../interfaces/module/OpenDToggleModule.h"


class MCFly : public OpenDToggleModule
{
public:
    MCFly(OpenD *opend);

    void Main() override;
};
