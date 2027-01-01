#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include <string.h>

// @f4 0x140243a60
// NiAVObject::GetWorldBoundRadius   niavobject.h:111
namespace f4m_140243a70 {
struct Obj {
    char m_pad_0x0[0xbc];
    float m_value;
};

float NiAVObject_GetWorldBoundRadius(Obj* self) { return self->m_value; }
}   // namespace f4m_140243a70
