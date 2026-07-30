#pragma once

#include <map>
#include <vector>

#include <opend/grape_hyacinth/datas/GHTextureList.h>
#include <opend/infrastructure/resource/TextureData.h>

class OpenD;

class OpenDTextureList
{
    OpenD *opend;
    GHTextureList textureList;
    std::map<unsigned int, GHTextureID> texturesId;

public:
    OpenDTextureList(OpenD *opend, std::vector<std::pair<const char *, int>> path_and_id = {});
    virtual ~OpenDTextureList();
    void add(const char *path, unsigned int id);
    void add(GHTextureData *tex, unsigned int id);
    void remove(unsigned int id);
    void clear();
    GHTextureID get(unsigned int id);
    GHTextureData *getData(unsigned int id);
    bool empty(unsigned int id);
    inline size_t size() { return texturesId.size(); };
    void operator+=(std::pair<const char *, int> path_and_id);
    void operator+=(std::pair<GHTextureData *, int> path_and_id);
    void operator+=(std::pair<std::vector<char> *, int> buf_and_id);
    void operator-=(unsigned int id);
    GHTextureID operator[](unsigned int id);
    bool operator==(unsigned int id);
    bool operator()(unsigned int id);
};