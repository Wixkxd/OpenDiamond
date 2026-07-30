#ifndef MC_BUFFERBUILDER_H_
#define MC_BUFFERBUILDER_H_

#include "../internal/common.h"

// linking for minecraft internal functions
namespace mc_link {
    static const unsigned int begin__13BufferBuilderFi           = 0x02FD1FB4;
    static const unsigned int begin__13BufferBuilderFv           = 0x02FD33F8;
    static const unsigned int end__13BufferBuilderFv             = 0x02FD2288;
    static const unsigned int vertex__13BufferBuilderFfN21       = 0x02FD2A34;
    static const unsigned int vertexDouble__13BufferBuilderFdN21 = 0x02FD368C;
    static const unsigned int vertexUV__13BufferBuilderFfN41     = 0x02FD2AF4;
    static const unsigned int color__13BufferBuilderFiT1         = 0x02FD36C4;
    static const unsigned int color__13BufferBuilderFi           = 0x02FD36A8;
    static const unsigned int normal__13BufferBuilderFfN21       = 0x02FD36F0;
}

namespace mc{

class BufferBuilder {
public:
    enum class DrawMode{
        TRIANGLES,
        TRIANGLE_FAN,
        QUADS,
        QUADS_STRIP,
        LINES,
        LINES_STRIP
    };
    void addOffset(float x, float y, float z){
        return ((void(*)(BufferBuilder*, float, float, float))0x02FD3770)
        (this, x, y, z);
    }

    void begin(DrawMode mode) {
        return ((void(*)(BufferBuilder*, DrawMode))mc_link::begin__13BufferBuilderFi)
        (this, mode);
    }

    void begin(int mode) {
        return ((void(*)(BufferBuilder*, int))mc_link::begin__13BufferBuilderFi)
        (this, mode);
    }

    void begin() {
        return ((void(*)(BufferBuilder*))mc_link::begin__13BufferBuilderFv)
        (this);
    }

    void clear(){
        return ((void(*)(BufferBuilder*))0x02FD1FA0)(this);
    }

    void color(int rgb, int a) {
        return ((void(*)(BufferBuilder*, int, int))mc_link::color__13BufferBuilderFiT1)
        (this, rgb, a);
    }

    void color(int argb) {
        return ((void(*)(BufferBuilder*, int))mc_link::color__13BufferBuilderFi)
        (this, argb);
    }

    void color(float r, float g, float b, float a) {
        return ((void(*)(BufferBuilder*,float,float,float,float))0x02FD3534)(this, r, g, b, a);
    }

    void end() {
        return ((void(*)(BufferBuilder*))mc_link::end__13BufferBuilderFv)
        (this);
    }

    void offset(float x, float y, float z){
        return ((void(*)(BufferBuilder*, float, float, float))0x02FD3754)
        (this, x, y, z);
    }

    void tex2(int arg0){
        return ((void(*)(BufferBuilder*,int))0x02FD3524)(this,arg0);
    }

    void vertex(float x, float y, float z) {
        return ((void(*)(BufferBuilder*, float, float, float))mc_link::vertex__13BufferBuilderFfN21)
        (this, x, y, z);
    }

    void vertex(float x, float y) {
        return ((void(*)(BufferBuilder*, float, float, float))mc_link::vertex__13BufferBuilderFfN21)
        (this, x, y, 0.0f);
    }

    void vertexDouble(double x, double y, double z) {
        return ((void(*)(BufferBuilder*, double, double, double))mc_link::vertexDouble__13BufferBuilderFdN21)
        (this, x, y, z);
    }

    void vertexUV(float tex_x, float tex_y, float tex_z, float x, float y) {
        return ((void(*)(BufferBuilder*, float, float, float, float, float))mc_link::vertexUV__13BufferBuilderFfN41)
        (this, tex_x, tex_y, tex_z, x, y);
    }

    void normal(float vx,float vy,float vz){
        return ((void(*)(BufferBuilder*,float,float,float))mc_link::normal__13BufferBuilderFfN21)
        (this,vx,vy,vz);
    }

};

}

#endif