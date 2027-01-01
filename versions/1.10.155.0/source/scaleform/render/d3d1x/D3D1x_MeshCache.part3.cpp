#include "f4_common.h"
#include <stdint.h>
#include <d3d11.h>

// @f4 0x1423386e0
// Scaleform::Render::MeshCache::GetParams   render_meshcache.h:532
namespace f4m_1423386f0 {
struct Self1423386f0 {
    void* f00;
    void* f08;
    void* f10;
    char value18;
};

void* Render_MeshCache_GetParams(Self1423386f0* self) {
    return &self->value18;
}
}   // namespace f4m_1423386f0

// @f4 0x1423386f0
// Scaleform::Render::PrimitiveBatch::GetPrimitive   render_primitive.h:1091
namespace f4m_142338700 {
struct Getter142338700 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* value40;
};

void* Render_PrimitiveBatch_GetPrimitive(Getter142338700* self) {
    return self->value40;
}
}   // namespace f4m_142338700

// @f4 0x142338700
// Scaleform::Render::D3D1x::MeshCache::GetQueueMode   d3d1x_meshcache.h:447
namespace f4m_142338710 {
// Returns the fixed value 0x1; what the value means is not known yet.
int D3D1x_MeshCache_GetQueueMode()
{
    return 0x1;
}
}   // namespace f4m_142338710

// @f4 0x142338710
// Scaleform::Ptr<ID3D11Buffer>::GetRawRef   sf_refcount.h:527
namespace f4m_142338720 {
void* Scaleform_Ptr_GetRawRef(void* value)
{
    return value;
}
}   // namespace f4m_142338720

// @f4 0x142338740
// Scaleform::Render::MeshBuffer::GetSize   render_meshcache.h:425
namespace f4m_142338750 {
struct Getter142338750 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* value20;
};

void* Render_MeshBuffer_GetSize(Getter142338750* self) {
    return self->value20;
}
}   // namespace f4m_142338750

// @f4 0x142338750
// Scaleform::Render::MeshCacheListSet::GetSlot   render_meshcache.h:278
namespace f4m_142338760 {
// A 24-byte record whose first member is a pointer.
struct Record24_142338770
{
	void* m_object;  // 00
	void* m_unk08;   // 08
	void* m_unk10;   // 10
};

// The address of the second member of the record at the index.
void** Render_MeshCacheListSet_GetSlot(Record24_142338770* a_records, int a_index)
{
	return &a_records[a_index].m_unk08;
}
}   // namespace f4m_142338760
