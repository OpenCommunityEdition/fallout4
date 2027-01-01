#pragma once
#include "scaleform/render/render_filterparams.h"

namespace Scaleform { namespace Render { class Filter; struct BlurFilterShaderKey; struct BlurFilterState; }}

namespace Scaleform {

namespace Render {

struct BlurFilterState {
    BlurFilterState(int);
    bool Setup(const Scaleform::Render::Filter *);
    void SetPass(int);
    int GetVertexBufferSize() const;
    int MaxTexOps;  // 0x0
    int Passes;  // 0x4
    bool Prims;  // 0x8
    bool UsesOriginal;  // 0x9
    Scaleform::Render::BlurFilterParams PassParams[3];  // 0xc
    float SizeX;  // 0x78
    float SizeY;  // 0x7c
    int Samples;  // 0x80
    int Quads;  // 0x84
    int SamplesPerQuad;  // 0x88
    const Scaleform::Render::BlurFilterParams * CurPass;  // 0x90
    int BoxTCs;  // 0x98
    int BaseTCs;  // 0x9c
    int TotalTCs;  // 0xa0
    int VertexAttrs;  // 0xa4
};

struct BlurFilterShaderKey {
    BlurFilterShaderKey(const Scaleform::Render::BlurFilterState &);
    bool operator==(const Scaleform::Render::BlurFilterShaderKey &) const;
    unsigned int Mode;  // 0x0
    int BoxTCs;  // 0x4
    int BaseTCs;  // 0x8
    int TotalTCs;  // 0xc
};

struct VertexFunc_Buffer {
    VertexFunc_Buffer(float *);
    void Position(float, float);
    void TexCoord(int, float, float);
    float * pvertices;  // 0x0
};

}  // namespace Render

}  // namespace Scaleform
