#include "f4_common.h"
#include <intrin.h>
#include <cmath>
#include <math.h>

// @f4 0x141c3f390
// NiLookAtInterpolator::GetActiveTimeRangeImpl   nilookatinterpolator.cpp:484
namespace f4m_141c3f3a0 {
struct BoundObject_141c3f3a0 {
    virtual void unk00();
    virtual void DeleteThis();

    long refCount;      
};

struct Owner_141c3f3a0 {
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
    BoundObject_141c3f3a0* bounds[3];      
};

static inline float MinValue_141c3f3a0(float first, float second)
{
    return second < first ? second : first;
}

void NiInterpolator_GetActiveTimeRange(BoundObject_141c3f3a0* bound, float* minimum, float* maximum, uint32_t flags);

void NiLookAtInterpolator_GetActiveTimeRangeImpl(Owner_141c3f3a0* owner, float* minimum, float* maximum)
{
    *minimum = 3.402823466e38f;
    *maximum = -3.402823466e38f;

    BoundObject_141c3f3a0** current = owner->bounds;
    BoundObject_141c3f3a0** end = current + 3;

    while (current != end) {
        BoundObject_141c3f3a0* bound = *current;
        if (bound) {
            _InterlockedIncrement(&bound->refCount);

            float localMin = 0.0f;
            float localMax = 0.0f;
            NiInterpolator_GetActiveTimeRange(bound, &localMin, &localMax, 0);

            *minimum = MinValue_141c3f3a0(*minimum, localMin);
            *maximum = localMax > *maximum ? localMax : *maximum;

            long count0 = _InterlockedDecrement(&bound->refCount);
            if (count0 == 0)
                bound->DeleteThis();
        }
        ++current;
    }
}
}   // namespace f4m_141c3f3a0
