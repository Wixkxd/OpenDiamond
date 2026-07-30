#include "OpenDTextureList.h"

#include "../OpenD.h"

OpenDTextureList::OpenDTextureList(OpenD *opend, std::vector<std::pair<const char *, int>> path_and_id)
    : opend(opend), textureList(&opend->getGHFW())
{
    for (auto &i : path_and_id)
    {
        textureList += i;
    }
}

OpenDTextureList::~OpenDTextureList()
{
    clear();
}

void OpenDTextureList::add(const char *path, unsigned int id)
{
    textureList += {path, id};
}

void OpenDTextureList::add(GHTextureData *tex, unsigned int id)
{
    textureList.add(id, tex);
}

void OpenDTextureList::remove(unsigned int id)
{
    textureList.remove(id);
    auto it = texturesId.find(id);
    if (it != texturesId.end())
    {
        delete static_cast<GHUI_ImplGX2_Texture*>(it->second);
        texturesId.erase(it);
    }
}

void OpenDTextureList::clear()
{
    for (auto &texture : texturesId)
        delete static_cast<GHUI_ImplGX2_Texture*>(texture.second);
    texturesId.clear();
    textureList.clear();
}

GHTextureID OpenDTextureList::get(unsigned int id)
{
    if (texturesId.find(id) != texturesId.end())
        return texturesId[id];
    if (!textureList(id))
        return nullptr;

    GHTextureID texID = TextureData::createGHTextureID(textureList[id]->getTextureData());

    if (!texID)
        return nullptr;
    texturesId[id] = texID;
    return texID;
}

GHTextureData *OpenDTextureList::getData(unsigned int id)
{
    return textureList[id];
}

bool OpenDTextureList::empty(unsigned int id)
{
    return !(textureList == id);
}

void OpenDTextureList::operator+=(std::pair<const char *, int> path_and_id)
{
    textureList += path_and_id;
}

void OpenDTextureList::operator+=(std::pair<GHTextureData *, int> path_and_id)
{
    textureList.add(path_and_id.second, path_and_id.first);
}

void OpenDTextureList::operator+=(std::pair<std::vector<char> *, int> buf_and_id)
{
    textureList += buf_and_id;
}

void OpenDTextureList::operator-=(unsigned int id)
{
    this->remove(id);
}

GHTextureID OpenDTextureList::operator[](unsigned int id)
{
    return this->get(id);
}

bool OpenDTextureList::operator==(unsigned int id)
{
    return textureList == id;
}

bool OpenDTextureList::operator()(unsigned int id)
{
    return textureList(id);
}
