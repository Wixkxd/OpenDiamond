#include "model_parser.h"

// TODO: 文字列で式を書けるようにする これみたいな→https://gitlab.com/cable-mc/cobblemon-assets/-/blob/b4ebdbc5f4e58c853e22a730d52f60acf82daa44/blockbench/pokemon/gen1/0025_pikachu/pikachu.animation.json
// exprtkというライブラリを使えば簡単にできそう https://github.com/ArashPartow/exprtk/blob/cc1b800c2bd1ac3ac260478c915d2aec6f4eb41c/exprtk.hpp
Vec3f Vec3f::Parse(const stb::json &j)
{
    Vec3f v;
    if (j[0].is_string())
        v.x = std::stof(j[0].get<std::string>());
    else
        v.x = j[0];

    if (j[1].is_string())
        v.y = std::stof(j[1].get<std::string>());
    else
        v.y = j[1];

    if (j[2].is_string())
        v.z = std::stof(j[2].get<std::string>());
    else
        v.z = j[2];
        
    return v;
}

// TODO: ボックスUV対応
UV UV::Parse(const stb::json &j)
{
    return UV(j[0], j[1]);
}

Config Config::Parse(const stb::json &j)
{
    Config config;
    config.title = j["title"];
    config.geometryPath = std::filesystem::path(j["geometry_path"]);
    config.texturePath = std::filesystem::path(j["texture_path"]);
    if (j.contains("animation_path"))
        config.animationPath = std::filesystem::path(j["animation_path"]);
    if (j.contains("scale"))
        config.scale = Vec3f::Parse(j["scale"]);
    else
        config.scale = Vec3f(1.0f, 1.0f, 1.0f);
    return config;
}

Animation Animation::Parse(const stb::json &j)
{
    Animation animation(
        j["format_version"],
        Animation::ParseAnimations(j["animations"]));
    return animation;
}

Model::Geometry::Description Model::Geometry::Description::Parse(const stb::json &j)
{
    Description description;
    description.identifier = j["identifier"];
    description.textureWidth = j["texture_width"];
    description.textureHeight = j["texture_height"];
    description.visibleBoundsWidth = j["visible_bounds_width"];
    description.visibleBoundsHeight = j["visible_bounds_height"];
    description.visibleBoundsOffset = Vec3f::Parse(j["visible_bounds_offset"]);
    return description;
}

Model::Geometry::Bone::Cube Model::Geometry::Bone::Cube::Parse(const stb::json &j)
{
    Cube cube;
    cube.origin = Vec3f::Parse(j["origin"]);
    cube.size = Vec3f::Parse(j["size"]);
    if (j.contains("pivot"))
        cube.pivot = Vec3f::Parse(j["pivot"]);
    if (j.contains("rotation"))
        cube.rotation = Vec3f::Parse(j["rotation"]);
    if (j.contains("uv"))
        cube.uv = UV::Parse(j["uv"]);
    if (j.contains("mirror"))
        cube.mirror = j["mirror"];
    return cube;
}

Model::Geometry::Bone Model::Geometry::Bone::Parse(const stb::json &j)
{
    Bone bone;
    bone.name = j["name"];
    if (j.contains("parent"))
        bone.parent = j["parent"];
    if (j.contains("binding"))
        bone.binding = j["binding"];
    bone.pivot = Vec3f::Parse(j["pivot"]);
    if (j.contains("rotation"))
        bone.rotation = Vec3f::Parse(j["rotation"]);
    if (j.contains("cubes"))
    {
        for (const auto &c : j["cubes"])
            bone.cubes.push_back(Cube::Parse(c));
    }
    // if (j.contains("poly_mesh"))
    //     bone.polyMesh = PolyMesh::Parse(j["poly_mesh"]);
    return bone;
}

/*Model::Geometry::Bone::PolyMesh::Quad Model::Geometry::Bone::PolyMesh::Quad::Parse(const stb::json &j)
{
    Quad quad;
    for (const auto &v : j)
        quad.vertices.push_back(Vec3f::Parse(v));
    return quad;
}

Model::Geometry::Bone::PolyMesh Model::Geometry::Bone::PolyMesh::Parse(const stb::json &j)
{
    PolyMesh mesh;
    if (j.contains("quads"))
    {
        for (const auto &q : j["quads"])
            mesh.quads.push_back(Quad::Parse(q));
    }
    if (j.contains("cubes"))
    {
        for (const auto &c : j["cubes"])
            mesh.cubes.push_back(Cube::Parse(c));
    }
    return mesh;
}*/

Model::Geometry Model::Geometry::Parse(const stb::json &j)
{
    Geometry geometry;
    geometry.description = Model::Geometry::Description::Parse(j["description"]);
    for (const stb::json &b : j["bones"])
        geometry.bones.push_back(Model::Geometry::Bone::Parse(b));
    return geometry;
}

Model Model::Parse(const stb::json &j)
{
    Model model;
    model.formatVersion = j["format_version"];
    if (j.contains("minecraft:geometry"))
    {
        for (const stb::json &g : j["minecraft:geometry"])
            model.geometry.push_back(Model::Geometry::Parse(g));
    }
    return model;
}

Animation::Bone::Keyframe Animation::Bone::Keyframe::Parse(const stb::json &j)
{
    Keyframe keyframe;
    if (j.contains("post"))
        keyframe.post = Vec3f::Parse(j["post"]);
    if (j.contains("lerp_mode"))
        keyframe.lerpMode = j["lerp_mode"];
    return keyframe;
}

std::map<float, Animation::Bone::Keyframe> Animation::Bone::ParseTimelines(const stb::json &j)
{
    std::map<float, Keyframe> timelines;
    for (auto const &[key, val] : j.items())
        timelines[std::stof(key)] = Keyframe::Parse(val);
    return timelines;
}

Animation::AnimationData Animation::AnimationData::Parse(const stb::json &j)
{
    AnimationData data;
    if (j.contains("loop"))
        data.loop = j["loop"];
    if (j.contains("animation_length"))
        data.animationLength = j["animation_length"];
    if (j.contains("bones"))
    {
        for (auto const &[key, val] : j["bones"].items())
        {
            Bone bone;
            if (val.contains("rotation"))
                bone.rotation = Bone::ParseTimelines(val["rotation"]);
            if (val.contains("position"))
                bone.position = Bone::ParseTimelines(val["position"]);
            if (val.contains("scale"))
                bone.scale = Bone::ParseTimelines(val["scale"]);
            data.bones[key] = bone;
        }
    }
    return data;
}

std::map<std::string, Animation::AnimationData> Animation::ParseAnimations(const stb::json &j)
{
    std::map<std::string, AnimationData> animations;
    for (auto const &[key, val] : j.items())
        animations[key] = AnimationData::Parse(val);
    return animations;
}
