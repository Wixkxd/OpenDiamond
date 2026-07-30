#pragma once

#include <map>
#include <string>
#include <utility>

#include "GHResourceData.h"
#include "GHTextureData.h"

class GHFW;

class GHTextureList
{
    struct Item
    {
        bool isResExternal = false;
        bool isTexExternal = false;
        GHResourceData *resource = nullptr;
        GHTextureData *texture = nullptr;
    };
    std::map<unsigned int, Item> textureDatas;
    GHFW *ghfw;

public:
    GHTextureList(GHFW *ghfw);
    ~GHTextureList();

    void add(unsigned int id, GHTextureData *tex);
    void remove(unsigned int id);
    void clear();
    bool operator==(unsigned int id);
    void operator+=(std::pair<std::vector<char> *, int> buf_and_id);
    void operator+=(std::pair<const char *, int> path_and_id);
    void operator-=(unsigned int id);
    GHTextureData *operator[](unsigned int id);
    bool operator()(unsigned int id);
};