#include "GHTextureList.h"

#include <mutex>

#include "../GHFW.h"

GHTextureList::GHTextureList(GHFW *ghfw)
    : ghfw(ghfw)
{
}

GHTextureList::~GHTextureList()
{
    for (auto &datas : textureDatas)
    {
        if (datas.second.resource)
            delete datas.second.resource;
        if (datas.second.texture)
            delete datas.second.texture;
    }
}

void GHTextureList::add(unsigned int id, GHTextureData *tex)
{
    textureDatas[id] = {false, true, nullptr, tex};
}

void GHTextureList::remove(unsigned int id)
{
    if (textureDatas.find(id) == textureDatas.end())
        return;

    Item &datas = textureDatas[id];

    if (datas.resource && !datas.isResExternal)
        delete datas.resource;
    if (datas.texture && !datas.isTexExternal)
        delete datas.texture;
    textureDatas.erase(id);
}

void GHTextureList::clear()
{
    for (auto &datas : textureDatas)
    {
        if (datas.second.resource)
            delete datas.second.resource;
        if (datas.second.texture)
            delete datas.second.texture;
    }
    textureDatas.clear();
}

bool GHTextureList::operator==(unsigned int id)
{
    bool result = textureDatas.find(id) != textureDatas.end();

    return result;
}

// void GHTextureList::operator+=(std::pair<const char*, int> path_and_id)
// {
//     const char *path = path_and_id.first;
//     unsigned int id = path_and_id.second;
//
//     GHResourceData *res = ghfw->createResourceData(path, [this, id](GHResourceData *res){
//
//         std::mutex mtx;
//         GHTextureData *tex = ghfw->createTextureData(res->getBuffer(), res->getSize());
//
//         mtx.lock();
//         textureDatas[id].texture = tex;
//         mtx.unlock();
//     });
//     textureDatas[id].resource = res;
// }

void GHTextureList::operator+=(std::pair<std::vector<char> *, int> buf_and_id)
{
    auto buf = buf_and_id.first;
    unsigned int id = buf_and_id.second;

    GHTextureData *tex = ghfw->createTextureData(buf->data(), buf->size());
    DEBUG_FUNCTION_LINE("empty %d", tex->empty());
    textureDatas[id].texture = tex;
    textureDatas[id].resource = nullptr;
}

void GHTextureList::operator+=(std::pair<const char *, int> path_and_id)
{
    const char *path = path_and_id.first;
    unsigned int id = path_and_id.second;

    GHResourceData *res = ghfw->createResourceData(path);
    GHTextureData *tex = ghfw->createTextureData(res->getBuffer(), res->getSize());
    DEBUG_FUNCTION_LINE("empty %d", tex->empty());
    textureDatas[id].texture = tex;
    textureDatas[id].resource = res;
}

void GHTextureList::operator-=(unsigned int id)
{
    remove(id);
}

GHTextureData *GHTextureList::operator[](unsigned int id)
{
    if (textureDatas.find(id) == textureDatas.end())
        return nullptr;
    return textureDatas[id].texture;
}

bool GHTextureList::operator()(unsigned int id)
{
    if (textureDatas.find(id) != textureDatas.end() && textureDatas[id].texture && !textureDatas[id].texture->empty())
        return true;
    else
        return false;
}
