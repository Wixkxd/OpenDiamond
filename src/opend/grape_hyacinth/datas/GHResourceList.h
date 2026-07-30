#pragma once

#include <map>
#include <string>

#include "datas/GHResourceData.h"

class GHResourceList
{
    std::map<std::string, GHResourceData *> resourceDatas;

public:
    GHResourceList();
    ~GHResourceList();

    void add(GHResourceData *res);
    void remove(GHResourceData *res);
    bool operator==(std::string resName);
    void operator+=(const char *path);
    void operator-=(const char *path);
    GHResourceData *operator[](std::string resName);
    bool operator()(std::string resName);
};