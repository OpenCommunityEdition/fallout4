#include "f4_common.h"
#include <intrin.h>

// @f4 0x141a89ff0
// hkbCharacterController::applyVelocityModifiers   hkbcharactercontroller.cpp:20
namespace f4m_141a8a000 {
struct VirtualObject_141a8a000
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48(__m128* out) = 0;
};

VirtualObject_141a8a000* hkbContext_getPhysicsInterface(void* arg);

void hkbCharacterController_applyVelocityModifiers(void* unused, void* source, void* unused2, __m128* base,
                   float scale1, float scale2, __m128* out)
{
    VirtualObject_141a8a000* object = hkbContext_getPhysicsInterface(source);
    __m128 direction;
    object->unk48(&direction);
    scale1 *= scale2;
    __m128 scale = _mm_load_ss(&scale1);
    scale = _mm_shuffle_ps(scale, scale, 0);
    *out =_mm_add_ps(_mm_mul_ps(scale, direction), *base);
}
}   // namespace f4m_141a8a000
