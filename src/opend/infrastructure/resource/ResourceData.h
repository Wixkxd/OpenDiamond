#pragma once

#include <fstream>
#include <string>
#include <vector>

#include <opend/grape_hyacinth/datas/GHResourceData.h>

struct ResourceData
{
    std::vector<char> resourceBuf;
    bool isEmpty = true;
    bool isLoading = false;
    std::string path;

    static ResourceData *ghResourceDataToResourceData(GHResourceData *ghResourceData);
    void init();
};