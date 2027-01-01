#include "f4_common.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x14010a000
// NiCamera::GetViewFrustum   nicamera.inl:65
namespace f4m_14010a010 {
void* NiCamera_GetViewFrustum(void* object)
{
    return static_cast<char*>(object) + 0x160;
}
}   // namespace f4m_14010a010

// @f4 0x14010a060
// NiCamera::GetWorldLocation   nicamera.inl:17
namespace f4m_14010a070 {
struct Obj { char m_pad[1]; };
Obj* NiCamera_GetWorldLocation(Obj* self) { return (Obj*)((char*)self + 0xa0); }
}   // namespace f4m_14010a070
