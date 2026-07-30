#include "ResourceData.h"

ResourceData *ResourceData::ghResourceDataToResourceData(GHResourceData *ghResourceData)
{
    if (!ghResourceData)
        return nullptr;
    return (ResourceData *) ghResourceData->getResourceData();
}

void ResourceData::init()
{
    resourceBuf.clear();
    isEmpty = true;
    isLoading = false;
    path.clear();
}