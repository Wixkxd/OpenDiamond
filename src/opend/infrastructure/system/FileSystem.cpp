#include "FileSystem.h"

#include <utils/DirList.h>

std::vector<std::string> FileSystem::directory_iterator(const char *path)
{
    std::vector<std::string> result;
    DirList dirlist(path);
    for (int i = 0; i < dirlist.GetFilecount(); i++)
    {
        result.emplace_back(dirlist.GetFilepath(i));
    }
    return result;
}

void FileSystem::initDevice()
{
}

void FileSystem::deinitDevice()
{
}
