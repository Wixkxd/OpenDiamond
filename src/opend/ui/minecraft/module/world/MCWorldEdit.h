#pragma once

#include "MCWorldEdit/WorldEdit.h"


class OpenD;

class MCWorldEdit : public WorldEdit
{

public:
    inline MCWorldEdit(OpenD *opend)
        : WorldEdit(opend, ("WorldEdit"), OPEN_D_MESSAGE_WORLD_WORLD_EDIT, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        if (IsActive())
        {
            if (IsEnable())
                onEnabled();
            else
                onDisabled();
        }        

        if (IsEnable())
            onUpdate();
        
        DisableActive();
    }
};
