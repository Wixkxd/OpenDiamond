#pragma once

#include <map>
#include <string>
#include <vector>

class StringTables
{
    std::map<unsigned int, std::vector<std::string>> stringTables;

public:
    const char *getString(unsigned int stringTableId, unsigned int stringId);
    void loadStringTable(const char *buffer, unsigned int size, unsigned int stringTableId);
};