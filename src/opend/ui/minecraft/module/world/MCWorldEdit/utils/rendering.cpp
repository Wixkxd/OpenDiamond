#include "rendering.h"

#include "color.h"
#include "Vec3.h"

#include <libs/mc/entity/Entity.hpp>
#include <libs/mc/rendering/GlStateManager.hpp>
#include <libs/mc/rendering/BufferBuilder.hpp>

// FIXME: 半透明のブロックの描画がバグる
namespace we::rendering
{

bool depthTestDisabled = false;

void SetupStates(bool disableDepthTest)
{
    if (disableDepthTest)
    {
        mc::GlStateManager::disableDepthTest();
        depthTestDisabled = true;
    }
    
    mc::GlStateManager::disableCull();
    mc::GlStateManager::disableLighting();
    mc::GlStateManager::disableTexture();
    mc::GlStateManager::disableFog();
    mc::GlStateManager::enableBlend();
    mc::GlStateManager::blendFunc(MC_GL_SRC_ALPHA,MC_GL_ONE_MINUS_SRC_ALPHA);
}

void FinalizeStates()
{
    mc::GlStateManager::enableTexture();
    mc::GlStateManager::enableFog();
    mc::GlStateManager::enableLighting();
    mc::GlStateManager::enableCull();

    if (depthTestDisabled)
    {
        mc::GlStateManager::enableDepthTest();
        depthTestDisabled = false;
    }
}

void Begin()
{
    mc::GlStateManager::pushMatrix();
}
void End()
{
    mc::GlStateManager::popMatrix();
}

void AdjustPositionWithEntity(mc::Entity *entity, float partialTicks)
{
    mc::GlStateManager::translatef(-((entity->position.x - entity->prevPos.x) * partialTicks + entity->prevPos.x),
                                   -((entity->position.y - entity->prevPos.y) * partialTicks + entity->prevPos.y),
                                   -((entity->position.z - entity->prevPos.z) * partialTicks + entity->prevPos.z));
}

namespace vertex
{

void cube(mc::BufferBuilder *builder)
{
    builder->vertex(0, 0, 0);
    builder->vertex(1, 0, 0);
    builder->vertex(1, 1, 0);
    builder->vertex(0, 1, 0);

    builder->vertex(0, 0, 1);
    builder->vertex(1, 0, 1);
    builder->vertex(1, 1, 1);
    builder->vertex(0, 1, 1);

    builder->vertex(0, 1, 0);
    builder->vertex(1, 1, 0);
    builder->vertex(1, 1, 1);
    builder->vertex(0, 1, 1);

    builder->vertex(0, 0, 0);
    builder->vertex(1, 0, 0);
    builder->vertex(1, 0, 1);
    builder->vertex(0, 0, 1);

    builder->vertex(0, 0, 0);
    builder->vertex(0, 1, 0);
    builder->vertex(0, 1, 1);
    builder->vertex(0, 0, 1);

    builder->vertex(1, 0, 0);
    builder->vertex(1, 1, 0);
    builder->vertex(1, 1, 1);
    builder->vertex(1, 0, 1);
}

void cubeForLines(mc::BufferBuilder *builder)
{
    builder->vertex(0, 0, 0);
    builder->vertex(1, 0, 0);
    builder->vertex(1, 1, 0);
    builder->vertex(0, 1, 0);

    builder->vertex(0, 0, 1);
    builder->vertex(1, 0, 1);
    builder->vertex(1, 1, 1);
    builder->vertex(0, 1, 1);

    builder->vertex(0, 1, 0);
    builder->vertex(1, 1, 0);
    builder->vertex(1, 1, 1);
    builder->vertex(0, 1, 1);

    builder->vertex(0, 0, 0);
    builder->vertex(1, 0, 0);
    builder->vertex(1, 0, 1);
    builder->vertex(0, 0, 1);

    builder->vertex(0, 0, 0);
    builder->vertex(0, 1, 0);
    builder->vertex(0, 1, 1);
    builder->vertex(0, 0, 1);

    builder->vertex(1, 0, 0);
    builder->vertex(1, 1, 0);
    builder->vertex(1, 1, 1);
    builder->vertex(1, 0, 1);

    builder->vertex(0, 0, 0);
    builder->vertex(0, 0, 1);
    builder->vertex(1, 0, 1);
    builder->vertex(1, 0, 0);
    
    builder->vertex(0, 1, 0);
    builder->vertex(0, 1, 1);
    builder->vertex(1, 1, 1);
    builder->vertex(1, 1, 0);
}

} // namespace we::rendering::vertex

namespace shapes
{

void drawWireframeSphere(mc::BufferBuilder* builder, const Vec3& center, float radius, int slices, int stacks, const Color& color)
{
    builder->begin(mc::BufferBuilder::DrawMode::LINES);
    mc::GlStateManager::color4f(color.r, color.g, color.b, color.a);
    
    for (int i = 0; i < slices; i++)
    {
        float theta1 = i * 2.0f * M_PI / slices;
        float theta2 = (i + 1) * 2.0f * M_PI / slices;
        
        for (int j = 0; j < stacks; j++)
        {
            float phi1 = j * M_PI / stacks;
            float phi2 = (j + 1) * M_PI / stacks;

            Vec3 v1(radius * sin(theta1) * sin(phi1), radius * cos(phi1), radius * cos(theta1) * sin(phi1));
            Vec3 v2(radius * sin(theta1) * sin(phi2), radius * cos(phi2), radius * cos(theta1) * sin(phi2));
            Vec3 v3(radius * sin(theta2) * sin(phi2), radius * cos(phi2), radius * cos(theta2) * sin(phi2));
            Vec3 v4(radius * sin(theta2) * sin(phi1), radius * cos(phi1), radius * cos(theta2) * sin(phi1));

            v1 += center; v2 += center; v3 += center; v4 += center;

            builder->vertex(v1.x, v1.y, v1.z); builder->vertex(v2.x, v2.y, v2.z);
            builder->vertex(v2.x, v2.y, v2.z); builder->vertex(v3.x, v3.y, v3.z);
            builder->vertex(v3.x, v3.y, v3.z); builder->vertex(v4.x, v4.y, v4.z);
            builder->vertex(v4.x, v4.y, v4.z); builder->vertex(v1.x, v1.y, v1.z);
        }
    }
    builder->end();
}

void drawWireframeEllipsoid(mc::BufferBuilder* builder, const Vec3& center, float xRadius, float yRadius, float zRadius, int slices, int stacks, const Color& color)
{
    builder->begin(mc::BufferBuilder::DrawMode::LINES);
    mc::GlStateManager::color4f(color.r, color.g, color.b, color.a);
    
    for (int i = 0; i < slices; i++)
    {
        float theta1 = (float)i * 2.0f * M_PI / slices;
        float theta2 = (float)(i + 1) * 2.0f * M_PI / slices;
        
        for (int j = 0; j < stacks; j++) {
            float phi1 = (float)j * M_PI / stacks;
            float phi2 = (float)(j + 1) * M_PI / stacks;

            Vec3 v1(
                xRadius * sin(theta1) * sin(phi1),
                yRadius * cos(phi1),
                zRadius * cos(theta1) * sin(phi1)
            );
            Vec3 v2(
                xRadius * sin(theta1) * sin(phi2),
                yRadius * cos(phi2),
                zRadius * cos(theta1) * sin(phi2)
            );
            Vec3 v3(
                xRadius * sin(theta2) * sin(phi2),
                yRadius * cos(phi2),
                zRadius * cos(theta2) * sin(phi2)
            );
            Vec3 v4(
                xRadius * sin(theta2) * sin(phi1),
                yRadius * cos(phi1),
                zRadius * cos(theta2) * sin(phi1)
            );

            v1 += center; v2 += center; v3 += center; v4 += center;

            builder->vertex(v1.x, v1.y, v1.z);
            builder->vertex(v2.x, v2.y, v2.z);
            builder->vertex(v3.x, v3.y, v3.z);
            
            builder->vertex(v3.x, v3.y, v3.z);
            builder->vertex(v4.x, v4.y, v4.z);
            builder->vertex(v1.x, v1.y, v1.z);
        }
    }
    builder->end();
}

void drawAxis(mc::BufferBuilder* builder, const Vec3& center, float length, bool disableDepthTest)
{
    if (disableDepthTest)
        mc::GlStateManager::disableDepthTest();

    // X軸 (赤)
    builder->begin(mc::BufferBuilder::DrawMode::LINES);
    mc::GlStateManager::color4f(1.0f, 0.0f, 0.0f, 1.0f);
    builder->vertex(center.x - length, center.y, center.z);
    builder->vertex(center.x + length, center.y, center.z);
    builder->end();

    // Y軸 (緑)
    builder->begin(mc::BufferBuilder::DrawMode::LINES);
    mc::GlStateManager::color4f(0.0f, 1.0f, 0.0f, 1.0f);
    builder->vertex(center.x, center.y - length, center.z);
    builder->vertex(center.x, center.y + length, center.z);
    builder->end();

    // Z軸 (青)
    builder->begin(mc::BufferBuilder::DrawMode::LINES);
    mc::GlStateManager::color4f(0.0f, 0.0f, 1.0f, 1.0f);
    builder->vertex(center.x, center.y, center.z - length);
    builder->vertex(center.x, center.y, center.z + length);
    builder->end();

    if (disableDepthTest)
        mc::GlStateManager::enableDepthTest();
}

void drawCircle(mc::BufferBuilder* builder, const Vec3& center, float radius, const Vec3& normal, int segments, const Color& color) {
    Vec3 up(0, 1, 0);
    if (normal.x == 0 && normal.z == 0)
        up = Vec3(1, 0, 0);
    
    Vec3 right = normal.cross(up).normalized();
    up = right.cross(normal).normalized();
    
    builder->begin(mc::BufferBuilder::DrawMode::LINES);
    builder->color(color.r, color.g, color.b, color.a);
    
    Vec3 prev = center + right * radius;
    for (int i = 1; i <= segments; i++)
    {
        float angle = 2.0f * M_PI * i / segments;
        Vec3 next = center + (right * cos(angle) + up * sin(angle)) * radius;
        
        builder->vertex(prev.x, prev.y, prev.z);
        builder->vertex(next.x, next.y, next.z);
        prev = next;
    }
    builder->end();
}

void drawAxisArrows(mc::BufferBuilder* builder, const Vec3& center, float length, float arrowSize)
{
    Color red(1.0f, 0.0f, 0.0f, 1.0f);
    Color green(0.0f, 1.0f, 0.0f, 1.0f);
    Color blue(0.0f, 0.0f, 1.0f, 1.0f);

    drawCircle(builder, center + Vec3(length, 0.0, 0.0), arrowSize, Vec3(1, 0, 0), 8, red);
    drawCircle(builder, center + Vec3(-length, 0.0, 0.0), arrowSize, Vec3(1, 0, 0), 8, red);
    drawCircle(builder, center + Vec3(0.0, length, 0.0), arrowSize, Vec3(0, 1, 0), 8, green);
    drawCircle(builder, center + Vec3(0.0, -length, 0.0), arrowSize, Vec3(0, 1, 0), 8, green);
    drawCircle(builder, center + Vec3(0.0, 0.0, length), arrowSize, Vec3(0, 0, 1), 8, blue);
    drawCircle(builder, center + Vec3(0.0, 0.0, -length), arrowSize, Vec3(0, 0, 1), 8, blue);
}

} // namespace we::rendering::shapes

} // namespace we::rendering
