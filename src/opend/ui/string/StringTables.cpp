#include "StringTables.h"

#include <utils/logger.h>

const char *StringTables::getString(unsigned int stringTableId, unsigned int stringId)
{
    if (stringTables.find(stringTableId) == stringTables.end())
        return "";
    if (stringTables[stringTableId].size() < stringId)
        return "";
    return stringTables[stringTableId][stringId].c_str();
}

void StringTables::loadStringTable(const char *buffer, unsigned int size, unsigned int stringTableId)
{
    std::string tmp;
    for (unsigned int i = 0; i < size + 1; i++)
    {
        if (buffer[i] == '\n' || i == size)
        {
            if (tmp.empty())
                continue;
            DEBUG_FUNCTION_LINE("LoadStringTable %s", tmp.c_str());
            stringTables[stringTableId].emplace_back(tmp);
            tmp.clear();
            continue;
        }
        tmp.push_back(buffer[i]);
    }
}