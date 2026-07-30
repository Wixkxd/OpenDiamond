#pragma once

namespace mc
{

class Entity;
class BufferBuilder;

} // namespace mc

namespace we
{

struct Vec3;

namespace rendering
{

struct Color;

} // we::rendering

namespace rendering
{

extern bool depthTestDisabled;

void SetupStates(bool disableDepthTest = false);
void FinalizeStates();
void Begin();
void End();
void AdjustPositionWithEntity(mc::Entity *entity, float partialTicks);

namespace vertex
{

void cube(mc::BufferBuilder *builder);
void cubeForLines(mc::BufferBuilder *builder);

} // namespace we::rendering::vertex

namespace shapes
{

void drawWireframeSphere(mc::BufferBuilder* builder, const Vec3& center, float radius, int slices, int stacks, const Color& color);
void drawWireframeEllipsoid(mc::BufferBuilder* builder, const Vec3& center, float xRadius, float yRadius, float zRadius, int slices, int stacks, const Color& color);
void drawAxis(mc::BufferBuilder* builder, const Vec3& center, float length, bool disableDepthTest);
void drawCircle(mc::BufferBuilder* builder, const Vec3& center, float radius, const Vec3& normal, int segments, const Color& color);
void drawAxisArrows(mc::BufferBuilder* builder, const Vec3& center, float length, float arrowSize);

} // namespace we::rendering::shapes

} // namespace we::rendering

} // namespace we
