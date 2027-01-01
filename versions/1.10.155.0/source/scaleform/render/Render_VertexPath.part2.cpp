#include "f4_common.h"
#include <string.h>
#include <math.h>

// @f4 0x14242f950
// Scaleform::Render::VertexPath::AddVertex   render_vertexpath.cpp:28
namespace f4m_14242f960 {
extern "C" void Render_ArrayPaged_allocPage(void* self, uint64_t count);

struct Cls_14242f960 {
    uint8_t unk00[8];
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void** unk20;
};

extern "C" void Render_VertexPath_AddVertex(Cls_14242f960* self, float a, float b)
{
    uint64_t rdi = self->unk10 >> 4;
    Cls_14242f960* rbx = reinterpret_cast<Cls_14242f960*>(reinterpret_cast<uint8_t*>(self) + 8);
    float pair[2];
    pair[0] = a;
    pair[1] = b;
    if (rdi >= rbx->unk10) {
        Render_ArrayPaged_allocPage(rbx, rdi);
    }
    uint32_t edx = static_cast<uint32_t>(rbx->unk08);
    void** rcx = rbx->unk20;
    uint64_t rax = *reinterpret_cast<uint64_t*>(pair);
    rcx = reinterpret_cast<void**>(rcx[rdi]);
    edx &= 0xf;
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rcx) + static_cast<uint64_t>(edx) * 8) = rax;
    ++rbx->unk08;
}
}   // namespace f4m_14242f960

// @f4 0x14242f9d0
// Scaleform::Render::VertexPath::Clear   render_vertexpath.cpp:21
namespace f4m_14242f9e0 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields20And18And10And28And48And40And38And50And58(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 32) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 40) = 0;
    *reinterpret_cast<uint64_t*>(fields + 72) = 0;
    *reinterpret_cast<uint64_t*>(fields + 64) = 0;
    *reinterpret_cast<uint64_t*>(fields + 56) = 0;
    *reinterpret_cast<uint64_t*>(fields + 80) = 0;
    *reinterpret_cast<uint32_t*>(fields + 88) = 0;
}
}   // namespace f4m_14242f9e0

