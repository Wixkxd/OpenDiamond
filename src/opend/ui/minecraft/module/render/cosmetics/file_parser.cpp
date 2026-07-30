#include "model_parser.h"

#include <opend/grape_hyacinth/GHFW.h>

Config ModelParser::LoadConfigFile(const char *path, GHFW *ghfw)
{
    GHResourceData *resData = ghfw->createResourceData(path);
    std::string data(
        static_cast<const char*>(resData->getBuffer()),
        resData->getSize());
    delete resData;
    
    stb::json j = stb::json::parse(data);
    Config config = Config::Parse(j);
    std::filesystem::path parentPath = std::filesystem::path(path).parent_path();
    config.geometryPath = parentPath / config.geometryPath;
    config.texturePath = parentPath / config.texturePath;
    if (!config.animationPath.empty())
        config.animationPath = parentPath / config.animationPath;
    return config;
}

Model ModelParser::LoadModelFile(const char *path, GHFW *ghfw)
{
    GHResourceData *resData = ghfw->createResourceData(path);
    std::string data(
        static_cast<const char*>(resData->getBuffer()),
        resData->getSize());
    delete resData;

    stb::json j = stb::json::parse(data);
    return Model::Parse(j);
}

Animation ModelParser::LoadAnimationFile(const char *path, GHFW *ghfw)
{
    GHResourceData *resData = ghfw->createResourceData(path);
    std::string data(
        static_cast<const char*>(resData->getBuffer()),
        resData->getSize());
    delete resData;
    
    stb::json j = stb::json::parse(data);
    return Animation::Parse(j);
}
