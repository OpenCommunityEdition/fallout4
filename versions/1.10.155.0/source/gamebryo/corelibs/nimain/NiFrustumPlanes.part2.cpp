#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x141bab540
// NiFrustumPlanes::Set   nifrustumplanes.cpp:19
namespace f4m_141bab550 {
void* NiFrustumPlanes_Set(void* a, void* first, void* second);

struct Object_141bab550 {
    char unk000[0x70];
    char second[0xf0];  // 70
    char first[8];      // 160
};

// src: reasoned; NiFrustumPlanes_Set with the object +0x160 and +0x70 parts. Name unknown.
void* NiFrustumPlanes_Set_2(void* a, Object_141bab550* object)
{
    return NiFrustumPlanes_Set(a, object->first, object->second);
}
}   // namespace f4m_141bab550
