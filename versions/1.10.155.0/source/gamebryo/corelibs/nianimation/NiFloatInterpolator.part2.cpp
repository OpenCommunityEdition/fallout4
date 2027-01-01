#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141c1e150
// NiFloatInterpolator::Collapse   nifloatinterpolator.cpp:113
namespace f4m_141c1e160 {
extern float NiInterpolator_INVALID_FLOAT;


inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

struct KeyData_141c1e160
{
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08
    char pad0c[4];
    uint32_t count;             // 0x10
    char pad14[4];
    char* keys;                 // 0x18
    uint32_t keyType;           // 0x20
    uint8_t keySize;            // 0x24
};

struct DataPtr_141c1e160
{
    KeyData_141c1e160* p;
    void Reset()
    {
        KeyData_141c1e160* old = p;
        p = 0;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
};

struct Interpolator_141c1e160
{
    char pad00[0x18];
    float value;                // 0x18
    char pad1c[4];
    DataPtr_141c1e160 data;     // 0x20
};

void NiFloatInterpolator_Collapse(Interpolator_141c1e160* self)
{
    KeyData_141c1e160* data = self->data.p;
    if (!data)
        return;
    uint32_t count = data->count;
    uint32_t type = data->keyType;
    uint8_t size = data->keySize;
    char* keys = data->keys;
    if (count == 0)
    {
        self->data.Reset();
        self->value = NiInterpolator_INVALID_FLOAT;
        return;
    }
    float first = *(float*)(keys + 4);
    if (count != 1)
    {
        if (((type - 1) & ~4u) != 0)
            return;
        bool same = true;
        uint32_t i = 1;
        do
        {
            if (i >= count)
                break;
            if (first != *(float*)(keys + size * i + 4))
                same = false;
            ++i;
        } while (same);
        if (!same)
            return;
    }
    self->data.Reset();
    self->value = first;
}
}   // namespace f4m_141c1e160
