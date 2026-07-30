#pragma once

#include <filesystem>
#include <string>
#include <unordered_map>
#include <vector>

#include <opend/grape_hyacinth/datas/GHResourceData.h>

#include "EOpenDMessageTable.h"

class OpenDMessageTable
{
    struct MsgTableInfo
    {
        std::string translatorName;
        std::string languageCode;
        std::string translationVer;
        std::vector<std::string> msgs;
        std::vector<std::string> standardPhrases;
    };

public:
    struct LanguageInfo
    {
        std::string languageName;
        std::string languageCode;
        std::string translatorName;
        std::string translationVer;
    };

private:
    std::string currentlngName;
    std::string currentlngCode;
    std::unordered_map<std::string, MsgTableInfo> msgTables;

public:
    const std::string &getCurrentlngName() const{ return currentlngName; }
    const std::string &getCurrentlngCode() const{ return currentlngCode; }
    const char *getMessage(EOpenDMessageTable openDMessageId);
    std::vector<std::string> getStandardPhrases();
    std::vector<LanguageInfo> getLanguageInfos();
    unsigned int getLoadedlngCount();
    void setLanguage(std::string languageName);
    void loadlngFile(const char *buffer, unsigned int size);
    void loadlngFilesFolder(const char *path, class GHFW *ghfw);
    const char *operator[](EOpenDMessageTable openDMessageId);
};
