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

// @f4 0x1401881a0
// BSTempEffectGeometryDecal::QDecalParent   bstempeffectgeometrydecal.h:139
namespace f4m_1401881b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    void* unk60;
};

void* BSTempEffectGeometryDecal_QDecalParent(UnkObject* self) {
    return self->unk60;
}
}   // namespace f4m_1401881b0

// @f4 0x1401883a0
// NiPointer<BSTempEffectGeometryDecal>::Release   nismartpointer.h:82
namespace f4m_1401883b0 {
// NiPointer_Release_4: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_1401883b0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_1401883b0 {
    uint64_t unk00;  // 00

    void NiPointer_Release_4(Inner_1401883b0* a_object);
};

void Object_1401883b0::NiPointer_Release_4(Inner_1401883b0* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_1401883b0
