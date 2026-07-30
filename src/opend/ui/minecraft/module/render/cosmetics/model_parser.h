#pragma once

#include <libs/json.hpp>

#include <string>
#include <vector>
#include <filesystem>

struct Vec3f
{
    static Vec3f Parse(const stb::json &j);
    
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
};

struct Config
{
    static Config Parse(const stb::json &j);
    
    std::string title;
    std::filesystem::path geometryPath;
    std::filesystem::path texturePath;
    std::filesystem::path animationPath;
    Vec3f scale;
};

struct UV
{
    static UV Parse(const stb::json &j);
    
    float u = 0.0f;
    float v = 0.0f;
};

struct Model
{
    struct Geometry
    {
        static Geometry Parse(const stb::json &j);
        
        struct Description
        {
            static Description Parse(const stb::json &j);
            
            std::string identifier;
            float textureWidth;
            float textureHeight;
            float visibleBoundsWidth;
            float visibleBoundsHeight;
            Vec3f visibleBoundsOffset;
        };

        struct Bone
        {
            struct Cube
            {
                static Cube Parse(const stb::json &j);
                
                Vec3f origin;
                Vec3f size;
                Vec3f pivot;
                Vec3f rotation;
                UV uv;
                bool mirror = false;
            };

            // 未完成 てかいらない
            /*struct PolyMesh
            {
                struct Quad
                {
                    static Quad Parse(const stb::json &j);

                    std::vector<Vec3f> vertices;
                    UV uv;
                };

                static PolyMesh Parse(const stb::json &j);

                std::vector<Quad> quads;
                std::vector<Cube> cubes;
            };*/

            static Bone Parse(const stb::json &j);
            
            std::string name;
            std::string parent;
            Vec3f size;
            Vec3f pivot;
            Vec3f rotation;
            std::string binding;
            std::vector<Cube> cubes;
            // PolyMesh polyMesh;
        };
        
        Description description;
        std::vector<Bone> bones;
    };

    static Model Parse(const stb::json &j);
    
    std::string formatVersion;
    std::vector<Geometry> geometry;
};

struct Animation
{
    struct Bone
    {
        struct Keyframe
        {
            static Keyframe Parse(const stb::json &j);

            Vec3f post;
            std::string lerpMode;
        };
        
        static std::map<float, Keyframe> ParseTimelines(const stb::json &j);

        std::map<float, Keyframe> rotation;
        std::map<float, Keyframe> position;
        std::map<float, Keyframe> scale;
    };

    struct AnimationData
    {
        static AnimationData Parse(const stb::json &j);

        bool loop = false;
        float animationLength = 0.0f;
        std::map<std::string, Bone> bones;
    };

    static Animation Parse(const stb::json &j);
    static std::map<std::string, AnimationData> ParseAnimations(const stb::json &j);

    std::string formatVersion;
    std::map<std::string, AnimationData> animations;
};

class GHFW;

class ModelParser
{
public:
    static Config LoadConfigFile(const char *path, GHFW *ghfw);
    static Model LoadModelFile(const char *path, GHFW *ghfw);
    static Animation LoadAnimationFile(const char *path, GHFW *ghfw);
};
