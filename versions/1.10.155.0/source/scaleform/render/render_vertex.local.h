#pragma once
#include "scaleform/render/render_vertex.h"

namespace Scaleform { namespace Render { struct VertexElement; }}

namespace Scaleform {

namespace Render {

struct ConvertTarget {
    Scaleform::Render::VertexElementType SourceType;  // 0x0
    Scaleform::Render::VertexElementType TargetType;  // 0x4
    unsigned int TargetMask;  // 0x8
    void (*pConvertFunc)(const Scaleform::Render::VertexElement *, const Scaleform::Render::VertexElement *, unsigned char *, unsigned int, unsigned int, unsigned char *, unsigned int, unsigned int, unsigned int, const void *);  // 0x10
};

}  // namespace Render

}  // namespace Scaleform
