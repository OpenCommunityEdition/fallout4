#pragma once

namespace Scaleform { namespace Render { struct VertexElement; struct VertexFormat; }}

namespace Scaleform {

namespace Render {

struct ImageGlyphVertex {
    void Set(float, float, float, float);
    static Scaleform::Render::VertexElement Elements[3];
    static Scaleform::Render::VertexFormat Format;
    float x;  // 0x0
    float y;  // 0x4
    float u;  // 0x8
    float v;  // 0xc
};

struct CornerVertex {
    CornerVertex(float, float);
    CornerVertex();
    float x;  // 0x0
    float y;  // 0x4
};

}  // namespace Render

}  // namespace Scaleform
