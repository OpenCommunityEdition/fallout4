#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include "havok_base.h"
#include <new>

// @f4 0x141dd8960
// hkArray<hknpBody,hkContainerHeapAllocator>::hkArray<hknpBody,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_141dd8970 {
// src: PC_PDB_2019 0x141dd8970  hkArray<hknpBody,hkContainerHeapAllocator>::hkArray<hknpBody,hkContainerHeapAllocator>(hkFinishLoadedObjectFlag f)
struct hkArray_ctor_2
{
    hkArray_ctor_2();
};

hkArray_ctor_2::hkArray_ctor_2()
{
}
}   // namespace f4m_141dd8970

// @f4 0x141dd8970
// hkArray<hknpMotion,hkContainerHeapAllocator>::hkArray<hknpMotion,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_141dd8980 {
// src: PC_PDB_2019 0x141dd8980  hkArrayBase<hknpBody>::hkArrayBase<hknpBody>(hkFinishLoadedObjectFlag f)
struct hkArray_ctor_3
{
    hkArray_ctor_3();
};

hkArray_ctor_3::hkArray_ctor_3()
{
}
}   // namespace f4m_141dd8980

// @f4 0x141dd89a0
// hkArrayBase<hknpBody>::hkArrayBase<hknpBody>   hkarray.h:291
namespace f4m_141dd89b0 {
// src: PC_PDB_2019 0x141dd89b0  hkArrayBase<hknpMotion>::hkArrayBase<hknpMotion>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_ctor_2
{
    hkArrayBase_ctor_2();
};

hkArrayBase_ctor_2::hkArrayBase_ctor_2()
{
}
}   // namespace f4m_141dd89b0

// @f4 0x141dd89b0
// hkArrayBase<hknpMotion>::hkArrayBase<hknpMotion>   hkarray.h:291
namespace f4m_141dd89c0 {
// src: PC_PDB_2019 0x141dd89c0  hkArrayBase<hknpMotion>::hkArrayBase<hknpMotion>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_ctor_3
{
    hkArrayBase_ctor_3();
};

hkArrayBase_ctor_3::hkArrayBase_ctor_3()
{
}
}   // namespace f4m_141dd89c0

// @f4 0x141dd9410
// hkArray<hknpConstraintCinfo,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_141dd9420 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_reserve(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x18);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141dd9420
