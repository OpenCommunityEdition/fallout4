#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "BSPointerHandle.h"
#include "Setting.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <new>
#include <emmintrin.h>
#include "MemoryManager.h"
#include <cstdint>
#include <cstring>
#include <DirectXMath.h>
#include <dxgiformat.h>
#include <immintrin.h>

// @f4 0x1401851e0
// BSTArray<BGSDecalEmitter *,BSTArrayHeapAllocator>::BSTArray<BGSDecalEmitter *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1401851f0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1401851f0

// @f4 0x14018a590
// hknpRayCastQueryResult::getPosition   hknpcollisionresult.inl:77
namespace f4m_14018a5a0 {
// Returns the object itself.
void* hknpRayCastQueryResult_getPosition(void* self) { return self; }
}   // namespace f4m_14018a5a0

// @f4 0x14018a5b0
// hknpRayCastQueryResult::getSurfaceNormal   hknpcollisionresult.inl:82
namespace f4m_14018a5c0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* hknpRayCastQueryResult_getSurfaceNormal(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_14018a5c0
