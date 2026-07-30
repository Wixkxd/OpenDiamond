#include "OpenDMessageTable.h"

#include <algorithm>

#include <opend/grape_hyacinth/GHFW.h>
#include <tcpgecko/libs/fs/fs_utils.h>
#include <utils/logger.h>

#ifdef __COMPILE_ELF__
#include "FileTable.h"
#endif

const char *OpenDMessageTable::getMessage(EOpenDMessageTable openDMessageId)
{
    if (
            openDMessageId == OPEN_D_MESSAGE_NULL || currentlngName.empty() || msgTables.find(currentlngName) == msgTables.end() || (int) msgTables[currentlngName].msgs.size() < openDMessageId)
    {
        return "null";
    }
    return msgTables[currentlngName].msgs[openDMessageId].c_str();
}

std::vector<std::string> OpenDMessageTable::getStandardPhrases()
{
    if (
            currentlngName.empty() || msgTables.find(currentlngName) == msgTables.end())
    {
        return {};
    }
    return msgTables[currentlngName].standardPhrases;
}

std::vector<OpenDMessageTable::LanguageInfo> OpenDMessageTable::getLanguageInfos()
{
    std::vector<LanguageInfo> languageInfos;

    for (auto table : msgTables)
    {
        LanguageInfo languageInfo = {table.first, table.second.languageCode, table.second.translatorName, table.second.translationVer};
        languageInfos.emplace_back(languageInfo);
    }
    return languageInfos;
}

unsigned int OpenDMessageTable::getLoadedlngCount()
{
    return msgTables.size();
}

void OpenDMessageTable::setLanguage(std::string languageNameOrCode)
{
    bool isEmpty = true;
    LanguageInfo result;

    for (auto &langInfo : getLanguageInfos())
    {
        if (langInfo.languageCode == languageNameOrCode)
        {
            isEmpty = false;
            result = langInfo;
        }
        if (langInfo.languageName == languageNameOrCode)
        {
            isEmpty = false;
            result = langInfo;
        }
    }
    if (isEmpty)
    {
        this->currentlngName = "English";
        this->currentlngCode = "en";
    }
    else
    {
        this->currentlngName = result.languageName;
        this->currentlngCode = result.languageCode;
    }
}

void OpenDMessageTable::loadlngFile(const char *buffer, unsigned int size)
{
    std::string tmp;
    std::string lngName;
    bool islngName = false;
    bool islngCode = false;
    bool isTranslator = false;
    bool isTranslatorVer = false;
    bool isStandardPhrase = false;

    for (unsigned int i = 0; i < size + 1; i++)
    {
        if (!isStandardPhrase)
        {
            if (tmp == "##LANGUAGE_NAME" && !islngName)
            {
                while (buffer[i] != ':') i++;
                i++;
                while (buffer[i] == ' ' || buffer[i] == '	') i++;
                tmp.clear();
                while (buffer[i] != '\n')
                {
                    tmp.push_back(buffer[i]);
                    i++;
                }
                lngName = tmp + '\0';
                lngName.erase(lngName.size() - 1, 1);
                //DEBUG_FUNCTION_LINE("##LANGUAGE_NAME %s", tmp.c_str());
                tmp.clear();
                islngName = true;
                continue;
            }
            if (tmp == "##LANGUAGE_CODE" && !islngCode)
            {
                while (buffer[i] != ':') i++;
                i++;
                while (buffer[i] == ' ' || buffer[i] == '	') i++;
                tmp.clear();
                while (buffer[i] != '\n')
                {
                    tmp.push_back(buffer[i]);
                    i++;
                }
                tmp.erase
                (
                    std::remove_if(tmp.begin(), tmp.end(), [](unsigned char c)
                    {
                        return !std::isalnum(c);
                    }),
                    tmp.end()
                );
                msgTables[lngName].languageCode = tmp;
                //DEBUG_FUNCTION_LINE("##LANGUAGE_CODE %s", tmp.c_str());
                tmp.clear();
                islngCode = true;
                continue;
            }
            if (tmp == "##TRANSLATOR" && !isTranslator)
            {
                while (buffer[i] != ':') i++;
                i++;
                while (buffer[i] == ' ' || buffer[i] == '	') i++;
                tmp.clear();
                while (buffer[i] != '\n')
                {
                    tmp.push_back(buffer[i]);
                    i++;
                }
                msgTables[lngName].translatorName = tmp;
                //DEBUG_FUNCTION_LINE("##TRANSLATOR %s", tmp.c_str());
                tmp.clear();
                isTranslator = true;
                continue;
            }
            if (tmp == "##TRANSLATION_VERSION" && !isTranslatorVer)
            {
                while (buffer[i] != ':') i++;
                i++;
                while (buffer[i] == ' ' || buffer[i] == '	') i++;
                tmp.clear();
                while (buffer[i] != '\n')
                {
                    tmp.push_back(buffer[i]);
                    i++;
                }
                msgTables[lngName].translationVer = tmp;
                //DEBUG_FUNCTION_LINE("##TRANSLATION_VERSION %s", tmp.c_str());
                tmp.clear();
                isTranslatorVer = true;
                continue;
            }
            if (tmp == "##STANDARD_PHRASE" && !isStandardPhrase)
            {
                tmp.clear();
                isStandardPhrase = true;
                continue;
            }
        }
        
        if (buffer[i] == '\n' || i == size - 1)
        {
            if (tmp.empty() || lngName.empty())
                continue;
            if(isStandardPhrase)
            {
                if(!tmp.empty()) msgTables[lngName].standardPhrases.emplace_back(tmp.c_str());
                if (!tmp.empty() && tmp.back() == '\n') tmp.pop_back();
            }
            else msgTables[lngName].msgs.emplace_back(tmp.c_str());
            //DEBUG_FUNCTION_LINE("loadMessage %s", tmp.c_str());
            tmp.clear();
            continue;
        }

        if (buffer[i] == '\\' && i + 1 < size && buffer[i + 1] == 'n')
        {
            tmp.push_back('\n');
            i++;
        }
        else
            tmp.push_back(buffer[i]);
        //約4000文字までに制限
        if (tmp.size() > 0x1000)
            while (i < size && buffer[i] != '\n') i++;
    }
}

void OpenDMessageTable::loadlngFilesFolder(const char *path, GHFW *ghfw)
{
#ifndef __COMPILE_ELF__
    try
    {
        for (const auto &entry : std::filesystem::directory_iterator(path, std::filesystem::directory_options::skip_permission_denied))
        {
            const char *entryPath = entry.path().c_str();
            GHResourceData *opendMsgRes = ghfw->createResourceData(entryPath);
            if (!opendMsgRes)
                continue;
            loadlngFile((const char *) opendMsgRes->getBuffer(), opendMsgRes->getSize());
            delete opendMsgRes;
            DEBUG_FUNCTION_LINE("%s", entryPath);
        }
    }
    catch (const std::filesystem::filesystem_error &e)
    {
        DEBUG_FUNCTION_LINE("language directory error: %s", e.what());
    }
    catch (const std::exception &e)
    {
        DEBUG_FUNCTION_LINE("language load error: %s", e.what());
    }
#else
    loadlngFile(Languages_english_lng, (unsigned int) _sizeof_Languages_english_lng);
    loadlngFile(Languages_japanese_lng, (unsigned int) _sizeof_Languages_japanese_lng);
#endif
}

const char *OpenDMessageTable::operator[](EOpenDMessageTable openDMessageId)
{
    return getMessage(openDMessageId);
}
