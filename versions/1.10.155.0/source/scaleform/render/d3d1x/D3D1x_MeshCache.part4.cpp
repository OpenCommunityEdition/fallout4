#include "f4_common.h"
#include <stdint.h>
#include <d3d11.h>

// @f4 0x142338640
// Scaleform::Render::D3D1x::IndexBuffer::GetBufferType   d3d1x_meshcache.h:363
namespace f4m_142338650 {
// Returns the fixed value 0x1; what the value means is not known yet.
int D3D1x_IndexBuffer_GetBufferType()
{
    return 0x1;
}
}   // namespace f4m_142338650

// @f4 0x142338650
// Scaleform::Render::D3D1x::VertexBuffer::GetBufferType   d3d1x_meshcache.h:342
namespace f4m_142338660 {
// Returns zero.
int D3D1x_VertexBuffer_GetBufferType() { return 0; }
}   // namespace f4m_142338660

// @f4 0x142338690
// Scaleform::Render::D3D1x::MeshBufferSet::GetGranularity   d3d1x_meshcache.h:183
namespace f4m_1423386a0 {
struct Getter1423386a0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* value38;
};

void* D3D1x_MeshBufferSet_GetGranularity(Getter1423386a0* self) {
    return self->value38;
}
}   // namespace f4m_1423386a0

// @f4 0x1423386a0
// Scaleform::Render::D3D1x::MeshBuffer::GetIndex   d3d1x_meshcache.h:114
namespace f4m_1423386b0 {
struct Getter1423386b0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* value30;
};

void* D3D1x_MeshBuffer_GetIndex(Getter1423386b0* self) {
    return self->value30;
}
}   // namespace f4m_1423386b0

// @f4 0x1423386c0
// Scaleform::Render::MeshCacheItem::MeshBaseContent::GetMeshCount   render_meshcache.h:178
namespace f4m_1423386d0 {
struct Record_1423386d0
{
    int unk00;
    int unk04;
    int unk08;
};
int MeshCacheItem_MeshBaseContent_GetMeshCount(const Record_1423386d0* record)
{
    return record->unk08;
}
}   // namespace f4m_1423386d0
