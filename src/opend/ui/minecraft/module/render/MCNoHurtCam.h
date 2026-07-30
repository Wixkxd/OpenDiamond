#pragma once

#include "../../../interfaces/module/OpenDToggleModule.h"


class OpenD;

class MCNoHurtCam : public OpenDToggleModule
{    
public:
    MCNoHurtCam(OpenD *opend);

    void Main() override;
};
